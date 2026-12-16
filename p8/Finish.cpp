#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <cmath>
#include <string>

#include "SDL3_gfxPrimitives.h"

#include "assets.h"
#include "framework.h"
#include "Finish.h"
#include "Skate.h"
#include "util.h"

const float STAR_SIZE = 56.0f;
const float HOP_AMP   = 18.0f;
const float HOP_SPEED = 0.15f;

Finish::Finish(Framework *fw) : State(fw) {

    SDL_IOStream *io = SDL_IOFromConstMem(ice_background_jpeg, ice_background_jpeg_len);
    SDL_Surface *surf = IMG_Load_IO(io, true);
    bg = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(star_png, star_png_len);
    surf = IMG_Load_IO(io, true);
    /* Contingency: key out the top-left pixel's color in case the sheet's
     * background comes out opaque (harmless when it already has alpha). */
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    star = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    return;
}

Finish::~Finish() {

    SDL_DestroyTexture(bg);
    SDL_DestroyTexture(star);

    return;
}

bool Finish::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type) {
    case SDL_EVENT_KEY_DOWN:
        /* Any key returns to the menu */
        fw->transition("menu");
        result = true;
        break;
    default:
        break;
    }

    /* SDL_EVENT_QUIT is deliberately left unhandled: the framework quits. */

    return result;
}
void Finish::enter() {

    /* Cross-state access via fw->get_state, matching the existing
     * Menu-delegates-draw style */
    won_ = static_cast<Skate *>(fw->get_state("skate"))->won;

    SDL_Log("finish: %s", won_ ? "YOU WIN!" : "YOU LOSE");

    return;
}
void Finish::leave() {
    return;
}
void Finish::draw() {

    const Uint64 cnt = fw->fr.get_cnt();

    /* The ice background covers the whole window */
    SDL_FRect dst = {
        .x = 0.0f,
        .y = 0.0f,
        .w = (float)fw->width,
        .h = (float)fw->height
    };
    SDL_RenderTexture(rend, bg, nullptr, &dst);

    /* The star keeps hopping */
    const float y_off = -fabsf(sinf((float)cnt * HOP_SPEED)) * HOP_AMP;
    SDL_FRect star_dst = {
        .x = fw->width / 2.0f - STAR_SIZE / 2.0f,
        .y = fw->height / 2.0f - 80.0f + y_off - STAR_SIZE / 2.0f,
        .w = STAR_SIZE,
        .h = STAR_SIZE
    };
    SDL_RenderTexture(rend, star, nullptr, &star_dst);

    /* Identify whether you won or lost */
    if (won_) {
        string_bg_fg_rgba(rend, "YOU WIN!",
                         fw->width / 2, fw->height / 2 + 20,
                         0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE,
                         0xFF, 0xD7, 0x00, SDL_ALPHA_OPAQUE,
                         TextAlign::Center, TextVAlign::Middle
        );
    } else {
        string_bg_fg_rgba(rend, "YOU LOSE",
                         fw->width / 2, fw->height / 2 + 20,
                         0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE,
                         0xFF, 0x40, 0x40, SDL_ALPHA_OPAQUE,
                         TextAlign::Center, TextVAlign::Middle
        );
    }

    string_bg_fg_rgba(rend, "Press any key for menu",
                     fw->width / 2, fw->height / 2 + 60,
                     0x00, 0x00, 0x00, 0x80,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    return;
}
void Finish::update() {
    return;
}
