#include <string>

#include <SDL3/SDL.h>

#include "SDL3_gfxPrimitives.h"

#include "framework.h"
#include "Menu.h"
#include "util.h"

Menu::Menu(Framework *fw) : State(fw) {

    return;
}

Menu::~Menu() {

    return;
}

bool Menu::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type){
    case SDL_EVENT_KEY_DOWN:
        switch(e->key.key) {
        case SDLK_ESCAPE:
            fw->transition("splash");
            result = true;
            break;
        case SDLK_UP:
            SDL_Log("Up");
            result = true;
            break;
        default:
            break;
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            float mx, my;
            SDL_GetMouseState(&mx, &my);
            SDL_Rect r = {
                .x = 200,
                .y = 200,
                .w = 400,
                .h = 200
            };
            SDL_Point m = {.x = (int)mx, .y = (int)my};

            if(SDL_PointInRect(&m, &r)) {
                fw->transition("dbf");
            }
        }
    }


    return result;
}
void Menu::enter() {
    return;
}
void Menu::leave() {
    return;
}
void Menu::draw() {
    fw->get_state("splash")->draw();

    /*
     * "Shade" the background with a slowly animated
     * set of "barber pole" lines
     */
    int size = fw->width + fw->height;
    for(int i = 0; i < size; i += 10) {
        int p = i + fw->fr.get_cnt() % 10;
        aalineRGBA(rend, 0, p, p, 0, 0xFF, 0xFF, 0xFF, 255);
    }

    roundedBoxRGBA(rend, 200, 200, 600, 400, 12,
                   0x44, 0x66, 0x99, SDL_ALPHA_OPAQUE
    );

    string_bg_fg_rgba(rend, "Press UP for \"up\"",
                      20, 20, 0, 0, 0, SDL_ALPHA_OPAQUE,
                      0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE
    );

    string_bg_fg_rgba(rend, "Press ESC to go back",
                      20, 30, 0, 0, 0, SDL_ALPHA_OPAQUE,
                      0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE
    );

    string_bg_fg_rgba(rend,
               "DataBase Fabulous???",
               (200 + 600) / 2,
               (200 + 400) / 2,
               0, 0, 0, SDL_ALPHA_OPAQUE,
               0xFF, 0XFF, 0XFF, SDL_ALPHA_OPAQUE,
               TextAlign::Center, TextVAlign::Middle
    );

    return;
}
void Menu::update() {
    return;
}
