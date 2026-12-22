/* Parked: 22 diffs, same length. Same builder as func_000183F0 (see include/manager/drawpacket.h) with ten
   vertices on the stack; everything after the iosMallocAlign call matches. Remaining: the Original only
   reorders the vertex stores within each vertex, where gcc here moves the last use of 2.0f and -0.8f ahead
   of the earlier vertices (func_00019B78 has the same difference). */
#ifdef NONMATCHING
#include "manager/drawpacket.h"

typedef union { float f[4]; s128 q; } Vu;
static void *func_00019900(int aa)
{
    Vu v[10];
    DrawPacketSet *set;
    int i;
    float r = 0.8f, n = -r, o = 1.0f, t = 2.0f;

    v[0].f[0] = r;
    v[0].f[1] = 0.0f;
    v[0].f[2] = n;
    v[0].f[3] = o;
    v[1].f[0] = 0.0f;
    v[1].f[1] = t;
    v[1].f[2] = 0.0f;
    v[1].f[3] = o;
    v[2].f[0] = n;
    v[2].f[1] = 0.0f;
    v[2].f[2] = n;
    v[2].f[3] = o;
    v[3].f[0] = n;
    v[3].f[1] = 0.0f;
    v[3].f[2] = r;
    v[3].f[3] = o;
    v[4].f[0] = 0.0f;
    v[4].f[1] = t;
    v[4].f[2] = 0.0f;
    v[4].f[3] = o;
    v[5].f[0] = r;
    v[5].f[1] = 0.0f;
    v[5].f[2] = r;
    v[5].f[3] = o;
    v[6].f[0] = n;
    v[6].f[1] = 0.0f;
    v[6].f[2] = r;
    v[6].f[3] = o;
    v[7].f[0] = n;
    v[7].f[1] = 0.0f;
    v[7].f[2] = n;
    v[7].f[3] = o;
    v[8].f[0] = r;
    v[8].f[1] = 0.0f;
    v[8].f[2] = n;
    v[8].f[3] = o;
    v[9].f[0] = r;
    v[9].f[1] = 0.0f;
    v[9].f[2] = r;
    v[9].f[3] = o;
    set = iosMallocAlign(rootPtn, 0x220, 0x10);

    set->pkt[0] = (int *)((char *)set + 0x20);
    set->unk0 = 0x10;
    set->pkt[1] = (int *)((char *)set + 0x120);
    set->unk4 = 0;
    for (i = 0; i < 2; i++) {
        unsigned int j;
        int *q;

        *(s64 *)(set->pkt[i] + 0) = 0x6000000F;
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
        set->pkt[i][15] = 0x6C0B8000;
        *(s64 *)(set->pkt[i] + 18) = 0xDF00000004L;
        *(s64 *)(set->pkt[i] + 16) = (gsPrim(2, aa) << 47) | 0x100040000000800AL;
        q = set->pkt[i];
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        for (j = 0; j < 10; j++) {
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
