#pragma once

enum PowerUpType
{
    Life = 0,
    Points,
    DeathCatcher,
    ExtraBall,
    PlayerSize,
    BallSize,
    MirrorRim
};

struct PowerUp
{
    PowerUpType type;
};
