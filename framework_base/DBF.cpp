#include <SDL3/SDL.h>

#include <string>
#include "SDL3_gfxPrimitives.h"
#include "framework.h"
#include "DBF.h"
#include "util.h"

DBF::DBF(Framework *fw) : State(fw) {

    return;
}

DBF::~DBF() {

    return;
}

bool DBF::handle_event(SDL_Event *e) {
    bool result = false;

    if(e->type == SDL_EVENT_KEY_DOWN) {
        switch(e->key.key) {
        case SDLK_ESCAPE:
            fw->transition("splash");
            result = true;
            break;
        case SDLK_UP:
            SDL_Log("Fabulous");
            result = true;
            break;
        default:
            break;
        }
    }

    return result;
}
void DBF::enter() {
    return;
}
void DBF::leave() {
    return;
}
void DBF::draw() {
    SDL_SetRenderDrawColor(rend, 0xDD, 0xBB, 0xFF, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(rend);

    string_bg_fg_rgba(rend, "Press UP for fabulousness",
                      20, 20, 0, 0, 0, SDL_ALPHA_OPAQUE,
                      0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE
    );

    string_bg_fg_rgba(rend, "Press ESC for splash",
                      20, 30, 0, 0, 0, SDL_ALPHA_OPAQUE,
                      0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE
    );

    return;
}
void DBF::update() {
    return;
}
