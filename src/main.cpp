#include "Ledges.h"
#include "TestClock.h"
#include "Group.h"
#include "Broadcast.h"
#include "Autostart.h"
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QLineEdit>
#include <QSignalBlocker>
#include <QTextStream>
#include "Courier.h"
#include "Diagnose.h"
#include "Emoji.h"
#include "Discovery.h"
#include "FileTransfer.h"
#include "Kitten.h"
#include "KittenArt.h"
#include "Pairing.h"
#include "PeerLink.h"
#include "Markup.h"
#include "Snapshot.h"
#include "StickyNote.h"
#include "Trust.h"
#include "Ux.h"
#include "PetWidget.h"
#include "PetPacks.h"
#include "PetPicker.h"
#include "PetSync.h"
#include "Polls.h"
#include "SpriteKitten.h"
#include "Yard.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QTextEdit>
#include <QBuffer>
#include <QDesktopServices>
#include <QElapsedTimer>
#include <QMouseEvent>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidgetAction>
#include <QUrl>
#include <QScreen>

#include <memory>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QSettings>
#include <QSysInfo>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QUuid>

#include <cstdio>

#if defined(Q_OS_WIN) && defined(__MINGW32__)
// MinGW's C runtime expands wildcards in argv by default. A Chinese argument such as
// "--name 客厅电脑" reaches argv as "????" on non-Chinese code pages and gets replaced by
// matching file names, which makes Qt's argument bookkeeping crash. lanpet takes no globs.
extern "C" {
int _dowildcard = 0;
}
#endif

namespace {
QFile *g_log = nullptr;
QString g_tag;

void logHandler(QtMsgType, const QMessageLogContext &, const QString &msg)
{
    const QString line = QStringLiteral("%1 [%2] %3\n")
                             .arg(QDateTime::currentDateTime().toString("HH:mm:ss.zzz"), g_tag, msg);
    if (g_log) {
        g_log->write(line.toUtf8());
        g_log->flush();
    }
    std::fputs(line.toLocal8Bit().constData(), stderr);
}

// Computer names show on the pet's tag and in other computers' menus: one line, short.
QString cleanName(const QString &raw)
{
    return raw.simplified().left(24);
}

QString askName(const QString &current, bool firstRun)
{
    const QString text = firstRun
        ? Ux::askText(QStringLiteral("给这台电脑起个名字"),
                      QStringLiteral("显示在宠物头顶，也是别的电脑看到的名字。"),
                      current, 24, QStringLiteral("就叫这个"), QStringLiteral("比如：客厅电脑"))
        : Ux::askText(QStringLiteral("修改电脑名称"),
                      QString(),
                      current, 24, QStringLiteral("保存"), QStringLiteral("比如：客厅电脑"));
    return cleanName(text);
}

// Tray icon: a kitten face, drawn separately at every common tray size so it stays sharp.
QIcon makeIcon(const QColor &color)
{
    QIcon icon;
    for (int s : {16, 20, 24, 32, 40, 48, 64, 128}) {
        QPixmap pm(s, s);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        p.scale(s / 32.0, s / 32.0);
        const QColor line(92, 58, 42);
        QPainterPath face;
        face.addEllipse(QRectF(3, 8, 26, 21));
        QPainterPath ears(QPointF(5, 15));
        ears.lineTo(6.5, 3.5);
        ears.lineTo(13, 9.5);
        ears.closeSubpath();
        ears.moveTo(27, 15);
        ears.lineTo(25.5, 3.5);
        ears.lineTo(19, 9.5);
        ears.closeSubpath();
        const QPainterPath head = face.united(ears);
        p.setPen(QPen(line, s <= 20 ? 2.4 : 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(color);
        p.drawPath(head);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 247, 234));
        p.drawEllipse(QRectF(9, 16, 14, 11)); // muzzle
        p.setBrush(line);
        p.drawEllipse(QPointF(11.5, 17), 2.1, 2.5);
        p.drawEllipse(QPointF(20.5, 17), 2.1, 2.5);
        p.setBrush(QColor(232, 140, 138));
        p.drawEllipse(QPointF(16, 21), 1.6, 1.2);
        p.end();
        icon.addPixmap(pm);
    }
    return icon;
}

// A made-up screenshot (a dialog with an error) for --render-ui and --test-photo.
QImage samplePhoto()
{
    QImage image(720, 420, QImage::Format_RGB32);
    image.fill(QColor("#E9EEF3"));
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#C9D3DD"));
    p.drawRect(0, 0, 720, 34);
    p.setBrush(Qt::white);
    p.drawRoundedRect(QRectF(150, 90, 420, 230), 8, 8);
    p.setBrush(QColor("#E5484D"));
    p.drawEllipse(QPointF(196, 150), 18, 18);
    QFont f = p.font();
    f.setPixelSize(20);
    f.setBold(true);
    p.setFont(f);
    p.setPen(QColor("#1F2933"));
    p.drawText(QRectF(230, 134, 320, 32), Qt::AlignVCenter, QStringLiteral("打印失败"));
    f.setPixelSize(15);
    f.setBold(false);
    p.setFont(f);
    p.setPen(QColor("#52606D"));
    p.drawText(QRectF(230, 172, 320, 70), Qt::TextWordWrap, QStringLiteral("找不到打印机“三楼-彩色”。请检查打印机是否开机，或者换一台打印机。"));
    p.setBrush(QColor("#2F6FEB"));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(QRectF(470, 268, 80, 32), 6, 6);
    p.setPen(Qt::white);
    p.drawText(QRectF(470, 268, 80, 32), Qt::AlignCenter, QStringLiteral("确定"));
    p.end();
    return image;
}

// Marks on samplePhoto(): the error circled, an arrow to it, a word, the printer name hidden.
QList<Markup::Mark> sampleMarks(qreal unit = 1)
{
    auto mark = [unit](Markup::Tool kind, int color, QVector<QPointF> points, const QString &text = QString()) {
        Markup::Mark m;
        m.kind = kind;
        m.color = Markup::colors().value(color);
        m.points = points;
        m.text = text;
        m.unit = unit;
        return m;
    };
    return {mark(Markup::Tool::Box, 0, {QPointF(176, 126), QPointF(560, 250)}),
            mark(Markup::Tool::Arrow, 0, {QPointF(80, 330), QPointF(170, 250)}),
            mark(Markup::Tool::Text, 0, {QPointF(30, 340)}, QStringLiteral("是这个吗？")),
            mark(Markup::Tool::Mosaic, 0, {QPointF(318, 172), QPointF(392, 194)})};
}
} // namespace

int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps); // icons at device resolution (Qt 6 default)
#endif
    // On X11, Qt removes "-name"/"--name" (its own window-class option) from the arguments
    // while constructing QApplication, so keep a copy of the originals for our parser.
    QStringList rawArgs;
    for (int i = 0; i < argc; ++i)
        rawArgs << QString::fromLocal8Bit(argv[i]);
    QApplication app(argc, argv);
#ifdef Q_OS_WIN
    // On Windows argv is in the ANSI code page (Chinese names become "????"); Qt's own list
    // comes from the Unicode command line, and Qt does not strip --name here.
    rawArgs = QCoreApplication::arguments();
