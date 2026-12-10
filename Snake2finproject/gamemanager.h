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

    void end();
    void init();
    void spawnFood();
public:
    GameManager();
    ~GameManager();
    void run();
};

#endif
