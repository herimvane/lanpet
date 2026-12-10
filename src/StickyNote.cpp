#include "StickyNote.h"

#include "Emoji.h"
#include "Snapshot.h"
#include "Ux.h"

#include <QPointer>

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QApplication>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QRandomGenerator>
#include <QScreen>
#include <QSettings>
#include <QSet>
#include <QUuid>
#include <QVBoxLayout>

namespace {
const int kShadow = 14;  // transparent margin for the shadow
const int kTapeRoom = 12; // extra room above the paper for the tape
const int kTextWidth = 230;
const int kPhotoWidth = 260; // the print of a screenshot fits in this
const int kPhotoHeight = 190;

const char *kStyle = R"(
    QLabel { background: transparent; color: #4A3427; }
    QLabel#from { color: #9A7B55; font-size: 8.5pt; }
    QLabel#body { font-size: 11pt; }
    QPushButton {
        min-height: 26px; padding: 0 14px; border-radius: 13px; font-weight: 600; font-size: 9pt;
    }
    QPushButton#keep { background: #F08A3C; color: #FFFFFF; border: none; }
    QPushButton#keep:hover { background: #E5772A; }
    QPushButton#reply { background: rgba(255, 255, 255, 140); color: #7A5A48; border: 1px solid #E8CF95; }
    QPushButton#reply:hover { background: rgba(255, 255, 255, 220); }
    QPushButton#close {
        min-height: 22px; max-height: 22px; min-width: 22px; max-width: 22px; padding: 0;
        border-radius: 11px; background: transparent; color: #B59866; border: none; font-size: 12pt; font-weight: 400;
    }
    QPushButton#close:hover { background: rgba(255, 255, 255, 160); color: #4A3427; }
    QPushButton#photo { border: 5px solid #FFFFFF; border-bottom-width: 9px; background: #FFFFFF; padding: 0; border-radius: 2px; }
    QPushButton#photo:hover { border-color: #FFF9E6; background: #FFF9E6; }
)";
} // namespace

// ---------------------------------------------------------------------------
// StickyNote

StickyNote::StickyNote(const QString &fromName, const QString &text, const QDateTime &time, bool canReply,
                       const QString &photoPath, QWidget *parent)
    : QWidget(parent, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::NoDropShadowWindowHint)
    , m_tapeAngle(-6 + QRandomGenerator::global()->bounded(12))
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);
    setStyleSheet(kStyle);
    setWindowTitle(QStringLiteral("lanpet 便签"));

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(kShadow + 16, kShadow + kTapeRoom + 14, kShadow + 20, kShadow + 18);
    outer->setSpacing(8);

    auto *header = new QHBoxLayout;
    const QString when = time.date() == QDate::currentDate() ? time.toString("HH:mm") : time.toString("M月d日 HH:mm");
    auto *from = new QLabel(QStringLiteral("来自 %1 · %2").arg(fromName, when));
    from->setObjectName("from");
    header->addWidget(from, 1);
    auto *close = new QPushButton(QStringLiteral("×"));
    close->setObjectName("close");
    close->setCursor(Qt::PointingHandCursor);
    close->setToolTip(QStringLiteral("撕掉这张便签"));
    connect(close, &QPushButton::clicked, this, &StickyNote::tearOff);
    header->addWidget(close, 0, Qt::AlignTop);
    outer->addLayout(header);

    if (!photoPath.isEmpty()) { // a little print of the screenshot; click for the real thing
        const QImage image(photoPath);
        auto *photo = new QPushButton;
        photo->setObjectName("photo");
        photo->setCursor(Qt::PointingHandCursor);
        if (image.isNull()) {
            photo->setText(QStringLiteral("（截图找不到了）"));
            photo->setEnabled(false);
        } else {
            const qreal dpr = qApp->devicePixelRatio();
            const QSize box = QSize(kPhotoWidth, kPhotoHeight) * dpr;
            QPixmap print = QPixmap::fromImage(image.width() > box.width() || image.height() > box.height()
                                                   ? image.scaled(box, Qt::KeepAspectRatio, Qt::SmoothTransformation)
                                                   : image);
            print.setDevicePixelRatio(dpr);
            photo->setIcon(QIcon(print));
            photo->setIconSize(print.size() / dpr);
            photo->setToolTip(QStringLiteral("点开看大图"));
            const QString title = QStringLiteral("来自 %1 的截图").arg(fromName);
            connect(photo, &QPushButton::clicked, this, [photoPath, title] { Snapshot::view(photoPath, title); });
        }
        outer->addWidget(photo, 0, Qt::AlignHCenter);
    }

    if (!text.isEmpty() || photoPath.isEmpty()) {
        auto *body = Emoji::messageLabel(text, 26); // selectable, so it can be copied
        body->setObjectName("body");
        body->setFixedWidth(photoPath.isEmpty() ? kTextWidth : kPhotoWidth + 10);
        outer->addWidget(body);
    }

    auto *footer = new QHBoxLayout;
    footer->setSpacing(8);
    footer->addStretch();
    if (canReply && !photoPath.isEmpty()) {
        auto *markReply = new QPushButton(QStringLiteral("在图上回复"));
        markReply->setObjectName("reply");
        markReply->setCursor(Qt::PointingHandCursor);
        markReply->setToolTip(QStringLiteral("在这张截图上圈出来、写几个字，再送回去"));
        connect(markReply, &QPushButton::clicked, this, &StickyNote::photoReplyClicked);
        footer->addWidget(markReply);
    }
    if (canReply) {
        auto *reply = new QPushButton(QStringLiteral("回复"));
        reply->setObjectName("reply");
        reply->setCursor(Qt::PointingHandCursor);
        connect(reply, &QPushButton::clicked, this, &StickyNote::replyClicked);
        footer->addWidget(reply);
    }
    auto *keep = new QPushButton(QStringLiteral("收好了"));
    keep->setObjectName("keep");
    keep->setCursor(Qt::PointingHandCursor);
    connect(keep, &QPushButton::clicked, this, &StickyNote::tearOff);
    footer->addWidget(keep);
    outer->addLayout(footer);

    adjustSize();
}

