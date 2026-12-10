#include "raylib.h"
#include "gamemanager.h"
#include "gameboard.h"
#include "constants.h"
#include "vector"
#include "vec2.h"
#include <random>
#include "entity.h"
#include "food.h"
#include <iostream>
#include <filesystem>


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

bool GameManager::spawnFood() {
    std::vector<Math::Vec2<int>> freeCells;
    for (int i = 0; i < Constants::GRID_ROWS; ++i) {
        for (int j = 0; j < Constants::GRID_COLS; ++j) {
            if (!occupied[i][j]) {
                Math::Vec2<int> pos(i, j);
                freeCells.push_back(pos);
            }
        }
    }

    if (!freeCells.empty()) {
        Math::Vec2<int> pos = freeCells[GetRandomValue(0, freeCells.size() - 1)];
        allGameObjects.push_back(new Food(pos, foodTexture, 1));
        occupied[pos.getX()][pos.getY()] = true;
        return true;
    }
    else {
        return false;
    }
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

    init();

    float moveTimer = 0;
    float foodTimer = 0;

    // test


    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        
        float deltaTime = GetFrameTime();
        moveTimer += deltaTime;
        foodTimer += deltaTime;

        handleInput();

        if (moveTimer >= Constants::BASE_MOVE_DELAY) {
            moveTimer -= Constants::BASE_MOVE_DELAY;
            //snake.move();
        }
        if (foodTimer >= Constants::BASE_FOOD_DELAY) {
            foodTimer -= Constants::BASE_FOOD_DELAY;
            spawnFood();

            /*for (Entity* object : allGameObjects) {
                std::cout << object->getGridPos().getX() << ' ' << object->getGridPos().getY() << ' ';
            }
            std::cout << "\n";*/
        }
        

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(RAYWHITE);
        GameBoard::draw();
        for (Entity* object : allGameObjects) {
            object->draw();
        }
        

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