#pragma once
#include <SDL3/SDL_rect.h>

struct Screen
{
    Screen(const int width, const int height, const int paddingTop = 20, const int paddingBottom = 0,
           const int paddingLeft = 0, const int paddingRight = 0) :
        screenWidth(width),
        screenHeight(height),
        paddingTop(0), paddingBottom(0), paddingLeft(0), paddingRight(0),
        playableBounds(paddingTop, paddingLeft, width - paddingRight, height - paddingBottom)
    {
    }

    int screenWidth, screenHeight;
    int paddingTop, paddingBottom, paddingLeft, paddingRight;
    SDL_FRect playableBounds;
};
