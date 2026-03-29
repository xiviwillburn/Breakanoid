#pragma once
#include <SDL3/SDL_timer.h>

class Clock
{
    Uint64 _prevFrame{1};
    Uint64 _thisFrame{1};
    bool init{false};

public:
    float GetDeltaTime();
};
