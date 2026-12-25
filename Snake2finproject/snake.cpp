#include "Snake.h"
#include "Entity.h"
#include "Constants.h"

Snake::Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC)
    : Entity(x, y), texHead(texHead), texBodyS(texBodyS), texBodyC(texBodyC), head(x, y, texHead, Constants::Direction::RIGHT), isAlive(true) {
    dir = Constants::Direction::RIGHT;
    lastMoveDir = Constants::Direction::RIGHT;
    body.push(SnakeBody(Constants::GRID_COLS / 2-2, Constants::GRID_ROWS / 2, texBodyS, dir));
    body.push(SnakeBody(Constants::GRID_COLS / 2 -  3, Constants::GRID_ROWS / 2, texBodyS, dir));
    body.push(SnakeBody(Constants::GRID_COLS / 2  - 4, Constants::GRID_ROWS / 2, texBodyS, dir));
}

Snake::Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC)
    : Entity(pos), texHead(texHead), texBodyS(texBodyS), texBodyC(texBodyC), head(pos, texHead, Constants::Direction::RIGHT), isAlive(true) {
    dir = Constants::Direction::RIGHT;
    lastMoveDir = Constants::Direction::RIGHT;
}


void Snake::draw() {
    if (!isAlive) return;
    for (int i = 0; i < body.size(); ++i) {
        body.get(i)->getValue().draw();
    }
    head.draw();
}

void Snake::update() {

}

void Snake::grow() {

    //TODO:
    // make it appear with dir of the previous pos of tail not current pos of tail

    if (body.size() <= 0) return;
    Math::Vec2<int> offset(0, 0);
    if (body.getLast()->getValue().getDir() == Constants::Direction::UP) {
        offset.setX(0);
        offset.setY(1);
    }
    if (body.getLast()->getValue().getDir() == Constants::Direction::RIGHT) {
        offset.setX(-1);
        offset.setY(0);
    }
    if (body.getLast()->getValue().getDir() == Constants::Direction::DOWN) {
        offset.setX(0);
        offset.setY(-1);
    }
    if (body.getLast()->getValue().getDir() == Constants::Direction::LEFT) {
        offset.setX(1);
        offset.setY(0);
    }
    SnakeBody tmp = body.getLast()->getValue();
    tmp.setGridPos(tmp.getGridPos() + offset);
    body.push(tmp);
}

void Snake::move() {

    for (int i = body.size() - 1; i > 0; --i) {
        body.get(i)->setValue(body.get(i - 1)->getValue());
    }
    SnakeBody tmp = body.getFirst()->getValue();
    tmp.setGridPos(head.getGridPos());
    tmp.setDir(lastMoveDir);
    body.getFirst()->setValue(tmp);

    Math::Vec2<int> moveBy(0, 0);
    if (dir == Constants::Direction::UP) {
        moveBy.setX(0);
        moveBy.setY(-1);
    }
    if (dir == Constants::Direction::RIGHT) {
        moveBy.setX(1);
        moveBy.setY(0);
    }
    if (dir == Constants::Direction::DOWN) {
        moveBy.setX(0);
        moveBy.setY(1);
    }
    if (dir == Constants::Direction::LEFT) {
        moveBy.setX(-1);
        moveBy.setY(0);
    }
    head.setGridPos(head.getGridPos() + moveBy);
    //gridPos=Math::Vec2(head.getGridPos() + moveBy);
    // if(head.getGridPos().getX() == 
    if (head.getGridPos().getX() > Constants::GRID_COLS-1) {
        head.setGridPos(Math::Vec2<int>(0, head.getGridPos().getY()));
    }
    if (head.getGridPos().getX() < 0) {
        head.setGridPos(Math::Vec2<int>(Constants::GRID_COLS - 1, head.getGridPos().getY()));
    }
    if (head.getGridPos().getY() > Constants::GRID_ROWS - 1) {
        head.setGridPos(Math::Vec2<int>(head.getGridPos().getX(), 0));
    }
    if (head.getGridPos().getY() < 0) {
        head.setGridPos(Math::Vec2<int>(head.getGridPos().getX(), Constants::GRID_ROWS - 1));
    }
    lastMoveDir = dir;
    head.setDir(dir);

    gridPos = head.getGridPos();
}

void Snake::turn(Constants::Direction newDir) {
    if (newDir != dir && newDir != lastMoveDir) {
        if (newDir == Constants::Direction::UP) {
            if (lastMoveDir != Constants::Direction::DOWN) {
                dir = newDir;
                //head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::RIGHT) {
            if (lastMoveDir != Constants::Direction::LEFT) {
                dir = newDir;
                //head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::DOWN) {
            if (lastMoveDir != Constants::Direction::UP) {
                dir = newDir;
                //head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::LEFT) {
            if (lastMoveDir != Constants::Direction::RIGHT) {
                dir = newDir;
                //head.setDir(dir);
            }
        }
    }
}