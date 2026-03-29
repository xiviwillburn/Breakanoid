#include "InputManager.h"
#include "../Events/Input/KeyboardEvents.h"
#include <SDL3/SDL_events.h>

#include "../Events/Quit.h"

void InputManager::HandleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            _eventManager.Trigger<Quit>({});
        }
        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
        {
            if (event.key.key == SDLK_SPACE)
            {
                _eventManager.Trigger<SpaceKey>({});
            }
            if (event.key.key == SDLK_A || event.key.scancode == SDL_SCANCODE_LEFT)
            {
                _eventManager.Trigger<AKey>({});
                lastDirection = -1;
            }
            if (event.key.key == SDLK_D || event.key.scancode == SDL_SCANCODE_RIGHT)
            {
                _eventManager.Trigger<DKey>({});
                lastDirection = 1;
            }
            if (event.key.key == SDLK_ESCAPE)
            {
                _eventManager.Trigger<EscKey>({});
            }
            if (event.key.key == SDLK_P)
            {
                _eventManager.Trigger<PKey>({});
            }
            if (event.key.key == SDLK_F9)
            {
                _eventManager.Trigger<F9Key>({});
            }
            if (event.key.key == SDLK_1)
            {
                _eventManager.Trigger<Key1>({});
            }
            if (event.key.key == SDLK_2)
            {
                _eventManager.Trigger<Key2>({});
            }
            if (event.key.key == SDLK_3)
            {
                _eventManager.Trigger<Key3>({});
            }
            if (event.key.key == SDLK_4)
            {
                _eventManager.Trigger<Key4>({});
            }
            if (event.key.key == SDLK_5)
            {
                _eventManager.Trigger<Key5>({});
            }
        }
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            _eventManager.Trigger<M1Click>({event.button.x, event.button.y});
        }
        left = _keyboard[SDL_SCANCODE_A] || _keyboard[SDL_SCANCODE_LEFT];
        right = _keyboard[SDL_SCANCODE_D] || _keyboard[SDL_SCANCODE_RIGHT];
    }
}
