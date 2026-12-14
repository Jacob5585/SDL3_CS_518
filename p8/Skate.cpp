#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "SDL3_gfxPrimitives.h"

#include <cmath>
#include <string>

#include "assets.h"
#include "framework.h"
#include "Skate.h"
#include "util.h"

const int   PENGUIN_FRAMES = 6;      /* sheet: 1344x756 row of 6 -> frame 224x756 */
const float ACCEL       = 0.3f;       /* px/frame^2 added per frame while an arrow is held */
const float FRICTION    = 0.96f;      /* per-frame velocity multiplier */
const float MAX_SPEED   = 8.0f;        /* clamp */
const float EDGE_MARGIN = 60.0f;       /* random placement margin */
const float MIN_SEP     = 120.0f;      /* min distance between player/target/hole */
const float HIT_RADIUS  = 28.0f;       /* collision radius (target and hole) */
const int   GLEAM_EVERY = 10;          /* frames between gleam spawns */
const int   GLEAM_LIFE  = 30;          /* frames a gleam lives */
const float STAR_SIZE   = 56.0f;       /* star draw size */
const float PENGUIN_H   = 112.0f;      /* penguin draw height (width = H*224/756) */
const float HOP_AMP     = 18.0f;       /* star hop amplitude */
const float HOP_SPEED   = 0.15f;       /* star hop speed (rad/frame) */
const int   ANIM_STEP   = 5;            /* frames per penguin animation frame */
const int   NUM_GLEAMS  = 16;

const float PENGUIN_W = PENGUIN_H * 224.0f / 756.0f;  /* penguin draw width */

Skate::Skate(Framework *fw) : State(fw) {

    SDL_IOStream *io = SDL_IOFromConstMem(ice_background_jpeg, ice_background_jpeg_len);
    SDL_Surface *surf = IMG_Load_IO(io, true);
    bg = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(penguin_png, penguin_png_len);
    surf = IMG_Load_IO(io, true);
    /* Contingency: if the sheet's background comes out opaque, key out the
     * top-left pixel's color so only the penguins show (p6 did this for
     * ball.bmp). Harmless when the sheet already has alpha. */
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    penguin = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    io = SDL_IOFromConstMem(star_png, star_png_len);
    surf = IMG_Load_IO(io, true);
    SDL_SetSurfaceColorKey(surf, true, *(Uint32 *)surf->pixels);
    star = SDL_CreateTextureFromSurface(rend, surf);
    SDL_DestroySurface(surf);

    return;
}

Skate::~Skate() {

    SDL_DestroyTexture(bg);
    SDL_DestroyTexture(penguin);
    SDL_DestroyTexture(star);

    return;
}

