#include "Snake.h"
#include "Entity.h"
#include "Constants.h"
#include <algorithm>

namespace {
    // Negative steps walk back along the snake, including across board edges.
    Math::Vec2<int> stepOnBoard(Math::Vec2<int> pos, Constants::Direction dir, int steps = 1) {
        int x = pos.getX();
        int y = pos.getY();
        switch (dir) {
        case Constants::Direction::RIGHT: x += steps; break;
        case Constants::Direction::LEFT:  x -= steps; break;
        case Constants::Direction::UP:    y -= steps; break;
        case Constants::Direction::DOWN:  y += steps; break;
        }
        return { (x + Constants::GRID_COLS) % Constants::GRID_COLS,
                 (y + Constants::GRID_ROWS) % Constants::GRID_ROWS };
    }

    // SnakeBody's corner flags number sides counterclockwise from the right.
    int textureSide(Constants::Direction dir) {
        switch (dir) {
        case Constants::Direction::RIGHT: return 0;
        case Constants::Direction::UP:    return 1;
        case Constants::Direction::LEFT:  return 2;
        case Constants::Direction::DOWN:  return 3;
        }
        return -1;
    }
}

Snake::Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT)
    : Snake(Math::Vec2<int>(x, y), texHead, texBodyS, texBodyC, texBodyT) {
}

Snake::Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT)
    : Entity(pos), isAlive(true), dir(Constants::Direction::RIGHT), lastMoveDir(dir), tailSpawnDir(dir),
      head(pos, texHead, dir), texHead(texHead), texBodyS(texBodyS), texBodyC(texBodyC), texBodyT(texBodyT) {
    for (int i = 1; i <= 3; ++i) {
        body.push(SnakeBody(stepOnBoard(pos, dir, -i), texBodyS, texBodyC, texBodyT, dir));
    }
    updateTextures();
}

void Snake::draw() {
    //if (!isAlive) return;
    for (auto* node = body.getFirst(); node; node = node->getNext()) {
        node->getValue().draw();
    }
    head.draw();
}

void Snake::update() {

}

void Snake::grow() {
    if (!body.getLast()) return;

    // Undo the last tail step. The current tail might already be facing a new way.
    SnakeBody tail = body.getLast()->getValue();
    tail.setGridPos(stepOnBoard(tail.getGridPos(), tailSpawnDir, -1));
    tail.setDir(tailSpawnDir);
    body.push(tail);
    updateTextures();
}

void Snake::updateTextures() {
    // Each segment points toward the head along the path it actually took.
    // These headings stay valid even when adjacent cells lie on opposite edges.
    for (auto* node = body.getFirst(); node; node = node->getNext()) {
        SnakeBody segment = node->getValue();
        auto* next = node->getNext();
        if (!next) {
            segment.setFlag(2); // Tail
        }
        else if (segment.getDir() == next->getValue().getDir()) {
            segment.setFlag(0); // Straight
        }
        else {
            int towardHead = textureSide(segment.getDir());
            int towardTail = (textureSide(next->getValue().getDir()) + 2) % 4;
            // Store the two connected sides in ascending order, e.g. left + down = 123.
            int first = std::min(towardHead, towardTail);
            int second = std::max(towardHead, towardTail);
            segment.setFlag(100 + first * 10 + second);
        }
        node->setValue(segment);
    }
}

bool Snake::check4Snake(Math::Vec2<int> pos) {
    if (head.getGridPos() == pos) {
        return true;
    }

    for (int i = 0; i < body.size(); ++i) {
        if (body.get(i)->getValue().getGridPos() == pos) {
            return true;
        }
    }

    return false;
}

bool Snake::check4SnakeSelf(Math::Vec2<int> pos) {

    for (int i = 0; i < body.size(); ++i) {
        if (body.get(i)->getValue().getGridPos() == pos) {
            return true;
        }
    }

    return false;
}

void Snake::move() {
    if (!isAlive) return;

    tailSpawnDir = body.getLast()->getValue().getDir();
    for (auto* node = body.getLast(); node->getPrevious(); node = node->getPrevious()) {
        node->setValue(node->getPrevious()->getValue());
    }

    SnakeBody neck = body.getFirst()->getValue();
    neck.setGridPos(head.getGridPos());
    neck.setDir(dir); // Direction leaving this cell, including on the turn itself.
    body.getFirst()->setValue(neck);

    head.setGridPos(stepOnBoard(head.getGridPos(), dir));
    lastMoveDir = dir;
    head.setDir(dir);
    gridPos = head.getGridPos();
    updateTextures();

    if (check4SnakeSelf(head.getGridPos())) {
        isAlive = false;
        return;
    }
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
