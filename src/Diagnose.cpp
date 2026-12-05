#include "Diagnose.h"
#include "Crypto.h"
#include "PetPacks.h"
#include "SpriteKitten.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QGuiApplication>
#include <QNetworkInterface>
#include <QNetworkProxy>
#include <QScreen>
#include <QSysInfo>
#include <QSystemTrayIcon>
#include <QTcpServer>
#include <QTextStream>
#include <QUdpSocket>

#include <cstdio>

namespace {

int g_failed = 0;

QTextStream &out()
{
    static QTextStream s(stdout);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    s.setCodec("UTF-8");
#endif
    return s;
}

void check(bool ok, const QString &what, const QString &detail = QString())
{
    if (!ok)
        ++g_failed;
    out() << (ok ? "  [OK]   " : "  [FAIL] ") << what;
    if (!detail.isEmpty())
        out() << "  -- " << detail;
    out() << "\n";
    out().flush();
}

void info(const QString &what) { out() << "  " << what << "\n"; }

void section(const QString &title) { out() << "\n== " << title << " ==\n"; }

} // namespace

int runDiagnose(const QString &spritesDir)
{
    out() << "lanpet " << QCoreApplication::applicationVersion() << " diagnose\n";

    section(QStringLiteral("系统"));
    info(QStringLiteral("系统: %1 | 内核 %2 | CPU %3")
             .arg(QSysInfo::prettyProductName(), QSysInfo::kernelVersion(), QSysInfo::currentCpuArchitecture()));
    info(QStringLiteral("Qt: 运行时 %1，编译时 %2").arg(QString::fromLatin1(qVersion()), QStringLiteral(QT_VERSION_STR)));
    info(QStringLiteral("显示: platform=%1  XDG_SESSION_TYPE=%2  XDG_CURRENT_DESKTOP=%3")
             .arg(QGuiApplication::platformName(), QString::fromLocal8Bit(qgetenv("XDG_SESSION_TYPE")),
                  QString::fromLocal8Bit(qgetenv("XDG_CURRENT_DESKTOP"))));
    check(QGuiApplication::platformName() != "wayland",
          QStringLiteral("窗口可以自由摆放（不是纯 Wayland 会话）"),
          QGuiApplication::platformName() == "wayland" ? QStringLiteral("请用 QT_QPA_PLATFORM=xcb 启动") : QString());
    const auto screens = QGuiApplication::screens();
    for (QScreen *s : screens) {
        const QRect g = s->geometry(), a = s->availableGeometry();
        info(QStringLiteral("屏幕 %1: %2x%3 @ (%4,%5)，可用区域底边 y=%6，缩放 %7")
                 .arg(s->name()).arg(g.width()).arg(g.height()).arg(g.x()).arg(g.y())
                 .arg(a.bottom()).arg(s->devicePixelRatio()));
    }
    check(QSystemTrayIcon::isSystemTrayAvailable(), QStringLiteral("系统托盘可用"));

    section(QStringLiteral("加密（Monocypher 在这台 CPU 上）"));
    {
        // RFC 7748, section 6.1
        const QByteArray alice = QByteArray::fromHex("77076d0a7318a57d3c16c17251b26645df4c2f87ebc0992ab177fba51db92c2a");
        const QByteArray bobPub = QByteArray::fromHex("de9edb7d7b7dc1b4d35b61c2ece435373f8343c85b78674dadfc7e146f882b4f");
        check(Crypto::publicKey(alice).toHex() == "8520f0098930a754748b7ddcb43ef75a0dbf3a0d26381af4eba4a98eaa9b4e6a",
              QStringLiteral("X25519 公钥（RFC 7748 测试向量）"));
        check(Crypto::sharedSecret(alice, bobPub).toHex()
                  == "4a5d9d5ba4ce2de1728e3bf480350f25e07e21c947d19e3376f09b3c1e161742",
              QStringLiteral("X25519 密钥交换（RFC 7748 测试向量）"));
        // BLAKE2b-512 of "abc", RFC 7693 appendix A
        check(Crypto::hash("abc", 64).toHex()
                  == "ba80a53f981c4d0d6a2797b69f12f6e94c212f14685ac4b74b12bb6fdbffa2d1"
                     "7d87c5392aab792dc252d5de4533cc9518d38aa8dbf1925ab92386edd4009923",
              QStringLiteral("BLAKE2b（RFC 7693 测试向量）"));
        const QByteArray key = Crypto::random(32);
        const QByteArray sealed = Crypto::seal(key, "hello lanpet", "ad");
        QByteArray plain;
        check(Crypto::open(key, sealed, "ad", &plain) && plain == "hello lanpet", QStringLiteral("加密后能正确解密"));
        QByteArray tampered = sealed;
        tampered[tampered.size() - 1] = char(tampered[tampered.size() - 1] ^ 1);
        check(!Crypto::open(key, tampered, "ad", &plain), QStringLiteral("篡改过的密文会被拒绝"));
        check(Crypto::random(32) != Crypto::random(32), QStringLiteral("系统随机数可用"));
        // Group records are signed (Monocypher EdDSA with BLAKE2b): a fixed seed and message
        // must give the same signature on every CPU, or the computers could not check each other.
        QByteArray signSecret, signPublic;
        Crypto::signKeyPair(QByteArray(32, '\x07'), &signSecret, &signPublic);
        const QByteArray signature = Crypto::sign(signSecret, "lanpet group record");
        check(Crypto::hash(signature, 16).toHex() == "f99b2e96735de3d2bf3ffaee1dc98e48",
              QStringLiteral("签名（固定测试值）"), QString::fromLatin1(Crypto::hash(signature, 16).toHex()));
        QByteArray forged = signature;
        forged[0] = char(forged[0] ^ 1);
        check(Crypto::verify(signPublic, "lanpet group record", signature)
                  && !Crypto::verify(signPublic, "lanpet group record", forged),
              QStringLiteral("签名能验证，改过的签名验证不过"));
    }

    section(QStringLiteral("序列帧图片"));
    {
        const QList<PetPack> packs = PetPacks::scan(PetPacks::builtInRoots(spritesDir), QString());
        int usable = 0;
        for (const PetPack &p : packs)
            usable += p.usable() ? 1 : 0;
        check(usable > 0, QStringLiteral("找到宠物包"), QStringLiteral("%1 个，可用 %2 个").arg(packs.size()).arg(usable));
        bool found = false;
        const QString packDir = PetPacks::defaultPackDir(spritesDir);
        for (const QString &dir : QStringList{packDir}) {
            if (dir.isEmpty() || !QDir(dir).exists())
                continue;
            found = true;
            QElapsedTimer t;
            t.start();
            SpriteKitten sprites;
            const qreal dpr = QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->devicePixelRatio() : 1.0;
            const bool ok = sprites.load(dir, 150, dpr);
            check(ok && sprites.loadedNames().size() >= 4,
                  QStringLiteral("加载 %1").arg(QDir(dir).canonicalPath()),
                  QStringLiteral("%1 个动作，耗时 %2 ms").arg(sprites.loadedNames().size()).arg(t.elapsed()));
            break;
        }
        if (!found)
            check(false, QStringLiteral("找到 sprites 文件夹"), QStringLiteral("会退回代码绘制的小猫"));
    }

    section(QStringLiteral("网络"));
    {
        const auto interfaces = QNetworkInterface::allInterfaces();
        int lan = 0;
        for (const QNetworkInterface &iface : interfaces) {
            if (!(iface.flags() & QNetworkInterface::IsUp) || (iface.flags() & QNetworkInterface::IsLoopBack))
                continue;
            const auto entries = iface.addressEntries();
            for (const QNetworkAddressEntry &e : entries) {
                if (e.ip().protocol() != QAbstractSocket::IPv4Protocol)
                    continue;
                ++lan;
                info(QStringLiteral("网卡 %1: %2  广播 %3").arg(iface.humanReadableName(), e.ip().toString(),
                                                              e.broadcast().isNull() ? QStringLiteral("无") : e.broadcast().toString()));
            }
        }
        check(lan > 0, QStringLiteral("有可用的 IPv4 网卡"));

        QUdpSocket udp;
        udp.setProxy(QNetworkProxy::NoProxy);
        const bool udpOk = udp.bind(QHostAddress::AnyIPv4, 28455, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
        check(udpOk, QStringLiteral("UDP 28455 可绑定（自动发现）"), udpOk ? QString() : udp.errorString());
        if (udpOk)
            check(udp.joinMulticastGroup(QHostAddress("239.255.45.45")), QStringLiteral("可加入组播组（不行也能用广播）"));

        QTcpServer tcp;
        tcp.setProxy(QNetworkProxy::NoProxy);
        const bool tcpOk = tcp.listen(QHostAddress::Any, 28454);
        check(tcpOk, QStringLiteral("TCP 28454 可监听（交接和传文件）"),
              tcpOk ? QString() : tcp.errorString() + QStringLiteral("（lanpet 已在运行时这是正常的）"));
    }

    out() << "\n" << (g_failed == 0 ? QStringLiteral("全部通过") : QStringLiteral("有 %1 项未通过").arg(g_failed)) << "\n";
    out().flush();
    return g_failed;
}
