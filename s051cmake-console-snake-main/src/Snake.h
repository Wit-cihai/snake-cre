#pragma once

#include <vector>

enum class SnakeDirection { Stop = 0, Left, Right, Up, Down };

struct Point
{
    int x;
    int y;

    bool operator==(const Point& other) const
    {
        return x == other.x && y == other.y;
    }
};

class Snake
{
public:
    Snake();
    void Initialize(const Point& head);
    void SetDirection(SnakeDirection newDirection);
    SnakeDirection Direction() const;
    void Move(int stageWidth, int stageHeight);
    void Grow();
    bool HasSelfCollision() const;
    bool Occupies(const Point& point) const;
    const std::vector<Point>& Body() const;
    Point Head() const;
    void SetState(const std::vector<Point>& body, SnakeDirection direction);

private:
    std::vector<Point> body_;
    SnakeDirection direction_;
    bool growPending_;
};
