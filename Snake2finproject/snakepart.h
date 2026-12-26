/**
 * @file snakepart.h
 * @brief Common position, texture and direction for the parts of the snake.
 */

#ifndef SNAKEPART_H
#define SNAKEPART_H

#include "entity.h"
#include "raylib.h"
#include "vec2.h"
#include "constants.h"

/**
 * @brief Share movement and rendering data between the head and body.
 *
 * @details Entity provides the cell. SnakePart adds the sprite handle and direction. Snake controls the
 *          path while each concrete part implements its own drawing rules.
 */
class SnakePart : public Entity {
public:
    /**
     * @brief Construct a part from a column and row.
     *
     * @details Pass the coordinates to Entity and store the texture and heading for the duration of the
     *          round.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Texture handle borrowed from GameManager.
     * @param[in] dir Initial facing or travel direction.
     */
    SnakePart(int x, int y, Texture2D tex, Constants::Direction dir);

    /**
     * @brief Construct a part at an existing grid position.
     *
     * @details Copy the coordinates into Entity, then retain the shared texture handle and heading.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Texture handle borrowed from GameManager.
     * @param[in] dir Initial facing or travel direction.
     */
    SnakePart(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);

    /**
     * @brief Destroy the common state of a snake part.
     *
     * @details The part borrows its texture. The manager releases that texture after the last frame.
     */
    ~SnakePart() = default;

    /**
     * @brief Move this part to a cell chosen by Snake.
     *
     * @details Assign the supplied cell to gridPos without changing the heading or testing collisions.
     *
     * @param[in] pos Destination cell after the caller has applied any wrapping.
     */
    void setGridPos(Math::Vec2<int> pos);

    /**
     * @brief Set the head's facing direction or a segment's path toward the head.
     *
     * @details Store the heading for subsequent texture selection and rendering. This call does not
     *          change the cell.
     *
     * @param[in] newDir Heading to store for this part.
     */
    void setDir(Constants::Direction newDir) { dir = newDir; }

    /**
     * @brief Read the part's stored heading.
     *
     * @details A body segment points toward the preceding part, even when the two cells are on opposite
     *          edges.
     *
     * @return The current direction of this part.
     */
    Constants::Direction getDir() const { return dir; }

protected:
    Texture2D tex; ///< Head sprite or the straight body sprite.
    Constants::Direction dir; ///< Heading used for movement and texture orientation.
};

#endif
