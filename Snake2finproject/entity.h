#pragma once
#include "Vec2.h" 

// Abstract Base Class
class Entity {
protected:
    Math::Vec2<int> gridPos; // Shared by EVERYTHING

public:
    Entity(int x, int y) : gridPos(x, y) {}

    Entity(Math::Vec2<int> pos) : gridPos(pos) {}

    // Virtual Destructor (CRITICAL: Prevents memory leaks when deleting polymorphic objects)
    virtual ~Entity() {}

    // Pure Virtual Functions (The "Contract")
    virtual void draw() = 0;
    virtual void update() = 0;

    // Shared Getters
    Math::Vec2<int> getGridPos() const { return gridPos; }
};