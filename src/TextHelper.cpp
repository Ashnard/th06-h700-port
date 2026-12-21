#include "TextHelper.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "GameWindow.hpp"
#include "Supervisor.hpp"
#include "i18n.hpp"

#include "thirdparty/sjis_converter.h"

#include <SDL2/SDL_ttf.h>
#include <algorithm>
#include <cmath>
#include <cstring>

static TTF_Font *g_Font;
// English text uses the same face and size as the TH07/TH08 H700 ports: bold
// MS Gothic when the user supplies it, otherwise the bundled Noto Sans JP, at
// a fixed 26 px rendered at 2x and scaled into the 16-row text slot.
static TTF_Font *g_EnglishFont;

#define ENGLISH_FONT_PIXEL_SIZE 26

TextHelper::TextHelper()
{
    //    this->format = (D3DFORMAT)-1;
    //    this->width = 0;
    //    this->height = 0;
    //    this->hdc = 0;
    //    this->gdiObj2 = 0;
    //    this->gdiObj = 0;
    //    this->buffer = NULL;
}

TextHelper::~TextHelper()
{
    if (g_EnglishFont != NULL)
    {
        TTF_CloseFont(g_EnglishFont);
        g_EnglishFont = NULL;
    }
    if (g_Font != NULL)
    {
        TTF_CloseFont(g_Font);
        g_Font = NULL;
    }
    TTF_Quit();
}
#define TEXT_BUFFER_HEIGHT 64

// Extended to initialize all globals for text helper
ZunResult TextHelper::CreateTextBuffer()
{
    TTF_Init();

    // Primary font is MSゴシック, which is nonfree and has to be taken from a Windows install
    // Fallback is Noto Sans Regular (JP) which is redistributable
    if ((g_Font = TTF_OpenFont(TH_PRIMARY_FONT_FILENAME, 10), g_Font == NULL) &&
        (std::printf("%s\n", TTF_GetError()), g_Font = TTF_OpenFont(TH_FALLBACK_FONT_FILENAME, 10), g_Font == NULL))
    {
        std::printf("%s\n", TTF_GetError());

        g_GameErrorContext.Fatal(TH_ERR_FONTS_NOT_FOUND);
        return ZUN_ERROR;
    }

    // FileSystem::EnglishActive() only turns true after the first override is loaded,
    // so detect the English tree directly.
    FILE *englishMarker = FileSystem::FopenUTF8("english/msg1.dat", "rb");
    if (englishMarker != NULL)
    {
        std::fclose(englishMarker);
        if ((g_EnglishFont = TTF_OpenFont(TH_PRIMARY_FONT_FILENAME, ENGLISH_FONT_PIXEL_SIZE)) == NULL)
        {
            g_EnglishFont = TTF_OpenFont(TH_FALLBACK_FONT_FILENAME, ENGLISH_FONT_PIXEL_SIZE);
        }
        if (g_EnglishFont != NULL)
        {
            TTF_SetFontStyle(g_EnglishFont, TTF_STYLE_BOLD);
        }
    }

    g_TextBufferSurface =
        SDL_CreateRGBSurfaceWithFormat(0, GAME_WINDOW_WIDTH, TEXT_BUFFER_HEIGHT, 32, SDL_PIXELFORMAT_RGBA32);

    SDL_SetSurfaceBlendMode(g_TextBufferSurface, SDL_BLENDMODE_NONE);

    return ZUN_SUCCESS;
}

