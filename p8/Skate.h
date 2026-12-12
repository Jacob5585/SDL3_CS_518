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

private:

};


#endif  /* __Skate_H__ */
