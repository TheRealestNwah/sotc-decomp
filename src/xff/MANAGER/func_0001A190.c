#include "manager/drawpacket.h"

extern s128 D_00135FB0[];

/* 10 vertex quadwords from D_00135FB0. The one-word q++ steps over the header reproduce the Original's
   loop size, which decides which constants gcc hoists before the pkt pointer. */
static void *func_0001A190(int aa)
{
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x220, 0x10);
    int i;

    set->unk0 = 0x14;
    set->pkt[0] = (int *)((char *)set + 0x20);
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
        *(s64 *)(set->pkt[i] + 8) = (gsPrim(5, aa) << 47) | 0x1000400000008000L;
        *(s64 *)(set->pkt[i] + 10) = 4;
        set->pkt[i][12] = 0;
        set->pkt[i][13] = 0;
        set->pkt[i][14] = 0;
        set->pkt[i][15] = 0x6C0B8000;
        *(s64 *)(set->pkt[i] + 18) = 0xDF00000004L;
        *(s64 *)(set->pkt[i] + 16) = (gsPrim(4, aa) << 47) | 0x100040000000800AL;
        q = set->pkt[i];
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        q++; q++; q++; q++;
        for (j = 0; j < 10; j++) {
            *(s128 *)q = D_00135FB0[j];
            q += 4;
        }
        *q++ = 0x14000014;
        *q++ = 0;
        *q++ = 0;
        *q++ = 0x10000000;
    }
    return set;
}
