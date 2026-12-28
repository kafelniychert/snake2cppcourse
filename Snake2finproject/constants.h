/**
 * @file constants.h
 * @brief Grid dimensions, timing, colors, resource paths and movement directions.
 */

#pragma once

#include "raylib.h"

/**
 * @brief Settings shared by movement, rendering and the game loop.
 *
 * @details Grid coordinates count cells from the top left. Only the drawing code converts them into
 *          pixels. Asset paths are resolved relative to the process working directory.
 */
namespace Constants {
    // The screen and cell sizes are in pixels. Positions in game logic count cells.
    constexpr int SCREEN_WIDTH = 1200; ///< Window width in pixels.
    constexpr int SCREEN_HEIGHT = 1200; ///< Window height in pixels.
    constexpr int CELL_SIZE = 80; ///< Side length of one square tile.
    constexpr int GRID_COLS = SCREEN_WIDTH / CELL_SIZE; ///< Number of complete columns.
    constexpr int GRID_ROWS = SCREEN_HEIGHT / CELL_SIZE; ///< Number of complete rows.

    // Rendering runs every frame. Movement and spawning use separate timers in seconds.
    constexpr int TARGET_FPS = 60; ///< Target number of frames per second.
    constexpr float BASE_MOVE_DELAY = 0.4f; ///< Seconds per step at zero points.
    constexpr float MIN_MOVE_DELAY = 0.167f; ///< Shortest interval between moves.
    constexpr float BASE_FOOD_DELAY = 3.0f; ///< Seconds between fruit spawn attempts.
    constexpr float BASE_CACTUS_DELAY = 4.0f; ///< Seconds between cactus spawn attempts.

    constexpr int BANANA_CHANCE_PERCENT = 10; ///< Chance per food spawn, from 0 to 100.
    constexpr int APPLE_POINTS = 1; ///< Score for a regular apple.
    constexpr int BANANA_POINTS = 3; ///< Score for a bonus banana.
    constexpr int WIN_POINTS = 67; ///< Reaching or exceeding this score wins the round.

    // The parity of row + column selects the checkerboard shade.
    constexpr Color COLOR_BG_TILE_LIGHT = { 20, 20, 20, 255 }; ///< Shade for an odd row and column sum.
    constexpr Color COLOR_BG_TILE_DARK = { 40, 40, 40, 255 }; ///< Shade for an even row and column sum.

    // These paths are relative to the game's working directory.
    constexpr const char* SNAKE_HEAD_T = "resources/snake_head.png"; ///< Head artwork.
    constexpr const char* SNAKE_BODY_STR_T = "resources/snake_body.png"; ///< Straight tile artwork.
    constexpr const char* SNAKE_BODY_CRV_T = "resources/snake_body_curved.png"; ///< Corner artwork.
    constexpr const char* SNAKE_BODY_TL_T = "resources/snake_tail.png"; ///< Tail artwork.
    constexpr const char* START_SCREEN_T = "resources/start_screen.png"; ///< Menu background.
    constexpr const char* WIN_SCREEN_T = "resources/win_screen.png"; ///< Victory background.
    constexpr const char* FOOD_T = "resources/apple.png"; ///< Apple artwork.
    constexpr const char* BANANA_T = "resources/banana.png"; ///< Banana artwork.
    constexpr const char* OBST_T = "resources/cactus.png"; ///< Cactus artwork.

    /**
     * @brief Represent a move along a single grid axis.
     *
     * @details Moving up decreases the row number. The enum order differs from the corner codes used by
     *          SnakeBody, so the renderer uses an explicit conversion.
     */
    enum class Direction {
        UP,    ///< Decrease the row by one.
        DOWN,  ///< Increase the row by one.
        LEFT,  ///< Decrease the column by one.
        RIGHT  ///< Increase the column by one.
    };
}
