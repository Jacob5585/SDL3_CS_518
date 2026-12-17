#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "SDL3_gfxPrimitives.h"

#include <cmath>
#include <string>

#include "assets.h"
#include "framework.h"
#include "Skate.h"
#include "util.h"

const int   PENGUIN_FRAMES = 6;      // sheet: 1344x756 row of 6 -> frame 224x756
const float ACCEL       = 0.3f;      // px/frame^2 added per frame while an arrow is held
const float FRICTION    = 0.96f;     // per-frame velocity multiplier
const float MAX_SPEED   = 8.0f;      // clamp
const float EDGE_MARGIN = 60.0f;     // random placement margin
const float MIN_SEP     = 120.0f;    // min distance between player/target/hole
const int   GLEAM_EVERY = 10;        // frames between gleam spawns
const int   GLEAM_LIFE  = 30;        // frames a gleam lives
const float STAR_SIZE   = 224.0f;    // star draw size (4x the original 56)
const float HOLE_SIZE   = 112.0f;    // hole draw size (2x the original 56)
const float STAR_HIT_RADIUS = 28.0f;             // star collision radius (original value)
const float HOLE_HIT_RADIUS = HOLE_SIZE / 2.0f; // hole collision matches the drawn size
const float PENGUIN_H   = 224.0f;    // penguin draw height, 2x the original 112 (width = H*224/756)
const float HOP_AMP     = 18.0f;     // star hop amplitude
const float HOP_SPEED   = 0.15f;     // star hop speed (rad/frame)
const int   ANIM_STEP   = 5;         // frames per penguin animation frame
const int   NUM_GLEAMS  = 16;
const float PENGUIN_W = PENGUIN_H * 224.0f / 756.0f;  // penguin draw width

Skate::Skate(Framework *fw) : State(fw) {

    SDL_IOStream *io = SDL_IOFromConstMem(ice_background_jpeg, ice_background_jpeg_len);
    SDL_Surface *surf = IMG_Load_IO(io, true);
    bg = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(penguin_png, penguin_png_len);
    surf = IMG_Load_IO(io, true);
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    penguin = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(star_png, star_png_len);
    surf = IMG_Load_IO(io, true);
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    star = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(ice_hole_png, ice_hole_png_len);
    surf = IMG_Load_IO(io, true);
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    hole = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    return;
}

Skate::~Skate() {

    SDL_DestroyTexture(bg);
    SDL_DestroyTexture(penguin);
    SDL_DestroyTexture(star);
    SDL_DestroyTexture(hole);

    return;
}

bool Skate::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type) {
    case SDL_EVENT_KEY_DOWN:
        switch(e->key.key) {
        case SDLK_ESCAPE:
            quit_prompt = !quit_prompt;
            result = true;
            break;

        case SDLK_Y:
            if (quit_prompt) {
                fw->transition("menu");
                result = true;
            }
            break;

        case SDLK_N:
            if (quit_prompt) {
                quit_prompt = false;
                result = true;
            }
            break;

        default:
            break;
        }

        break;

    default:
        break;
    }

    return result;
}

void Skate::enter() {

    // Randomly located player, target, and hole, kept at least MIN_SEP apart
    auto rand_x = [this]() -> float {
        return EDGE_MARGIN + (float)SDL_rand(fw->width - 2 * (int)EDGE_MARGIN);
    };
    auto rand_y = [this]() -> float {
        return EDGE_MARGIN + (float)SDL_rand(fw->height - 2 * (int)EDGE_MARGIN);
    };

    px = rand_x();
    py = rand_y();

    for (int i = 0; i < 100; i++) {
        tx = rand_x();
        ty = rand_y();
        if (hypotf(tx - px, ty - py) >= MIN_SEP) {
            break;
        }
    }

    for (int i = 0; i < 100; i++) {
        hx = rand_x();
        hy = rand_y();
        if (hypotf(hx - px, hy - py) >= MIN_SEP &&
           hypotf(hx - tx, hy - ty) >= MIN_SEP) {
            break;
        }
    }

    pvx = 0.0f;
    pvy = 0.0f;
    quit_prompt = false;
    won = false;
    for (int i = 0; i < NUM_GLEAMS; i++) {
        gleams[i].life = 0;
    }

    SDL_Log("skate: player (%.0f, %.0f), target (%.0f, %.0f), hole (%.0f, %.0f)", px, py, tx, ty, hx, hy);

    return;
}

void Skate::leave() {
    return;
}

