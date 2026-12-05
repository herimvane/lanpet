#pragma once

class QString;

// `lanpet --diagnose`: checks the things most likely to differ on a new platform (Qt
// version, display server, tray, crypto on this CPU, sprite loading, network ports) and
// prints a report to stdout. Returns the number of failed checks.
int runDiagnose(const QString &spritesDir);
