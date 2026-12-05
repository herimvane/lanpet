#include "PetPacks.h"
#include "SpriteKitten.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QHash>
#include <QGuiApplication>
#include <QScreen>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPainter>
#include <QRegularExpression>

#include <algorithm>
#include <cmath>

namespace {

// strip file name -> action name ("walk_6.png" -> "walk"); empty for non-action images
QString actionOf(const QString &file)
{
    QString base = QFileInfo(file).completeBaseName();
    if (base.startsWith("reference") || base.startsWith("xiaoju_reference") || base.startsWith("check")
        || base.startsWith("preview"))
        return QString();
    static const QRegularExpression framesInName(QStringLiteral("^(.+)_(\\d+)$"));
    const auto m = framesInName.match(base);
    return m.hasMatch() ? m.captured(1) : base;
}

QString stripFile(const QString &dir, const QString &action)
{
    const QStringList files = QDir(dir).entryList({"*.png"}, QDir::Files, QDir::Name);
    for (const QString &f : files)
        if (actionOf(f) == action)
            return QDir(dir).filePath(f);
    return QString();
}

bool looksLikePack(const QString &dir)
{
    return QFileInfo::exists(QDir(dir).filePath("pet.json")) || !stripFile(dir, "idle_sit").isEmpty();
}

} // namespace

