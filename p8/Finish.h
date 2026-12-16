#ifndef __Finish_H__
#define __Finish_H__

#include "framework.h"

class Finish : public State {
    public:
        Finish(Framework *fw);
        ~Finish();

        bool handle_event(SDL_Event *e);
        void enter();
        void leave();
        void draw();
        void update();

    private:
        bool won_ = false;
        SDL_Texture *bg = nullptr;
        SDL_Texture *star = nullptr;
};


#endif  /* __Finish_H__ */