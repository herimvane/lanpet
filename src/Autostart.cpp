#include "Autostart.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTextStream>

namespace {

QString entryName(const QString &profile)
{
    return profile.isEmpty() || profile == QLatin1String("default") ? QStringLiteral("lanpet")
                                                                    : QStringLiteral("lanpet-") + profile;
}

QString profileArgs(const QString &profile)
{
    return profile.isEmpty() || profile == QLatin1String("default") ? QString()
                                                                    : QStringLiteral(" --profile \"%1\"").arg(profile);
}

#ifdef Q_OS_WIN
const char *const kRunKey = "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run";

QString command(const QString &profile)
{
    return QStringLiteral("\"%1\"").arg(QDir::toNativeSeparators(QCoreApplication::applicationFilePath()))
        + profileArgs(profile);
}
#elif defined(Q_OS_LINUX)
QString desktopFile(const QString &profile)
{
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation); // ~/.config
    return QDir(config).filePath(QStringLiteral("autostart/%1.desktop").arg(entryName(profile)));
}

QString command(const QString &profile)
{
    // The release folder has run.sh next to the program (it picks XWayland on Wayland).
    const QString dir = QCoreApplication::applicationDirPath();
    const QString runner = QDir(dir).filePath(QStringLiteral("run.sh"));
    const QString program = QFileInfo::exists(runner) ? runner : QCoreApplication::applicationFilePath();
    return QStringLiteral("\"%1\"").arg(program) + profileArgs(profile);
}

QString desktopEntry(const QString &profile)
{
    return QStringLiteral("[Desktop Entry]\n"
                          "Type=Application\n"
                          "Name=lanpet\n"
                          "Comment=局域网桌宠\n"
                          "Exec=%1\n"
                          "Terminal=false\n"
                          "X-GNOME-Autostart-enabled=true\n"
                          "X-Deepin-Vendor=user-custom\n")
        .arg(command(profile));
}

QString readExec(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return QString();
    QTextStream in(&f);
    while (!in.atEnd()) {
        const QString line = in.readLine();
        if (line.startsWith(QLatin1String("Exec=")))
            return line.mid(5);
    }
    return QString();
}
#endif

} // namespace

namespace Autostart {

bool supported()
{
#if defined(Q_OS_WIN) || defined(Q_OS_LINUX)
    return true;
#else
    return false;
#endif
}

QString location(const QString &profile)
{
#ifdef Q_OS_WIN
    return QStringLiteral("%1\\%2").arg(QLatin1String(kRunKey), entryName(profile));
#elif defined(Q_OS_LINUX)
    return desktopFile(profile);
#else
    Q_UNUSED(profile)
    return QString();
#endif
}

bool isEnabled(const QString &profile)
{
#ifdef Q_OS_WIN
    const QSettings run(QLatin1String(kRunKey), QSettings::NativeFormat);
    return run.contains(entryName(profile));
#elif defined(Q_OS_LINUX)
    return QFileInfo::exists(desktopFile(profile));
#else
    Q_UNUSED(profile)
    return false;
#endif
}

bool setEnabled(const QString &profile, bool enabled, QString *error)
{
#ifdef Q_OS_WIN
    QSettings run(QLatin1String(kRunKey), QSettings::NativeFormat);
    if (enabled)
        run.setValue(entryName(profile), command(profile));
    else
        run.remove(entryName(profile));
    run.sync();
    if (run.status() != QSettings::NoError || isEnabled(profile) != enabled) {
        if (error)
            *error = QStringLiteral("没能修改注册表的启动项。");
        return false;
    }
    return true;
#elif defined(Q_OS_LINUX)
    const QString path = desktopFile(profile);
    if (!enabled) {
        if (QFileInfo::exists(path) && !QFile::remove(path)) {
            if (error)
                *error = QStringLiteral("没能删除 %1").arg(path);
            return false;
        }
        return true;
    }
    QDir().mkpath(QFileInfo(path).absolutePath());
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (error)
            *error = QStringLiteral("没能写入 %1").arg(path);
        return false;
    }
    f.write(desktopEntry(profile).toUtf8());
    if (!f.commit()) {
        if (error)
            *error = QStringLiteral("没能写入 %1").arg(path);
        return false;
    }
    return true;
#else
    Q_UNUSED(profile)
    Q_UNUSED(enabled)
    if (error)
        *error = QStringLiteral("这个系统还不支持开机启动。");
    return false;
#endif
}

void refresh(const QString &profile)
{
    if (!isEnabled(profile))
        return;
#ifdef Q_OS_WIN
    const QSettings run(QLatin1String(kRunKey), QSettings::NativeFormat);
    if (run.value(entryName(profile)).toString() != command(profile))
        setEnabled(profile, true);
#elif defined(Q_OS_LINUX)
    if (readExec(desktopFile(profile)) != command(profile))
        setEnabled(profile, true);
#endif
}

} // namespace Autostart
