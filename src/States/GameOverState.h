#pragma once
#include <SDL3/SDL_rect.h>

#include "State.h"
#include "../Utils/Clock.h"
struct GameContext;

class GameOverState final : public State
{
public:
    explicit GameOverState(GameContext& gc, uint64_t highScore, bool win);
    ~GameOverState() override = default;
    void Init() override;
    void Run() override;
    void Resume() override;
    void Exit() override;
    bool IsRunning() override;
    bool IsSoftState() override;

private:
    void DrawWin();
    void DrawLose();
    void DrawPoints();

    GameContext& _gameContext;
    Clock _clock;
    float _curtainSpeed{200.f};
    SDL_FRect _curtain{};
    uint64_t _highScore;
    bool _win;
};
