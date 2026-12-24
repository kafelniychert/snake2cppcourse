#include "Food.h"
#include "Constants.h"

Food::Food(int x, int y, Texture2D tex, int points)
    : Object(x, y, tex), pointValue(points) {}
// Food a(3, 5, apple);
Food::Food(Math::Vec2<int> pos, Texture2D tex, int points)
    : Object(pos, tex), pointValue(points) {}

int Food::getPointValue() const { return pointValue; }
bool Food::isLethal() const { return false; } // Food is never lethal

void Food::update() {
    // Optional: Add a simple bobbing animation or timer here later
}

void Food::draw() {
    if (!isActive) return; // Don't draw if it's already been eaten

    //DrawRectangle(gridPos.getX() * Constants::CELL_SIZE, gridPos.getY() * Constants::CELL_SIZE, Constants::CELL_SIZE, Constants::CELL_SIZE, RED);


    // Calculate screen position (assuming you have a helper in Entity)
    float screenX = static_cast<float>(gridPos.getX() * Constants::CELL_SIZE);
    float screenY = static_cast<float>(gridPos.getY() * Constants::CELL_SIZE);

    // Draw the texture scaled to the cell size
    Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { screenX, screenY, (float)Constants::CELL_SIZE, (float)Constants::CELL_SIZE };
    DrawTexturePro(texture, source, dest, { 0, 0 }, 0.0f, WHITE);
}