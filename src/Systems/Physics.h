#pragma once
#include "System.h"
#include <functional>

struct GameContext;

class Physics final : System
{
public:
    explicit Physics(GameContext& gc);

    ~Physics() override
    {
        _unsub();
    }

    Physics(const Physics&) = delete;
    Physics& operator=(const Physics&) = delete;
    Physics(Physics&&) = delete;
    Physics& operator=(Physics&&) = delete;
    void Update(float deltaTime) override;

private:
    bool _mirror{false};
    std::function<void()> _unsub;
};
