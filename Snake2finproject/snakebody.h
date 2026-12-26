/**
 * @file snakebody.h
 * @brief Shape selection and rotation of one body segment.
 */

#pragma once
#include "snakepart.h"

/**
 * @brief A single tile that can display a straight section, a corner or the tail.
 *
 * @details Each list node can change shape as the snake moves. The segment retains three shared sprite
 *          handles. Snake::updateTextures() decides which sprite and orientation match the neighboring
 *          cells.
 */
class SnakeBody : public SnakePart {
public:
    /**
     * @brief Create a straight segment from separate coordinates.
     *
     * @details Store the straight sprite in the base class and keep the corner and tail handles
     *          available for later changes.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Straight body sprite stored by SnakePart.
     * @param[in] texCrv Corner sprite that connects two adjacent edges.
     * @param[in] texTail Tapered tail sprite.
     * @param[in] dir Direction along the body toward the head.
     */
    SnakeBody(int x, int y, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir);

    /**
     * @brief Create a segment at an existing path position.
     *
     * @details Initialize the shape code to zero. The snake assigns the final shape once its neighbors
     *          are known.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Straight body sprite stored by SnakePart.
     * @param[in] texCrv Corner sprite that connects two adjacent edges.
     * @param[in] texTail Tapered tail sprite.
     * @param[in] dir Direction along the body toward the head.
     */
    SnakeBody(Math::Vec2<int> pos, Texture2D tex, Texture2D texCrv, Texture2D texTail, Constants::Direction dir);

    /**
     * @brief Destroy one segment stored in the list.
     *
     * @details Destroying a segment leaves the shared textures available to the rest of the body.
     */
    ~SnakeBody() override = default;

    /**
     * @brief Rotate the selected texture around the center of its grid cell.
     *
     * @details Straight and tail tiles follow the stored direction. For a corner, decode the last two
     *          digits of the shape code and rotate the original left-to-bottom bend to join those two
     *          sides.
     */
    void draw() override;

    /**
     * @brief Accept the shape code computed by Snake::updateTextures().
     *
     * @details Store the code for the next draw call without moving the segment.
     *
     * @param[in] flag Use 0 for a straight, 2 for the tail, or 101, 103, 112 or 123 for a corner.
     * @see Snake::updateTextures()
     */
    void setFlag(int flag) { this->flag = flag; }

private:
    Texture2D texCrv; ///< Bend before rotation.
    Texture2D texTail; ///< Tail before rotation.

    // 0 selects a straight tile and 2 selects the tail. Corners use 100 + 10*a + b,
    // where a < b and the sides are numbered right (0), up (1), left (2), down (3).
    int flag; ///< Selects the sprite and encodes the sides of a corner.
};
