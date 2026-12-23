/* Two-buffer draw packet of a wireframe cylinder: 10 rings of 12 points, then 11 lines between the
 * caps (see include/manager/drawpacket.h). The header constants held in variables are ones the
 * Original's compiler hoisted out of the outer loop. */
#include "manager/drawpacket.h"

typedef union {
    float f[4];
    s64 l[2];
} Vec;

extern float iosGetCosf(float);
extern float iosGetSinf(float);

static void *func_00019040(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x17A0, 0x10);

    set->unk0 = 0xC;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0xBE0);
    set->unk4 = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int j;
        int nloop;
        s64 prim;
        s64 vif;
        int regs;
        int *q;
        Vec u;
        Quad *p = (Quad *)set->pkt[k];

        regs = 0xDF;
        nloop = 4;
        vif = 0x600000BB;
        p[1].w[2] = 0x1000101;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[3].w[3] = 0x6C0D8000;
        prim = gsPrim(2, aa) << 47;
        p[0].l[0] = vif;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        p[2].l[1] = nloop;
        p[3].w[0] = 0;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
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
        q++;
        for (i = 0; i < 10; i++) {
            float y;
            unsigned long long last;

            *(s64 *)q = 0x100040000000800CL;
            *(s64 *)q = prim | *(s64 *)q;
            q++;
            q++;
            *(s64 *)q = (s64)regs << 32 | nloop;
            q++;
            q++;
            y = (float)i / 9.0f + -0.5f;
            for (j = 0; j < 12; j++) {
                float a = (float)j * 6.2831853f / 11.0f;
                Vec v;

                v.f[0] = iosGetCosf(a) * 0.5f;
                v.f[1] = y;
                v.f[2] = iosGetSinf(a) * 0.5f;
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
            last = 9;
            *q++ = i == last ? 0x6C038000 : 0x6C0D8000;
        }
        for (i = 0; i < 11; i++) {
            float a = (float)i * 6.2831853f / 11.0f;
            Vec lo;

            {
                Vec v;

                v.f[0] = iosGetCosf(a) * 0.5f;
                v.f[1] = -0.5f;
                v.f[2] = iosGetSinf(a) * 0.5f;
                v.f[3] = 1.0f;
                lo = v;
            }
            {
                Vec hi;

                {
                    Vec v;

                    v.f[0] = iosGetCosf(a) * 0.5f;
                    v.f[1] = 0.5f;
                    v.f[2] = iosGetSinf(a) * 0.5f;
                    v.f[3] = 1.0f;
                    *(Quad *)&hi = *(Quad *)&v;
                }
                *(s64 *)q = prim | 0x1000400000008002L;
                q++;
                q++;
                *(s64 *)q = (s64)regs << 32 | nloop;
                q++;
                q++;
                *(s128 *)q = ((Quad *)&lo)->q;
                q++;
                q++;
                q++;
                q++;
                *(s128 *)q = ((Quad *)&hi)->q;
                q++;
                q++;
                q++;
                q++;
                *q++ = 0x17000000;
                *q++ = 0;
                *q++ = 0;
                *q++ = i == 10 ? 0x10000000 : 0x6C038000;
            }
        }
    }
    return set;
}
