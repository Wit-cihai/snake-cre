#pragma once

#include "Snake.h"
#include "Food.h"
#include <windows.h>
#include <string>

class Renderer
{
public:
    Renderer(int stageWidth, int stageHeight);
    void Initialize();
    void SetFullWidth(bool fullWidth);
    void Render(const Snake& snake, const Food& food, int score, bool showInfo);
    void RenderGameOver();

private:
    void RenderStage(const Snake& snake, const Food& food);
    void RenderInfo(int score);
    void DrawTextAt(int x, int y, const std::wstring& text);

    static constexpr int kCornerX = 0;
    static constexpr int kCornerY = 1;
    static constexpr int kThickness = 1;

    int stageWidth_;
    int stageHeight_;
    bool fullWidth_;
    HANDLE consoleHandle_;
};
