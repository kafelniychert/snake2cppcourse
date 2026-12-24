
#ifndef SNAKEPART_H
#define SNAKEPART_H

#include "Entity.h"
#include "raylib.h"
#include "vec2.h"
#include "constants.h"



class SnakePart : public Entity {
public:
    SnakePart(int x, int y, Texture2D tex, Constants::Direction dir);
    SnakePart(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);
    ~SnakePart() = default;

    void setGridPos(Math::Vec2<int> pos);
    void setDir(Constants::Direction newDir) { dir = newDir; }
    Constants::Direction getDir() const { return dir; }

protected:
    Texture2D tex;
    Constants::Direction dir;
};

#endif