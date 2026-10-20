#pragma once

#include <SDL2/SDL_video.h>

#include "ZunResult.hpp"
#include "graphics/GfxInterface.hpp"
#include "inttypes.hpp"

// The internal resolution EoSD uses. 640x480. I can't think of any reason anyone sane
//   would want to change this
#define GAME_WINDOW_WIDTH (640)
#define GAME_WINDOW_HEIGHT (480)

// The actual output geometry is determined at runtime from the backend's drawable and
// letterboxed to the game's 4:3 aspect ratio. GameWindow::UpdateViewport() fills these in.
extern i32 g_WindowWidth;
extern i32 g_WindowHeight;
extern i32 g_ViewportX;
extern i32 g_ViewportY;
extern i32 g_ViewportWidth;
extern i32 g_ViewportHeight;
extern f32 g_WidthResolutionScale;
extern f32 g_HeightResolutionScale;

enum RenderResult
{
    RENDER_RESULT_KEEP_RUNNING,
    RENDER_RESULT_EXIT_SUCCESS,
    RENDER_RESULT_EXIT_ERROR,
};

struct GameWindow
{
    RenderResult Render();
    static void Present();

    static void CreateGameWindow();
    static void UpdateViewport();
    static ZunResult InitD3dRendering();
    static void InitD3dDevice();

    i32 isAppClosing;
    i32 lastActiveAppValue;
    i32 isAppActive;
    u8 curFrame;
    i32 screenSaveActive;
    i32 lowPowerActive;
    i32 powerOffActive;
    u32 renderBackendIndex;
};

extern GameWindow g_GameWindow;
extern i32 g_TickCountToEffectiveFramerate;
extern double g_LastFrameTime;
extern GfxInterface *g_GfxBackend;