#include "SnakePart.h"
#include "Entity.h"
#include "Constants.h"

SnakePart::SnakePart(int x, int y, Texture2D tex, Constants::Direction dir)
    : Entity(x, y), tex(tex), dir(dir) {}

SnakePart::SnakePart(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir)
    : Entity(pos), tex(tex), dir(dir) {}

void SnakePart::setGridPos(Math::Vec2<int> pos) { gridPos = pos; }