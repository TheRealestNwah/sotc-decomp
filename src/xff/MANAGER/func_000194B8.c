/* Two-buffer draw packet of a wireframe cone: 11 rings of 13 points, then 12 lines from the apex
 * (see include/manager/drawpacket.h). The header constants held in variables are ones the
 * Original's compiler hoisted out of the outer loop. */
#include "manager/drawpacket.h"

extern void *memset(void *, int, unsigned int);
typedef union {
    float f[4];
    s64 l[2];
} Vec;

extern float iosGetCosf(float);
extern float iosGetSinf(float);

static void *func_000194B8(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x1B40, 0x10);

    set->unk0 = 0xE;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0xDB0);
    set->unk4 = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int j;
        int nloop = 4;
        s64 vif;
        int regs = 0xDF;
        int *q;
        Vec u;
        Quad *p = (Quad *)set->pkt[k];

        vif = 0x600000D8;
        p[0].w[2] = 0x10000000;
        p[0].l[0] = vif;
        p[1].w[2] = 0x1000101;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[3].w[3] = 0x6C0E8000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        p[2].l[1] = nloop;
        p[3].w[0] = 0;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        {
            s64 prim = gsPrim(2, aa) << 47;

            q = (int *)p;
            q += 4;
            q += 4;
            q += 4;
            q += 4;
            for (i = 0; i < 11; i++) {
                float r;

                *(s64 *)q = prim | 0x100040000000800DL;
                q++;
                q++;
                *(s64 *)q = (s64)regs << 32 | nloop;
                q++;
                q++;
                r = (float)i / 10.0f;
                for (j = 0; j < 13; j++) {
                    float a = (float)j * 6.2831853f / 12.0f;
                    Vec v;

                    v.f[0] = r * 0.5f * iosGetCosf(a);
                    v.f[1] = r * 0.5f * iosGetSinf(a);
                    v.f[2] = r;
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
                *q++ = i == 10 ? 0x6C038000 : 0x6C0E8000;
            }
            for (i = 0; i < 12; i++) {
                float a = (float)i * 6.2831853f / 12.0f;
                Vec lo;

                memset(&lo, 0, 16);
                lo.f[3] = 1.0f;

                {
                    Vec hi;

                    {
                        Vec v;

                        v.f[0] = iosGetCosf(a) * 0.5f;
                        v.f[1] = iosGetSinf(a) * 0.5f;
                        v.f[2] = 1.0f;
                        v.f[3] = 1.0f;
                        *(Quad *)&hi = *(Quad *)&v;
                    }
                    *(s64 *)q = prim | 0x1000400000008002L;
                    q += 2;
                    *(s64 *)q = (s64)regs << 32 | nloop;
                    q += 2;
                    *(s128 *)q = ((Quad *)&lo)->q;
                    q += 2;
                    q += 2;
                    *(s128 *)q = ((Quad *)&hi)->q;
                    q += 2;
                    q += 2;
                    *q++ = 0x17000000;
                    *q++ = 0;
                    *q++ = 0;
                    *q++ = i == 11 ? 0x10000000 : 0x6C038000;
                }
            }
        }
    }
    return set;
}
