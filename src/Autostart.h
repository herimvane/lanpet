#pragma once

#include <QString>

// "Start lanpet when I log in". Windows: a value under HKCU\...\CurrentVersion\Run.
// Linux (UOS/deepin, GNOME, KDE, …): a .desktop file in ~/.config/autostart.
// Each settings profile has its own entry, so test profiles never touch the real one.
namespace Autostart {

bool supported();
bool isEnabled(const QString &profile);
bool setEnabled(const QString &profile, bool enabled, QString *error = nullptr);
// If enabled but pointing at another copy of lanpet (the folder was moved or a new
// version unpacked elsewhere), point it at this one.
void refresh(const QString &profile);
QString location(const QString &profile); // where the entry lives, for logs and tests

} // namespace Autostart
