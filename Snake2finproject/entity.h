#pragma once
#include "Vec2.h" 

// Abstract Base Class
class Entity {
protected:
    Math::Vec2<int> gridPos; // Shared by EVERYTHING

public:
    Entity(int x, int y, int size) : gridPos(x, y) {}

    // Virtual Destructor (CRITICAL: Prevents memory leaks when deleting polymorphic objects)
    virtual ~Entity() {}

    // Pure Virtual Functions (The "Contract")
    virtual void draw() = 0;

    // Shared Getters
    Math::Vec2<int> getGridPos() const { return gridPos; }
};