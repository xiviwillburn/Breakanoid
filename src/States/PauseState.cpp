#include "PauseState.h"
#include "../Utils/GameContext.h"
#include "../Events/Input/KeyboardEvents.h"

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
    _gameContext.gEngine.DrawText((_gameContext.screen.screenWidth - charsInPoints) / 2,
                                  _gameContext.screen.screenHeight / 2, "PAUSED");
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
