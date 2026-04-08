#pragma once

#include "Snake.h"

class Food
{
public:
    Food();
    void Spawn(int stageWidth, int stageHeight, const Snake& snake);
    Point GetPosition() const;
    void SetPosition(const Point& point);

private:
    Point position_;
};
