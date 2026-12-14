#ifndef __Skate_H__
#define __Skate_H__

#include "framework.h"

class Skate : public State {
public:
    Skate(Framework *fw);
    ~Skate();

    bool handle_event(SDL_Event *e);
    void enter();
    void leave();
    void draw();
    void update();

    /* Finish reads this (via fw->get_state("skate")) to know
     * whether the player won or lost */
    bool won = false;

private:
    SDL_Texture *bg = nullptr;
    SDL_Texture *penguin = nullptr;
    SDL_Texture *star = nullptr;

    /* Player position and velocity */
    float px = 0.0f, py = 0.0f;
    float pvx = 0.0f, pvy = 0.0f;

    /* Target (the hopping star) and the hole in the ice */
    float tx = 0.0f, ty = 0.0f;
    float hx = 0.0f, hy = 0.0f;

    bool quit_prompt = false;

    /* Fixed pool of "gleam" sparkles on the ice */
    struct Gleam {
        float x, y;
        int life;
    };
    Gleam gleams[16];
};


#endif  /* __Skate_H__ */
