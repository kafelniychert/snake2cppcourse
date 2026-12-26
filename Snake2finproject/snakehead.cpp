/**
 * @file snakehead.cpp
 * @brief Orientation and drawing of the snake's head.
 */

#include "snakehead.h"
#include "constants.h"

/**
 * @par Implementation
 * Pass the initial column, row, sprite and direction to the shared SnakePart constructor.
 */
SnakeHead::SnakeHead(int x, int y, Texture2D tex, Constants::Direction dir)
    : SnakePart(x, y, tex, dir) {}

/**
 * @par Implementation
 * Use the starting vector directly when the caller already has a grid position.
 */
SnakeHead::SnakeHead(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir)
    : SnakePart(pos, tex, dir) {}

/**
 * @par Implementation
 * The destination uses the cell center as its anchor. A negative source width mirrors the right-facing
 * sprite while the vertical headings use rotation.
 */
void SnakeHead::draw() {
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    // Anchor the sprite at the cell center so rotations keep it on the grid.
    Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dest = {
        screenX + Constants::CELL_SIZE / 2.0f,
        screenY + Constants::CELL_SIZE / 2.0f,
        (float)Constants::CELL_SIZE,
        (float)Constants::CELL_SIZE
    };

    float angle = 0;
    if (dir == Constants::Direction::LEFT) {
        angle = 0;
    }
    if (dir == Constants::Direction::UP) {
        angle = 90;
    }
    if (dir == Constants::Direction::RIGHT) {
        // A negative source width flips the left-facing sprite without inverting the face.
        source.width = -source.width;
    }
    if (dir == Constants::Direction::DOWN) {
        angle = -90;
    }

    DrawTexturePro(tex, source, dest, { dest.width / 2.0f,dest.height / 2.0f }, angle, WHITE);
}
