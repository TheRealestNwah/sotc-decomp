#ifndef KERNEL_IOSDCPARAM_H
#define KERNEL_IOSDCPARAM_H

#include "port.h"

typedef unsigned EE_LONG u64;

typedef unsigned EE_LONG u_long;

typedef int s128 __attribute__((mode(TI)));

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
    u64 REGS1 : 60;
} GifTag;

typedef struct {
    u64 data;
    u64 addr;
} AD;

typedef struct {
    u64 dmatag;
    unsigned int vif0;
    unsigned int vif1;
    union {
        s128 q;
        GifTag t;
    } tag;
    AD frame1;
    AD frame2;
    AD zbuf1;
    AD zbuf2;
    AD xyoffset1;
    AD xyoffset2;
    AD scissor1;
    AD scissor2;
    AD dthe;
    AD prmodecont;
    unsigned int end[4];
    u64 cdmatag;
    unsigned int cvif0;
    unsigned int cvif1;
    union {
        s128 q;
        GifTag t;
    } ctag;
    AD test1;
    AD prim;
    AD rgbaq;
    AD xyz2a;
    AD xyz2b;
    AD test2;
    unsigned int cend[4];
    int fbp;
    int zbp;
    unsigned short w;
    unsigned short h;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    EE_LONG flags;
} DC;

typedef struct {
    char pad[0x170];
    unsigned EE_LONG first : 1;
    unsigned EE_LONG second : 1;
    unsigned EE_LONG rest : 62;
    char pad178[0xC];
    int owner;
    char pad188[8];
} DCObj;

typedef struct {
    char pad0[0x60];
    u_long xyoffset1;
    u_long xyoffset1addr;
    u_long xyoffset2;
    u_long xyoffset2addr;
    u_long scissor1;
    u_long scissor1addr;
    u_long scissor2;
    u_long scissor2addr;
    char padA0[0x174 - 0xA0];
    int x;
    int y;
    int w;
    int h;
} DispCtx;

void iosScaleColorToONE(void *a0, void *a1);
int *iosCreateDC(void *heap, int count);
void iosReleaseDC(void *dc);
void iosSetDCParam(char *dc, int a, int b, int c, int d);
void iosSetDCClearParam(char *dc, int on, int r, int g, int b, int a);
void iosSetDCViewPort(DispCtx *dc, int x, int y, int w, int h);
void iosSetDCViewPortCenter(DispCtx *dc, int x, int y, int w, int h, int cx, int cy);
void iosSetDC(char *dc);
void iosPushDC(void *dc);
void iosPopDC(void);
int iosGetRootDC(void);
void iosSetRootDC(void);
int iosGetCurrentDC(void);
void iosSetCurrentDC(void);
void iosResetDC(char *dc);
void iosInitDC(void);
void *iosGetDCGroup(void);
void iosSetDCWithClear(DC *dc, int clear);
void _iosPushDC(DC *dc, int clear);
void iosPushDCWithClear(DC *dc);

#endif /* KERNEL_IOSDCPARAM_H */
