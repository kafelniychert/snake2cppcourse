/**
 * @file vec2.h
 * @brief Generic two-component coordinates and their value operations.
 */

#pragma once

/// Coordinate and container templates shared by the game entities.
namespace Math {
    /**
     * @brief A pair of coordinates used for positions and offsets.
     *
     * @details The game uses Math::Vec2<int> for grid cells. Equality compares both components, and
     *          arithmetic produces a new pair. Board wrapping is handled separately by the snake.
     *
     * @tparam T Type of each component. The operations used must be defined for T.
     */
    template <typename T>
    class Vec2 {
    private:
        T x; ///< Horizontal component.
        T y; ///< Vertical component.

    public:
        /**
         * @brief Construct a vector at the origin.
         *
         * @details Initialize both components to zero so a default position represents the top-left grid
         *          cell.
         */
        Vec2() : x(0), y(0) {}

        /**
         * @brief Construct a vector from two components.
         *
         * @details Copy the values into the corresponding coordinates without applying any board limits.
         *
         * @param[in] x Horizontal component.
         * @param[in] y Vertical component.
         */
        Vec2(T x, T y) : x(x), y(y) {}

        /**
         * @brief Read the horizontal coordinate.
         *
         * @details The const accessor leaves the stored pair unchanged.
         *
         * @return A copy of x, the column for a grid position.
         */
        T getX() const { return x; }

        /**
         * @brief Read the vertical coordinate.
         *
         * @details The const accessor leaves the stored pair unchanged.
         *
         * @return A copy of y, the row for a grid position.
         */
        T getY() const { return y; }

        /**
         * @brief Check whether two coordinate pairs match.
         *
         * @details Two positions occupy the same cell only if both coordinates match.
         *
         * @param[in] other Coordinate pair to compare with this one.
         * @return True when both x and y are equal to their counterparts.
         */
        bool operator==(const Vec2<T>& other) const {
            return (x == other.x && y == other.y);
        }

        /**
         * @brief Check whether two coordinate pairs differ.
         *
         * @details Negate the equality test so the two comparisons stay consistent.
         *
         * @param[in] other Coordinate pair to compare with this one.
         * @return True when at least one component differs.
         */
        bool operator!=(const Vec2<T>& other) const {
            return !(*this == other);
        }

        /**
         * @brief Add an offset without changing either operand.
         *
         * @details Add corresponding components. A result outside the board stays outside until the
         *          caller wraps it.
         *
         * @param[in] other Offset to add.
         * @return A new vector containing the two sums.
         */
        Vec2<T> operator+(const Vec2<T>& other) const {
            return Vec2<T>(x + other.x, y + other.y);
        }

        /**
         * @brief Find the displacement from another position to this one.
         *
         * @details Subtract the supplied coordinates from the corresponding components of this vector.
         *
         * @param[in] other Starting position for the displacement.
         * @return A new vector containing the horizontal and vertical differences.
         */
        Vec2<T> operator-(const Vec2<T>& other) const {
            return Vec2<T>(x - other.x, y - other.y);
        }

        /**
         * @brief Assign another pair of coordinates to this vector.
         *
         * @details Skip self-assignment. Otherwise copy both components and return the destination so
         *          assignments can be chained.
         *
         * @param[in] other Source of the replacement coordinates.
         * @return A reference to the updated vector.
         */
        Vec2<T>& operator=(const Vec2<T>& other) {
            if (this != &other) {
                x = other.x;
                y = other.y;
            }
            return *this;
        }
    };
}
