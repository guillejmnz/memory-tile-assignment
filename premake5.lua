-- premake5.lua
-- Builds raylib from source as a static library next to the game,
-- so nothing has to be installed globally. Run setup.bat instead of calling this directly.

local RAYLIB_DIR = "vendor/raylib"
local OUTPUT_DIR = "%{cfg.buildcfg}-%{cfg.architecture}"

if not os.isfile(RAYLIB_DIR .. "/src/raylib.h") then
    error("raylib was not found in " .. RAYLIB_DIR .. ". Run setup.bat, it downloads raylib for you.")
end

workspace "Memory"
    location "build"
    architecture "x86_64"
    configurations { "Debug", "Release" }
    startproject "Memory"
    staticruntime "Off"

    targetdir ("bin/" .. OUTPUT_DIR .. "/%{prj.name}")
    objdir ("bin-int/" .. OUTPUT_DIR .. "/%{prj.name}")

    filter "system:windows"
        systemversion "latest"

    filter "configurations:Debug"
        defines { "DEBUG" }
        runtime "Debug"
        symbols "On"

    filter "configurations:Release"
        defines { "NDEBUG" }
        runtime "Release"
        optimize "Speed"

    filter {}

-- ---------------------------------------------------------------------------
-- raylib (static library, compiled from the downloaded source)
-- ---------------------------------------------------------------------------
project "raylib"
    kind "StaticLib"
    language "C"
    warnings "Off"
    characterset "Unicode"

    files
    {
        RAYLIB_DIR .. "/src/*.c",
        RAYLIB_DIR .. "/src/*.h"
    }

    includedirs
    {
        RAYLIB_DIR .. "/src",
        RAYLIB_DIR .. "/src/external/glfw/include"
    }

    defines { "PLATFORM_DESKTOP", "GRAPHICS_API_OPENGL_33" }

    filter "system:windows"
        defines { "_CRT_SECURE_NO_WARNINGS", "_WINSOCK_DEPRECATED_NO_WARNINGS" }

    filter {}

-- ---------------------------------------------------------------------------
-- Memory (the game)
-- ---------------------------------------------------------------------------
project "Memory"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"
    warnings "Extra"

    -- F5 in Visual Studio runs from the repo root, so resources/ is found.
    debugdir "."

    files
    {
        "include/**.h",
        "src/**.cpp"
    }

    vpaths
    {
        ["Header Files"] = "include/**.h",
        ["Source Files"] = "src/**.cpp"
    }

    includedirs
    {
        "include",
        RAYLIB_DIR .. "/src"
    }

    -- Link raylib by file name so it is searched before the Windows default libraries.
    -- user32.lib also exports a function named CloseWindow; if user32 is searched first,
    -- the linker sees two definitions (LNK2005).
    dependson { "raylib" }
    libdirs { "bin/" .. OUTPUT_DIR .. "/raylib" }
    links { "raylib.lib" }

    filter "system:windows"
        links { "winmm", "gdi32", "opengl32" }
        defines { "_CRT_SECURE_NO_WARNINGS" }

    -- Release has no console window. mainCRTStartup keeps the normal int main() entry point.
    filter "configurations:Release"
        kind "WindowedApp"
        entrypoint "mainCRTStartup"

    filter {}

    -- Copy resources next to the .exe so it also runs when launched by double click.
    if os.isdir("resources") then
        local resourcesDir = path.translate(path.getabsolute("resources"), "\\")
        filter "action:vs*"
            postbuildcommands { 'xcopy /E /I /Y /Q "' .. resourcesDir .. '" "$(TargetDir)resources"' }
        filter {}
    end
