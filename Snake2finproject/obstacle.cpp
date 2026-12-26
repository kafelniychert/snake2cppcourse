#include "Obstacle.h"
#include "Constants.h"

Obstacle::Obstacle(int x, int y, Texture2D tex)
    : Object(x, y, tex) {}
// Food a(3, 5, apple);
Obstacle::Obstacle(Math::Vec2<int> pos, Texture2D tex)
    : Object(pos, tex) {}


void Obstacle::update() {
    // Optional: Add a simple bobbing animation or timer here later
}

void Obstacle::draw() {
    

    //DrawRectangle(gridPos.getX() * Constants::CELL_SIZE, gridPos.getY() * Constants::CELL_SIZE, Constants::CELL_SIZE, Constants::CELL_SIZE, RED);


    // Calculate screen position (assuming you have a helper in Entity)
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    // Draw the texture scaled to the cell size
    Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { screenX, screenY, (float)Constants::CELL_SIZE, (float)Constants::CELL_SIZE };
    DrawTexturePro(texture, source, dest, { 0, 0 }, 0.0f, WHITE);
}