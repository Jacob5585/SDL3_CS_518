#include <SDL3/SDL.h>

#include <string>

#include "framework.h"
#include "About.h"

About::About(Framework *fw) : State(fw) {

    return;
}

About::~About() {

    return;
}

bool About::handle_event(SDL_Event *e) {
    bool result = false;

    return result;
}
void About::enter() {
    return;
}
void About::leave() {
    return;
}
void About::draw() {
    return;
}
void About::update() {
    return;
}
