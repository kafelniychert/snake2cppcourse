#pragma once

#include "raylib.h"

namespace Constants {
    // ==========================================
    // Screen and Grid Dimensions
    // ==========================================
    constexpr int SCREEN_WIDTH = 1200;
    constexpr int SCREEN_HEIGHT = 1200;

    constexpr int CELL_SIZE = 80; // The pixel size of one 1x1 logical tile

    // Automatically calculate grid boundaries based on screen size
    constexpr int GRID_COLS = SCREEN_WIDTH / CELL_SIZE;
    constexpr int GRID_ROWS = SCREEN_HEIGHT / CELL_SIZE;

    // ==========================================
    // Game Settings & Timings
    // ==========================================
    constexpr int TARGET_FPS = 60;
    constexpr float BASE_MOVE_DELAY = 0.5f; // Time in seconds between snake movements
    constexpr float MIN_MOVE_DELAY = 0.2f;
    constexpr float BASE_FOOD_DELAY = 3.0f; // Time in seconds between food spawns

    // ==========================================
    // File I/O Paths
    // ==========================================
    constexpr const char* HIGH_SCORE_FILE = "data/highscores.txt";
    constexpr int WIN_POINTS = 67;

    // ==========================================
    // Colors (Raylib Color Structs)
    // ==========================================
    constexpr Color COLOR_BG_TILE_LIGHT = { 20, 20, 20, 255 };
    constexpr Color COLOR_BG_TILE_DARK = { 40, 40, 40, 255 };
    constexpr Color COLOR_SNAKE_HEAD = { 50, 205, 50, 255 };  // Lime Green
    constexpr Color COLOR_SNAKE_BODY = { 0, 150, 0, 255 };    // Darker Green

    constexpr const char* SNAKE_HEAD_T = "resources/snake_head.png";
    constexpr const char* SNAKE_BODY_STR_T = "resources/snake_body.png";
    constexpr const char* SNAKE_BODY_CRV_T = "resources/snake_body_curved.png";
    constexpr const char* SNAKE_BODY_TL_T = "resources/snake_tail.png";
    constexpr const char* START_SCREEN_T = "resources/start_screen.png";
    constexpr const char* WIN_SCREEN_T = "resources/win_screen.png";
    constexpr const char* LOSS_SCREEN_T = "resources/win_screen.png";

    constexpr const char* FOOD_T = "resources/apple.png";
    constexpr const char* OBST_T = "resources/cactus.png";

    enum class Direction {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

}