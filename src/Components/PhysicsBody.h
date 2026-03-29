#pragma once
#include <cstdint>
#include "../Utils/Vector2.h"

enum PhysicsBodyFlags : uint8_t
{
    NONE = 0,
    RECTANGLE = 1 << 0,
    CIRCLE = 1 << 1,
    STATIC = 1 << 2,
    DYNAMIC = 1 << 3,
    ISENABLED = 1 << 4,
    POWERUP = 1 << 5
};

struct PhysicsBody
{
    // Entity owner;
    Vector2 velocity{};
    uint8_t flags{ISENABLED};
    uint8_t collisionMatrix{NONE};

    // PhysicsBody(Entity id) : owner{id}
    // {
    // };
    // friend bool operator==(const PhysicsBody& lhs, const PhysicsBody& rhs) { return lhs.owner == rhs.owner; }
};
