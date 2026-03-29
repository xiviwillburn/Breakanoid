#pragma once

#include "../Utils/Screen.h"

struct SDL_FRect;
struct SDL_Window;
struct SDL_Renderer;

struct Color
{
    Color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255) : r{red}, g{green}, b{blue}, a{alpha}
    {
    }

    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};


class GEngine
{
public:
    GEngine();
    ~GEngine() = default;
    GEngine(const GEngine&) = delete;
    GEngine& operator=(const GEngine&) = delete;
    GEngine(GEngine&&) = delete;
    GEngine& operator=(GEngine&&) = delete;

    int Init(Screen screen);
    void Close();

    void DrawText(float x, float y, const char* text, Color color = {255, 255, 255}, float scale = 1);
    void DrawTextFloat(float x, float y, const char* text, float r, float g, float b, float scale = 1);
    void DrawFillRect(const SDL_FRect* rect, Color color);
    void DrawRect(const SDL_FRect* rect, Color color);
    void Render(bool clearScreen = true);
    void Delay();

    Color bgColor{0, 0, 0};
private:
    void ClearScreen();

    SDL_Window* _window;
    SDL_Renderer* _renderer;
};
