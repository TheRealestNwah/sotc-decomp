#include "manager/drawpacket.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec;

extern float iosGetCosf(float);
extern float iosGetSinf(float);

/* A unit circle of 32 segments. The empty asms keep the order in which the Original builds and stores the
   packet's first two VIF codes. */
static void *func_00018778(int aa)
{
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x500, 0x10);
    int k;

    set->unk0 = 6;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x290);
    set->unk4 = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int *q;
        s64 prim;
        int cycle;
        int unpack;
        int nloop = 4;
        s64 nregs = 0xDF00000000L;
        Quad *p = (Quad *)set->pkt[k];

        __asm__ volatile("");
        cycle = 0x1000101;
        __asm__ volatile("" : "+r"(cycle));
        unpack = 0x6C0103A0;
        __asm__ volatile("" : "+r"(unpack));
        p[1].w[2] = cycle;
        __asm__("" : "+m"(p[1].w[2]));
        p[1].w[3] = unpack;
        p[0].l[0] = 0x60000026;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        prim = ((s64)aa << 7) | (aa == 0 ? 0x42 : 2);
        p[2].l[0] = (prim << 47) | 0x1000400000008002L;
        p[2].l[1] = nloop;
        p[3].w[0] = 0x10000000;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        p[3].w[3] = 0x6C228000;
        p[4].l[0] = (prim << 47) | 0x1000400000008021L;
        p[4].l[1] = nregs | nloop;
        q = (int *)(p + 5);
        for (i = 0; i < 33; i++) {
            float a = (float)i * 6.2831853f * 0.03125f;
            union {
                Vec v;
                s128 q;
            } u;
            Vec v;

            v.x = iosGetCosf(a);
            v.y = iosGetSinf(a);
            v.z = 0.0f;
            v.w = 1.0f;
            u.v = v;
            *(s128 *)q = u.q;
            q += 4;
        }
        *q++ = 0x14000012;
        *q++ = 0;
        *q++ = 0;
        *q++ = 0x10000000;
    }
    return set;
}
