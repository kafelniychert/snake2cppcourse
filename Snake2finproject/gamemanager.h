#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "raylib.h"   
#include <vector>     
#include "Entity.h"   
#include "Snake.h"
#include <memory>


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
    void eat();
    void checkForGameStart();
    void checkForGameRestart();

public:
    GameManager();
    ~GameManager();
    void run();
};

#endif
