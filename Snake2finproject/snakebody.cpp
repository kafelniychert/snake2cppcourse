/**
 * @file snakebody.cpp
 * @brief Selection and rotation of straight, curved and tail sprites.
 */

#include "snakebody.h"
#include "constants.h"

/**
 * @par Implementation
 * The straight texture goes to SnakePart. The corner and tail textures belong to the derived segment.
 */
SnakeBody::SnakeBody(int x, int y, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir)
    : SnakePart(x, y, tex, dir), texCrv(texCrv), texTail(texTail), flag(0) {
}

/**
 * @par Implementation
 * A new segment starts with flag zero until the snake calculates the shapes of its neighbors.
 */
SnakeBody::SnakeBody(Math::Vec2<int> pos, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir)
    : SnakePart(pos, tex, dir), texCrv(texCrv), texTail(texTail), flag(0) {
}

/**
 * @par Implementation
 * A shape code in the hundreds identifies a corner. Its tens and units digits select the two sides to join.
 * Straight and tail sprites use the segment's heading directly.
 */
void SnakeBody::draw() {
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    // All three sprites share the same size and center of rotation.
    Rectangle source = {
        0, 0,
        static_cast<float>(tex.width),
        static_cast<float>(tex.height)
    };

    Rectangle dest = {
        screenX + Constants::CELL_SIZE / 2.0f,
        screenY + Constants::CELL_SIZE / 2.0f,
        static_cast<float>(Constants::CELL_SIZE),
        static_cast<float>(Constants::CELL_SIZE)
    };

    Vector2 origin = {
        dest.width / 2.0f,
        dest.height / 2.0f
    };

    float angle = 0;

    // The unrotated tail connects to the tile on its left.
    switch (dir) {
    case Constants::Direction::LEFT:
        angle = 0;
        break;
    case Constants::Direction::UP:
        angle = 90;
        break;
    case Constants::Direction::RIGHT:
        angle = 180;
        break;
    case Constants::Direction::DOWN:
        angle = -90;
        break;
    }

    if (flag == 0) {
        DrawTexturePro(tex, source, dest, origin, angle, WHITE);
    }
    else if (flag == 2) {
        DrawTexturePro(texTail, source, dest, origin, angle, WHITE);
    }
    else if (flag >= 100 && flag <= 133) {
        // The last two digits identify the two edges that the curve must join.
        int firstDirection = (flag / 10) % 10;
        int secondDirection = flag % 10;

        float curveAngle = 0;

        // The original corner joins left and down. Rotate it for the other pairs.
        if (firstDirection == 2 && secondDirection == 3) {
            curveAngle = 0;
        }
        else if (firstDirection == 1 && secondDirection == 2) {
            curveAngle = 90;
        }
        else if (firstDirection == 0 && secondDirection == 1) {
            curveAngle = 180;
        }
        else if (firstDirection == 0 && secondDirection == 3) {
            curveAngle = -90;
        }

        DrawTexturePro(
            texCrv,
            source,
            dest,
            origin,
            curveAngle,
            WHITE
        );
    }
}
