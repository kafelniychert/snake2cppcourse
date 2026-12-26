/**
 * @file object.cpp
 * @brief Initialization shared by food and obstacles.
 */

#include "object.h"

// Both overloads pass the position to Entity and share the same texture handle.
/**
 * @par Implementation
 * Entity(x, y) constructs gridPos before the initializer for texture runs.
 */
Object::Object(int x, int y, Texture2D tex)
    : Entity(x, y), texture(tex) {}

/**
 * @par Implementation
 * Entity(pos) takes the existing coordinate pair, so no conversion to pixels is needed.
 */
Object::Object(Math::Vec2<int> pos, Texture2D tex)
    : Entity(pos), texture(tex) {}