void StickyNote::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF paper = QRectF(rect()).adjusted(kShadow, kShadow + kTapeRoom, -kShadow, -kShadow);

    // soft shadow, a little lower on the bottom corners like paper lifting off the screen
    p.setPen(Qt::NoPen);
    for (int i = kShadow; i > 0; i -= 2) {
        const qreal t = 1.0 - qreal(i) / kShadow;
        p.setBrush(QColor(110, 80, 20, int(16 * t * t)));
        p.drawRoundedRect(paper.adjusted(-i * 0.7, -i * 0.4 + 4, i * 0.7, i + 4), 6 + i, 6 + i);
    }

    // paper
    QLinearGradient fill(paper.topLeft(), paper.bottomLeft());
    fill.setColorAt(0, QColor(255, 246, 196));
    fill.setColorAt(1, QColor(252, 235, 168));
    QPainterPath shape;
    shape.addRoundedRect(paper, 6, 6);
    p.setBrush(fill);
    p.setPen(QPen(QColor(236, 214, 150), 1));
    p.drawPath(shape);

    // folded bottom-right corner
    const qreal f = 16;
    QPainterPath fold(paper.bottomRight() + QPointF(-f, 0));
    fold.lineTo(paper.bottomRight() + QPointF(0, -f));
    fold.lineTo(paper.bottomRight() + QPointF(-f, -f));
    fold.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(240, 214, 140));
    p.drawPath(fold);

    // tape across the top edge
    p.save();
    p.translate(paper.center().x(), paper.top() + 2);
    p.rotate(m_tapeAngle);
    const QRectF tape(-38, -11, 76, 22);
    p.setBrush(QColor(90, 60, 20, 20));
    p.drawRect(tape.translated(0, 1.5));
    p.setBrush(QColor(255, 255, 255, 150));
    p.drawRect(tape);
    p.setPen(QPen(QColor(255, 255, 255, 200), 1));
    p.drawLine(tape.topLeft(), tape.topRight());
    p.restore();
}

void StickyNote::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragOffset = event->globalPos() - pos();
    }
}

void StickyNote::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging)
        move(event->globalPos() - m_dragOffset);
}

void StickyNote::mouseReleaseEvent(QMouseEvent *)
{
    if (m_dragging) {
        m_dragging = false;
        emit moved(pos());
    }
}

