#include "Viewport.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>

static bool near(f32 a, f32 b)
{
    return std::fabs(a - b) < 0.001f;
}

static void check(i32 w, i32 h, i32 x, i32 y, i32 vw, i32 vh, f32 sx, f32 sy)
{
    const ViewportGeometry g = CalculateGameViewport(w, h);
    std::printf("%4dx%-4d -> viewport %3d,%3d %3dx%-3d scale %.3f,%.3f\n", w, h, g.x, g.y, g.width, g.height, g.scaleX,
                g.scaleY);
    assert(g.x == x);
    assert(g.y == y);
    assert(g.width == vw);
    assert(g.height == vh);
    assert(near(g.scaleX, sx));
    assert(near(g.scaleY, sy));
}

int main()
{
    check(640, 480, 0, 0, 640, 480, 1.0f, 1.0f);          // native 4:3
    check(720, 480, 40, 0, 640, 480, 1.0f, 1.0f);        // RG34XX 3:2, pillarbox
    check(720, 720, 0, 90, 720, 540, 1.125f, 1.125f);    // RG CubeXX 1:1, letterbox
    check(1280, 720, 160, 0, 960, 720, 1.5f, 1.5f);      // Switch-like 16:9
    check(800, 600, 0, 0, 800, 600, 1.25f, 1.25f);       // 4:3 scaled
    check(1024, 600, 112, 0, 800, 600, 1.25f, 1.25f);    // 1024x600, pillarbox
    check(480, 640, 0, 140, 480, 360, 0.75f, 0.75f);     // portrait, letterbox
    check(0, 0, 0, 0, 640, 480, 1.0f, 1.0f);             // fallback
    std::puts("viewport tests passed");
    return 0;
}
