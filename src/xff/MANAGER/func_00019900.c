/* Same builder as func_000183F0 (see include/manager/drawpacket.h) with vertices on the stack. */
#include "manager/drawpacket.h"

static void *func_00019900(int aa)
{
    DrawPacketSet *set;
    int i;
    float r = 0.8f, n = -r, o = 1.0f, t = 2.0f;
    float v[10][4] __attribute__((aligned(16))) = {
        {r, 0.0f, n, o}, {0.0f, t, 0.0f, o}, {n, 0.0f, n, o}, {n, 0.0f, r, o}, {0.0f, t, 0.0f, o},
        {r, 0.0f, r, o}, {n, 0.0f, r, o},    {n, 0.0f, n, o}, {r, 0.0f, n, o}, {r, 0.0f, r, o},
    };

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
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        q++;
        for (j = 0; j < 10; j++) {
            *(s128 *)q = *(s128 *)v[j];
            q += 4;
        }
        *q++ = 0x14000012;
        *q++ = 0;
        *q++ = 0;
        *q++ = 0x10000000;
    }
    return set;
}