void StickyNote::popIn()
{
    const QPoint target = pos();
    setWindowOpacity(0);
    move(target - QPoint(0, 14));
    show();
    auto *group = new QParallelAnimationGroup(this);
    auto *fade = new QPropertyAnimation(this, "windowOpacity");
    fade->setDuration(260);
    fade->setEndValue(1.0);
    auto *drop = new QPropertyAnimation(this, "pos");
    drop->setDuration(420);
    drop->setEndValue(target);
    drop->setEasingCurve(QEasingCurve::OutBack);
    group->addAnimation(fade);
    group->addAnimation(drop);
    group->start(QAbstractAnimation::DeleteWhenStopped);
}

void StickyNote::tearOff()
{
    auto *group = new QParallelAnimationGroup(this);
    auto *fade = new QPropertyAnimation(this, "windowOpacity");
    fade->setDuration(200);
    fade->setEndValue(0.0);
    auto *fall = new QPropertyAnimation(this, "pos");
    fall->setDuration(200);
    fall->setEndValue(pos() + QPoint(0, 16));
    fall->setEasingCurve(QEasingCurve::InQuad);
    group->addAnimation(fade);
    group->addAnimation(fall);
    connect(group, &QAbstractAnimation::finished, this, [this] {
        emit closed();
        close();
    });
    group->start(QAbstractAnimation::DeleteWhenStopped);
}

// ---------------------------------------------------------------------------
// NoteBoard

NoteBoard::NoteBoard(QSettings *settings, QObject *parent)
    : QObject(parent)
    , m_settings(settings)
{
}

void NoteBoard::restore()
{
    const int n = m_settings->beginReadArray("notes");
    for (int i = 0; i < n; ++i) {
        m_settings->setArrayIndex(i);
        Note note;
        note.id = m_settings->value("id").toString();
        note.fromId = m_settings->value("fromId").toString();
        note.fromName = m_settings->value("fromName").toString();
        note.text = m_settings->value("text").toString();
        note.time = QDateTime::fromString(m_settings->value("time").toString(), Qt::ISODate);
        note.pos = m_settings->value("pos").toPoint();
        note.key = m_settings->value("key").toString();
        note.photo = m_settings->value("photo").toString();
        if (!note.id.isEmpty() && (!note.text.isEmpty() || !note.photo.isEmpty()))
            m_notes << note;
    }
    m_settings->endArray();
    dropUnusedPhotos();
    if (!m_notes.isEmpty())
        qInfo().noquote() << "notes: restored" << m_notes.size() << "sticky note(s)";
    for (const Note &note : qAsConst(m_notes))
        show(note, false);
}

void NoteBoard::add(const QString &fromId, const QString &fromName, const QString &text, const QPoint &near,
                    const QString &key)
{
    Note note;
    note.key = key;
    note.id = QUuid::createUuid().toString().mid(1, 36);
    note.fromId = fromId;
    note.fromName = fromName;
    note.text = text;
    note.time = QDateTime::currentDateTime();
    place(note, near);
}

bool NoteBoard::addPhoto(const QString &fromId, const QString &fromName, const QString &caption,
                         const QJsonObject &photo, const QPoint &near)
{
    QByteArray bytes;
    if (Snapshot::decode(photo, &bytes).isNull())
        return false;
    Note note;
    note.id = QUuid::createUuid().toString().mid(1, 36);
    note.fromId = fromId;
    note.fromName = fromName;
    note.text = caption;
    note.time = QDateTime::currentDateTime();
    QDir().mkpath(photoDir());
    note.photo = photoDir() + "/" + note.id + "." + photo.value("format").toString();
    QFile file(note.photo);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size()) {
        qWarning().noquote() << "notes: could not keep the photo in" << note.photo;
        return false;
    }
    file.close();
    place(note, near);
    return true;
}

