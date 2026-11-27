#pragma once

#include "MemoryTile.h"
#include "raylib.h"

#include <cstddef>
#include <optional>
#include <random>
#include <vector>

class PictureLibrary;

// The grid of tiles and the rules: picking two tiles, comparing them, counting matches.
class Board
{
public:
    void Deal(int gridSize, bool showPictures, Rectangle area);
    void Update(float deltaTime, double now, Vector2 mouse, bool clicked);
    void Draw(const PictureLibrary& pictures) const;

    bool IsComplete() const;
    bool HasStarted() const;
    int  Moves() const { return m_moves; }
    int  MatchedPairs() const { return m_matchedPairs; }
    int  TotalPairs() const { return static_cast<int>(m_tiles.size() / 2); }

private:
    bool IsComparing() const { return m_second.has_value(); }
    void Select(std::size_t index, double now);
    void ResolvePair();

    std::vector<MemoryTile> m_tiles;

    // Indices instead of pointers: a pointer into a std::vector dangles if the vector ever reallocates.
    std::optional<std::size_t> m_first;
    std::optional<std::size_t> m_second;

    double m_timeOfSecondClick = -1.0;//this is when the second click landed
    bool   m_showPictures      = false;
    int    m_moves             = 0;
    int    m_matchedPairs      = 0;

    std::mt19937 m_rng{ std::random_device{}() };
};
