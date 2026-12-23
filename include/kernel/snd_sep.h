#ifndef KERNEL_SND_SEP_H
#define KERNEL_SND_SEP_H

#include "port.h"

typedef struct {
    int unk0;
    int player;
} SepData;

/* A playing sequence. */
typedef struct SepEntry {
    int active;
    int id;
    union {
        struct {
            unsigned EE_LONG lo : 32;
            unsigned EE_LONG stop : 1;
            unsigned EE_LONG pause : 1;
            unsigned EE_LONG type : 3;
            unsigned EE_LONG on : 1;
            unsigned EE_LONG rest : 26;
        } b;
        int mode;
        EE_LONG d;
    } flags;
    SepData *data;
    short a;
    short b;
    int unk18;
    float volume; /* 0 to 1 */
    float pan;
    float panTarget;
    short volTarget; /* 0 to 127 */
    short vol;
    short unk2C;
    short unk2E;
    short unk30;
    int prepare;
    int tick;
    int unk3C;
    int done;
    int unk44;
    char *tickParam;
    char pad4C[0x14];
    int startTick;
    char pad64[0xC];
} SepEntry;

SepEntry *sndSepReq(int prepare, int tick, int done, int unk44, void (*init)(SepEntry *), int type, SepData *data);
SepEntry *sndSepPlayerSrh(int player, int a, int b);
SepEntry *sndSepPlayerSrh2(int player, int a);
void sndSepStopReq(SepEntry *e);
void sndSepSetVol(SepEntry *e, float volume);
void sndSepSetPan(SepEntry *e, float pan);
void sndSepSetDefaultParam(SepEntry *e);
void sndSepPauseAll(int pause);
void sndSepPause(SepEntry *e);
void sndSepCont(SepEntry *e);
void sndSepStopTypeAll(int type);
void sndSepInitTickParam(char *data, int count, int stride);
void sndSepInit(void);

#endif /* KERNEL_SND_SEP_H */
