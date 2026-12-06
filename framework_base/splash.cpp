#include <string>

#include <SDL3/SDL.h>

#include "SDL3_gfxPrimitives.h"

#include "framework.h"
#include "splash.h"
#include "util.h"

Splash::Splash(Framework *fw) : State(fw) {
    for(int i = 0; i <= 9; i++) {
        std::string s("img/frame000" + std::to_string(i) + ".png");
        SDL_Surface *img = SDL_LoadPNG(s.c_str());
        frames[i] = SDL_CreateTextureFromSurface(rend, img);
        SDL_DestroySurface(img);
    }

    return;
}

Splash::~Splash() {
    for(int i = 0; i <= 9; i++) {
        SDL_DestroyTexture(frames[i]);
    }

    return;
}

bool Splash::handle_event(SDL_Event *e) {
    bool result = false;

    if(e->type == SDL_EVENT_KEY_DOWN) {
        switch(e->key.key) {
        case SDLK_M:
        //case SDLK_m:
            fw->transition("menu");
            result = true;
            break;
        default:
            break;
        }
    }

    return result;
}
void Splash::enter() {
    return;
}
void Splash::leave() {
    return;
}
void Splash::draw() {
    SDL_SetRenderDrawColor(rend, 0x55, 0xBB, 0x55, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(rend);

    /* animate about 10 frames per second. */
    int i = (fw->fr.get_cnt() / 3) % 10;
    
    SDL_RenderTexture(rend, frames[i], nullptr, nullptr);

    if(fw->current_state == fw->get_state("splash")) {
        string_bg_fg_rgba(rend, "Press 'M' for the menu",
                        20, 20, 0, 0, 0, SDL_ALPHA_OPAQUE,
                        0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE
        );

    }

    return;
}
void Splash::update() {
    return;
}




