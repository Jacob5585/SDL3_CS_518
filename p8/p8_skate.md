# P8 — "Penguin Skate" — Complete Implementation Spec

Self-contained: a new agent can do all the coding from this file alone.
Work happens in `/opt/git-repos/SDL3_CS_518/p8/`. Do **not** modify
`framework.*`, `framerate.*`, `util.*`, `gen_state.py`, or `img/*`. Do
**not** open/read the image files (dimensions are given below). No files are
deleted (`task.md` is kept per the user). The only new file is
`p8/generator.cpp`.

---

## 1. Requirements (verbatim from p8/task.md)

> Write a C/C++ SDL3 program built on top of the state framework we developed in class.
>
> The main menu opens first with options to "Skate", "About", or "Quit"
>
> ESC from here also quits
>
> When skating, a randomly located player can use arrow keys to try to skate the
> ice to a randomly located target, while avoiding a randomly located hole in the ice
>
> "Finish" by hitting the hole or the target to lose or win, respectively
>
> the ice should "gleam" in random locations periodically, and the target should
> be animated (eg, hopping star)
>
> ice is slippery if you adjust the player's X and Y velocities when arrows are
> pressed, and velocities slow down through friction each frame
>
> ESC here should ask if you mean to quit with a "Y/N" prompt
>
> ice and target should still gleam and animate in background
>
> ESC or N here returns you to your skating where it left off
>
> Y goes to menu
>
> The "Finish" state should identify whether you won or lost
>
> Any key from here returns to the menu
>
> About should identify your name
>
> ESC returns to menu

User clarifications: penguin sheet = single horizontal row of 6 sprites;
random hole = dark circle drawn on the ice (the background image's own center
hole stays as art); About name = "Jacob Cormier"; skating needs "a little
easing so it takes time to build up speed"; window stays 800x600.

---

## 2. Current state of p8/ (what exists, what changes)

