#include "LevelManager.h"
#include "../Components/Brick.h"
#include "../Components/PhysicsBody.h"
#include "../Components/PowerUp.h"
#include "../Components/Transform.h"
#include "../Events/MirrorToggle.h"
#include "../GEngine/AudioEngine.h"
#include "../Levels/Level.h"
#include "../Managers/EventManager.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"
#include "../Utils/Vault.h"

void LevelManager::GenerateLevel(int lvl)
{
    balls = 0;
    bricks = 0;
    if (_gameContext.levels.empty() || lvl >= _gameContext.levels.size())
    {
        QuickBuild();
    }
    else
    {
        CustomBuild(lvl);
    }
}

void LevelManager::Update(const float deltaTime)
{
    if (mirrorReaper > 0)
    {
        if ((_mirrorTimer -= deltaTime) >= 0)
        {
            _gameContext.transforms.Get(mirrorReaper)->Rect.w = _gameContext.transforms.Get(_gameContext.player)->Rect.
                                                                             w;
            _gameContext.transforms.Get(mirrorReaper)->Rect.x = _gameContext.screen.screenWidth - _gameContext.
                transforms.Get(_gameContext.player)->Rect.x - _gameContext.transforms.Get(_gameContext.player)->Rect.w;
        }
        else
        {
            _gameContext.eventDispatcher.Trigger<MirrorToggle>({false});
            _gameContext.powerups.Remove(mirrorReaper);
            _gameContext.transforms.Remove(mirrorReaper);
            _gameContext.rigidBodies.Remove(mirrorReaper);
            mirrorReaper = 0;
        }
    }
}

void LevelManager::ApplyPowerUp(PowerUpType type)
{
    switch (type)
    {
    case Life:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        ++lives;
        break;
    case Points:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        points += 3000;
        break;
    case DeathCatcher:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        SpawnDeathCatcher();
        break;
    case ExtraBall:
        _gameContext.audioEngine.PlayOne(SND_BALL_SPAWN);
        SpawnExtraBall();
        break;
    case PlayerSize:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        _gameContext.transforms.Get(_gameContext.player)->Rect.w += 10;
        break;
    case BallSize:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        for (const auto entity : _gameContext.balls.entities)
        {
            _gameContext.transforms.Get(entity)->Rect.w += 2;
            _gameContext.transforms.Get(entity)->Rect.h += 2;
        }
        break;
    case MirrorRim:
        _gameContext.audioEngine.PlayOne(SND_POWER_UP_GET);
        _mirrorTimer = 5;
        if (mirrorReaper > 0) return;
        mirrorReaper = _entityManger.CreatePlayer();
        _gameContext.powerups.Add(mirrorReaper, {MirrorRim});
        _gameContext.eventDispatcher.Trigger(MirrorToggle{true});
        break;
    }
}

void LevelManager::CreatePowerUp(const SDL_FRect& pos)
{
    const Entity pw = _entityManger.CreatePowerUp();
    _gameContext.rigidBodies.Get(pw)->velocity = {0, 150};
    _gameContext.transforms.Get(pw)->Rect.x = pos.x + pos.w / 2 - _gameContext.transforms.Get(pw)->Rect.w;
    _gameContext.transforms.Get(pw)->Rect.y = pos.y + pos.h + _gameContext.transforms.Get(pw)->Rect.h;
    _gameContext.powerups.Get(pw)->type = static_cast<PowerUpType>(SDL_GetTicks() % 7);
}

// _gameContext.levels is empty
void LevelManager::QuickBuild()
{
    constexpr int cols{20};
    const float brickWidth{static_cast<float>(_gameContext.screen.screenWidth) / static_cast<float>(cols)};
    constexpr float brickHeight{20};
    float xCursor{0};
    float yCursor{0};
    for (int i{0}; i < 300; ++i)
    {
        xCursor = brickWidth * (i % cols);
        yCursor = brickHeight * (i / cols);
        InitBrick(1, xCursor, yCursor, brickWidth, brickHeight);
        bricks++;
    }
    _entityManger.CreateBounds();
}

void LevelManager::CustomBuild(int lvl)
{
    // r: place brick
    // g: has 2 hp
    // b: has power up
    constexpr int cols{20};
    float topPadding{static_cast<float>(_gameContext.screen.paddingTop)};
    const float brickWidth{static_cast<float>(_gameContext.screen.screenWidth) / static_cast<float>(cols)};
    constexpr float brickHeight{20};
    float xCursor{0};
    float yCursor{0};
    for (int i{0}; i < 300; ++i)
    {
        xCursor = brickWidth * (i % cols);
        yCursor = brickHeight * (i / cols);
        // r == 1: place brick
        // g == 2: has 2 hp
        // b == 3: has power up
        if (_gameContext.levels[currentLevel].bricks[i] < 1) continue;
        _gameContext.levels[currentLevel].bricks[i] |= (i % 13 == 0 ? BRICK_POWER_UP : 0);
        InitBrick(_gameContext.levels[currentLevel].bricks[i], xCursor, yCursor, brickWidth, brickHeight);
        bricks++;
    }
    _entityManger.CreateBounds();
}

void LevelManager::InitBrick(uint8_t type, float x, float y, float w, float h)
{
    const Entity brickE = _entityManger.CreateBrick();
    const auto brick{ _gameContext.bricks.Get(brickE) };
    brick->color.r += 2 * y;
    brick->color.g += 2 * y;
    brick->color.b += 2 * y;
    brick->hp = (type & BRICK_HARD) > 0 ? 2 : 1;
    brick->surprise = (type & BRICK_POWER_UP) > 0 ? 1 : 0;
    const auto brickT{ _gameContext.transforms.Get(brickE) };
    brickT->Rect.x = x;
    brickT->Rect.y = y + _gameContext.screen.paddingTop;
    brickT->Rect.w = w;
    brickT->Rect.h = h;
}

void LevelManager::SpawnDeathCatcher()
{
    if (deathCatcher > 0)
    {
        if (!_gameContext.bricks.Contains(deathCatcher))
        {
            return;
        }
        _gameContext.bricks.Get(deathCatcher)->hp = 3;
        _gameContext.bricks.Get(deathCatcher)->color = {0, 255, 255};
    }
    else
    {
        deathCatcher = _entityManger.CreateBrick();
        const auto dc{_gameContext.transforms.Get(deathCatcher)};
        dc->Rect.h = 10;
        dc->Rect.w = (_gameContext.screen.screenWidth);
        dc->Rect.x = 0;
        dc->Rect.y = (_gameContext.screen.screenHeight) - 15;
        _gameContext.bricks.Get(deathCatcher)->hp = 3;
        _gameContext.bricks.Get(deathCatcher)->color = {0, 255, 255};
    }
}

void LevelManager::SpawnExtraBall()
{
    const Entity ball = _entityManger.CreateBall();
    _gameContext.transforms.Get(ball)->Rect.x = _gameContext.transforms.Get(_gameContext.player)->Rect.x + _gameContext.
        transforms.Get(_gameContext.player)->Rect.w *0.5f;
    _gameContext.transforms.Get(ball)->Rect.y = _gameContext.transforms.Get(_gameContext.player)->Rect.y;
    balls++;
}
