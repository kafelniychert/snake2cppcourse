#pragma once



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

        Vec2<T> operator-(const Vec2<T>& other) const {
            return Vec2<T>(x - other.x, y - other.y);
        }

        // Assignment Operator
        Vec2<T>& operator=(const Vec2<T>& other) {
            if (this != &other) { // Check for self-assignment (e.g., a = a)
                x = other.x;
                y = other.y;
            }
            return *this; // Return the current object by reference
        }
    };

} // namespace Math
//Vec2<int> a(1, 2)