bool Skate::handle_event(SDL_Event *e) {
    bool result = false;

    switch(e->type) {
    case SDL_EVENT_KEY_DOWN:
        switch(e->key.key) {
        case SDLK_ESCAPE:
            /* Toggle the "Quit? (Y/N)" prompt. ESC (or N) resumes skating
             * exactly where it left off. */
            quit_prompt = !quit_prompt;
            result = true;
            break;
        case SDLK_Y:
            /* SDL3 letter keycodes are case-insensitive (shift is a modifier),
             * so SDLK_Y covers both 'y' and 'Y'. */
            if(quit_prompt) {
                fw->transition("menu");
                result = true;
            }
            break;
        case SDLK_N:
            if(quit_prompt) {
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

    /* Arrow keys are deliberately not handled here: movement is polled in
     * update() so the build-up of speed is per-frame deterministic and
     * independent of OS key repeat. */

    return result;
}
void Skate::enter() {

    /* Fresh session on every entry: randomly located player, target, and
     * hole, kept at least MIN_SEP apart. */
    auto rand_x = [this]() -> float {
        return EDGE_MARGIN + (float)SDL_rand(fw->width - 2 * (int)EDGE_MARGIN);
    };
    auto rand_y = [this]() -> float {
        return EDGE_MARGIN + (float)SDL_rand(fw->height - 2 * (int)EDGE_MARGIN);
    };

    px = rand_x();
    py = rand_y();

    for(int i = 0; i < 100; i++) {
        tx = rand_x();
        ty = rand_y();
        if(hypotf(tx - px, ty - py) >= MIN_SEP) {
            break;
        }
    }

    for(int i = 0; i < 100; i++) {
        hx = rand_x();
        hy = rand_y();
        if(hypotf(hx - px, hy - py) >= MIN_SEP &&
           hypotf(hx - tx, hy - ty) >= MIN_SEP) {
            break;
        }
    }

    pvx = 0.0f;
    pvy = 0.0f;
    quit_prompt = false;
    won = false;
    for(int i = 0; i < NUM_GLEAMS; i++) {
        gleams[i].life = 0;
    }

    SDL_Log("skate: player (%.0f, %.0f), target (%.0f, %.0f), hole (%.0f, %.0f)",
            px, py, tx, ty, hx, hy);

    return;
}
void Skate::leave() {
    return;
}
void Skate::update() {

    const Uint64 cnt = fw->fr.get_cnt();

    /* Gleams: spawn periodically at random spots and fade out. These keep
     * animating even while the quit prompt is up (physics freezes, but the
     * ice keeps gleaming in the background). */
    if(cnt % GLEAM_EVERY == 0) {
        for(int i = 0; i < NUM_GLEAMS; i++) {
            if(gleams[i].life <= 0) {
                gleams[i].x = (float)SDL_rand(fw->width);
                gleams[i].y = (float)SDL_rand(fw->height);
                gleams[i].life = GLEAM_LIFE;
                break;
            }
        }
    }
    for(int i = 0; i < NUM_GLEAMS; i++) {
        if(gleams[i].life > 0) {
            gleams[i].life -= 1;
        }
    }

    if(!quit_prompt) {
        /* Slippery ice: arrows adjust the X and Y velocities and friction
         * slows them down each frame, so it takes time to build up speed
         * ("a little easing"). Holding an arrow ramps the velocity toward
         * the terminal v* = ACCEL*FRICTION/(1-FRICTION) (~7.2 px/frame)
         * over roughly 1/(1-FRICTION) (~25) frames; releasing lets friction
         * glide the player to a stop. */
        const bool *keys = SDL_GetKeyboardState(nullptr);
        if(keys[SDL_SCANCODE_LEFT])  { pvx -= ACCEL; }
        if(keys[SDL_SCANCODE_RIGHT]) { pvx += ACCEL; }
        if(keys[SDL_SCANCODE_UP])    { pvy -= ACCEL; }
        if(keys[SDL_SCANCODE_DOWN])  { pvy += ACCEL; }

        pvx *= FRICTION;
        pvy *= FRICTION;

        /* Optional clamp */
        const float speed = hypotf(pvx, pvy);
        if(speed > MAX_SPEED) {
            const float scale = MAX_SPEED / speed;
            pvx *= scale;
            pvy *= scale;
        }

        px += pvx;
        py += pvy;

        /* Keep the penguin on screen; stop at the edges */
        if(px < PENGUIN_W / 2.0f) {
            px = PENGUIN_W / 2.0f;
            pvx = 0.0f;
        } else if(px > fw->width - PENGUIN_W / 2.0f) {
            px = fw->width - PENGUIN_W / 2.0f;
            pvx = 0.0f;
        }
        if(py < PENGUIN_H / 2.0f) {
            py = PENGUIN_H / 2.0f;
            pvy = 0.0f;
        } else if(py > fw->height - PENGUIN_H / 2.0f) {
            py = fw->height - PENGUIN_H / 2.0f;
            pvy = 0.0f;
        }

        /* Collisions: hit the star to win, hit the hole to lose */
        if(hypotf(px - tx, py - ty) < HIT_RADIUS) {
            won = true;
            fw->transition("finish");
            return;
        }
        if(hypotf(px - hx, py - hy) < HIT_RADIUS) {
            won = false;
            fw->transition("finish");
            return;
        }
    }

    return;
}
void Skate::draw() {

    const Uint64 cnt = fw->fr.get_cnt();

    /* 1. The ice background covers the whole window */
    SDL_FRect dst = {
        .x = 0.0f,
        .y = 0.0f,
        .w = (float)fw->width,
        .h = (float)fw->height
    };
    SDL_RenderTexture(rend, bg, nullptr, &dst);

    /* 2. The hole in the ice: a dark circle (the background image's own
     * center hole stays as art) */
    filledCircleRGBA(rend, (Sint16)hx, (Sint16)hy, (Sint16)HIT_RADIUS, 0x0a, 0x14, 0x28, SDL_ALPHA_OPAQUE);
    aacircleRGBA(rend, (Sint16)hx, (Sint16)hy, (Sint16)HIT_RADIUS, 0x3a, 0x5a, 0x8a, SDL_ALPHA_OPAQUE);

    /* 3. Gleams: white sparkles that fade out */
    for(int i = 0; i < NUM_GLEAMS; i++) {
        if(gleams[i].life > 0) {
            const Uint8 a = (Uint8)(255 * gleams[i].life / GLEAM_LIFE);
            filledCircleRGBA(rend, (Sint16)gleams[i].x, (Sint16)gleams[i].y, 5,
                             0xFF, 0xFF, 0xFF, a);
        }
    }

    /* 4. The target: a hopping star */
    const float y_off = -fabsf(sinf((float)cnt * HOP_SPEED)) * HOP_AMP;
    SDL_FRect star_dst = {
        .x = tx - STAR_SIZE / 2.0f,
        .y = ty + y_off - STAR_SIZE / 2.0f,
        .w = STAR_SIZE,
        .h = STAR_SIZE
    };
    SDL_RenderTexture(rend, star, nullptr, &star_dst);

    /* 5. The penguin: animates while moving, flips when moving left */
    const int frame_w = penguin->w / PENGUIN_FRAMES;
    const float speed = hypotf(pvx, pvy);
    const int frame = speed > 0.5f ? (int)((cnt / ANIM_STEP) % PENGUIN_FRAMES) : 0;
    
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

    /* 6. Quit prompt overlay — drawn last, over the still-animating scene */
    if(quit_prompt) {
        roundedBoxRGBA(rend,
                      fw->width / 2 - 120, fw->height / 2 - 30,
                      fw->width / 2 + 120, fw->height / 2 + 30,
                      12,
                      0x10, 0x20, 0x40, 0xC0
        );
        string_bg_fg_rgba(rend, "Quit? (Y/N)",
                         fw->width / 2, fw->height / 2,
                         0x00, 0x00, 0x00, 0x00,
                         0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                         TextAlign::Center, TextVAlign::Middle
        );
    }

    /* Hint */
    string_bg_fg_rgba(rend, "Arrow keys to skate - ESC quits?",
                     fw->width / 2, fw->height - 20,
                     0x00, 0x00, 0x00, 0x80,
                     0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE,
                     TextAlign::Center, TextVAlign::Middle
    );

    return;
}
