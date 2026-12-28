/**
 * @file gamemanager.cpp
 * @brief Input handling, round transitions, timed updates, rendering and persistence.
 */

#include "gamemanager.h"
#include "gameboard.h"
#include "constants.h"
#include "food.h"
#include "obstacle.h"
#include "vec2.h"
#include <algorithm>
#include <fstream>
#include <iostream>

namespace {
    /**
     * @brief Load a tile sprite and transfer its pixels to the GPU.
     *
     * @details Read the source image into CPU memory. If either dimension exceeds the cell size, resize
     *          both dimensions to fit one tile. Create a texture, release the temporary image and keep
     *          the texture for later draws.
     *
     * @param[in] path Path to the image file, relative to the working directory or absolute.
     * @return A raylib texture handle, or an empty handle if the image cannot be read.
     * @pre A raylib graphics context is active.
     * @author ChatGPT (original implementation)
     */
    Texture2D loadTileTexture(const char* path) {
        Image image = LoadImage(path);
        if (!IsImageValid(image)) return {};

        // Resize once at load time to preserve detail when the game draws small cells.
        if (image.width > Constants::CELL_SIZE || image.height > Constants::CELL_SIZE) {
            ImageResize(&image, Constants::CELL_SIZE, Constants::CELL_SIZE);
        }
        Texture2D texture = LoadTextureFromImage(image);
        UnloadImage(image); // The texture now has its own copy on the GPU.
        return texture;
    }
}

/**
 * @par Implementation
 * The manager starts with flag zero. The window and GPU resources are created later in run().
 */
GameManager::GameManager() {
    headTexture = { 0 };
    bodyTextureStraight = { 0 };
    bodyTextureCurved = { 0 };
    bodyTextureTail = { 0 };
    foodTexture = { 0 };
    bananaTexture = { 0 };
    score = 0;
    flag = 0;
}

/**
 * @par Implementation
 * Clearing a vector of raw pointers does not destroy the pointed-to objects. Delete them first.
 */
GameManager::~GameManager() {
    // Entity has a virtual destructor, so each pointer destroys the correct derived object.
    for (Entity* obj : allGameObjects) {
        delete obj;
    }
    allGameObjects.clear();
}

/**
 * @par Implementation
 * An early return gives the first matching direction priority if several keys are held in the same
 * frame.
 */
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
    // The Z + O + V shortcut sets the score one point below victory.
    // Directional input takes priority because the checks above return immediately.
    if (IsKeyDown(KEY_V) && IsKeyDown(KEY_A) && IsKeyDown(KEY_R) && flag == 1) {
        score = 66;
    }

    return std::nullopt;
}

/**
 * @par Implementation
 * Enter switches flag from zero to one. The new snake and the stationary objects have separate reset
 * paths.
 */
void GameManager::checkForGameStart() {
    if (IsKeyDown(KEY_ENTER)) {
        flag = 1;
        startSnake();
        resetObjects();
    }
}

/**
 * @par Implementation
 * Save the finished score before setting it to zero. Only a victory increments the number of wins.
 */
void GameManager::checkForGameRestart() {
    if (IsKeyDown(KEY_SPACE)) {
        // Record the result before resetting the score and leaving the end screen.
        if (flag == 2) {
            if (score > highScore) {
                highScore = score;
            }
            saveData();
        }
        if (flag == 3) {
            ++wins;

            if (score > highScore) {
                highScore = score;
            }
            saveData();
        }

        flag = 0;
        score = 0;
        startSnake();
        resetObjects();
    }
}

/**
 * @par Implementation
 * Deleting the objects alone would leave stale occupied cells. Clear the grid as well as the pointer
 * vector.
 */
void GameManager::resetObjects() {
    for (Entity* obj : allGameObjects) {
        delete obj;
    }
    allGameObjects.clear();

    // A cleared cell can hold a fruit or a cactus.
    for (int i = 0; i < Constants::GRID_COLS; ++i) {
        for (int j = 0; j < Constants::GRID_ROWS; ++j) {
            occupied[i][j] = false;
        }
    }
}

/**
 * @par Implementation
 * Both values are written in the order expected by loadData(). Opening the output stream replaces the
 * previous record.
 */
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

/**
 * @par Implementation
 * A missing file and an unreadable pair of integers both result in a fresh set of totals.
 */
void GameManager::loadData() {
    std::ifstream file("save.txt");

    if (!file.is_open()) {
        // A first run may have no save file.
        highScore = 0;
        wins = 0;
        return;
    }

    if (!(file >> highScore >> wins)) {
        // Discard a partial record if either number is missing or malformed.
        highScore = 0;
        wins = 0;
    }

    file.close();
}

/**
 * @par Implementation
 * Rebuild the list for each placement so two objects cannot share a cell.
 * The snake also reserves the cell immediately ahead of its head.
 */
