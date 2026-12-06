#ifndef __Test_H_
#define __Test_H_

#include "framework.h"

class Test : public State {
	public:
		Test(Framework *fw);
		~Test();
		bool handle_event(SDL_Event *e);
		void enter();
		void leave();
		void draw();
		void update();
    
	private:
		SDL_Texture *frames[10];
};
#endif /* __Test_H_ */