bool TextHelper::InvertAlpha(i32 x, i32 y, i32 spriteWidth, i32 fontHeight)
{
    u8 *bufferCursor;
    i32 gradientArea;
    i32 i = 0;

    gradientArea = spriteWidth * fontHeight;

    SDL_LockSurface(g_TextBufferSurface);

    // In D3D EoSD this function mostly inverts the alpha, but on A1R5G5B5 surfaces specifically it also
    //   creates a gradient. D3D EoSD will always attempt to create an A1R5G5B5 surface for the text buffer,
    //   will only attempt use other formats as a fallback, and in those cases the text will be bugged anyway.
    //   As part of the port from GDI to SDL_ttf, we've converted the text buffer surface to always be RGBA32
    //   and no longer need the alpha inversion, but we still want that gradient to be applied

    for (bufferCursor = (u8 *)g_TextBufferSurface->pixels; i < gradientArea; i++, bufferCursor += 4)
    {
        if (bufferCursor[3]) // A
        {
            bufferCursor[0] = bufferCursor[0] - bufferCursor[0] * i / gradientArea / 2; // R
            bufferCursor[1] = bufferCursor[1] - bufferCursor[1] * i / gradientArea / 2; // G
            bufferCursor[2] = bufferCursor[2] - bufferCursor[2] * i / gradientArea / 4; // B
        }
    }

    SDL_UnlockSurface(g_TextBufferSurface);

    return true;
}

// Text strings in asset files are encoded using Shift_JIS. This allows RenderTextToTexture to handle both UTF-8 and
// Shift_JIS. This also does not check for overlong encoding, but that shouldn't matter
bool isUTF8Encoded(const char *string)
{
#define UTF8_1BYTE_MASK 0x80
#define UTF8_2BYTE_MASK 0xE0
#define UTF8_3BYTE_MASK 0xF0
#define UTF8_4BYTE_MASK 0xF8

#define UTF8_2NDBYTE_MASK 0xC0

// 0xxx xxxx
#define UTF8_1BYTE_PREFIX 0x00
// 110x xxxx
#define UTF8_2BYTE_PREFIX 0xC0
// 1110 xxxx
#define UTF8_3BYTE_PREFIX 0xE0
// 1111 0xxx
#define UTF8_4BYTE_PREFIX 0xF0

// 10xx xxxx
#define UTF8_2NDBYTE_PREFIX 0x80

    bool isMultiByteParse = false;
    int codepointLen = 0;

    while (*string != '\0')
    {
        unsigned char c = *(unsigned char *)string;

        if (!isMultiByteParse)
        {
            if ((c & UTF8_1BYTE_MASK) != UTF8_1BYTE_PREFIX)
            {
                isMultiByteParse = true;

                if ((c & UTF8_2BYTE_MASK) == UTF8_2BYTE_PREFIX)
                    codepointLen = 1;
                else if ((c & UTF8_3BYTE_MASK) == UTF8_3BYTE_PREFIX)
                    codepointLen = 2;
                else if ((c & UTF8_4BYTE_MASK) == UTF8_4BYTE_PREFIX)
                    codepointLen = 3;
                else
                    return false;
            }
        }
        else
        {
            if ((c & UTF8_2NDBYTE_MASK) != UTF8_2NDBYTE_PREFIX)
                return false;

            if (--codepointLen == 0)
                isMultiByteParse = false;
        }

        string++;
    }

    return true;

#undef UTF8_1BYTE_MASK
#undef UTF8_2BYTE_MASK
#undef UTF8_3BYTE_MASK
#undef UTF8_4BYTE_MASK

#undef UTF8_2NDBYTE_MASK

#undef UTF8_1BYTE_PREFIX
#undef UTF8_2BYTE_PREFIX
#undef UTF8_3BYTE_PREFIX
#undef UTF8_4BYTE_PREFIX

#undef UTF8_2NDBYTE_PREFIX
}

