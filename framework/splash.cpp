#include <SDL3/SDL.h>

#include <string>

#include "framework.h"
#include "splash.h"

Splash::Splash(Framework *fw) : State(fw) {
    for (int i = 0; i <= 9; i++) {
        std::string s("frame000" + std::to_string(i) + ".png");
        SDL_Surface *img = SDL_LoadPNG(s.c_str());
        frames[i] = SDL_CreateTextureFromSurface(rend, img);
        SDL_DestroySurface(img);
    }
}

Splash::~Splash() {
    for (int i = 0; i <= 9; i++) {
        SDL_DestroyTexture(frames[i]);
    }
}

bool Splash::handle_event(SDL_Event *e) {
    bool result = false;

    return result;
}

void Splash::enter() {

}

void Splash::leave() {

}

void Splash::draw() {
    static int frame_cnt = 0;
    SDL_Log("draw");

    SDL_SetRenderDrawColor(rend, 0x55, 0xBB, 0x55, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(rend);
    SDL_RenderTexture(rend, frames[frame_cnt % 10], nullptr, nullptr);

    frame_cnt++;
}

void Splash::update() {

}
