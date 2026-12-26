#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "raylib.h"   
#include <vector>     
#include "Entity.h"   
#include "Snake.h"
#include <memory>
#include <optional>



class GameManager {
private:
    // --- Textures ---
    Texture2D headTexture;
    Texture2D bodyTextureStraight;
    Texture2D bodyTextureCurved;
    Texture2D bodyTextureTail;
    Texture2D foodTexture;
    Texture2D cactusTexture;
    Texture2D texStart;
    Texture2D texWin;
    Texture2D texLose;
    int highScore = 0;
    int wins = 0;

    // --- Game Objects ---
    std::vector<Entity*> allGameObjects;

    bool occupied[Constants::GRID_COLS][Constants::GRID_ROWS] = {};
    std::unique_ptr<Snake> snake;
    int score;
    int flag; // 0 start menu, 1 game, 2 death screen, 3 victory screen

    void end();
    void init();
    void startSnake();
    void resetObjects();
    bool spawnFood();
    bool spawnObstacle();
    void eat();
    void checkForGameStart();
    void checkForGameRestart();
    void saveData();
    void loadData();
    std::optional<Constants::Direction> handleInput();

public:
    GameManager();
    ~GameManager();
    void run();
};

#endif
