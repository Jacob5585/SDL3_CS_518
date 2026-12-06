#include <SDL3/SDL.h>

#include <string>

#include "framework.h"
#include "Test.h"

Test::Test(Framework *fw) : State(fw) {
	
}

bool Test::handle_event(SDL_Event *e) {
	bool result = false;

	return result;
}

void Test::enter() {

}

void Test::leave() {

}

void Test::draw() {
	static int frame_cnt = 0;

	frame_cnt++;
}

void Test::update() {

}
