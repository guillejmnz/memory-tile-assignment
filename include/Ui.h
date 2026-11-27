#pragma once

#include "raylib.h"

// Small immediate mode helpers for text, panels and buttons.
// All text goes through here so the whole game shares one font.
namespace Ui
{
    void LoadAssets();   // call after InitWindow
    void UnloadAssets(); // call before CloseWindow

    Vector2 TextSize(const char* text, float fontSize);
    void    Text(const char* text, Vector2 position, float fontSize, Color color);
    void    TextCentered(const char* text, Vector2 center, float fontSize, Color color);

    void DrawBackground();
    void DrawPanel(Rectangle bounds, Color fill);
    void DrawButton(Rectangle bounds, const char* label, const char* key);

    bool IsHovered(Rectangle bounds);
    bool IsClicked(Rectangle bounds);

    Color LerpColor(Color from, Color to, float t);
    Color Faded(Color color, float alpha);
    float EaseInOutCubic(float t);
}
