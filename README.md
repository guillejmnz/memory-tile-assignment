# Memory

<p align="center">
  <img src="render/render.gif" alt="Memory gameplay: choosing a mode, flipping tiles, matching pairs and winning" width="600">
</p>

<p align="center">
  <b>A tile matching memory game written in C++17 with raylib.</b><br>
  Flip two tiles at a time, remember what you saw, and clear the board in as few moves as you can.
</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="raylib 5.5" src="https://img.shields.io/badge/raylib-5.5-black">
  <img alt="Premake 5" src="https://img.shields.io/badge/build-Premake%205-orange">
  <img alt="Platform Windows" src="https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white">
</p>

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [How to Play](#how-to-play)
- [Controls](#controls)
- [Getting Started](#getting-started)
  - [Requirements](#requirements)
  - [Quick Start](#quick-start)
  - [What setup.bat Does](#what-setupbat-does)
  - [Choosing a Visual Studio Version](#choosing-a-visual-studio-version)
  - [Running Outside Visual Studio](#running-outside-visual-studio)
  - [Starting Over](#starting-over)
- [Project Structure](#project-structure)
- [Architecture](#architecture)
  - [Class Overview](#class-overview)
  - [Ownership](#ownership)
  - [Frame Loop](#frame-loop)
  - [Screen Flow](#screen-flow)
  - [Tile Lifecycle](#tile-lifecycle)
  - [Pair Resolution](#pair-resolution)
  - [Layout Math](#layout-math)
  - [Flip Animation](#flip-animation)
  - [Rendering Quality](#rendering-quality)
- [Configuration](#configuration)
- [Assets](#assets)
- [Build System](#build-system)
- [Changes from the Original Assignment Code](#changes-from-the-original-assignment-code)
- [Troubleshooting](#troubleshooting)
- [Credits and License](#credits-and-license)

---

## Overview

Memory is a classic concentration game in an 800 x 800 window. Every tile has exactly one partner somewhere on the board. You flip two tiles per move: if they match they stay face up, if not they turn back over. Clear the board to win.

The project started as a single class college assignment and has been restructured into small, focused classes with a clean `main.cpp`, a separate `include/` and `src/` layout, and a one click build that downloads and compiles raylib for you.

## Features

- **Two modes:** numbers, or 18 pictures loaded from `resources/`
- **Three board sizes:** 2 x 2 (2 pairs), 4 x 4 (8 pairs), 6 x 6 (18 pairs)
- **Animated cards:** 3D style flip, hover lift, soft drop shadows
- **Instant feedback:** a wrong pair gets a red outline while it is shown, a matched pair turns green
- **HUD:** moves, pairs found and a timer that starts on your first click
- **Win screen:** final moves and time, with Play again and Menu buttons
- **Mouse and keyboard:** every menu action has both a button and a shortcut
- **Graceful fallbacks:** a missing picture shows its number, a missing font falls back to raylib's built in font
- **Zero install build:** raylib is fetched as source and built inside the solution

## How to Play

1. Choose **Numbers** or **Pictures**.
2. Choose a grid size.
3. Click a tile to flip it, then click a second tile.
4. **Match:** both tiles turn green and stay face up.
   **No match:** both get a red outline, then flip back after a moment.
5. While two tiles are face up the board ignores clicks, so take that moment to memorise them.
6. Find every pair to win. Fewer moves and a lower time is better.

## Controls

| Screen      | Input                    | Action                          |
|-------------|--------------------------|---------------------------------|
| Mode menu   | `N` or click Numbers     | Play with numbers               |
| Mode menu   | `P` or click Pictures    | Play with pictures              |
| Grid menu   | `1` / `2` / `3` or click | 2 x 2 / 4 x 4 / 6 x 6           |
| Grid menu   | `Backspace` or click     | Back to the mode menu           |
| In game     | Left mouse button        | Flip a tile                     |
| In game     | `R`                      | Restart with the same settings  |
| In game     | `M`                      | Back to the mode menu           |
| Win screen  | `R` or click Play again  | New board, same settings        |
| Win screen  | `M` or click Menu        | Back to the mode menu           |
| Anywhere    | `Esc`                    | Quit                            |

Number keys on the numpad work in the grid menu as well.

## Getting Started

### Requirements

| Requirement   | Notes                                                                          |
|---------------|--------------------------------------------------------------------------------|
| Windows 10/11 | PowerShell and `xcopy` are used by the setup and build steps                   |
| Visual Studio | 2022 or 2026 with the **Desktop development with C++** workload                |
| premake5      | On your `PATH`, or `premake5.exe` copied into `vendor/premake/`                |
| Internet      | First run only, to download the raylib source (about 30 MB)                    |

raylib does **not** need to be installed anywhere. It is downloaded into `vendor/raylib` and compiled as a project in the solution.

### Quick Start

```
1. Double click setup.bat
2. Wait for Visual Studio to open
3. Press F5
```

The first build compiles raylib as well, so it takes longer than later builds.

### What setup.bat Does

1. **Finds premake5.** It checks `vendor/premake/premake5.exe` first, then your `PATH`.
2. **Gets raylib.** If `vendor/raylib/src/raylib.h` is missing, it downloads the raylib 5.5 source zip from GitHub, unpacks it into `vendor/raylib`, and removes the temporary files. If raylib is already there, this step is skipped.
3. **Detects Visual Studio.** It asks `vswhere.exe` (installed with Visual Studio) for the newest install that has the C++ tools.
4. **Generates the solution** into `build/` with premake.
5. **Opens the solution** in Visual Studio.

If any step fails, the window stays open with a message explaining what to fix.

### Choosing a Visual Studio Version

Detection works from the Visual Studio major version:

| Visual Studio | Major version | premake action |
|---------------|---------------|----------------|
| 2026          | 18            | `vs2026`       |
| 2022          | 17            | `vs2022`       |
| 2019          | 16            | `vs2019`       |

If your premake5 is too old to know `vs2026`, the script falls back to `vs2022` project files. Visual Studio 2026 opens those and may ask to retarget; accept it.

To skip detection, pass the action yourself:

```
setup.bat vs2022
setup.bat vs2026
```

### Running Outside Visual Studio

Executables are written to:

```
bin/Debug-x86_64/Memory/Memory.exe
bin/Release-x86_64/Memory/Memory.exe
```

After every build, `resources/` is copied next to the executable, so you can double click it directly or zip that folder and share it.

- **Debug** opens a console window that shows raylib's log output (texture loading, errors).
- **Release** has no console window and is compiled with optimisations.

### Starting Over

| To do this                        | Delete                              | Then              |
|-----------------------------------|-------------------------------------|-------------------|
| Regenerate the solution           | `build/`                            | Run `setup.bat`   |
| Do a fully clean build            | `build/`, `bin/`, `bin-int/`        | Run `setup.bat`   |
| Download raylib again             | `vendor/raylib/`                    | Run `setup.bat`   |

Re-run `setup.bat` any time you add or remove source files, so the solution picks them up.

## Project Structure

```
Memory/
|-- include/                    Public headers
|   |-- Config.h                Every constant: sizes, timings, colors, paths
|   |-- Ui.h                    Font, text, panels, buttons, color and easing helpers
|   |-- PictureLibrary.h        Loads and owns the picture textures
|   |-- MemoryTile.h            A single card: state, animation, drawing
|   |-- Board.h                 The grid and the rules of the game
|   `-- MemoryGame.h            Window, screens and the main loop
|-- src/
|   |-- main.cpp                Creates MemoryGame and runs it
|   |-- Ui.cpp
|   |-- PictureLibrary.cpp
|   |-- MemoryTile.cpp
|   |-- Board.cpp
|   `-- MemoryGame.cpp
|-- resources/
|   |-- pictures1.png ... pictures18.png
|   `-- fonts/font.ttf          Optional custom font
|-- render/
|   `-- render.gif              Gameplay recording shown at the top of this README
|-- vendor/                     Created by setup.bat
|   |-- raylib/                 raylib source
|   `-- premake/                Optional local premake5.exe
|-- build/                      Generated solution and project files
|-- bin/                        Built executables and libraries
|-- bin-int/                    Intermediate object files
|-- premake5.lua                Build description
|-- setup.bat                   One click setup
|-- .gitignore
`-- README.md
```

`build/`, `bin/`, `bin-int/` and `vendor/raylib/` are generated and are listed in `.gitignore`.

## Architecture

### Class Overview

| Type             | Files                             | Responsibility                                                                                   |
|------------------|-----------------------------------|--------------------------------------------------------------------------------------------------|
| `MemoryGame`     | `MemoryGame.h` / `.cpp`           | Opens and closes the window, runs the loop, owns the current screen, the HUD and the win overlay |
| `Board`          | `Board.h` / `.cpp`                | Deals and shuffles tiles, handles clicks, compares pairs, counts moves and matches               |
| `MemoryTile`     | `MemoryTile.h` / `.cpp`           | Stores one tile's state, animates its flip and hover, draws its back or face                     |
| `PictureLibrary` | `PictureLibrary.h` / `.cpp`       | Loads the 18 picture textures, reports missing ones, frees them on shutdown                      |
| `Ui`             | `Ui.h` / `.cpp` (namespace)       | Loads the font, draws text, panels, buttons and the background, plus color and easing helpers    |
| `Config`         | `Config.h` (namespace)            | Every tunable constant and the color `Palette`                                                   |

Each class has one job. `main.cpp` only creates `MemoryGame` and calls `Run()`.

### Ownership

```
main()
 `-- MemoryGame
      |-- PictureLibrary         owns 18 Texture2D on the GPU
      |-- Board
      |    `-- std::vector<MemoryTile>
      `-- (uses) Ui              owns the Font for the whole program
```

GPU resources (textures, the font) need a live OpenGL context. `MemoryGame::Init()` loads them after `InitWindow()`, and `MemoryGame::Shutdown()` frees them before `CloseWindow()`. `PictureLibrary` also unloads in its destructor as a safety net, but by then the list is already empty.

### Frame Loop

```
Init()
while the window is open:
    Update(deltaTime)    read input, apply rules, advance animations
    BeginDrawing()
    Draw()               background, then the current screen
    EndDrawing()
Shutdown()
```

`Update` and `Draw` are separate, and every `Draw` function is `const`, so drawing can never change game state.

### Screen Flow

```
               N / P                  1 / 2 / 3
 [ChooseMode] -------> [ChooseGrid] -------------> [Playing]
      ^                     |                        |   ^
      |      Backspace      |                        |   | R (new deal,
      +---------------------+                        |   |  same settings)
      |                                              +---+
      |                   M                          |
      +----------------------------------------------+
```

The win screen is an overlay on top of `Playing`, not a separate screen. That way the finished board stays visible behind it.

### Tile Lifecycle

```
           click                 pair matches
 [Hidden] -------> [Flipped] -------------------> [Matched]
    ^                  |
    |   no match,      |
    +------------------+
      after the reveal time
```

`MemoryTileStatus` has three values: `Hidden`, `Flipped` and `Matched`. A separate `mismatch` flag draws the red outline while a wrong pair is on show.

### Pair Resolution

1. First click: the tile is revealed and its index is stored in `m_first`.
2. Second click: the tile is revealed, its index goes into `m_second`, the time is recorded and the move counter goes up.
3. If the two `pairId`s differ, both tiles are marked as a mismatch straight away.
4. While `m_second` holds a value, clicks are ignored.
5. Once `kRevealTime` seconds have passed, the pair is resolved: matched tiles turn green and stay, mismatched tiles flip back.

Tiles are tracked by index into the vector, not by pointer, so nothing can dangle if the vector changes.

### Layout Math

The board is the largest square that fits below the HUD while keeping a margin on the sides and bottom:

```
board size = min(800 - 2 * 40, 800 - 96 - 40) = 664
board x    = (800 - 664) / 2                  = 68
board y    = 96                               (height of the HUD band)

tile size  = (664 - (n - 1) * 16) / n
```

| Grid  | Pairs | Tile size (px) |
|-------|-------|----------------|
| 2 x 2 | 2     | 324            |
| 4 x 4 | 8     | 154            |
| 6 x 6 | 18    | about 97       |

Numbers and the `?` on the card back scale with the tile (42% of tile height), so every grid size stays readable.

### Flip Animation

Each tile stores a `flip` value from 0 (back showing) to 1 (face showing). Every frame it moves toward its target at `1 / kFlipDuration` per second, so a full turn takes `kFlipDuration` seconds.

```
eased  = EaseInOutCubic(flip)
squash = | 1 - 2 * eased |       1 -> 0 -> 1 across the turn
faceUp = eased > 0.5
```

The card is drawn `squash` times its normal width, centred on the tile. At the halfway point it is edge on, and after that the other side is drawn. Pictures are squashed through `DrawTexturePro`; text cannot be squashed horizontally, so it fades out as the card turns edge on and fades back in afterwards.

Hover works the same way with its own value from 0 to 1: the tile lifts by up to `kHoverLift` pixels and its color blends toward a lighter shade.

### Rendering Quality

- **4x MSAA** smooths the rounded corners of tiles, panels and buttons.
- **VSync** removes tearing.
- **Mipmapped, trilinear filtered textures** keep large pictures smooth when shrunk to tile size.
- **A 96 px font atlas with mipmaps** keeps text sharp from 14 px labels up to the 88 px title.
- **Pixel snapped text** avoids blurry glyph edges.

## Configuration

Everything you might want to tweak lives in `include/Config.h`.

| Constant          | Default                 | Effect                                                   |
|-------------------|-------------------------|----------------------------------------------------------|
| `kWindowSize`     | `800`                   | Window width and height                                  |
| `kTargetFps`      | `60`                    | Frame rate cap                                           |
| `kHudHeight`      | `96`                    | Height of the band above the board                       |
| `kBoardMargin`    | `40`                    | Space around the board                                   |
| `kTileGap`        | `16`                    | Space between tiles                                      |
| `kTileRoundness`  | `0.18`                  | Corner rounding of tiles (0 is square)                   |
| `kHoverLift`      | `5`                     | How far a hovered tile rises, in pixels                  |
| `kRevealTime`     | `0.8`                   | Seconds a picked pair stays face up                      |
| `kFlipDuration`   | `0.25`                  | Seconds for one full card turn                           |
| `kHoverSpeed`     | `10`                    | How fast the hover effect blends in and out              |
| `kGridSizes`      | `{ 2, 4, 6 }`           | Grids offered in the menu (each must be even)            |
| `kPictureCount`   | `18`                    | Number of pictures loaded                                |
| `kFontPaths`      | custom, then Segoe UI   | Font search order                                        |

All colors are in the `Palette` namespace in the same file. A `static_assert` stops the build if the largest grid needs more pictures than `kPictureCount`.

## Assets

### Pictures

Picture mode loads:

```
resources/pictures1.png
resources/pictures2.png
...
resources/pictures18.png
```

- Any size and aspect ratio works. Images are scaled to fit inside the tile with padding and keep their proportions.
- The 6 x 6 grid needs all 18. Smaller grids pick a random subset each game.
- If a file is missing, the mode menu shows how many loaded, and those pairs show their number instead of an image.

### Font

The first font found is used:

1. `resources/fonts/font.ttf`
2. `C:/Windows/Fonts/segoeuib.ttf` (Segoe UI Bold, present on every Windows install)
3. raylib's built in font

To use your own, drop any `.ttf` file into `resources/fonts/` and name it `font.ttf`.

### README Recording

The animation at the top of this file is `render/render.gif`. Replace it with a new recording at the same path to update it.

## Build System

The solution is generated by **Premake 5** from `premake5.lua`. It contains two projects.

**raylib** (static library, C)

- Compiled from `vendor/raylib/src/*.c`
- Defines `PLATFORM_DESKTOP` and `GRAPHICS_API_OPENGL_33`
- Warnings are switched off since this is third party code

**Memory** (the game, C++17)

- Compiles everything in `include/` and `src/`
- Links `raylib`, `winmm`, `gdi32`, `opengl32`, `user32`, `shell32`
- Builds with extra warnings enabled
- Debug: console application with debug symbols
- Release: windowed application with optimisations; `mainCRTStartup` keeps the normal `int main()` entry point
- The Visual Studio debugger runs from the project root, so `resources/` is found when you press F5
- A post build step copies `resources/` next to the `.exe`

Both projects use the dynamic C runtime in matching Debug and Release flavours, so there are no runtime library mismatches when linking.

### raylib Version

The setup script is pinned to **raylib 5.5**, because the source file list in `premake5.lua` and the raylib functions used by the game were written against that release. raylib 6.0 has been released. To try it:

1. Change `RAYLIB_VERSION` at the top of `setup.bat`.
2. Delete `vendor/raylib/`.
3. Run `setup.bat`.

Some raylib function names or signatures may need updating after a major version change.

## Changes from the Original Assignment Code

The original version was a working single class game. These issues were fixed while restructuring it.

| #  | Original                                                                      | Problem                                                                     | Now                                                         |
|----|-------------------------------------------------------------------------------|-----------------------------------------------------------------------------|-------------------------------------------------------------|
| 1  | Headers without include guards                                                | Including a header twice in one file redefines the class                    | `#pragma once` in every header                              |
| 2  | `using namespace std;` in `Memory.h`                                          | Leaks into every file that includes the header                              | Removed, names are qualified                                |
| 3  | `#define WAIT_TIME` and `#define GAP` inside the class                        | Macros ignore class scope and have no type                                  | Typed `constexpr` values in `Config.h`                      |
| 4  | `tile1` / `tile2` as raw pointers into a `std::vector`                        | Pointers dangle if the vector reallocates                                   | `std::optional<std::size_t>` indices                        |
| 5  | `float timeOfSecondClick` storing `GetTime()`                                 | `GetTime()` returns `double`, precision is lost                             | `double`                                                    |
| 6  | `if (status != Hidden) break; { }`                                            | Empty block and indentation made unconditional code look conditional        | Rewritten as a clear `continue` / `break`                   |
| 7  | Loop variables `c` and `r`                                                    | `c` actually drove the rows                                                 | `row` and `col`                                             |
| 8  | `std::min` in `MemoryTile.h` without `<algorithm>`                            | Compiled only because of include order elsewhere                            | Correct includes in every file                              |
| 9  | `int i < tiles.size()`                                                        | Signed / unsigned comparison                                                | `std::size_t` indices                                       |
| 10 | Float coordinates passed to `DrawText`                                        | Silently truncated to `int`                                                 | `DrawTextEx` with float positions, snapped to whole pixels  |
| 11 | Failed picture loads stayed in the list                                       | That pair drew nothing and could not be told apart                          | Falls back to the number, menu warns how many loaded        |
| 12 | `MOUSE_LEFT_BUTTON`                                                           | Deprecated raylib alias                                                     | `MOUSE_BUTTON_LEFT`                                         |
| 13 | `resources/` found only with the right working directory                      | Pictures failed to load depending on how the game was launched              | Debug directory set, resources copied next to the `.exe`    |
| 14 | No restart or menu after winning                                              | The game had to be closed to play again                                     | `R`, `M` and win screen buttons                             |
| 15 | Unused `<cstdlib>` and `<iostream>`, empty `MemoryTile.cpp`, logic in header  | Slower builds, unclear structure                                            | Implementation in `.cpp` files, only needed includes        |
| 16 | Menu text at hard coded x positions                                           | Not centred, breaks if text changes                                         | Measured and centred                                        |

The original comments were carried over into the matching places in the new code.

## Troubleshooting

| Symptom                                                    | Fix                                                                                                    |
|------------------------------------------------------------|--------------------------------------------------------------------------------------------------------|
| `premake5 was not found`                                   | Add premake's folder to `PATH`, or copy `premake5.exe` into `vendor/premake/`                          |
| raylib download fails                                      | Check your connection or proxy and run `setup.bat` again; partial downloads are cleaned up             |
| `raylib was not found in vendor/raylib`                    | You ran premake directly. Run `setup.bat` instead                                                      |
| Link errors mentioning raylib symbols                      | Delete `vendor/raylib/`, `build/`, `bin/`, `bin-int/` and run `setup.bat` again                        |
| Visual Studio asks to retarget the projects                | Accept it. This happens when vs2022 files are opened in Visual Studio 2026                             |
| Menu says some pictures did not load                       | Check the names are exactly `pictures1.png` to `pictures18.png` inside `resources/`                    |
| Pictures load in Visual Studio but not from the `.exe`     | Rebuild once so the post build step copies `resources/` next to the `.exe`                             |
| Text looks pixelated                                       | No `.ttf` was found and raylib's built in font is in use; add `resources/fonts/font.ttf`               |
| New source files do not show up in Visual Studio           | Run `setup.bat` again so premake regenerates the projects                                              |

## Credits and License

- Built as a course assignment for the Bachelor of Science in Game Programming at LaSalle College Vancouver.
- [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors, used under the zlib/libpng license.
- [Premake](https://premake.github.io/) for project generation, BSD 3-Clause license.
