#pragma once

#include "PetPacks.h"

#include <QString>

#include <QImage>

// "换个宠物…": a searchable grid of the packs on the left (face and name; it scrolls when there
// are many), the selected one walking on the right with its name, where it comes from and
// what it is. Returns the chosen pack id, or an empty string when cancelled.
QString pickPet(const QList<PetPack> &packs, const QString &currentId, const QString &userDir);
QImage renderPetPicker(const QList<PetPack> &packs, const QString &currentId); // --render-pet-picker
