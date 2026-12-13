#include "SnakePart.h"
#include "Entity.h"
#include "Constants.h"

SnakePart::SnakePart(int x, int y, Texture2D tex)
    : Entity(x, y), tex(tex) {}

SnakePart::SnakePart(Math::Vec2<int> pos, Texture2D tex)
    : Entity(pos), tex(tex) {}

void SnakePart::setGridPos(Math::Vec2<int> pos) { gridPos = pos; }