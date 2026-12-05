#pragma once

#include <QColor>
#include <QImage>

class QPainter;

// Phase 1 of the art rework: the three core poses redrawn with continuous Bezier outlines
// (front sit, side stand, sleep). Feet sit on y = 0; the character is about 104 units tall.
// Once the style is approved, the remaining actions are rebuilt on these shapes.
namespace KittenArt {

void frontSit(QPainter &p, const QColor &coat, double time);
void sideStand(QPainter &p, const QColor &coat, double time); // faces right
void sleep(QPainter &p, const QColor &coat, double time);     // faces right

// Old vs new, large and at 64/128 px, for review.
QImage renderPreview(const QColor &coat);

} // namespace KittenArt
