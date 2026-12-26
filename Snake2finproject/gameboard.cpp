/**
 * @file gameboard.cpp
 * @brief Checkerboard drawing in screen coordinates.
 */

#include "gameboard.h"
#include "constants.h"
#include "raylib.h"

/**
 * @par Implementation
 * The outer loop selects a row and the inner loop selects a column. Multiplying the column by CELL_SIZE
 * gives the horizontal pixel offset.
 */
void GameBoard::draw() {
    // Changing either coordinate by one alternates the color of neighboring cells.
    for (int i = 0; i < Constants::GRID_ROWS; ++i) {
        for (int j = 0; j < Constants::GRID_COLS; ++j) {
            DrawRectangle(j * Constants::CELL_SIZE, i * Constants::CELL_SIZE,
                Constants::CELL_SIZE, Constants::CELL_SIZE,
                (i + j) % 2 == 0 ? Constants::COLOR_BG_TILE_DARK : Constants::COLOR_BG_TILE_LIGHT);
        }
    }
}
