/**
 * @file object.h
 * @brief Interface for stationary items that affect the snake on contact.
 */

#ifndef OBJECT_H
#define OBJECT_H

#include "entity.h"
#include "raylib.h"
#include "vec2.h"

/**
 * @brief A stationary item with a texture and a collision effect.
 *
 * @details Object extends Entity with a shared sprite and two queries. Food and Obstacle provide
 *          different answers for the score and lethality of a collision.
 */
class Object : public Entity {
public:
    /**
     * @brief Store the spawn coordinates and a shared texture handle.
     *
     * @details Pass the two coordinates to Entity and copy the handle. GameManager owns the underlying
     *          texture.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] tex Texture handle used to draw the item.
     */
    Object(int x, int y, Texture2D tex);

    /**
     * @brief Store an item's position and sprite.
     *
     * @details Pass the vector to Entity and retain a copy of the texture handle.
     *
     * @param[in] pos Grid position with the column in x and the row in y.
     * @param[in] tex Texture handle borrowed from GameManager.
     */
    Object(Math::Vec2<int> pos, Texture2D tex);

    /**
     * @brief Destroy the object through the virtual Entity interface.
     *
     * @details The shared texture remains valid for other items until GameManager unloads it.
     */
    virtual ~Object() = default;

    /**
     * @brief Report the reward for collecting this item.
     *
     * @details The concrete type determines the reward. This query does not change the running score.
     *
     * @return The number of points associated with this item.
     */
    virtual int getPointValue() const = 0;

    /**
     * @brief Report whether contact ends a round.
     *
     * @details The derived class specifies how dangerous its item is. GameManager handles the actual
     *          collision.
     *
     * @return True for a lethal item and false for a safe one.
     */
    virtual bool isLethal() const = 0;

protected:
    Texture2D texture; ///< Shared sprite handle supplied by the manager.
};

#endif
