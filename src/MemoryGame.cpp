#include "MemoryGame.h"

#include "Config.h"
#include "Ui.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float kCenterX = Config::kWindowSize * 0.5f;

    const char* FormatTime(float seconds)
    {
        const int total = static_cast<int>(seconds);
        return TextFormat("%02d:%02d", total / 60, total % 60);
    }

    void DrawTitle(const char* subtitle)
    {
        Ui::TextCentered("MEMORY", { kCenterX, 180.0f }, 88.0f, Palette::Accent);
        Ui::TextCentered(subtitle, { kCenterX, 250.0f }, 22.0f, Palette::TextMuted);
    }

    void DrawStat(const char* label, const char* value, float centerX, float top)
    {
        Ui::TextCentered(label, { centerX, top + 14.0f }, 14.0f, Palette::TextMuted);
        Ui::TextCentered(value, { centerX, top + 40.0f }, 28.0f, Palette::TextPrimary);
    }
}

// ---------------------------------------------------------------------------
// Lifecycle
// ---------------------------------------------------------------------------

void MemoryGame::Run()
{
    Init();

    while (!WindowShouldClose())
    {
        Update(GetFrameTime());

        BeginDrawing();
        Draw();
        EndDrawing();
    }

    Shutdown();
}

void MemoryGame::Init()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(Config::kWindowSize, Config::kWindowSize, Config::kWindowTitle);
    SetTargetFPS(Config::kTargetFps);

    Ui::LoadAssets();
    m_pictures.Load();
}

void MemoryGame::Shutdown()
{
    // GPU resources must be released while the OpenGL context still exists.
    m_pictures.Unload();
    Ui::UnloadAssets();
    CloseWindow();
}

// ---------------------------------------------------------------------------
// Update
// ---------------------------------------------------------------------------

void MemoryGame::Update(float deltaTime)
{
    switch (m_screen)
    {
    case Screen::ChooseMode: UpdateChooseMode();       break;
    case Screen::ChooseGrid: UpdateChooseGrid();       break;
    case Screen::Playing:    UpdatePlaying(deltaTime); break;
    }
}

void MemoryGame::UpdateChooseMode()
{
    if (IsKeyPressed(KEY_N) || Ui::IsClicked(MenuButton(0)))
    {
        m_showPictures = false;
        m_screen       = Screen::ChooseGrid;
    }
    else if (IsKeyPressed(KEY_P) || Ui::IsClicked(MenuButton(1)))
    {
        m_showPictures = true;
        m_screen       = Screen::ChooseGrid;
    }
}

void MemoryGame::UpdateChooseGrid()
{
    for (int i = 0; i < static_cast<int>(Config::kGridSizes.size()); i++)
    {
        const bool keyPressed = IsKeyPressed(KEY_ONE + i) || IsKeyPressed(KEY_KP_1 + i);
        if (keyPressed || Ui::IsClicked(MenuButton(i)))
        {
            StartGame(Config::kGridSizes[static_cast<std::size_t>(i)]);
            return;
        }
    }

    if (IsKeyPressed(KEY_BACKSPACE) || Ui::IsClicked(BackButton()))
        m_screen = Screen::ChooseMode;
}

void MemoryGame::UpdatePlaying(float deltaTime)
{
    if (IsKeyPressed(KEY_R))
    {
        StartGame(m_gridSize);
        return;
    }

    if (IsKeyPressed(KEY_M))
    {
        ReturnToMenu();
        return;
    }

    const bool complete = m_board.IsComplete();
    if (complete)
    {
        if (Ui::IsClicked(WinButton(0)))
        {
            StartGame(m_gridSize);
            return;
        }

        if (Ui::IsClicked(WinButton(1)))
        {
            ReturnToMenu();
            return;
        }
    }

    // The board keeps updating after a win so the last animations finish, it just ignores clicks.
    const bool clicked = !complete && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    m_board.Update(deltaTime, GetTime(), GetMousePosition(), clicked);

    if (m_board.HasStarted() && !m_board.IsComplete())
        m_elapsed += deltaTime;
}

void MemoryGame::StartGame(int gridSize)
{
    m_gridSize = gridSize;
    m_elapsed  = 0.0f;
    m_board.Deal(gridSize, m_showPictures, BoardArea());
    m_screen = Screen::Playing;
}

void MemoryGame::ReturnToMenu()
{
    m_screen = Screen::ChooseMode;
}

// ---------------------------------------------------------------------------
// Draw
// ---------------------------------------------------------------------------

void MemoryGame::Draw() const
{
    Ui::DrawBackground();

    switch (m_screen)
    {
    case Screen::ChooseMode: DrawChooseMode(); break;
    case Screen::ChooseGrid: DrawChooseGrid(); break;
    case Screen::Playing:    DrawPlaying();    break;
    }
}

