#pragma once
#include "SnakePart.h"

class SnakeBody : public SnakePart {
public:
    SnakeBody(int x, int y, Texture2D tex, Constants::Direction dir);
    SnakeBody(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);

    ~SnakeBody() override = default;

    void draw() override;
    void update() override;
};






