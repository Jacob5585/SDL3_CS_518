#ifndef __FRAMEWORK_H__
#define __FRAMEWORK_H__

#include <string>
#include <map>

#include <SDL3/SDL.h>

#include "framerate.h"

class State;

class Framework {
    public:
        int width;
        int height;
        State *current_state = nullptr;
        State *next_state = nullptr;
        SDL_Window *win = nullptr;
        SDL_Renderer *rend = nullptr;
        std::map<std::string, State *> states;
        FrameRate fr;

        Framework() = delete;
        Framework(int width, int height, std::string title);
        ~Framework();
        void transition(std::string state);
        void register_state(std::string name, State *state);
        void run(std::string start_state);
        State *get_state(std::string s);

    private:
        void switch_state();

};

class State {
    public:
        Framework *fw = nullptr;
        SDL_Renderer *rend = nullptr;
        

        explicit State(Framework *fw);
        virtual ~State() = default;

        virtual bool handle_event(SDL_Event *e) = 0;
        virtual void enter() = 0;
        virtual void leave() = 0;
        virtual void draw() = 0;
        virtual void update() = 0;
};



#endif  /* __FRAMEWORK_H__ */