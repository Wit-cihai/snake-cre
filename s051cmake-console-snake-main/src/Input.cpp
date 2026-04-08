#include "Input.h"
#include <conio.h>

void InputSystem::Poll(SnakeDirection& currentDirection,
                       bool& saveRequested,
                       bool& loadRequested,
                       bool& pauseRequested,
                       bool& quitRequested,
                       bool& toggleFullWidth)
{
    saveRequested = false;
    loadRequested = false;
    pauseRequested = false;
    quitRequested = false;
    toggleFullWidth = false;

    if (!_kbhit())
        return;

    int key = _getch();
    if (key == 224)
    {
        int arrow = _getch();
        switch (arrow)
        {
        case 72:
            if (currentDirection != SnakeDirection::Down)
                currentDirection = SnakeDirection::Up;
            break;
        case 80:
            if (currentDirection != SnakeDirection::Up)
                currentDirection = SnakeDirection::Down;
            break;
        case 75:
            if (currentDirection != SnakeDirection::Right)
                currentDirection = SnakeDirection::Left;
            break;
        case 77:
            if (currentDirection != SnakeDirection::Left)
                currentDirection = SnakeDirection::Right;
            break;
        default:
            break;
        }
        return;
    }

    switch (key)
    {
    case 'a':
    case 'A':
        if (currentDirection != SnakeDirection::Right)
            currentDirection = SnakeDirection::Left;
        break;
    case 'd':
    case 'D':
        if (currentDirection != SnakeDirection::Left)
            currentDirection = SnakeDirection::Right;
        break;
    case 'w':
    case 'W':
        if (currentDirection != SnakeDirection::Down)
            currentDirection = SnakeDirection::Up;
        break;
    case 's':
    case 'S':
        if (currentDirection != SnakeDirection::Up)
            currentDirection = SnakeDirection::Down;
        break;
    case 'z':
    case 'Z':
        saveRequested = true;
        break;
    case 'c':
    case 'C':
        loadRequested = true;
        break;
    case ' ':
        pauseRequested = true;
        break;
    case 'x':
    case 'X':
        quitRequested = true;
        break;
    case 13:
        toggleFullWidth = true;
        break;
    default:
        break;
    }
}
