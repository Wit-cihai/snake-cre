#include "Renderer.h"
#include <vector>
#include <iostream>

Renderer::Renderer(int stageWidth, int stageHeight)
    : stageWidth_(stageWidth)
    , stageHeight_(stageHeight)
    , fullWidth_(true)
    , consoleHandle_(GetStdHandle(STD_OUTPUT_HANDLE))
{
}

void Renderer::Initialize()
{
    // 动态计算缓冲区大小
    int cellWidth = fullWidth_ ? 2 : 1;
    int totalCols = (stageWidth_ + kThickness * 2) * cellWidth + 30;
    int totalRows = stageHeight_ + kThickness * 2 + 5;
    
    totalCols = totalCols > 80 ? totalCols : 80;
    totalRows = totalRows > 25 ? totalRows : 25;
    
    COORD bufferSize = { (SHORT)totalCols, (SHORT)totalRows };
    SetConsoleScreenBufferSize(consoleHandle_, bufferSize);
    
    SMALL_RECT windowRect = { 0, 0, (SHORT)(totalCols - 1), (SHORT)(totalRows - 1) };
    SetConsoleWindowInfo(consoleHandle_, TRUE, &windowRect);
    
    CONSOLE_CURSOR_INFO cursorInfo = { 1, FALSE };
    SetConsoleCursorInfo(consoleHandle_, &cursorInfo);
}

void Renderer::SetFullWidth(bool fullWidth)
{
    fullWidth_ = fullWidth;
    Initialize();
}

void Renderer::Render(const Snake& snake, const Food& food, int score, bool showInfo)
{
    RenderStage(snake, food);
    // 完全禁用RenderInfo，测试边框是否正常
    // if (showInfo) RenderInfo(score);
}

void Renderer::RenderGameOver()
{
    DrawTextAt(2, 8, L"游戏结束!!");
    DrawTextAt(2, 9, L"Y重新开始/N退出");
}

void Renderer::RenderStage(const Snake& snake, const Food& food)
{
    int cellWidth = fullWidth_ ? 2 : 1;
    int borderCols = kThickness * cellWidth;
    int gameCols = stageWidth_ * cellWidth;
    int gameRows = stageHeight_;
    
    int totalCols = gameCols + borderCols * 2;
    int totalRows = gameRows + kThickness * 2;
    
    // 创建缓冲区
    std::vector<CHAR_INFO> buffer(totalCols * totalRows);
    
    // 清空缓冲区
    for (auto& cell : buffer) {
        cell.Char.UnicodeChar = L' ';
        cell.Attributes = 0x0F;
    }
    
    // 辅助函数
    auto setCell = [&](int x, int y, wchar_t ch, WORD attr) {
        if (x < 0 || x >= totalCols || y < 0 || y >= totalRows) return;
        buffer[y * totalCols + x].Char.UnicodeChar = ch;
        buffer[y * totalCols + x].Attributes = attr;
    };
    
    auto setWide = [&](int x, int y, wchar_t ch, WORD attr) {
        setCell(x, y, ch, attr);
        if (x + 1 < totalCols) setCell(x + 1, y, L' ', attr);
    };
    
    // 绘制边界
    int leftBorderEnd = borderCols;
    int rightBorderStart = totalCols - borderCols;
    int topBorderEnd = kThickness;
    int bottomBorderStart = totalRows - kThickness;
    
    for (int y = 0; y < totalRows; ++y) {
        for (int x = 0; x < totalCols; ++x) {
            bool isBorder = (y < topBorderEnd) || (y >= bottomBorderStart) ||
                           (x < leftBorderEnd) || (x >= rightBorderStart);
            
            if (!isBorder) continue;
            
            if (fullWidth_) {
                // 只在偶数列绘制宽字符
                if (x % 2 == 0) {
                    setWide(x, y, L'□', 0x06);
                }
            } else {
                setCell(x, y, L'#', 0x06);
            }
        }
    }
    
    // 绘制食物
    int fx = leftBorderEnd + food.GetPosition().x * cellWidth;
    int fy = topBorderEnd + food.GetPosition().y;
    
    if (fx >= leftBorderEnd && fx < rightBorderStart - 1 &&
        fy >= topBorderEnd && fy < bottomBorderStart) {
        if (fullWidth_) setWide(fx, fy, L'★', 0x0C);
        else setCell(fx, fy, L'F', 0x0C);
    }
    
    // 绘制蛇
    const auto& body = snake.Body();
    for (size_t i = 0; i < body.size(); ++i) {
        const Point& p = body[i];
        
        // 防御性检查
        if (p.x < 0 || p.x >= stageWidth_ || p.y < 0 || p.y >= stageHeight_) continue;
        
        int sx = leftBorderEnd + p.x * cellWidth;
        int sy = topBorderEnd + p.y;
        
        // 确保不绘制到边界
        if (sx < leftBorderEnd || sx >= rightBorderStart - 1 ||
            sy < topBorderEnd || sy >= bottomBorderStart) continue;
        
        if (fullWidth_ && sx + 1 >= totalCols) continue;
        
        if (fullWidth_) {
            if (i == 0) setWide(sx, sy, L'●', 0x09);
            else setWide(sx, sy, L'ｏ', 0x0A);
        } else {
            if (i == 0) setCell(sx, sy, L'O', 0x09);
            else setCell(sx, sy, L'o', 0x0A);
        }
    }
    
    // 输出到屏幕 - 使用kCornerX, kCornerY
    COORD bufferSize = { (SHORT)totalCols, (SHORT)totalRows };
    COORD bufferCoord = { 0, 0 };
    SMALL_RECT writeRegion = {
        (SHORT)kCornerX,
        (SHORT)kCornerY,
        (SHORT)(kCornerX + totalCols - 1),
        (SHORT)(kCornerY + totalRows - 1)
    };
    
    WriteConsoleOutputW(consoleHandle_, buffer.data(), bufferSize, bufferCoord, &writeRegion);
}

// 暂时为空，测试边框
void Renderer::RenderInfo(int score)
{
    // 不绘制任何内容
}

void Renderer::DrawTextAt(int x, int y, const std::wstring& text)
{
    COORD pos;
    if (fullWidth_)
        pos.X = (SHORT)(kCornerX + 2 * x + kThickness * 2);
    else
        pos.X = (SHORT)(kCornerX + x + kThickness);
    pos.Y = (SHORT)(kCornerY + y + kThickness);
    
    DWORD written = 0;
    WriteConsoleOutputCharacterW(consoleHandle_, text.c_str(), (DWORD)text.size(), pos, &written);
    
    std::vector<WORD> attrs(text.size(), 0x0F);
    WriteConsoleOutputAttribute(consoleHandle_, attrs.data(), (DWORD)attrs.size(), pos, &written);
}