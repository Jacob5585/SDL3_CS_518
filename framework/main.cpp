#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "framework.h"
#include "splash.h"

const int width = 800;
const int height = 600;

int main(int argc, char *argv[]) {
    Framework fw{800, 600, "title"};

    Splash *s = new Splash(&fw);

    fw.register_state("splash", s);
    fw.transiation("splash");
    fw.run("splash");

    return 0;
}