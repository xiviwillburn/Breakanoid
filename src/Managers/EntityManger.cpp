#include "EntityManger.h"

#include "../Components/Ball.h"
#include "../Components/Brick.h"
#include "../Components/PhysicsBody.h"
#include "../Components/PowerUp.h"
#include "../Components/Transform.h"
#include "../Managers/EventManager.h"
#include "../Utils/GameConfig.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"

Entity EntityManger::CreateBrick()
{
    const Entity brick{GetNextId()};
    //_gameContext.entities.push_back(brick);
    _gameContext.rigidBodies.Add(brick, {});
    _gameContext.rigidBodies.Get(brick)->flags = RECTANGLE | ISENABLED;
    _gameContext.transforms.Add(brick, {});
    _gameContext.bricks.Add(brick, {1, 0, _gameContext.gameConfig.brickColorA});
    _gameContext.bricks.Get(brick)->hp = 1;
    return brick;
}

Entity EntityManger::CreateBall()
{
    const Entity ball{GetNextId()};
    //_gameContext.entities.push_back(ball);
    _gameContext.rigidBodies.Add(ball, {});
    const auto ballRb{_gameContext.rigidBodies.Get(ball)};
    ballRb->velocity.x = _gameContext.gameConfig.ballSpeed.x;
    ballRb->velocity.y = _gameContext.gameConfig.ballSpeed.y;
    ballRb->flags = CIRCLE | ISENABLED;
    _gameContext.transforms.Add(ball, {});
    _gameContext.transforms.Get(ball)->Rect.w = _gameContext.gameConfig.ballSize;
    _gameContext.transforms.Get(ball)->Rect.h = _gameContext.gameConfig.ballSize;
    _gameContext.balls.Add(ball, {});
    return ball;
}

Entity EntityManger::CreatePlayer()
{
    SDL_FRect rect{
        static_cast<float>(_gameContext.screen.screenWidth) / 2 - _gameContext.gameConfig.playerSize.x / 2,
        static_cast<float>(_gameContext.screen.screenHeight) - 30,
        _gameContext.gameConfig.playerSize.x,
        _gameContext.gameConfig.playerSize.y
    };
    Entity player{GetNextId()};
    //_gameContext.entities.push_back(player);
    _gameContext.transforms.Add(player, {rect});
    _gameContext.rigidBodies.Add(player, {});
    _gameContext.rigidBodies.Get(player)->flags = RECTANGLE | ISENABLED;
    return player;
}

Entity EntityManger::CreatePowerUp()
{
    const Entity powerUp{GetNextId()};
    _gameContext.powerups.Add(powerUp, {});
    _gameContext.transforms.Add(powerUp, {
                                    {
                                        0, 0, _gameContext.gameConfig.playerSize.x / 2,
                                        _gameContext.gameConfig.playerSize.y / 1.5f
                                    }
                                });
    _gameContext.rigidBodies.Add(powerUp, {});
    _gameContext.rigidBodies.Get(powerUp)->flags = CIRCLE | ISENABLED | POWERUP;
    return powerUp;
}

void EntityManger::CreateBounds()
{
    const Entity bound{GetNextId()};
    //_gameContext.entities.push_back(bound);
    _gameContext.rigidBodies.Add(bound, {});
    _gameContext.rigidBodies.Get(bound)->flags = RECTANGLE | ISENABLED;
    _gameContext.transforms.Add(bound, {0, 0, static_cast<float>(_gameContext.screen.screenWidth), static_cast<float>(_gameContext.screen.paddingTop)});
}