void NoteBoard::place(Note &note, const QPoint &near)
{
    const QString fromName = note.fromName;
    // Above the kitten's head; later notes step aside so none is hidden.
    StickyNote probe(fromName, note.text, note.time, true, note.photo);
    const QSize size = probe.size();
    const int step = (m_notes.size() % 6) * 28;
    QPoint pos(near.x() - size.width() / 2 + step, near.y() - size.height() - 6 - step);
    QScreen *screen = QGuiApplication::screenAt(near);
    const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
    pos.setX(qBound(area.left(), pos.x(), area.right() - size.width()));
    pos.setY(qBound(area.top(), pos.y(), area.bottom() - size.height()));
    note.pos = pos;

    m_notes << note;
    save();
    qInfo().noquote() << "notes: stuck a" << (note.photo.isEmpty() ? "note" : "photo note") << "from" << fromName
                      << "at" << pos.x() << pos.y();
    show(note, true);
}

void NoteBoard::show(const Note &note, bool animate)
{
    auto *w = new StickyNote(note.fromName, note.text, note.time, !note.fromId.isEmpty(), note.photo);
    // keep restored notes on a visible screen (monitors may have changed)
    QPoint pos = note.pos;
    QScreen *screen = QGuiApplication::screenAt(pos + QPoint(20, 20));
    if (!screen) {
        const QRect area = QGuiApplication::primaryScreen()->availableGeometry();
        pos = QPoint(area.center().x() - w->width() / 2, area.center().y() - w->height() / 2);
    }
    w->move(pos);
    m_windows.insert(note.id, w);

    const QString id = note.id;
    connect(w, &StickyNote::closed, this, [this, id] {
        m_windows.remove(id);
        Note removed;
        for (int i = 0; i < m_notes.size(); ++i)
            if (m_notes[i].id == id)
                removed = m_notes.takeAt(i--);
        save();
        if (removed.id.isEmpty())
            return;
        if (!removed.key.isEmpty())
            emit keyClosed(removed.key); // (undoing it doesn't make it unread again)
        // closing is reversible for a few seconds
        QPointer<NoteBoard> self(this);
        Ux::showUndoToast(QStringLiteral("已撕掉「%1」的便签").arg(removed.fromName.isEmpty() ? QStringLiteral("自己") : removed.fromName),
                          [self, removed] {
                              if (!self)
                                  return;
                              self->m_notes << removed;
                              self->save();
                              self->show(removed, true);
                          });
    });
    connect(w, &StickyNote::moved, this, [this, id](const QPoint &p) {
        for (Note &n : m_notes)
            if (n.id == id)
                n.pos = p;
        save();
    });
    connect(w, &StickyNote::replyClicked, this, [this, id] {
        for (const Note &n : qAsConst(m_notes))
            if (n.id == id)
                emit replyRequested(n.fromId, n.fromName);
    });
    connect(w, &StickyNote::photoReplyClicked, this, [this, id] {
        for (const Note &n : qAsConst(m_notes))
            if (n.id == id)
                emit photoReplyRequested(n.fromId, n.fromName, n.photo);
    });

    if (animate)
        w->popIn();
    else
        w->show();
}

void NoteBoard::save()
{
    m_settings->remove("notes");
    m_settings->beginWriteArray("notes", m_notes.size());
    for (int i = 0; i < m_notes.size(); ++i) {
        m_settings->setArrayIndex(i);
        const Note &n = m_notes[i];
        m_settings->setValue("id", n.id);
        m_settings->setValue("fromId", n.fromId);
        m_settings->setValue("fromName", n.fromName);
        m_settings->setValue("text", n.text);
        m_settings->setValue("time", n.time.toString(Qt::ISODate));
        m_settings->setValue("pos", n.pos);
        m_settings->setValue("key", n.key);
        m_settings->setValue("photo", n.photo);
    }
    m_settings->endArray();
    m_settings->sync();
}

// Next to the settings file, so each profile (and each test's config folder) has its own.
QString NoteBoard::photoDir() const
{
    const QFileInfo ini(m_settings->fileName());
    return ini.absolutePath() + "/" + ini.completeBaseName() + "-photos";
}

// Torn-off notes keep their picture until the next start (so "撤销" can bring it back).
void NoteBoard::dropUnusedPhotos()
{
    QSet<QString> used;
    for (const Note &n : qAsConst(m_notes))
        if (!n.photo.isEmpty())
            used << QFileInfo(n.photo).fileName();
    QDir dir(photoDir());
    for (const QString &name : dir.entryList(QDir::Files))
        if (!used.contains(name))
            dir.remove(name);
}
