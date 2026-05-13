#include "game.h"

#include <filesystem>
#include <SDL3/SDL_init.h>

#include "Events/Quit.h"
#include "Events/Input/KeyboardEvents.h"
#include "Levels/Level.h"
#include "Managers/StateManager.h"
#include "States/GameState.h"
#include "States/MenuState.h"
#include "Utils/Screen.h"

Game::~Game()
{
    _gameContext.ClearEntities();
    SDL_Quit();
}

void Game::Start()
{
    if (GameInit())
    {
        GameRun();
    }
}

bool Game::GameInit()
{
    GetConfig();
    GetLevels();

    _screen.paddingTop = static_cast<int>(_config.screenVBounds.x);
    _screen.playableBounds.y = _config.screenVBounds.x;
    _screen.screenWidth = static_cast<int>(_config.screenSize.x);
    _screen.screenHeight = static_cast<int>(_config.screenSize.y);
    _graphicsEngine.bgColor = _config.bgColor;

    if (_graphicsEngine.Init(_screen))
    {
        std::cerr << "Failed to init GEngine :c" << std::endl;
        return false;
    }
    if (_audioEngine.Init())
    {
        std::cerr << "Failed to init Audio Engine :c" << std::endl;
        return false;    
    }
    _gameContext.Init();
    return true;
}

bool Game::GetConfig()
{
    if (!std::filesystem::exists(INI_FILE) || std::filesystem::is_directory(INI_FILE)) return false;
    void* data{};
    size_t size = 0;

    data = SDL_LoadFile(INI_FILE, &size);

    if (!data)
    {
        std::cerr << "Failed to load game.ini!: " << SDL_GetError() << std::endl;
        return false;
    }
    const std::string content(static_cast<char*>(data), size);
    SDL_free(data);

    std::unordered_map<std::string, std::string> config;
    std::istringstream stream(content);
    std::string line;

    while (std::getline(stream, line))
    {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string value = line.substr(eq + 1);

        config[key] = value;
    }
    SetUpConfig(config);

    return true;
}

bool Game::GetLevels()
{
    if (!std::filesystem::exists(LEVELS_DIR) || !std::filesystem::is_directory(LEVELS_DIR))
    {
        return false;
    }
    const auto directoryEntries = std::filesystem::directory_iterator(LEVELS_DIR);
    size_t amount = std::distance(directoryEntries, std::filesystem::directory_iterator{});

    if (amount == 0)
    {
        return false;
    }

    _gameContext.levels.reserve(amount);
    for (const auto& directoryEntry : std::filesystem::directory_iterator(LEVELS_DIR))
    {

        SDL_Surface* surface = SDL_LoadBMP(directoryEntry.path().string().c_str());
        if (!surface)
        {
            std::cerr << "Failed to load BMP!: " << SDL_GetError() << std::endl;
            continue;
        }
        SDL_LockSurface(surface); // do not modify this on accident
        Uint8* pixels = static_cast<Uint8*>(surface->pixels);

        int width = surface->w;
        int height = surface->h;
        int pitch = surface->pitch;
        const SDL_PixelFormatDetails* fmt = SDL_GetPixelFormatDetails(surface->format);
        SDL_Palette* palette = SDL_GetSurfacePalette(surface);
        int iterator{0};
        _gameContext.levels.push_back({});
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                Uint8* p = pixels + y * pitch + x * fmt->bytes_per_pixel;
                Uint32 pixel = *p;
                Uint8 r, g, b, a;
                SDL_GetRGBA(pixel, fmt, palette, &r, &g, &b, &a);
                _gameContext.levels.back().bricks[iterator] = 0;
                if (r > 0)
                    _gameContext.levels.back().bricks[iterator] |= BRICK_ACTIVE;
                if (g > 0)
                    _gameContext.levels.back().bricks[iterator] |= BRICK_HARD;

                iterator++;
            }
        }
        SDL_UnlockSurface(surface);
        SDL_DestroySurface(surface);
    }

    return !_gameContext.levels.empty();
}

void Game::GameRun()
{
    _stateManager.PushState<MenuState>(_gameContext);
    _eventManager.Subscribe<EscKey>([&](const EscKey&)
    {
        _stateManager.wantsToGoBack = true;
    });
    _eventManager.Subscribe<Quit>([&](const Quit&)
    {
        _stateManager.quit = true;
    });


    while (_stateManager.IsActive())
    {
        _inputManager.HandleEvents();
        _audioEngine.Update();
        _stateManager.Update();
    }
}