bool GameManager::spawnObject(bool isFood) {
    std::vector<Math::Vec2<int>> freeCells;
    for (int x = 0; x < Constants::GRID_COLS; ++x) {
        for (int y = 0; y < Constants::GRID_ROWS; ++y) {
            Math::Vec2<int> pos(x, y);
            if (!occupied[x][y] && !snake->check4Snake(pos)) {
                freeCells.push_back(pos);
            }
        }
    }

    if (freeCells.empty()) {
        return false;
    }

    // GetRandomValue includes both endpoints.
    const int index = GetRandomValue(0, static_cast<int>(freeCells.size()) - 1);
    const Math::Vec2<int> pos = freeCells[index];
    if (isFood) {
        // Roll once per fruit so the same choice determines both its sprite and its reward.
        const bool isBanana = GetRandomValue(1, 100) <= Constants::BANANA_CHANCE_PERCENT;
        const Texture2D texture = isBanana ? bananaTexture : foodTexture;
        const int points = isBanana ? Constants::BANANA_POINTS : Constants::APPLE_POINTS;
        allGameObjects.push_back(new Food(pos, texture, points));
    }
    else {
        allGameObjects.push_back(new Obstacle(pos, cactusTexture));
    }

    occupied[pos.getX()][pos.getY()] = true;
    return true;
}

/**
 * @par Implementation
 * Small sprites use loadTileTexture(). The two backgrounds keep their full resolution for the menu and
 * victory screen.
 */
void GameManager::init() {
    headTexture = loadTileTexture(Constants::SNAKE_HEAD_T);
    bodyTextureStraight = loadTileTexture(Constants::SNAKE_BODY_STR_T);
    bodyTextureCurved = loadTileTexture(Constants::SNAKE_BODY_CRV_T);
    bodyTextureTail = loadTileTexture(Constants::SNAKE_BODY_TL_T);
    foodTexture = loadTileTexture(Constants::FOOD_T);
    bananaTexture = loadTileTexture(Constants::BANANA_T);
    cactusTexture = loadTileTexture(Constants::OBST_T);
    texStart = LoadTexture(Constants::START_SCREEN_T);
    texWin = LoadTexture(Constants::WIN_SCREEN_T);
}

/**
 * @par Implementation
 * The manager passes existing texture handles to the constructor. Restarting does not reload image
 * files.
 */
void GameManager::startSnake() {
    snake = std::make_unique<Snake>(
        Constants::GRID_COLS / 2 - 1, Constants::GRID_ROWS / 2,
        headTexture,
        bodyTextureStraight,
        bodyTextureCurved,
        bodyTextureTail
    );
}

/**
 * @par Implementation
 * Stop after the first match because spawnObject() reserves a separate cell for each item.
 */
void GameManager::eat() {
    // At most one object occupies the head's cell. A failed pointer cast yields nullptr.
    for (int i = 0; i < allGameObjects.size(); ++i) {
        Entity* obj = allGameObjects.at(i);

        if (obj->getGridPos() == snake->getGridPos()) {
            // A fatal collision leaves the cactus visible on the final board.
            if (Obstacle* obstacle = dynamic_cast<Obstacle*>(obj)) {
                if (obstacle->isLethal()) {
                    snake->setAlive(false);
                    break;
                }
            }

            if (Food* food = dynamic_cast<Food*>(obj)) {
                score += food->getPointValue();
                snake->grow(); // Each fruit adds exactly one segment, regardless of its points.
            }

            // Release the cell before deleting the object. Erasing then removes its pointer.
            occupied[obj->getGridPos().getX()]
                [obj->getGridPos().getY()] = false;

            delete obj;
            allGameObjects.erase(allGameObjects.begin() + i);

            break;
        }
    }
}

/**
 * @par Implementation
 * Choose the screen after input and movement so a state change never draws two frames.
 */
void GameManager::drawFrame() const {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    switch (flag) {
    case 0:
        drawMenu();
        break;
    case 1:
        drawGame();
        break;
    case 2:
        drawGameOver();
        break;
    case 3:
        drawVictory();
        break;
    }

    EndDrawing();
}

void GameManager::drawMenu() const {
    Rectangle source = { 0, 0, (float)texStart.width, (float)texStart.height };
    Rectangle dest = { 0, 0, (float)Constants::SCREEN_WIDTH, (float)Constants::SCREEN_HEIGHT };
    DrawTexturePro(texStart, source, dest, { 0, 0 }, 0.0f, WHITE);
    DrawText("Press enter to play",
        Constants::CELL_SIZE * 2,
        Constants::SCREEN_HEIGHT - Constants::CELL_SIZE,
        Constants::CELL_SIZE, LIGHTGRAY);
}

void GameManager::drawBoard() const {
    GameBoard::draw();
    for (Entity* object : allGameObjects) {
        object->draw();
    }
    snake->draw();
}

void GameManager::drawGame() const {
    drawBoard();
    DrawText(TextFormat("Aura: %d", score),
        Constants::SCREEN_WIDTH - Constants::CELL_SIZE * 5,
        Constants::CELL_SIZE / 2,
        Constants::CELL_SIZE, LIGHTGRAY);
}

