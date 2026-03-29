#include "EntityManger.h"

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
    _gameContext.rigidBodies.Get(ball)->velocity.x = _gameContext.gameConfig.ballSpeed.x;
    _gameContext.rigidBodies.Get(ball)->velocity.y = _gameContext.gameConfig.ballSpeed.y;
    _gameContext.rigidBodies.Get(ball)->flags = CIRCLE | ISENABLED;
    _gameContext.transforms.Add(ball, {});
    _gameContext.transforms.Get(ball)->Rect.w = _gameContext.gameConfig.ballSize;
    _gameContext.transforms.Get(ball)->Rect.h = _gameContext.gameConfig.ballSize;
    _gameContext.balls.Add(ball, {});
    return ball;
}

Entity EntityManger::CreatePlayer()
{
    SDL_FRect rect{
        (float)_gameContext.screen.screenWidth / 2 - _gameContext.gameConfig.playerSize.x / 2,
        (float)_gameContext.screen.screenHeight - 30,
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
    _gameContext.transforms.Add(bound, {0, 0, (float)_gameContext.screen.screenWidth, (float)_gameContext.screen.paddingTop});
}
