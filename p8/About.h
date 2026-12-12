#ifndef __About_H__
#define __About_H__

#include "framework.h"

class About : public State {
public:
    About(Framework *fw);
    ~About();

    bool handle_event(SDL_Event *e);
    void enter();
    void leave();
    void draw();
    void update();

private:

};


#endif  /* __About_H__ */
