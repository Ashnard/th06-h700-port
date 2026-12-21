#pragma once

#include "AnmManager.hpp"
#include "ZunColor.hpp"
#include "ZunResult.hpp"
#include "inttypes.hpp"

// #include <d3d8.h>

// struct FormatInfo
//{
//     D3DFORMAT format;
//     i32 bitCount;
//     u32 alphaMask;
//     u32 redMask;
//     u32 greenMask;
//     u32 blueMask;
// };
struct TextHelper
{
    static ZunResult CreateTextBuffer();
    static void ReleaseTextBuffer();
    static void RenderTextToTexture(i32 xPos, i32 yPos, i32 spriteWidth, i32 spriteHeight, i32 fontHeight,
                                    i32 fontWidth, ZunColor textColor, ZunColor shadowColor, const char *string,
                                    TextureData *outTexture);
    // English mode only: TH08-style text (align 0 = left, 1 = centre, 2 = right). With align 2 and
    // alignReference, the text is centred under the right-aligned reference line instead.
    static bool EnglishTextAvailable();
    static bool RenderEnglishTextToTexture(i32 xPos, i32 yPos, i32 spriteWidth, ZunColor textColor,
                                           ZunColor shadowColor, const char *string, i32 align, f32 horizontalScale,
                                           TextureData *outTexture, const char *alignReference = NULL);

    TextHelper();
    ~TextHelper();
    //    bool AllocateBufferWithFallback(i32 width, i32 height, D3DFORMAT format);
    //    bool TryAllocateBuffer(i32 width, i32 height, D3DFORMAT format);
    //    FormatInfo *GetFormatInfo(D3DFORMAT format);
    //    bool ReleaseBuffer() const;
    static bool InvertAlpha(i32 x, i32 y, i32 spriteWidth, i32 fontHeight);
    //    bool CopyTextToSurface(IDirect3DSurface8 *outSurface);

    //    D3DFORMAT format;
    i32 width;
    i32 height;
    u32 imageSizeInBytes;
    i32 imageWidthInBytes;
    //    HDC hdc;
    //    HGDIOBJ gdiObj;
    //    HGDIOBJ gdiObj2;
    u8 *buffer;
};
