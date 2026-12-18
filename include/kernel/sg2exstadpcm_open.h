#ifndef KERNEL_SG2EXSTADPCM_OPEN_H
#define KERNEL_SG2EXSTADPCM_OPEN_H

typedef struct {
    int magic;
    int info;
    char pad8[0x50];
    int rev[1];
} ExStRevHdr;

typedef struct {
    int w[0x1E];
} ExStHdr;

typedef struct {
    int a;
    int b;
} ExStVol;

typedef struct {
    char pad0[0x28];
    ExStHdr hdr;
    char padA0[0x230 - 0xA0];
    int unk230;
    int unk234;
    int unk238;
    int unk23C;
    int unk240;
    int unk244;
    char pad248[4];
    ExStVol vol[8];
    char pad28C[0x2CC - 0x28C];
    int unk2CC;
    char pad2D0[8];
    int unk2D8;
    int unk2DC;
} ExSt;

void Sg2ExStAdpcmWorkClear(int *p, int a);
int Sg2ExStAdpcmOpenFake(char *st);
int Sg2ExStAdpcmOpen(ExSt *st, ExStHdr *hdr, int a2, int a3, int a4, int a5);

#endif /* KERNEL_SG2EXSTADPCM_OPEN_H */
