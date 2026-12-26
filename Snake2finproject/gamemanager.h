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

    // --- Game Objects ---
    std::vector<Entity*> allGameObjects;

    bool occupied[16][16] = {};
    std::unique_ptr<Snake> snake;
    int score;

    void end();
    void init();
    bool spawnFood();
    void eat();
public:
    GameManager();
    ~GameManager();
    void run();
};

#endif
