#include "GameState.h"
#include "GameOverState.h"
#include "MenuState.h"
#include "NextLevelState.h"
#include "PauseState.h"
#include "../Events/BallOut.h"
#include "../Events/CollisionEvent.h"
#include "../Events/LoadLevel.h"
#include "../Events/MirrorToggle.h"
#include "../Events/PowerUpPick.h"

GameState::GameState(GameContext& gc/*, StateManager& sm*/) : _gameContext{gc}, /*_stateMan{sm},*/
                                                              _physics(_gameContext),
                                                              _playerControl(_gameContext), _render(_gameContext),
                                                              _levelManager(_gameContext, _entityManger),
                                                              _entityManger(_gameContext)
{
}

void GameState::Init()
{
    _gameContext.player = _entityManger.CreatePlayer();

    _unbinds.push(_gameContext.eventDispatcher.Subscribe<CollisionEvent>([&](const CollisionEvent& e)
    {
        if (_gameContext.bricks.Contains(e.B))
        {
            _gameContext.audioEngine.PlayOne(SND_BRICK_BREAK);
            if (--_gameContext.bricks.Get(e.B)->hp == 0)
            {
                if (_gameContext.bricks.Get(e.B)->surprise > 0)
                {
                    _levelManager.CreatePowerUp(_gameContext.transforms.Get(e.B)->Rect);
                }
                _gameContext.rigidBodies.Get(e.B)->flags ^= ISENABLED;
                if (_levelManager.deathCatcher == e.B)
                {
                    _levelManager.deathCatcher = 0;
                    return;
                }

                _levelManager.points += 100;
                --_levelManager.bricks;

                if (_levelManager.bricks <= 0)
                {
                    _gameContext.eventDispatcher.Trigger(MirrorToggle{false});
                    _isPaused = true;
                    if (++_levelManager.currentLevel < _gameContext.levels.size())
                    {
                        _levelManager.deathCatcher = 0;
                        _levelManager.mirrorReaper = 0;
                        _gameContext.stateManager.PushState<NextLevelState>(_gameContext, _levelManager.currentLevel);
                    }
                    else
                    {
                        _fromGameOver = true;
                        _gameContext.stateManager.PushState<GameOverState>(_gameContext, _levelManager.points, true);
                    }
                }
            }
            else
            {
                _gameContext.bricks.Get(e.B)->color.r /= 2;
                _gameContext.bricks.Get(e.B)->color.g /= 2;
                _gameContext.bricks.Get(e.B)->color.b /= 2;
            }
        }
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<BallOut>([&](const BallOut& e)
    {
        _gameContext.transforms.Remove(e.id);
        _gameContext.rigidBodies.Remove(e.id);

        if (_gameContext.powerups.Contains(e.id))
        {
            _gameContext.powerups.Remove(e.id);
            return;
        }

        _gameContext.balls.Remove(e.id);

        _levelManager.balls--;
        _gameContext.audioEngine.PlayOne(SND_BALL_FALL);
        if (_levelManager.balls <= 0)
        {
            _levelManager.lives--;
        }
        if (_levelManager.lives <= 0)
        {
            _isPaused = true;
            _fromGameOver = true;
            _gameContext.stateManager.PushState<GameOverState>(_gameContext, _levelManager.points, false);
        }
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<SpaceKey>([&](const SpaceKey& e)
    {
        if (_isPaused || _levelManager.balls > 0)
        {
            return;
        }
        auto ball{_entityManger.CreateBall()};
        _levelManager.balls++;
        const auto& playerPos{_gameContext.transforms.Get(_gameContext.player)->Rect};
        _gameContext.transforms.Get(ball)->Rect.x = playerPos.x + playerPos.w / 2;
        _gameContext.transforms.Get(ball)->Rect.y = playerPos.y;
        _gameContext.audioEngine.PlayOne(SND_BALL_LAUNCH);
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<AKey>([&](const AKey&)
    {
        _playerControl.lastDirection = -1;
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<DKey>([&](const DKey&) { _playerControl.lastDirection = 1; }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<PKey>([&](const PKey&)
    {
        if (_isPaused) { return; }
        _isPaused = true;
        _gameContext.stateManager.PushState<PauseState>(_gameContext);
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<LoadLevel>([&](const LoadLevel& e)
    {
        _gameContext.ResetEntities();
        _gameContext.player = _entityManger.CreatePlayer();
        _levelManager.GenerateLevel(_levelManager.currentLevel);
    }));
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<PowerUpPick>([&](const PowerUpPick& e)
    {
        if (!_gameContext.powerups.Contains(e.powerUpId)) return;

        _levelManager.ApplyPowerUp(_gameContext.powerups.Get(e.powerUpId)->type);
        _gameContext.powerups.Remove(e.powerUpId);
        _gameContext.transforms.Remove(e.powerUpId);
        _gameContext.rigidBodies.Remove(e.powerUpId);
    }));

    // cheats
    // enable/disable
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<F9Key>([&](const F9Key& e)
    {
        _cheatsEnabled = !_cheatsEnabled;
    }));
    // extra life
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<Key1>([&](const Key1& e)
    {
        if (!_cheatsEnabled) return;
        _levelManager.lives++;
    }));
    // extra points
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<Key2>([&](const Key2& e)
    {
        if (!_cheatsEnabled) return;
        _levelManager.points += 1000;
    }));
    // next level
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<Key3>([&](const Key3& e)
    {
        if (!_cheatsEnabled) return;
        _isPaused = true;
        if (++_levelManager.currentLevel < _gameContext.levels.size())
        {
            _gameContext.stateManager.PushState<NextLevelState>(_gameContext, _levelManager.currentLevel);
        }
        else
        {
            _fromGameOver = true;
            _gameContext.stateManager.PushState<GameOverState>(_gameContext, _levelManager.points, true);
        }
    }));
    // nothing...
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<Key4>([&](const Key4& e)
    {
        if (!_cheatsEnabled) return;
    }));
    // nothing...
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<Key5>([&](const Key5& e)
    {
        if (!_cheatsEnabled) return;
    }));
    // spawn ball
    _unbinds.push(_gameContext.eventDispatcher.Subscribe<M1Click>([&](const M1Click& e)
    {
        if (!_cheatsEnabled) return;
        auto ball{_entityManger.CreateBall()};
        _levelManager.balls++;
        auto& [x, y, w, h]{_gameContext.transforms.Get(ball)->Rect};
        x = e.x;
        y = e.y;
    }));

    _isPaused = true;
    _gameContext.stateManager.PushState<NextLevelState>(_gameContext, 0);
}

void GameState::Run()
{
    const float deltaTime = _clock.GetDeltaTime();

    if (!_isPaused)
    {
        _gameContext.inputManager.HandleEvents();
        _playerControl.Update(deltaTime);
        _levelManager.Update(deltaTime);
        _physics.Update(deltaTime);
        _gameContext.eventDispatcher.Digest();
    }

    _render.Update();
    _render.UpdateUi(
        {_levelManager.lives, _levelManager.points, !_isPaused && _levelManager.balls == 0, _cheatsEnabled});

    if (!_isPaused)
    {
        _gameContext.gEngine.Render();
        _gameContext.gEngine.Delay();
    }
}

void GameState::Resume()
{
    _isPaused = _fromGameOver;
    _isOver = _fromGameOver;
}

void GameState::Exit()
{
    // unsubscribe input
    while (!_unbinds.empty())
    {
        _unbinds.front()();
        _unbinds.pop();
    }
    // prevent game input from bleeding into the main menu
    _gameContext.eventDispatcher.Flush();
    _gameContext.ResetEntities();
}

bool GameState::IsRunning()
{
    return !_isOver;
}

bool GameState::IsSoftState()
{
    return false;
}
