#pragma once
#include "SnakePart.h"

class SnakeBody : public SnakePart {
public:
    SnakeBody(int x, int y, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir);
    SnakeBody(Math::Vec2<int> pos, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir);

    ~SnakeBody() override = default;

    void draw() override;
    void update() override;
    void setFlag(int flag) { this->flag = flag; };
private:
    Texture2D texCrv;
    Texture2D texTail;
    int flag; //0 straight, 1** curved (2 numbers after denoting the 2 directions to connect, 0=right and then going counterclockwise), 2 tail
};