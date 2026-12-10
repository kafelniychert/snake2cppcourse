#ifndef OBJECT_H
#define OBJECT_H

#include "Entity.h"
#include "raylib.h"
#include "vec2.h"


class Object : public Entity {
public:
    Object();
    
protected:
    Object(int x, int y, int size, Texture2D tex);
    virtual ~Object() = default;

    virtual int getPointValue() const = 0;
    virtual bool isLethal() const = 0;

    bool getIsActive() const;
    void setActive(bool active);
};

#endif