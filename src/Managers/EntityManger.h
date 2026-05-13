#pragma once
#include "../TypeAlias.h"

struct GameContext;

class EntityManger
{
public:
    explicit EntityManger(GameContext& gameContext)
        : _gameContext(gameContext)
    {
    }

    Entity CreateBrick();
    Entity CreateBall();
    Entity CreatePlayer();
    Entity CreatePowerUp();
    void CreateBounds();

private:
    uint64_t _nextId{0};
    uint64_t GetNextId() { return ++_nextId; }
    GameContext& _gameContext;
};
