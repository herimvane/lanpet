#include "Courier.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "Ux.h"

#include <QApplication>
#include <QBuffer>
#include <QClipboard>
#include <QComboBox>
#include <QDebug>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QImage>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QMimeData>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScreen>
#include <QSettings>
#include <QStandardPaths>
#include <QTimeEdit>
#include <QTimer>
#include <QUrl>
#include <QUuid>
#include <QVBoxLayout>

#include <algorithm>
#include <memory>
#include <QVBoxLayout>

namespace {
const int kMaxText = 20000;
const qint64 kMaxImageBytes = 3 * 1024 * 1024;

QJsonObject refuse(const char *reason) { return {{"type", "reject"}, {"reason", reason}}; }

bool looksLikeLink(const QString &text)
{
    const QString t = text.trimmed();
    if (t.contains(QRegularExpression("\\s")))
        return false;
    const QUrl url(t, QUrl::StrictMode);
    return url.isValid() && (url.scheme() == "http" || url.scheme() == "https") && !url.host().isEmpty();
}

QString clockText(const QDateTime &utc)
{
    const QDateTime local = utc.toLocalTime();
    if (local.date() == QDate::currentDate())
        return local.toString("HH:mm");
    if (local.date() == QDate::currentDate().addDays(1))
        return QStringLiteral("明天 ") + local.toString("HH:mm");
    return local.toString("M月d日 HH:mm");
}
bool validRepeat(const QString &repeat, int minEvery); // (reminders, below)
QString repeatText(const QString &repeat);
} // namespace

Courier::Courier(PeerLink *link, Discovery *discovery, QSettings *settings, QObject *parent)
    : QObject(parent)
    , m_link(link)
    , m_discovery(discovery)
    , m_settings(settings)
{
    connect(&m_tick, &QTimer::timeout, this, &Courier::checkReminders);
}

QString Courier::peerName(const QString &id) const
{
    PeerInfo peer;
    return m_discovery->find(id, &peer) ? peer.name : QStringLiteral("对方");
}

void Courier::present(QWidget *toast, int autoCloseMs)
{
    if (m_collect) {
        m_collect->append(toast);
        return;
    }
    Ux::showToast(static_cast<Ux::CardDialog *>(toast), autoCloseMs);
}

QList<QWidget *> Courier::previewToasts()
{
    QList<QWidget *> out;
    m_collect = &out;
    showNudge(QString(), QStringLiteral("书房电脑"), QStringLiteral("吃饭啦！"));
    showSnapAsk(QString(), QStringLiteral("前台电脑"), QStringLiteral("打印机报错的那个窗口，截给我看看"));
    showClip(QStringLiteral("UOS 笔记本"), {{"kind", "text"},
                                           {"text", QStringLiteral("会议纪要：\n1. 周五前提交报表\n2. 下周一评审设计稿")}});
    showClip(QStringLiteral("书房电脑"), {{"kind", "link"}, {"text", "https://www.example.com/docs/lanpet"}});
    QImage img(640, 400, QImage::Format_RGB32);
    {
        QPainter ip(&img);
        QLinearGradient g(0, 0, 640, 400);
        g.setColorAt(0, QColor("#F4A259"));
        g.setColorAt(1, QColor("#6FA8DC"));
        ip.fillRect(img.rect(), g);
    }
    QByteArray png;
    QBuffer buf(&png);
    buf.open(QIODevice::WriteOnly);
    img.save(&buf, "PNG");
    showClip(QStringLiteral("书房电脑"), {{"kind", "image"}, {"data", QString::fromLatin1(png.toBase64())}});
    fire({QString(), QStringLiteral("该喝水啦～"), QString(), QDateTime::currentDateTimeUtc(), QString()});
    fire({QString(), QStringLiteral("三点开会，记得带报表"), QStringLiteral("书房电脑"),
          QDateTime::currentDateTimeUtc().addSecs(-20 * 60), QString()});
    fire({QString(), QStringLiteral("起来活动一下"), QString(), QDateTime::currentDateTimeUtc(), QStringLiteral("every:60")});
    openReminderDialog();
    const QList<Reminder> saved = m_reminders;
    const QDateTime now = QDateTime::currentDateTimeUtc();
    m_reminders = {{"a", QStringLiteral("起来活动一下"), QString(), now.addSecs(25 * 60), QStringLiteral("every:60")},
                   {"b", QStringLiteral("站会"), QString(), now.addSecs(16 * 3600), QStringLiteral("weekdays")},
                   {"c", QStringLiteral("三点开会，记得带报表"), QStringLiteral("书房电脑"), now.addSecs(3 * 3600), QString()}};
    openReminderList();
    m_reminders = saved;
    m_collect = nullptr;
    return out;
}

// ---------------------------------------------------------------------------
// Nudge ("叫一下")

