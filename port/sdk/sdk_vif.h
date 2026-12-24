/*
 * VIF1 for the Native port: it unpacks data into VU1 memory, loads the
 * microcode the game sends and runs it: with its C translation when the host
 * registered one, else on the reference interpreter (render/vu1.c,
 * docs/vu1-microprograms.md). XGKICKs and the VIF's DIRECT data go to the
 * Render translator.
 */
#ifndef SOTC_PORT_SDK_VIF_H
#define SOTC_PORT_SDK_VIF_H

#include <stddef.h>
#include <stdint.h>

#include "vu1.h"

#ifdef __cplusplus
extern "C" {
#endif

struct gs_translator;

struct sdk_vif_stats {
    uint64_t direct;  /* qwords sent to PATH 2 */
    uint64_t runs;    /* microprogram calls (MSCAL, MSCNT) */
    uint64_t ignored; /* calls with no microcode, or that never ended */
    uint64_t translated; /* runs done by a C translation */
};

/* A C translation of the microprogram whose `size` bytes start micro memory:
 * `call` for MSCAL, `cont` for MSCNT. */
struct sdk_vif_program {
    const uint8_t *micro;
    size_t size;
    void (*call)(struct vu1 *vu, uint32_t addr);
    void (*cont)(struct vu1 *vu);
};

/* Registers the translations. The array and images must outlive their use; a
 * reset keeps them. NULL, 0 for none. */
void sdk_vif_set_programs(const struct sdk_vif_program *programs, int count);

/* The registers, as after a reset of the channel. */
void sdk_vif_reset(void);

/* Takes `words` 32-bit words of a VIF1 stream, the first of which is word
 * `at` of its quadword (DIRECT data aligns to one); codes and data may be
 * split between calls. */
void sdk_vif_feed(struct gs_translator *t, const uint8_t *data, uint32_t words, uint32_t at);

/* Whether the stream is inside DIRECT data. */
int sdk_vif_in_direct(void);

const struct sdk_vif_stats *sdk_vif_stats(void);
struct vu1 *sdk_vif_vu1(void);

#ifdef __cplusplus
}
#endif

#endif
