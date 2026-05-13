#include "PauseState.h"

#include <SDL3/SDL_render.h>

#include "../Events/Input/KeyboardEvents.h"
#include "../GEngine/GEngine.h"
#include "../Managers/EventManager.h"
#include "../Managers/InputManager.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"

PauseState::PauseState(GameContext& gc) : _gameContext{gc}
{
}

void PauseState::Init()
{
    _unbind = _gameContext.eventDispatcher.Subscribe<PKey>([&](const PKey&)
    {
        _isRunning = false;
    });
}

void PauseState::Run()
{
    constexpr int charsInPoints{6 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE};
    _gameContext.gEngine.DrawText(static_cast<float>(_gameContext.screen.screenWidth - charsInPoints) * 0.5f,
                                  static_cast<float>(_gameContext.screen.screenHeight) * 0.5f, "PAUSED");
    _gameContext.gEngine.Render();
    _gameContext.inputManager.HandleEvents();
    _gameContext.eventDispatcher.Digest();
}

void PauseState::Resume()
{
}

void PauseState::Exit()
{
    _unbind();
}

bool PauseState::IsRunning()
{
    return _isRunning;
}

bool PauseState::IsSoftState()
{
    return true;
}