void Courier::nudge(const QString &peerId, const QString &text)
{
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer)) {
        emit notify(QStringLiteral("对方现在不在线。"));
        return;
    }
    const QJsonObject msg{{"type", "nudge"}, {"from", m_selfName}, {"text", text.left(60)}};
    const QString name = peer.name;
    m_link->request(peer.hostPort(), peerId, msg, 5000, [this, name](bool ok, const QJsonObject &r) {
        if (ok && r.value("type").toString() == "ok")
            emit notify(QStringLiteral("已经喊了 %1").arg(name));
        else
            emit notify(QStringLiteral("%1 没收到（%2）").arg(name, ok ? r.value("reason").toString() : QStringLiteral("没有应答")));
    });
    qInfo().noquote() << "courier: nudged" << name << ":" << text;
}

void Courier::askSnapshot(const QString &peerId, const QString &text)
{
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer)) {
        emit notify(QStringLiteral("对方现在不在线。"));
        return;
    }
    const QJsonObject msg{{"type", "snap-ask"}, {"from", m_selfName}, {"text", text.left(60)}};
    const QString name = peer.name;
    m_link->request(peer.hostPort(), peerId, msg, 5000, [this, name](bool ok, const QJsonObject &r) {
        if (ok && r.value("type").toString() == "ok")
            emit notify(QStringLiteral("已经请 %1 截图了，截好后宠物会送过来").arg(name));
        else if (ok && r.value("reason").toString() == "unknown type")
            emit notify(QStringLiteral("%1 的 lanpet 版本较旧，还不能请他截图").arg(name));
        else
            emit notify(QStringLiteral("%1 没收到（%2）").arg(name, ok ? r.value("reason").toString() : QStringLiteral("没有应答")));
    });
    qInfo().noquote() << "courier: asked" << name << "for a screenshot :" << text;
}

void Courier::showSnapAsk(const QString &fromId, const QString &fromName, const QString &text)
{
    Ux::CardDialog *t = Ux::toast(QStringLiteral("「%1」请你截个图").arg(fromName),
                                  QStringLiteral("你来选截哪里，截好后宠物送过去"));
    if (!text.trimmed().isEmpty()) {
        auto *big = new QLabel(text);
        big->setObjectName("big");
        big->setWordWrap(true);
        t->body()->addWidget(big);
    }
    QPushButton *no = t->addButton(QStringLiteral("不方便"), Ux::CardDialog::Role::Secondary);
    connect(no, &QPushButton::clicked, t, [this, t, fromId] {
        if (!fromId.isEmpty())
            nudge(fromId, QStringLiteral("现在不方便截图～"));
        t->close();
    });
    QPushButton *yes = t->addButton(QStringLiteral("去截图"), Ux::CardDialog::Role::Primary);
    connect(yes, &QPushButton::clicked, t, [this, t, fromId, fromName, text] {
        t->close();
        emit snapshotAsked(fromId, fromName, text);
    });
    if (!m_collect)
        QApplication::beep();
    present(t); // stays until answered
}

void Courier::showNudge(const QString &fromId, const QString &fromName, const QString &text)
{
    Ux::CardDialog *t = Ux::toast(QStringLiteral("「%1」喊你").arg(fromName));
    auto *big = new QLabel(text);
    big->setObjectName("big");
    big->setWordWrap(true);
    t->body()->addWidget(big);
    QPushButton *gotIt = t->addButton(QStringLiteral("知道了"), Ux::CardDialog::Role::Secondary);
    connect(gotIt, &QPushButton::clicked, t, &QDialog::close);
    if (!text.startsWith(QStringLiteral("马上来"))) { // don't invite an endless back-and-forth
        QPushButton *coming = t->addButton(QStringLiteral("马上来"), Ux::CardDialog::Role::Primary);
        connect(coming, &QPushButton::clicked, t, [this, t, fromId] {
            nudge(fromId, QStringLiteral("马上来！"));
            t->close();
        });
    }
    if (!m_collect)
        QApplication::beep();
    present(t, 60000);
}

// ---------------------------------------------------------------------------
// Clipboard

