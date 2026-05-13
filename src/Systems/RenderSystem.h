#pragma once
#include <cstdint>

#include "System.h"

struct UiData
{
    int lives;
    uint64_t points;
    bool hint;
    bool cheats;
};

class RenderSystem final : System
{
public:
    explicit RenderSystem(GameContext& gc)
        : System(gc)
    {
    }

    void Update(float deltaTime = 0) override;
    void UpdateUi(UiData data);
    void DrawCheatHint();
};
