/**
 * @file snake.h
 * @brief Movement, growth, collision tests and body shape selection.
 */

#ifndef SNAKE_H
#define SNAKE_H

#include "entity.h"
#include "raylib.h"
#include "vec2.h"
#include "constants.h"
#include "snakehead.h"
#include "snakebody.h"
#include "linkedlist.h"

/**
 * @brief Control the head and the ordered chain of segments that follow it.
 *
 * @details A Snake owns one SnakeHead and a doubly linked list of SnakeBody values. Input requests a
 *          direction, move() advances the path and grow() restores the vacated tail cell after a meal.
 *          The inherited grid position follows the head.
 *
 * @invariant In a live round, adjacent segments are one step apart on the wrapping board.
 */
class Snake : public Entity {
public:
    /**
     * @brief Spawn facing right with three body cells behind the supplied head position.
     *
     * @details Convert the coordinates into a vector and delegate to the position constructor so both
     *          overloads build the same starting path.
     *
     * @param[in] x Zero-based column measured from the left edge.
     * @param[in] y Zero-based row measured from the top edge.
     * @param[in] texHead Head sprite.
     * @param[in] texBodyS Straight body sprite.
     * @param[in] texBodyC Corner sprite.
     * @param[in] texBodyT Tail sprite.
     */
    Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT);

    /**
     * @brief Build the starting snake at the given cell.
     *
     * @details Initialize the head and movement history facing right. Place three segments behind the
     *          head, wrapping at the left edge if needed, and select their textures before the first
     *          frame.
     *
     * @param[in] pos Starting cell of the head.
     * @param[in] texHead Head sprite.
     * @param[in] texBodyS Straight body sprite.
     * @param[in] texBodyC Corner sprite.
     * @param[in] texBodyT Tail sprite.
     */
    Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT);

    /**
     * @brief Destroy the head and the body owned by this snake.
     *
     * @details The linked list releases its nodes automatically when the snake goes out of scope or is
     *          replaced on restart.
     */
    ~Snake() = default;

    /**
     * @brief Check whether the snake is still alive.
     *
     * @details The manager checks this state before spawning items and showing the loss screen.
     *
     * @return True while movement is allowed, false after a fatal collision.
     */
    bool getIsAlive() const { return isAlive; }

    /**
     * @brief Update whether the snake can move.
     *
     * @details A cactus collision sets this state to false. The snake remains available for drawing on
     *          the loss screen.
     *
     * @param[in] alive True to allow movement or false to stop it.
     */
    void setAlive(bool alive) { this->isAlive = alive; }

    /**
     * @brief Draw the body first so the head stays visible on a self-collision.
     *
     * @details Follow the list from the neck to the tail, draw each segment using its selected shape,
     *          then draw the head.
     */
    void draw() override;

    /**
     * @brief Advance one cell, wrap at the edges and check for a self-collision.
     *
     * @details If the snake is alive, save the tail heading and copy segment values backwards. Put the
     *          neck in the old head cell, advance the head and update the sprites. Check the new head
     *          position against the body after the tail has moved.
     *
     * @see grow()
     */
    void move();

    /**
     * @brief Queue a legal heading for the next movement step.
     *
     * @details Compare the request with both the queued direction and the last completed move. A
     *          reversal is rejected even if another key was pressed between steps.
     *
     * @param[in] newDir Direction requested by the player's input.
     */
    void turn(Constants::Direction newDir);

    /**
     * @brief Restore the cell the tail just left to lengthen the snake.
     *
     * @details Use the saved tail heading to step backwards from the current tail. Append the copied
     *          segment and recalculate the shapes so the old tail becomes part of the body.
     *
     * @pre Call after the movement step that collected an apple.
     */
    void grow();

    /**
     * @brief Select each body tile's shape from the headings along the path.
     *
     * @details The last node is the tail. Equal consecutive headings form a straight segment. At a bend,
     *          reverse the following segment's heading and encode the two connected sides in ascending
     *          order. Stored headings remain valid across a board edge.
     *
     * @see SnakeBody::setFlag()
     */
    void updateTextures();

    /**
     * @brief Test the head and body when choosing a spawn cell.
     *
     * @details Check the head first, then examine body nodes until a matching position is found or the
     *          list ends.
     *
     * @param[in] pos Candidate cell for an apple or cactus.
     * @return True if any part of the snake occupies the cell.
     */
    bool check4Snake(Math::Vec2<int> pos);

    /**
     * @brief Test only the body so the head can be checked against its own trail.
     *
     * @details Search the segments without comparing the head to itself. Moving into the previous tail
     *          cell is safe if that cell has been vacated.
     *
     * @param[in] pos Cell to check, usually the new head position.
     * @return True if a body segment occupies the supplied cell.
     */
    bool check4SnakeSelf(Math::Vec2<int> pos);

private:
    bool isAlive; ///< Controls whether move() may advance the snake.
    Constants::Direction dir;          ///< Requested direction for the next step.
    Constants::Direction lastMoveDir;  ///< Last completed step, used to reject reversals.
    Constants::Direction tailSpawnDir; ///< Tail heading before that step, used for growth.
    SnakeHead head; ///< Leading tile, also used for collision checks.
    Math::LinkedList<SnakeBody> body;   ///< The neck comes first and the tail comes last.
};

#endif
