#include <SDL3/SDL.h>

#include <string>

#include "framework.h"
#include "Skate.h"

Skate::Skate(Framework *fw) : State(fw) {

    return;
}

Skate::~Skate() {

    return;
}

bool Skate::handle_event(SDL_Event *e) {
    bool result = false;

    return result;
}
void Skate::enter() {
    return;
}
void Skate::leave() {
    return;
}
void Skate::draw() {
    return;
}
void Skate::update() {
    return;
}
