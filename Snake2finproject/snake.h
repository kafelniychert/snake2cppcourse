#ifndef SNAKE_H
#define SNAKE_H

#include "Entity.h"
#include "raylib.h"
#include "vec2.h"
#include "constants.h"
#include "snakehead.h"
#include "snakebody.h"
#include "linkedlist.h"



class Snake : public Entity {
public:
    Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT);
    Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT);
    ~Snake() = default;

    bool getIsAlive() const { return isAlive; };
    void setAlive(bool alive) { this->isAlive = alive; }

    void draw() override;
    void update() override;
    void move();
    void turn(Constants::Direction newDir);
    void grow();
    void updateTextures();
    bool check4Snake(Math::Vec2<int> pos);
    bool check4SnakeSelf(Math::Vec2<int> pos);

private:
    bool isAlive;
    Constants::Direction dir;
    Constants::Direction lastMoveDir;
    Constants::Direction tailSpawnDir;
    SnakeHead head;
    // Math::LinkedList<SnakeBody> body;  // Enable once SnakeBody is implemented.
    Texture2D texHead;
    Texture2D texBodyS;
    Texture2D texBodyC;
    Texture2D texBodyT;
    Math::LinkedList<SnakeBody> body;
};

#endif