#include "MenuState.h"

#include "GameState.h"
#include "../Events/Input/KeyboardEvents.h"
#include "../Utils/GameContext.h"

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
    const double delta = (double)SDL_GetTicks() / 1000.0;
    _red = (float)(0.5 + 0.5 * SDL_sin(delta));
    _green = (float)(0.5 + 0.5 * SDL_sin(delta + SDL_PI_D * 2 / 3));
    _blue = (float)(0.5 + 0.5 * SDL_sin(delta + SDL_PI_D * 4 / 3));
    constexpr int hintLenght{21 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE};
    constexpr int titleLenght{10 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 6};
    _gameContext.gEngine.DrawText((_gameContext.screen.screenWidth - hintLenght) / 2,
                                  2 * _gameContext.screen.screenHeight / 3, "Press [SPACE] to play");
    _gameContext.gEngine.DrawTextFloat((_gameContext.screen.screenWidth - titleLenght) / 12,
                                       _gameContext.screen.screenHeight / 24, "BREAKANOID", _red, _green, _blue, 6);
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
