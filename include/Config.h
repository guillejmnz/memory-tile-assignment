#pragma once

#include "raylib.h"

#include <array>

// Every tunable value in the game lives here, so no magic numbers are buried in .cpp files.
namespace Config
{
    // Window
    inline constexpr int         kWindowSize  = 800;
    inline constexpr int         kTargetFps   = 60;
    inline constexpr const char* kWindowTitle = "Memory";

    // Layout (pixels)
    inline constexpr float kHudHeight     = 96.0f;
    inline constexpr float kBoardMargin   = 40.0f;
    inline constexpr float kTileGap       = 16.0f;//arbitererary
    inline constexpr float kTileRoundness = 0.18f;
    inline constexpr int   kTileSegments  = 12;
    inline constexpr float kHoverLift     = 5.0f;

    // Timing (seconds)
    inline constexpr double kRevealTime   = 0.8;   // how long a picked pair stays face up before it is resolved
    inline constexpr float  kFlipDuration = 0.25f; // one full turn of a card
    inline constexpr float  kHoverSpeed   = 10.0f; // hover blend per second

    // Grid sizes offered in the menu. Each must be even so every tile has a partner.
    inline constexpr std::array<int, 3> kGridSizes{ 2, 4, 6 };

    // Pictures: resources/pictures1.png ... resources/pictures18.png
    inline constexpr int         kPictureCount  = 18;
    inline constexpr const char* kPicturePrefix = "resources/pictures";
    inline constexpr const char* kPictureSuffix = ".png";

    static_assert(kGridSizes.back() * kGridSizes.back() / 2 <= kPictureCount,
                  "Not enough pictures for the largest grid");

    // Font: the first file that exists is used, otherwise raylib's built in font.
    inline constexpr const char* kFontPaths[]  = { "resources/fonts/font.ttf", "C:/Windows/Fonts/segoeuib.ttf" };
    inline constexpr int         kFontBaseSize = 96;
}

namespace Palette
{
    inline constexpr Color BackgroundTop    = {  20,  22,  40, 255 };
    inline constexpr Color BackgroundBottom = {  46,  30,  70, 255 };
    inline constexpr Color GlowCool         = {  90, 110, 255,  45 };
    inline constexpr Color GlowWarm         = { 255, 120, 160,  35 };

    inline constexpr Color Panel            = { 255, 255, 255,  16 };
    inline constexpr Color PanelBorder      = { 255, 255, 255,  40 };
    inline constexpr Color PanelSolid       = {  34,  32,  60, 245 };
    inline constexpr Color Overlay          = {   8,   8,  18, 170 };
    inline constexpr Color Shadow           = {   0,   0,   0,  90 };

    inline constexpr Color Button           = {  52,  48,  92, 255 };
    inline constexpr Color ButtonHover      = {  72,  66, 124, 255 };
    inline constexpr Color ButtonBorder     = { 255, 255, 255,  55 };
    inline constexpr Color KeyBadge         = {   0,   0,   0,  80 };

    inline constexpr Color CardBack         = { 242, 122,  72, 255 };
    inline constexpr Color CardBackHover    = { 255, 150,  96, 255 };
    inline constexpr Color CardBackDetail   = { 255, 214, 186, 150 };
    inline constexpr Color CardBackMark     = { 255, 236, 220, 255 };
    inline constexpr Color CardFace         = { 248, 246, 240, 255 };
    inline constexpr Color CardMatched      = { 218, 246, 226, 255 };
    inline constexpr Color MatchBorder      = {  76, 196, 122, 255 };
    inline constexpr Color Mismatch         = { 236,  86,  92, 255 };

    inline constexpr Color Accent           = { 255, 196,  92, 255 };
    inline constexpr Color TextPrimary      = { 240, 240, 250, 255 };
    inline constexpr Color TextMuted        = { 168, 170, 200, 255 };
    inline constexpr Color TextDark         = {  40,  40,  58, 255 };
}