void Game::SetUpConfig(std::unordered_map<std::string, std::string>& config)
{
    // sorry about this
    if (config.contains(IniKey::WIDTH))
    {
        _config.screenSize.x = std::atoi(config[IniKey::WIDTH].c_str());
    }
    if (config.contains(IniKey::HEIGHT))
    {
        _config.screenSize.y = std::atoi(config[IniKey::HEIGHT].c_str());
    }
    if (config.contains(IniKey::TOPPADDING))
    {
        _config.screenVBounds.x = std::atoi(config[IniKey::TOPPADDING].c_str());
    }
    if (config.contains(IniKey::BOTTOMPADDING))
    {
        _config.screenVBounds.y = std::atoi(config[IniKey::BOTTOMPADDING].c_str());
    }
    if (config.contains(IniKey::PLAYERCOLORR))
    {
        _config.playerColor.r = std::atoi(config[IniKey::PLAYERCOLORR].c_str());
    }
    if (config.contains(IniKey::PLAYERCOLORG))
    {
        _config.playerColor.g = std::atoi(config[IniKey::PLAYERCOLORG].c_str());
    }
    if (config.contains(IniKey::PLAYERCOLORB))
    {
        _config.playerColor.b = std::atoi(config[IniKey::PLAYERCOLORB].c_str());
    }
    if (config.contains(IniKey::PLAYERSIZEX))
    {
        _config.playerSize.x = std::atoi(config[IniKey::PLAYERSIZEX].c_str());
    }
    if (config.contains(IniKey::PLAYERSIZEY))
    {
        _config.playerSize.y = std::atoi(config[IniKey::PLAYERSIZEY].c_str());
    }
    if (config.contains(IniKey::PLAYERSPEED))
    {
        _config.playerSpeed = std::atoi(config[IniKey::PLAYERSPEED].c_str());
    }
    if (config.contains(IniKey::BALLCOLORR))
    {
        _config.ballColor.r = std::atoi(config[IniKey::BALLCOLORR].c_str());
    }
    if (config.contains(IniKey::BALLCOLORG))
    {
        _config.ballColor.g = std::atoi(config[IniKey::BALLCOLORG].c_str());
    }
    if (config.contains(IniKey::BALLCOLORB))
    {
        _config.ballColor.b = std::atoi(config[IniKey::BALLCOLORB].c_str());
    }
    if (config.contains(IniKey::BALLSPEEDX))
    {
        _config.ballSpeed.x = std::atoi(config[IniKey::BALLSPEEDX].c_str());
    }
    if (config.contains(IniKey::BALLSPEEDY))
    {
        _config.ballSpeed.y = std::atoi(config[IniKey::BALLSPEEDY].c_str());
    }
    if (config.contains(IniKey::BALLMAXSPEEDX))
    {
        _config.ballMaxSpeed.x = std::atoi(config[IniKey::BALLMAXSPEEDX].c_str());
    }
    if (config.contains(IniKey::BALLMAXSPEEDY))
    {
        _config.ballMaxSpeed.y = std::atoi(config[IniKey::BALLMAXSPEEDY].c_str());
    }
    if (config.contains(IniKey::BALLSIZE))
    {
        _config.ballSize = std::atoi(config[IniKey::BALLSIZE].c_str());
    }
    if (config.contains(IniKey::BRICKOUTLINER))
    {
        _config.brickOutline.r = std::atoi(config[IniKey::BRICKOUTLINER].c_str());
    }
    if (config.contains(IniKey::BRICKOUTLINEG))
    {
        _config.brickOutline.g = std::atoi(config[IniKey::BRICKOUTLINEG].c_str());
    }
    if (config.contains(IniKey::BRICKOUTLINEB))
    {
        _config.brickOutline.b = std::atoi(config[IniKey::BRICKOUTLINEB].c_str());
    }
    if (config.contains(IniKey::BRICKCOLORR))
    {
        _config.brickColorA.r = std::atoi(config[IniKey::BRICKCOLORR].c_str());
    }
    if (config.contains(IniKey::BRICKCOLORG))
    {
        _config.brickColorA.g = std::atoi(config[IniKey::BRICKCOLORG].c_str());
    }
    if (config.contains(IniKey::BRICKCOLORB))
    {
        _config.brickColorA.b = std::atoi(config[IniKey::BRICKCOLORB].c_str());
    }
    if (config.contains(IniKey::BGCOLORR))
    {
        _config.bgColor.r = std::atoi(config[IniKey::BGCOLORR].c_str());
    }
    if (config.contains(IniKey::BGCOLORG))
    {
        _config.bgColor.g = std::atoi(config[IniKey::BGCOLORG].c_str());
    }
    if (config.contains(IniKey::BGCOLORB))
    {
        _config.bgColor.b = std::atoi(config[IniKey::BGCOLORB].c_str());
    }
}
