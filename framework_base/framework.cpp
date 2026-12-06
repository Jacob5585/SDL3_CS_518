#include <SDL3/SDL.h>

#include "framework.h"

Framework::Framework(int width, int height, std::string title) {
    this->width = width;
    this->height = height;

    SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO);

    SDL_CreateWindowAndRenderer(title.c_str(), width, height, 0, &win, &rend);

    return;
}

Framework::~Framework() {
    if(current_state != nullptr) {
        current_state->leave();
        current_state = nullptr;
    }

    for (auto [name, s] : states) {
        delete s;
    }

    SDL_DestroyRenderer(rend);
    SDL_DestroyWindow(win);

    return;
}


void Framework::register_state(std::string name, State *state) {
    states[name] = state;

    return;
}


void Framework::transition(std::string state) {
    next_state = states[state];

    return;
}

void Framework::switch_state() {
    if(current_state != nullptr) {
        current_state->leave();
    }

    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);

    current_state = next_state;
    next_state = nullptr;

    if(current_state != nullptr) {
        current_state->enter();
    }

    return;
}


void Framework::run(std::string start_state) {
    transition(start_state);
    switch_state();

    SDL_Event e;
    bool quit = (current_state == nullptr);
    while(!quit) {

        if(next_state != nullptr) {
            switch_state();
        }

        // We're on the current state
        while(SDL_PollEvent(&e)) {
            if(!current_state->handle_event(&e)) {
                // does the framework care about the unhandled event?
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

        // events handled... do state stuff
        if(current_state != nullptr) {
            current_state->update();
            current_state->draw();
            SDL_RenderPresent(rend);
            fr.delay();
        }
        else {
            SDL_Log("I've looked for you at every fiesta");
            quit = true;
        }

    }
    
    return;
}


State *Framework::get_state(std::string s) {
    /* NEEDS ERR CHECKING */
    return states[s];
}


State::State(Framework *fw) {
    this->fw = fw;
    this->rend = fw->rend;

    return;
}







