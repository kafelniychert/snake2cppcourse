#include "raylib.h"
#include "gamemanager.h"
#include "gameboard.h"
#include "constants.h"
#include "vector"
#include "algorithm"
#include "vec2.h"
#include <random>
#include "entity.h"
#include "food.h"
#include "obstacle.h"
#include <iostream>
#include <filesystem>
#include <memory>
#include <optional>
#include <fstream>

namespace {
    Texture2D loadTileTexture(const char* path) {
        Image image = LoadImage(path);
        if (!IsImageValid(image)) return {};

        // Downsample the HD art once so the thin lightning lines survive at game size.
        if (image.width > Constants::CELL_SIZE || image.height > Constants::CELL_SIZE) {
            ImageResize(&image, Constants::CELL_SIZE, Constants::CELL_SIZE);
        }
        Texture2D texture = LoadTextureFromImage(image);
        UnloadImage(image);
        return texture;
    }
}

GameManager::GameManager() {
    headTexture = { 0 };
    bodyTextureStraight = { 0 };
    bodyTextureCurved = { 0 };
    bodyTextureTail = { 0 };
    foodTexture = { 0 };
    score = 0;
    flag = 0;
}
GameManager::~GameManager() {

    // 2. Delete all dynamically allocated Entity pointers
    for (Entity* obj : allGameObjects) {
        delete obj;
    }
    allGameObjects.clear();
}

std::optional<Constants::Direction> GameManager::handleInput() {
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        return Constants::Direction::LEFT;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        return Constants::Direction::RIGHT;
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        return Constants::Direction::UP;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        return Constants::Direction::DOWN;
    }
    if (IsKeyDown(KEY_Z) && IsKeyDown(KEY_O) && IsKeyDown(KEY_V)) {
        score = 66;
    }

    return std::nullopt;
}

void GameManager::checkForGameStart() {
    if (IsKeyDown(KEY_ENTER)) {
        flag = 1;
        startSnake();
        resetObjects();
    }

}
void GameManager::checkForGameRestart() {
    if (IsKeyDown(KEY_SPACE)) {
        if (flag == 2) {

            if (score > highScore) {
                highScore = score;
                saveData();
            }
            saveData();
        }
        if (flag == 3) {
            ++wins;

            if (score > highScore) {
                highScore = score;
                saveData();
            }
            saveData();
        }

        flag = 0;
        score = 0;
        startSnake();
        resetObjects();

    }
}

void GameManager::resetObjects() {
    for (Entity* obj : allGameObjects) {
        delete obj;
    }
    allGameObjects.clear();

    for (int i = 0; i < Constants::GRID_COLS; ++i) {
        for (int j = 0; j < Constants::GRID_ROWS; ++j) {
            occupied[i][j] = false;
        }
    }
}

void GameManager::saveData() {
    std::ofstream file("save.txt");

    if (!file.is_open()) {
        std::cerr << "Failed to save data!\n";
        return;
    }

    file << highScore << '\n';
    file << wins << '\n';

    file.close();
}

void GameManager::loadData() {
    std::ifstream file("save.txt");

    if (!file.is_open()) {
        // File doesn't exist yet: use default values.
        highScore = 0;
        wins = 0;
        return;
    }

    if (!(file >> highScore >> wins)) {
        // Invalid or corrupted save file.
        highScore = 0;
        wins = 0;
    }

    file.close();
}

