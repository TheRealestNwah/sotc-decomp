/* Parked: 11 diffs (was 106). Same builder as func_000183F0 (see include/manager/drawpacket.h) with its eight
   vertices on the stack; everything after the iosMallocAlign call matches. The Original only reorders the
   vertex stores within each vertex, which the asm chain between vertices reproduces. Remaining: the chain
   delays the stack adjustment and four other prologue instructions. */
#ifdef NONMATCHING
#include "manager/drawpacket.h"

typedef union { float f[4]; s128 q; } Vu;
static void *func_00019B78(int aa)
{
    Vu v[8];
    DrawPacketSet *set;
    int i;
    float one = 1.0f, mh = -0.5f, two = 2.0f, ms = -0.8660254f, ps = 0.8660254f;

    v[0].f[0] = 0.0f;
    v[0].f[1] = 0.0f;
    v[0].f[2] = one;
    v[0].f[3] = one;
    __asm__("" : "=m"(v[1].q) : "m"(v[0].q));
    v[1].f[0] = ms;
    v[1].f[1] = 0.0f;
    v[1].f[2] = mh;
    v[1].f[3] = one;
    __asm__("" : "=m"(v[2].q) : "m"(v[1].q));
    v[2].f[0] = 0.0f;
    v[2].f[1] = two;
    v[2].f[2] = 0.0f;
    v[2].f[3] = one;
    __asm__("" : "=m"(v[3].q) : "m"(v[2].q));
    v[3].f[0] = 0.0f;
    v[3].f[1] = 0.0f;
    v[3].f[2] = one;
    v[3].f[3] = one;
    __asm__("" : "=m"(v[4].q) : "m"(v[3].q));
    v[4].f[0] = ps;
    v[4].f[1] = 0.0f;
    v[4].f[2] = mh;
    v[4].f[3] = one;
    __asm__("" : "=m"(v[5].q) : "m"(v[4].q));
    v[5].f[0] = 0.0f;
    v[5].f[1] = two;
    v[5].f[2] = 0.0f;
    v[5].f[3] = one;
    __asm__("" : "=m"(v[6].q) : "m"(v[5].q));
    v[6].f[0] = ms;
    v[6].f[1] = 0.0f;
    v[6].f[2] = mh;
    v[6].f[3] = one;
    __asm__("" : "=m"(v[7].q) : "m"(v[6].q));
    v[7].f[0] = ps;
    v[7].f[1] = 0.0f;
    v[7].f[2] = mh;
    v[7].f[3] = one;
    set = iosMallocAlign(rootPtn, 0x1E0, 0x10);

    set->pkt[0] = (int *)((char *)set + 0x20);
    set->unk0 = 0x12;
    set->pkt[1] = (int *)((char *)set + 0x100);
    set->unk4 = 0;
    for (i = 0; i < 2; i++) {
        unsigned int j;
        int *q;

        *(s64 *)(set->pkt[i] + 0) = 0x6000000D;
        set->pkt[i][2] = 0x10000000;
        set->pkt[i][3] = 0;
        set->pkt[i][4] = 0;
        set->pkt[i][5] = 0;
        set->pkt[i][6] = 0x1000101;
        set->pkt[i][7] = 0x6C0103A0;
        *(s64 *)(set->pkt[i] + 8) = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        *(s64 *)(set->pkt[i] + 10) = 4;
        set->pkt[i][12] = 0;
        set->pkt[i][13] = 0;
        set->pkt[i][14] = 0;
        set->pkt[i][15] = 0x6C098000;
        *(s64 *)(set->pkt[i] + 18) = 0xDF00000004L;
        *(s64 *)(set->pkt[i] + 16) = (gsPrim(2, aa) << 47) | 0x1000400000008008L;
        q = set->pkt[i];
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        for (j = 0; j < 8; j++) {
            *(s128 *)q = v[j].q;
            q += 4;
        }
        *q++ = 0x14000012;
        *q++ = 0;
        *q++ = 0;
        *q++ = 0x10000000;
    }
    return set;
}
#endif
