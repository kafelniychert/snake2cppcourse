/**
 * @file food.cpp
 * @brief Construction, score reward and grid rendering for apples and bananas.
 */

#include "food.h"
#include "constants.h"

/**
 * @par Implementation
 * The base initializes position and texture before the constructor copies points into pointValue.
 */
Food::Food(int x, int y, Texture2D tex, int points)
    : Object(x, y, tex), pointValue(points) {}

/**
 * @par Implementation
 * The spawn routine already has a Vec2, so this overload passes it directly to Object.
 */
Food::Food(Math::Vec2<int> pos, Texture2D tex, int points)
    : Object(pos, tex), pointValue(points) {}

/**
 * @par Implementation
 * The collision handler reads pointValue before deleting the collected fruit.
 */
int Food::getPointValue() const { return pointValue; }

/**
 * @par Implementation
 * This override is constant for every fruit, regardless of the reward.
 */
bool Food::isLethal() const { return false; }

/**
 * @par Implementation
 * The source rectangle covers the texture. The destination starts at the cell's top-left corner, with a
 * zero rotation and a white tint.
 */
void Food::draw() {
    // raylib draws from the top-left pixel of this cell with no rotation.
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { screenX, screenY, (float)Constants::CELL_SIZE, (float)Constants::CELL_SIZE };
    DrawTexturePro(texture, source, dest, { 0, 0 }, 0.0f, WHITE);
}
