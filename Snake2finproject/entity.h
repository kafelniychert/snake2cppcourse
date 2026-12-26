/**
 * @file entity.h
 * @brief Abstract base class for objects with a grid position.
 */

#pragma once
#include "vec2.h"

/**
 * @brief Common interface for anything the game places on the board.
 *
 * @details The position belongs to the entity. Drawing is virtual so a caller can render different
 *          concrete types through the same Entity pointer.
 */
class Entity {
protected:
    Math::Vec2<int> gridPos; ///< Column and row, measured from the top left.

public:
    /**
     * @brief Construct an entity from separate coordinates.
     *
     * @details Initialize gridPos directly from the supplied column and row.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     */
    Entity(int x, int y) : gridPos(x, y) {}

    /**
     * @brief Construct an entity from an existing grid position.
     *
     * @details Copy the position so moving the caller's vector later cannot move this entity.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     */
    Entity(Math::Vec2<int> pos) : gridPos(pos) {}

    /**
     * @brief Allow deletion through an Entity pointer to run the derived destructor.
     *
     * @details The base stores its coordinates by value. Derived classes release any resources they own
     *          during destruction.
     */
    virtual ~Entity() {}

    /**
     * @brief Draw the entity at its current grid position.
     *
     * @details Each concrete entity supplies its own rendering code. The game calls it between
     *          BeginDrawing() and EndDrawing().
     *
     * @pre A raylib drawing frame is active.
     */
    virtual void draw() = 0;

    /**
     * @brief Read the cell occupied by this entity.
     *
     * @details Return a copy so callers can inspect the cell without moving the entity.
     *
     * @return The current grid coordinates, measured in cells.
     */
    Math::Vec2<int> getGridPos() const { return gridPos; }
};
