#include "SnakeHead.h"
#include "SnakePart.h"
#include "iostream"
#include "Constants.h"

SnakeHead::SnakeHead(int x, int y, Texture2D tex, Constants::Direction dir)
    : SnakePart(x, y, tex, dir) {}

SnakeHead::SnakeHead(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir)
    : SnakePart(pos, tex, dir) {}

void SnakeHead::update() {
    // Optional: Add a simple bobbing animation or timer here later
}

void SnakeHead::draw() {

    //DrawRectangle(gridPos.getX() * Constants::CELL_SIZE, gridPos.getY() * Constants::CELL_SIZE, Constants::CELL_SIZE, Constants::CELL_SIZE, RED);


    // Calculate screen position (assuming you have a helper in Entity)
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    // Draw the texture scaled to the cell size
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
        // Mirror the left-facing """artwork""" so the face stays upright.
        source.width = -source.width;
    }
    if (dir == Constants::Direction::DOWN) {
        angle = -90;
    }


    DrawTexturePro(tex, source, dest, { dest.width / 2.0f,dest.height / 2.0f }, angle, WHITE);

    //std::cout << gridPos.getX() << ' ' << gridPos.getY() << "\n";
}
