#ifndef KERNEL_SG2SMFP_H
#define KERNEL_SG2SMFP_H

#include "port.h"

/* KERNEL Sg2 SMF player: the 8 player slots in B_000E0DC0, 0x80 bytes each.
 * xNN fields are not understood yet. */

/* Soft-float double, also read as its raw 64-bit pattern. */
typedef union {
    EE_LONG l;
    double d;
} SmfpTime;

typedef struct {
    int on; /* 0 free, 1 stopped, 2 playing, 3 paused with sound off, 4 paused */
    int a;
    int mod;
    int vab;
    int x10;
    int x14;
    int x18;
    int x1C;
    int x20; /* beat denominator */
    int x24; /* beat numerator */
    int x28;
    int x2C;
    double tempo;
    double d38; /* ticks per beat */
    double d40; /* time count delta per tick */
    double d48;
    double d50;
    double d58;
    unsigned char *p60; /* next event byte */
    unsigned char *p64;
    unsigned char status;
    unsigned char loopStatus;
    char pad6A[2];
    unsigned char *loopStart;
    int loopCount;
    char pad74[0x78 - 0x74];
    SmfpTime d78; /* playback speed in percent */
} Smfp;

extern Smfp B_000E0DC0[];

void debug_set_smfp_time_count_delta_per(int i, int delta);

#endif /* KERNEL_SG2SMFP_H */
