#pragma once
#include "GameConfig.h"
#include "../Components/Ball.h"
#include "../Components/Brick.h"
#include "../Components/PhysicsBody.h"
#include "../Components/PowerUp.h"
#include "../Components/Transform.h"
#include "../GEngine/AudioEngine.h"
#include "../Levels/Level.h"
#include "../Managers/EventManager.h"
#include "../Managers/InputManager.h"
#include "../Managers/StateManager.h"
#include "../Utils/Vault.h"

struct GameContext
{
    Vault<PhysicsBody> rigidBodies;
    Vault<Transform> transforms;
    Vault<Ball> balls;
    Vault<Brick> bricks;
    Vault<PowerUp> powerups;

    EventManager& eventDispatcher;
    GEngine& gEngine;
    InputManager& inputManager;
    Screen& screen;
    StateManager& stateManager;
    GameConfig& gameConfig;
    AudioEngine& audioEngine;

    GameContext(GEngine& ge, EventManager& em, InputManager& im, Screen& s, StateManager& sm, GameConfig& gc,
                AudioEngine& ae) :
        eventDispatcher(em),
        gEngine(ge),
        inputManager(im),
        screen(s),
        stateManager(sm),
        gameConfig(gc),
        audioEngine(ae)
    {
    }

    void Init(int maxEntities = 100);
    void ResetEntities();
    void ClearEntities();

    Entity player{};
    int lastDir{0};
    std::vector<Level> levels{};
};

enum BRICKTYPE
{
    BRICK_ACTIVE = 1 << 0,
    BRICK_HARD = 1 << 1,
    BRICK_POWER_UP = 1 << 2
};
