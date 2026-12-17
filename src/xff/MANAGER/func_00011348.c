typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 p[24];
    u128 pos[48];
    u128 st[24];
    u128 color[24];
    int n;
} Prim;

typedef struct {
    char *ctx;
    unsigned long *pkt;
    char pad8[0x18 - 8];
    int texture;
    char pad1C[0x2C - 0x1C];
    int uv;
    char pad30[0x5C - 0x30];
    int persp;
    unsigned int fog;
    char pad64[0x41F4 - 0x64];
    float zscale;
} GlState;

extern GlState D_00130480;
extern float B_00147AA0[][16];
extern int B_001482A0;
extern void iosFTOI4Vector(int *, void *);
extern int iosDlGetLayer(void);
extern void glEnd(void);
extern void glBeginWithDlLayerNo(int, int);

static inline void pktAdd(GlState *g, unsigned long data, unsigned long reg)
{
    *g->pkt++ = data;
    *g->pkt++ = reg;
}

static void func_00011348(Prim *pr)
{
    int xyz[4];
    int rgba[4];
    int st[4];
    int i;

    glBeginWithDlLayerNo(1, iosDlGetLayer());
    {
    register char *m asm("$3") = D_00130480.ctx + 0x660;
    __asm__ __volatile__("lqc2 vf19, 0x0(%0)\n"
                         "lqc2 vf20, 0x10(%0)\n"
                         "lqc2 vf21, 0x20(%0)\n"
                         "lqc2 vf22, 0x30(%0)\n"
                         :
                         : "r"(m));
    }
    for (i = 0; i < pr->n; i++) {
        float q;

        if (D_00130480.persp) {
            __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                                 "lqc2 vf28, 0x0(%2)\n"
                                 "lqc2 vf29, 0x0(%3)\n"
                                 "lqc2 vf11, 0x0(%7)\n"
                                 "lqc2 vf12, 0x10(%7)\n"
                                 "lqc2 vf13, 0x20(%7)\n"
                                 "lqc2 vf14, 0x30(%7)\n"
                                 "vmulax.xyzw ACC, vf11, vf27x\n"
                                 "vmadday.xyzw ACC, vf12, vf27y\n"
                                 "vmaddaz.xyzw ACC, vf13, vf27z\n"
                                 "vmaddw.xyzw vf27, vf14, vf27w\n"
                                 "vmulax.xyzw ACC, vf19, vf27x\n"
                                 "vmadday.xyzw ACC, vf20, vf27y\n"
                                 "vmaddaz.xyzw ACC, vf21, vf27z\n"
                                 "vmaddw.xyzw vf27, vf22, vf27w\n"
                                 "vdiv Q, vf0w, vf27w\n"
                                 "vmr32.zw vf28, vf0\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf27, vf27, Q\n"
                                 "vmulq.xz vf28, vf28, Q\n"
                                 "vftoi4.xyz vf27, vf27\n"
                                 "vftoi0.xyzw vf29, vf29\n"
                                 "sqc2 vf27, 0x0(%4)\n"
                                 "sqc2 vf28, 0x0(%5)\n"
                                 "sqc2 vf29, 0x0(%6)\n"
                                 "cfc2.ni $2, $vi22\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(q)
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz), "r"(st), "r"(rgba), "r"(B_00147AA0[B_001482A0])
                                 : "memory");
        } else {
            __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                                 "lqc2 vf28, 0x0(%2)\n"
                                 "lqc2 vf29, 0x0(%3)\n"
                                 "lqc2 vf11, 0x0(%7)\n"
                                 "lqc2 vf12, 0x10(%7)\n"
                                 "lqc2 vf13, 0x20(%7)\n"
                                 "lqc2 vf14, 0x30(%7)\n"
                                 "vmulax.xyzw ACC, vf11, vf27x\n"
                                 "vmadday.xyzw ACC, vf12, vf27y\n"
                                 "vmaddaz.xyzw ACC, vf13, vf27z\n"
                                 "vmaddw.xyzw vf27, vf14, vf27w\n"
                                 "vmulax.xyzw ACC, vf19, vf27x\n"
                                 "vmadday.xyzw ACC, vf20, vf27y\n"
                                 "vmaddaz.xyzw ACC, vf21, vf27z\n"
                                 "vmaddw.xyzw vf27, vf22, vf27w\n"
                                 "vdiv Q, vf0w, vf27w\n"
                                 "vmr32.zw vf28, vf0\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf27, vf27, Q\n"
                                 "vftoi4.xyz vf27, vf27\n"
                                 "vftoi0.xyzw vf29, vf29\n"
                                 "sqc2 vf27, 0x0(%4)\n"
                                 "sqc2 vf28, 0x0(%5)\n"
                                 "sqc2 vf29, 0x0(%6)\n"
                                 "cfc2.ni $2, $vi22\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(q)
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz), "r"(st), "r"(rgba), "r"(B_00147AA0[B_001482A0])
                                 : "memory");
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                {
                    unsigned long **pp = &D_00130480.pkt;
                    unsigned long *p = *pp;

                    *p++ = (unsigned int)st[0] | (unsigned long)(unsigned int)st[1] << 32;
                    *pp = p;
                    *D_00130480.pkt++ = 2;
                }
                break;
            case 1:
                iosFTOI4Vector(st, &pr->st[i]);
                {
                    unsigned long **pp = &D_00130480.pkt;
                    unsigned long *p = *pp;

                    *p++ = (unsigned int)st[0] | (unsigned long)(unsigned int)st[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned long)rgba[0] | (unsigned long)rgba[1] << 8 | (unsigned long)rgba[2] << 16 |
                       (unsigned long)rgba[3] << 24 | (unsigned long)*(unsigned int *)&q << 32, 1);
        else
            pktAdd(&D_00130480,
                   (unsigned long)rgba[0] | (unsigned long)rgba[1] << 8 | (unsigned long)rgba[2] << 16 |
                       (unsigned long)rgba[3] << 24 | (unsigned long)0x3F800000 << 32, 1);
        {
            GlState *g = &D_00130480;
            unsigned long **pp = &g->pkt;
            unsigned long *p = *pp;

            *p++ = (unsigned long)xyz[0] | (unsigned long)xyz[1] << 16 |
                   (unsigned long)(unsigned int)((float)(xyz[2] >> 4) * g->zscale) << 32 |
                   (unsigned long)g->fog << 56;
            *pp = p;
            *D_00130480.pkt++ = 4;
        }
    }
    glEnd();
}
