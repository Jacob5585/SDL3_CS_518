#ifndef __FRAMEWORK_H_
#define __FRAMEWORK_H_

#include <map>
#include <string>

#include <SDL3/SDL.h>

#include "framerate.h"

class State;

class Framework {
    public:
        int width;
        int height;
        std::string title; // had to add for this -> : width(width), height(height), title(title) {}
        State *current_state = nullptr;
        State *next_state = nullptr;
        SDL_Window *win = nullptr;
        SDL_Renderer *rend = nullptr;
        std::map<std::string, State *> states;
        FrameRate fr;

        Framework(int width, int height, std::string title);
        ~Framework();
        void transiation(std::string state);
        void register_state(std::string name, State *state);
        void run(std::string start_state);

    private:
        void switch_state();
};

class State {
    public:
        Framework *fw = nullptr;
        SDL_Renderer *rend = nullptr;
        // std::string prev_state;
        
        explicit State(Framework *fw);
        virtual ~State() = default;
        virtual bool handle_event(SDL_Event *e) = 0;
        virtual void enter() = 0;
        virtual void leave() = 0;
        virtual void draw() = 0;
        virtual void update() = 0;
};

#endif /* __FRAMEWORK_H_*/