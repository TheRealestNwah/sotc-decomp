#ifndef MANAGER_DRAWPACKET_H
#define MANAGER_DRAWPACKET_H

/* MANAGER prebuilt draw packets (func_00018228 to func_0001A190): each builder
 * allocates two copies of a VIF1/GIF packet with its vertex table copied in. */

typedef long s64;
typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    s64 l[2];
    int w[4];
} Quad;

/* A VIF code: STCYCL's immediate is the CL and WL cycle counts. */
typedef union {
    int w;
    struct {
        unsigned char cl, wl, num, cmd;
    } b;
} VifCode;

typedef struct {
    int unk0;
    int unk4;
    int *pkt[2]; /* the two copies, right after this header */
    int pad10[4];
} DrawPacketSet;

extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);

/* GS PRIM: the primitive type with AA1 when aa is set, alpha blending otherwise. */
static inline s64 gsPrim(int type, int aa)
{
    return ((s64)aa << 7) | (aa == 0 ? type | 0x40 : type);
}

#endif /* MANAGER_DRAWPACKET_H */
