#include "raylib.h"
#include "gamemanager.h"
#include "gameboard.h"
#include "constants.h"

GameManager::GameManager() {}

Constants::Direction handleInput() {
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {

    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {

    }

    return Constants::Direction::DOWN;
}

void GameManager::run() {

    InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, "Snake 2");

    SetTargetFPS(Constants::TARGET_FPS);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    float moveTimer = 0;
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        
        float deltaTime = GetFrameTime();
        moveTimer += deltaTime;

        handleInput();

        if (moveTimer >= Constants::BASE_MOVE_DELAY) {
            moveTimer -= Constants::BASE_MOVE_DELAY;
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        GameBoard::draw();
        ClearBackground(RAYWHITE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
}