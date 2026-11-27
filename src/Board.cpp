#include "Board.h"

#include "Config.h"
#include "PictureLibrary.h"

#include <algorithm>
#include <cassert>
#include <numeric>

void Board::Deal(int gridSize, bool showPictures, Rectangle area)
{
    assert(gridSize > 0 && gridSize % 2 == 0 && "Grid size must be even so every tile has a partner");

    m_tiles.clear();
    m_first.reset();
    m_second.reset();
    m_timeOfSecondClick = -1.0;
    m_moves             = 0;
    m_matchedPairs      = 0;
    m_showPictures      = showPictures;

    // Keep the rest of your existing Start() code here.
    const int pairCount = gridSize * gridSize / 2;
    assert((!showPictures || pairCount <= Config::kPictureCount) && "Not enough pictures for this grid");

    // Picture mode picks pairCount random pictures out of the full set.
    // Number mode uses 0..pairCount-1, drawn as 1..pairCount.
    std::vector<int> pool(static_cast<std::size_t>(showPictures ? Config::kPictureCount : pairCount));
    std::iota(pool.begin(), pool.end(), 0);
    if (showPictures)
        std::shuffle(pool.begin(), pool.end(), m_rng);

    std::vector<int> deck;
    deck.reserve(static_cast<std::size_t>(pairCount) * 2);
    for (int i = 0; i < pairCount; i++)
    {
        deck.push_back(pool[static_cast<std::size_t>(i)]);
        deck.push_back(pool[static_cast<std::size_t>(i)]);
    }
    // 1,1, 2,2 3,3, 4,4, 5,5, 6,6, 7,7, 8,8
    std::shuffle(deck.begin(), deck.end(), m_rng);

    const float tileSize = (area.width - (gridSize - 1) * Config::kTileGap) / gridSize;
    m_tiles.reserve(deck.size());

    std::size_t deckIndex = 0;
    for (int row = 0; row < gridSize; row++)
    {
        for (int col = 0; col < gridSize; col++)
        {
            const Rectangle bounds{
                area.x + col * (tileSize + Config::kTileGap),
                area.y + row * (tileSize + Config::kTileGap),
                tileSize,
                tileSize
            };
            m_tiles.emplace_back(bounds, deck[deckIndex++]);
        }
    }
}

void Board::Update(float deltaTime, double now, Vector2 mouse, bool clicked)
{
    if (clicked && !IsComparing())
    {
        for (std::size_t i = 0; i < m_tiles.size(); i++)
        {
            if (!m_tiles[i].Contains(mouse))
                continue;

            if (m_tiles[i].IsHidden())
                Select(i, now);

            break;//because if we landed on a tile, there is no way, we woudl land on another
        }
    }

    if (IsComparing())// means we should compare
    {
        //now, let's compare them
        if (now > m_timeOfSecondClick + Config::kRevealTime)
            ResolvePair();
    }

    const bool acceptingInput = !IsComparing() && !IsComplete();
    for (MemoryTile& tile : m_tiles)
    {
        const bool hovered = acceptingInput && tile.IsHidden() && tile.Contains(mouse);
        tile.Update(deltaTime, hovered);
    }
}

void Board::Draw(const PictureLibrary& pictures) const
{
    for (const MemoryTile& tile : m_tiles)
        tile.Draw(pictures, m_showPictures);
}

bool Board::IsComplete() const
{
    return !m_tiles.empty() && m_matchedPairs == TotalPairs();
}

bool Board::HasStarted() const
{
    return m_first.has_value() || m_moves > 0;
}

void Board::Select(std::size_t index, double now)
{
    m_tiles[index].Reveal();

    if (!m_first.has_value())//so there is no tile one just yet
    {
        m_first = index;//this was the first click
        return;
    }

    //there 's been a click before, this is the second tile
    m_second            = index;
    m_timeOfSecondClick = now;//register it was now that we clicked second time
    m_moves++;

    // Show the result right away: a red outline means the pair will flip back.
    if (m_tiles[*m_first].PairId() != m_tiles[index].PairId())
    {
        m_tiles[*m_first].MarkMismatch();
        m_tiles[index].MarkMismatch();
    }
}

void Board::ResolvePair()
{
    MemoryTile& first  = m_tiles[*m_first];
    MemoryTile& second = m_tiles[*m_second];

    if (first.PairId() == second.PairId())
    {
        first.MarkMatched();
        second.MarkMatched();
        m_matchedPairs++;
    }
    else
    {
        first.Hide();
        second.Hide();
    }

    m_first.reset();
    m_second.reset();
}