void GameManager::drawGameOver() const {
    drawBoard();
    DrawText("Press space to restart",
        Constants::CELL_SIZE * 4,
        Constants::SCREEN_HEIGHT - Constants::CELL_SIZE,
        Constants::CELL_SIZE / 2, LIGHTGRAY);

    // Keep the three result lines one tile apart.
    const int x = Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2;
    const int y = Constants::SCREEN_HEIGHT / 2;
    DrawText("Game over!", x, y, Constants::CELL_SIZE, LIGHTGRAY);
    DrawText(TextFormat("Aura: %d", score), x, y + Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);

    const char* record = score > highScore ? "New Highscore!" : TextFormat("Highscore: %d", highScore);
    DrawText(record, x, y + 2 * Constants::CELL_SIZE, Constants::CELL_SIZE, LIGHTGRAY);
}

void GameManager::drawVictory() const {
    Rectangle source = { 0, 0, (float)texWin.width, (float)texWin.height };
    Rectangle dest = { 0, 0, (float)Constants::SCREEN_WIDTH, (float)Constants::SCREEN_HEIGHT };
    DrawTexturePro(texWin, source, dest, { 0, 0 }, 0.0f, WHITE);

    // The current win is recorded when the player restarts or closes the game.
    DrawText(TextFormat("Wins: %d", wins + 1),
        Constants::SCREEN_WIDTH / 2 - Constants::CELL_SIZE * 2,
        Constants::SCREEN_HEIGHT - Constants::CELL_SIZE * 2,
        Constants::CELL_SIZE, LIGHTGRAY);
    DrawText("Press space to play again",
        Constants::CELL_SIZE * 4,
        Constants::SCREEN_HEIGHT - Constants::CELL_SIZE,
        Constants::CELL_SIZE / 2, LIGHTGRAY);
}

/**
 * @par Implementation
 * The state flag selects the screen. Movement and spawning each subtract their own interval, retaining
 * leftover time for the next frame.
 */
void GameManager::run() {
    InitWindow(Constants::SCREEN_WIDTH, Constants::SCREEN_HEIGHT, "Snake 2");

    SetTargetFPS(Constants::TARGET_FPS);

    // A shortcut or terminal can start the game outside its resource folder.
    if (!FileExists(Constants::START_SCREEN_T)) {
        ChangeDirectory(GetApplicationDirectory());
    }

    loadData();
    init();

    float moveTimer = 0;
    float foodTimer = 0;
    float cactusTimer = 0;

    // Menu and end screens share the same window as the board.
    while (!WindowShouldClose()) {
        // Record a finished round before choosing which screen to draw.
        if (flag == 2 || flag == 3) {
            checkForGameRestart();
        }
        if (flag == 0) {
            moveTimer = 0;
            foodTimer = 0;
            cactusTimer = 0;
            checkForGameStart();
        }
        if (flag == 1) {
            // Accumulate time independently so rendering speed does not set the movement rate.
            float deltaTime = GetFrameTime();
            moveTimer += deltaTime;
            foodTimer += deltaTime;
            cactusTimer += deltaTime;
            std::optional<Constants::Direction> newDir = handleInput();
            if (newDir.has_value()) {
                snake->turn(newDir.value());
            }

            // Each point shortens the interval until the minimum delay is reached.
            float moveDelay = Constants::BASE_MOVE_DELAY -
                (Constants::BASE_MOVE_DELAY - Constants::MIN_MOVE_DELAY) *
                (static_cast<float>(score) / Constants::WIN_POINTS);
            moveDelay = std::max(Constants::MIN_MOVE_DELAY, moveDelay);
            if (moveTimer >= moveDelay) {
                // Retain fractional time and test collisions at the new head position.
                moveTimer -= moveDelay;
                snake->move();
                eat();
                if (!snake->getIsAlive()) {
                    flag = 2;
                }
                else if (score >= Constants::WIN_POINTS) {
                    flag = 3;
                }
            }

            if (foodTimer >= Constants::BASE_FOOD_DELAY && flag == 1) {
                foodTimer -= Constants::BASE_FOOD_DELAY;
                spawnObject(true); // Apple or banana
            }
            if (cactusTimer >= Constants::BASE_CACTUS_DELAY && flag == 1) {
                cactusTimer -= Constants::BASE_CACTUS_DELAY;
                spawnObject(false); // Cactus
            }
        }

        drawFrame();
    }

    end();
    CloseWindow();

    // Closing an end screen bypasses the Space key, so record the result here too.
    if (flag == 2) {
        if (score > highScore) {
            highScore = score;
        }
        saveData();
    }
    if (flag == 3) {
        ++wins;

        if (score > highScore) {
            highScore = score;
        }
        saveData();
    }
}

/**
 * @par Implementation
 * Each texture handle has a single owner, even though many segments or fruits may use it. Release each
 * handle once before CloseWindow().
 */
void GameManager::end() {
    UnloadTexture(headTexture);
    UnloadTexture(bodyTextureStraight);
    UnloadTexture(bodyTextureCurved);
    UnloadTexture(bodyTextureTail);
    UnloadTexture(foodTexture);
    UnloadTexture(bananaTexture);
    UnloadTexture(texStart);
    UnloadTexture(texWin);
    UnloadTexture(cactusTexture);
}
