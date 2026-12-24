#include "SnakeBody.h"
#include "SnakePart.h"
#include "Constants.h"

SnakeBody::SnakeBody(int x, int y, Texture2D tex, Constants::Direction dir)
    : SnakePart(x, y, tex, dir) {
}

SnakeBody::SnakeBody(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir)
    : SnakePart(pos, tex, dir) {
}

void SnakeBody::draw() {
    // TODO: Calculate screen coordinates
    // TODO: Draw the body texture
    // TODO: Handle rotation
}

void SnakeBody::update() {
    // TODO: Update body segment if needed
}