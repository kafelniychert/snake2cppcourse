#include "raylib.h"
#include "gamemanager.h"
#include "gameboard.h"
#include "constants.h"
#include "vector"
#include "entity.h"

GameManager::GameManager() {
    headTexture = { 0 };
    bodyTextureStraight = { 0 };
    bodyTextureCurved = { 0 };
    foodTexture = { 0 };
}
GameManager::~GameManager() {

    // 2. Delete all dynamically allocated Entity pointers
    for (Entity* obj : allGameObjects) {
        delete obj;
    }
    allGameObjects.clear();
}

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

void GameManager::init() {
    std::vector<Entity*> allGameObjects;

    headTexture = LoadTexture(Constants::SNAKE_HEAD_T);
    bodyTextureStraight = LoadTexture(Constants::SNAKE_BODY_STR_T);
    bodyTextureCurved = LoadTexture(Constants::SNAKE_BODY_CRV_T);
    foodTexture = LoadTexture(Constants::FOOD_T);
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
    end();
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
}

void GameManager::end() {
    // 1. Unload Textures from GPU memory
    UnloadTexture(headTexture);
    UnloadTexture(bodyTextureStraight);
    UnloadTexture(bodyTextureCurved);
    UnloadTexture(foodTexture);
}