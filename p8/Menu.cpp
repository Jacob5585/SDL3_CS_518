#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <string>

#include "SDL3_gfxPrimitives.h"

#include "assets.h"
#include "framework.h"
#include "Menu.h"
#include "util.h"

Menu::Menu(Framework *fw) : State(fw) {

    SDL_IOStream *io = SDL_IOFromConstMem(ice_background_jpeg, ice_background_jpeg_len);
    SDL_Surface *surf = IMG_Load_IO(io, true);
    bg = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    return;
}

Menu::~Menu() {

    SDL_DestroyTexture(bg);

    return;
}

bool Menu::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type) {
    case SDL_EVENT_KEY_DOWN:
        switch(e->key.key) {
        case SDLK_UP:
            selected = (selected + 2) % 3;
            result = true;
            break;
        case SDLK_DOWN:
            selected = (selected + 1) % 3;
            result = true;
            break;
        case SDLK_RETURN:
        case SDLK_SPACE:
            if(selected == 0) {
                fw->transition("skate");
            } else if(selected == 1) {
                fw->transition("about");
            } else {
                /* "Quit": transition() can't quit (an unregistered name is a
                 * silent no-op), so push a QUIT event and let the framework's
                 * default handler for the unhandled event quit the program. */
                SDL_Event q;
                q.type = SDL_EVENT_QUIT;
                SDL_PushEvent(&q);
            }
            result = true;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    /* SDLK_ESCAPE and SDL_EVENT_QUIT are deliberately left unhandled:
     * the framework's default handler quits from the menu. */

    return result;
}
void Menu::enter() {
    return;
}
void Menu::leave() {
    return;
}
void Menu::draw() {

    /* The ice background covers the whole window */
    SDL_FRect dst = {
        .x = 0.0f,
        .y = 0.0f,
        .w = (float)fw->width,
        .h = (float)fw->height
    };
    SDL_RenderTexture(rend, bg, nullptr, &dst);

    /* Title */
    string_bg_fg_rgba(rend, "Penguin Skate",
                     fw->width / 2, 100,
                     0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    /* Options */
    const char *options[3] = { "Skate", "About", "Quit" };
    for(int i = 0; i < 3; i++) {
        int y = fw->height / 2 - 50 + i * 50;

        if(i == selected) {
            roundedBoxRGBA(rend,
                          fw->width / 2 - 120, y - 14,
                          fw->width / 2 + 120, y + 14,
                          8,
                          0x10, 0x30, 0x50, 0xB0
            );
        }

        string_bg_fg_rgba(rend, options[i],
                         fw->width / 2, y,
                         0x00, 0x00, 0x00, i == selected ? SDL_ALPHA_OPAQUE : 0x80,
                         0xFF, 0xFF, 0xFF, i == selected ? SDL_ALPHA_OPAQUE : 0xC0,
                         TextAlign::Center, TextVAlign::Middle
        );
    }

    /* Hint */
    string_bg_fg_rgba(rend, "UP/DOWN select - ENTER choose - ESC quit",
                     fw->width / 2, fw->height - 40,
                     0x00, 0x00, 0x00, 0x80,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    return;
}
void Menu::update() {
    return;
}
