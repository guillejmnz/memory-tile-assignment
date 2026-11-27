#include "PictureLibrary.h"

#include "Config.h"

#include <string>

PictureLibrary::~PictureLibrary()
{
    Unload();
}

void PictureLibrary::Load()
{
    Unload();
    m_textures.reserve(Config::kPictureCount);

    for (int i = 1; i <= Config::kPictureCount; i++)
    {
        const std::string path = std::string(Config::kPicturePrefix) + std::to_string(i) + Config::kPictureSuffix;

        Texture2D picture{};
        if (FileExists(path.c_str()))
            picture = LoadTexture(path.c_str());

        if (picture.id == 0)
        {
            TraceLog(LOG_ERROR, "Could not load: %s", path.c_str());
        }
        else
        {
            // Pictures are usually much larger than a tile, mipmaps stop them shimmering when shrunk.
            GenTextureMipmaps(&picture);
            SetTextureFilter(picture, TEXTURE_FILTER_TRILINEAR);
            m_loadedCount++;
        }

        m_textures.push_back(picture);
    }
}

void PictureLibrary::Unload()
{
    for (const Texture2D& picture : m_textures)
    {
        if (picture.id != 0)
            UnloadTexture(picture);
    }

    m_textures.clear();
    m_loadedCount = 0;
}

const Texture2D* PictureLibrary::Get(int index) const
{
    if (index < 0 || index >= static_cast<int>(m_textures.size()))
        return nullptr;

    const Texture2D& picture = m_textures[static_cast<std::size_t>(index)];
    return picture.id != 0 ? &picture : nullptr;
}

bool PictureLibrary::AllLoaded() const
{
    return m_loadedCount == Config::kPictureCount;
}
