#include <SDL3/SDL.h>
#include "util.h"

void string_bg_fg_rgba(
    SDL_Renderer* renderer,
    const char* s,
    Sint16 x,
    Sint16 y,
    Uint8 bg_r, Uint8 bg_g, Uint8 bg_b, Uint8 bg_a,
    Uint8 fg_r, Uint8 fg_g, Uint8 fg_b, Uint8 fg_a,
    TextAlign h_align,
    TextVAlign v_align
) {
    if (!renderer || !s || *s == '\0') {
        return;
    }

    const int cwidth = 8;
    const int cheight = 10;
    const int text_width = std::strlen(s) * cwidth;

    /* Adjust starting X based on horizontal justification */
    Sint16 draw_x = x;
    if (h_align == TextAlign::Center) {
        draw_x -= text_width / 2;
    } else if (h_align == TextAlign::Right) {
        draw_x -= text_width;
    }

    /* Adjust starting Y based on vertical justification */
    Sint16 draw_y = y;
    if (v_align == TextVAlign::Middle) {
        draw_y -= cheight / 2;
    } else if (v_align == TextVAlign::Bottom) {
        draw_y -= cheight;
    }

    /* 8 neighboring pixel offsets for the outline */
    constexpr Sint16 offsets[8][2] = {
        {-1, -1}, { 0, -1}, { 1, -1},
        {-1,  0},           { 1,  0},
        {-1,  1}, { 0,  1}, { 1,  1}
    };

    /* Draw background outline */
    for (const auto& offset : offsets) {
        stringRGBA(
            renderer,
            draw_x + offset[0],
            draw_y + offset[1],
            s,
            bg_r, bg_g, bg_b, bg_a
        );
    }

    /* Draw foreground text on top */
    stringRGBA(renderer, draw_x, draw_y, s, fg_r, fg_g, fg_b, fg_a);
}


void string_bg_fg_color(
    SDL_Renderer* renderer,
    const char* s,
    Sint16 x,
    Sint16 y,
    SDL_Color bg,
    SDL_Color fg,
    TextAlign h_align,
    TextVAlign v_align
) {
    string_bg_fg_rgba(renderer, s, x, y, bg.r, bg.g, bg.b, bg.a, fg.r, fg.g, fg.b, fg.a, h_align, v_align);
}
