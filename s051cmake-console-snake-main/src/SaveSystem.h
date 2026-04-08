#pragma once

#include "Snake.h"
#include "Food.h"

class SaveSystem
{
public:
    bool Save(const Snake& snake, const Food& food, int score, bool isPause, bool fullWidth) const;
    bool Load(Snake& snake, Food& food, int& score, bool& isPause, bool& fullWidth) const;

private:
    static constexpr const char* kSaveFileName = "save.txt";
};
