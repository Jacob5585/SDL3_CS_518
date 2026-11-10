#include <SDL3/SDL.h>

#include "framework.h"

// class Framework {
//     public:
//         int width;
//         int height;
//         State *current_state;
//         SDL_Renderer *rend = nullptr;
//         std::map<std::string, State *> states;

//         Framework(int width, int height, std::string title);
//         ~Framework();
//         void transiation(std::string state);
//         void register_state(std::string name, State *state);
// };

Framework::Framework(int width, int height, std::string title) {
    this->width = width;
    this->height = height;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    SDL_CreateWindowAndRenderer(title.c_str(), width, height, 0, &win, &rend);
}

Framework::~Framework() {
    current_state = nullptr;
    for (auto [name, s] : states) { delete s; }
    SDL_DestroyRenderer(rend);
    SDL_DestroyWindow(win);
}