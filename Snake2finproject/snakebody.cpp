#include "SnakeBody.h"
#include "SnakePart.h"
#include "Constants.h"

SnakeBody::SnakeBody(int x, int y, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir)
    : SnakePart(x, y, tex, dir), texCrv(texCrv), texTail(texTail), flag(0) {
}

SnakeBody::SnakeBody(Math::Vec2<int> pos, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir)
    : SnakePart(pos, tex, dir), texCrv(texCrv), texTail(texTail), flag(0) {
}

void SnakeBody::draw() {
    float screenX = static_cast<float>(
        gridPos.getX() * Constants::CELL_SIZE
        );
    float screenY = static_cast<float>(
        gridPos.getY() * Constants::CELL_SIZE
        );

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

    // Straight body and tail orientation.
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
        int firstDirection = (flag / 10) % 10;
        int secondDirection = flag % 10;

        float curveAngle = 0;
        bool flipX = false;
        bool flipY = false;

        // Default texture: LEFT + DOWN (2 + 3).
        if (firstDirection == 2 && secondDirection == 3) {
            curveAngle = 0;
        }
        // UP + LEFT (1 + 2).
        else if (firstDirection == 1 && secondDirection == 2) {
            curveAngle = 90;
        }
        // RIGHT + UP (0 + 1).
        else if (firstDirection == 0 && secondDirection == 1) {
            curveAngle = 180;
        }
        // RIGHT + DOWN (0 + 3).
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

void SnakeBody::update() {
    // TODO: Update body segment if needed
}