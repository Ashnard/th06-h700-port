#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>

int main(void)
{
    if (TTF_Init() != 0)
    {
        printf("TTF_Init failed: %s\n", TTF_GetError());
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("NotoSansJP-Regular.ttf", 16);
    if (font == NULL)
    {
        printf("TTF_OpenFont failed: %s\n", TTF_GetError());
        TTF_Quit();
        return 1;
    }

    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, "東方紅魔郷 テスト", white);
    if (surface == NULL)
    {
        printf("TTF_RenderUTF8_Blended failed: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        return 1;
    }

    printf("font ok: %dx%d surface\n", surface->w, surface->h);
    SDL_FreeSurface(surface);
    TTF_CloseFont(font);
    TTF_Quit();
    return 0;
}
