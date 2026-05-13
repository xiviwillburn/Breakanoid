#pragma once
#include <filesystem>

#include "GEngine/AudioEngine.h"
#include "GEngine/GEngine.h"
#include "Managers/EventManager.h"
#include "Managers/InputManager.h"
#include "Managers/StateManager.h"
#include "Utils/GameConfig.h"
#include "Utils/GameContext.h"
#include "Utils/Screen.h"

class Game
{
public:
    Game(): _inputManager(_eventManager)
    {
    }

    ~Game();

    void Start();
private:
    bool GameInit();
    bool GetConfig();
    bool GetLevels();
    void GameRun();
    void SetUpConfig(std::unordered_map<std::string, std::string>& config);

    AudioEngine _audioEngine;
    GEngine _graphicsEngine;
    EventManager _eventManager;
    InputManager _inputManager;
    Screen _screen{800, 450};
    StateManager _stateManager;
    GameConfig _config{};

    static constexpr const char* LEVELS_DIR = "levels/";
    static constexpr const char* INI_FILE = "game.ini";

    GameContext _gameContext{
        _graphicsEngine,
        _eventManager,
        _inputManager,
        _screen,
        _stateManager,
        _config,
        _audioEngine
    };
};