| File | Status |
|---|---|
| `framework.h/.cpp` | Framework + State base — **unchanged** (reference in §3) |
| `framerate.h/.cpp` | FrameRate (default 30 fps) — **unchanged** |
| `util.h/.cpp` | `string_bg_fg_rgba` / `string_bg_fg_color` (SDL3_gfx `stringRGBA`, 8x10 px per char) — **unchanged** |
| `gen_state.py` | state skeleton generator — **unchanged** (skeletons already generated) |
| `main.cpp` | edit: register all 4 states, `fw.run("menu")` |
| `Menu.h/.cpp` | edit: rewrite (currently has stale `"splash"`/`"dbf"` refs — `get_state("splash")` would insert nullptr and crash) |
| `Skate.h/.cpp` | edit: empty skeletons → full gameplay |
| `About.h/.cpp` | edit: empty skeletons → name screen |
| `Finish.h/.cpp` | edit: empty skeletons → win/lose screen |
| `generator.cpp` | **new** — copy of `p6/generator.cpp` |
| `CMakeLists.txt` | edit: generator target + asset custom command + new sources |
| `img/` | unchanged: `ice_background.jpeg` (1344x756), `penguin.png` (1344x756, 6 sprites in a row), `star.png` (1024x1024) |
| `task.md` | kept (user's choice) |

---

## 3. Framework reference (p8/framework.* — do not modify)

- `Framework`: `width`, `height`, `current_state`, `next_state`,
  `states` (`std::map<std::string, State*>`), `fr` (FrameRate, 30 fps),
  `win`, `rend`. Ctor inits SDL + window/renderer. `~Framework` leaves the
  current state, **deletes every registered state** (map order), then destroys
  renderer/window — so state destructors run while `rend` is still valid and
  may destroy textures there.
- `register_state(name, state)`; `get_state(name)`;
  `transition(name)` sets `next_state = states[name]`.
  **Quirk:** `states[name]` is `map::operator[]` — an unregistered name
  inserts nullptr, and `run()` only switches `if(next_state != nullptr)`, so
  transitioning to an unregistered name is a **silent no-op** (not a quit).
- `run(start_state)`: loop { if `next_state` → `switch_state()`; poll all
  events → `current_state->handle_event(&e)`; **if it returns false**, the
  framework default runs: `SDL_EVENT_QUIT` → quit, unhandled `SDL_EVENT_KEY_DOWN`
  with `SDLK_ESCAPE` → quit, everything else ignored; then
  `update(); draw(); SDL_RenderPresent(rend); fr.delay();`.
- `switch_state()`: `leave()` → `SDL_FlushEvents(FIRST, LAST)` →
  `current_state = next_state` → `enter()`. Events queued during a transition
  are discarded; enter/leave fire exactly once per transition.
- `State` base: members `fw`, `rend`; pure virtuals `handle_event`, `enter`,
  `leave`, `draw`, `update`. There is **no automatic clear** — each `draw()`
  must cover the window (the ice background dest rect does this).
- `FrameRate::get_cnt()` increments once per frame; use it for **all**
  animation timing (pattern from framework_base's Splash:
  `(fw->fr.get_cnt() / 3) % 10`).

Consequences relied on:
1. A state that wants ESC must **consume it** (return true) or the framework quits.
2. Unhandled `SDL_EVENT_QUIT` (window X) quits — states may ignore it.
3. Menu's "Quit" option can't use `transition()` (silent no-op) — it pushes an
   `SDL_EVENT_QUIT` via `SDL_PushEvent` and lets the framework default quit.
4. States persist across transitions; Skate keeps its members, and its
   `enter()` runs on every entry (fresh session each time).
5. `handle_event` returns true = "handled"; the `bool result = false;` pattern
   in the skeletons is exactly this.

---

## 4. Assets & generator

### 4.1 Image facts (user-provided; don't open the files)
- `img/ice_background.jpeg` — 1344x756 (16:9), ice with a hole in the center
  (art only; the gameplay hole is drawn separately, §6.5).
- `img/penguin.png` — 1344x756, one horizontal row of **6** sprites →
  frame = 224x756.
- `img/star.png` — 1024x1024.
- Window is 800x600 (4:3). Background is drawn with dest rect
  `{0, 0, width, height}` (stretch-to-fill; slight vertical compression, fine
  for ice). Cover-crop is the fallback if it looks wrong.

### 4.2 p8/generator.cpp — new file
Exact copy of `p6/generator.cpp` (byte-identical to p7's). It takes asset
paths as argv, sanitizes each to an identifier (basename, non-alphanumeric →
`_`), and writes `assets.h` / `assets.cpp` into the current working directory:
`extern const unsigned int <ident>_len;` + `extern const Uint8 <ident>[];`
with the raw bytes. Generated header guard is `__STUFF_H__` (generator quirk —
leave as-is). Identifiers produced for p8:
`ice_background_jpeg(_len)`, `penguin_png(_len)`, `star_png(_len)`.

### 4.3 CMakeLists.txt changes (mirror p6/p7)
Add near the top (after `find_package` lines):

```cmake
add_executable(generator generator.cpp)
set_property(TARGET generator PROPERTY RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/temp")

set(ASSET_OUTPUT_HEADER "${CMAKE_CURRENT_BINARY_DIR}/assets.h")
set(ASSET_OUTPUT_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/assets.cpp")

set(ASSET_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/img/ice_background.jpeg"
    "${CMAKE_CURRENT_SOURCE_DIR}/img/penguin.png"
    "${CMAKE_CURRENT_SOURCE_DIR}/img/star.png"
)

add_custom_command(
    OUTPUT ${ASSET_OUTPUT_HEADER} ${ASSET_OUTPUT_SOURCE}
    COMMAND $<TARGET_FILE:generator> ${ASSET_FILES}
    DEPENDS generator ${ASSET_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
```

In `set(SOURCES ...)`: add `Skate.cpp`, `About.cpp`, `Finish.cpp`, and
`${ASSET_OUTPUT_SOURCE}` (keep main.cpp, framerate.cpp, framework.cpp,
Menu.cpp, util.cpp). After `target_include_directories(framework PRIVATE
${sdl3_gfx_SOURCE_DIR})` add:

```cmake
target_include_directories(framework PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
```

Keep everything else (SDL3/SDL3_image `find_package`, SDL3_gfx FetchContent,
`-Wall -Wpedantic -g`, link libs). Executable target name stays `framework`.

### 4.4 Texture loading (every state that draws images)
Pattern used in constructors (same as framework_base's Splash), destroyed in
destructors:

```cpp
SDL_IOStream *io = SDL_IOFromConstMem(penguin_png, penguin_png_len);
SDL_Surface *surf = IMG_Load_IO(io, true);   // true = IMG_Load_IO closes io
SDL_Texture *tex = SDL_CreateTextureFromSurface(rend, surf);
SDL_DestroySurface(surf);
```

Per-state loading (like Splash); duplicate background textures across states
are fine. Contingency: if penguin/star come out with an opaque background,
add `SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels)` before
`SDL_CreateTextureFromSurface` (p6 did this for ball.bmp).

---

## 5. Code style (match existing p8 files)

- 4-space indent, C++20, no namespaces, `-Wall -Wpedantic` must stay clean.
- Guards: `#ifndef __Menu_H__` / `#define __Menu_H__` ... `#endif  /* __Menu_H__ */`.
- `.h`: `class X : public State { public: X(Framework *fw); ~X(); bool
  handle_event(SDL_Event *e); void enter(); void leave(); void draw(); void
  update(); private: <members> };`
- `.cpp`: includes ordered SDL3 → stdlib → project headers; `bool result =
  false;` in handle_event; `switch(e->type)` → inner `switch(e->key.key)`;
  trailing `return;` at the end of every method; designated initializers for
  `SDL_FRect`/`SDL_Rect`; `SDL_Log` for debug output.
- Math: `#include <cmath>` and use `sinf`/`fabsf`/`hypotf` (p6 used
  `std::fabsf`). Random: `SDL_rand(n)` returns `[0, n)`.

---

## 6. Per-file implementation

### 6.1 main.cpp
```cpp
#include "framework.h"
#include "Menu.h"
#include "Skate.h"
#include "About.h"
#include "Finish.h"

const int width = 800;
const int height = 600;

int main(int argc, char *argv[]) {
    Framework fw(width, height, "Penguin Skate!!!");

    Menu *menu = new Menu(&fw);      fw.register_state("menu", menu);
    Skate *skate = new Skate(&fw);   fw.register_state("skate", skate);
    About *about = new About(&fw);   fw.register_state("about", about);
    Finish *finish = new Finish(&fw); fw.register_state("finish", finish);

    fw.run("menu");
    return 0;
}
```
State names must match the transition strings exactly: `"menu"`, `"skate"`,
`"about"`, `"finish"`.

### 6.2 Menu.h / Menu.cpp
- `.h` private members: `int selected = 0;` and `SDL_Texture *bg = nullptr;`
- Ctor: load `ice_background_jpeg` (§4.4). Dtor: destroy it.
- `handle_event` — `SDL_EVENT_KEY_DOWN`:
  - `SDLK_UP`: `selected = (selected + 2) % 3;` result = true
  - `SDLK_DOWN`: `selected = (selected + 1) % 3;` result = true
  - `SDLK_RETURN` or `SDLK_SPACE`: activate; result = true
  - `SDLK_ESCAPE`: **deliberately not handled** → framework quits
    ("ESC from here also quits"). Same for `SDL_EVENT_QUIT` (window X).
- activate(): `selected == 0` → `fw->transition("skate")`; `== 1` →
  `fw->transition("about")`; `== 2` (Quit) →
  ```cpp
  SDL_Event q;
  q.type = SDL_EVENT_QUIT;
  SDL_PushEvent(&q);   // next poll: unhandled -> framework quits
  ```
- `draw`: bg with dest `{0, 0, fw->width, fw->height}`; title (e.g.
  "Penguin Skate"); three option rows "Skate", "About", "Quit" (centered,
  ~50 px apart around mid-screen); highlight the selected row (e.g.
  `roundedBoxRGBA` or a filled rect behind it, or brighter fg color); hint
  text "UP/DOWN select, ENTER choose, ESC quit" via `string_bg_fg_rgba`.
- `enter`/`leave`/`update`: empty (update may pulse the highlight via
  `fw->fr.get_cnt()`).
- Remove all stale `"splash"`/`"dbf"` references and the old mouse block.

### 6.3 Skate.h / Skate.cpp — the gameplay
`.h` private members: `SDL_Texture *bg, *penguin, *star;` player `float px,
py, pvx, pvy;` target `float tx, ty;` hole `float hx, hy;` `bool quit_prompt
= false;` and a fixed gleam pool:
```cpp
struct Gleam { float x, y; int life; };
Gleam gleams[16];
```
`.h` **public** member: `bool won = false;` (Finish reads it via
`fw->get_state("skate")`).

`Skate.cpp` top-level constants (tune freely):
```cpp
const int   PENGUIN_FRAMES = 6;      // sheet: 1344x756 row of 6 -> frame 224x756
const float ACCEL       = 0.3f;       // px/frame^2 added per frame while arrow held
const float FRICTION    = 0.96f;      // per-frame velocity multiplier
const float MAX_SPEED   = 8.0f;       // optional clamp
const float EDGE_MARGIN = 60.0f;       // random placement margin
const float MIN_SEP     = 120.0f;      // min distance between player/target/hole
const float HIT_RADIUS  = 28.0f;       // collision radius (target and hole)
const int   GLEAM_EVERY = 10;          // frames between gleam spawns
const int   GLEAM_LIFE  = 30;          // frames a gleam lives
const float STAR_SIZE   = 56.0f;        // star draw size
const float PENGUIN_H   = 112.0f;       // penguin draw height (width = H*224/756)
const float HOP_AMP     = 18.0f;        // star hop amplitude
const float HOP_SPEED   = 0.15f;        // star hop speed (rad/frame)
const int   ANIM_STEP   = 5;            // frames per penguin animation frame
```
- Ctor: load bg + penguin + star. Dtor: destroy all three.
- `enter()` — fresh session every entry:
  - random helper: `EDGE_MARGIN + SDL_rand(fw->width - 2*EDGE_MARGIN)` as
    float (same for y with height).
  - player `(px, py)` random; target `(tx, ty)` random with
    `hypotf(dx, dy) >= MIN_SEP` from player; hole `(hx, hy)` random with
    `>= MIN_SEP` from both (small retry loop, cap ~100 tries).
  - `pvx = pvy = 0; quit_prompt = false; won = false;` zero all gleam lives.
- `handle_event` — `SDL_EVENT_KEY_DOWN`:
  - `SDLK_ESCAPE`: `quit_prompt = !quit_prompt;` result = true.
  - `SDLK_y` and `SDLK_Y`: if `quit_prompt` → `fw->transition("menu")`;
    result = true.
  - `SDLK_n` and `SDLK_N`: if `quit_prompt` → `quit_prompt = false;`
    result = true.
  - Arrow keys are **not** handled here — movement is polled in `update()`
    (§6.3 update) so build-up is per-frame deterministic, independent of OS
    key-repeat. Y/N with no prompt showing: ignore.
- `update()`:
  - `Uint64 cnt = fw->fr.get_cnt();`
  - Gleams — **always, even during the prompt** (requirement: ice/target keep
    gleaming/animating in background): if `cnt % GLEAM_EVERY == 0`, find a
    slot with `life <= 0`, set random x/y across the window, `life =
    GLEAM_LIFE`; decrement every active gleam's life.
  - If `!quit_prompt` — easing / slippery-ice model:
    ```cpp
    const bool *keys = SDL_GetKeyboardState(nullptr);
    if(keys[SDL_SCANCODE_LEFT])  pvx -= ACCEL;
    if(keys[SDL_SCANCODE_RIGHT]) pvx += ACCEL;
    if(keys[SDL_SCANCODE_UP])    pvy -= ACCEL;
    if(keys[SDL_SCANCODE_DOWN])  pvy += ACCEL;
    pvx *= FRICTION; pvy *= FRICTION;   // velocities slow each frame
    // optional: clamp |v| to MAX_SPEED
    px += pvx; py += pvy;
    ```
    Holding an arrow ramps velocity toward the terminal
    `v* = ACCEL*FRICTION/(1-FRICTION)` (~7.2 px/frame at 0.3/0.96) over
    roughly `1/(1-FRICTION)` ≈ 25 frames — the "little easing" build-up;
    releasing lets friction glide the player to a stop.
  - Clamp: keep the sprite on screen — `px` in `[PENGUIN_W/2,
    fw->width - PENGUIN_W/2]`, same for `py` (zero that velocity component
    when clamping, so it stops at the edge).
  - Collisions (squared distance, no sqrt needed):
    - `hypotf(px-tx, py-ty) < HIT_RADIUS` → `won = true;
      fw->transition("finish"); return;`
    - `hypotf(px-hx, py-hy) < HIT_RADIUS` → `won = false;
      fw->transition("finish"); return;`
- `draw()` (order matters — back to front):
  1. bg: `SDL_RenderTexture(rend, bg, nullptr, &dst)` with dst = full window.
  2. Hole: `filledCircleRGBA(rend, (int)hx, (int)hy, r, dark)` — e.g.
     `{0x0a, 0x14, 0x28, 0xFF}` (r ≈ HIT_RADIUS); optional `aaCircleRGBA` rim.
  3. Gleams: for each `life > 0`: `filledCircleRGBA` white with
     `a = 255 * life / GLEAM_LIFE`, radius ~4-6 (may pulse with life).
  4. Star (target): hop offset `y_off = -fabsf(sinf(cnt * HOP_SPEED)) *
     HOP_AMP`; dest rect centered on `(tx, ty + y_off)`, size `STAR_SIZE`.
     (Optional spin: `SDL_RenderTextureRotated` — skip unless it looks good.)
  5. Penguin: `frame_w = penguin->w / PENGUIN_FRAMES` (= 224);
     `speed = hypotf(pvx, pvy)`; `frame = speed > 0.5 ? (cnt / ANIM_STEP) %
     PENGUIN_FRAMES : 0`; src `{frame*frame_w, 0, frame_w, penguin->h}`;
     dest centered on `(px, py)` with height `PENGUIN_H`, width
     `PENGUIN_H * 224.0f / 756.0f`; flip when moving left via
     `SDL_RenderTextureRotated(rend, penguin, &src, &dst, 0.0, nullptr,
     pvx < -0.5f ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)`.
  6. If `quit_prompt`: `roundedBoxRGBA` + `string_bg_fg_rgba` "Quit? (Y/N)"
     centered — drawn last, over the still-animating scene.
  - Optional hint text ("Arrow keys to skate — ESC quits?").
- `enter`/`leave`: enter as specified above; leave empty.

### 6.4 About.h / About.cpp
- Ctor loads bg (ice_background); dtor destroys it.
- `handle_event`: `SDLK_ESCAPE` → `fw->transition("menu")`, result = true
  (**must** return true or the framework quits).
- `draw`: bg full window + "Jacob Cormier" centered + hint "Press ESC for
  menu".
- `enter`/`leave`/`update`: empty.

### 6.5 Finish.h / Finish.cpp
- `.h` private: `bool won_ = false; SDL_Texture *bg, *star;`
- Ctor loads bg + star; dtor destroys them.
- `enter()`: `#include "Skate.h"` in Finish.cpp;
  `won_ = static_cast<Skate*>(fw->get_state("skate"))->won;`
  (cross-state access via `fw->get_state` matches the existing
  Menu-delegates-draw style).
- `handle_event`: any `SDL_EVENT_KEY_DOWN` → `fw->transition("menu")`,
  result = true ("any key returns to the menu"). `SDL_EVENT_QUIT` unhandled →
  framework quits.
- `draw`: bg full window; star hopping (same formula as Skate); big centered
  text "YOU WIN!" (gold/green) or "YOU LOSE" (red) via
  `string_bg_fg_rgba`; hint "Press any key for menu". (Text is 8x10 per char —
  no scaling; lay out accordingly.)
- `enter`/`leave`/`update`: enter as above; rest empty.

---

## 7. Animation formulas (all driven by `cnt = fw->fr.get_cnt()`, 30 fps)

- Star hop: `y_off = -fabsf(sinf(cnt * HOP_SPEED)) * HOP_AMP`.
- Penguin frame: `(cnt / ANIM_STEP) % 6` while moving, else 0; frame_w = 224.
- Gleam alpha: `255 * life / GLEAM_LIFE`; spawn every `GLEAM_EVERY` frames.
- Menu highlight pulse (optional): `fw->fr.get_cnt()`.

---

## 8. State machine (final)

```
menu --(Skate)--------> skate --(hit star)--> finish [WIN]  --(any key)--> menu
menu --(About)--------> about --(ESC)-------> menu            skate --(hit hole)---> finish [LOSE]
menu --(Quit / ESC / window X)--> quit (framework default)
skate: ESC -> Y/N prompt overlay *inside the same state*;
       Y -> menu; N/ESC -> resume exactly where it left off;
       gleams + star keep animating behind the prompt (physics frozen).
```

---

## 9. Build & verification

- `cmake -S p8 -B p8/build && cmake --build p8/build` then run
  `p8/build/framework`.
- **Note:** `find_package(SDL3 CONFIG REQUIRED)` / `find_package(SDL3_image
  CONFIG REQUIRED)` need CMake configs + headers. This machine's RPMs
  (SDL3-3.4.0, SDL3_image-3.4.0) are **runtime-only** (no headers/cmake
  files); the conda pytorch_env has SDL3 configs but no SDL3_image — and the
  user said not to touch the python env. If find_package fails, install
  `SDL3-devel SDL3_image-devel` (dnf) or point `CMAKE_PREFIX_PATH` at a
  prefix that has both. SDL3_gfx comes via FetchContent (needs network).
- Manual test checklist (maps to §1):
  1. Menu shows Skate/About/Quit; UP/DOWN moves highlight; ENTER/SPACE
     activates; ESC quits; window X quits.
  2. Skate: fresh random layout each entry (player/target/hole separated);
     arrows build speed gradually (easing) and glide with friction; penguin
     animates and flips when moving left; player clamps at window edges.
  3. Gleams appear periodically at random spots and fade — including while
     the Y/N prompt is up.
  4. Star hops at the target location.
  5. ESC in skate shows "Quit? (Y/N)"; N or ESC resumes in place; Y → menu.
  6. Hit star → finish "YOU WIN!"; hit hole → "YOU LOSE"; any key → menu;
     skating again gives a new random layout.
  7. About shows "Jacob Cormier"; ESC → menu.
  8. Repeated transitions don't crash; clean exit (optionally ASan via the
     commented lines in CMakeLists).

## 10. Gotchas checklist

- `transition()` to an unregistered name is a **silent no-op** — never use it
  to quit; Menu's Quit pushes `SDL_EVENT_QUIT` instead.
- Skate/About must **consume** ESC (return true) or the framework quits;
  Finish must consume every KEY_DOWN.
- Menu must **not** consume ESC or QUIT.
- State name strings must match registration exactly.
- `switch_state()` flushes the event queue — don't expect events queued during
  a transition to be delivered.
- Penguin frames are tall (224x756): scale by height, center dest on player.
- Background is stretched 1344x756 → 800x600 (dest rect = full window).
- Don't read/open the images; dimensions are given.
- Keep `-Wall -Wpedantic` clean; trailing `return;` style; no framework edits.
