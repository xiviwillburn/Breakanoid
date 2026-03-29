#include "GameOverState.h"

#include <format>

#include "../Utils/GameContext.h"

GameOverState::GameOverState(GameContext& gc, const uint64_t highScore, bool win): _gameContext{gc},
    _highScore(highScore), _win(win)
{
}

void GameOverState::Init()
{
    _curtain.x = 0;
    _curtain.y = -_gameContext.screen.screenHeight * 2;
    _curtain.w = _gameContext.screen.screenWidth;
    _curtain.h = _gameContext.screen.screenHeight * 2;
}

void GameOverState::Run()
{
    const float delta = _clock.GetDeltaTime();
    _curtain.y += delta * _curtainSpeed;
    _gameContext.gEngine.DrawFillRect(&_curtain, {20, 20, 20});
    if (_win)
    {
        DrawWin();
    }
    else
    {
        DrawLose();
    }
    DrawPoints();
    _gameContext.gEngine.Render();
    _gameContext.gEngine.Delay();
}

void GameOverState::Resume()
{
}

void GameOverState::Exit()
{
}

bool GameOverState::IsRunning()
{
    return _curtain.y + _gameContext.screen.screenHeight < _gameContext.screen.screenHeight;
}

bool GameOverState::IsSoftState()
{
    return true;
}

void GameOverState::DrawWin()
{
    constexpr int charsInPoints{9 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 3};
    _gameContext.gEngine.DrawText((_gameContext.screen.screenWidth - charsInPoints) / 6,
                                  _gameContext.screen.screenHeight / 6, "VICTORY!!", {255, 255, 255}, 3);
}

void GameOverState::DrawLose()
{
    constexpr int charsInPoints{9 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 3};
    _gameContext.gEngine.DrawText((_gameContext.screen.screenWidth - charsInPoints) / 6,
                                  _gameContext.screen.screenHeight / 6, "GAME OVER", {255, 255, 255}, 3);
}

void GameOverState::DrawPoints()
{
    const std::string lives{std::format("POINTS: {}", _highScore)};
    const int charsInPoints{(int)lives.length() * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * 2};
    _gameContext.gEngine.DrawText((_gameContext.screen.screenWidth - charsInPoints) / 4,
                                  3 * _gameContext.screen.screenHeight / 8, lives.c_str(), {255, 255, 0}, 2);
}
