#ifndef __Menu_H__
#define __Menu_H__

#include "framework.h"

class Menu : public State {
    public:
        Menu(Framework *fw);
        ~Menu();

        bool handle_event(SDL_Event *e);
        void enter();
        void leave();
        void draw();
        void update();

    private:
        int selected = 0;
        SDL_Texture *bg = nullptr;
};

#endif  /* __Menu_H__ */