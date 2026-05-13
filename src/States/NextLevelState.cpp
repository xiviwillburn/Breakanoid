#include "NextLevelState.h"

#include <format>
#include <SDL3/SDL_render.h>

#include "../Events/LoadLevel.h"
#include "../GEngine/GEngine.h"
#include "../Managers/EventManager.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"


NextLevelState::NextLevelState(GameContext& gc, int lvl): _gameContext{gc}, _lvl{++lvl}
// display array index in a non-programmer readable format
{
}

void NextLevelState::Init()
{
    _curtain.x = static_cast<float>(_lvl > 1 ? _gameContext.screen.screenWidth : 0);
    _curtain.y = 0;
    _curtain.w = static_cast<float>(_gameContext.screen.screenWidth) * 2;
    _curtain.h = static_cast<float>(_gameContext.screen.screenHeight);
}

void NextLevelState::Run()
{
    const float delta = _clock.GetDeltaTime();
    const std::string lvlTxt{std::format("Level {}", _lvl)};
    int lvlTxtLngth{static_cast<int>(lvlTxt.length())};
    _curtain.x -= delta * _curtainSpeed;
    _gameContext.gEngine.DrawFillRect(&_curtain, {20, 20, 20});
    const int charsInPoints{lvlTxtLngth * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 2};
    float xStop = _curtain.x + _curtain.w / 8 - static_cast<float>(charsInPoints);
    if (xStop < static_cast<float>(_gameContext.screen.screenWidth - charsInPoints) * 0.25f)
    {
        if (xStop + _loadingOffset < static_cast<float>(_gameContext.screen.screenWidth - charsInPoints) * 0.25f)
        // add offset to trigger the event later
        {
            if (!_firedHalfwayEvent)
            {
                _firedHalfwayEvent = true;
                _gameContext.eventDispatcher.Trigger<LoadLevel>({});
            }
        }
        xStop = static_cast<float>(_gameContext.screen.screenWidth - charsInPoints) * 0.25f;
    }


    _gameContext.gEngine.DrawText(xStop, static_cast<float>(_gameContext.screen.screenHeight) * 0.25f, lvlTxt.c_str(), {255, 255, 255}, 2);

    _gameContext.gEngine.Render();
    _gameContext.gEngine.Delay();
    _done = _curtain.x <= static_cast<float>(_gameContext.screen.screenWidth) * -2;
    _gameContext.eventDispatcher.Digest();
}

void NextLevelState::Resume()
{
}

void NextLevelState::Exit()
{
}

bool NextLevelState::IsRunning()
{
    return !_done;
}

bool NextLevelState::IsSoftState()
{
    return true;
}
