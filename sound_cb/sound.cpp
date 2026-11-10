#include <SDL3/SDL.h>

#include "sound.h"

Sound::Sound(const char *filename, bool loop) {

    SDL_LoadWAV(filename, &spec, &buf, &len);
    stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &spec,
        nullptr,
        nullptr
    );

    this->loop = loop;
    if(loop) {
        SDL_SetAudioStreamGetCallback(stream, callback, (void *)this);
    }

    return;
}

Sound::~Sound() {

    SDL_free(buf);
    SDL_DestroyAudioStream(stream);

    return;
}

void Sound::replay() {

    SDL_ClearAudioStream(stream);
    SDL_PutAudioStreamData(stream, buf, len);
    SDL_ResumeAudioStreamDevice(stream);

    return;
}

void SDLCALL Sound::callback(void *userdata, SDL_AudioStream *stream,
                          int additional_amount, int total_amount) {
    Sound *s = (Sound *)userdata;
    if(s->loop) {
        Uint32 chunk;
        while(additional_amount > 0) {
            if(s->loop_offset + additional_amount <= s->len) {
                chunk = additional_amount;
            }
            else {
                chunk = s->len - s->loop_offset;
            }

            SDL_PutAudioStreamData(s->stream, s->buf + s->loop_offset, chunk);
            additional_amount -= chunk;
            s->loop_offset = (s->loop_offset + chunk) % s->len;
        }
    }

    return;
}
