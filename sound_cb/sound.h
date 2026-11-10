#ifndef __SOUND_H__
#define __SOUND_H__

#include <SDL3/SDL.h>

class Sound {
public:
    SDL_AudioSpec spec;
    SDL_AudioStream *stream = nullptr;
    Uint8 *buf = nullptr;
    Uint32 len = 0;
    Uint32 loop_offset = 0;
    bool loop;  // should the playback be looped

    Sound(const char *filename, bool loop = false);
    ~Sound();

    void replay();
    static void SDLCALL callback(void *userdata, SDL_AudioStream *stream,
                          int additional_amount, int total_amount);
};

#endif  /* __SOUND_H__ */