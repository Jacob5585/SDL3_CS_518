#ifndef __FRAMEWORK_H_
#define __FRAMEWORK_H_

#include <map>
#include <string>

#include <SDL3/SDL.h>

class State;

class Framework {
    public:
        int width;
        int height;
        State *current_state = nullptr;
        SDL_Window *win = nullptr;
        SDL_Renderer *rend = nullptr;
        std::map<std::string, State *> states;

        Framework(int width, int height, std::string title);
        ~Framework();
        void transiation(std::string state);
        void register_state(std::string name, State *state);
};

class State {
    public:
        Framework *fw = nullptr;
        SDL_Renderer *rend = nullptr;
        // std::string prev_state;
        
        State(Framework *fw, SDL_Renderer *rend);
        ~State();
        virtual bool handle_event(SDL_Event *e);
        virtual void enter();
        virtual void leave();
        virtual void draw();
        virtual void update();
};

#endif /* __FRAMEWORK_H_*/