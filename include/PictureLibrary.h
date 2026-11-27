#pragma once

#include "raylib.h"

#include <vector>

// Owns every picture texture.
// Textures live on the GPU, so Load must run after InitWindow and Unload before CloseWindow.
class PictureLibrary
{
public:
    PictureLibrary() = default;
    ~PictureLibrary(); // safety net only, MemoryGame unloads explicitly while the window is open

    PictureLibrary(const PictureLibrary&)            = delete;
    PictureLibrary& operator=(const PictureLibrary&) = delete;

    void Load();
    void Unload();

    // Returns nullptr when the index is out of range or that picture failed to load.
    const Texture2D* Get(int index) const;

    int  LoadedCount() const { return m_loadedCount; }
    bool AllLoaded() const;

private:
    std::vector<Texture2D> m_textures;
    int                    m_loadedCount = 0;
};
