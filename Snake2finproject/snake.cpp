/**
 * @file snake.cpp
 * @brief Implementation of the wrapping movement path and segment connections.
 */

#include "snake.h"
#include "constants.h"
#include <algorithm>

namespace {
    /**
     * @brief Move by a signed cell count and wrap at the board boundaries.
     *
     * @details Adjust just the coordinate along the requested axis. Add the corresponding board
     *          dimension before taking the remainder. Growth takes one step backwards and spawning uses
     *          up to three backward steps.
     *
     * @param[in] pos Starting cell inside the board.
     * @param[in] dir Direction for a positive step.
     * @param[in] steps Signed number of cells to travel. The default is one.
     * @return The destination cell after wrapping the coordinates.
     * @pre The backward displacement on either axis must not exceed that board dimension.
     * @author ChatGPT (original implementation)
     */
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

    /**
     * @brief Convert a movement direction to the side numbering used by SnakeBody.
     *
     * @details The corner code uses counterclockwise order starting at the right edge, independent of
     *          the order in Constants::Direction.
     *
     * @param[in] dir Heading to translate into a side number.
     * @return 0 for right, 1 for up, 2 for left, 3 for down, or -1 for an unrecognized value.
     * @author ChatGPT (original implementation)
     */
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

/**
 * @par Implementation
 * Delegating avoids maintaining two copies of the initial body placement logic.
 */
Snake::Snake(int x, int y, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT)
    : Snake(Math::Vec2<int>(x, y), texHead, texBodyS, texBodyC, texBodyT) {
}

/**
 * @par Implementation
 * Each negative step places a segment farther behind the head. Assigning shapes after all three
 * insertions makes the tail visible in the first frame.
 */
Snake::Snake(Math::Vec2<int> pos, Texture2D texHead, Texture2D texBodyS, Texture2D texBodyC, Texture2D texBodyT)
    : Entity(pos), isAlive(true), dir(Constants::Direction::RIGHT), lastMoveDir(dir), tailSpawnDir(dir),
      head(pos, texHead, dir) {
    // Place each segment relative to the actual spawn cell, even near the left edge.
    for (int i = 1; i <= 3; ++i) {
        body.push(SnakeBody(stepOnBoard(pos, dir, -i), texBodyS, texBodyC, texBodyT, dir));
    }
    updateTextures();
}

/**
 * @par Implementation
 * Traverse from the first node with getNext(). Draw the head last, including on the final frame of a
 * lost round.
 */
void Snake::draw() {
    for (auto* node = body.getFirst(); node; node = node->getNext()) {
        node->getValue().draw();
    }
    head.draw();
}

/**
 * @par Implementation
 * Copy the tail before changing its cell. Appending that copy preserves the existing segment when the
 * snake lengthens.
 */
void Snake::grow() {
    if (!body.getLast()) return;

    // The tail may already have turned since leaving the cell we need to restore.
    SnakeBody tail = body.getLast()->getValue();
    tail.setGridPos(stepOnBoard(tail.getGridPos(), tailSpawnDir, -1));
    tail.setDir(tailSpawnDir);
    body.push(tail);
    updateTextures();
}

/**
 * @par Implementation
 * Use the opposite side of the next heading to find the incoming connection. For example, sides 2 and 3
 * give the code 123 for a left-to-bottom bend.
 */
void Snake::updateTextures() {
    // Stored headings work across a wrap, where neighboring coordinates can be far apart.
    for (auto* node = body.getFirst(); node; node = node->getNext()) {
        SnakeBody segment = node->getValue();
        auto* next = node->getNext();
        if (!next) {
            segment.setFlag(2); // The last segment has only one neighbor.
        }
        else if (segment.getDir() == next->getValue().getDir()) {
            segment.setFlag(0); // Matching headings form a straight section.
        }
        else {
            int towardHead = textureSide(segment.getDir());
            // The next segment points into this cell, so its connecting side is opposite.
            int towardTail = (textureSide(next->getValue().getDir()) + 2) % 4;
            // Sort the sides so the same corner works in either travel direction.
            int first = std::min(towardHead, towardTail);
            int second = std::max(towardHead, towardTail);
            segment.setFlag(100 + first * 10 + second);
        }
        node->setValue(segment);
    }
}

/**
 * @par Implementation
 * A head match ends the search immediately. The remaining checks compare the candidate with each stored
 * body position.
 */
bool Snake::check4Snake(Math::Vec2<int> pos) {
    if (head.getGridPos() == pos || stepOnBoard(head.getGridPos(), dir) == pos) {
        return true;
    }

    for (int i = 0; i < body.size(); ++i) {
        if (body.get(i)->getValue().getGridPos() == pos) {
            return true;
        }
    }

    return false;
}

/**
 * @par Implementation
 * The head is stored separately, so scanning the list alone tests for an intersection with the body.
 */
bool Snake::check4SnakeSelf(Math::Vec2<int> pos) {
    for (int i = 0; i < body.size(); ++i) {
        if (body.get(i)->getValue().getGridPos() == pos) {
            return true;
        }
    }

    return false;
}

/**
 * @par Implementation
 * Walk backwards to avoid overwriting a cell before its successor reads it. The final collision check
 * runs after the tail has vacated its old position.
 */
void Snake::move() {
    if (!isAlive) return;

    tailSpawnDir = body.getLast()->getValue().getDir();
    // Copy from tail to neck so every predecessor still holds its old value when read.
    for (auto* node = body.getLast(); node->getPrevious(); node = node->getPrevious()) {
        node->setValue(node->getPrevious()->getValue());
    }

    SnakeBody neck = body.getFirst()->getValue();
    neck.setGridPos(head.getGridPos());
    neck.setDir(dir); // The neck occupies the head's old cell and points toward its new one.
    body.getFirst()->setValue(neck);

    head.setGridPos(stepOnBoard(head.getGridPos(), dir));
    lastMoveDir = dir;
    head.setDir(dir);
    gridPos = head.getGridPos();
    updateTextures();

    // The former tail cell is safe to enter once the tail has moved away.
    if (check4SnakeSelf(head.getGridPos())) {
        isAlive = false;
        return;
    }
}

/**
 * @par Implementation
 * The direction of the last completed step remains fixed between ticks. Changing the queued direction
 * cannot bypass the reversal check.
 */
void Snake::turn(Constants::Direction newDir) {
    // Several frames can pass between moves. Reject reversals against the last
    // completed move even if a different turn is already queued.
    if (newDir != dir && newDir != lastMoveDir) {
        if (newDir == Constants::Direction::UP) {
            if (lastMoveDir != Constants::Direction::DOWN) {
                dir = newDir;
            }
        }
        if (newDir == Constants::Direction::RIGHT) {
            if (lastMoveDir != Constants::Direction::LEFT) {
                dir = newDir;
            }
        }
        if (newDir == Constants::Direction::DOWN) {
            if (lastMoveDir != Constants::Direction::UP) {
                dir = newDir;
            }
        }
        if (newDir == Constants::Direction::LEFT) {
            if (lastMoveDir != Constants::Direction::RIGHT) {
                dir = newDir;
            }
        }
    }
}
