#include "Object.h"

Object::Object(int x, int y, int size, Texture2D tex)
    : Entity(x, y, size), isActive(true), texture(tex) {}

bool Object::getIsActive() const { return isActive; }
void Object::setActive(bool active) { isActive = active; }