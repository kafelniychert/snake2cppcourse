#include "Object.h"

Object::Object(int x, int y, Texture2D tex)
    : Entity(x, y), isActive(true), texture(tex) {}

Object::Object(Math::Vec2<int> pos, Texture2D tex) 
    : Entity(pos), isActive(true), texture(tex) {}

bool Object::getIsActive() const { return isActive; }
void Object::setActive(bool active) { isActive = active; }