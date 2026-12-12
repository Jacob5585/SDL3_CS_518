#include <SDL3/SDL.h>

#include <string>

#include "framework.h"
#include "Finish.h"

Finish::Finish(Framework *fw) : State(fw) {

    return;
}

Finish::~Finish() {

    return;
}

bool Finish::handle_event(SDL_Event *e) {
    bool result = false;

    return result;
}
void Finish::enter() {
    return;
}
void Finish::leave() {
    return;
}
void Finish::draw() {
    return;
}
void Finish::update() {
    return;
}
