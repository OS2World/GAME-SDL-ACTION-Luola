/* luola_sdl3.h - SDL 1.2 names Luola uses, on SDL3 (included with -include) */
#ifndef LUOLA_SDL3_H
#define LUOLA_SDL3_H
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "sdl12_compat.h"
#include "sdl3_mixer_compat.h"

/* SDL_RWread/RWwrite counted items, SDL3 counts bytes */
#define LRW_Read(rw, p, size, n)  ((int)(SDL_ReadIO(rw, p, (size_t)(size) * (n)) / (size)))
#define LRW_Write(rw, p, size, n) ((int)(SDL_WriteIO(rw, p, (size_t)(size) * (n)) / (size)))

static SDL_INLINE void luola_setpalette(SDL_Surface *s, const SDL_Color *c, int first, int n)
{
    SDL_Palette *p = SDL_GetSurfacePalette(s);

    if (!p)
        p = SDL_CreateSurfacePalette(s);
    if (p)
        SDL_SetPaletteColors(p, c, first, n);
}

static SDL_INLINE int luola_sizetext(TTF_Font *font, const char *text, int *w, int *h)
{
    return TTF_GetStringSize(font, text, 0, w, h) ? 0 : -1;
}

static SDL_INLINE SDL_Surface *luola_rendertext(TTF_Font *font, const char *text, SDL_Color fg)
{
    fg.a = 255;     /* SDL 1.2 ignored it */
    return TTF_RenderText_Blended(font, text, 0, fg);
}

static SDL_INLINE int luola_numjoysticks(void)
{
    int n = 0;
    SDL_free(SDL_GetJoysticks(&n));
    return n;
}

static SDL_INLINE SDL_JoystickID luola_joyid(int index)
{
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n), id;

    id = ids && index >= 0 && index < n ? ids[index] : 0;
    SDL_free(ids);
    return id;
}

static SDL_INLINE Uint32 luola_colorkey(SDL_Surface *s)
{
    Uint32 key = 0;
    SDL_GetSurfaceColorKey(s, &key);
    return key;
}

/* SDL2_mixer calls the shared compat file does not have */
#define MIX_NO_FADING 0
#define Mix_FadingMusic() (Mix_PlayingMusic() && luola_fading ? 1 : MIX_NO_FADING)
#define luola_fading 0
static SDL_INLINE void Mix_SetPosition(int channel, Sint16 angle, Uint8 distance)
{
    float pan = SDL_sinf(angle * SDL_PI_F / 180.0f);
    int vol = 255 - distance;

    Mix_SetPanning(channel, (Uint8)(vol * (pan > 0 ? 1 - pan : 1)),
                   (Uint8)(vol * (pan < 0 ? 1 + pan : 1)));
}
#endif
