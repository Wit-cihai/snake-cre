#include "Game.h"
#include <windows.h>
#include <iostream>

Game::Game()
    : renderer_(kStageWidth, kStageHeight)
    , isGameOver_(false)
    , isPause_(false)
    , fullWidth_(true)
    , score_(0)
    , quit_(false)
{
}

void Game::Run()
{
    SetConsoleOutputCP(CP_UTF8);
    if (!TryLoad())
    {
        Reset();
    }

    renderer_.SetFullWidth(fullWidth_);
    renderer_.Initialize();

    while (!quit_)
    {
        isGameOver_ = false;
        while (!isGameOver_ && !quit_)
        {
            ProcessFrame();
            Sleep(200 / (score_ / 50 + 1));
        }

        if (quit_)
            break;

        renderer_.RenderGameOver();

        while (!quit_ && isGameOver_)
        {
            bool saveRequested = false;
            bool loadRequested = false;
            bool pauseRequested = false;
            bool quitRequested = false;
            bool toggleRequested = false;
            SnakeDirection direction = snake_.Direction();

            input_.Poll(direction, saveRequested, loadRequested, pauseRequested, quitRequested, toggleRequested);

            if (quitRequested)
            {
                quit_ = true;
                break;
            }

            if (saveRequested)
                saveSystem_.Save(snake_, food_, score_, isPause_, fullWidth_);

            if (loadRequested)
            {
                if (TryLoad())
                    renderer_.SetFullWidth(fullWidth_);
            }

            if (pauseRequested)
                isPause_ = !isPause_;

            Sleep(50);
        }

        if (!quit_ && !isGameOver_)
            Reset();
    }
}

void Game::Initialize()
{
    isGameOver_ = false;
    isPause_ = false;
    fullWidth_ = true;
    score_ = 0;
    quit_ = false;

    snake_.Initialize({ kStageWidth / 2, kStageHeight / 2 });
    food_.Spawn(kStageWidth, kStageHeight, snake_);
}

bool Game::TryLoad()
{
    Snake loadedSnake;
    Food loadedFood;
    int loadedScore = 0;
    bool loadedPause = false;
    bool loadedWidth = true;

    if (!saveSystem_.Load(loadedSnake, loadedFood, loadedScore, loadedPause, loadedWidth))
        return false;

    ApplyLoadedState(loadedSnake, loadedFood, loadedScore, loadedPause, loadedWidth);
    return true;
}

void Game::Reset()
{
    isGameOver_ = false;
    isPause_ = false;
    fullWidth_ = true;
    score_ = 0;

    snake_.Initialize({ kStageWidth / 2, kStageHeight / 2 });
    food_.Spawn(kStageWidth, kStageHeight, snake_);
}

void Game::ApplyLoadedState(const Snake& snake, const Food& food, int score, bool pause, bool fullWidth)
{
    snake_ = snake;
    food_ = food;
    score_ = score;
    isPause_ = pause;
    fullWidth_ = fullWidth;
}

void Game::ProcessFrame()
{
    bool saveRequested = false;
    bool loadRequested = false;
    bool pauseRequested = false;
    bool quitRequested = false;
    bool toggleRequested = false;
    SnakeDirection direction = snake_.Direction();

    input_.Poll(direction, saveRequested, loadRequested, pauseRequested, quitRequested, toggleRequested);

    if (quitRequested)
    {
        quit_ = true;
        return;
    }

    if (toggleRequested)
    {
        fullWidth_ = !fullWidth_;
        renderer_.SetFullWidth(fullWidth_);
    }

    if (saveRequested)
        saveSystem_.Save(snake_, food_, score_, isPause_, fullWidth_);

    if (loadRequested)
    {
        if (TryLoad())
            renderer_.SetFullWidth(fullWidth_);
    }

    if (pauseRequested)
        isPause_ = !isPause_;

    if (!isPause_)
    {
        snake_.SetDirection(direction);
        snake_.Move(kStageWidth, kStageHeight);

        if (snake_.HasSelfCollision())
        {
            isGameOver_ = true;
        }

        if (snake_.Head() == food_.GetPosition())
        {
            score_ += 10;
            snake_.Grow();
            food_.Spawn(kStageWidth, kStageHeight, snake_);
        }
    }

    renderer_.Render(snake_, food_, score_, true);
}
