import sys

if len(sys.argv) != 2:
    print("need a state name")
    quit()

s = sys.argv[1]

####  HEADER  ####

f = open(f'{s}.h', "w")

f.write(f"#ifndef __{s}_H__\n")
f.write(f"#define __{s}_H__\n")
f.write(f"\n")
f.write(f"#include \"framework.h\"\n")
f.write(f"\n")
f.write(f"class {s} : public State {{\n")
f.write(f"public:\n")
f.write(f"    {s}(Framework *fw);\n")
f.write(f"    ~{s}();\n")
f.write(f"\n")
f.write(f"    bool handle_event(SDL_Event *e);\n")
f.write(f"    void enter();\n")
f.write(f"    void leave();\n")
f.write(f"    void draw();\n")
f.write(f"    void update();\n")
f.write(f"\n")
f.write(f"private:\n")
f.write(f"\n")
f.write(f"}};\n")
f.write(f"\n")
f.write(f"\n")
f.write(f"#endif  /* __{s}_H__ */\n")


####  CPP  ####

f = open(f'{s}.cpp', "w")

f.write(f'#include <SDL3/SDL.h>\n')
f.write(f'\n')
f.write(f'#include <string>\n')
f.write(f'\n')
f.write(f'#include "framework.h"\n')
f.write(f'#include "{s}.h"\n')
f.write(f'\n')
f.write(f'{s}::{s}(Framework *fw) : State(fw) {{\n')
f.write(f'\n')
f.write(f'    return;\n')
f.write(f'}}\n')
f.write(f'\n')
f.write(f'{s}::~{s}() {{\n')
f.write(f'\n')
f.write(f'    return;\n')
f.write(f'}}\n')
f.write(f'\n')
f.write(f'bool {s}::handle_event(SDL_Event *e) {{\n')
f.write(f'    bool result = false;\n')
f.write(f'\n')
f.write(f'    return result;\n')
f.write(f'}}\n')
f.write(f'void {s}::enter() {{\n')
f.write(f'    return;\n')
f.write(f'}}\n')
f.write(f'void {s}::leave() {{\n')
f.write(f'    return;\n')
f.write(f'}}\n')
f.write(f'void {s}::draw() {{\n')
f.write(f'    return;\n')
f.write(f'}}\n')
f.write(f'void {s}::update() {{\n')
f.write(f'    return;\n')
f.write(f'}}\n')




