/*
 * SDL3 audio output: see sound_out.h.
 */
#include "sound_out.h"

#include <SDL3/SDL.h>

#include <stdlib.h>

enum { CHUNK_FRAMES = 256 };

struct SoundOut {
    struct spu2 *spu;
    SDL_AudioStream *stream;
    uint64_t frames;
};

static char error[256] = "";

static void set_error(const char *what)
{
    SDL_snprintf(error, sizeof error, "%s: %s", what, SDL_GetError());
}

const char *sound_out_error(void)
{
    return error;
}

/* Called on SDL's audio thread with the stream locked. */
static void SDLCALL feed(void *user, SDL_AudioStream *stream, int additional, int total)
{
    SoundOut *out = user;
    int16_t buf[CHUNK_FRAMES * 2];
    (void)total;
    while (additional > 0) {
        int frames = additional / 4 < CHUNK_FRAMES ? additional / 4 : CHUNK_FRAMES;
        if (frames <= 0)
            frames = 1;
        spu2_render(out->spu, buf, frames);
        out->frames += (uint64_t)frames;
        SDL_PutAudioStreamData(stream, buf, frames * 4);
        additional -= frames * 4;
    }
}

SoundOut *sound_out_open(struct spu2 *spu)
{
    SoundOut *out = calloc(1, sizeof *out);
    if (!out) {
        SDL_snprintf(error, sizeof error, "out of memory");
        return NULL;
    }
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        set_error("SDL_InitSubSystem(SDL_INIT_AUDIO)");
        free(out);
        return NULL;
    }
    out->spu = spu;
    const SDL_AudioSpec spec = { SDL_AUDIO_S16LE, 2, SPU2_RATE };
    out->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, out);
    if (!out->stream) {
        set_error("SDL_OpenAudioDeviceStream");
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        free(out);
        return NULL;
    }
    if (!SDL_ResumeAudioStreamDevice(out->stream)) {
        set_error("SDL_ResumeAudioStreamDevice");
        SDL_DestroyAudioStream(out->stream);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        free(out);
        return NULL;
    }
    return out;
}

void sound_out_close(SoundOut *out)
{
    if (!out)
        return;
    SDL_DestroyAudioStream(out->stream);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    free(out);
}

void sound_out_lock(SoundOut *out)
{
    SDL_LockAudioStream(out->stream);
}

void sound_out_unlock(SoundOut *out)
{
    SDL_UnlockAudioStream(out->stream);
}

uint64_t sound_out_frames(SoundOut *out)
{
    sound_out_lock(out);
    uint64_t frames = out->frames;
    sound_out_unlock(out);
    return frames;
}
