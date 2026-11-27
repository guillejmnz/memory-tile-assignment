#include "Ui.h"

#include "Config.h"

#include <algorithm>
#include <cmath>

namespace
{
    Font g_font{};
    bool g_ownsFont = false;

    float Spacing(float fontSize)
    {
        // raylib's built in bitmap font needs wider spacing than a real TTF to stay readable.
        return g_ownsFont ? fontSize * 0.02f : fontSize / 10.0f;
    }

    unsigned char LerpChannel(unsigned char from, unsigned char to, float t)
    {
        return static_cast<unsigned char>(from + (to - from) * t);
    }
}

namespace Ui
{
    void LoadAssets()
    {
        g_font     = GetFontDefault();
        g_ownsFont = false;

        for (const char* path : Config::kFontPaths)
        {
            if (!FileExists(path))
                continue;

            Font font = LoadFontEx(path, Config::kFontBaseSize, nullptr, 0);
            if (font.texture.id == 0 || font.glyphs == nullptr)
                continue;

            // Mipmaps keep a large glyph atlas crisp when it is drawn at small sizes.
            GenTextureMipmaps(&font.texture);
            SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);

            g_font     = font;
            g_ownsFont = true;
            break;
        }
    }

    void UnloadAssets()
    {
        if (g_ownsFont)
            UnloadFont(g_font);

        g_font     = Font{};
        g_ownsFont = false;
    }

    Vector2 TextSize(const char* text, float fontSize)
    {
        return MeasureTextEx(g_font, text, fontSize, Spacing(fontSize));
    }

    void Text(const char* text, Vector2 position, float fontSize, Color color)
    {
        // Whole pixel positions keep glyph edges sharp.
        const Vector2 snapped{ std::round(position.x), std::round(position.y) };
        DrawTextEx(g_font, text, snapped, fontSize, Spacing(fontSize), color);
    }

    void TextCentered(const char* text, Vector2 center, float fontSize, Color color)
    {
        const Vector2 size = TextSize(text, fontSize);
        Text(text, { center.x - size.x * 0.5f, center.y - size.y * 0.5f }, fontSize, color);
    }

    void DrawBackground()
    {
        const int size = Config::kWindowSize;
        DrawRectangleGradientV(0, 0, size, size, Palette::BackgroundTop, Palette::BackgroundBottom);

        // Two soft glows give the flat gradient some depth.
        DrawCircleGradient(size / 6, size / 8, size * 0.55f, Palette::GlowCool, Faded(Palette::GlowCool, 0.0f));
        DrawCircleGradient(size - size / 8, size - size / 10, size * 0.6f, Palette::GlowWarm, Faded(Palette::GlowWarm, 0.0f));
    }

    void DrawPanel(Rectangle bounds, Color fill)
    {
        DrawRectangleRounded(bounds, 0.2f, 12, fill);
        DrawRectangleRoundedLinesEx(bounds, 0.2f, 12, 1.5f, Palette::PanelBorder);
    }

    void DrawButton(Rectangle bounds, const char* label, const char* key)
    {
        const bool  hovered   = IsHovered(bounds);
        const float roundness = 0.4f;

        Rectangle body = bounds;
        if (hovered)
            body.y -= 2.0f;

        DrawRectangleRounded({ bounds.x, bounds.y + 4.0f, bounds.width, bounds.height }, roundness, 12, Palette::Shadow);
        DrawRectangleRounded(body, roundness, 12, hovered ? Palette::ButtonHover : Palette::Button);
        DrawRectangleRoundedLinesEx(body, roundness, 12, 2.0f, hovered ? Palette::Accent : Palette::ButtonBorder);

        const float labelSize = body.height * 0.4f;
        Text(label, { body.x + 24.0f, body.y + (body.height - labelSize) * 0.5f }, labelSize, Palette::TextPrimary);

        // The badge on the right shows the keyboard shortcut for the same action.
        const float     keySize = body.height * 0.3f;
        const Vector2   keyText = TextSize(key, keySize);
        const Rectangle badge{
            body.x + body.width - keyText.x - 36.0f,
            body.y + (body.height - keySize) * 0.5f - 6.0f,
            keyText.x + 20.0f,
            keySize + 12.0f
        };
        DrawRectangleRounded(badge, 0.5f, 8, Palette::KeyBadge);
        TextCentered(key, { badge.x + badge.width * 0.5f, badge.y + badge.height * 0.5f }, keySize, Palette::TextMuted);
    }

    bool IsHovered(Rectangle bounds)
    {
        return CheckCollisionPointRec(GetMousePosition(), bounds);
    }

    bool IsClicked(Rectangle bounds)
    {
        return IsHovered(bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

    Color LerpColor(Color from, Color to, float t)
    {
        t = std::clamp(t, 0.0f, 1.0f);
        return {
            LerpChannel(from.r, to.r, t),
            LerpChannel(from.g, to.g, t),
            LerpChannel(from.b, to.b, t),
            LerpChannel(from.a, to.a, t)
        };
    }

    Color Faded(Color color, float alpha)
    {
        color.a = static_cast<unsigned char>(color.a * std::clamp(alpha, 0.0f, 1.0f));
        return color;
    }

    float EaseInOutCubic(float t)
    {
        t = std::clamp(t, 0.0f, 1.0f);
        return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) * 0.5f;
    }
}
