#include "framework.h"
#include "Menu.h"
#include "Skate.h"
#include "About.h"
#include "Finish.h"

const int width = 800;
const int height = 600;

int main(int argc, char *argv[]) {

    Framework fw(width, height, "Penguin Skate!!!");

    Menu *menu = new Menu(&fw);
    fw.register_state("menu", menu);

    Skate *skate = new Skate(&fw);
    fw.register_state("skate", skate);

    About *about = new About(&fw);
    fw.register_state("about", about);

    Finish *finish = new Finish(&fw);
    fw.register_state("finish", finish);

    fw.run("menu");

    return 0;
}
