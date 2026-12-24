#pragma once
#include "SnakePart.h"

class SnakeHead : public SnakePart {
public:
    SnakeHead(int x, int y, Texture2D tex, Constants::Direction dir);
    SnakeHead(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);

    ~SnakeHead() override = default;


    void draw() override;
    void update() override;
};