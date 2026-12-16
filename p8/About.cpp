#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <string>

#include "assets.h"
#include "framework.h"
#include "About.h"
#include "util.h"

About::About(Framework *fw) : State(fw) {

    SDL_IOStream *io = SDL_IOFromConstMem(ice_background_jpeg, ice_background_jpeg_len);
    SDL_Surface *surf = IMG_Load_IO(io, true);
    bg = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    return;
}

About::~About() {

    SDL_DestroyTexture(bg);

    return;
}

bool About::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type) {
    case SDL_EVENT_KEY_DOWN:
        switch(e->key.key) {
        case SDLK_ESCAPE:
            fw->transition("menu");
            result = true;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    return result;
}

void About::enter() {
    return;
}

void About::leave() {
    return;
}

void About::draw() {

    /* The ice background covers the whole window */
    SDL_FRect dst = {
        .x = 0.0f,
        .y = 0.0f,
        .w = (float)fw->width,
        .h = (float)fw->height
    };

    SDL_RenderTexture(rend, bg, nullptr, &dst);

    string_bg_fg_rgba(rend, "Jacob Cormier",
                     fw->width / 2, fw->height / 2,
                     0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    string_bg_fg_rgba(rend, "Press ESC for menu",
                     fw->width / 2, fw->height / 2 + 40,
                     0x00, 0x00, 0x00, 0x80,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    return;
}
void About::update() {
    return;
}
