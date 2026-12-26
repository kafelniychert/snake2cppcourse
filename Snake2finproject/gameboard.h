/**
 * @file gameboard.h
 * @brief Stateless rendering of the board background.
 */

#ifndef GAMEBOARD_H
#define GAMEBOARD_H

/**
 * @brief Draw the checkerboard beneath the game entities.
 *
 * @details The board has no per-round state. Its appearance depends only on the grid. The manager can
 *          call the static draw function without creating an instance.
 */
class GameBoard {
public:
    /**
     * @brief Paint the checkerboard before drawing objects and the snake.
     *
     * @details Walk every row and column. Choose a shade from the parity of their sum and fill the
     *          corresponding rectangle.
     *
     * @pre A raylib drawing frame is active.
     */
    static void draw();
};

#endif