#endif
    QApplication::setApplicationName("lanpet");
    QApplication::setApplicationVersion(LANPET_VERSION); // from CMakeLists.txt
    QApplication::setQuitOnLastWindowClosed(false);

    QCommandLineParser parser;
    parser.setApplicationDescription("LAN desktop pet");
    parser.addHelpOption();
    parser.addVersionOption();
    const QCommandLineOption nameOpt("name", "Name of this computer, shown on the pet's tag.", "name");
    const QCommandLineOption portOpt("port", "TCP port to listen on.", "port", "28454");
    const QCommandLineOption profileOpt("profile", "Settings profile (to run several instances on one machine).",
                                        "profile", "default");
    const QCommandLineOption colorOpt("color", "Colour of a pet spawned on this computer.", "color", "#f4a259");
    const QCommandLineOption petOpt("pet", "(no effect since 0.11: every computer has its own pet)");
    const QCommandLineOption demoOpt("demo", "Walk fast and visit at every screen edge (for testing).");
    const QCommandLineOption noteOpt("send-note", "Testing: shortly after start, send this note to a computer in the group.", "text");
    const QCommandLineOption testNoteOpt("test-note", "Testing: \"seconds:text\" send a note to a computer in the group then (the pet may be out).", "spec");
    const QCommandLineOption testAskSnapOpt("test-ask-snapshot", "Testing: \"seconds:text\" ask a computer in the group for a screenshot then.", "spec");
    const QCommandLineOption testPhotoOpt("test-photo", "Testing: \"seconds:caption\" send a sample screenshot to a computer in the group then.", "spec");
    const QCommandLineOption summonOpt("summon-after", "Testing: invite the pet of the first computer in the group after N seconds.", "seconds");
    const QCommandLineOption logOpt("log", "Also append log lines to this file.", "file");
    const QCommandLineOption quitOpt("quit-after", "Testing: quit after N seconds.", "seconds");
    const QCommandLineOption sheetOpt("render-sheet", "Render every kitten pose to a PNG and exit.", "file");
    const QCommandLineOption previewOpt("render-preview", "Render the art-rework preview to a PNG and exit.", "file");
    const QCommandLineOption spritesOpt("sprites", "Folder with the sprite strips (default: sprites/ next to the program).", "dir");
    const QCommandLineOption sizeOpt("size", "Displayed size of the pet in pixels.", "px", "150");
    const QCommandLineOption pairWithOpt("pair-with", "Testing: apply to join the group of this computer once found.", "name");
    const QCommandLineOption autoConfirmOpt("auto-confirm-pairing", "Testing: accept pairing codes without asking.");
    const QCommandLineOption sendFileOpt("send-file", "Testing: shortly after start, send this file to a computer in the group.", "path");
    const QCommandLineOption autoAcceptOpt("auto-accept-files", "Testing: accept incoming files without asking.");
    const QCommandLineOption downloadOpt("download-dir", "Where received files are saved (default: Downloads/lanpet).", "dir");
    const QCommandLineOption diagnoseOpt("diagnose", "Check this system (display, tray, crypto, sprites, network) and exit.");
    const QCommandLineOption testDiscoveryOpt("test-discovery",
        "Testing two instances that cannot share a UDP port (e.g. Windows + mirrored WSL): "
        "listen on LISTEN, send beacons to the comma-separated PORTS.", "LISTEN:PORTS");
    parser.addOption(testDiscoveryOpt);
    const QCommandLineOption renameAfterOpt("rename-after", "Testing: rename this computer after N seconds.", "N:name");
    parser.addOption(renameAfterOpt);
    const QCommandLineOption renderUiOpt("render-ui", "Render every dialog to a PNG and exit.", "file");
    parser.addOption(renderUiOpt);
    const QCommandLineOption renderIconOpt("render-icon", "Save the app icon (128 px PNG) to a file and exit.", "file");
    parser.addOption(renderIconOpt);
    const QCommandLineOption testHoverOpt("test-hover", "Testing: simulate hovering and petting the pet.");
    parser.addOption(testHoverOpt);
    const QCommandLineOption configDirOpt("config-dir", "Testing: keep settings (and pets) under this folder instead of the user's.", "dir");
    parser.addOption(configDirOpt);
    const QCommandLineOption checkPetOpt("check-pet", "Check a pet pack folder (with --render-sheet FILE: also draw every action) and exit.", "dir");
    parser.addOption(checkPetOpt);
    const QCommandLineOption petPackOpt("pet-pack", "Testing: use this pet pack (id) and remember it.", "id");
    parser.addOption(petPackOpt);
    const QCommandLineOption openPickerOpt("open-pet-picker", "Testing: open the pet switcher after start-up.");
    parser.addOption(openPickerOpt);
    const QCommandLineOption testSwitchOpt("test-switch-pet", "Testing: \"seconds:id\" switch to that pet pack while running.", "spec");
    parser.addOption(testSwitchOpt);
    const QCommandLineOption windowWalkOpt("window-walking", "Walk on top of windows: on or off (remembered).", "on|off");
    const QCommandLineOption gardenOpt("garden", "(no effect since 1.1: the window garden was removed)", "on|off");
    parser.addOption(windowWalkOpt);
    const QCommandLineOption closedOpt("closed", "Testing: start with \"谢绝来访\" on.");
    const QCommandLineOption testClockOpt("test-clock", "Testing: \"shift:zone\" seconds to shift this clock by, and its UTC offset in seconds.", "spec");
    parser.addOption(testClockOpt);
    const QCommandLineOption createGroupOpt("create-group", "Testing: create a group with this name at start.", "name");
    parser.addOption(createGroupOpt);
    const QCommandLineOption testVoteOpt("test-vote", "Testing: answer every vote with yes or no.", "yes|no");
    parser.addOption(testVoteOpt);
    const QCommandLineOption testKickOpt("test-kick", "Testing: \"seconds:name\" propose removing that member.", "spec");
    parser.addOption(testKickOpt);
    const QCommandLineOption testLeaveOpt("test-leave", "Testing: leave the group after N seconds.", "seconds");
    parser.addOption(testLeaveOpt);
    const QCommandLineOption testListOpt("test-list", "Testing: \"seconds:list name:member,member\" save a list.", "spec");
    parser.addOption(testListOpt);
    const QCommandLineOption testBroadcastOpt("test-broadcast", "Testing: \"seconds:text\" broadcast to the whole group.", "spec");
    parser.addOption(testBroadcastOpt);
    const QCommandLineOption quietOpt("quiet", "Testing: start with \"免打扰\" on.");
    parser.addOption(quietOpt);
    const QCommandLineOption testQuietOffOpt("test-quiet-off", "Testing: turn \"免打扰\" off after N seconds.", "seconds");
    parser.addOption(testQuietOffOpt);
    const QCommandLineOption testReadOpt("test-read-after", "Testing: a broadcast note counts as read N ms after it is stuck up.", "ms");
    parser.addOption(testReadOpt);
    const QCommandLineOption testPlayOpt("test-play", "Testing: \"seconds:scene\" the pets here play greet, sniff, chase, nap, nuzzle or highfive.", "spec");
    parser.addOption(testPlayOpt);
    const QCommandLineOption testStayOpt("test-stay", "Testing: guests visiting here stay N seconds.", "seconds");
    parser.addOption(testStayOpt);
    parser.addOption(gardenOpt);
    const QCommandLineOption renderPickerOpt("render-pet-picker", "Draw the \"换个宠物\" dialog with the built-in pets to a PNG and exit.", "file");
    parser.addOption(renderPickerOpt);
    const QCommandLineOption testGuestNoteOpt("test-guest-note", "Testing: \"seconds:text\" a note to a visiting pet's owner, as from its menu.", "spec");
    parser.addOption(testGuestNoteOpt);
    const QCommandLineOption testGuestHomeOpt("test-guest-home", "Testing: send a visiting pet home after N seconds, as from its menu.", "seconds");
    parser.addOption(testGuestHomeOpt);
    const QCommandLineOption recallOpt("test-recall", "Testing: call the pet home after N seconds.", "seconds");
    parser.addOption(recallOpt);
    parser.addOption(closedOpt);
    const QCommandLineOption testLedgeDropOpt("test-ledge-drop", "Testing: \"seconds:title\" drop the pet onto that window.", "spec");
    parser.addOption(testLedgeDropOpt);
    const QCommandLineOption pollWaitOpt("poll-wait", "Testing: seconds the pet waits for an answer at each computer (default 45).", "seconds");
    parser.addOption(pollWaitOpt);
    const QCommandLineOption testPollOpt("test-poll", "Testing: \"seconds:question|option|option\" ask every online computer.", "spec");
    parser.addOption(testPollOpt);
    const QCommandLineOption testPollAnswerOpt("test-poll-answer", "Testing: answer question cards with this option (-1 pass), \"choice@ms\".", "spec");
    parser.addOption(testPollAnswerOpt);
    const QCommandLineOption testAutostartOpt("test-autostart", "Testing: turn autostart on, check, off, check; then exit.");
    parser.addOption(testAutostartOpt);
    const QCommandLineOption traceOpt("trace-actions", "Testing: log every animation change.");
    parser.addOption(traceOpt);
    const QCommandLineOption traceLedgesOpt("trace-ledges", "Diagnosis: log the raw geometry of the windows the pet can stand on.");
    parser.addOption(traceLedgesOpt);
    const QCommandLineOption testNudgeOpt("test-nudge", "Testing: call the first computer in the group with this text.", "text");
    const QCommandLineOption testClipOpt("test-clip", "Testing: send this text (or \"image\") as clipboard.", "text");
    const QCommandLineOption testReminderOpt("test-reminder", "Testing: \"seconds:text\" for myself, \"seconds:text:peer\" for the first peer.", "spec");
    const QCommandLineOption testRepeatOpt("test-reminder-repeat", "Testing: the --test-reminder repeats: daily, weekdays or every:N.", "repeat");
    parser.addOptions({testNudgeOpt, testClipOpt, testReminderOpt, testRepeatOpt});
    parser.addOptions({nameOpt, portOpt, profileOpt, colorOpt, petOpt, demoOpt,
                       noteOpt, testNoteOpt, testPhotoOpt, testAskSnapOpt, summonOpt, logOpt, quitOpt, sheetOpt, previewOpt, spritesOpt, sizeOpt,
                       pairWithOpt, autoConfirmOpt, sendFileOpt, autoAcceptOpt, downloadOpt, diagnoseOpt});
    if (parser.parse(rawArgs)) {
        if (parser.isSet("help"))
            parser.showHelp();
        if (parser.isSet("version"))
            parser.showVersion();
    } else {
        parser.process(app); // e.g. Qt's own -platform/-style options were given: let Qt keep them
    }

    if (parser.isSet(testClockOpt)) {
        const QStringList parts = parser.value(testClockOpt).split(':');
        TestClock::g_shiftSecs = parts.value(0).toLongLong();
        if (parts.size() > 1) {
            TestClock::g_fakeZone = true;
            TestClock::g_zoneSecs = parts.at(1).toInt();
        }
    }
    if (parser.isSet(diagnoseOpt))
        return runDiagnose(parser.value(spritesOpt)) == 0 ? 0 : 2;

    Ux::applyTheme();
    if (parser.isSet(renderIconOpt)) // for the Linux desktop entry (see docker/linux)
        return makeIcon(QColor("#f4a259")).pixmap(128, 128).save(parser.value(renderIconOpt)) ? 0 : 1;
    if (parser.isSet(renderUiOpt)) { // all dialogs on one image, for reviewing the design
        SpriteKitten art;
        art.load(PetPacks::defaultPackDir(), 150, QGuiApplication::primaryScreen()->devicePixelRatio());
        Ux::setMascot(art.frame("idle_sit", 0));
        const QString out = parser.value(renderUiOpt);
        if (!Ux::renderGallery().save(out))
            return 1;

        // second sheet: the pet's speech bubbles
        QSettings scratch(QDir::temp().filePath("lanpet-render-ui.ini"), QSettings::IniFormat);
        scratch.clear();
        Trust demoTrust(&scratch);
        PeerLink demoLink(&demoTrust);
        Discovery demoDiscovery("render-ui", QStringLiteral("客厅电脑"), 0);

        PetConfig petCfg;
        petCfg.name = QStringLiteral("客厅电脑");
        petCfg.color = QColor("#f4a259");
        petCfg.sprites = &art;
        QList<QPixmap> petShots;
        const QList<QPair<QString, double>> bubbles{
            {QStringLiteral("接收中 45%\n22.5 MB / 50.0 MB"), 0.45},
            {QStringLiteral("书房电脑 托我带来一张纸条：\n晚上一起吃饭？七点楼下见～"), -2},
        };
        for (const auto &b : bubbles) {
            PetWidget demoPet(petCfg, &demoLink, &demoDiscovery);
            demoPet.setAttribute(Qt::WA_DontShowOnScreen);
            demoPet.spawnHere();
            demoPet.showStatus(b.first, b.second == -2 ? -1 : 999, b.second == -2 ? -1 : b.second);
            QElapsedTimer settle;
            settle.start();
            while (settle.elapsed() < 1500) // let it land
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
            demoPet.showStatus(b.first, b.second == -2 ? -1 : 999, b.second == -2 ? -1 : b.second);
            petShots << demoPet.grab();
        }

        const qreal dpr = petShots[0].devicePixelRatio();
        const QSize logical(0, 0);
        const int petW = petShots[0].width() / dpr, petH = petShots[0].height() / dpr;
        QImage sheet(QSize(2 * petW + 30, petH + 10) * dpr, QImage::Format_ARGB32_Premultiplied);
        sheet.setDevicePixelRatio(dpr);
        QPainter sp(&sheet);
        QLinearGradient bg(0, 0, sheet.width(), sheet.height());
        bg.setColorAt(0, QColor("#DCE6EF"));
        bg.setColorAt(1, QColor("#EFE4D8"));
        sp.fillRect(QRectF(0, 0, sheet.width(), sheet.height()), bg);
        sp.drawPixmap(10, logical.height(), petShots[0]);
        sp.drawPixmap(20 + petW, logical.height(), petShots[1]);
        sp.end();
        if (!sheet.save(out.left(out.size() - 4) + "-2.png"))
            return 1;

        // sticky notes
        {
            StickyNote shortNote(QStringLiteral("书房电脑"), QStringLiteral("晚上一起吃饭？七点楼下见～[开饭啦]"),
                                 QDateTime::currentDateTime(), true);
            StickyNote longNote(QStringLiteral("UOS 笔记本"),
                                QStringLiteral("会议改到下午三点了，记得带上周的报表。顺便帮我看看打印机是不是又卡纸了，谢谢！"),
                                QDateTime::currentDateTime().addDays(-1), false);
            const QString samplePath = QDir::temp().filePath("lanpet-render-photo.png");
            samplePhoto().save(samplePath);
            StickyNote photoNote(QStringLiteral("前台电脑"), QStringLiteral("打印的时候弹出这个，是哪里设置不对？"),
                                 QDateTime::currentDateTime(), true, samplePath);
            QList<QPixmap> noteShots;
            for (StickyNote *n : {&shortNote, &longNote, &photoNote}) {
                n->setAttribute(Qt::WA_DontShowOnScreen);
                n->show();
                noteShots << n->grab();
                n->hide();
            }
            QFile::remove(samplePath);
            const qreal ndpr = noteShots[0].devicePixelRatio();
            int sheetW = 10, h = 0;
            for (const QPixmap &shot : qAsConst(noteShots)) {
                sheetW += int(shot.width() / ndpr) + 10;
                h = qMax(h, int(shot.height() / ndpr));
            }
            QImage notesSheet(QSize(sheetW, h + 20) * ndpr, QImage::Format_ARGB32_Premultiplied);
            notesSheet.setDevicePixelRatio(ndpr);
            QPainter np(&notesSheet);
            QLinearGradient nbg(0, 0, notesSheet.width(), notesSheet.height());
            nbg.setColorAt(0, QColor("#DCE6EF"));
            nbg.setColorAt(1, QColor("#EFE4D8"));
            np.fillRect(QRectF(0, 0, notesSheet.width(), notesSheet.height()), nbg);
            int x = 10;
            for (const QPixmap &shot : qAsConst(noteShots)) {
                np.drawPixmap(x, 10, shot);
                x += int(shot.width() / ndpr) + 10;
            }
            np.end();
            if (!notesSheet.save(out.left(out.size() - 4) + "-notes.png"))
                return 1;
        }

        // 截图: the cover with a selection, marks and the toolbar; "在图上回复"
        {
            QImage desk(1180, 700, QImage::Format_RGB32);
            QPainter dp(&desk);
            QLinearGradient dbg(0, 0, desk.width(), desk.height());
            dbg.setColorAt(0, QColor("#5B7FA6"));
            dbg.setColorAt(1, QColor("#A9C2D9"));
            dp.fillRect(desk.rect(), dbg);
            const QPoint at(230, 90);
            dp.drawImage(at, samplePhoto());
            dp.end();
            const QImage photo = samplePhoto();
            QImage cover = Snapshot::previewCover(desk, QRect(at, photo.size()), sampleMarks(),
                                                        {{QStringLiteral("x"), QStringLiteral("前台电脑")},
                                                         {QStringLiteral("y"), QStringLiteral("书房电脑")}});
            Ux::CardDialog *reply = Snapshot::replyDialog(photo, QStringLiteral("前台电脑"), QStringLiteral("小橘"), {});
            reply->setAttribute(Qt::WA_DontShowOnScreen);
            reply->show();
            QImage replyShot = reply->grab().toImage();
            reply->close();
            cover.setDevicePixelRatio(1); // laid out in real pixels
            replyShot.setDevicePixelRatio(1);
            QImage snapSheet(QSize(qMax(cover.width(), replyShot.width()) + 20, cover.height() + replyShot.height() + 30),
                             QImage::Format_ARGB32_Premultiplied);
            snapSheet.fill(QColor("#E6EBF0"));
            QPainter ssp(&snapSheet);
            ssp.drawImage(10, 10, cover);
            ssp.drawImage(10, cover.height() + 20, replyShot);
            ssp.end();
            if (cover.isNull() || !snapSheet.save(out.left(out.size() - 4) + "-snapshot.png"))
                return 1;
        }

        // toasts: quick call, clipboard (text / link / image), reminders
        {
            Courier demoCourier(&demoLink, &demoDiscovery, &scratch);
            QList<QPixmap> shots;
            Polls demoPolls(&demoLink, &demoDiscovery);
            QList<QWidget *> extra{
                Ux::voteCard(QStringLiteral("「书房电脑」申请加入小组"),
                             QStringLiteral("「客厅电脑」已经和它核对过数字。现在 1 票同意，需要 2 票。")),
                Ux::voteCard(QStringLiteral("提议把「旧笔记本」移出小组"),
                             QStringLiteral("由「客厅电脑」提出。现在 1 票同意，需要 2 票（被移出的电脑不投票）。"))};
            for (QWidget *w : demoCourier.previewToasts() + demoPolls.previewDialogs() + extra) {
                w->setAttribute(Qt::WA_DontShowOnScreen);
                w->show();
                w->adjustSize();
                static_cast<Ux::CardDialog *>(w)->fitHeight();
                shots << w->grab();
                w->hide();
                w->deleteLater();
            }
            const qreal tdpr = shots.value(0).devicePixelRatio();
            int colW = 0;
            for (const QPixmap &s : shots)
                colW = qMax(colW, int(s.width() / tdpr));
            QList<int> heights{0, 0};
            QList<QPoint> pos;
            for (const QPixmap &s : shots) {
                const int c = heights[0] <= heights[1] ? 0 : 1;
                pos << QPoint(c * colW, heights[c]);
                heights[c] += int(s.height() / tdpr);
            }
            QImage toastSheet(QSize(2 * colW, qMax(heights[0], heights[1])) * tdpr, QImage::Format_ARGB32_Premultiplied);
            toastSheet.setDevicePixelRatio(tdpr);
            QPainter tp(&toastSheet);
            QLinearGradient tbg(0, 0, toastSheet.width(), toastSheet.height());
            tbg.setColorAt(0, QColor("#DCE6EF"));
            tbg.setColorAt(1, QColor("#EFE4D8"));
            tp.fillRect(QRectF(0, 0, toastSheet.width(), toastSheet.height()), tbg);
            for (int i = 0; i < shots.size(); ++i)
                tp.drawPixmap(pos[i], shots[i]);
            tp.end();
            if (!toastSheet.save(out.left(out.size() - 4) + "-toasts.png"))
                return 1;
        }

        // third sheet: menu icons before/after at this screen's scaling, magnified 4x
        const QList<Ux::Icon> icons{Ux::Icon::Note, Ux::Icon::File, Ux::Icon::Summon, Ux::Icon::Spawn,
                                    Ux::Icon::Layout, Ux::Icon::Rename, Ux::Icon::Pair, Ux::Icon::Unpair,
                                    Ux::Icon::Bell, Ux::Icon::Broadcast, Ux::Icon::Poll,
                                    Ux::Icon::Quit};
        const int menuIcon = 16; // logical size Qt menus use
        const int dev = qRound(menuIcon * dpr), zoom = 4, cell = dev * zoom + 12;
        QImage cmp(cell * icons.size() + 12, cell * 2 + 140, QImage::Format_ARGB32_Premultiplied);
        cmp.fill(QColor("#FFFBF5"));
        QPainter cp(&cmp);
        for (int i = 0; i < icons.size(); ++i) {
            // before: a 16 px icon stretched to the screen's scale
            const QPixmap logical = Ux::icon(icons[i]).pixmap(QSize(menuIcon, menuIcon) / dpr);
            QImage before = logical.toImage().scaled(dev, dev, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            QImage after = Ux::icon(icons[i]).pixmap(QSize(menuIcon, menuIcon)).toImage();
            cp.drawImage(QRect(12 + i * cell, 12, dev * zoom, dev * zoom), before.scaled(dev * zoom, dev * zoom));
            cp.drawImage(QRect(12 + i * cell, 12 + cell, dev * zoom, dev * zoom), after.scaled(dev * zoom, dev * zoom));
        }
        // tray icon at common sizes, at 1:1
        int x = 12;
        for (int s : {16, 24, 32, 48, 64, 128}) {
            const QPixmap t = makeIcon(QColor("#f4a259")).pixmap(s, s);
            cp.drawPixmap(x, cell * 2 + 4, t);
            x += t.width() + 16;
        }
        cp.end();
        return cmp.save(out.left(out.size() - 4) + "-icons.png") ? 0 : 1;
    }

    if (parser.isSet(previewOpt)) {
        const QColor coat(parser.value(colorOpt));
        return KittenArt::renderPreview(coat.isValid() ? coat : QColor("#f4a259")).save(parser.value(previewOpt)) ? 0 : 1;
    }

    if (parser.isSet(renderPickerOpt)) { // the built-in pets only (nothing of this computer's own)
        const QList<PetPack> built = PetPacks::scan(PetPacks::builtInRoots(parser.value(spritesOpt)),
                                                    QDir::temp().filePath("lanpet-no-pets"));
        return renderPetPicker(built, PetPacks::defaultId()).save(parser.value(renderPickerOpt)) ? 0 : 1;
    }
    if (parser.isSet(sheetOpt) && !parser.isSet(spritesOpt) && !parser.isSet(checkPetOpt)) {
        const QColor fur(parser.value(colorOpt));
        return Kitten::renderSheet(fur.isValid() ? fur : QColor("#f4a259")).save(parser.value(sheetOpt)) ? 0 : 1;
    }
    if (parser.isSet(sheetOpt) && !parser.isSet(checkPetOpt)) { // --sprites DIR --render-sheet FILE: check the image art
        SpriteKitten art;
        if (!art.load(parser.value(spritesOpt), qBound(48, parser.value(sizeOpt).toInt(), 256), 1.0))
            return 1;
        return art.renderSheet().save(parser.value(sheetOpt)) ? 0 : 1;
    }

    if (parser.isSet(checkPetOpt)) {
        QString report;
        const bool ok = PetPacks::check(parser.value(checkPetOpt), &report);
        QTextStream console(stdout);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        console.setCodec("UTF-8");
#endif
        console << report << '\n';
        if (parser.isSet(sheetOpt)) {
            SpriteKitten art;
            if (art.load(parser.value(checkPetOpt), qBound(48, parser.value(sizeOpt).toInt(), 256), 1.0))
                art.renderSheet().save(parser.value(sheetOpt));
        }
        return ok ? 0 : 1;
    }
    if (parser.isSet(testAutostartOpt)) {
        const QString profile = parser.value(profileOpt);
        QTextStream out(stdout);
        QString error;
        const bool on = Autostart::setEnabled(profile, true, &error);
        out << "on: " << on << " enabled=" << Autostart::isEnabled(profile) << " at " << Autostart::location(profile) << " " << error << '\n';
#ifdef Q_OS_WIN
        out << "  command: "
            << QSettings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run", QSettings::NativeFormat)
                   .value("lanpet-" + profile).toString()
            << '\n';
#endif
        const bool off = Autostart::setEnabled(profile, false, &error);
        out << "off: " << off << " enabled=" << Autostart::isEnabled(profile) << " " << error << '\n';
        return on && off && !Autostart::isEnabled(profile) ? 0 : 1;
    }

    if (parser.isSet(configDirOpt)) // tests: settings, pets and synced packs in a folder of their own
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, parser.value(configDirOpt));
    QSettings settings(QSettings::IniFormat, QSettings::UserScope, "lanpet",
                       "lanpet-" + parser.value(profileOpt));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    settings.setIniCodec("UTF-8"); // readable Chinese names in the file (Qt 6 does this by default)
