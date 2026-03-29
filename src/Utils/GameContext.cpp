#include "GameContext.h"

void GameContext::Init(int maxEntities)
{
    rigidBodies.Init(maxEntities * 2);
    transforms.Init(maxEntities * 2);
    balls.Init(maxEntities);
    bricks.Init(maxEntities);
    powerups.Init(maxEntities);
}

void GameContext::ResetEntities()
{
    rigidBodies.Reset();
    transforms.Reset();
    balls.Reset();
    bricks.Reset();
    powerups.Reset();
}

void GameContext::ClearEntities()
{
    rigidBodies.Clear();
    transforms.Clear();
    balls.Clear();
    bricks.Clear();
    powerups.Clear();
}
