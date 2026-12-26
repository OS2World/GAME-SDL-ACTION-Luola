/* SDL_gfxPrimitives.h - the four SDL_gfx drawing calls Luola uses, for SDL3
 * (public domain). Colours are 0xRRGGBBAA, as in SDL_gfx. */
#ifndef LUOLA_GFX_H
#define LUOLA_GFX_H
#include <SDL3/SDL.h>

static SDL_INLINE void luola_blend_pixel(SDL_Surface *s, int x, int y, Uint32 color)
{
    SDL_Rect clip;
    SDL_Point p = { x, y };
    Uint8 r = color >> 24, g = color >> 16, b = color >> 8, a = color;
    Uint8 dr, dg, db, da;

    SDL_GetSurfaceClipRect(s, &clip);
    if (!SDL_PointInRect(&p, &clip))
        return;
    if (a != 255) {
        SDL_ReadSurfacePixel(s, x, y, &dr, &dg, &db, &da);
        r = (Uint8)((r * a + dr * (255 - a)) / 255);
        g = (Uint8)((g * a + dg * (255 - a)) / 255);
        b = (Uint8)((b * a + db * (255 - a)) / 255);
    }
    SDL_WriteSurfacePixel(s, x, y, r, g, b, 255);
}

static SDL_INLINE int pixelColor(SDL_Surface *s, int x, int y, Uint32 color)
{
    luola_blend_pixel(s, x, y, color);
    return 0;
}

static SDL_INLINE int lineColor(SDL_Surface *s, int x1, int y1, int x2, int y2, Uint32 color)
{
    int dx = SDL_abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -SDL_abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    for (;;) {
        luola_blend_pixel(s, x1, y1, color);
        if (x1 == x2 && y1 == y2)
            return 0;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}
#define aalineColor lineColor

static SDL_INLINE int boxColor(SDL_Surface *s, int x1, int y1, int x2, int y2, Uint32 color)
{
    int x, y, t;
    SDL_Rect r;

    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    if ((color & 0xff) == 0xff) {
        r.x = x1; r.y = y1; r.w = x2 - x1 + 1; r.h = y2 - y1 + 1;
        SDL_FillSurfaceRect(s, &r, SDL_MapSurfaceRGB(s, color >> 24, color >> 16, color >> 8));
        return 0;
    }
    for (y = y1; y <= y2; y++)
        for (x = x1; x <= x2; x++)
            luola_blend_pixel(s, x, y, color);
    return 0;
}

static SDL_INLINE int boxRGBA(SDL_Surface *s, int x1, int y1, int x2, int y2,
                              Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    return boxColor(s, x1, y1, x2, y2,
                    ((Uint32)r << 24) | ((Uint32)g << 16) | ((Uint32)b << 8) | a);
}

static SDL_INLINE int rectangleColor(SDL_Surface *s, int x1, int y1, int x2, int y2, Uint32 color)
{
    lineColor(s, x1, y1, x2, y1, color);
    lineColor(s, x1, y2, x2, y2, color);
    lineColor(s, x1, y1, x1, y2, color);
    return lineColor(s, x2, y1, x2, y2, color);
}
#endif
