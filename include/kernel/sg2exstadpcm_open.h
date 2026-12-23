#ifndef KERNEL_SG2EXSTADPCM_OPEN_H
#define KERNEL_SG2EXSTADPCM_OPEN_H

#include "port.h"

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

/* What Sg2StAdpcmOpen takes for one voice. */
typedef struct {
    int slot;
    int info;
    int buffer;
    int bufferSize;
    int x10;
    int x14;
} ExStVoice;

/* An external ADPCM stream; Stream in sg2mod.h is the same work as the module updates it. */
typedef struct {
    int state; /* 0 closed, 1 open */
    int x4;
    unsigned int flags; /* 0x8 */
    unsigned int openFlags; /* 0xC: flags takes this value when the stream opens */
    ExStVoice voice; /* 0x10 */
    ExStHdr hdr; /* 0x28 */
    unsigned EE_LONG channels; /* 0xA0: one bit a slot */
    char queue[0x180]; /* 0xA8 */
    int read; /* 0x228 */
    int write; /* 0x22C */
    int buffer; /* 0x230 */
    int bufferSize; /* 0x234 */
    int unk238;
    int unk23C;
    int start; /* 0x240 */
    int end; /* 0x244 */
    unsigned int position; /* 0x248 */
    ExStVol vol[8]; /* 0x24C */
    ExStVol volBackup[8]; /* 0x28C */
    int volume; /* 0x2CC */
    int volumeBackup; /* 0x2D0 */
    int readAddress; /* 0x2D4 */
    int fd;
    int userParam;
} ExSt;

void Sg2ExStAdpcmWorkClear(int *p, int a);
int Sg2ExStAdpcmOpenFake(ExSt *st);
int Sg2ExStAdpcmOpen(ExSt *st, ExStHdr *hdr, int a2, int a3, int a4, int a5);
int Sg2ExStAdpcmSetFd(ExSt *st, int fd);
int Sg2ExStAdpcmGetFd(ExSt *st);
int Sg2ExStAdpcmSetLsn(ExSt *st, int lsn);
int Sg2ExStAdpcmGetLsn(ExSt *st);
int Sg2ExStAdpcmGetTargetLsn(ExSt *st);
int Sg2ExStAdpcmSetUserParam(ExSt *st, int param);

#endif /* KERNEL_SG2EXSTADPCM_OPEN_H */
