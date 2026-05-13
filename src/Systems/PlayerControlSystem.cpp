#include "PlayerControlSystem.h"
#include "../Components/Transform.h"
#include "../Utils/GameConfig.h"
#include "../Utils/Screen.h"

void PlayerControlSystem::Update(const float deltaTime)
{
    if (_left && _right)
    {
        _speed = _gameContext.gameConfig.playerSpeed * lastDirection;
    }
    else if (_left)
    {
        _speed = -_gameContext.gameConfig.playerSpeed;
    }
    else if (_right)
    {
        _speed = _gameContext.gameConfig.playerSpeed;
    }
    else
    {
        _speed = 0;
    }
    _gameContext.lastDir = static_cast<int>(_speed);
    _gameContext.transforms.Get(_gameContext.player)->Rect.x += _speed * deltaTime;

    if (_gameContext.transforms.Get(_gameContext.player)->Rect.x + _gameContext.transforms.Get(_gameContext.player)->
        Rect.w >= static_cast<float>(_gameContext.screen.screenWidth))
        _gameContext.transforms.Get(_gameContext.player)->Rect.x = static_cast<float>(_gameContext.screen.screenWidth) - _gameContext.
            transforms.Get(_gameContext.player)->Rect.w;
    if (_gameContext.transforms.Get(_gameContext.player)->Rect.x <= 0)
        _gameContext.transforms.Get(_gameContext.player)->Rect.x = 0;
}
