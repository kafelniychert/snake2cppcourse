
#ifndef SNAKEPART_H
#define SNAKEPART_H

#include "Entity.h"
#include "raylib.h"
#include "vec2.h"
#include "constants.h"



class SnakePart : public Entity {
public:
    SnakePart(int x, int y, Texture2D tex);
    SnakePart(Math::Vec2<int> pos, Texture2D tex);
    ~SnakePart() = default;

    void setGridPos(Math::Vec2<int> pos);

protected:
    Texture2D tex;
};

#endif