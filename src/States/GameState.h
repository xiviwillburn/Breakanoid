#pragma once
#include <functional>
#include <queue>

#include "State.h"
#include "../Managers/EntityManger.h"
#include "../Managers/LevelManager.h"
#include "../Systems/Physics.h"
#include "../Systems/PlayerControlSystem.h"
#include "../Systems/RenderSystem.h"
#include "../Utils/Clock.h"

class GameState final : public State
{
public:
    explicit GameState(GameContext& gc/*,StateManager& sm*/);
    ~GameState() override = default;
    void Init() override;
    void Run() override;
    void Resume() override;
    void Exit() override;
    bool IsRunning() override;
    bool IsSoftState() override;

private:
    GameContext& _gameContext;
    ///StateManager& _stateMan;
    bool _isPaused{false};
    bool _isOver{false};
    bool _fromGameOver{false};
    bool _cheatsEnabled{false};
    std::queue<std::function<void()>> _unbinds;

    // systems...
    Physics _physics;
    PlayerControlSystem _playerControl;
    RenderSystem _render;
    LevelManager _levelManager;
    EntityManger _entityManger;
    Clock _clock;
};
