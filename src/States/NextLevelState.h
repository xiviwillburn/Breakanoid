#pragma once
#include <SDL3/SDL_rect.h>
#include "../Utils/Clock.h"
#include "State.h"

struct GameContext;

class NextLevelState final : public State
{
public:
    NextLevelState(GameContext& gc, int lvl);
    ~NextLevelState() override = default;
    void Init() override;
    void Run() override;
    void Resume() override;
    void Exit() override;
    bool IsRunning() override;
    bool IsSoftState() override;
private:
    GameContext& _gameContext;
    int _lvl{0};
    float _curtainSpeed{550.f};
    SDL_FRect _curtain{};
    Clock _clock;
    bool _done{false};
    bool _firedHalfwayEvent{false};
    float _loadingOffset{100};
};