void Skate::update() {

    const Uint64 cnt = fw->fr.get_cnt();

    // Gleam animation: spawn periodically at random spots and fade out;
    // freezes while paused
    if (!quit_prompt) {
        if (cnt % GLEAM_EVERY == 0) {
            for (int i = 0; i < NUM_GLEAMS; i++) {
                if (gleams[i].life <= 0) {
                    gleams[i].x = (float)SDL_rand(fw->width);
                    gleams[i].y = (float)SDL_rand(fw->height);
                    gleams[i].life = GLEAM_LIFE;
                    break;
                }
            }
        }

        for (int i = 0; i < NUM_GLEAMS; i++) {
            if (gleams[i].life > 0) {
                gleams[i].life -= 1;
            }
        }
    }

    if (!quit_prompt) {

        // Easing for skating: v* = ACCEL*FRICTION/(1-FRICTION) (~7.2 px/frame) over roughly 1/(1-FRICTION) (~25) frames
        const bool *keys = SDL_GetKeyboardState(nullptr);
        if (keys[SDL_SCANCODE_LEFT])  { pvx -= ACCEL; }
        if (keys[SDL_SCANCODE_RIGHT]) { pvx += ACCEL; }
        if (keys[SDL_SCANCODE_UP])    { pvy -= ACCEL; }
        if (keys[SDL_SCANCODE_DOWN])  { pvy += ACCEL; }

        pvx *= FRICTION;
        pvy *= FRICTION;

        // Optional clamp
        const float speed = hypotf(pvx, pvy);
        if (speed > MAX_SPEED) {
            const float scale = MAX_SPEED / speed;
            pvx *= scale;
            pvy *= scale;
        }

        px += pvx;
        py += pvy;

        // Keep the penguin on screen; stop at the edges
        if (px < PENGUIN_W / 2.0f) {
            px = PENGUIN_W / 2.0f;
            pvx = 0.0f;
        } else if (px > fw->width - PENGUIN_W / 2.0f) {
            px = fw->width - PENGUIN_W / 2.0f;
            pvx = 0.0f;
        }
        if (py < PENGUIN_H / 2.0f) {
            py = PENGUIN_H / 2.0f;
            pvy = 0.0f;
        } else if (py > fw->height - PENGUIN_H / 2.0f) {
            py = fw->height - PENGUIN_H / 2.0f;
            pvy = 0.0f;
        }

        /* Collisions: hit the star to win, hit the hole to lose */
        if (hypotf(px - tx, py - ty) < STAR_HIT_RADIUS) {
            won = true;
            fw->transition("finish");
            return;
        }

        if (hypotf(px - hx, py - hy) < HOLE_HIT_RADIUS) {
            won = false;
            fw->transition("finish");
            return;
        }
    }

    return;
}

void Skate::draw() {

    const Uint64 cnt = fw->fr.get_cnt();

    // The ice background covers the whole window
    SDL_FRect dst = {
        .x = 0.0f,
        .y = 0.0f,
        .w = (float)fw->width,
        .h = (float)fw->height
    };
    SDL_RenderTexture(rend, bg, nullptr, &dst);

    if (quit_prompt) {
        // Diagonal scanline: line y = x + c, clipped to the window
        const auto scanline = [&](int c, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
            const int x1 = c < 0 ? -c : 0;
            const int x2 = (fw->height - 1 - c) < fw->width - 1
                        ? fw->height - 1 - c : fw->width - 1;
            if (x1 <= x2) {
                lineRGBA(
                    rend, (Sint16)x1, (Sint16)(x1 + c),
                    (Sint16)x2, (Sint16)(x2 + c),
                    r, g, b, a
                );
            }
        };
        for (int c = -(fw->width - 1); c <= fw->height - 1; c += 8) {
            scanline(c,     0x00, 0x00, 0x00, 0xA0);   // black line
            scanline(c + 3, 0x80, 0x80, 0x80, 0x80);   // grey line
        }
    }

    // The ice_hole in the ice: the ice_hole texture
    SDL_FRect hole_dst = {
        .x = hx - HOLE_SIZE / 2.0f,
        .y = hy - HOLE_SIZE / 2.0f,
        .w = HOLE_SIZE,
        .h = HOLE_SIZE
    };
    SDL_RenderTexture(rend, hole, nullptr, &hole_dst);

    // Gleaming white sparkles that fade out
    for (int i = 0; i < NUM_GLEAMS; i++) {
        if (gleams[i].life > 0) {
            const Uint8 a = (Uint8)(255 * gleams[i].life / GLEAM_LIFE);
            filledCircleRGBA(rend, (Sint16)gleams[i].x, (Sint16)gleams[i].y, 5, 0xFF, 0xFF, 0xFF, a);
        }
    }

    // Hopping Star; freezes in place while paused
    if (!quit_prompt) {
        anim_cnt = cnt;
    }
    const float y_off = -fabsf(sinf((float)anim_cnt * HOP_SPEED)) * HOP_AMP;
    SDL_FRect star_dst = {
        .x = tx - STAR_SIZE / 2.0f,
        .y = ty + y_off - STAR_SIZE / 2.0f,
        .w = STAR_SIZE,
        .h = STAR_SIZE
    };
    SDL_RenderTexture(rend, star, nullptr, &star_dst);

    // Penguin animates while moving, flips when moving left; the walk cycle
    // freezes while paused
    const int frame_w = penguin->w / PENGUIN_FRAMES;
    const float speed = hypotf(pvx, pvy);
    const int frame = speed > 0.5f ? (int)((anim_cnt / ANIM_STEP) % PENGUIN_FRAMES) : 0;
    
    SDL_FRect src = {
        .x = frame * frame_w,
        .y = 0,
        .w = frame_w,
        .h = penguin->h
    };
    
    SDL_FRect peng_dst = {
        .x = px - PENGUIN_W / 2.0f,
        .y = py - PENGUIN_H / 2.0f,
        .w = PENGUIN_W,
        .h = PENGUIN_H
    };
    const SDL_FlipMode flip = pvx < -0.5f ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    SDL_RenderTextureRotated(rend, penguin, &src, &peng_dst, 0.0, nullptr, flip);

    // Quit prompt overlay
    if (quit_prompt) {
        roundedBoxRGBA(
            rend,
            fw->width / 2 - 120, fw->height / 2 - 30,
            fw->width / 2 + 120, fw->height / 2 + 30,
            12,
            0x10, 0x20, 0x40, 0xC0
        );
        string_bg_fg_rgba(
            rend,
            "Quit? (Y/N)",
            fw->width / 2, fw->height / 2,
            0x00, 0x00, 0x00, 0x00,
            0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
            TextAlign::Center, TextVAlign::Middle
        );
    }

    // Hint
    string_bg_fg_rgba(
        rend,
        "Arrow keys to skate - ESC quits?",
        fw->width / 2, fw->height - 20,
        0x00, 0x00, 0x00, 0x80,
        0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
        TextAlign::Center, TextVAlign::Middle
    );

    return;
}