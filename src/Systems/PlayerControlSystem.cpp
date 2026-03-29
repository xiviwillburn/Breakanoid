#include "PlayerControlSystem.h"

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
        Rect.w >= _gameContext.screen.screenWidth)
        _gameContext.transforms.Get(_gameContext.player)->Rect.x = _gameContext.screen.screenWidth - _gameContext.
            transforms.Get(_gameContext.player)->Rect.w;
    if (_gameContext.transforms.Get(_gameContext.player)->Rect.x <= 0)
        _gameContext.transforms.Get(_gameContext.player)->Rect.x = 0;
}
