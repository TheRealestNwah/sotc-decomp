#ifndef KERNEL_SG2SEP_H
#define KERNEL_SG2SEP_H

#include "port.h"

/* KERNEL Sg2 sequences (src/xff/KERNEL/sg2sep.c): the 32
 * sequence entries in B_000DD700, 0x50 bytes each. xNN fields are not
 * understood yet. */

/* Soft-float double, also read as its raw 64-bit pattern. */
typedef union {
    EE_LONG l;
    double d;
} SepTime;

typedef struct Sep {
    int status; /* 0 free, 2 stopped */
    int previous;
    int serial;
    int vab;
    int mod;
    int seq;
    int flags;
    int x1C;
    SepTime tick;  /* 0x20 */
    SepTime time;  /* 0x28 */
    SepTime count; /* 0x30 */
    int x38;
    int data;
    unsigned char *ptr;
    unsigned char skip;
    char pad45[3];
    unsigned int cmd;
    int x4C;
} Sep;

extern Sep B_000DD700[32];

int Sg2SepMidiOut(unsigned int id, int n, unsigned char *data);
int Sg2SepMasterVol(int vab, int volume);
void Sg2SepTickProc(void);
int Sg2SepInit(void);
void debug_sep_config(int i, char *out);

#endif /* KERNEL_SG2SEP_H */
