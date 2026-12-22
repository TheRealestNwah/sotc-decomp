#include "manager/drawpacket.h"

extern Quad D_00135DC0[]; /* 12 strips of two vertex quadwords */

/* The one-word q++ steps over the header reproduce the Original's loop size, which decides which constants
   gcc hoists before the pkt pointer. */
static void *func_000189B0(int aa)
{
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x6A0, 0x10);
    int k;
    VifCode cycle;

    set->unk0 = 8;
    cycle.w = 0x1000000;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x360);
    set->unk4 = 0;
    cycle.w |= 0x101;
    for (k = 0; k < 2; k++) {
        int i;
        int nloop = 4;
        s64 nregs = 0xDF00000000L;
        s64 tag;
        int *q;
        Quad *p = (Quad *)set->pkt[k];

        p[0].l[0] = 0x60000033;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        p[1].w[2] = cycle.w;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[2].l[1] = nloop;
        p[3].w[0] = 0;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        p[3].w[3] = 0x6C038000;
        q = (int *)p;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        tag = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        for (i = 0; i < 12; i++) {
            *(s64 *)q = tag;
            q += 2;
            *(s64 *)q = nregs | nloop;
            q += 2;
            ((Quad *)q)->q = D_00135DC0[i * 2].q;
            q += 4;
            ((Quad *)q)->q = D_00135DC0[i * 2 + 1].q;
            q += 4;
            *q++ = 0x14000012;
            *q++ = 0;
            *q++ = 0;
            *q++ = i == 11 ? 0x10000000 : 0x6C038000;
        }
    }
    return set;
}