void MemoryGame::DrawChooseMode() const
{
    DrawTitle("Flip two tiles at a time and find every pair");

    Ui::TextCentered("Choose how to play", { kCenterX, 340.0f }, 30.0f, Palette::TextPrimary);
    Ui::DrawButton(MenuButton(0), "Numbers", "N");
    Ui::DrawButton(MenuButton(1), "Pictures", "P");

    if (!m_pictures.AllLoaded())
    {
        const char* warning = TextFormat("%d of %d pictures loaded, missing ones will show numbers",
                                         m_pictures.LoadedCount(), Config::kPictureCount);
        Ui::TextCentered(warning, { kCenterX, 740.0f }, 18.0f, Palette::Mismatch);
    }

    Ui::TextCentered("Esc  quit", { kCenterX, 780.0f }, 16.0f, Palette::TextMuted);
}

void MemoryGame::DrawChooseGrid() const
{
    DrawTitle(m_showPictures ? "Pictures mode" : "Numbers mode");

    Ui::TextCentered("Choose your grid size", { kCenterX, 340.0f }, 30.0f, Palette::TextPrimary);

    for (int i = 0; i < static_cast<int>(Config::kGridSizes.size()); i++)
    {
        const int   size  = Config::kGridSizes[static_cast<std::size_t>(i)];
        const char* label = TextFormat("%d x %d", size, size);
        const char* key   = TextFormat("%d", i + 1);
        Ui::DrawButton(MenuButton(i), label, key);
    }

    Ui::DrawButton(BackButton(), "Back", "Bksp");
}

void MemoryGame::DrawPlaying() const
{
    DrawHud();
    m_board.Draw(m_pictures);

    if (m_board.IsComplete())
        DrawWinOverlay();
}

void MemoryGame::DrawHud() const
{
    const Rectangle area = BoardArea();
    const Rectangle panel{ area.x, 18.0f, area.width, 60.0f };
    Ui::DrawPanel(panel, Palette::Panel);

    const float third = panel.width / 3.0f;
    DrawStat("MOVES", TextFormat("%d", m_board.Moves()), panel.x + third * 0.5f, panel.y);
    DrawStat("PAIRS", TextFormat("%d / %d", m_board.MatchedPairs(), m_board.TotalPairs()), panel.x + third * 1.5f, panel.y);
    DrawStat("TIME", FormatTime(m_elapsed), panel.x + third * 2.5f, panel.y);

    Ui::TextCentered("R  restart      M  menu      Esc  quit",
                     { kCenterX, area.y + area.height + 20.0f }, 16.0f, Palette::TextMuted);
}

void MemoryGame::DrawWinOverlay() const
{
    const float window = static_cast<float>(Config::kWindowSize);
    DrawRectangleRec({ 0.0f, 0.0f, window, window }, Palette::Overlay);

    const Rectangle panel{ 150.0f, 240.0f, 500.0f, 320.0f };
    Ui::DrawPanel(panel, Palette::PanelSolid);

    // A gentle pulse so the win screen does not feel static.
    const float pulse = 1.0f + 0.04f * std::sin(static_cast<float>(GetTime()) * 3.0f);
    Ui::TextCentered("YOU WIN!", { kCenterX, 310.0f }, 64.0f * pulse, Palette::Accent);

    const char* summary = TextFormat("%d pairs in %d moves", m_board.TotalPairs(), m_board.Moves());
    Ui::TextCentered(summary, { kCenterX, 380.0f }, 24.0f, Palette::TextPrimary);
    Ui::TextCentered(TextFormat("Time  %s", FormatTime(m_elapsed)), { kCenterX, 414.0f }, 22.0f, Palette::TextMuted);

    Ui::DrawButton(WinButton(0), "Play again", "R");
    Ui::DrawButton(WinButton(1), "Menu", "M");
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

Rectangle MemoryGame::BoardArea()
{
    // The largest square that fits below the HUD while keeping the side and bottom margins.
    const float window    = static_cast<float>(Config::kWindowSize);
    const float maxWidth  = window - 2.0f * Config::kBoardMargin;
    const float maxHeight = window - Config::kHudHeight - Config::kBoardMargin;
    const float size      = std::min(maxWidth, maxHeight);

    return { (window - size) * 0.5f, Config::kHudHeight, size, size };
}

Rectangle MemoryGame::MenuButton(int index)
{
    constexpr float width  = 360.0f;
    constexpr float height = 64.0f;
    constexpr float top    = 390.0f;
    constexpr float step   = 84.0f;

    return { kCenterX - width * 0.5f, top + index * step, width, height };
}

Rectangle MemoryGame::BackButton()
{
    constexpr float width = 180.0f;
    return { kCenterX - width * 0.5f, 670.0f, width, 48.0f };
}

Rectangle MemoryGame::WinButton(int index)
{
    constexpr float width = 215.0f;
    return { 175.0f + index * 235.0f, 470.0f, width, 58.0f };
}
