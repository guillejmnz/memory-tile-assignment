#pragma once

#include "raylib.h"

class PictureLibrary;

enum class MemoryTileStatus
{
    Hidden,
    Flipped,
    Matched
};

// One card on the board: its state, its flip and hover animation, and how it draws itself.
class MemoryTile
{
public:
    MemoryTile(Rectangle bounds, int pairId);

    void Update(float deltaTime, bool hovered);
    void Draw(const PictureLibrary& pictures, bool showPictures) const;

    void Reveal();
    void Hide();
    void MarkMatched();
    void MarkMismatch();

    bool Contains(Vector2 point) const;
    bool IsHidden() const { return m_status == MemoryTileStatus::Hidden; }
    int  PairId() const { return m_pairId; }

private:
    void DrawBack(Rectangle card, float contentAlpha) const;
    void DrawFace(Rectangle card, float contentAlpha, const PictureLibrary& pictures, bool showPictures) const;
    void DrawPicture(const Texture2D& picture, Rectangle card) const;
    void DrawLabel(const char* text, Rectangle card, float alpha, Color color) const;

    //x,y,w,h
    Rectangle        m_bounds;
    int              m_pairId   = 0;
    MemoryTileStatus m_status   = MemoryTileStatus::Hidden;
    bool             m_mismatch = false;
    float            m_flip     = 0.0f; // 0 shows the back, 1 shows the face
    float            m_hover    = 0.0f; // 0 resting, 1 fully hovered
};
