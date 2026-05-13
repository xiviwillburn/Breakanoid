#include "RenderSystem.h"

#include <format>

#include "../Components/Brick.h"
#include "../Components/PhysicsBody.h"
#include "../Components/PowerUp.h"
#include "../Components/Transform.h"
#include "../Utils/GameConfig.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"

void RenderSystem::Update(float deltaTime)
{
    for (const auto& e : _gameContext.rigidBodies.entities)
    {
        if (!(_gameContext.rigidBodies.Get(e)->flags & ISENABLED)) continue;
        if (_gameContext.transforms.Contains(e))
        {
            Color color{255, 255, 255, 255};
            if (_gameContext.player == e)
            {
                color = _gameContext.gameConfig.playerColor;
            }
            else if (_gameContext.balls.Contains(e))
            {
                color = _gameContext.gameConfig.ballColor;
            }
            else if (_gameContext.bricks.Contains(e))
            {
                color = _gameContext.bricks.Get(e)->color;
            }
            else if (_gameContext.powerups.Contains(e))
            {
                switch (_gameContext.powerups.Get(e)->type)
                {
                case Life:
                    color = {0, 255, 0};
                    break;
                case Points:
                    color = {255, 255, 0};
                    break;
                case DeathCatcher:
                    color = {0, 255, 255};
                    break;
                case ExtraBall:
                    color = {200, 200, 200};
                    break;
                case PlayerSize:
                    color = {255, 0, 0};
                    break;
                case BallSize:
                    color = {255, 0, 255};
                    break;
                case MirrorRim:
                    color = {0, 0, 255};
                    break;
                }
            }
            else
            {
                // bounds
                color = {32, 32, 32, 0};
            }

            _gameContext.gEngine.DrawFillRect(&_gameContext.transforms.Get(e)->Rect, color);
            _gameContext.gEngine.DrawRect(&_gameContext.transforms.Get(e)->Rect, _gameContext.gameConfig.brickOutline);
        }
    }
}

void RenderSystem::UpdateUi(UiData data)
{
    const std::string points{std::format("points {}", data.points)};
    float pointsLenght{static_cast<float>(points.length())};
    if (pointsLenght < 10) pointsLenght = 10;
    float charsInPoints{pointsLenght * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE};
    const std::string lives{std::format("lives {}", data.lives)};
    const Color color = data.lives > 1 ? Color{255, 255, 255} : Color{255, 63, 0};
    _gameContext.gEngine.DrawText(10, 5, lives.c_str(), color);
    _gameContext.gEngine.DrawText(static_cast<float>(_gameContext.screen.screenWidth) - charsInPoints - 10, 5, points.c_str());
    if (data.hint)
    {
        const float centered{static_cast<float>(_gameContext.screen.screenWidth - 31 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) * 0.5f};
        _gameContext.gEngine.DrawText(centered, 3 * static_cast<float>(_gameContext.screen.screenHeight) * 0.25f,
            "Press [SPACE] to launch a ball!");
    }
    if (data.cheats)
    {
        DrawCheatHint();
    }
}

void RenderSystem::DrawCheatHint()
{
    const float pos{(static_cast<float>(_gameContext.screen.screenWidth) * 0.5f - 15 * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) * 0.5f};
    _gameContext.gEngine.DrawText((pos), 5, "CHEATS ENABLED!");
}
