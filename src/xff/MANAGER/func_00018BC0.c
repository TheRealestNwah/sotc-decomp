/* Parked: 150 diffs of 287 words, first attempt. Two-buffer display list of a wireframe sphere: 11 latitude
   rings and 12 meridians of 13 points (see include/manager/drawpacket.h for the family). Remaining: which
   constants gcc hoists out of the outer loop (its loop pass budget), and the registers that follow. */
#ifdef NONMATCHING
#include "manager/drawpacket.h"

typedef union {
    float f[4];
    s64 l[2];
} Vec;

extern float iosGetCosf(float);
extern float iosGetSinf(float);


static void *func_00018BC0(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x2BC0, 0x10);

    set->unk0 = 0xA;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x15F0);
    set->unk4 = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int j;
        int unpack = 0x6C0E8000;
        int nloop = 4;
        s64 prim;
        int *q;
        Vec u;
        Quad *p = (Quad *)set->pkt[k];

        p[1].w[2] = 0x1000101;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[2].l[1] = nloop;
        p[3].w[3] = unpack;
        p[0].l[0] = 0x6000015C;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        p[3].w[0] = 0;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        prim = gsPrim(2, aa) << 47;
        q = (int *)p;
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
        q += 1;
        for (i = 0; i < 11; i++) {
            float a = ((float)i + 1.0f) * 3.1415927f / 12.0f;
            float s = iosGetSinf(a);
            float c = iosGetCosf(a);

            *(s64 *)q = prim | 0x100040000000800DL;
            q++;
            q++;
            *(s64 *)q = 0xDF00000000L | nloop;
            q++;
            q++;
            for (j = 0; j < 13; j++) {
                float t = (float)j * 6.2831853f / 12.0f;
                Vec v;

                v.f[0] = s * iosGetCosf(t);
                v.f[1] = c;
                v.f[2] = s * iosGetSinf(t);
                v.f[3] = 1.0f;
                u = v;
                *(s128 *)q = ((Quad *)&u)->q;
                q++;
                q++;
                q++;
                q++;
            }
            *q++ = 0x14000012;
            *q++ = 0;
            *q++ = 0;
            *q++ = unpack;
        }
        for (i = 0; i < 12; i++) {
            float a = (float)i * 6.2831853f / 12.0f;
            float s = iosGetSinf(a);
            float c = iosGetCosf(a);

            *(s64 *)q = prim | 0x100040000000800DL;
            q++;
            q++;
            *(s64 *)q = 0xDF00000000L | nloop;
            q++;
            q++;
            for (j = 0; j < 13; j++) {
                float r = j == 12 ? 0.0f : iosGetSinf((float)j * 3.1415927f / 12.0f);
                Vec u2;
                Vec v;

                v.f[0] = c * r;
                v.f[1] = iosGetCosf((float)j * 3.1415927f / 12.0f);
                v.f[2] = s * r;
                v.f[3] = 1.0f;
                u2 = v;
                *(s128 *)q = ((Quad *)&u2)->q;
                q++;
                q++;
                q++;
                q++;
            }
            *q++ = 0x17000000;
            *q++ = 0;
            *q++ = 0;
            *q++ = i == 11 ? 0x10000000 : 0x6C0E8000;
        }
    }
    return set;
}
#endif
