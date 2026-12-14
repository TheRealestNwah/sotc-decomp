/*
 * SDL3 audio output (sound/sound_out.c) on SDL's dummy audio driver: the
 * device pulls samples from the SPU2 model, and the lock holds rendering
 * off. Exits 77 (skipped) when no audio device can be opened.
 */
#include "check.h"
#include "sound_out.h"

#include <SDL3/SDL.h>

#include <stdlib.h>

int main(void)
{
    struct spu2 *spu = calloc(1, sizeof *spu);
    if (!spu)
        return 1;
    spu2_init(spu);
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    SoundOut *out = sound_out_open(spu);
    if (!out) {
        printf("test_sound_out: skipped (%s)\n", sound_out_error());
        free(spu);
        return 77;
    }

    /* The device asks for samples on its own thread. */
    uint64_t start = SDL_GetTicks();
    while (sound_out_frames(out) < SPU2_RATE / 10 && SDL_GetTicks() - start < 5000)
        SDL_Delay(10);
    CHECK(sound_out_frames(out) >= SPU2_RATE / 10);

    /* Nothing renders while locked (SDL's stream lock is recursive, so
     * reading the count inside it is fine). */
    sound_out_lock(out);
    uint64_t before = sound_out_frames(out);
    SDL_Delay(100);
    CHECK_EQ(sound_out_frames(out), before);
    sound_out_unlock(out);
    start = SDL_GetTicks();
    while (sound_out_frames(out) == before && SDL_GetTicks() - start < 5000)
        SDL_Delay(10);
    CHECK(sound_out_frames(out) > before);

    sound_out_close(out);
    SDL_Quit();
    free(spu);
    return check_finish("test_sound_out");
}
