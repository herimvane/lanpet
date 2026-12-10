#pragma once

#include "Markup.h"

#include <QImage>
#include <QJsonObject>
#include <QList>
#include <QString>

#include <functional>

// "截图": every screen freezes under a dimmed cover; the user drags out a part of one, then
// copies it, saves it, or has the pet carry it to someone as a photo note ("照片纸条").
//
// On the wire a photo is {format: "png" | "jpg", data: base64, w, h, caption} inside the
// pet's offer, next to its note. Older versions ignore it and show the note's text, which
// says a photo came along.
namespace Ux {
class CardDialog;
}

namespace Snapshot {

struct Peer
{
    QString id, name;
};
using SendFn = std::function<void(const QImage &image, const QString &peerId, const QString &caption)>;

const qint64 kMaxBytes = 3 * 1024 * 1024; // encoded; base64 in the offer stays well under PeerLink's line limit

struct Options
{
    QList<Peer> peers;                      // who it can go to (none online: empty)
    QString petName;
    bool badge = false;                     // "带上小橘" starts ticked
    std::function<void(bool on)> badgeChanged; // to remember the choice
    QString ask;                            // someone asked for this ("请人截图"): their words, shown on the cover
};

// Grabs every screen and lets the user pick: drag out a part, or click a window (or the
// desktop, for the whole screen).
void start(const Options &options, const SendFn &send);
bool active();

// For the wire: PNG, or JPEG when that is too big, smaller still if need be. Empty if even
// that does not fit (`error` says why).
QJsonObject encode(const QImage &image, QString *error = nullptr);
// The image of a photo from the wire, or a null image if it is malformed or too big.
QImage decode(const QJsonObject &photo, QByteArray *bytes = nullptr);
// The text an older version shows instead (it reads only the note).
QString legacyText(const QString &caption);

// "在图上回复": the picture someone sent, with the same marking tools and a line of text;
// `send` gets the marked picture when the user hands it to the pet.
using ReplyFn = std::function<void(const QImage &image, const QString &caption)>;
Ux::CardDialog *replyDialog(const QImage &image, const QString &toName, const QString &petName, const ReplyFn &send);
void replyOn(const QString &path, const QString &toName, const QString &petName, const ReplyFn &send);

// For --render-ui: the cover over `screen` with `selection` made, these marks on it (in the
// selection's pixels) and the toolbar out.
QImage previewCover(const QImage &screen, const QRect &selection, const QList<Markup::Mark> &marks,
                    const QList<Peer> &peers);

// The full picture in a window of its own, with 复制 and 另存为.
void view(const QString &path, const QString &title);
// A default file name like "截图 2026-12-09 153012.png", in the Pictures folder.
QString suggestedPath(const QString &suffix = QStringLiteral("png"));

} // namespace Snapshot
