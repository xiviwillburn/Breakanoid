#pragma once
#include <functional>

#include "State.h"

struct GameContext;

class PauseState final : public State
{
public:
    explicit PauseState(GameContext& gc);
    ~PauseState() override = default;
    void Init() override;
    void Run() override;
    void Resume() override;
    void Exit() override;
    bool IsRunning() override;
    bool IsSoftState() override;

private:
    GameContext& _gameContext;
    bool _isRunning{true};
    std::function<void()> _unbind;
};
