#include "Snake.h"

Snake::Snake()
    : direction_(SnakeDirection::Stop)
    , growPending_(false)
{
}

void Snake::Initialize(const Point& head)
{
    body_.clear();
    body_.push_back(head);
    direction_ = SnakeDirection::Stop;
    growPending_ = false;
}

void Snake::SetDirection(SnakeDirection newDirection)
{
    if (direction_ == SnakeDirection::Left && newDirection == SnakeDirection::Right)
        return;
    if (direction_ == SnakeDirection::Right && newDirection == SnakeDirection::Left)
        return;
    if (direction_ == SnakeDirection::Up && newDirection == SnakeDirection::Down)
        return;
    if (direction_ == SnakeDirection::Down && newDirection == SnakeDirection::Up)
        return;

    if (newDirection != SnakeDirection::Stop)
        direction_ = newDirection;
}

SnakeDirection Snake::Direction() const
{
    return direction_;
}

void Snake::Move(int stageWidth, int stageHeight)
{
    if (direction_ == SnakeDirection::Stop || body_.empty())
        return;

    Point next = body_.front();
    switch (direction_)
    {
    case SnakeDirection::Left:
        next.x -= 1;
        break;
    case SnakeDirection::Right:
        next.x += 1;
        break;
    case SnakeDirection::Up:
        next.y -= 1;
        break;
    case SnakeDirection::Down:
        next.y += 1;
        break;
    default:
        break;
    }

    if (next.x < 0)
        next.x = stageWidth - 1;
    else if (next.x >= stageWidth)
        next.x = 0;

    if (next.y < 0)
        next.y = stageHeight - 1;
    else if (next.y >= stageHeight)
        next.y = 0;

    body_.insert(body_.begin(), next);

    if (!growPending_)
        body_.pop_back();
    else
        growPending_ = false;
}

void Snake::Grow()
{
    growPending_ = true;
}

bool Snake::HasSelfCollision() const
{
    if (body_.size() < 2)
        return false;

    const Point& head = body_.front();
    for (size_t i = 1; i < body_.size(); ++i)
    {
        if (body_[i] == head)
            return true;
    }
    return false;
}

bool Snake::Occupies(const Point& point) const
{
    for (const Point& cell : body_)
    {
        if (cell == point)
            return true;
    }
    return false;
}

const std::vector<Point>& Snake::Body() const
{
    return body_;
}

Point Snake::Head() const
{
    if (body_.empty())
        return { 0, 0 };
    return body_.front();
}

void Snake::SetState(const std::vector<Point>& body, SnakeDirection SnakeDirection)
{
    body_ = body;
    direction_ = SnakeDirection;
    growPending_ = false;
}
