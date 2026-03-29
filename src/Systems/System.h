#pragma once
#include "../Utils/GameContext.h"

class System
{
public:
    explicit System(GameContext& gc) : _gameContext(gc)
    {
    }

    virtual ~System() = default;
    System(const System&) = delete;
    System& operator=(const System&) = delete;
    System(System&&) = delete;
    System& operator=(System&&) = delete;
    virtual void Update(float deltaTime) = 0;
protected:
    GameContext& _gameContext;
};
