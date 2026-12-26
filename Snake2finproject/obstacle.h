#pragma once
#include "Object.h"

class Obstacle : public Object {
private:
    int pointValue;

public:
    Obstacle(int x, int y, Texture2D tex);
    Obstacle(Math::Vec2<int> pos, Texture2D tex);

    ~Obstacle() override = default;

    int getPointValue() const override { return 0; };
    bool isLethal() const override { return true; };

    void draw() override;
    void update() override;
};
