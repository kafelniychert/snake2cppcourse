#include "Snake.h"
#include "Entity.h"
#include "Constants.h"

Snake::Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC)
    : Entity(x, y), texHead(texHead), texBodyS(texBodyS), texBodyC(texBodyC), head(x, y, texHead, Constants::Direction::RIGHT) {
    dir = Constants::Direction::RIGHT;
}

Snake::Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC)
    : Entity(pos), texHead(texHead), texBodyS(texBodyS), texBodyC(texBodyC), head(pos, texHead, Constants::Direction::RIGHT) {
    dir = Constants::Direction::RIGHT;
}


void Snake::draw() {
    head.draw();
}

void Snake::update() {

}

void Snake::move() {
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

    head.setGridPos(Math::Vec2<int> (head.getGridPos().getX()%Constants::GRID_COLS, 
        head.getGridPos().getY() % Constants::GRID_ROWS));
}

void Snake::turn(Constants::Direction newDir) {
    if (newDir != dir) {
        if (newDir == Constants::Direction::UP) {
            if (dir != Constants::Direction::DOWN) {
                dir = newDir;
                head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::RIGHT) {
            if (dir != Constants::Direction::LEFT) {
                dir = newDir;
                head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::DOWN) {
            if (dir != Constants::Direction::UP) {
                dir = newDir;
                head.setDir(dir);
            }
        }
        if (newDir == Constants::Direction::LEFT) {
            if (dir != Constants::Direction::RIGHT) {
                dir = newDir;
                head.setDir(dir);
            }
        }
    }
}