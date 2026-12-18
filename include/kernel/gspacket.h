#ifndef KERNEL_GSPACKET_H
#define KERNEL_GSPACKET_H

typedef unsigned long u64;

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

u64 *gsRegBegin(void);
void gsRegEnd(void);
u64 *gsRegEndWithPtr(void);
void gsReglistBegin(void);
void gsReglistEnd(int prim);
void gsBox(float *rect, int *fill, int *line);
void gsBox2(float *rect, int *fill, int *line, int w);
void gsBoxLine(float *rect, int *color, int w);

#endif /* KERNEL_GSPACKET_H */