bool GameManager::spawnFood() {
    std::vector<Math::Vec2<int>> freeCells;
    for (int i = 0; i < Constants::GRID_ROWS; ++i) {
        for (int j = 0; j < Constants::GRID_COLS; ++j) {
            if (!occupied[i][j] && !snake->check4Snake(Math::Vec2<int>(i, j))) {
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

bool GameManager::spawnObstacle() {
    std::vector<Math::Vec2<int>> freeCells;
    for (int i = 0; i < Constants::GRID_ROWS; ++i) {
        for (int j = 0; j < Constants::GRID_COLS; ++j) {
            if (!occupied[i][j] && !snake->check4Snake(Math::Vec2<int>(i, j))) {
                Math::Vec2<int> pos(i, j);
                freeCells.push_back(pos);
            }
        }
    }

    if (!freeCells.empty()) {
        Math::Vec2<int> pos = freeCells[GetRandomValue(0, freeCells.size() - 1)];
        allGameObjects.push_back(new Obstacle(pos, cactusTexture));
        occupied[pos.getX()][pos.getY()] = true;
        return true;
    }
    else {
        return false;
    }
}

void GameManager::init() {
    headTexture = loadTileTexture(Constants::SNAKE_HEAD_T);
    bodyTextureStraight = loadTileTexture(Constants::SNAKE_BODY_STR_T);
    bodyTextureCurved = loadTileTexture(Constants::SNAKE_BODY_CRV_T);
    bodyTextureTail = loadTileTexture(Constants::SNAKE_BODY_TL_T);
    foodTexture = loadTileTexture(Constants::FOOD_T);
    cactusTexture = loadTileTexture(Constants::OBST_T);
    texStart = LoadTexture(Constants::START_SCREEN_T);
    texWin = LoadTexture(Constants::WIN_SCREEN_T);
    texLose = LoadTexture(Constants::LOSS_SCREEN_T);
}

void GameManager::startSnake() {
    snake = std::make_unique<Snake>(
        Constants::GRID_COLS / 2 - 1, Constants::GRID_ROWS / 2,
        headTexture,
        bodyTextureStraight,
        bodyTextureCurved,
        bodyTextureTail
    );
}

void GameManager::eat() {
    for (int i = 0; i < allGameObjects.size(); ++i) {
        Entity* obj = allGameObjects.at(i);

        if (obj->getGridPos() == snake->getGridPos()) {

            if (Obstacle* obstacle = dynamic_cast<Obstacle*>(obj)) {
                if (obstacle->isLethal()) {
                    snake->setAlive(false);
                    break;
                }
            }

            if (Food* food = dynamic_cast<Food*>(obj)) {
                score += food->getPointValue();
                snake->grow();
            }

            occupied[obj->getGridPos().getX()]
                [obj->getGridPos().getY()] = false;

            delete obj;
            allGameObjects.erase(allGameObjects.begin() + i);

            break;
        }
    }

    return;
}
void GameManager::run() {

    InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, "Snake 2");

    SetTargetFPS(Constants::TARGET_FPS);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    loadData();
    init();

    float moveTimer = 0;
    float foodTimer = 0;

    // test



    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        if (flag == 0) {
            checkForGameStart();
            BeginDrawing();
            ClearBackground(RAYWHITE);
            //std::cout << texStart.width << " x " << texStart.height << '\n';
            Rectangle source = { 0, 0, (float)texStart.width, (float)texStart.height };
            Rectangle dest = { 0 , 0, (float)Constants::SCREEN_WIDTH, (float)Constants::SCREEN_HEIGHT};
            DrawTexturePro(texStart, source, dest, { 0, 0 }, 0.0f, WHITE);
            EndDrawing();
        }
        if (flag == 3) {
            checkForGameRestart();
            BeginDrawing();
            ClearBackground(RAYWHITE);
            //std::cout << texStart.width << " x " << texStart.height << '\n';
            Rectangle source = { 0, 0, (float)texWin.width, (float)texWin.height };
            Rectangle dest = { 0 , 0, (float)Constants::SCREEN_WIDTH, (float)Constants::SCREEN_HEIGHT };
            DrawTexturePro(texWin, source, dest, { 0, 0 }, 0.0f, WHITE);
            DrawText(TextFormat("Wins: %d", wins+1), Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2, Constants::SCREEN_HEIGHT - Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);

            EndDrawing();
        }
        if (flag == 1 || flag == 2) {
            if (!snake->getIsAlive()) {
                flag = 2;
                checkForGameRestart();
            }
            float deltaTime = GetFrameTime();
            moveTimer += deltaTime;
            foodTimer += deltaTime;
            std::optional<Constants::Direction> newDir = handleInput();
            if (newDir.has_value()) {
                //std::cout << "input\n";
                snake->turn(newDir.value());
            }
            float moveDelay = Constants::BASE_MOVE_DELAY -
                (Constants::BASE_MOVE_DELAY - Constants::MIN_MOVE_DELAY) *
                (static_cast<float>(score) / Constants::WIN_POINTS);
            moveDelay = std::max(Constants::MIN_MOVE_DELAY, moveDelay);
            if (moveTimer >= moveDelay) {
                moveTimer -= moveDelay;
                snake->move();
                eat();
                if (score >= 67) {
                    flag = 3;
                }
            }
            if (foodTimer >= Constants::BASE_FOOD_DELAY && snake->getIsAlive()) {
                foodTimer -= Constants::BASE_FOOD_DELAY;
                spawnFood();
                spawnObstacle();
            }
            // Draw
            //----------------------------------------------------------------------------------
            BeginDrawing();
            ClearBackground(RAYWHITE);
            GameBoard::draw();
            for (Entity* object : allGameObjects) {
                object->draw();
            }
            snake->draw();

            if (flag == 2) {
                DrawText(TextFormat("Game over!", score), Constants::SCREEN_WIDTH/2 - Constants::CELL_SIZE * 2, Constants::SCREEN_HEIGHT / 2, Constants::CELL_SIZE, LIGHTGRAY);
                DrawText(TextFormat("Aura: %d", score), Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2, Constants::SCREEN_HEIGHT / 2 + Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);
                if (score > highScore) {
                    DrawText(TextFormat("New Highscore!"), Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2, Constants::SCREEN_HEIGHT / 2 + 2*Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);
                }
                else {
                    DrawText(TextFormat("Highscore: %d", highScore), Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2, Constants::SCREEN_HEIGHT / 2 + 2 * Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);
                }
            }
            else {
                DrawText(TextFormat("Aura: %d", score), Constants::SCREEN_WIDTH - Constants::CELL_SIZE * 5, 0 + Constants::CELL_SIZE / 2, Constants::CELL_SIZE, LIGHTGRAY);
            }

            EndDrawing();
        }

    }

    // De-Initialization
    end();
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    if (flag == 2) {

        if (score > highScore) {
            highScore = score;
            saveData();
        }
        saveData();
    }
    if (flag == 3) {
        ++wins;

        if (score > highScore) {
            highScore = score;
            saveData();
        }
        saveData();
    }
}

void GameManager::end() {
    // 1. Unload Textures from GPU memory
    UnloadTexture(headTexture);
    UnloadTexture(bodyTextureStraight);
    UnloadTexture(bodyTextureCurved);
    UnloadTexture(bodyTextureTail);
    UnloadTexture(foodTexture);
    UnloadTexture(texStart);
    UnloadTexture(texWin);
    UnloadTexture(texLose);

}
