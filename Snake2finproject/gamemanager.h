#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "raylib.h"   
#include <vector>     
#include "Entity.h"   


class GameManager {
private:
    // --- Textures ---
    Texture2D headTexture;
    Texture2D bodyTextureStraight;
    Texture2D bodyTextureCurved;
    Texture2D foodTexture;

    // --- Game Objects ---
    std::vector<Entity*> allGameObjects;

    bool occupied[16][16] = {};

    void end();
    void init();
    bool spawnFood();
public:
    GameManager();
    ~GameManager();
    void run();
};

#endif
