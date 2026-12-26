/**
 * @file obstacle.h
 * @brief Declaration of the cactus hazard.
 */

#pragma once
#include "object.h"

/**
 * @brief A cactus remains on the board until the round is cleared.
 *
 * @details An obstacle occupies a cell just like food. On contact, GameManager marks the snake dead and
 *          keeps the cactus visible on the final board.
 */
class Obstacle : public Object {
public:
    /**
     * @brief Place a cactus using separate coordinates.
     *
     * @details Construct the Object base with the supplied cell and the shared cactus sprite.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Shared cactus texture.
     */
    Obstacle(int x, int y, Texture2D tex);

    /**
     * @brief Place a cactus at a free cell.
     *
     * @details Forward the selected position and sprite to Object. The manager separately marks the cell
     *          occupied.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Shared cactus texture.
     */
    Obstacle(Math::Vec2<int> pos, Texture2D tex);

    /**
     * @brief Destroy a cactus when the board is cleared.
     *
     * @details The manager retains the shared sprite for use in other rounds.
     */
    ~Obstacle() override = default;

    /**
     * @brief Report the reward for a cactus collision.
     *
     * @details Contact ends the round without awarding points.
     *
     * @return Always zero.
     */
    int getPointValue() const override { return 0; }

    /**
     * @brief Identify the cactus as a lethal object.
     *
     * @details GameManager checks this property before stopping the snake.
     *
     * @return Always true.
     */
    bool isLethal() const override { return true; }

    /**
     * @brief Draw the cactus in its occupied cell.
     *
     * @details Scale the whole sprite to one cell and align its top-left corner with the grid position.
     */
    void draw() override;
};
