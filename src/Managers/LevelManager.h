#pragma once
#include "EntityManger.h"
#include "../Components/PowerUp.h"

struct GameContext;
struct SDL_FRect;

class LevelManager
{
    GameContext& _gameContext;
    EntityManger& _entityManger;
public:
    explicit LevelManager(GameContext& gameContext, EntityManger& entityManger)
        : _gameContext(gameContext), _entityManger(entityManger)
    {
    }

    void GenerateLevel(int lvl);
    void Update(float deltaTime);
    void ApplyPowerUp(PowerUpType type);
    void CreatePowerUp(const SDL_FRect& pos);

    int lives{3};
    int balls{0};
    int bricks{0};
    uint64_t points{0};
    int currentLevel{0};
    Entity deathCatcher{0};
    Entity mirrorReaper{0};

private:
    void QuickBuild();
    void CustomBuild(int lvl);
    void InitBrick(uint8_t type, float x, float y, float w, float h);

    void SpawnDeathCatcher();
    void SpawnExtraBall();

    float _mirrorTimer{0};
};
