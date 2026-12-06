#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

//#include <iostream>

#include "framework.h"
// #include "splash.h"
// #include "DBF.h"
#include "Menu.h"

const int width = 800;
const int height = 600;

int main(int argc, char *argv[]) {

    Framework fw(width, height, "Our game!!!");

    // Splash *s = new Splash(&fw);
    // fw.register_state("splash", s);

    // DBF *dbf = new DBF(&fw);
    // fw.register_state("dbf", dbf);

    Menu *menu = new Menu(&fw);
    fw.register_state("menu", menu);

    // fw.run("splash");

    return 0;
}