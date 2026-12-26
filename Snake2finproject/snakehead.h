/**
 * @file snakehead.h
 * @brief Rendering of the leading snake tile.
 */

#pragma once
#include "snakepart.h"

/**
 * @brief The leading tile, stored separately from the linked list of body segments.
 *
 * @details Snake advances the head once per movement interval. The head draws last so its face remains
 *          visible if the player collides with the body.
 */
class SnakeHead : public SnakePart {
public:
    /**
     * @brief Create the head from a column and row.
     *
     * @details Initialize the SnakePart base with the supplied cell, head texture and starting
     *          direction.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Shared left-facing head sprite.
     * @param[in] dir Direction the head faces at spawn.
     */
    SnakeHead(int x, int y, Texture2D tex, Constants::Direction dir);

    /**
     * @brief Create the head at its starting cell.
     *
     * @details Forward the position, texture and initial direction to SnakePart.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Shared left-facing head sprite.
     * @param[in] dir Direction the head faces at spawn.
     */
    SnakeHead(Math::Vec2<int> pos, Texture2D tex, Constants::Direction dir);

    /**
     * @brief Destroy the leading tile.
     *
     * @details Snake owns the head by value, so its lifetime ends with the snake.
     */
    ~SnakeHead() override = default;

    /**
     * @brief Orient the head sprite using the last completed move.
     *
     * @details The original sprite faces left. Mirror it horizontally for rightward travel, or rotate it
     *          a quarter turn around the center of the cell for vertical travel.
     */
    void draw() override;
};
