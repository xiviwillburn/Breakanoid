#pragma once
#include "System.h"
#include "../Utils/GameContext.h"
#include "../Managers/InputManager.h"



class PlayerControlSystem final : public System
{
public:
    explicit PlayerControlSystem(GameContext& gc)
        : System(gc), lastDirection(0), _left(gc.inputManager.left), _right(gc.inputManager.right), _speed(0)
    {
    }

    ~PlayerControlSystem() override = default;
    PlayerControlSystem(const PlayerControlSystem&) = delete;
    PlayerControlSystem& operator=(const PlayerControlSystem&) = delete;
    PlayerControlSystem(PlayerControlSystem&&) = delete;
    PlayerControlSystem& operator=(PlayerControlSystem&&) = delete;

    void Update(float deltaTime) override;
    int lastDirection;

private:
    bool &_left, &_right;
    float _speed;
};