void Courier::sendClipboard(const QString &peerId, bool askFirst)
{
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer)) {
        emit notify(QStringLiteral("对方现在不在线。"));
        return;
    }
    const QMimeData *md = QGuiApplication::clipboard()->mimeData();
    QJsonObject clip;
    QImage image;
    QString text;
    if (md && md->hasImage()) {
        image = qvariant_cast<QImage>(md->imageData());
    }
    if (!image.isNull()) {
        if (qMax(image.width(), image.height()) > 2560)
            image = image.scaled(2560, 2560, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QByteArray bytes;
        QBuffer buf(&bytes);
        buf.open(QIODevice::WriteOnly);
        image.save(&buf, "PNG");
        QString format = "png";
        if (bytes.size() > kMaxImageBytes) { // big photos: JPEG keeps them small enough
            bytes.clear();
            buf.seek(0);
            image.save(&buf, "JPG", 85);
            format = "jpg";
        }
        if (bytes.size() > kMaxImageBytes) {
            emit notify(QStringLiteral("图片太大了，请用“发送文件”。"));
            return;
        }
        clip = {{"kind", "image"}, {"format", format}, {"data", QString::fromLatin1(bytes.toBase64())},
                {"w", image.width()}, {"h", image.height()}};
    } else if (md && md->hasText() && !md->text().trimmed().isEmpty()) {
        text = md->text().left(kMaxText);
        clip = {{"kind", looksLikeLink(text) ? "link" : "text"}, {"text", text}};
    } else {
        emit notify(QStringLiteral("剪贴板是空的，先复制一段文字、一个链接或一张图片吧。"));
        return;
    }

    if (askFirst) { // the clipboard might hold a password: show what is about to leave
        Ux::CardDialog d(QStringLiteral("把剪贴板发给「%1」？").arg(peer.name),
                         QStringLiteral("确认里面没有密码等不想发出去的内容。"));
        if (!image.isNull()) {
            auto *thumb = new QLabel;
            thumb->setPixmap(QPixmap::fromImage(image.scaled(320, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
            thumb->setAlignment(Qt::AlignCenter);
            d.body()->addWidget(thumb);
        } else {
            auto *preview = new QPlainTextEdit(text.left(2000));
            preview->setReadOnly(true);
            preview->setFixedHeight(qMin(140, 34 + 20 * qMin(text.count('\n') + 1, 6)));
            d.body()->addWidget(preview);
        }
        QPushButton *cancel = d.addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
        QPushButton *ok = d.addButton(QStringLiteral("发送"), Ux::CardDialog::Role::Primary);
        connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
        connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
        if (d.exec() != QDialog::Accepted)
            return;
    }

    sendClip(peerId, clip);
}

void Courier::sendClip(const QString &peerId, const QJsonObject &clip)
{
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer))
        return;
    const QJsonObject msg{{"type", "clip"}, {"from", m_selfName}, {"clip", clip}};
    const QString name = peer.name;
    m_link->request(peer.hostPort(), peerId, msg, 20000, [this, name](bool ok, const QJsonObject &r) {
        if (ok && r.value("type").toString() == "ok")
            emit notify(QStringLiteral("剪贴板已经送到 %1").arg(name));
        else
            emit notify(QStringLiteral("%1 没收到（%2）").arg(name, ok ? r.value("reason").toString() : QStringLiteral("没有应答")));
    });
    qInfo().noquote() << "courier: sent clipboard (" + clip.value("kind").toString() + ") to" << name;
}

void Courier::showClip(const QString &fromName, const QJsonObject &clip)
{
    const QString kind = clip.value("kind").toString();

    if (kind == "image") {
        QImage image;
        image.loadFromData(QByteArray::fromBase64(clip.value("data").toString().toLatin1()));
        if (image.isNull())
            return;
        Ux::CardDialog *t = Ux::toast(QStringLiteral("「%1」送来一张图片").arg(fromName),
                                      QStringLiteral("%1 × %2").arg(image.width()).arg(image.height()));
        auto *thumb = new QLabel;
        thumb->setPixmap(QPixmap::fromImage(image.scaled(340, 220, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        thumb->setAlignment(Qt::AlignCenter);
        t->body()->addWidget(thumb);
        QPushButton *save = t->addButton(QStringLiteral("另存为…"), Ux::CardDialog::Role::Secondary);
        QPushButton *copy = t->addButton(QStringLiteral("复制图片"), Ux::CardDialog::Role::Primary);
        connect(save, &QPushButton::clicked, t, [t, image] {
            const QString dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
            const QString suggested = QDir(dir).filePath(
                QStringLiteral("lanpet-%1.png").arg(QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss")));
            const QString path = QFileDialog::getSaveFileName(nullptr, QStringLiteral("保存图片"), suggested,
                                                              QStringLiteral("图片 (*.png *.jpg)"));
            if (!path.isEmpty() && image.save(path))
                t->close();
        });
        connect(copy, &QPushButton::clicked, t, [t, copy, image] {
            QGuiApplication::clipboard()->setImage(image);
            copy->setText(QStringLiteral("已复制 ✓"));
            QTimer::singleShot(700, t, &QDialog::close);
        });
        present(t);
        return;
    }

    const QString text = clip.value("text").toString().left(kMaxText);
    if (text.isEmpty())
        return;
    if (kind == "link" && looksLikeLink(text)) {
        Ux::CardDialog *t = Ux::toast(QStringLiteral("「%1」送来一个链接").arg(fromName),
                                      QStringLiteral("确认是认识的网址再打开。"));
        auto *url = new QLabel(text.trimmed());
        url->setWordWrap(true);
        url->setTextInteractionFlags(Qt::TextSelectableByMouse);
        url->setObjectName("link");
        t->body()->addWidget(url);
        QPushButton *copy = t->addButton(QStringLiteral("复制"), Ux::CardDialog::Role::Secondary);
        QPushButton *open = t->addButton(QStringLiteral("打开"), Ux::CardDialog::Role::Primary);
        const QString link = text.trimmed();
        connect(copy, &QPushButton::clicked, t, [t, link] {
            QGuiApplication::clipboard()->setText(link);
            t->close();
        });
        connect(open, &QPushButton::clicked, t, [t, link] {
            QDesktopServices::openUrl(QUrl(link, QUrl::StrictMode));
            t->close();
        });
        present(t);
        return;
    }

    Ux::CardDialog *t = Ux::toast(QStringLiteral("「%1」送来一段文字").arg(fromName),
                                  QStringLiteral("%1 字").arg(text.size()));
    if (text.count('\n') < 8 && text.size() <= 300) { // short: plain selectable text, no box
        auto *label = new QLabel(text);
        label->setWordWrap(true);
        label->setTextInteractionFlags(Qt::TextSelectableByMouse);
        t->body()->addWidget(label);
    } else { // long: scrollable box
        auto *view = new QPlainTextEdit(text);
        view->setReadOnly(true);
        view->setFixedHeight(180);
        t->body()->addWidget(view);
    }
    QPushButton *close = t->addButton(QStringLiteral("关闭"), Ux::CardDialog::Role::Secondary);
    QPushButton *copy = t->addButton(QStringLiteral("复制"), Ux::CardDialog::Role::Primary);
    connect(close, &QPushButton::clicked, t, &QDialog::close);
    connect(copy, &QPushButton::clicked, t, [t, copy, text] {
        QGuiApplication::clipboard()->setText(text);
        copy->setText(QStringLiteral("已复制 ✓"));
        QTimer::singleShot(700, t, &QDialog::close);
    });
    present(t);
}

// ---------------------------------------------------------------------------
// Incoming

QJsonObject Courier::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    PeerInfo peer;
    const QString from = m_discovery->find(senderId, &peer) ? peer.name : message.value("from").toString().left(24);

    if (type == "nudge") {
        // at most 3 calls per 10 seconds from one computer
        QList<qint64> &recent = m_recentNudges[senderId];
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        while (!recent.isEmpty() && now - recent.first() > 10000)
            recent.removeFirst();
        if (recent.size() >= 3)
            return refuse("too many calls");
        recent << now;
        const QString text = message.value("text").toString().left(60);
        if (text.trimmed().isEmpty())
            return refuse("empty");
        qInfo().noquote() << "courier: nudge from" << from << ":" << text;
        QTimer::singleShot(0, this, [this, senderId, from, text] { showNudge(senderId, from, text); });
        emit petReact(QStringLiteral("%1 喊你：%2").arg(from, text));
        return {{"type", "ok"}};
    }

    if (type == "snap-ask") {
        // at most 2 asks a minute from one computer
        QList<qint64> &recent = m_recentNudges["snap:" + senderId];
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        while (!recent.isEmpty() && now - recent.first() > 60000)
            recent.removeFirst();
        if (recent.size() >= 2)
            return refuse("too many asks");
        recent << now;
        const QString text = message.value("text").toString().left(60);
        qInfo().noquote() << "courier: screenshot asked by" << from << ":" << text;
        QTimer::singleShot(0, this, [this, senderId, from, text] { showSnapAsk(senderId, from, text); });
        emit petReact(QStringLiteral("%1 想请你截个图").arg(from));
        return {{"type", "ok"}};
    }

    if (type == "clip") {
        const QJsonObject clip = message.value("clip").toObject();
        const QString kind = clip.value("kind").toString();
        if (kind != "text" && kind != "link" && kind != "image")
            return refuse("bad clip");
        if (kind == "image" && clip.value("data").toString().size() > kMaxImageBytes * 4 / 3 + 16)
            return refuse("too big");
        qInfo().noquote() << "courier: clipboard (" + kind + ") from" << from;
        QTimer::singleShot(0, this, [this, from, clip] { showClip(from, clip); });
        emit petReact(QStringLiteral("%1 送来了剪贴板～").arg(from));
        return {{"type", "ok"}};
    }

    if (type == "reminder") {
        const QString text = message.value("text").toString().left(100);
        const QDateTime when = QDateTime::fromString(message.value("when").toString(), Qt::ISODate).toUTC();
        const QDateTime now = QDateTime::currentDateTimeUtc();
        const QString repeat = message.value("repeat").toString();
        if (text.trimmed().isEmpty() || !when.isValid() || when > now.addDays(30) || m_reminders.size() >= 100
            || !validRepeat(repeat, 15))
            return refuse("bad reminder");
        addReminder({QUuid::createUuid().toString().mid(1, 36), text, from, when, repeat});
        emit notify(QStringLiteral("「%1」给你设了一个提醒：%2%3")
                        .arg(from, clockText(when), repeat.isEmpty() ? QString() : QStringLiteral("，") + repeatText(repeat)));
        return {{"type", "ok"}};
    }
    return refuse("unknown type");
}

// ---------------------------------------------------------------------------
// Reminders
//
// A reminder has a time and, optionally, a repeat: "daily", "weekdays" (Mon-Fri) or
// "every:N" (every N minutes). When one is due the own pet brings it: it comes over to
// where the user is, waves and says it, and the card appears next to it (see main: the pet's
// bringReminder / reminderArrived). If the pet can't come within a minute (it is out and its
// host is gone, say), the card shows in the corner as before.

namespace {
const int kPetGraceMs = 60000; // how long the pet may take to come before the card shows anyway

bool validRepeat(const QString &repeat, int minEvery)
{
    if (repeat.isEmpty() || repeat == "daily" || repeat == "weekdays")
        return true;
    if (!repeat.startsWith("every:"))
        return false;
    const int n = repeat.mid(6).toInt();
    return n >= minEvery && n <= 24 * 60;
}

// the next time after `now` (UTC), stepping from `when` by the repeat
QDateTime nextTime(const QDateTime &when, const QString &repeat, const QDateTime &now)
{
    QDateTime t = when.toLocalTime();
    const QDateTime localNow = now.toLocalTime();
    if (repeat.startsWith("every:")) {
        const qint64 step = qMax(1, repeat.mid(6).toInt()) * 60;
        const qint64 behind = t.secsTo(localNow);
        t = t.addSecs((behind / step + 1) * step);
    } else {
        do {
            t = t.addDays(1);
        } while (t <= localNow || (repeat == "weekdays" && t.date().dayOfWeek() > 5));
    }
    return t.toUTC();
}

QString repeatText(const QString &repeat)
{
    if (repeat == "daily")
        return QStringLiteral("每天");
    if (repeat == "weekdays")
        return QStringLiteral("工作日（周一至周五）");
    if (repeat.startsWith("every:")) {
        const int n = repeat.mid(6).toInt();
        return n % 60 ? QStringLiteral("每隔 %1 分钟").arg(n) : QStringLiteral("每隔 %1 小时").arg(n / 60);
    }
    return QString();
}
} // namespace

void Courier::restore()
{
    const int n = m_settings->beginReadArray("reminders");
    for (int i = 0; i < n; ++i) {
        m_settings->setArrayIndex(i);
        Reminder r{m_settings->value("id").toString(), m_settings->value("text").toString(),
                   m_settings->value("from").toString(),
                   QDateTime::fromString(m_settings->value("when").toString(), Qt::ISODate).toUTC(),
                   m_settings->value("repeat").toString()};
        if (!r.id.isEmpty() && r.when.isValid() && validRepeat(r.repeat, 1))
            m_reminders << r;
    }
    m_settings->endArray();
    if (!m_reminders.isEmpty())
        qInfo().noquote() << "courier:" << m_reminders.size() << "reminder(s) pending";
    m_tick.start(5000);
    QTimer::singleShot(2000, this, &Courier::checkReminders); // ones missed while lanpet was off
}

void Courier::addReminder(const Reminder &r)
{
    m_reminders << r;
    saveReminders();
    qInfo().noquote() << "courier: reminder at" << r.when.toLocalTime().toString("HH:mm:ss") << ":" << r.text
                      << (r.repeat.isEmpty() ? "" : "(repeat " + r.repeat + ")")
                      << (r.fromName.isEmpty() ? "" : "(from " + r.fromName + ")");
    emit remindersChanged();
}

void Courier::saveReminders()
{
    m_settings->remove("reminders");
    m_settings->beginWriteArray("reminders", m_reminders.size());
    for (int i = 0; i < m_reminders.size(); ++i) {
        m_settings->setArrayIndex(i);
        m_settings->setValue("id", m_reminders[i].id);
        m_settings->setValue("text", m_reminders[i].text);
        m_settings->setValue("from", m_reminders[i].fromName);
        m_settings->setValue("when", m_reminders[i].when.toString(Qt::ISODate));
        m_settings->setValue("repeat", m_reminders[i].repeat);
    }
    m_settings->endArray();
    m_settings->sync();
}

void Courier::removeReminder(const QString &id)
{
    for (int i = m_reminders.size() - 1; i >= 0; --i)
        if (m_reminders[i].id == id)
            m_reminders.removeAt(i);
    saveReminders();
    emit remindersChanged();
    qInfo().noquote() << "courier: reminder removed" << id;
}

void Courier::checkReminders()
{
    const QDateTime now = QDateTime::currentDateTimeUtc();
    QList<Reminder> due;
    for (int i = m_reminders.size() - 1; i >= 0; --i) {
        Reminder &r = m_reminders[i];
        if (r.when > now)
            continue;
        due.prepend(r);
        if (r.repeat.isEmpty()) {
            m_reminders.removeAt(i);
        } else { // missed ones while lanpet was off come once, then it goes on as usual
            r.when = nextTime(r.when, r.repeat, now);
            qInfo().noquote() << "courier: reminder repeats, next at" << clockText(r.when) << ":" << r.text;
        }
    }
    if (due.isEmpty())
        return;
    saveReminders();
    emit remindersChanged();
    for (const Reminder &r : qAsConst(due))
        fire(r);
}

void Courier::fire(const Reminder &r)
{
    qInfo().noquote() << "courier: reminder fired:" << r.text;
    if (m_collect) { // preview
        showReminderCard(r, QPoint());
        return;
    }
    // the pet brings it; the card shows in the corner if it can't come in time
    const QString token = QUuid::createUuid().toString().mid(1, 8);
    m_waiting.insert(token, r);
    const QString line = r.fromName.isEmpty() ? QStringLiteral("提醒你：%1").arg(r.text)
                                              : QStringLiteral("%1 让我提醒你：%2").arg(r.fromName, r.text);
    emit bringReminder(token, line);
    QTimer::singleShot(kPetGraceMs, this, [this, token] {
        if (!m_waiting.contains(token))
            return;
        qInfo().noquote() << "courier: the pet did not come, reminder card in the corner";
        showReminderCard(m_waiting.take(token), QPoint());
        emit reminderClosed(token); // (the pet need not come any more)
    });
}

bool Courier::reminderWaiting(const QString &token) const
{
    return m_waiting.contains(token);
}

void Courier::petArrived(const QString &token, const QPoint &near)
{
    if (!m_waiting.contains(token))
        return;
    showReminderCard(m_waiting.take(token), near, token);
}

void Courier::showReminderCard(const Reminder &r, const QPoint &near, const QString &token)
{
    const qint64 lateMin = r.when.secsTo(QDateTime::currentDateTimeUtc()) / 60;
    const QString title = r.fromName.isEmpty() ? QStringLiteral("提醒") : QStringLiteral("「%1」提醒你").arg(r.fromName);
    QString subtitle = lateMin >= 2 ? QStringLiteral("本该在 %1 提醒（当时 lanpet 没在运行）").arg(clockText(r.when))
                                    : QString();
    if (!r.repeat.isEmpty())
        subtitle = (subtitle.isEmpty() ? QString() : subtitle + QStringLiteral("；")) + repeatText(r.repeat) + QStringLiteral("提醒");
    Ux::CardDialog *t = Ux::toast(title, subtitle);
    auto *big = new QLabel(r.text);
    big->setObjectName("big");
    big->setWordWrap(true);
    t->body()->addWidget(big);
    if (!r.repeat.isEmpty()) {
        QPushButton *stop = t->addButton(QStringLiteral("以后不再提醒"), Ux::CardDialog::Role::Secondary);
        const QString id = r.id;
        connect(stop, &QPushButton::clicked, t, [this, t, id] {
            removeReminder(id);
            t->close();
        });
    }
    QPushButton *later = t->addButton(QStringLiteral("10 分钟后再提醒"), Ux::CardDialog::Role::Secondary);
    QPushButton *done = t->addButton(QStringLiteral("知道了"), Ux::CardDialog::Role::Primary);
    connect(later, &QPushButton::clicked, t, [this, t, r] {
        addReminder({QUuid::createUuid().toString().mid(1, 36), r.text, r.fromName,
                     QDateTime::currentDateTimeUtc().addSecs(600), QString()});
        t->close();
    });
    connect(done, &QPushButton::clicked, t, &QDialog::close);
    if (!token.isEmpty())
        connect(t, &QObject::destroyed, this, [this, token] { emit reminderClosed(token); });
    if (m_collect) {
        present(t);
        return;
    }
    QApplication::beep();
    if (near.isNull()) {
        present(t);
        return;
    }
    // next to the pet that brought it
    t->adjustSize();
    t->fitHeight();
    QScreen *screen = QGuiApplication::screenAt(near);
    const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
    QPoint at(near.x() - t->width() / 2, near.y() - t->height());
    at.setX(qBound(area.left(), at.x(), area.right() - t->width()));
    at.setY(qBound(area.top(), at.y(), area.bottom() - t->height()));
    t->move(at);
    t->show();
    qInfo().noquote() << "courier: reminder card shown next to the pet";
}

void Courier::setReminder(const QString &peerId, const QString &text, const QDateTime &when, const QString &repeat)
{
    const QDateTime utc = when.toUTC();
    const QString again = repeat.isEmpty() ? QString() : QStringLiteral("，之后") + repeatText(repeat);
    if (peerId.isEmpty()) {
        addReminder({QUuid::createUuid().toString().mid(1, 36), text, QString(), utc, repeat});
        emit notify(QStringLiteral("好的，%1 提醒你%2：%3").arg(clockText(utc), again, text));
        return;
    }
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer)) {
        emit notify(QStringLiteral("对方现在不在线，提醒没送出去。"));
        return;
    }
    QJsonObject msg{{"type", "reminder"}, {"from", m_selfName}, {"text", text.left(100)},
                    {"when", utc.toString(Qt::ISODate)}};
    if (!repeat.isEmpty())
        msg.insert("repeat", repeat); // (older versions ignore it: they remind once)
    const QString name = peer.name;
    m_link->request(peer.hostPort(), peerId, msg, 5000, [this, name, utc, again](bool ok, const QJsonObject &r) {
        if (ok && r.value("type").toString() == "ok")
            emit notify(QStringLiteral("好的，%1 会提醒 %2%3").arg(clockText(utc), name, again));
        else
            emit notify(QStringLiteral("%1 没收到提醒（%2）").arg(name, ok ? r.value("reason").toString() : QStringLiteral("没有应答")));
    });
    qInfo().noquote() << "courier: reminder for" << name << "at" << clockText(utc) << ":" << text
                      << (repeat.isEmpty() ? "" : "(repeat " + repeat + ")");
}

void Courier::openReminderDialog()
{
    auto *dialog = new Ux::CardDialog(QStringLiteral("设一个提醒"));
    Ux::CardDialog &d = *dialog;
    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(10);

    auto *who = new QComboBox;
    who->addItem(QStringLiteral("我自己"), QString());
    const QList<PeerInfo> peers = m_discovery->peers();
    for (const PeerInfo &peer : peers)
        who->addItem(QStringLiteral("「%1」").arg(peer.name), peer.id);
    form->addRow(QStringLiteral("提醒谁"), who);

    auto *what = new QLineEdit;
    what->setPlaceholderText(QStringLiteral("比如：开会"));
    what->setMaxLength(100);
    auto *chips = new QHBoxLayout;
    chips->setSpacing(6);
    for (const QString &s : {QStringLiteral("喝水"), QStringLiteral("起来活动一下"), QStringLiteral("开会"),
                             QStringLiteral("休息一下眼睛")}) {
        auto *chip = new QPushButton(s);
        chip->setProperty("role", "chip");
        chip->setCursor(Qt::PointingHandCursor);
        connect(chip, &QPushButton::clicked, &d, [what, s] { what->setText(s); });
        chips->addWidget(chip);
    }
    chips->addStretch(1);
    auto *whatBox = new QVBoxLayout;
    whatBox->setSpacing(6);
    whatBox->addWidget(what);
    whatBox->addLayout(chips);
    form->addRow(QStringLiteral("提醒什么"), whatBox);

    // when: one choice: in a while, or at a time of day
    auto *when = new QComboBox;
    for (int m : {10, 20, 30, 60, 120})
        when->addItem(m < 60 ? QStringLiteral("%1 分钟后").arg(m) : QStringLiteral("%1 小时后").arg(m / 60), m);
    when->addItem(QStringLiteral("指定几点…"), -1);
    when->setCurrentIndex(1);
    auto *clock = new QTimeEdit(QTime(QTime::currentTime().hour(), 0).addSecs(3600));
    clock->setDisplayFormat("HH:mm");
    auto *whenRow = new QHBoxLayout;
    whenRow->setSpacing(8);
    whenRow->addWidget(when, 1);
    whenRow->addWidget(clock);
    form->addRow(QStringLiteral("什么时候"), whenRow);

    auto *repeat = new QComboBox;
    repeat->addItem(QStringLiteral("不重复"), QString());
    repeat->addItem(QStringLiteral("每天这个时间"), QStringLiteral("daily"));
    repeat->addItem(QStringLiteral("工作日这个时间（周一至周五）"), QStringLiteral("weekdays"));
    repeat->addItem(QStringLiteral("每隔 30 分钟"), QStringLiteral("every:30"));
    repeat->addItem(QStringLiteral("每隔 1 小时"), QStringLiteral("every:60"));
    repeat->addItem(QStringLiteral("每隔 2 小时"), QStringLiteral("every:120"));
    form->addRow(QStringLiteral("重复"), repeat);
    d.body()->addLayout(form);

    // in plain words, what will happen
    auto *summary = new QLabel;
    summary->setObjectName("hint");
    summary->setWordWrap(true);
    d.body()->addWidget(summary);

    auto firstTime = [when, clock] {
        const int m = when->currentData().toInt();
        if (m > 0)
            return QDateTime::currentDateTime().addSecs(m * 60);
        QDateTime t(QDate::currentDate(), QTime(clock->time().hour(), clock->time().minute()));
        if (t <= QDateTime::currentDateTime())
            t = t.addDays(1);
        return t;
    };
    auto refresh = [=] {
        clock->setVisible(when->currentData().toInt() < 0);
        QDateTime t = firstTime();
        const QString rep = repeat->currentData().toString();
        if (rep == "weekdays")
            while (t.date().dayOfWeek() > 5)
                t = t.addDays(1);
        const QString day = t.date() == QDate::currentDate()            ? QStringLiteral("今天")
                            : t.date() == QDate::currentDate().addDays(1) ? QStringLiteral("明天")
                                                                          : t.toString(QStringLiteral("M月d日"));
        const QString person = who->currentData().toString().isEmpty() ? QStringLiteral("你") : who->currentText();
        QString text = QStringLiteral("%1 %2，宠物会过来提醒%3").arg(day, t.toString("HH:mm"), person);
        if (!rep.isEmpty())
            text += QStringLiteral("；之后%1，直到在\"我的提醒\"里删掉").arg(
                rep == "daily" ? QStringLiteral("每天 %1 都提醒").arg(t.toString("HH:mm"))
                : rep == "weekdays" ? QStringLiteral("周一到周五 %1 都提醒").arg(t.toString("HH:mm"))
                                    : repeatText(rep) + QStringLiteral("提醒一次"));
        summary->setText(text + QStringLiteral("。"));
    };
    connect(when, QOverload<int>::of(&QComboBox::currentIndexChanged), &d, [=](int) { refresh(); });
    connect(repeat, QOverload<int>::of(&QComboBox::currentIndexChanged), &d, [=](int) { refresh(); });
    connect(who, QOverload<int>::of(&QComboBox::currentIndexChanged), &d, [=](int) { refresh(); });
    connect(clock, &QTimeEdit::timeChanged, &d, [=] { refresh(); });
    refresh();

    QPushButton *cancel = d.addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
    QPushButton *ok = d.addButton(QStringLiteral("设好了"), Ux::CardDialog::Role::Primary);
    ok->setEnabled(false);
    connect(what, &QLineEdit::textChanged, &d, [ok](const QString &t) { ok->setEnabled(!t.trimmed().isEmpty()); });
    connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    what->setFocus();
    if (m_collect) { // preview
        what->setText(QStringLiteral("喝水"));
        repeat->setCurrentIndex(4);
        m_collect->append(dialog);
        return;
    }
    std::unique_ptr<Ux::CardDialog> owner(dialog);
    if (d.exec() != QDialog::Accepted)
        return;
    QDateTime t = firstTime();
    const QString rep = repeat->currentData().toString();
    if (rep == "weekdays")
        while (t.date().dayOfWeek() > 5)
            t = t.addDays(1);
    setReminder(who->currentData().toString(), what->text().trimmed(), t, rep);
}

void Courier::openReminderList()
{
    auto *dialog = new Ux::CardDialog(QStringLiteral("我的提醒"), m_reminders.isEmpty() ? QStringLiteral("还没有提醒。")
                                                                                     : QStringLiteral("到点时宠物会过来提醒你。"));
    Ux::CardDialog &d = *dialog;
    QList<Reminder> list = m_reminders;
    std::sort(list.begin(), list.end(), [](const Reminder &a, const Reminder &b) { return a.when < b.when; });
    for (const Reminder &r : list) {
        auto *row = new QHBoxLayout;
        auto *label = new QLabel(QStringLiteral("<b>%1</b>  %2<br><span style='color:#8a8f98'>%3%4</span>")
                                     .arg(clockText(r.when), r.text.toHtmlEscaped(),
                                          r.repeat.isEmpty() ? QStringLiteral("一次") : repeatText(r.repeat),
                                          r.fromName.isEmpty() ? QString()
                                                               : QStringLiteral(" · 「%1」设的").arg(r.fromName.toHtmlEscaped())));
        label->setWordWrap(true);
        row->addWidget(label, 1);
        auto *del = new QPushButton(QStringLiteral("删除"));
        const QString id = r.id;
        connect(del, &QPushButton::clicked, &d, [this, id, label, del] {
            removeReminder(id);
            label->setEnabled(false);
            del->setEnabled(false);
            del->setText(QStringLiteral("已删除"));
        });
        row->addWidget(del);
        d.body()->addLayout(row);
    }
    QPushButton *add = d.addButton(QStringLiteral("新提醒…"), Ux::CardDialog::Role::Secondary);
    QPushButton *close = d.addButton(QStringLiteral("关闭"), Ux::CardDialog::Role::Primary);
    connect(close, &QPushButton::clicked, &d, &QDialog::accept);
    if (m_collect) { // preview
        m_collect->append(dialog);
        return;
    }
    std::unique_ptr<Ux::CardDialog> owner(dialog);
    bool another = false;
    connect(add, &QPushButton::clicked, &d, [&d, &another] {
        another = true;
        d.accept();
    });
    d.exec();
    if (another)
        openReminderDialog();
}
