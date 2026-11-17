#include <SDL3/SDL.h>

#include "framework.h"
#include "framerate.h"

Framework::Framework(int width, int height, std::string title) {
    this->width = width;
    this->height = height;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    SDL_CreateWindowAndRenderer(title.c_str(), width, height, 0, &win, &rend);

    fr.set_fps(30);
}

Framework::~Framework() {
    if (current_state != nullptr) {
        current_state->leave();
        current_state = nullptr;
    }

    for (auto [name, s] : states) { delete s; }
    
    SDL_DestroyRenderer(rend);
    SDL_DestroyWindow(win);
}

void Framework::register_state(std::string name, State *state) {
    states[name] = state;
}

void Framework::transiation(std::string state) {
    next_state = states[state];
}

void Framework::switch_state() {
    if(current_state != nullptr) {
        current_state->leave();
    }

    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);

    current_state = next_state;
    next_state = nullptr;

    if (current_state != nullptr) {
        current_state->enter();
    }

    current_state->enter();
}

void Framework::run(std::string start_state) {
    transiation(start_state);
    switch_state();

    SDL_Event e;
    bool quit = (current_state == nullptr);
    while (!quit) {

        if (next_state != nullptr) {
            switch_state();
        }

        while(SDL_PollEvent(&e)) {
            if (!current_state->handle_event(&e)) { 
                /* does the framework care about the unhandled event? */ 

                switch(e.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;

                    case SDL_EVENT_KEY_DOWN:
                    {
                        SDL_KeyboardEvent k = e.key;
                        switch(k.key) {
                            case SDLK_ESCAPE:
                                quit = true;
                                break;
                            default:
                                break;
                        }
                    }
                    break;
                    
                    default:
                        break;
                }
            }
        }
        
        // evetns handled... do state stuff
        if (current_state != nullptr) {
            current_state->update();
            SDL_Log("run");
            current_state->draw();
            SDL_RenderPresent(rend);
            fr.delay();
        }
        else { 
            SDL_Log("I've looked for you at every fiesta");
            quit = true;
        }
    }
}

State::State(Framework *fw) {
    this->fw = fw;
    this->rend = rend;
}