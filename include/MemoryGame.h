#pragma once

#include "Board.h"
#include "PictureLibrary.h"
#include "raylib.h"

// Owns the window, the screens and the main loop.
class MemoryGame
{
public:
    void Run();//the raylib stuf

private:
    enum class Screen
    {
        ChooseMode,
        ChooseGrid,
        Playing
    };

    void Init();
    void Shutdown();

    void Update(float deltaTime);
    void UpdateChooseMode();
    void UpdateChooseGrid();
    void UpdatePlaying(float deltaTime);

    void Draw() const;
    void DrawChooseMode() const;
    void DrawChooseGrid() const;
    void DrawPlaying() const;
    void DrawHud() const;
    void DrawWinOverlay() const;

    void StartGame(int gridSize);
    void ReturnToMenu();

    static Rectangle BoardArea();
    static Rectangle MenuButton(int index);
    static Rectangle BackButton();
    static Rectangle WinButton(int index);

    PictureLibrary m_pictures;
    Board          m_board;
    Screen         m_screen       = Screen::ChooseMode;
    bool           m_showPictures = false;
    int            m_gridSize     = 4;
    float          m_elapsed      = 0.0f;
};
