#pragma once

#include <QList>
#include <QPixmap>
#include <QString>
#include <QStringList>

// A pet pack is a folder of action strips plus an optional pet.json:
//
//   sprites/xiaoju/pet.json      id, name, author, version, description, frame geometry,
//   sprites/xiaoju/walk.png      per-action fps, stand-in actions, avatar action
//   sprites/xiaoju/idle_sit.png  ...
//
// Packs are looked for in the program's sprites/ folder (built-in) and in the user's own
// pets folder next to the settings file (drop a folder there to add a pet).
struct PetPack
{
    QString id;          // folder name unless pet.json says otherwise
    QString name;
    QString author;
    QString version;
    QString description;
    QString dir;
    QString avatar = QStringLiteral("idle_sit");
    QStringList actions;            // strips present
    QStringList missingRequired;    // the pet can't be used without these
    QStringList missingRecommended; // stand-ins are used
    QString manifestError;          // pet.json present but unreadable
    QString hash;                   // fingerprint of the files (see fingerprint())
    bool builtIn = false;
    bool synced = false;            // copied from another computer (kept in pets/.synced)

    bool usable() const { return missingRequired.isEmpty() && manifestError.isEmpty(); }
};

// One file of a pack, as listed when packs are synced between computers.
struct PackFile
{
    QString name;
    qint64 size = 0;
    QByteArray sha256; // raw 32 bytes
};

namespace PetPacks {

const QStringList &requiredActions();    // 8: enough to walk, visit, be dragged and react
const QStringList &recommendedActions();
const QStringList &optionalActions();

QString defaultId();                       // "xiaoju"
QString userDir(const QString &settingsFile); // <settings folder>/pets
QString syncedDir(const QString &settingsFile); // <settings folder>/pets/.synced: packs from other computers
QStringList builtInRoots(const QString &extraDir = QString());

PetPack inspect(const QString &dir, bool builtIn = false);
QList<PetPack> scan(const QStringList &builtInRoots, const QString &userRoot, const QString &syncedRoot = QString());
// By id (an own copy before a synced one), or exactly by id and fingerprint.
const PetPack *find(const QList<PetPack> &packs, const QString &id, const QString &hash = QString());

// The files that make up a pack (strips and pet.json, not reference sheets), sorted by name,
// and their fingerprint: SHA-256 over "name\nsha256-hex\n" of each. Cached per file.
QList<PackFile> files(const QString &dir);
QString fingerprint(const QList<PackFile> &files);
bool isPackFileName(const QString &name); // safe to receive from another computer
QString defaultPackDir(const QString &extraDir = QString()); // built-in default pet (previews, diagnose)

QPixmap thumbnail(const PetPack &pack, int size); // first frame of the avatar action
// For `lanpet --check-pet DIR`: a readable report; false when the pack is not usable.
bool check(const QString &dir, QString *report);

} // namespace PetPacks
