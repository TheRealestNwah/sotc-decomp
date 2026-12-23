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
    unsigned int offset;
    ExStVol vol[8];
    char pad28C[0x2CC - 0x28C];
    int unk2CC;
    char pad2D0[8];
    int fd;
    int userParam;
} ExSt;

void Sg2ExStAdpcmWorkClear(int *p, int a);
int Sg2ExStAdpcmOpenFake(char *st);
int Sg2ExStAdpcmOpen(ExSt *st, ExStHdr *hdr, int a2, int a3, int a4, int a5);
int Sg2ExStAdpcmSetFd(ExSt *st, int fd);
int Sg2ExStAdpcmGetFd(ExSt *st);
int Sg2ExStAdpcmSetLsn(ExSt *st, int lsn);
int Sg2ExStAdpcmGetLsn(ExSt *st);
int Sg2ExStAdpcmGetTargetLsn(ExSt *st);
int Sg2ExStAdpcmSetUserParam(ExSt *st, int param);

#endif /* KERNEL_SG2EXSTADPCM_OPEN_H */
