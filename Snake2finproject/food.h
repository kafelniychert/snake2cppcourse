/**
 * @file food.h
 * @brief Declaration of the collectible apple and its point reward.
 */

#pragma once
#include "object.h"

/**
 * @brief An apple adds points and triggers one growth step when eaten.
 *
 * @details Food stores the reward for one apple. GameManager::eat() reads it, grows the snake and
 *          removes the collected item from the board.
 */
class Food : public Object {
private:
    int pointValue; ///< Score increment for this apple.

public:
    /**
     * @brief Create an apple from a column and row.
     *
     * @details Initialize Object with the cell and sprite, then store the score reward in pointValue.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Shared apple texture.
     * @param[in] points Points awarded for this apple.
     */
    Food(int x, int y, Texture2D tex, int points);

    /**
     * @brief Create an apple at a selected spawn cell.
     *
     * @details Pass the position and shared handle to Object and copy the reward into pointValue.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Shared apple texture.
     * @param[in] points Reward added to the round score on contact.
     */
    Food(Math::Vec2<int> pos, Texture2D tex, int points);

    /**
     * @brief Destroy a collected or remaining apple.
     *
     * @details Only the apple instance is removed. The manager can reuse its texture for later spawns.
     */
    ~Food() override = default;

    /**
     * @brief Read the reward chosen when this apple spawned.
     *
     * @details Use the stored value so the caller can update the score before deleting the apple.
     *
     * @return The apple's point value, currently one for a normal spawn.
     */
    int getPointValue() const override;

    /**
     * @brief Check whether the apple is dangerous.
     *
     * @details Apples are safe to eat and do not end the round.
     *
     * @return Always false.
     */
    bool isLethal() const override;

    /**
     * @brief Draw the apple in the cell used for collision detection.
     *
     * @details Convert its grid coordinates to the top-left pixel of the destination rectangle and scale
     *          the full sprite to one tile.
     */
    void draw() override;
};
