#include "Physics.h"

#include <SDL3/SDL_rect.h>
#include "../Events/BallOut.h"
#include "../Events/CollisionEvent.h"
#include "../Events/MirrorToggle.h"
#include "../Events/PowerUpPick.h"
#include "../GEngine/AudioEngine.h"
#include "../Managers/EventManager.h"
#include "../Utils/GameConfig.h"
#include "../Utils/GameContext.h"
#include "../Utils/Screen.h"


Physics::Physics(GameContext& gc): System(gc)
{
    _unsub = gc.eventDispatcher.Subscribe<MirrorToggle>([&](const MirrorToggle& e)
    {
        _mirror = e.enable;
    });
}

void Physics::Update(float deltaTime)
{
    const SDL_FRect bounds{0, 0, static_cast<float>(_gameContext.screen.screenWidth), static_cast<float>(_gameContext.screen.screenHeight)};

    const auto& entities{_gameContext.rigidBodies.entities};
    auto& transforms{_gameContext.transforms};
    auto& rigidBodies{_gameContext.rigidBodies};
    const float baseSpeed{_gameContext.gameConfig.ballSpeed.x};
    const float maxSpeed{_gameContext.gameConfig.ballMaxSpeed.x};

    for (int i{0}; i < entities.size(); ++i)
    {
        const Entity& entity{entities[i]};
        const auto& rigidBody{rigidBodies.Get(entity)};
        if (rigidBody->flags & RECTANGLE) continue; // bricks are not aerodynamic
        auto& rect{transforms.Get(entity)->Rect};

        rect.x += rigidBody->velocity.x * deltaTime;
        rect.y += rigidBody->velocity.y * deltaTime;

        //check screen boundaries
        if (rect.x + rect.w >= bounds.w)
        {
            if (_mirror)
            {
                rect.x = 0;
            }
            else
            {
                rect.x = bounds.w - rect.w;
                rigidBody->velocity.x *= -1;
            }
        }
        else if (rect.x <= 0)
        {
            if (_mirror)
            {
                rect.x = bounds.w - rect.w;
            }
            else
            {
                rect.x = 0;
                rigidBody->velocity.x *= -1;
            }
        }
        if (rect.y + rect.h >= bounds.h)
        {
            rect.y = bounds.h - rect.h;
            rigidBody->velocity.y *= -1;
            _gameContext.eventDispatcher.Trigger<BallOut>({entity});
            // kill BALL
        }
        else if (rect.y <= 0)
        {
            rect.y = 0;
            rigidBody->velocity.y *= -1;
        }


        for (int j{0}; j < entities.size(); ++j)
        {
            const Entity& other{entities[j]};
            if (entity == other) continue;

            const auto& otherRigidBody{rigidBodies.Get(other)};
            if (!(otherRigidBody->flags & ISENABLED)) continue;
            if ((otherRigidBody->flags & CIRCLE) && (rigidBody->flags & POWERUP)) continue;
            // power ups only interact with the player

            auto& otherRect{transforms.Get(other)->Rect};

            bool xCollision{rect.x <= otherRect.x + otherRect.w && rect.x + rect.w >= otherRect.x};
            bool yCollision{rect.y <= otherRect.y + otherRect.h && rect.y + rect.h >= otherRect.y};

            if (xCollision && yCollision)
            {
                if (other == _gameContext.player)
                {
                    if (rigidBody->flags & POWERUP)
                    {
                        // rigidBody is a Power up
                        auto evt = PowerUpPick{entity};
                        rigidBody->flags ^= ISENABLED;
                        _gameContext.eventDispatcher.Trigger(evt);
                        continue;
                    }

                    // terminal velocity
                    if (rigidBody->velocity.x > maxSpeed)
                        rigidBody->velocity.x = baseSpeed;
                    if (rigidBody->velocity.y > maxSpeed)
                        rigidBody->velocity.y = baseSpeed;
                    rigidBody->velocity.y = -abs(rigidBody->velocity.y);

                    float maxBoardLeft{otherRect.x + (otherRect.w / 3)};
                    float maxBoardRight{otherRect.x + 2 * (otherRect.w / 3)};

                    if (_gameContext.lastDir != 0)
                    {
                        float mult{1.2f};
                        if (_gameContext.lastDir > 0)
                        {
                            // right side (of history)
                            if (rect.x < maxBoardRight)
                                mult += 3;
                            rigidBody->velocity.x += baseSpeed * mult;
                        }
                        else
                        {
                            // left side
                            if (rect.x < maxBoardLeft)
                                mult += 3;
                            rigidBody->velocity.x -= baseSpeed * mult;
                        }
                    }
                }
                else if (otherRigidBody->flags & (RECTANGLE | CIRCLE) && !(rigidBody->flags & POWERUP))
                {
                    // it's a brick! or a ball now...
                    if (otherRigidBody->flags & POWERUP)
                    {
                        // feels better without this
                        // auto evt = PowerUpPick{ other };
                        // _gameContext.eventDispatcher.Trigger(evt);
                        continue;
                    }

                    float overlapX = std::min(rect.x + rect.w, otherRect.x + otherRect.w) - std::max(
                        rect.x, otherRect.x);
                    float overlapY = std::min(rect.y + rect.h, otherRect.y + otherRect.h) - std::max(
                        rect.y, otherRect.y);

                    if (overlapX < overlapY)
                    {
                        // horizontal
                        if (rect.x < otherRect.x)
                        {
                            rect.x = otherRect.x - rect.w;
                            rigidBody->velocity.x = -abs(rigidBody->velocity.x);
                        }
                        else
                        {
                            rect.x = otherRect.x + otherRect.w;
                            rigidBody->velocity.x = abs(rigidBody->velocity.x);
                        }
                    }
                    else
                    {
                        // vertical
                        if (rect.y < otherRect.y)
                        {
                            rect.y = otherRect.y - rect.h;
                            rigidBody->velocity.y = -abs(rigidBody->velocity.y);
                        }
                        else
                        {
                            rect.y = otherRect.y + otherRect.h;
                            rigidBody->velocity.y = abs(rigidBody->velocity.y);
                        }
                    }

                    auto evt = CollisionEvent{entity, other};
                    _gameContext.eventDispatcher.Trigger(evt);
                    break;
                }
            }
        }
    }
}
