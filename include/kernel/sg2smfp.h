#ifndef KERNEL_SG2SMFP_H
#define KERNEL_SG2SMFP_H

/* KERNEL Sg2 SMF player: the 8 player slots in B_000E0DC0, 0x80 bytes each.
 * xNN fields are not understood yet. */

/* Soft-float double, also read as its raw 64-bit pattern. */
typedef union {
    long l;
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
    int x20;
    int x24;
    int x28;
    int x2C;
    double tempo;
    double d38;
    double d40;
    double d48;
    double d50;
    double d58;
    unsigned char *p60;
    unsigned char *p64;
    char x68;
    char x69;
    char pad6A[2];
    int x6C;
    int x70;
    char pad74[0x78 - 0x74];
    SmfpTime d78;
} Smfp;

extern Smfp B_000E0DC0[];

#endif /* KERNEL_SG2SMFP_H */
