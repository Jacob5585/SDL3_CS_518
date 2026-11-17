#ifndef __SPASH_H_
#define __SPASH_H_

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

#endif /* __SPASH_H_ */