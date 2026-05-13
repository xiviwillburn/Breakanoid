#include "Clock.h"

float Clock::GetDeltaTime()
{
    if (!init)
    {
        _prevFrame = SDL_GetTicks();
        _thisFrame = SDL_GetTicks();
        init = true;
    }
    _prevFrame = _thisFrame;
    _thisFrame = SDL_GetTicks();
    return static_cast<float>(_thisFrame - _prevFrame) / 1000.f;
}
