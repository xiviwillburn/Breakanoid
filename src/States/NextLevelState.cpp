#include <SDL3/SDL_render.h>
#include "NextLevelState.h"

#include <format>

#include "../Events/LoadLevel.h"
#include "../Utils/GameContext.h"


NextLevelState::NextLevelState(GameContext& gc, int lvl): _gameContext{gc}, _lvl{++lvl}
// display array index in a non-programmer readable format
{
}

void NextLevelState::Init()
{
    _curtain.x = (_lvl > 1 ? _gameContext.screen.screenWidth : 0);
    _curtain.y = 0;
    _curtain.w = _gameContext.screen.screenWidth * 2;
    _curtain.h = _gameContext.screen.screenHeight;
}

void NextLevelState::Run()
{
    const float delta = _clock.GetDeltaTime();
    std::string lvlTxt{std::format("Level {}", _lvl)};
    int lvlTxtLngth{(int)lvlTxt.length()};
    _curtain.x -= delta * _curtainSpeed;
    _gameContext.gEngine.DrawFillRect(&_curtain, {20, 20, 20});
    int charsInPoints{lvlTxtLngth * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 2};
    float xStop = ((_curtain.x + _curtain.w / 8 - charsInPoints));
    if (xStop < (_gameContext.screen.screenWidth - charsInPoints) / 4)
    {
        if (xStop + _loadingOffset < (_gameContext.screen.screenWidth - charsInPoints) / 4)
        // add offset to trigger the event later
        {
            if (!_firedHalfwayEvent)
            {
                _firedHalfwayEvent = true;
                _gameContext.eventDispatcher.Trigger<LoadLevel>({});
            }
        }
        xStop = (_gameContext.screen.screenWidth - charsInPoints) / 4;
    }


    _gameContext.gEngine.DrawText(xStop, _gameContext.screen.screenHeight / 4, lvlTxt.c_str(), {255, 255, 255}, 2);

    _gameContext.gEngine.Render();
    _gameContext.gEngine.Delay();
    _done = _curtain.x <= -_gameContext.screen.screenWidth * 2;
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
