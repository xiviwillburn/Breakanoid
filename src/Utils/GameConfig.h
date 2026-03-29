#pragma once
#include "Vector2.h"
#include "../GEngine/GEngine.h"


struct IniKey
{
    static constexpr const char* WIDTH = "width";
    static constexpr const char* HEIGHT = "height";
    static constexpr const char* TOPPADDING = "topPadding";
    static constexpr const char* BOTTOMPADDING = "bottomPadding";
    static constexpr const char* PLAYERCOLORR = "playerColorR";
    static constexpr const char* PLAYERCOLORG = "playerColorG";
    static constexpr const char* PLAYERCOLORB = "playerColorB";
    static constexpr const char* PLAYERSIZEX = "playerSizeX";
    static constexpr const char* PLAYERSIZEY = "playerSizeY";
    static constexpr const char* PLAYERSPEED = "playerSpeed";
    static constexpr const char* BALLCOLORR = "ballColorR";
    static constexpr const char* BALLCOLORG = "ballColorG";
    static constexpr const char* BALLCOLORB = "ballColorB";
    static constexpr const char* BALLSPEEDX = "ballSpeedX";
    static constexpr const char* BALLSPEEDY = "ballSpeedY";
    static constexpr const char* BALLMAXSPEEDX = "ballMaxSpeedX";
    static constexpr const char* BALLMAXSPEEDY = "ballMaxSpeedY";
    static constexpr const char* BALLSIZE = "ballSize";
    static constexpr const char* BRICKOUTLINER = "brickOutLineR";
    static constexpr const char* BRICKOUTLINEG = "brickOutLineG";
    static constexpr const char* BRICKOUTLINEB = "brickOutLineB";
    static constexpr const char* BRICKCOLORR = "brickColorR";
    static constexpr const char* BRICKCOLORG = "brickColorG";
    static constexpr const char* BRICKCOLORB = "brickColorB";
    static constexpr const char* BGCOLORR = "bgColorR";
    static constexpr const char* BGCOLORG = "bgColorG";
    static constexpr const char* BGCOLORB = "bgColorB";
};

struct GameConfig
{
    //system
    Vector2 screenSize{800, 450};
    Vector2 screenVBounds{20, 0}; //top, bottom
    // player
    Color playerColor{196, 0, 63};
    Vector2 playerSize{50, 10};
    float playerSpeed{500};
    // ball
    Color ballColor{196, 196, 196};
    Vector2 ballSpeed{100, -100};
    Vector2 ballMaxSpeed{150, 150};
    float ballSize{5};
    // brick
    Color brickOutline{20, 20, 20};
    Color brickColorA{254, 39, 161};
    Color brickColorB{216, 2, 123};
    Color brickColorC{38, 79, 201};
    // other
    Color bgColor{0, 0, 53};
};
