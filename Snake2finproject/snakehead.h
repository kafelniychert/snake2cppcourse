#pragma once
#include "SnakePart.h"

class SnakeHead : public SnakePart {
private:
    Constants::Direction dir;

public:
    SnakeHead(int x, int y, Texture2D tex, Constants::Direction dir);
    SnakeHead(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);

    ~SnakeHead() override = default;

    void setDir(Constants::Direction newDir) { dir = newDir; }
    Constants::Direction getDir() const { return dir; }

    void draw() override;
    void update() override;
};