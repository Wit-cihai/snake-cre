#pragma once

#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "Input.h"
#include "SaveSystem.h"

class Game
{
public:
    Game();
    void Run();

private:
    void Initialize();
    bool TryLoad();
    void Reset();
    void ApplyLoadedState(const Snake& snake, const Food& food, int score, bool pause, bool fullWidth);
    void ProcessFrame();

    static const int kStageWidth = 20;
    static const int kStageHeight = 20;

    Snake snake_;
    Food food_;
    Renderer renderer_;
    InputSystem input_; 
    SaveSystem saveSystem_;

    bool isGameOver_;
    bool isPause_;
    bool fullWidth_;
    int score_;
    bool quit_;
};
