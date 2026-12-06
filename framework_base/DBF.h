#ifndef __DBF_H__
#define __DBF_H__

#include "framework.h"

class DBF : public State {
public:
    DBF(Framework *fw);
    ~DBF();

    bool handle_event(SDL_Event *e);
    void enter();
    void leave();
    void draw();
    void update();

private:

};


#endif  /* __DBF_H__ */
