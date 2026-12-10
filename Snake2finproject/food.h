#pragma once
#include "Object.h"

class Food : public Object {
private:
    int pointValue;

public:
    Food(int x, int y, Texture2D tex, int points);
    Food(Math::Vec2<int> pos, Texture2D tex, int points);

    ~Food() override = default;

    int getPointValue() const override;
    bool isLethal() const override;

    void draw() override;
    void update() override;
};