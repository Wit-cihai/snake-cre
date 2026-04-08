#include "Food.h"
#include <cstdlib>

Food::Food()
    : position_{0, 0}
{
}

void Food::Spawn(int stageWidth, int stageHeight, const Snake& snake)
{
    if (stageWidth <= 2 || stageHeight <= 2)
        return;

    do
    {
        position_.x = rand() % (stageWidth - 2) + 1;
        position_.y = rand() % (stageHeight - 2) + 1;
    } while (snake.Occupies(position_));
}

Point Food::GetPosition() const
{
    return position_;
}

void Food::SetPosition(const Point& point)
{
    position_ = point;
}
