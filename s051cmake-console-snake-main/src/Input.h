#pragma once

#include "Snake.h"

class InputSystem
{
public:
    void Poll(SnakeDirection& currentDirection,
              bool& saveRequested,
              bool& loadRequested,
              bool& pauseRequested,
              bool& quitRequested,
              bool& toggleFullWidth);
};
