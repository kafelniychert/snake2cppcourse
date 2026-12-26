/**
 * @file snakepart.cpp
 * @brief Shared initialization and cell assignment for snake parts.
 */

#include "snakepart.h"

// Entity stores the coordinates. Each snake part also needs a sprite and heading.

/**
 * @par Implementation
 * Initialize the Entity base first, then store the sprite and heading in the part.
 */
SnakePart::SnakePart(int x, int y, Texture2D tex, Constants::Direction dir)
    : Entity(x, y), tex(tex), dir(dir) {}

/**
 * @par Implementation
 * The vector overload uses the same member initialization as the coordinate overload.
 */
SnakePart::SnakePart(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir)
    : Entity(pos), tex(tex), dir(dir) {}

/**
 * @par Implementation
 * Only the position changes here. Snake::move() assigns a new heading separately when required.
 */
void SnakePart::setGridPos(Math::Vec2<int> pos) { gridPos = pos; }
