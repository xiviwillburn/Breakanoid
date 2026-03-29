#pragma once
#include <SDL3/SDL_keyboard.h>
#include "EventManager.h"

class InputManager
{
    const bool* _keyboard;
    EventManager& _eventManager;
public:
    explicit InputManager(EventManager& eventManager)
        : _keyboard(SDL_GetKeyboardState(nullptr)),
          _eventManager(eventManager), left(false), right(false)
    {
    }

    ~InputManager() = default;
    void HandleEvents();

    bool left;
    bool right;
    int lastDirection{0};
};
