/**
 * @file obstacle.cpp
 * @brief Construction and grid rendering for cactus hazards.
 */

#include "obstacle.h"
#include "constants.h"

/**
 * @par Implementation
 * The coordinate overload lets a caller place a cactus without first constructing a vector.
 */
Obstacle::Obstacle(int x, int y, Texture2D tex)
    : Object(x, y, tex) {}

/**
 * @par Implementation
 * The spawn routine passes its selected cell directly to the Object constructor.
 */
Obstacle::Obstacle(Math::Vec2<int> pos, Texture2D tex)
    : Object(pos, tex) {}

/**
 * @par Implementation
 * Use the same cell dimensions for drawing and collision detection so the visible cactus occupies
 * exactly one grid square.
 */
void Obstacle::draw() {
    // raylib draws from the top-left pixel of this cell with no rotation.
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { screenX, screenY, (float)Constants::CELL_SIZE, (float)Constants::CELL_SIZE };
    DrawTexturePro(texture, source, dest, { 0, 0 }, 0.0f, WHITE);
}
