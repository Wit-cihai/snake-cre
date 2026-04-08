#include "SaveSystem.h"
#include <fstream>
#include <sstream>

bool SaveSystem::Save(const Snake& snake, const Food& food, int score, bool isPause, bool fullWidth) const
{
    std::ofstream file(kSaveFileName);
    if (!file)
        return false;

    const auto& body = snake.Body();
    file << "score " << score << '\n';
    file << "direction " << static_cast<int>(snake.Direction()) << '\n';
    file << "headX " << snake.Head().x << '\n';
    file << "headY " << snake.Head().y << '\n';
    file << "fruitX " << food.GetPosition().x << '\n';
    file << "fruitY " << food.GetPosition().y << '\n';
    file << "nTail " << body.size() << '\n';
    file << "tail";
    for (const auto& cell : body)
        file << ' ' << cell.x << ',' << cell.y;
    file << '\n';
    file << "isPause " << isPause << '\n';
    file << "isFullWidth " << fullWidth << '\n';
    return true;
}

bool SaveSystem::Load(Snake& snake, Food& food, int& score, bool& isPause, bool& fullWidth) const
{
    std::ifstream file(kSaveFileName);
    if (!file)
        return false;

    std::string line;
    std::vector<Point> body;
    SnakeDirection direction = SnakeDirection::Stop;
    Point head = {0, 0};
    Point fruit = {0, 0};
    int tailCount = 0;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string key;
        ss >> key;
        if (key == "score")
            ss >> score;
        else if (key == "direction")
        {
            int dirValue;
            ss >> dirValue;
            direction = static_cast<SnakeDirection>(dirValue);
        }
        else if (key == "headX")
            ss >> head.x;
        else if (key == "headY")
            ss >> head.y;
        else if (key == "fruitX")
            ss >> fruit.x;
        else if (key == "fruitY")
            ss >> fruit.y;
        else if (key == "nTail")
            ss >> tailCount;
        else if (key == "tail")
        {
            body.clear();
            for (int i = 0; i < tailCount; ++i)
            {
                std::string pair;
                ss >> pair;
                size_t comma = pair.find(',');
                if (comma != std::string::npos)
                {
                    Point point;
                    point.x = std::stoi(pair.substr(0, comma));
                    point.y = std::stoi(pair.substr(comma + 1));
                    body.push_back(point);
                }
            }
        }
        else if (key == "isPause")
            ss >> isPause;
        else if (key == "isFullWidth")
            ss >> fullWidth;
    }

    snake.SetState(body, direction);
    food.SetPosition(fruit);
    return !body.empty();
}
