#ifndef KERNEL_GSPACKET_H
#define KERNEL_GSPACKET_H

#include "port.h"

typedef unsigned EE_LONG u64;

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u64 *tag;
    u64 *head;
    u64 *data;
    u64 *cur;
    int qwc;
    int size;
    int nloop;
    int err;
} GsPacket;

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
} GifTag;

typedef union {
    struct {
        int u, v, w, h;
    } rect;
    EE_LONG words[2];
} SpriteUV;

typedef union {
    s128 q;
    GifTag b;
} GifTagQ;

typedef struct {
    u64 w[6];
} Tail48;

u64 *gsRegBegin(void);
void gsRegEnd(void);
u64 *gsRegEndWithPtr(void);
void gsReglistBegin(void);
void gsReglistEnd(int prim);
void gsBox(float *rect, int *fill, int *line);
void gsBox2(float *rect, int *fill, int *line, int w);
void gsBoxLine(float *rect, int *color, int w);
void spriteNoTexFast(int x, int y, int w, int h, unsigned int z, int *rgba, int abe);
void spriteTexFast(int x, int y, int w, int h, unsigned int z, SpriteUV *uv, int *rgba, int abe);
void gsReg(EE_LONG reg, EE_LONG data);
void *getSpriteDrawFirst(void);
void gsReglist(void);
void iosTransTex(void *src, int dbp, int w, int h, int psm);
int getTWH(int n);

#endif /* KERNEL_GSPACKET_H */
