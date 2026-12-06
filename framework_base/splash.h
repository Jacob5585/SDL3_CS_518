#ifndef __SPLASH_H__
#define __SPLASH_H__

#include "framework.h"

class Splash : public State {
public:
    Splash(Framework *fw);
    ~Splash();

    bool handle_event(SDL_Event *e);
    void enter();
    void leave();
    void draw();
    void update();

private:
    SDL_Texture *frames[10];
};


#endif  /* __SPLASH_H__ */