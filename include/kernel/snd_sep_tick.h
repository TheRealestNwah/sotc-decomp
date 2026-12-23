#ifndef KERNEL_SND_SEP_TICK_H
#define KERNEL_SND_SEP_TICK_H

#include "port.h"

typedef unsigned EE_LONG u64;

typedef struct {
    short unk0;
    short unk2;
    int id;
    union {
        struct {
            u64 lo : 34;
            u64 mode : 3;
        } b;
        int w;
        u64 d;
    } f;
    char pad10[0x10];
    float cur;
    float target;
    short volTarget;
    short vol;
    short unk2C;
    short unk2E;
    short unk30;
} SepVoice;

typedef struct SepData { int pad0; int id; } SepData;

typedef struct SepEntry SepEntry;

struct SepEntry {
    int state;
    int handle;
    EE_LONG flags;
    SepData *data;
    short a;
    short b;
    char pad18[0x34 - 0x18];
    int (*prepare)(SepEntry *);
    int (*tick)(SepEntry *);
    int pad3C;
    void (*done)(SepEntry *);
    char pad44[0x70 - 0x44];
};

void isysDebugSetSubThreadSleepProtection(int arg0);
void sndSepTickProc(void);

#endif /* KERNEL_SND_SEP_TICK_H */