namespace PetPacks {

const QStringList &requiredActions()
{
    static const QStringList list{"idle_sit", "walk", "jump", "fall", "land", "dangle", "knock", "happy"};
    return list;
}

const QStringList &recommendedActions()
{
    static const QStringList list{"sit_down", "stand_up", "sleep", "yawn", "groom", "stretch", "look_around",
                                  "love", "petted", "peek", "stick_note", "walk_note", "walk_parcel",
                                  "wave", "curious", "surprised"};
    return list;
}

const QStringList &optionalActions()
{
    static const QStringList list{"sad", "roll", "pounce", "nuzzle", "play_bow", "run", "high_five", "water", "harvest", "sniff"};
    return list;
}

QString defaultId()
{
    return QStringLiteral("xiaoju");
}

QString userDir(const QString &settingsFile)
{
    return QDir(QFileInfo(settingsFile).absolutePath()).filePath(QStringLiteral("pets"));
}

QString syncedDir(const QString &settingsFile)
{
    return QDir(userDir(settingsFile)).filePath(QStringLiteral(".synced"));
}

bool isPackFileName(const QString &name)
{
    static const QRegularExpression safe(QStringLiteral("^[A-Za-z0-9_-][A-Za-z0-9_.-]{0,60}\\.(png|json)$"));
    return safe.match(name).hasMatch() && (name.endsWith(".png") || name == QLatin1String("pet.json"))
        && !actionOf(name).isEmpty();
}

QList<PackFile> files(const QString &dir)
{
    struct Cached
    {
        qint64 size;
        qint64 mtime;
        QByteArray sha;
    };
    static QHash<QString, Cached> cache;
    QList<PackFile> out;
    const QStringList names = QDir(dir).entryList({"*.png", "pet.json"}, QDir::Files, QDir::Name);
    for (const QString &name : names) {
        if (!isPackFileName(name))
            continue;
        const QString path = QDir(dir).filePath(name);
        const QFileInfo info(path);
        const qint64 mtime = info.lastModified().toMSecsSinceEpoch();
        auto it = cache.find(path);
        if (it == cache.end() || it->size != info.size() || it->mtime != mtime) {
            QFile f(path);
            QCryptographicHash h(QCryptographicHash::Sha256);
            if (f.open(QIODevice::ReadOnly))
                h.addData(&f);
            it = cache.insert(path, Cached{info.size(), mtime, h.result()});
        }
        out << PackFile{name, it->size, it->sha};
    }
    return out;
}

QString fingerprint(const QList<PackFile> &files)
{
    QCryptographicHash h(QCryptographicHash::Sha256);
    for (const PackFile &f : files)
        h.addData(f.name.toUtf8() + '\n' + f.sha256.toHex() + '\n');
    return QString::fromLatin1(h.result().toHex());
}

QStringList builtInRoots(const QString &extraDir)
{
    QStringList roots;
    if (!extraDir.isEmpty())
        roots << extraDir;
    const QString appDir = QCoreApplication::applicationDirPath();
    roots << appDir + "/sprites" << appDir + "/../sprites";
    return roots;
}

PetPack inspect(const QString &dir, bool builtIn)
{
    PetPack pack;
    pack.dir = QDir(dir).absolutePath();
    pack.id = QFileInfo(pack.dir).fileName();
    pack.name = pack.id;
    pack.builtIn = builtIn;

    QFile manifest(QDir(dir).filePath("pet.json"));
    if (manifest.exists()) {
        QJsonParseError error{};
        const QJsonDocument doc = manifest.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(manifest.readAll(), &error)
                                                                      : QJsonDocument();
        if (!doc.isObject()) {
            pack.manifestError = QStringLiteral("pet.json 读不出来：%1").arg(error.errorString());
        } else {
            const QJsonObject o = doc.object();
            const QString id = o.value("id").toString().trimmed();
            static const QRegularExpression safeId(QStringLiteral("^[A-Za-z0-9_.-]{1,40}$"));
            if (!id.isEmpty()) {
                if (safeId.match(id).hasMatch())
                    pack.id = id;
                else
                    pack.manifestError = QStringLiteral("id 只能用字母、数字和 _ . -");
            }
            pack.name = o.value("name").toString(pack.id).left(24);
            pack.author = o.value("author").toString().left(40);
            pack.version = o.value("version").toString().left(16);
            pack.description = o.value("description").toString().left(120);
            pack.avatar = o.value("avatar").toString(pack.avatar);
        }
    }

    const QStringList files = QDir(dir).entryList({"*.png"}, QDir::Files, QDir::Name);
    for (const QString &f : files) {
        const QString a = actionOf(f);
        if (!a.isEmpty() && !pack.actions.contains(a))
            pack.actions << a;
    }
    for (const QString &a : requiredActions())
        if (!pack.actions.contains(a))
            pack.missingRequired << a;
    for (const QString &a : recommendedActions())
        if (!pack.actions.contains(a))
            pack.missingRecommended << a;
    if (!pack.actions.contains(pack.avatar))
        pack.avatar = QStringLiteral("idle_sit");
    pack.hash = fingerprint(PetPacks::files(dir));
    return pack;
}

QList<PetPack> scan(const QStringList &builtInRoots, const QString &userRoot, const QString &syncedRoot)
{
    QList<PetPack> packs;
    auto add = [&packs](const PetPack &p) {
        for (const PetPack &q : qAsConst(packs)) {
            if (q.id == p.id && q.hash == p.hash)
                return; // the same pet twice (program folder and dev tree)
            if (q.id == p.id && !p.synced && !q.synced)
                return; // own copies: built-in before the user's
        }
        packs << p;
    };
    auto scanRoot = [&](const QString &root, bool builtIn, bool synced = false) {
        if (!QDir(root).exists())
            return;
        if (looksLikePack(root)) { // an old-style flat folder of strips
            PetPack p = inspect(root, builtIn);
            if (!QFileInfo::exists(QDir(root).filePath("pet.json")))
            {
                p.id = defaultId();
                p.name = QStringLiteral("小橘");
            }
            add(p);
        }
        const QStringList subs = QDir(root).entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        for (const QString &sub : subs) {
            if (sub.startsWith('.'))
                continue; // .synced, temporary download folders
            const QString dir = QDir(root).filePath(sub);
            if (looksLikePack(dir)) {
                PetPack p = inspect(dir, builtIn);
                p.synced = synced;
                add(p);
            }
        }
    };
    for (const QString &root : builtInRoots)
        scanRoot(root, true);
    if (!userRoot.isEmpty())
        scanRoot(userRoot, false);
    if (!syncedRoot.isEmpty())
        scanRoot(syncedRoot, false, true);
    // the default pet first, then by name
    std::stable_sort(packs.begin(), packs.end(), [](const PetPack &a, const PetPack &b) {
        if ((a.id == defaultId()) != (b.id == defaultId()))
            return a.id == defaultId();
        return a.name < b.name;
    });
    return packs;
}

QString defaultPackDir(const QString &extraDir)
{
    const QList<PetPack> packs = scan(builtInRoots(extraDir), QString());
    if (const PetPack *p = find(packs, defaultId()))
        if (p->usable())
            return p->dir;
    for (const PetPack &p : packs)
        if (p.usable())
            return p.dir;
    return QString();
}

const PetPack *find(const QList<PetPack> &packs, const QString &id, const QString &hash)
{
    const PetPack *fallback = nullptr;
    for (const PetPack &p : packs) {
        if (p.id != id)
            continue;
        if (!hash.isEmpty()) {
            if (p.hash == hash)
                return &p;
            continue;
        }
        if (!p.synced)
            return &p;
        if (!fallback)
            fallback = &p;
    }
    return fallback;
}

QPixmap thumbnail(const PetPack &pack, int size)
{
    const QString file = stripFile(pack.dir, pack.avatar);
    QImageReader reader(file);
    const QSize full = reader.size();
    if (!full.isValid() || full.height() <= 0)
        return QPixmap();
    reader.setClipRect(QRect(0, 0, full.height(), full.height())); // first (square) frame
    QImage frame = reader.read().convertToFormat(QImage::Format_ARGB32);
    if (frame.isNull())
        return QPixmap();
    // crop to the character so it fills the thumbnail
    QRect box;
    for (int y = 0; y < frame.height(); y += 2) {
        const QRgb *line = reinterpret_cast<const QRgb *>(frame.constScanLine(y));
        for (int x = 0; x < frame.width(); x += 2)
            if (qAlpha(line[x]) > 60)
                box |= QRect(x, y, 2, 2);
    }
    if (!box.isEmpty())
        frame = frame.copy(box.adjusted(-8, -8, 8, 8));
    const qreal dpr = QGuiApplication::primaryScreen() ? QGuiApplication::primaryScreen()->devicePixelRatio() : 1.0;
    const int px = qRound(size * dpr);
    QImage out(px, px, QImage::Format_ARGB32_Premultiplied);
    out.fill(Qt::transparent);
    QPainter p(&out);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    const QImage scaled = frame.scaled(px, px, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    p.drawImage((px - scaled.width()) / 2, px - scaled.height(), scaled);
    p.end();
    QPixmap pm = QPixmap::fromImage(out);
    pm.setDevicePixelRatio(dpr);
    return pm;
}

bool check(const QString &dir, QString *report)
{
    QStringList lines;
    const PetPack pack = inspect(dir);
    lines << QStringLiteral("宠物包：%1（id %2）  %3").arg(pack.name, pack.id, QDir::toNativeSeparators(pack.dir));
    if (!pack.author.isEmpty() || !pack.version.isEmpty())
        lines << QStringLiteral("作者 %1  版本 %2").arg(pack.author, pack.version);
    if (!QFileInfo::exists(QDir(dir).filePath("pet.json")))
        lines << QStringLiteral("[提示] 没有 pet.json：名字和 id 用文件夹名，几何参数用默认值（512 帧、脚底 480）");
    if (!pack.manifestError.isEmpty())
        lines << QStringLiteral("[错误] %1").arg(pack.manifestError);

    // geometry from pet.json, in the art's own pixels
    double size = 512, feet = 480;
    bool pixelArt = false;
    int grid = 64;
    QFile manifest(QDir(dir).filePath("pet.json"));
    if (manifest.open(QIODevice::ReadOnly)) {
        const QJsonObject o = QJsonDocument::fromJson(manifest.readAll()).object();
        const QJsonObject frame = o.value("frame").toObject();
        size = frame.value("size").toDouble(512);
        feet = frame.value("feet").toDouble(480 * size / 512);
        pixelArt = o.value("pixelArt").toBool();
        grid = qBound(8, o.value("pixelGrid").toInt(64), 512);
    }
    if (pixelArt) {
        lines << QStringLiteral("像素风：每帧 %1×%1 个像素格（每格 %2 像素）；屏幕上按整数倍放大，不做平滑")
                     .arg(grid)
                     .arg(size / grid, 0, 'g', 3);
        if (int(size) % grid != 0)
            lines << QStringLiteral("[警告] 帧尺寸 %1 不是 pixelGrid %2 的整数倍").arg(size).arg(grid);
    }

    lines << QString() << QStringLiteral("动作            帧数  帧尺寸     脚底偏差");
    static const QStringList airborne{"jump", "fall", "dangle", "pounce", "roll", "happy", "surprised", "run"}; // hop or fly
    static const QRegularExpression framesInName(QStringLiteral("^(.+)_(\\d+)$"));
    int warnings = 0;
    qint64 totalBytes = 0;
    const QStringList files = QDir(dir).entryList({"*.png"}, QDir::Files, QDir::Name);
    for (const QString &f : files) {
        const QString action = actionOf(f);
        if (action.isEmpty())
            continue;
        const QString path = QDir(dir).filePath(f);
        totalBytes += QFileInfo(path).size();
        QImage strip(path);
        if (strip.isNull()) {
            lines << QStringLiteral("%1 [错误] 不是有效的 PNG").arg(f);
            ++warnings;
            continue;
        }
        int count = qMax(1, strip.width() / qMax(1, strip.height()));
        const auto m = framesInName.match(QFileInfo(f).completeBaseName());
        if (m.hasMatch() && m.captured(2).toInt() > 0)
            count = m.captured(2).toInt();
        const int fw = strip.width() / count;
        QString note;
        if (strip.width() % count != 0 || (!m.hasMatch() && strip.width() % strip.height() != 0)) {
            note += QStringLiteral(" [警告] 宽度不能整除帧数");
            ++warnings;
        }
        if (qAbs(fw - strip.height()) > 1) {
            note += QStringLiteral(" [警告] 帧不是正方形");
            ++warnings;
        }
        if (qAbs(strip.height() - size) > 1) {
            note += QStringLiteral(" [警告] 帧高 %1，pet.json 写的是 %2").arg(strip.height()).arg(size);
            ++warnings;
        }
        // pixel art: every grid cell one colour (else it was drawn or scaled off the grid)
        if (pixelArt && int(size) % grid == 0 && strip.height() == int(size)) {
            const QImage img = strip.convertToFormat(QImage::Format_ARGB32);
            const int cell = int(size) / grid;
            int cells = 0, mixed = 0;
            for (int cy = 0; cy + cell <= img.height(); cy += cell)
                for (int cx = 0; cx + cell <= img.width(); cx += cell) {
                    const QRgb first = img.pixel(cx, cy);
                    bool same = true;
                    for (int y = cy; y < cy + cell && same; ++y)
                        for (int x = cx; x < cx + cell && same; ++x) {
                            const QRgb px = img.pixel(x, y);
                            same = qAbs(qAlpha(px) - qAlpha(first)) < 16
                                   && (qAlpha(px) < 16
                                       || (qAbs(qRed(px) - qRed(first)) < 16 && qAbs(qGreen(px) - qGreen(first)) < 16
                                           && qAbs(qBlue(px) - qBlue(first)) < 16));
                        }
                    if (qAlpha(first) > 0 || !same) {
                        ++cells;
                        mixed += !same;
                    }
                }
            if (cells > 0 && mixed * 100 > cells * 3) {
                note += QStringLiteral(" [警告] %1% 的像素格里颜色不一致（没对齐网格或被平滑缩放过）").arg(mixed * 100 / cells);
                ++warnings;
            }
        }
        // lowest opaque row of each frame vs the baseline (grounded actions only)
        QString drift = QStringLiteral("-");
        if (!airborne.contains(action)) {
            const QImage img = strip.convertToFormat(QImage::Format_ARGB32);
            int worst = 0;
            for (int i = 0; i < count; ++i) {
                int bottom = -1;
                for (int y = img.height() - 1; y >= 0 && bottom < 0; --y) {
                    const QRgb *line = reinterpret_cast<const QRgb *>(img.constScanLine(y));
                    for (int x = i * fw; x < (i + 1) * fw; ++x)
                        if (qAlpha(line[x]) > 128 && !(qGreen(line[x]) > 150 && qGreen(line[x]) > qRed(line[x]) + 60)) {
                            bottom = y;
                            break;
                        }
                }
                if (bottom >= 0 && qAbs(bottom - int(feet)) > qAbs(worst))
                    worst = bottom - int(feet);
            }
            drift = QStringLiteral("%1%2 px").arg(worst > 0 ? "+" : "").arg(worst);
            if (qAbs(worst) > size / 25.0) { // ~20 px on 512 frames
                note += QStringLiteral(" [警告] 脚底离基准线较远");
                ++warnings;
            }
        }
        lines << QStringLiteral("%1 %2  %3x%4  %5%6")
                     .arg(action, -15)
                     .arg(count, 4)
                     .arg(fw)
                     .arg(strip.height(), -5)
                     .arg(drift, -9)
                     .arg(note);
    }

    lines << QString();
    if (pack.missingRequired.isEmpty())
        lines << QStringLiteral("必需动作：齐全（%1）").arg(requiredActions().join(", "));
    else
        lines << QStringLiteral("[错误] 缺少必需动作：%1").arg(pack.missingRequired.join(", "));
    if (!pack.missingRecommended.isEmpty())
        lines << QStringLiteral("[提示] 缺少推荐动作（会用相近动作代替）：%1").arg(pack.missingRecommended.join(", "));
    QStringList missingOptional;
    for (const QString &a : optionalActions())
        if (!pack.actions.contains(a))
            missingOptional << a;
    if (!missingOptional.isEmpty())
        lines << QStringLiteral("[提示] 缺少可选动作：%1").arg(missingOptional.join(", "));

    // contact points for playing with other pets (face to cheek, paw to paw)
    {
        SpriteKitten art;
        art.load(dir, 512, 1.0);
        const double k = size / 512.0;
        lines << QString() << QStringLiteral("接触点（和别的宠物一起玩时对齐用，单位是原图像素，朝右）：");
        const struct { const char *point; const char *name; const char *action; } points[] = {
            {"nose", "鼻尖", "nuzzle"}, {"paw", "击掌的爪子", "high_five"}, {"cheek", "右脸颊（正面坐着，画面右侧，被蹭的地方）", nullptr},
            {"cheekLeft", "左脸颊（画面左侧）", nullptr}, {"spout", "洒水壶的壶嘴（浇花时水从这里流出）", "water"},
            {"hold", "收获时两爪之间（摘到的东西放在这里）", "harvest"}};
        bool anyMissing = false;
        for (const auto &pt : points) {
            const QString point = QString::fromLatin1(pt.point);
            if ((point == "spout" && !pack.actions.contains("water")) || (point == "hold" && !pack.actions.contains("harvest")))
                continue; // only with the optional "water" / "harvest" action
            const QPointF a = art.anchor(point) / art.displaySize() * 512.0; // from the feet, 512 units
            const bool left = point == "cheekLeft"; // a distance from the centre towards the left
            const QPointF xy(((left ? -a.x() : a.x()) + 256) * k, (a.y() + feet / k) * k);
            const QString source = art.anchorSource(point);
            const QString from = source == "pet.json" ? QStringLiteral("pet.json")
                                 : source == "measured" ? QStringLiteral("从图里量出")
                                                        : QStringLiteral("估计值");
            QString note;
            if (a.x() < 0 || xy.y() < 0 || xy.y() > feet) {
                note = left ? QStringLiteral(" [警告] 位置不对：应该在中线左边、脚底以上")
                            : QStringLiteral(" [警告] 位置不对：应该在身体前方（右边）、脚底以上");
                ++warnings;
            }
            lines << QStringLiteral("  %1 \"%2\": [%3, %4]（%5）%6")
                         .arg(QString::fromUtf8(pt.name), point)
                         .arg(qRound(xy.x()))
                         .arg(qRound(xy.y()))
                         .arg(from, note);
            if (pt.action && source != "pet.json" && pack.actions.contains(QString::fromLatin1(pt.action)))
                anyMissing = true;
        }
        if (anyMissing)
            lines << QStringLiteral("[提示] 有 nuzzle / high_five 动作时，建议在 pet.json 的 \"anchors\" 里写明接触点"
                                    "（见 docs/pet-design.md），量出来的不一定准");
    }

    if (totalBytes > 40LL * 1024 * 1024) {
        lines << QStringLiteral("[警告] 图片共 %1 MB，偏大（建议 40 MB 以内，方便以后在电脑之间同步）")
                     .arg(totalBytes / 1048576.0, 0, 'f', 1);
        ++warnings;
    }
    lines << QStringLiteral("结论：%1，%2 条警告")
                 .arg(pack.usable() ? QStringLiteral("可以使用") : QStringLiteral("还不能使用"))
                 .arg(warnings);
    if (report)
        *report = lines.join('\n');
    return pack.usable();
}

} // namespace PetPacks