#endif
    QString id = settings.value("id").toString();
    if (id.isEmpty()) {
        id = QUuid::createUuid().toString().mid(1, 36); // strip braces (works before Qt 5.11)
        settings.setValue("id", id);
    }

    // Load the art first: dialogs (including the first-run one) use the kitten as avatar.
    // Pet packs: built into the program folder, or added by the user next to the settings.
    SpriteKitten sprites;
    bool haveSprites = false;
    const QString petsDir = PetPacks::userDir(settings.fileName());
    const QString syncedRoot = PetPacks::syncedDir(settings.fileName()); // packs other computers sent
    const QStringList packRoots = PetPacks::builtInRoots(parser.value(spritesOpt));
    QList<PetPack> packs = PetPacks::scan(packRoots, petsDir, syncedRoot);
    QString currentPack, currentHash, currentName; // what the pet is wearing
    const int petSize = qBound(48, parser.value(sizeOpt).toInt(), 256);
    const qreal petDpr = QGuiApplication::primaryScreen()->devicePixelRatio();
    if (parser.isSet(petPackOpt))
        settings.setValue("pet/pack", parser.value(petPackOpt));
    {
        // the pack the pet wore when last seen here (exact version first), then any
        const QString lastId = settings.value("pet/pack", PetPacks::defaultId()).toString();
        const QString lastHash = parser.isSet(petPackOpt) ? QString() : settings.value("pet/packHash").toString();
        QList<const PetPack *> wanted;
        if (!lastHash.isEmpty())
            wanted << PetPacks::find(packs, lastId, lastHash);
        wanted << PetPacks::find(packs, lastId) << PetPacks::find(packs, PetPacks::defaultId());
        for (const PetPack &p : qAsConst(packs))
            wanted << &p;
        for (const PetPack *p : qAsConst(wanted)) {
            if (p && p->usable() && sprites.load(p->dir, petSize, petDpr)) {
                haveSprites = true;
                currentPack = p->id;
                currentHash = p->hash;
                currentName = p->name;
                Ux::setMascot(sprites.frame(p->avatar, 0));
                break;
            }
        }
    }

    PetConfig cfg;
    if (haveSprites)
        cfg.sprites = &sprites;
    if (parser.isSet(nameOpt)) {
        cfg.name = cleanName(parser.value(nameOpt));
    } else if (settings.contains("name")) {
        cfg.name = settings.value("name").toString();
    } else { // first run: let the user name this computer (the host name is the default)
        cfg.name = askName(cleanName(QSysInfo::machineHostName()), true);
        if (cfg.name.isEmpty())
            cfg.name = cleanName(QSysInfo::machineHostName());
        settings.setValue("name", cfg.name);
    }
    if (cfg.name.isEmpty())
        cfg.name = QStringLiteral("lanpet");
    cfg.color = QColor(parser.value(colorOpt));
    if (!cfg.color.isValid())
        cfg.color = QColor("#f4a259");
    cfg.demo = parser.isSet(demoOpt);
    cfg.traceActions = parser.isSet(traceOpt);
    cfg.visitSeconds = parser.value(testStayOpt).toDouble();
    if (parser.isSet(traceLedgesOpt))
        Ledges::setTrace(true);
    cfg.ownerId = id;
    cfg.ownerName = cfg.name;

    g_tag = cfg.name;
    if (parser.isSet(logOpt)) {
        g_log = new QFile(parser.value(logOpt), &app);
        if (!g_log->open(QIODevice::WriteOnly | QIODevice::Append))
            g_log = nullptr;
    }
    qInstallMessageHandler(logHandler);

    Trust trust(&settings);
    if (trust.identityReset()) // shown once the app is running (the tray exists by then)
        QTimer::singleShot(1500, [] {
            Ux::message(QStringLiteral("需要重新加入小组"),
                        QStringLiteral("这台电脑保存的身份密钥无法解开（可能是 Windows 账户重置过，或设置文件从别的电脑拷来），"
                                       "已经换了一把新密钥。请退出小组后重新申请加入。"),
                        true);
        });
    PeerLink link(&trust);
    const quint16 port = parser.value(portOpt).toUShort();
    if (!link.listen(port)) {
        qCritical().noquote() << "cannot listen on port" << port << ":" << link.errorString();
        Ux::message(QStringLiteral("lanpet 启动失败"),
                    QStringLiteral("端口 %1 被占用了，可能已经开着一个 lanpet。\n（%2）").arg(port).arg(link.errorString()),
                    true);
        return 1;
    }

    Discovery discovery(id, cfg.name, port);
    if (parser.isSet(testDiscoveryOpt)) {
        const QStringList parts = parser.value(testDiscoveryOpt).split(':');
        QList<quint16> beaconPorts;
        for (const QString &p : parts.value(1).split(',')) // (no SkipEmptyParts: its spelling differs across Qt 5.x)
            if (!p.isEmpty())
                beaconPorts << p.toUShort();
        discovery.setTestPorts(parts.value(0).toUShort(), beaconPorts);
    }
    discovery.start();
    QObject::connect(&app, &QCoreApplication::aboutToQuit, &discovery, &Discovery::sayGoodbye);
    QObject::connect(&trust, &Trust::changed, &discovery, &Discovery::peersChanged);
    Group group(&trust, &link, &discovery, &settings, id);
    group.setSelfName(cfg.name);
    discovery.setPairedCheck([&group](const QString &peerId) { return group.isMember(peerId); });
    if (parser.isSet(testVoteOpt))
        group.setAutoVote(parser.value(testVoteOpt) == "yes" ? 1 : 0);
    qInfo().noquote() << "listening on port" << port << "| id" << id.left(8) << "|" << group.statusText();

    Pairing pairing(&trust, &link, &discovery, id, cfg.name);
    pairing.setAutoConfirm(parser.isSet(autoConfirmOpt));
    pairing.setSponsorCheck([&group](const QString &peerId) { return group.sponsorCheck(peerId); });
    pairing.setGroupName([&group] { return group.isMemberHere() ? group.groupName() : QString(); });
    QObject::connect(&pairing, &Pairing::verified, &group, &Group::verified);
    QObject::connect(&pairing, &Pairing::cancelled, &group, &Group::cancelled);
    link.setPlainHandler([&pairing](const QJsonObject &message, const QHostAddress &from) {
        return pairing.handle(message, from);
    });

    if (cfg.sprites)
        qInfo().noquote() << "pet:" << currentPack << "|" << QDir(sprites.directory()).canonicalPath() << "|"
                          << sprites.loadedNames().size() << "actions | size" << parser.value(sizeOpt) << "px";
    else
        qInfo().noquote() << "no sprites found, using the code-drawn kitten";

    // pet packs travel with visiting pets (see PetSync)
    PetSync petSync(&link, &discovery,
                    [&packs](const QString &id, const QString &hash) { return PetPacks::find(packs, id, hash); },
                    syncedRoot);
    Yard yard(cfg, &link, &discovery, &petSync,
              [&packs](const QString &id, const QString &hash) { return PetPacks::find(packs, id, hash); },
              [&] { packs = PetPacks::scan(packRoots, petsDir, syncedRoot); }, petSize, petDpr);
    PetWidget &pet = yard.own();
    if (parser.isSet(closedOpt))
        yard.setClosed(true);

    FileTransfer transfers(&link, &discovery);
    if (parser.isSet(downloadOpt))
        transfers.setDownloadDir(parser.value(downloadOpt));
    transfers.setAutoAccept(parser.isSet(autoAcceptOpt));
    Courier courier(&link, &discovery, &settings);
    courier.setSelfName(cfg.name);
    Polls polls(&link, &discovery);
    Broadcast broadcast(&link, &discovery, &settings);
    broadcast.setSelf(discovery.id(), cfg.name);
    polls.setSelf(discovery.id(), cfg.name);
    polls.setSavedLists([&group] {
        Polls::SavedLists out;
        for (const Group::List &l : group.lists())
            out << qMakePair(l.name, l.ids);
        return out;
    });
    pet.setPack(currentPack, currentHash, currentName);
    link.setHandler([&yard, &transfers, &courier, &petSync, &polls, &group, &broadcast](const QJsonObject &message,
                                                                                       const QString &senderId) {
        const QString type = message.value("type").toString();
        if (group.handles(type))
            return group.handle(message, senderId);
        if (broadcast.handles(type))
            return broadcast.handle(message, senderId);
        if (type.startsWith("poll-"))
            return polls.handle(message, senderId);
        if (type.startsWith("file-"))
            return transfers.handle(message, senderId);
        if (type.startsWith("pack-"))
            return petSync.handle(message, senderId);
        if (type == "nudge" || type == "clip" || type == "reminder" || type == "snap-ask")
            return courier.handle(message, senderId);
        if (yard.handles(type))
            return yard.handle(message, senderId);
        return QJsonObject{{"type", "error"}, {"reason", "unknown type"}};
    });
    QObject::connect(&courier, &Courier::petReact, &yard, &Yard::react);
    QObject::connect(&yard, &Yard::parcelDelivered, &transfers, &FileTransfer::parcelArrived);
    QObject::connect(&transfers, &FileTransfer::status, &yard,
                     [&yard](const QString &text, double progress) { yard.showStatus(text, 150, progress); });

    QSystemTrayIcon tray(makeIcon(cfg.color));
    tray.setContextMenu(pet.menu());

    // ---- sticky notes: delivered notes stay on screen until closed ----
    NoteBoard notes(&settings);
    notes.restore();
    QObject::connect(&yard, &Yard::noteDelivered, &notes,
                     [&notes](const QString &fromId, const QString &fromName, const QString &text, const QPoint &near) {
                         notes.add(fromId, fromName, text, near);
                     });
    QObject::connect(&yard, &Yard::photoDelivered, &notes,
                     [&notes](const QString &fromId, const QString &fromName, const QString &caption,
                              const QJsonObject &photo, const QPoint &near) {
                         if (!notes.addPhoto(fromId, fromName, caption, photo, near))
                             notes.add(fromId, fromName, Snapshot::legacyText(caption), near);
                     });
    QObject::connect(&notes, &NoteBoard::replyRequested, &pet, [&](const QString &peerId, const QString &peerName) {
        if (!discovery.find(peerId, nullptr)) {
            Ux::message(QStringLiteral("暂时没法回复"), QStringLiteral("「%1」现在不在线。").arg(peerName));
            return;
        }
        const QString text = Ux::askLongText(QStringLiteral("回复「%1」").arg(peerName),
                                             QString(), 200,
                                             QStringLiteral("交给%1").arg(pet.petName()), QStringLiteral("想说点什么？"));
        if (!text.isEmpty()) // the pet calls in first if it is out visiting
            yard.whenFree([&pet, peerId, text] { return pet.sendNote(peerId, text); });
    });

    // ---- the group, just above "退出" ----
    QMenu *menu = pet.menu();
    QAction *quitAction = menu->actions().last();
    auto *groupMenu = new QMenu(QStringLiteral("小组"), menu);
    Ux::styleMenu(groupMenu);
    groupMenu->setIcon(Ux::icon(Ux::Icon::Pair));
    QAction *pairAction = menu->insertMenu(quitAction, groupMenu);
    menu->insertSeparator(quitAction);

    // a vote: a card at the bottom right that stays until answered
    QHash<QString, QPointer<Ux::CardDialog>> voteCards;
    auto showVote = [&](const Group::Proposal &p) {
        if (voteCards.value(p.pid))
            return;
        const QString who = group.memberName(p.subject.id);
        const QString title = p.kind == "join" ? QStringLiteral("「%1」申请加入小组").arg(who)
                                               : QStringLiteral("提议把「%1」移出小组").arg(who);
        const QString sub = p.kind == "join"
            ? QStringLiteral("「%1」已经和它核对过数字。现在 %2 票同意，需要 %3 票。")
                  .arg(group.memberName(p.proposer)).arg(p.yes).arg(p.needed)
            : QStringLiteral("由「%1」提出。现在 %2 票同意，需要 %3 票（被移出的电脑不投票）。")
                  .arg(group.memberName(p.proposer)).arg(p.yes).arg(p.needed);
        Ux::CardDialog *t = Ux::voteCard(title, sub);
        auto *no = t->findChild<QPushButton *>("no");
        auto *yes = t->findChild<QPushButton *>("yes");
        const QString pid = p.pid;
        QObject::connect(no, &QPushButton::clicked, t, [&group, t, pid] {
            group.vote(pid, false);
            t->close();
        });
        QObject::connect(yes, &QPushButton::clicked, t, [&group, t, pid] {
            group.vote(pid, true);
            t->close();
        });
        voteCards.insert(pid, t);
        Ux::showToast(t, 0);
    };
    QObject::connect(&group, &Group::voteNeeded, &tray, showVote);
    QTimer::singleShot(4000, &group, [&] { // votes still open from before this start
        for (const Group::Proposal &p : group.waitingForMyVote())
            showVote(p);
    });
    QObject::connect(&group, &Group::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });
    QObject::connect(&group, &Group::changed, &tray, [&] { // a decided vote: its card goes
        const QList<Group::Proposal> open = group.waitingForMyVote();
        for (auto it = voteCards.begin(); it != voteCards.end(); ++it) {
            bool stillOpen = false;
            for (const Group::Proposal &p : open)
                stillOpen = stillOpen || p.pid == it.key();
            if (!stillOpen && it.value())
                it.value()->close();
        }
    });

    auto applyToJoin = [&] {
        const QList<PeerInfo> candidates = discovery.peers(true);
        if (candidates.isEmpty()) {
            tray.showMessage("lanpet", QStringLiteral("附近没有发现别的电脑。\n请确认对方也开着 lanpet，并且在同一个局域网里。"));
            return;
        }
        QList<Ux::Choice> choices;
        for (const PeerInfo &peer : candidates)
            choices << Ux::Choice{peer.name, peer.groupId.isEmpty()
                                                 ? QStringLiteral("还没有小组：和它一起组成新小组")
                                                 : QStringLiteral("小组「%1」· %2 人").arg(peer.groupName).arg(peer.groupSize)};
        const int i = Ux::choose(QStringLiteral("加入哪台电脑所在的小组？"),
                                 QStringLiteral("和它核对一次数字，再由组里的成员投票，过半同意就加入。"), choices);
        if (i < 0)
            return;
        pairing.startWith(candidates.at(i));
        tray.showMessage("lanpet", QStringLiteral("已发出申请，两边屏幕上会显示要核对的数字。"));
    };
    auto createGroup = [&] {
        const QString name = Ux::askText(QStringLiteral("新建小组"), QStringLiteral("一台电脑只能在一个小组里。别的电脑通过“加入小组…”申请进来。"),
                                         QString(), 20, QStringLiteral("新建"), QStringLiteral("小组名称，比如：设计部"));
        if (!name.trimmed().isEmpty() && group.create(name))
            tray.showMessage("lanpet", QStringLiteral("小组「%1」建好了。").arg(group.groupName()));
    };
    auto editList = [&](const Group::List &list) {
        Ux::CardDialog d(list.lid.isEmpty() ? QStringLiteral("新建常用名单") : QStringLiteral("修改常用名单"),
                         QStringLiteral("群发、问大家时可以一下选中这些电脑。全组都能看到和使用。"));
        auto *name = new QLineEdit(list.name);
        name->setMaxLength(20);
        name->setPlaceholderText(QStringLiteral("名单名称，比如：午饭搭子"));
        d.body()->addWidget(name);
        QList<QCheckBox *> boxes;
        for (const Group::Member &m : group.members()) {
            if (m.id == discovery.id())
                continue;
            auto *box = new QCheckBox(m.name);
            box->setChecked(list.ids.contains(m.id));
            box->setProperty("memberId", m.id);
            d.body()->addWidget(box);
            boxes << box;
        }
        bool remove = false;
        if (!list.lid.isEmpty()) {
            QPushButton *del = d.addButton(QStringLiteral("删除名单"), Ux::CardDialog::Role::Danger);
            QObject::connect(del, &QPushButton::clicked, &d, [&d, &remove] {
                remove = true;
                d.accept();
            });
        }
        QPushButton *cancel = d.addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
        QPushButton *ok = d.addButton(QStringLiteral("保存"), Ux::CardDialog::Role::Primary);
        QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
        QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
        auto validate = [name, ok, boxes] {
            bool any = false;
            for (QCheckBox *b : boxes)
                any = any || b->isChecked();
            ok->setEnabled(!name->text().trimmed().isEmpty() && any);
        };
        QObject::connect(name, &QLineEdit::textChanged, &d, validate);
        for (QCheckBox *b : boxes)
            QObject::connect(b, &QCheckBox::toggled, &d, validate);
        validate();
        name->setFocus();
        if (d.exec() != QDialog::Accepted)
            return;
        if (remove) {
            group.deleteList(list.lid);
            return;
        }
        QStringList ids;
        for (QCheckBox *b : boxes)
            if (b->isChecked())
                ids << b->property("memberId").toString();
        group.saveList(list.lid, name->text(), ids);
    };
    auto manageLists = [&] {
        const QList<Group::List> lists = group.lists();
        QList<Ux::Choice> choices;
        for (const Group::List &l : lists) {
            QStringList names;
            for (const QString &mid : l.ids)
                names << group.memberName(mid);
            choices << Ux::Choice{l.name, names.isEmpty() ? QStringLiteral("（里面的电脑都不在组里了）") : names.join(QStringLiteral("、"))};
        }
        choices << Ux::Choice{QStringLiteral("＋ 新建名单"), QString()};
        const int i = Ux::choose(QStringLiteral("常用名单"), QStringLiteral("点一个名单修改，或者新建一个。"), choices);
        if (i < 0)
            return;
        editList(i < lists.size() ? lists.at(i) : Group::List());
    };
    auto proposeKick = [&] {
        QList<Group::Member> others;
        for (const Group::Member &m : group.members())
            if (m.id != discovery.id())
                others << m;
        if (others.isEmpty()) {
            tray.showMessage("lanpet", QStringLiteral("小组里只有你自己。"));
            return;
        }
        QList<Ux::Choice> choices;
        for (const Group::Member &m : others)
            choices << Ux::Choice{m.name, discovery.find(m.id, nullptr) ? QStringLiteral("在线") : QStringLiteral("不在线")};
        const int i = Ux::choose(QStringLiteral("提议把谁移出小组？"),
                                 QStringLiteral("其余成员过半同意才会移出；被移出的电脑 24 小时内不能再申请。"), choices);
        if (i < 0)
            return;
        const Group::Member m = others.at(i);
        if (!Ux::confirm(QStringLiteral("提议把「%1」移出小组？").arg(m.name),
                         QStringLiteral("你算赞成一票，其余成员会收到投票。"), QStringLiteral("提议移出"), true))
            return;
        const QString why = group.proposeKick(m.id);
        tray.showMessage("lanpet", why.isEmpty() ? QStringLiteral("已提出，等其余成员投票。") : why);
    };
    auto renameGroup = [&] {
        const QString name = Ux::askText(QStringLiteral("修改小组名称"), QString(), group.groupName(), 20,
                                         QStringLiteral("保存"));
        if (!name.trimmed().isEmpty() && name.trimmed() != group.groupName())
            group.rename(name);
    };
    auto leaveGroup = [&] {
        if (!Ux::confirm(QStringLiteral("退出小组「%1」？").arg(group.groupName()),
                         QStringLiteral("退出后宠物不再去组里的电脑，也不再收它们的消息和文件；以后要重新申请加入。"),
                         QStringLiteral("退出小组"), true))
            return;
        group.leave();
    };
    QObject::connect(menu, &QMenu::aboutToShow, groupMenu, [&, groupMenu, pairAction] {
        groupMenu->clear();
        if (group.isMemberHere()) {
            pairAction->setText(QStringLiteral("小组「%1」").arg(group.groupName()));
            for (const Group::Member &m : group.members()) {
                const bool self = m.id == discovery.id();
                const QString state = self ? QStringLiteral("（本机）")
                                           : discovery.find(m.id, nullptr) ? QString() : QStringLiteral("（不在线）");
                groupMenu->addAction(m.name + state)->setEnabled(false);
            }
            groupMenu->addSeparator();
            const QList<Group::Proposal> mine = group.waitingForMyVote();
            for (const Group::Proposal &p : mine) {
                const QString text = p.kind == "join" ? QStringLiteral("投票：「%1」申请加入").arg(p.subject.name)
                                                      : QStringLiteral("投票：移出「%1」").arg(p.subject.name);
                QObject::connect(groupMenu->addAction(text), &QAction::triggered, &group, [showVote, p] { showVote(p); });
            }
            for (const Group::Proposal &p : group.openProposals()) {
                bool waiting = false;
                for (const Group::Proposal &q : mine)
                    waiting = waiting || q.pid == p.pid;
                if (waiting)
                    continue;
                const QString text = p.kind == "join" ? QStringLiteral("「%1」申请加入：%2/%3 票").arg(p.subject.name).arg(p.yes).arg(p.needed)
                                                      : QStringLiteral("移出「%1」：%2/%3 票").arg(p.subject.name).arg(p.yes).arg(p.needed);
                groupMenu->addAction(text)->setEnabled(false);
            }
            if (!group.openProposals().isEmpty())
                groupMenu->addSeparator();
            QObject::connect(groupMenu->addAction(QStringLiteral("常用名单…")), &QAction::triggered, &group, manageLists);
            QObject::connect(groupMenu->addAction(QStringLiteral("提议移出成员…")), &QAction::triggered, &group, proposeKick);
            QObject::connect(groupMenu->addAction(QStringLiteral("修改小组名称…")), &QAction::triggered, &group, renameGroup);
            groupMenu->addSeparator();
            QObject::connect(groupMenu->addAction(QStringLiteral("退出小组…")), &QAction::triggered, &group, leaveGroup);
        } else if (group.applying() || group.statusText().startsWith(QStringLiteral("等"))) {
            pairAction->setText(QStringLiteral("小组（申请中）"));
            groupMenu->addAction(group.statusText())->setEnabled(false);
        } else {
            pairAction->setText(QStringLiteral("小组"));
            QObject::connect(groupMenu->addAction(QStringLiteral("新建小组…")), &QAction::triggered, &group, createGroup);
            QObject::connect(groupMenu->addAction(QStringLiteral("加入小组…")), &QAction::triggered, &group, applyToJoin);
        }
    });
    // ---- sending files: drop them on the pet, or pick them from the tray menu ----
    auto sendFiles = [&](const QStringList &paths, const QString &toPeerId) {
        const QList<PeerInfo> peers = discovery.peers();
        if (peers.isEmpty()) {
            tray.showMessage("lanpet", QStringLiteral("组里没有在线的电脑。"));
            return;
        }
        QString peerId = toPeerId.isEmpty() ? peers.first().id : toPeerId; // dropped on a visitor: its owner
        if (toPeerId.isEmpty() && peers.size() > 1) {
            QList<Ux::Choice> choices;
            for (const PeerInfo &peer : peers)
                choices << Ux::Choice{peer.name, peer.address.toString()};
            const int i = Ux::choose(QStringLiteral("把文件发给谁？"), QString(), choices);
            if (i < 0)
                return;
            peerId = peers.at(i).id;
        }
        QString error;
        const QJsonObject parcel = transfers.prepare(paths, peerId, &error);
        if (parcel.isEmpty()) {
            tray.showMessage("lanpet", error);
            return;
        }
        yard.whenFree([&pet, parcel, peerId] { return pet.carryParcel(parcel, peerId); });
    };
    QObject::connect(&yard, &Yard::filesDropped, &transfers, sendFiles);
    QAction *sendFileAction = new QAction(Ux::icon(Ux::Icon::File), QStringLiteral("发送文件…"), menu);
    menu->insertAction(menu->actions().value(1), sendFileAction);
    QObject::connect(sendFileAction, &QAction::triggered, &transfers, [&] {
        const QStringList paths = QFileDialog::getOpenFileNames(nullptr, QStringLiteral("选择要让%1送去的文件").arg(pet.petName()));
        if (!paths.isEmpty())
            sendFiles(paths, QString());
    });
    auto lastFolder = std::make_shared<QString>();
    QObject::connect(&transfers, &FileTransfer::received, &tray, [&tray, &yard, lastFolder](const QString &text, const QString &folder) {
        *lastFolder = folder;
        yard.showStatus(text + QStringLiteral("\n已保存到 下载/lanpet"), 300);
        tray.showMessage("lanpet", text + QStringLiteral("\n点这里打开文件夹"));
    });
    QObject::connect(&tray, &QSystemTrayIcon::messageClicked, &tray, [lastFolder] {
        if (!lastFolder->isEmpty())
            QDesktopServices::openUrl(QUrl::fromLocalFile(*lastFolder));
    });
    QObject::connect(&transfers, &FileTransfer::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });

    // ---- quick call, clipboard, reminders ----
    auto pickPeer = [&](const QString &title, const QString &subtitle) -> QString {
        const QList<PeerInfo> peers = discovery.peers();
        if (peers.isEmpty()) {
            Ux::message(QStringLiteral("组里没有在线的电脑"), QStringLiteral("先加入一个小组，并确认组里别的电脑开着 lanpet。"));
            return QString();
        }
        if (peers.size() == 1)
            return peers.first().id;
        QList<Ux::Choice> choices;
        for (const PeerInfo &peer : peers)
            choices << Ux::Choice{peer.name, peer.address.toString()};
        const int i = Ux::choose(title, subtitle, choices);
        return i < 0 ? QString() : peers.at(i).id;
    };
    QAction *afterFile = menu->actions().value(menu->actions().indexOf(sendFileAction) + 1);
    auto *nudgeMenu = new QMenu(QStringLiteral("叫一下"), menu);
    Ux::styleMenu(nudgeMenu);
    nudgeMenu->setIcon(Ux::icon(Ux::Icon::Bell));
    for (const QString &phrase : {QStringLiteral("吃饭啦！"), QStringLiteral("来一下～"), QStringLiteral("开会了！"),
                                  QStringLiteral("下班啦！"), QStringLiteral("在吗？")}) {
        QObject::connect(nudgeMenu->addAction(phrase), &QAction::triggered, &courier, [&, phrase] {
            const QString peerId = pickPeer(QStringLiteral("叫谁？"), phrase);
            if (!peerId.isEmpty())
                courier.nudge(peerId, phrase);
        });
    }
    nudgeMenu->addSeparator();
    QObject::connect(nudgeMenu->addAction(QStringLiteral("自己写一句…")), &QAction::triggered, &courier, [&] {
        const QString text = Ux::askText(QStringLiteral("叫一下"), QString(),
                                         QString(), 30, QStringLiteral("喊！"), QStringLiteral("比如：快递到了"));
        if (text.isEmpty())
            return;
        const QString peerId = pickPeer(QStringLiteral("叫谁？"), text);
        if (!peerId.isEmpty())
            courier.nudge(peerId, text);
    });
    menu->insertMenu(afterFile, nudgeMenu);
    // 截图: pick part of a screen, then copy, save, or have the pet carry it as a photo note
    auto sendPhoto = [&](const QImage &image, const QString &peerId, const QString &caption) {
        QString error;
        const QJsonObject photo = Snapshot::encode(image, &error);
        if (photo.isEmpty()) {
            Ux::message(QStringLiteral("截图送不了"), error, true);
            return;
        }
        yard.whenFree([&pet, peerId, photo, caption] { return pet.sendPhoto(peerId, photo, caption); });
    };
    QObject::connect(&notes, &NoteBoard::photoReplyRequested, &pet,
                     [&](const QString &peerId, const QString &peerName, const QString &photoPath) {
                         if (!discovery.find(peerId, nullptr)) {
                             Ux::message(QStringLiteral("暂时没法回复"), QStringLiteral("「%1」现在不在线。").arg(peerName));
                             return;
                         }
                         Snapshot::replyOn(photoPath, peerName, pet.petName(),
                                           [sendPhoto, peerId](const QImage &image, const QString &caption) {
                                               sendPhoto(image, peerId, caption);
                                           });
                     });
    auto snapOptions = [&] {
        Snapshot::Options o;
        for (const PeerInfo &peer : discovery.peers())
            o.peers << Snapshot::Peer{peer.id, peer.name};
        o.petName = pet.petName();
        o.badge = settings.value("snapshot/badge", false).toBool();
        o.badgeChanged = [&settings](bool on) { settings.setValue("snapshot/badge", on); };
        return o;
    };
    QAction *snapAction = new QAction(Ux::icon(Ux::Icon::Camera), QStringLiteral("截图…"), menu);
    menu->insertAction(afterFile, snapAction);
    QObject::connect(snapAction, &QAction::triggered, &yard, [&] {
        // let the menu fade first, or it is in the picture
        QTimer::singleShot(250, &yard, [&] { Snapshot::start(snapOptions(), sendPhoto); });
    });
    // 请人截图: they agree and pick what to show; only then their pet brings it
    QAction *askSnapAction = new QAction(Ux::icon(Ux::Icon::Camera), QStringLiteral("请人截图…"), menu);
    menu->insertAction(afterFile, askSnapAction);
    QObject::connect(askSnapAction, &QAction::triggered, &courier, [&] {
        const QString peerId = pickPeer(QStringLiteral("请谁截图？"), QStringLiteral("对方同意后自己选截哪里"));
        if (peerId.isEmpty())
            return;
        PeerInfo peer;
        discovery.find(peerId, &peer);
        const QString text = Ux::askText(QStringLiteral("请「%1」截图").arg(peer.name), QStringLiteral("说说想看什么"),
                                         QStringLiteral("帮我截个图看看"), 60, QStringLiteral("请他截"),
                                         QStringLiteral("比如：打印机报错的那个窗口"));
        if (!text.isEmpty())
            courier.askSnapshot(peerId, text);
    });
    QObject::connect(&courier, &Courier::snapshotAsked, &yard,
                     [&](const QString &fromId, const QString &fromName, const QString &text) {
                         PeerInfo peer;
                         if (!discovery.find(fromId, &peer)) {
                             Ux::message(QStringLiteral("没法送过去"), QStringLiteral("「%1」现在不在线。").arg(fromName));
                             return;
                         }
                         Snapshot::Options o = snapOptions();
                         o.peers = {Snapshot::Peer{peer.id, peer.name}};
                         o.ask = text.isEmpty() ? QStringLiteral("「%1」请你截个图").arg(peer.name)
                                                : QStringLiteral("「%1」请你截图：%2").arg(peer.name, text);
                         QTimer::singleShot(300, &yard, [o, sendPhoto] { Snapshot::start(o, sendPhoto); });
                     });
    QAction *clipAction = new QAction(Ux::icon(Ux::Icon::Clip), QStringLiteral("发送剪贴板…"), menu);
    menu->insertAction(afterFile, clipAction);
    QObject::connect(clipAction, &QAction::triggered, &courier, [&] {
        const QString peerId = pickPeer(QStringLiteral("剪贴板送给谁？"), QStringLiteral("文字、链接或图片都可以"));
        if (!peerId.isEmpty())
            courier.sendClipboard(peerId);
    });
    // clones look like the own pet
    auto petInfo = [&] {
        return QJsonObject{{"petName", currentName},
                           {"petColor", cfg.color.name()},
                           {"pack", QJsonObject{{"id", currentPack}, {"hash", currentHash}, {"name", currentName}}}};
    };
    auto corner = [] { // for a card when the own pet is not here
        const QRect a = QGuiApplication::primaryScreen()->availableGeometry();
        return QPoint(a.right() - 220, a.bottom() - 20);
    };

    // "问大家": clones of the pet ask every computer at once; the answers come back here
    polls.setPetInfo(petInfo);
    QAction *pollAction = new QAction(Ux::icon(Ux::Icon::Poll), QStringLiteral("问大家…"), menu);
    menu->insertAction(afterFile, pollAction);
    QObject::connect(pollAction, &QAction::triggered, &polls, [&] {
        const QJsonObject poll = polls.compose();
        if (!poll.isEmpty())
            polls.start(poll);
    });
    QObject::connect(&polls, &Polls::sentClones, &yard, &Yard::sendOffClones);
    QObject::connect(&polls, &Polls::askHere, &yard, [&](const QJsonObject &poll) {
        if (!yard.askHere(poll)) // the own pet is out or busy: just the card
            polls.ask(poll, corner());
    });
    QObject::connect(&polls, &Polls::cloneArrives, &yard,
                     [&yard](const QJsonObject &offer, const QString &ownerId) { yard.cloneArrives(offer, ownerId, QString()); });
    QObject::connect(&yard, &Yard::pollAsk, &polls, &Polls::ask);
    QObject::connect(&polls, &Polls::answered, &yard, [&](const QJsonObject &poll, int choice) {
        yard.pollAnswered(poll.value("id").toString(), choice); // the pet (or clone) waiting here reacts
        polls.vote(poll, choice);                               // the answer goes to whoever asked
    });
    QObject::connect(&polls, &Polls::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });
    if (parser.isSet(pollWaitOpt)) {
        yard.setPollWaitSeconds(parser.value(pollWaitOpt).toInt());
        polls.setWaitSeconds(parser.value(pollWaitOpt).toInt());
    }
    if (parser.isSet(testPollAnswerOpt)) { // "choice" or "choice@ms"
        const QStringList parts = parser.value(testPollAnswerOpt).split('@');
        polls.setAutoAnswer(parts.value(0).toInt(), parts.size() > 1 ? parts.value(1).toInt() : 1000);
    }
    if (parser.isSet(testPollOpt)) { // "seconds:question|option|option..."
        const QString spec = parser.value(testPollOpt);
        const int colon = spec.indexOf(':');
        const QStringList parts = spec.mid(colon + 1).split('|');
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &yard, [&, parts] {
            QStringList ids;
            for (const PeerInfo &peer : discovery.peers())
                ids << peer.id;
            const QJsonObject poll = polls.make(parts.value(0), parts.mid(1), ids);
            qInfo().noquote() << "poll: test poll to" << ids.size() << "computers";
            polls.start(poll);
        });
    }

    // "群发": clones take one message to many computers
    broadcast.setPetInfo(petInfo);
    broadcast.setMemberCheck([&group](const QString &id) { return group.isMember(id); });
    QObject::connect(&broadcast, &Broadcast::sentClones, &yard, &Yard::sendOffClones);
    QObject::connect(&broadcast, &Broadcast::cloneArrives, &yard, &Yard::cloneArrives);
    QObject::connect(&broadcast, &Broadcast::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });
    QObject::connect(&yard, &Yard::broadcastShown, &notes,
                     [&](const QString &bid, const QString &fromId, const QString &fromName, const QString &text,
                         const QPoint &near) {
                         notes.add(fromId, QStringLiteral("%1（群发）").arg(fromName), text, near, bid);
                         if (parser.isSet(testReadOpt))
                             QTimer::singleShot(parser.value(testReadOpt).toInt(), &broadcast,
                                                [&broadcast, bid] { broadcast.markRead(bid); });
                     });
    QObject::connect(&notes, &NoteBoard::keyClosed, &broadcast, &Broadcast::markRead);
    if (parser.isSet(quietOpt))
        broadcast.setQuiet(true);

    auto composeBroadcast = [&] {
        if (!group.isMemberHere()) {
            Ux::message(QStringLiteral("还没有小组"), QStringLiteral("群发只发给同一小组的电脑。先在托盘菜单“小组”里新建或加入一个。"));
            return;
        }
        if (const int wait = broadcast.secondsUntilNext()) {
            Ux::message(QStringLiteral("等一会儿再发"), QStringLiteral("1 分钟内只能群发一次，还要等 %1 秒。").arg(wait));
            return;
        }
        QList<Group::Member> others;
        for (const Group::Member &m : group.members())
            if (m.id != discovery.id())
                others << m;
        if (others.isEmpty()) {
            Ux::message(QStringLiteral("小组里只有你自己"), QStringLiteral("等别的电脑加入小组后再群发吧。"));
            return;
        }
        Ux::CardDialog d(QStringLiteral("群发"), QStringLiteral("%1的分身送到每台电脑，贴成便签；不在线的，上线后补发。").arg(pet.petName()));
        auto *edit = new QTextEdit;
        Emoji::prepare(edit);
        edit->setPlaceholderText(QStringLiteral("想对大家说什么？"));
        edit->setFixedHeight(96);
        d.body()->addWidget(edit);
        auto *who = new QLabel(QStringLiteral("发给谁"));
        who->setObjectName("hint");
        d.body()->addWidget(who);
        const int chipsAt = d.body()->count();
        QList<QCheckBox *> boxes;
        for (const Group::Member &m : others) {
            const bool online = discovery.find(m.id, nullptr);
            auto *box = new QCheckBox(online ? m.name : QStringLiteral("%1（不在线，上线后补发）").arg(m.name));
            box->setChecked(true);
            box->setProperty("memberId", m.id);
            box->setProperty("memberName", m.name);
            d.body()->addWidget(box);
            boxes << box;
        }
        const QList<Group::List> lists = group.lists();
        if (!lists.isEmpty()) {
            auto *row = new QHBoxLayout;
            row->setSpacing(6);
            auto addChip = [&](const QString &text, const QStringList &ids, bool all) {
                auto *chip = new QPushButton(text);
                chip->setProperty("role", "chip");
                chip->setFocusPolicy(Qt::NoFocus);
                row->addWidget(chip);
                QObject::connect(chip, &QPushButton::clicked, &d, [boxes, ids, all] {
                    for (QCheckBox *b : boxes)
                        b->setChecked(all || ids.contains(b->property("memberId").toString()));
                });
            };
            addChip(QStringLiteral("全部"), {}, true);
            for (const Group::List &l : lists)
                addChip(l.name, l.ids, false);
            row->addStretch();
            d.body()->insertLayout(chipsAt, row);
        }
        auto *counter = new QLabel;
        counter->setObjectName("mono");
        auto *footer = new QWidget;
        auto *footerRow = new QHBoxLayout(footer);
        footerRow->setContentsMargins(0, 0, 0, 0);
        footerRow->setSpacing(6);
        footerRow->addWidget(Emoji::pickerButton(edit));
        footerRow->addWidget(counter);
        d.setFooter(footer);
        QPushButton *cancel = d.addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
        QPushButton *ok = d.addButton(QStringLiteral("派分身去送"), Ux::CardDialog::Role::Primary);
        QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
        QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
        auto validate = [edit, boxes, ok, counter] {
            const int n = Emoji::text(edit).size();
            bool any = false;
            for (QCheckBox *b : boxes)
                any = any || b->isChecked();
            counter->setText(QStringLiteral("%1/200").arg(n));
            ok->setEnabled(n > 0 && n <= 200 && any);
        };
        QObject::connect(edit, &QTextEdit::textChanged, &d, validate);
        for (QCheckBox *b : boxes)
            QObject::connect(b, &QCheckBox::toggled, &d, validate);
        validate();
        edit->setFocus();
        if (d.exec() != QDialog::Accepted)
            return;
        QList<QPair<QString, QString>> to;
        for (QCheckBox *b : boxes)
            if (b->isChecked())
                to << qMakePair(b->property("memberId").toString(), b->property("memberName").toString());
        const QString why = broadcast.send(Emoji::text(edit), to);
        if (!why.isEmpty())
            Ux::message(QStringLiteral("没发出去"), why);
    };
    auto timeText = [](qint64 ms) { return QDateTime::fromMSecsSinceEpoch(ms).toString(QStringLiteral("MM-dd hh:mm")); };
    auto showSent = [&] {
        const QList<Broadcast::Sent> sent = broadcast.sent();
        if (sent.isEmpty()) {
            Ux::message(QStringLiteral("已发的群发"), QStringLiteral("最近 7 天还没有群发过。"));
            return;
        }
        QList<Ux::Choice> choices;
        for (const Broadcast::Sent &b : sent) {
            int read = 0, delivered = 0, waiting = 0;
            for (const Broadcast::Recipient &r : b.to) {
                read += r.state == Broadcast::Read;
                delivered += r.state == Broadcast::Delivered;
                waiting += r.state == Broadcast::Waiting;
            }
            QString detail = QStringLiteral("%1 · 已读 %2/%3").arg(timeText(b.created)).arg(read).arg(b.to.size());
            if (delivered)
                detail += QStringLiteral(" · 送到未读 %1").arg(delivered);
            if (waiting)
                detail += QStringLiteral(" · 待补发 %1").arg(waiting);
            choices << Ux::Choice{b.text.simplified().left(24), detail};
        }
        const int i = Ux::choose(QStringLiteral("已发的群发"), QStringLiteral("最近 7 天"), choices);
        if (i < 0)
            return;
        const Broadcast::Sent b = sent.at(i);
        QStringList lines;
        for (const Broadcast::Recipient &r : b.to) {
            const QString state = r.state == Broadcast::Read        ? QStringLiteral("已读（%1）").arg(timeText(r.at))
                                  : r.state == Broadcast::Delivered ? QStringLiteral("送到了，还没读")
                                  : r.state == Broadcast::Refused   ? QStringLiteral("对方拒收")
                                                                    : QStringLiteral("还没送到（不在线，上线后补发）");
            lines << QStringLiteral("%1：%2").arg(r.name, state);
        }
        Ux::message(b.text.simplified().left(30), lines.join('\n'));
    };
    auto showInbox = [&] {
        const QList<Broadcast::Received> inbox = broadcast.inbox();
        if (inbox.isEmpty()) {
            Ux::message(QStringLiteral("收到的群发"), QStringLiteral("还没有收到过群发。"));
            return;
        }
        QList<Ux::Choice> choices;
        for (const Broadcast::Received &r : inbox)
            choices << Ux::Choice{QStringLiteral("「%1」%2").arg(r.fromName, r.text.simplified().left(20)),
                                  QStringLiteral("%1 · %2").arg(timeText(r.created), r.read ? QStringLiteral("已读") : QStringLiteral("未读"))};
        const int i = Ux::choose(QStringLiteral("收到的群发"), QString(), choices);
        if (i < 0)
            return;
        const Broadcast::Received r = inbox.at(i);
        {
            Ux::CardDialog d(QStringLiteral("「%1」的群发").arg(r.fromName));
            QLabel *body = Emoji::messageLabel(r.text);
            body->setObjectName("subtitle");
            d.body()->addWidget(body);
            QPushButton *ok = d.addButton(QStringLiteral("知道了"), Ux::CardDialog::Role::Primary);
            QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
            d.exec();
        }
        broadcast.markRead(r.bid);
    };
    auto *bcastMenu = new QMenu(QStringLiteral("群发"), menu);
    Ux::styleMenu(bcastMenu);
    bcastMenu->setIcon(Ux::icon(Ux::Icon::Broadcast));
    menu->insertMenu(pollAction, bcastMenu);
    QObject::connect(bcastMenu->addAction(QStringLiteral("写群发…")), &QAction::triggered, &broadcast, composeBroadcast);
    QObject::connect(bcastMenu->addAction(QStringLiteral("已发的群发…")), &QAction::triggered, &broadcast, showSent);
    QAction *inboxAction = bcastMenu->addAction(QStringLiteral("收到的群发…"));
    QObject::connect(inboxAction, &QAction::triggered, &broadcast, showInbox);
    bcastMenu->addSeparator();
    QAction *quietAction = bcastMenu->addAction(QStringLiteral("免打扰"));
    quietAction->setCheckable(true);
    quietAction->setChecked(broadcast.quiet());
    QObject::connect(quietAction, &QAction::toggled, &broadcast, &Broadcast::setQuiet);
    QObject::connect(menu, &QMenu::aboutToShow, bcastMenu, [&, inboxAction, quietAction] {
        const int unread = broadcast.unread();
        inboxAction->setText(unread ? QStringLiteral("收到的群发…（%1 条未读）").arg(unread) : QStringLiteral("收到的群发…"));
        quietAction->setChecked(broadcast.quiet());
    });
    for (const QString &spec : parser.values(testBroadcastOpt)) { // "seconds:text": to the whole group
        const int colon = spec.indexOf(':');
        const QString text = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &broadcast, [&, text] {
            QList<QPair<QString, QString>> to;
            for (const Group::Member &m : group.members())
                if (m.id != discovery.id())
                    to << qMakePair(m.id, m.name);
            const QString why = broadcast.send(text, to);
            if (!why.isEmpty())
                qInfo().noquote() << "broadcast: not sent:" << why;
        });
    }
    if (parser.isSet(testQuietOffOpt))
        QTimer::singleShot(parser.value(testQuietOffOpt).toInt() * 1000, &broadcast, [&broadcast] { broadcast.setQuiet(false); });
    auto *remindMenu = new QMenu(QStringLiteral("提醒"), menu);
    Ux::styleMenu(remindMenu);
    remindMenu->setIcon(Ux::icon(Ux::Icon::Clock));
    menu->insertMenu(afterFile, remindMenu);
    QObject::connect(remindMenu->addAction(QStringLiteral("设一个提醒…")), &QAction::triggered, &courier,
                     &Courier::openReminderDialog);
    QAction *reminderList = remindMenu->addAction(QStringLiteral("我的提醒…"));
    QObject::connect(reminderList, &QAction::triggered, &courier, &Courier::openReminderList);
    auto countReminders = [&courier, reminderList] {
        const int n = courier.reminderCount();
        reminderList->setText(n ? QStringLiteral("我的提醒（%1）…").arg(n) : QStringLiteral("我的提醒…"));
    };
    QObject::connect(&courier, &Courier::remindersChanged, reminderList, countReminders);
    // a due reminder: the own pet comes over with it (called home first if it is out); if it
    // is busy it tries again shortly, and after a minute the card shows in the corner anyway
    auto bringReminder = std::make_shared<std::function<void(const QString &, const QString &)>>();
    *bringReminder = [&yard, &pet, &courier, weak = std::weak_ptr<std::function<void(const QString &, const QString &)>>(bringReminder)](
                         const QString &token, const QString &line) {
        yard.whenFree([&pet, &courier, weak, token, line] {
            if (!courier.reminderWaiting(token) || pet.bringReminder(token, line))
                return true;
            QTimer::singleShot(3000, &courier, [weak, token, line] {
                if (auto again = weak.lock())
                    (*again)(token, line);
            });
            return false;
        });
    };
    QObject::connect(&courier, &Courier::bringReminder, &yard,
                     [bringReminder](const QString &token, const QString &line) { (*bringReminder)(token, line); });
    QObject::connect(&pet, &PetWidget::reminderArrived, &courier, &Courier::petArrived);
    QObject::connect(&courier, &Courier::reminderClosed, &pet, &PetWidget::reminderDone);
    QObject::connect(&courier, &Courier::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });
    courier.restore();
    countReminders();

    if (parser.isSet(testNudgeOpt) || parser.isSet(testClipOpt) || parser.isSet(testReminderOpt)) { // testing
        const QString nudgeText = parser.value(testNudgeOpt), clipText = parser.value(testClipOpt);
        const QString reminder = parser.value(testReminderOpt); // "seconds:text" (self) or "seconds:text:peer"
        const QString repeat = parser.value(testRepeatOpt);
        QTimer::singleShot(3000, &courier, [&, nudgeText, clipText, reminder, repeat] {
            const QList<PeerInfo> peers = discovery.peers();
            const QString peerId = peers.isEmpty() ? QString() : peers.first().id;
            if (!nudgeText.isEmpty() && !peerId.isEmpty())
                courier.nudge(peerId, nudgeText);
            if (!clipText.isEmpty() && !peerId.isEmpty()) {
                if (clipText == "image") {
                    QImage img(640, 400, QImage::Format_RGB32);
                    QPainter ip(&img);
                    QLinearGradient g(0, 0, 640, 400);
                    g.setColorAt(0, QColor("#F4A259"));
                    g.setColorAt(1, QColor("#6FA8DC"));
                    ip.fillRect(img.rect(), g);
                    ip.end();
                    QByteArray png;
                    QBuffer buf(&png);
                    buf.open(QIODevice::WriteOnly);
                    img.save(&buf, "PNG");
                    courier.sendClip(peerId, {{"kind", "image"}, {"format", "png"},
                                              {"data", QString::fromLatin1(png.toBase64())}, {"w", 640}, {"h", 400}});
                } else {
                    courier.sendClip(peerId, {{"kind", clipText.startsWith("http") ? "link" : "text"}, {"text", clipText}});
                }
            }
            if (!reminder.isEmpty()) {
                const QStringList parts = reminder.split(':');
                const QDateTime when = QDateTime::currentDateTime().addSecs(parts.value(0).toInt());
                courier.setReminder(parts.size() > 2 ? peerId : QString(), parts.value(1), when, repeat);
            }
        });
    }

    if (parser.isSet(sendFileOpt)) {
        const QString path = parser.value(sendFileOpt);
        QTimer::singleShot(3000, &transfers, [sendFiles, path] { sendFiles({path}, QString()); });
    }

    QObject::connect(&pairing, &Pairing::notify, &tray, [&tray](const QString &m) { tray.showMessage("lanpet", m); });
    if (parser.isSet(pairWithOpt)) { // testing: pair as soon as the named computer shows up
        const QString target = parser.value(pairWithOpt);
        auto started = std::make_shared<bool>(false);
        QObject::connect(&discovery, &Discovery::peerAppeared, &pairing, [&pairing, target, started](const PeerInfo &peer) {
            if (!*started && peer.name == target) {
                *started = true;
                QTimer::singleShot(300, &pairing, [&pairing, peer] { pairing.startWith(peer); });
            }
        });
    }
    auto updateTooltip = [&] {
        QString tip = QStringLiteral("lanpet @ %1\n%2\n%3").arg(cfg.name, group.statusText(), yard.statusText());
        if (const int unread = broadcast.unread())
            tip += QStringLiteral("\n收到 %1 条群发未读").arg(unread);
        if (broadcast.quiet())
            tip += QStringLiteral("\n免打扰中");
        tray.setToolTip(tip);
    };
    QObject::connect(&yard, &Yard::changed, &tray, updateTooltip);
    QObject::connect(&group, &Group::changed, &tray, updateTooltip);
    QObject::connect(&broadcast, &Broadcast::changed, &tray, updateTooltip);
    QObject::connect(&yard, &Yard::notify, &tray,
                     [&tray](const QString &message) { tray.showMessage("lanpet", message); });
    // ---- computer name ----
    auto applyName = [&](const QString &name) {
        cfg.name = name;
        g_tag = name;
        settings.setValue("name", name);
        yard.setComputerName(name);
        discovery.setName(name); // the group sees it within a beacon
        pairing.setSelfName(name);
        group.setSelfName(name);
        courier.setSelfName(name);
        polls.setSelf(discovery.id(), name);
        broadcast.setSelf(discovery.id(), name);
        updateTooltip();
        qInfo().noquote() << "computer renamed to" << name;
    };
    QAction *renameAction = new QAction(Ux::icon(Ux::Icon::Rename), QStringLiteral("修改电脑名称…"), menu);
    menu->insertAction(pairAction, renameAction);
    // switching the pet (this computer only for now; the kitten looks the same elsewhere later)
    QAction *petAction = new QAction(Ux::icon(Ux::Icon::Swap), QStringLiteral("换个宠物…"), menu);
    menu->insertAction(renameAction, petAction);
    // visiting: call the own pet home, ask another computer's pet over, or take no visitors
    QAction *recallAction = new QAction(Ux::icon(Ux::Icon::Summon), QStringLiteral("叫我的宠物回家"), menu);
    menu->insertAction(petAction, recallAction);
    QObject::connect(recallAction, &QAction::triggered, &yard, &Yard::recall);
    auto *inviteMenu = new QMenu(QStringLiteral("邀请宠物来玩"), menu);
    Ux::styleMenu(inviteMenu);
    inviteMenu->setIcon(Ux::icon(Ux::Icon::Spawn));
    menu->insertMenu(petAction, inviteMenu);
    QAction *closedAction = new QAction(QStringLiteral("谢绝来访"), menu);
    closedAction->setCheckable(true);
    if (settings.value("pet/closed", false).toBool())
        yard.setClosed(true);
    closedAction->setChecked(yard.closed());
    menu->insertAction(petAction, closedAction);
    menu->insertSeparator(petAction);
    QObject::connect(closedAction, &QAction::toggled, &yard, [&yard, &settings](bool on) {
        settings.setValue("pet/closed", on);
        yard.setClosed(on);
        qInfo().noquote() << "yard:" << (on ? "not taking visitors" : "taking visitors again");
    });
    QObject::connect(menu, &QMenu::aboutToShow, inviteMenu, [&, recallAction, inviteMenu] {
        recallAction->setEnabled(pet.isAway());
        inviteMenu->clear();
        const QList<PeerInfo> peers = discovery.peers();
        for (const PeerInfo &peer : peers) {
            QAction *a = inviteMenu->addAction(peer.name);
            const bool here = yard.guests().size() && [&] {
                for (PetWidget *g : yard.guests())
                    if (g->ownerId() == peer.id)
                        return true;
                return false;
            }();
            a->setEnabled(!peer.petAway && !here);
            const QString peerId = peer.id;
            QObject::connect(a, &QAction::triggered, &yard, [&yard, peerId] { yard.invite(peerId); });
        }
        if (peers.isEmpty())
            inviteMenu->addAction(QStringLiteral("（附近没有在线的电脑）"))->setEnabled(false);
    });
    // show a pack here and remember it as what the pet wears
    auto applyPack = [&](const PetPack &p, bool announce) -> bool {
        SpriteKitten fresh;
        if (!fresh.load(p.dir, petSize, petDpr))
            return false;
        sprites = fresh;
        currentPack = p.id;
        currentHash = p.hash;
        currentName = p.name;
        settings.setValue("pet/pack", currentPack);
        settings.setValue("pet/packHash", currentHash);
        Ux::setMascot(sprites.frame(p.avatar, 0));
        pet.setPack(p.id, p.hash, p.name);
        pet.setSprites(&sprites, announce);
        yard.ownPackChanged(p.id, p.hash, p.name); // out visiting: it changes there too
        qInfo().noquote() << "pet: now wearing" << currentPack << currentHash.left(12) << "|"
                          << QDir(p.dir).canonicalPath();
        return true;
    };
    // chosen in "换个宠物…": every computer chooses its own pet
    auto switchPet = [&](const QString &id) {
        const PetPack *p = id.isEmpty() ? nullptr : PetPacks::find(packs, id);
        if (!p || (p->id == currentPack && p->hash == currentHash))
            return;
        if (!applyPack(*p, true))
            Ux::message(QStringLiteral("没能换成「%1」").arg(p->name),
                        QStringLiteral("图片读不出来，请用 --check-pet 检查这个宠物包。"), true);
    };
    QObject::connect(petAction, &QAction::triggered, &pet, [&] {
        packs = PetPacks::scan(packRoots, petsDir, syncedRoot); // pick up folders added since start-up
        QList<PetPack> shown; // a synced copy only when there is no own pack with that id
        for (const PetPack &p : qAsConst(packs)) {
            const PetPack *own = PetPacks::find(packs, p.id);
            if (!p.synced || !own || own->synced)
                if (!p.synced || !PetPacks::find(shown, p.id))
                    shown << p;
        }
        switchPet(pickPet(shown, currentPack, petsDir));
    });
    if (parser.isSet(testSwitchOpt)) { // "seconds:id"
        const QStringList parts = parser.value(testSwitchOpt).split(':');
        QTimer::singleShot(parts.value(0).toInt() * 1000, &pet, [&, parts] {
            packs = PetPacks::scan(packRoots, petsDir, syncedRoot);
            switchPet(parts.value(1));
        });
    }
    if (parser.isSet(openPickerOpt))
        QTimer::singleShot(1500, petAction, &QAction::trigger);
    // start at login: one checkable entry; the state lives in the system (registry / autostart dir)
    const QString profile = parser.value(profileOpt);
    if (Autostart::supported()) {
        Autostart::refresh(profile); // follows the program if its folder moved
        QAction *autostartAction = new QAction(QStringLiteral("开机时启动"), menu);
        autostartAction->setCheckable(true);
        autostartAction->setChecked(Autostart::isEnabled(profile));
        menu->insertAction(pairAction, autostartAction);
        QObject::connect(menu, &QMenu::aboutToShow, autostartAction, [autostartAction, profile] {
            autostartAction->setChecked(Autostart::isEnabled(profile)); // may be changed elsewhere
        });
        QObject::connect(autostartAction, &QAction::toggled, &tray, [&tray, autostartAction, profile](bool on) {
            QString error;
            if (!Autostart::setEnabled(profile, on, &error)) {
                QSignalBlocker block(autostartAction);
                autostartAction->setChecked(!on);
                Ux::message(QStringLiteral("没能修改开机启动"), error, true);
                return;
            }
            qInfo().noquote() << "autostart" << (on ? "on:" : "off:") << Autostart::location(profile);
            tray.showMessage("lanpet", on ? QStringLiteral("已设为开机时启动。") : QStringLiteral("已取消开机时启动。"));
        });
    }
    // walking on top of other windows (on unless switched off; remembered)
    if (parser.isSet(windowWalkOpt))
        settings.setValue("pet/windowWalking", parser.value(windowWalkOpt) != QLatin1String("off"));
    yard.setWindowWalking(settings.value("pet/windowWalking", true).toBool());

    if (Ledges::supported()) {
        QAction *ledgeAction = new QAction(QStringLiteral("在窗口上走"), menu);
        ledgeAction->setCheckable(true);
        ledgeAction->setChecked(pet.windowWalking());
        menu->insertAction(pairAction, ledgeAction);
        QObject::connect(ledgeAction, &QAction::toggled, &yard, [&yard, &settings](bool on) {
            settings.setValue("pet/windowWalking", on);
            yard.setWindowWalking(on);
        });
    }
    for (const QString &spec : parser.values(testLedgeDropOpt)) { // "seconds:title", may repeat
        const int colon = spec.indexOf(':');
        const QString title = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &pet, [&pet, title] { pet.testDropOnWindow(title); });
    }
    QObject::connect(renameAction, &QAction::triggered, &tray, [&] {
        const QString name = askName(cfg.name, false);
        if (!name.isEmpty() && name != cfg.name) {
            applyName(name);
            tray.showMessage("lanpet", QStringLiteral("这台电脑现在叫“%1”").arg(name));
        }
    });
    QObject::connect(&discovery, &Discovery::peersChanged, &tray, updateTooltip);
    if (parser.isSet(renameAfterOpt)) { // testing
        const QStringList parts = parser.value(renameAfterOpt).split(':');
        QTimer::singleShot(parts.value(0).toInt() * 1000, &tray, [applyName, parts] { applyName(cleanName(parts.value(1))); });
    }

    // menu header: who am I, and where is the kitten
    {
        auto *headerAction = new QWidgetAction(menu);
        auto *headerWidget = new QWidget;
        auto *row = new QHBoxLayout(headerWidget);
        row->setContentsMargins(8, 6, 8, 6);
        row->setSpacing(0);
        auto *texts = new QVBoxLayout;
        texts->setSpacing(0);
        auto *nameLabel = new QLabel;
        nameLabel->setObjectName("menuName");
        auto *statusLabel = new QLabel;
        statusLabel->setObjectName("menuStatus");
        texts->addWidget(nameLabel);
        texts->addWidget(statusLabel);
        row->addLayout(texts, 1);
        headerAction->setDefaultWidget(headerWidget);
        QAction *first = menu->actions().value(0);
        menu->insertAction(first, headerAction);
        menu->insertSeparator(first);
        QObject::connect(menu, &QMenu::aboutToShow, headerWidget, [&, nameLabel, statusLabel] {
            nameLabel->setText(cfg.name);
            statusLabel->setText(QStringLiteral("%1 · %2")
                                     .arg(yard.statusText().section('\n', 0, 0), group.statusText()));
        });
    }

    updateTooltip();
    tray.show();

    // Every computer has its own pet: it is home when lanpet starts.
    settings.remove("petHere"); // (before 0.11: "the one pet was here last time")
    pet.spawnHere();
    QTimer::singleShot(3000, &broadcast, &Broadcast::start); // retries; broadcasts not shown yet
    if (parser.isSet(testHoverOpt)) {
        // Synthetic mouse events: hover, three quick back-and-forth sweeps (twice), leave;
        // then the same while it sleeps.
        auto send = [&pet](QEvent::Type type, int dx) {
            if (type == QEvent::Enter || type == QEvent::Leave) {
                QEvent ev(type);
                QCoreApplication::sendEvent(&pet, &ev);
                return;
            }
            const QPointF local(pet.width() / 2.0 + dx, pet.height() - 60);
            QMouseEvent ev(QEvent::MouseMove, local, pet.mapToGlobal(local.toPoint()), Qt::NoButton, Qt::NoButton,
                           Qt::NoModifier);
            QCoreApplication::sendEvent(&pet, &ev);
        };
        auto stroke = [send](int startMs, int sweeps) {
            for (int i = 0; i <= sweeps; ++i)
                QTimer::singleShot(startMs + i * 80, [send, i] { send(QEvent::MouseMove, i % 2 ? 30 : -30); });
        };
        QTimer::singleShot(3500, [send] { qInfo() << "test: enter"; send(QEvent::Enter, 0); });
        stroke(3800, 7);
        QTimer::singleShot(6000, [send] { qInfo() << "test: leave"; send(QEvent::Leave, 0); });
        QTimer::singleShot(8000, [&pet, send] {
            qInfo() << "test: force sleep, then enter";
            pet.testForceSleep();
            send(QEvent::Enter, 0);
        });
        stroke(8300, 7);
        QTimer::singleShot(9500, [&pet, send] {
            send(QEvent::Leave, 0);
            qInfo().noquote() << "test: done, affection" << pet.affection();
        });
    }
    for (const QString &spec : parser.values(testNoteOpt)) { // as from the menu: the pet is called home first
        const int colon = spec.indexOf(':');
        const QString text = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &yard,
                           [&yard, &pet, text] { yard.whenFree([&pet, text] { return pet.sendNote(QString(), text); }); });
    }
    for (const QString &spec : parser.values(testAskSnapOpt)) {
        const int colon = spec.indexOf(':');
        const QString text = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &courier, [&discovery, &courier, text] {
            const QList<PeerInfo> peers = discovery.peers();
            if (!peers.isEmpty())
                courier.askSnapshot(peers.first().id, text);
        });
    }
    for (const QString &spec : parser.values(testPhotoOpt)) {
        const int colon = spec.indexOf(':');
        const QString caption = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &yard, [&yard, &pet, caption] {
            Markup marks;
            for (const Markup::Mark &m : sampleMarks())
                marks.add(m);
            const QJsonObject photo = Snapshot::encode(marks.render(samplePhoto()));
            yard.whenFree([&pet, photo, caption] { return pet.sendPhoto(QString(), photo, caption); });
        });
    }
    if (parser.isSet(noteOpt)) {
        const QString text = parser.value(noteOpt);
        QTimer::singleShot(3000, &yard, [&yard, &pet, text] { yard.whenFree([&pet, text] { return pet.sendNote(QString(), text); }); });
    }
    if (parser.isSet(summonOpt))
        QTimer::singleShot(parser.value(summonOpt).toInt() * 1000, &yard, [&] {
            const QList<PeerInfo> peers = discovery.peers();
            if (!peers.isEmpty())
                yard.invite(peers.first().id);
        });
    if (parser.isSet(createGroupOpt) && !group.isMemberHere())
        group.create(parser.value(createGroupOpt));
    if (parser.isSet(testKickOpt)) {
        const QStringList parts = parser.value(testKickOpt).split(':');
        QTimer::singleShot(parts.value(0).toInt() * 1000, &group, [&group, parts] {
            for (const Group::Member &m : group.members())
                if (m.name == parts.value(1))
                    group.proposeKick(m.id);
        });
    }
    if (parser.isSet(testLeaveOpt))
        QTimer::singleShot(parser.value(testLeaveOpt).toInt() * 1000, &group, &Group::leave);
    if (parser.isSet(testListOpt)) {
        const QStringList parts = parser.value(testListOpt).split(':');
        QTimer::singleShot(parts.value(0).toInt() * 1000, &group, [&group, parts] {
            QStringList ids;
            const QStringList names = parts.value(2).split(',');
            for (const Group::Member &m : group.members())
                if (names.contains(m.name))
                    ids << m.id;
            group.saveList(QString(), parts.value(1), ids);
            for (const Group::List &l : group.lists())
                qInfo().noquote() << "group: list" << l.name << "has" << l.ids.size() << "computers";
        });
    }
    for (const QString &spec : parser.values(testPlayOpt)) {
        const int colon = spec.indexOf(':');
        const QString scene = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &yard, [&yard, scene] { yard.playScene(scene); });
    }
    if (parser.isSet(recallOpt))
        QTimer::singleShot(parser.value(recallOpt).toInt() * 1000, &yard, [&] { yard.recall(); });
    if (parser.isSet(testGuestNoteOpt)) {
        const QString spec = parser.value(testGuestNoteOpt);
        const int colon = spec.indexOf(':');
        const QString text = spec.mid(colon + 1);
        QTimer::singleShot(spec.left(colon).toInt() * 1000, &yard, [&yard, text] {
            for (PetWidget *g : yard.guests())
                if (!g->isClone()) {
                    g->noteToOwner(text);
                    return;
                }
            qInfo().noquote() << "test: no visiting pet for the note";
        });
    }
    if (parser.isSet(testGuestHomeOpt))
        QTimer::singleShot(parser.value(testGuestHomeOpt).toInt() * 1000, &yard, [&yard] {
            for (PetWidget *g : yard.guests())
                if (!g->isClone())
                    g->sendHome();
        });
    if (parser.isSet(quitOpt)) {
        const int ms = parser.value(quitOpt).toInt() * 1000;
        QTimer::singleShot(ms, &pet, &PetWidget::requestQuit);
        QTimer::singleShot(ms + 5000, &app, &QApplication::quit); // safety net
    }

    return app.exec();
}
