#include "MemoryTile.h"

#include "Config.h"
#include "PictureLibrary.h"
#include "Ui.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace
{
    float MoveTowards(float current, float target, float maxDelta)
    {
        if (std::fabs(target - current) <= maxDelta)
            return target;

        return current + (target > current ? maxDelta : -maxDelta);
    }
}

MemoryTile::MemoryTile(Rectangle bounds, int pairId)
    : m_bounds(bounds)
    , m_pairId(pairId)
{
}

void MemoryTile::Update(float deltaTime, bool hovered)
{
    const float flipTarget = IsHidden() ? 0.0f : 1.0f;
    m_flip = MoveTowards(m_flip, flipTarget, deltaTime / Config::kFlipDuration);

    const float hoverTarget = hovered ? 1.0f : 0.0f;
    m_hover = MoveTowards(m_hover, hoverTarget, deltaTime * Config::kHoverSpeed);
}

void MemoryTile::Reveal()
{
    m_status   = MemoryTileStatus::Flipped;
    m_mismatch = false;
}

void MemoryTile::Hide()
{
    m_status   = MemoryTileStatus::Hidden;
    m_mismatch = false;
}

void MemoryTile::MarkMatched()
{
    m_status   = MemoryTileStatus::Matched;
    m_mismatch = false;
}

void MemoryTile::MarkMismatch()
{
    m_mismatch = true;
}

bool MemoryTile::Contains(Vector2 point) const
{
    return CheckCollisionPointRec(point, m_bounds);
}

void MemoryTile::Draw(const PictureLibrary& pictures, bool showPictures) const
{
    // The flip squashes the card to zero width at the halfway point, then grows the other side back.
    const float eased  = Ui::EaseInOutCubic(m_flip);
    const float squash = std::fabs(1.0f - 2.0f * eased);
    const bool  faceUp = eased > 0.5f;
    const float lift   = m_hover * Config::kHoverLift;

    Rectangle card = m_bounds;
    card.width = m_bounds.width * squash;
    card.x     = m_bounds.x + (m_bounds.width - card.width) * 0.5f;
    card.y     = m_bounds.y - lift;

    if (card.width < 1.0f)
        return; // edge on, nothing visible this frame

    Rectangle shadow = card;
    shadow.y = m_bounds.y + 5.0f;
    DrawRectangleRounded(shadow, Config::kTileRoundness, Config::kTileSegments, Palette::Shadow);

    // Text cannot be squashed horizontally, so it fades out as the card turns edge on.
    const float contentAlpha = std::clamp((squash - 0.35f) / 0.45f, 0.0f, 1.0f);

    if (faceUp)
        DrawFace(card, contentAlpha, pictures, showPictures);
    else
        DrawBack(card, contentAlpha);
}

void MemoryTile::DrawBack(Rectangle card, float contentAlpha) const
{
    const Color base = Ui::LerpColor(Palette::CardBack, Palette::CardBackHover, m_hover);
    DrawRectangleRounded(card, Config::kTileRoundness, Config::kTileSegments, base);

    // Inset frame for a printed card back look.
    const float     squash = card.width / m_bounds.width;
    const float     inset  = m_bounds.width * 0.08f;
    const Rectangle frame{
        card.x + inset * squash,
        card.y + inset,
        card.width - 2.0f * inset * squash,
        card.height - 2.0f * inset
    };

    if (frame.width > 2.0f)
        DrawRectangleRoundedLinesEx(frame, Config::kTileRoundness, Config::kTileSegments, 2.0f, Palette::CardBackDetail);

    DrawLabel("?", card, contentAlpha, Palette::CardBackMark);
}

void MemoryTile::DrawFace(Rectangle card, float contentAlpha, const PictureLibrary& pictures, bool showPictures) const
{
    const bool matched = m_status == MemoryTileStatus::Matched;
    DrawRectangleRounded(card, Config::kTileRoundness, Config::kTileSegments, matched ? Palette::CardMatched : Palette::CardFace);

    if (matched || m_mismatch)
    {
        const Color border = matched ? Palette::MatchBorder : Palette::Mismatch;
        DrawRectangleRoundedLinesEx(card, Config::kTileRoundness, Config::kTileSegments, 4.0f, border);
    }

    const Texture2D* picture = showPictures ? pictures.Get(m_pairId) : nullptr;
    if (picture != nullptr)
    {
        DrawPicture(*picture, card);
        return;
    }

    // Numbers mode, or a picture that failed to load: show the pair number instead.
    const std::string label = std::to_string(m_pairId + 1);
    DrawLabel(label.c_str(), card, contentAlpha, Palette::TextDark);
}

void MemoryTile::DrawPicture(const Texture2D& picture, Rectangle card) const
{
    // Fit inside the tile with padding, keep the aspect ratio, and squash with the card during a flip.
    const float padding = m_bounds.width * 0.08f;
    const float maxSize = m_bounds.width - 2.0f * padding;
    const float scale   = std::min(maxSize / picture.width, maxSize / picture.height);
    const float squash  = card.width / m_bounds.width;

    const float drawWidth  = picture.width * scale * squash;
    const float drawHeight = picture.height * scale;

    const Rectangle source{ 0.0f, 0.0f, static_cast<float>(picture.width), static_cast<float>(picture.height) };
    const Rectangle destination{
        card.x + (card.width - drawWidth) * 0.5f,
        card.y + (card.height - drawHeight) * 0.5f,
        drawWidth,
        drawHeight
    };

    DrawTexturePro(picture, source, destination, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
}

void MemoryTile::DrawLabel(const char* text, Rectangle card, float alpha, Color color) const
{
    if (alpha <= 0.0f)
        return;

    const float   fontSize = m_bounds.height * 0.42f;
    const Vector2 center{ card.x + card.width * 0.5f, card.y + card.height * 0.5f };
    Ui::TextCentered(text, center, fontSize, Ui::Faded(color, alpha));
}

// MemoryTile::MemoryTile(float c, float r, float size)
//{
//	 rect = Rectangle{ x,y,size,size };
//}
//void MemoryTile::Draw();
