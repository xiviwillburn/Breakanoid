#include "MenuState.h"

#include "GameState.h"
#include "../Components/Brick.h"
#include "../Components/Transform.h"
#include "../Events/Input/KeyboardEvents.h"
#include "../GEngine/AudioEngine.h"
#include "../Managers/EventManager.h"
#include "../Managers/InputManager.h"
#include "../Managers/StateManager.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"

MenuState::MenuState(GameContext& gc) : _gameContext{gc}, _red(0), _green(0), _blue(0)
{
}

void MenuState::Init()
{
    _unbind = _gameContext.eventDispatcher.Subscribe<SpaceKey>([&](const SpaceKey& e)
    {
        _gameContext.audioEngine.PlayOne(SND_START_GAME);
        _unbind();
        _gameContext.stateManager.PushState<GameState>(_gameContext);
    });
}

void MenuState::Run()
{
    const double delta = static_cast<double>(SDL_GetTicks()) / 1000.0;
    _red = static_cast<float>(0.5 + 0.5 * SDL_sin(delta));
    _green = static_cast<float>(0.5 + 0.5 * SDL_sin(delta + SDL_PI_D * 2 / 3));
    _blue = static_cast<float>(0.5 + 0.5 * SDL_sin(delta + SDL_PI_D * 4 / 3));
    constexpr int hintLenght{21 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE};
    constexpr int titleLenght{10 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 6};
    _gameContext.gEngine.DrawText(static_cast<float>(_gameContext.screen.screenWidth - hintLenght) * 0.5f,
                                  2 * static_cast<float>(_gameContext.screen.screenHeight) / 3, "Press [SPACE] to play");
    _gameContext.gEngine.DrawTextFloat(static_cast<float>(_gameContext.screen.screenWidth - titleLenght) / 12,
                                       static_cast<float>(_gameContext.screen.screenHeight) / 24, "BREAKANOID", _red, _green, _blue, 6);
    _gameContext.gEngine.Render();
    _gameContext.inputManager.HandleEvents();
    _gameContext.eventDispatcher.Digest();
}

void MenuState::Resume()
{
    _unbind = _gameContext.eventDispatcher.Subscribe<SpaceKey>([&](const SpaceKey& e)
    {
        _unbind();
        _gameContext.stateManager.PushState<GameState>(_gameContext);
    });
}

void MenuState::Exit()
{
    _unbind();
}

bool MenuState::IsRunning()
{
    return true;
}

bool MenuState::IsSoftState()
{
    return false;
}
