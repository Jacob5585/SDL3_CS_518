#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "framework.h"

const int width = 800;
const int height = 600;

int main(int argc, char *argv[]) {
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {

        SDL_Window *win = nullptr;
        SDL_Renderer *rend = nullptr;

        if(SDL_CreateWindowAndRenderer(argv[0], width, height, 0, &win, &rend)) {

            SDL_Event e;

            FrameRate fr;

            SDL_SetRenderDrawColor(rend, 0xdd, 0xbb, 0xff, SDL_ALPHA_OPAQUE);

            bool quit = false;
            while(!quit) {
                while(SDL_PollEvent(&e)) {
                    switch(e.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;
                    case SDL_EVENT_KEY_DOWN:
                        {
                            SDL_KeyboardEvent k = e.key;
                            switch(k.key){
                            case SDLK_ESCAPE:
                                quit = true;
                                break;
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }

                SDL_RenderClear(rend);

                SDL_RenderPresent(rend);

                fr.delay();
            }

            SDL_DestroyRenderer(rend);
            SDL_DestroyWindow(win);

        }
        else {
            SDL_Log("%s", SDL_GetError());
        }

        SDL_Quit();
    }
    else {
        SDL_Log("%s", SDL_GetError());
    }

    return 0;
}