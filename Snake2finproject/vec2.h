#pragma once

#include "raylib.h"

// Using a namespace to prevent naming collisions with Raylib's Vector2
namespace Math {

    template <typename T>
    class Vec2 {
    private:
        T x;
        T y;

    public:
        // Constructors
        Vec2() : x(0), y(0) {}
        Vec2(T x, T y) : x(x), y(y) {}

        // Getters and Setters (Good Encapsulation)
        T getX() const { return x; }
        T getY() const { return y; }

        void setX(T x) { this->x = x; }
        void setY(T y) { this->y = y; }

        // Operator Overloading (Great C++ Practice)
        bool operator==(const Vec2<T>& other) const {
            return (x == other.x && y == other.y);
        }

        bool operator!=(const Vec2<T>& other) const {
            return !(*this == other);
        }

        // Math Operations
        Vec2<T> operator+(const Vec2<T>& other) const {
            return Vec2<T>(x + other.x, y + other.y);
        }

        // Conversion to Raylib's Vector2 (Crucial for rendering!)
        // This allows you to pass Vec2<int> directly into Raylib functions
        operator Vec2() const {
            return { static_cast<float>(x), static_cast<float>(y) };
        }
    };

} // namespace Math