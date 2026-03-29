#pragma once
#include <functional>

#include "State.h"

struct GameContext;

class MenuState final : public State
{
public:
    explicit MenuState(GameContext& gc);
    ~MenuState() override = default;
    void Init() override;
    void Run() override;
    void Resume() override;
    void Exit() override;
    bool IsRunning() override;
    bool IsSoftState() override;

private:
    GameContext& _gameContext;
    std::function<void()> _unbind;
    float _red, _green, _blue;
};
