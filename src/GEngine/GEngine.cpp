#include "GEngine.h"

#include <iostream>
#include <SDL3/SDL.h>

#include "../Utils/Screen.h"


GEngine::GEngine() : _window{nullptr}, _renderer{nullptr}
{
}

GEngine::~GEngine()
{
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
}

int GEngine::Init(Screen screen)
{
    if (SDL_Init(SDL_INIT_VIDEO) == 0)
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    _window = SDL_CreateWindow("Breakanoid", screen.screenWidth, screen.screenHeight, SDL_WINDOW_INPUT_FOCUS);
    if (!_window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    _renderer = SDL_CreateRenderer(_window, NULL);
    if (!_renderer)
    {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(_window);
        SDL_Quit();
        return 1;
    }
    return 0;
}

void GEngine::DrawText(const float x, const float y, const char* text, Color color, float scale)
{
    SDL_SetRenderScale(_renderer, scale, scale);
    SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDebugText(_renderer, x, y, text);
    SDL_SetRenderScale(_renderer, 1, 1);
}

void GEngine::DrawTextFloat(float x, float y, const char* text, float r, float g, float b, float scale)
{
    SDL_SetRenderScale(_renderer, scale, scale);
    SDL_SetRenderDrawColorFloat(_renderer, r, g, b, 1);
    SDL_RenderDebugText(_renderer, x, y, text);
    SDL_SetRenderScale(_renderer, 1, 1);
}

void GEngine::DrawFillRect(const SDL_FRect* rect, const Color color)
{
    SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(_renderer, rect);
}

void GEngine::DrawRect(const SDL_FRect* rect, Color color)
{
    SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderRect(_renderer, rect);
}

void GEngine::Render(const bool clearScreen)
{
    SDL_RenderPresent(_renderer);
    if (clearScreen)
        ClearScreen();
}

void GEngine::Delay()
{
    SDL_Delay(static_cast<uint32_t>(1000.0 / 60.0));
}

void GEngine::ClearScreen()
{
    SDL_SetRenderDrawColor(_renderer, bgColor.r, bgColor.g, bgColor.b, 255);
    SDL_RenderClear(_renderer);
}