void SurfaceOverwriteBlend(SDL_Surface *srcSurface, SDL_Surface *dstSurface, u32 x)
{
    // Source surface is A8R8G8B8
    // Dest surface is RGBA32
    // We want to overwrite dest unless source has alpha 0

    SDL_LockSurface(srcSurface);
    SDL_LockSurface(dstSurface);

    u32 *srcData = (u32 *)srcSurface->pixels;
    u8 *dstData = (u8 *)dstSurface->pixels;

    for (int i = 0; i < srcSurface->h; i++)
    {
        for (int j = 0; j < srcSurface->w; j++)
        {
            if ((srcData[j] & 0xFF00'0000) != 0)
            {
                dstData[i * dstSurface->pitch + (x + j) * 4] = (srcData[j] >> 16) & 0xFF;
                dstData[i * dstSurface->pitch + (x + j) * 4 + 1] = (srcData[j] >> 8) & 0xFF;
                dstData[i * dstSurface->pitch + (x + j) * 4 + 2] = srcData[j] & 0xFF;
                dstData[i * dstSurface->pitch + (x + j) * 4 + 3] = (srcData[j] >> 24) & 0xFF;
            }
        }

        srcData += srcSurface->pitch / 4;
    }

    SDL_UnlockSurface(dstSurface);
    SDL_UnlockSurface(srcSurface);
}

void TextHelper::RenderTextToTexture(i32 xPos, i32 yPos, i32 spriteWidth, i32 spriteHeight, i32 fontHeight,
                                     i32 fontWidth, ZunColor textColor, ZunColor shadowColor, const char *string,
                                     TextureData *outTexture)
{
    char convertedText[1024];
    SDL_Rect finalCopyDst;
    SDL_Rect finalCopySrc;
    SDL_Rect shadowRect;
    SDL_Rect textRect;

    if (!isUTF8Encoded(string))
    {
        char *utf8 = sjis2utf8(string);
        strcpy(convertedText, utf8);
        free(utf8);
    }
    else
    {
        strcpy(convertedText, string);
    }

    TTF_Font *renderFont = g_Font;

    TTF_SetFontSize(renderFont, fontHeight * 2);

    finalCopySrc.x = 0;
    finalCopySrc.y = 0;
    finalCopySrc.w = spriteWidth * 2 - 2;
    // Include the full descender box so the bottom of each glyph is not cut off.
    finalCopySrc.h = fontHeight * 2 + 8;

    SDL_FillRect(g_TextBufferSurface, &finalCopySrc, 0);

    if (shadowColor != COLOR_WHITE)
    {
        SDL_Surface *shadowText;

        // Render shadow.
        SDL_Color sdlShadowColor;
        sdlShadowColor.a = 0xFF;
        sdlShadowColor.b = (shadowColor >> 16) & 0xFF;
        sdlShadowColor.g = (shadowColor >> 8) & 0xFF;
        sdlShadowColor.r = shadowColor & 0xFF;

        shadowText = TTF_RenderUTF8_Blended(renderFont, convertedText, sdlShadowColor);

        if (shadowText != NULL)
        {
            shadowRect.x = xPos * 2 + 3;
            shadowRect.y = 2;
            shadowRect.w = shadowText->w;
            shadowRect.h = shadowText->h;

            SDL_SetSurfaceBlendMode(shadowText, SDL_BLENDMODE_NONE);
            SDL_BlitSurface(shadowText, NULL, g_TextBufferSurface, &shadowRect);

            SDL_FreeSurface(shadowText);
        }
    }

    SDL_Color sdlTextColor;
    sdlTextColor.a = 0xFF;
    sdlTextColor.b = (textColor >> 16) & 0xFF;
    sdlTextColor.g = (textColor >> 8) & 0xFF;
    sdlTextColor.r = textColor & 0xFF;

    SDL_Surface *regularText = TTF_RenderUTF8_Blended(renderFont, convertedText, sdlTextColor);

    if (regularText != NULL)
    {
        textRect.x = xPos * 2;
        textRect.y = 0;
        textRect.w = regularText->w;
        textRect.h = regularText->h;

        SurfaceOverwriteBlend(regularText, g_TextBufferSurface, xPos * 2);

        SDL_FreeSurface(regularText);
    }

    // Once we get an API abstraction layer for surface operations, this needs to change
    //   We really shouldn't be clobbering the texture format
    if (!outTexture->textureData || outTexture->format != TEX_FMT_A8R8G8B8)
    {
        free(outTexture->textureData);
        outTexture->textureData = (u8 *)malloc(outTexture->width * outTexture->height * 4);
        memset(outTexture->textureData, 0, outTexture->width * outTexture->height * 4);
    }

    outTexture->format = TEX_FMT_A8R8G8B8;
    SDL_Surface *textureSurface = SDL_CreateRGBSurfaceWithFormatFrom(
        outTexture->textureData, outTexture->width, outTexture->height, SDL_BITSPERPIXEL(SDL_PIXELFORMAT_RGBA32),
        outTexture->width * SDL_BYTESPERPIXEL(SDL_PIXELFORMAT_RGBA32), SDL_PIXELFORMAT_RGBA32);

    InvertAlpha(0, 0, spriteWidth * 2, fontHeight * 2 + 8);

    finalCopyDst.x = 0;
    finalCopyDst.y = yPos;
    finalCopyDst.w = spriteWidth;
    finalCopyDst.h = 16;

    if (SDL_SoftStretchLinear(g_TextBufferSurface, &finalCopySrc, textureSurface, &finalCopyDst) < 0)
    {
        SDL_Log("SDL_BlitScaled failed! Error: %s", SDL_GetError());
    }

    g_AnmManager->SetCurrentTexture(outTexture->handle);

    g_GfxBackend->SetTextureImage(outTexture->width, outTexture->height, PIXEL_RGBA, PIXEL_UNSIGNED_BYTE,
                                  outTexture->textureData);

    SDL_FreeSurface(textureSurface);

    return;
}

bool TextHelper::EnglishTextAvailable()
{
    return g_EnglishFont != NULL;
}

// English renderer ported from the TH08 H700 port (TextHelper::RenderEnglishTextToTexture):
// bold 26 px glyphs drawn at 2x with a 4-direction black outline, optional horizontal
// compression (dialogue uses 0.72), automatic squeeze when a line is wider than the slot,
// left/centre/right alignment, and the painted glyph box scaled to fit the slot's rows so
// nothing is clipped vertically. The original TH06 colour gradient is kept.
//
// With align == 2 and an alignReference, the text is centred under where the reference
// line would sit when right-aligned in the same slot (boss intro name under its title,
// which the Japanese data did by padding the name to the title's width).
bool TextHelper::RenderEnglishTextToTexture(i32 xPos, i32 yPos, i32 spriteWidth, ZunColor textColor,
                                            ZunColor shadowColor, const char *string, i32 align,
                                            f32 horizontalScale, TextureData *outTexture,
                                            const char *alignReference)
{
    const i32 slotRows = 16;
    const i32 topPad = 4;
    const i32 bottomPad = 8;

    if (g_EnglishFont == NULL || outTexture == NULL || spriteWidth <= 0)
    {
        return false;
    }
    if (string == NULL)
    {
        string = "";
    }
    if (xPos < 0)
    {
        xPos = 0;
    }
    if (xPos >= spriteWidth)
    {
        xPos = spriteWidth - 1;
    }

    char *utf8 = NULL;
    const char *text = string;
    if (!isUTF8Encoded(string))
    {
        utf8 = sjis2utf8(string);
        if (utf8 != NULL)
        {
            text = utf8;
        }
    }

    SDL_Surface *textSurf = NULL;
    if (text[0] != '\0')
    {
        SDL_Color white = {255, 255, 255, 255};
        textSurf = TTF_RenderUTF8_Blended(g_EnglishFont, text, white);
    }
    free(utf8);

    // Fit the line into the space between xPos and the right edge of the slot.
    const i32 available = spriteWidth - xPos;
    const i32 textWidth = textSurf != NULL ? textSurf->w : 0;
    f32 hscale = horizontalScale > 0.0f ? horizontalScale : 1.0f;
    if (textWidth > 0)
    {
        const f32 preferred = (f32)textWidth * hscale * 0.5f + 4.0f;
        if (preferred > (f32)available)
        {
            hscale = (f32)(available - 4) * 2.0f / (f32)textWidth;
            if (hscale < 0.05f)
            {
                hscale = 0.05f;
            }
        }
    }
    const f32 finalWidth = textWidth > 0 ? (f32)textWidth * hscale * 0.5f + 4.0f : 0.0f;
    f32 offsetPx = (f32)xPos;
    if (align == 1)
    {
        offsetPx += ((f32)available - finalWidth) * 0.5f;
    }
    else if (align == 2)
    {
        offsetPx += (f32)available - finalWidth;

        i32 refWidth = 0;
        if (alignReference != NULL && alignReference[0] != '\0')
        {
            char *refUtf8 = isUTF8Encoded(alignReference) ? NULL : sjis2utf8(alignReference);
            if (TTF_SizeUTF8(g_EnglishFont, refUtf8 != NULL ? refUtf8 : alignReference, &refWidth, NULL) != 0)
            {
                refWidth = 0;
            }
            free(refUtf8);
        }
        if (refWidth > 0)
        {
            // Same width the reference line gets when drawn right-aligned (including squeeze).
            f32 refFinal = (f32)refWidth * 0.5f + 4.0f;
            if (refFinal > (f32)available)
            {
                refFinal = (f32)available;
            }
            const f32 centre = (f32)xPos + (f32)available - refFinal * 0.5f;
            offsetPx = std::min(centre - finalWidth * 0.5f, (f32)xPos + (f32)available - finalWidth);
        }
    }
    if (offsetPx < (f32)xPos)
    {
        offsetPx = (f32)xPos;
    }

    i32 dWidth = (i32)ceilf((f32)spriteWidth * 2.0f / hscale);
    dWidth = std::clamp(dWidth, 1, 2048);
    i32 dHeight = (textSurf != NULL ? textSurf->h : 0) + topPad + bottomPad;
    dHeight = std::clamp(dHeight, slotRows * 2, 128);

    SDL_Surface *buffer = SDL_CreateRGBSurfaceWithFormat(0, dWidth, dHeight, 32, SDL_PIXELFORMAT_RGBA32);
    if (buffer == NULL)
    {
        if (textSurf != NULL)
        {
            SDL_FreeSurface(textSurf);
        }
        return false;
    }
    SDL_FillRect(buffer, NULL, 0);

    if (textSurf != NULL)
    {
        SDL_SetSurfaceBlendMode(textSurf, SDL_BLENDMODE_BLEND);
        const i32 xBasePx = (i32)lroundf(offsetPx * 2.0f / hscale);
        SDL_Rect dstRect;

        // Same outline as TH08: a full outline, or a thinner one for text the original
        // drew without a shadow (COLOR_WHITE shadow).
        static const i32 dxFull[4] = {4, 0, 2, 2};
        static const i32 dyFull[4] = {2, 2, 0, 4};
        static const i32 dxThin[4] = {3, 1, 2, 2};
        static const i32 dyThin[4] = {2, 2, 1, 3};
        const bool thin = shadowColor == COLOR_WHITE;
        SDL_SetSurfaceColorMod(textSurf, 0, 0, 0);
        for (i32 i = 0; i < 4; i++)
        {
            dstRect.x = xBasePx + (thin ? dxThin[i] : dxFull[i]);
            dstRect.y = topPad + (thin ? dyThin[i] : dyFull[i]);
            dstRect.w = textSurf->w;
            dstRect.h = textSurf->h;
            SDL_BlitSurface(textSurf, NULL, buffer, &dstRect);
        }

        SDL_SetSurfaceColorMod(textSurf, textColor & 0xFF, (textColor >> 8) & 0xFF, (textColor >> 16) & 0xFF);
        dstRect.x = xBasePx + 2;
        dstRect.y = topPad;
        dstRect.w = textSurf->w;
        dstRect.h = textSurf->h;
        SDL_BlitSurface(textSurf, NULL, buffer, &dstRect);
        SDL_FreeSurface(textSurf);
    }

    // Find the painted glyph box and centre it in the source window so the whole
    // glyph (including descenders and outline) is scaled into the slot.
    i32 bboxTop = dHeight;
    i32 bboxBottom = -1;
    SDL_LockSurface(buffer);
    {
        u8 *pixels = (u8 *)buffer->pixels;
        for (i32 y = 0; y < dHeight; y++)
        {
            const u8 *row = pixels + y * buffer->pitch;
            for (i32 x = 0; x < dWidth; x++)
            {
                if (row[x * 4 + 3] != 0)
                {
                    bboxTop = std::min(bboxTop, y);
                    bboxBottom = std::max(bboxBottom, y);
                    break;
                }
            }
        }

        // Original TH06 gradient (see InvertAlpha), applied over the painted area.
        const i32 gradientArea = dWidth * dHeight;
        u8 *p = pixels;
        for (i32 i = 0; i < gradientArea; i++, p += 4)
        {
            if (p[3])
            {
                p[0] = p[0] - p[0] * i / gradientArea / 2;
                p[1] = p[1] - p[1] * i / gradientArea / 2;
                p[2] = p[2] - p[2] * i / gradientArea / 4;
            }
        }
    }
    SDL_UnlockSurface(buffer);

    i32 srcHeight = slotRows * 2;
    i32 srcY;
    if (bboxBottom >= bboxTop)
    {
        srcHeight = std::max(srcHeight, bboxBottom - bboxTop + 1);
        srcY = (bboxTop + bboxBottom + 1) / 2 - srcHeight / 2;
    }
    else
    {
        srcY = (dHeight - srcHeight) / 2;
    }
    srcHeight = std::min(srcHeight, dHeight);
    srcY = std::clamp(srcY, 0, dHeight - srcHeight);

    if (!outTexture->textureData || outTexture->format != TEX_FMT_A8R8G8B8)
    {
        free(outTexture->textureData);
        outTexture->textureData = (u8 *)malloc(outTexture->width * outTexture->height * 4);
        memset(outTexture->textureData, 0, outTexture->width * outTexture->height * 4);
    }
    outTexture->format = TEX_FMT_A8R8G8B8;

    SDL_Surface *textureSurface = SDL_CreateRGBSurfaceWithFormatFrom(
        outTexture->textureData, outTexture->width, outTexture->height, SDL_BITSPERPIXEL(SDL_PIXELFORMAT_RGBA32),
        outTexture->width * SDL_BYTESPERPIXEL(SDL_PIXELFORMAT_RGBA32), SDL_PIXELFORMAT_RGBA32);

    SDL_Rect srcRect = {0, srcY, dWidth, srcHeight};
    SDL_Rect dstRect = {0, yPos, std::min(spriteWidth, (i32)outTexture->width), slotRows};
    if (dstRect.y + dstRect.h > (i32)outTexture->height)
    {
        dstRect.h = (i32)outTexture->height - dstRect.y;
    }
    if (textureSurface != NULL && dstRect.w > 0 && dstRect.h > 0 &&
        SDL_SoftStretchLinear(buffer, &srcRect, textureSurface, &dstRect) < 0)
    {
        SDL_Log("SDL_SoftStretchLinear failed! Error: %s", SDL_GetError());
    }
    SDL_FreeSurface(buffer);

    g_AnmManager->SetCurrentTexture(outTexture->handle);
    g_GfxBackend->SetTextureImage(outTexture->width, outTexture->height, PIXEL_RGBA, PIXEL_UNSIGNED_BYTE,
                                  outTexture->textureData);
    if (textureSurface != NULL)
    {
        SDL_FreeSurface(textureSurface);
    }
    return true;
}

// Extended to free all globals for text helper
void TextHelper::ReleaseTextBuffer()
{
    if (g_EnglishFont != NULL)
    {
        TTF_CloseFont(g_EnglishFont);
        g_EnglishFont = NULL;
    }
    if (g_Font != NULL)
    {
        TTF_CloseFont(g_Font);
        g_Font = NULL;
    }

    if (g_TextBufferSurface != NULL)
    {
        SDL_FreeSurface(g_TextBufferSurface);
        g_TextBufferSurface = NULL;
    }

    return;
}
