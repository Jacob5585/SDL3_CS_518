#ifndef __UTIL_H__
#define __UTIL_H__

#include <SDL3/SDL.h>
#include "SDL3_gfxPrimitives.h"


#include <SDL3/SDL.h>
#include <SDL3_gfxPrimitives.h>
#include <cstring>

enum class TextAlign {
    Left,
    Center,
    Right
};

enum class TextVAlign {
    Top,
    Middle,
    Bottom
};

void string_bg_fg_rgba(
    SDL_Renderer* renderer,
    const char* s,
    Sint16 x,
    Sint16 y,
    Uint8 bg_r, Uint8 bg_g, Uint8 bg_b, Uint8 bg_a,
    Uint8 fg_r, Uint8 fg_g, Uint8 fg_b, Uint8 fg_a,
    TextAlign h_align = TextAlign::Left,
    TextVAlign v_align = TextVAlign::Top
);

void string_bg_fg_color(
    SDL_Renderer* renderer,
    const char* s,
    Sint16 x,
    Sint16 y,
    SDL_Color bg,
    SDL_Color fg,
    TextAlign h_align = TextAlign::Left,
    TextVAlign v_align = TextVAlign::Top
);


#endif  /* __UTIL_H__ */