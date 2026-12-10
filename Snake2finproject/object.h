#ifndef OBJECT_H
#define OBJECT_H

#include "Entity.h"
#include "raylib.h"
#include "vec2.h"


class Object : public Entity {
public:
    Object(int x, int y, Texture2D tex);
    Object(Math::Vec2<int> pos, Texture2D tex);
    virtual ~Object() = default;

    virtual int getPointValue() const = 0;
    virtual bool isLethal() const = 0;

    bool getIsActive() const;
    void setActive(bool active);
    
protected:
    bool isActive;
    Texture2D texture;
};

#endif