typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 view;
    u128 pos;
    u128 st;
    u128 color;
} GlVtx;

typedef struct {
    char *ctx;
    unsigned long *pkt;
    char pad8[4];
    int layer;
    int prim;
    char pad14[4];
    int texture;
    char pad1C[0x2C - 0x1C];
    int uv;
    char pad30[0x5C - 0x30];
    int persp;
    unsigned int fog;
    char pad64[0x1B0 - 0x64];
    union {
        unsigned long flags;
        struct {
            int lo;
            int kick;
        } w;
    } u;
    char pad1B8[0x1F0 - 0x1B8];
    GlVtx v[256];
    int n;
    float zscale;
    unsigned char adc[1];
} GlState;

extern GlState D_00130480;
extern float B_00147AA0[][16];
extern int B_001482A0;
extern void iosFTOI4Vector(int *, void *);
extern int iosDlGetLayer(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern const int RO_0013C9E0[];
extern void glEnd(void);
extern void glBeginWithDlLayerNo(int, int);

/* GS XYZ2/XYZ3 with fog. The data word goes through a pointer to the packet
   pointer and the register word through the global, so gcc reloads the
   packet pointer between them as the Original does. */
#define GL_XYZF(g, reg)                                                                        \
    {                                                                                          \
        unsigned long **pp = &(g)->pkt;                                                        \
        unsigned long *p = *pp;                                                                \
        *p++ = (unsigned long)xyz[0] | (unsigned long)xyz[1] << 16 |                           \
               (unsigned long)(unsigned int)((float)(xyz[2] >> 4) * D_00130480.zscale) << 32 | \
               (unsigned long)D_00130480.fog << 56;                                            \
        *pp = p;                                                                               \
        *D_00130480.pkt++ = reg;                                                               \
    }

static inline void pktAdd(GlState *g, unsigned long data, unsigned long reg)
{
    *g->pkt++ = data;
    *g->pkt++ = reg;
}

#define GL_XYZF2(g, reg)                                                            \
    {                                                                               \
        unsigned long **pp = &(g)->pkt;                                             \
        unsigned long *p = *pp;                                                     \
                                                                                    \
        *p++ = (unsigned long)xyz[0] | (unsigned long)xyz[1] << 16 |                \
               (unsigned long)0xFFFFFF << 32 | (unsigned long)D_00130480.fog << 56; \
        *pp = p;                                                                    \
        *D_00130480.pkt++ = reg;                                                    \
    }

/* Emits one vertex through one of two GNU nested functions: clipped (inlined by gcc, it reads n
   through the static chain) transforms the vertex and works out its clip flags, func_000121E8
   takes a position that is already in screen space. */
static void func_000124A0(int n)
{
    auto int func_000121E8(u128 *, u128 *, u128 *, u128 *) __asm__("func_000121E8");
    auto inline int clipped(u128 *, u128 *, u128 *, u128 *);

    int func_000121E8(u128 * view, u128 * pos, u128 * st, u128 * color)
    {
        int xyz[4];
        int rgba[4];
        int stq[4];
        int x;
        int y;
        int w;
        int h;
        int outside;

        __asm__ __volatile__("lqc2 vf23, 0x0(%1)\n"
                             "lqc2 vf24, 0x0(%2)\n"
                             "lqc2 vf25, 0x0(%3)\n"
                             "vnop\n"
                             "vftoi4.xyzw vf23, vf23\n"
                             "vftoi0.xyzw vf25, vf25\n"
                             "sqc2 vf24, 0x0(%5)\n"
                             "vnop\n"
                             "sqc2 vf23, 0x0(%0)\n"
                             "sqc2 vf23, 0x0(%4)\n"
                             "sqc2 vf25, 0x0(%6)\n"
                             :
                             : "r"(view), "r"(pos), "r"(st), "r"(color), "r"(xyz), "r"(stq),
                               "r"(rgba)
                             : "memory");
        xyz[0] += 0x8000;
        xyz[1] += 0x8000;
        pktAdd(&D_00130480,
               (unsigned long)rgba[0] | (unsigned long)rgba[1] << 8 | (unsigned long)rgba[2] << 16 |
                   (unsigned long)rgba[3] << 24 | (unsigned long)0x3F800000 << 32,
               1);
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                pktAdd(&D_00130480,
                       (unsigned int)stq[0] | (unsigned long)(unsigned int)stq[1] << 32, 2);
                break;
            case 1:
                iosFTOI4Vector(stq, st);
                {
                    unsigned long **pp = &D_00130480.pkt;
                    unsigned long *p = *pp;

                    *p++ = (unsigned int)stq[0] | (unsigned long)(unsigned int)stq[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        x = xyz[0];
        y = xyz[1];
        w = getDrawScreenWidth();
        h = getDrawScreenHeight();
        if (x < (0x7E0 - w) << 4 || y < (0x7E0 - h) << 4 || !(x < (w + 0x820) << 4) ||
            !(y < (h + 0x820) << 4))
            outside = 1;
        else
            outside = 0;
        if (outside)
            D_00130480.u.w.kick = RO_0013C9E0[D_00130480.prim];
        {
            GlState *g = &D_00130480;

            int kick = g->u.w.kick > 0;

            if (kick) {
                if (g->u.w.kick > 0)
                    g->u.w.kick--;
                GL_XYZF2(g, 0xC);
            } else {
                GL_XYZF2(g, 4);
            }
        }

        return 0;
    }

    inline int clipped(u128 * view, u128 * pos, u128 * st, u128 * color)
    {
        int xyz[4];
        int rgba[4];
        int stq[4];
        int clip;
        int kick;
        int adc;

        kick = 0;
        adc = 0;
        __asm__ __volatile__("lqc2 vf15, 0x0(%0)\n"
                             "lqc2 vf16, 0x10(%0)\n"
                             "lqc2 vf17, 0x20(%0)\n"
                             "lqc2 vf18, 0x30(%0)\n"
                             :
                             : "r"(D_00130480.ctx + 0x5E0));
        if (D_00130480.persp) {
            __asm__ __volatile__("lqc2 vf23, 0x0(%1)\n"
                                 "lqc2 vf24, 0x0(%2)\n"
                                 "lqc2 vf25, 0x0(%3)\n"
                                 "lqc2 vf11, 0x0(%4)\n"
                                 "lqc2 vf12, 0x10(%4)\n"
                                 "lqc2 vf13, 0x20(%4)\n"
                                 "lqc2 vf14, 0x30(%4)\n"
                                 "vmulax.xyzw ACC, vf11, vf23x\n"
                                 "vmadday.xyzw ACC, vf12, vf23y\n"
                                 "vmaddaz.xyzw ACC, vf13, vf23z\n"
                                 "vmaddw.xyzw vf10, vf14, vf23w\n"
                                 "lqc2 vf19, 0x0(%5)\n"
                                 "lqc2 vf20, 0x10(%5)\n"
                                 "lqc2 vf21, 0x20(%5)\n"
                                 "lqc2 vf22, 0x30(%5)\n"
                                 "vmulax.xyzw ACC, vf19, vf10x\n"
                                 "vmadday.xyzw ACC, vf20, vf10y\n"
                                 "vmaddaz.xyzw ACC, vf21, vf10z\n"
                                 "vmaddw.xyzw vf27, vf22, vf10w\n"
                                 "vmulax.xyzw ACC, vf15, vf10x\n"
                                 "vmadday.xyzw ACC, vf16, vf10y\n"
                                 "vmaddaz.xyzw ACC, vf17, vf10z\n"
                                 "vmaddw.xyzw vf26, vf18, vf10w\n"
                                 "vdiv Q, vf0w, vf27w\n"
                                 "vftoi0.xyzw vf25, vf25\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vclipw.xyz vf26, vf26w\n"
                                 "sqc2 vf25, 0x0(%9)\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf27, vf27, Q\n"
                                 "vmulq.w vf27, vf0, Q\n"
                                 "vmulq.xyz vf24, vf24, Q\n"
                                 "cfc2.ni %0, $vi18\n"
                                 "sqc2 vf24, 0x0(%8)\n"
                                 "vftoi4.xyz vf27, vf27\n"
                                 "sqc2 vf26, 0x0(%6)\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "sqc2 vf27, 0x0(%7)\n"
                                 : "=r"(clip)
                                 : "r"(pos), "r"(st), "r"(color), "r"(B_00147AA0[B_001482A0]),
                                   "r"(D_00130480.ctx + 0x660), "r"(view), "r"(xyz), "r"(stq),
                                   "r"(rgba)
                                 : "memory");
        } else {
            __asm__ __volatile__("lqc2 vf23, 0x0(%1)\n"
                                 "lqc2 vf24, 0x0(%2)\n"
                                 "lqc2 vf25, 0x0(%3)\n"
                                 "lqc2 vf11, 0x0(%4)\n"
                                 "lqc2 vf12, 0x10(%4)\n"
                                 "lqc2 vf13, 0x20(%4)\n"
                                 "lqc2 vf14, 0x30(%4)\n"
                                 "vmulax.xyzw ACC, vf11, vf23x\n"
                                 "vmadday.xyzw ACC, vf12, vf23y\n"
                                 "vmaddaz.xyzw ACC, vf13, vf23z\n"
                                 "vmaddw.xyzw vf10, vf14, vf23w\n"
                                 "lqc2 vf19, 0x0(%5)\n"
                                 "lqc2 vf20, 0x10(%5)\n"
                                 "lqc2 vf21, 0x20(%5)\n"
                                 "lqc2 vf22, 0x30(%5)\n"
                                 "vmulax.xyzw ACC, vf19, vf10x\n"
                                 "vmadday.xyzw ACC, vf20, vf10y\n"
                                 "vmaddaz.xyzw ACC, vf21, vf10z\n"
                                 "vmaddw.xyzw vf27, vf22, vf10w\n"
                                 "vmulax.xyzw ACC, vf15, vf10x\n"
                                 "vmadday.xyzw ACC, vf16, vf10y\n"
                                 "vmaddaz.xyzw ACC, vf17, vf10z\n"
                                 "vmaddw.xyzw vf26, vf18, vf10w\n"
                                 "vdiv Q, vf0w, vf27w\n"
                                 "vftoi0.xyzw vf25, vf25\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vclipw.xyz vf26, vf26w\n"
                                 "sqc2 vf25, 0x0(%9)\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf27, vf27, Q\n"
                                 "vmulq.w vf27, vf0, Q\n"
                                 "cfc2.ni %0, $vi18\n"
                                 "sqc2 vf24, 0x0(%8)\n"
                                 "vftoi4.xyz vf27, vf27\n"
                                 "sqc2 vf26, 0x0(%6)\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "sqc2 vf27, 0x0(%7)\n"
                                 : "=r"(clip)
                                 : "r"(pos), "r"(st), "r"(color), "r"(B_00147AA0[B_001482A0]),
                                   "r"(D_00130480.ctx + 0x660), "r"(view), "r"(xyz), "r"(stq),
                                   "r"(rgba)
                                 : "memory");
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                pktAdd(&D_00130480,
                       (unsigned int)stq[0] | (unsigned long)(unsigned int)stq[1] << 32, 2);
                break;
            case 1:
                iosFTOI4Vector(stq, st);
                {
                    unsigned long **pp = &D_00130480.pkt;
                    unsigned long *p = *pp;

                    *p++ = (unsigned int)stq[0] | (unsigned long)(unsigned int)stq[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned long)rgba[0] | (unsigned long)rgba[1] << 8 |
                       (unsigned long)rgba[2] << 16 | (unsigned long)rgba[3] << 24 |
                       (unsigned long)xyz[3] << 32,
                   1);
        else
            pktAdd(&D_00130480,
                   (unsigned long)rgba[0] | (unsigned long)rgba[1] << 8 |
                       (unsigned long)rgba[2] << 16 | (unsigned long)rgba[3] << 24 |
                       (unsigned long)0x3F800000 << 32,
                   1);
        switch (D_00130480.prim) {
        case 0:
            if (clip & 0x3F)
                kick = 1;
            break;
        case 1:
        case 2:
            if (n > 0 && (clip & 0xFFF)) {
                if (!((clip & 0x41) == 0x41 || (clip & 0x82) == 0x82 || (clip & 0x104) == 0x104 ||
                      (clip & 0x208) == 0x208 || (clip & 0x410) == 0x410))
                    adc = (clip & 0x820) != 0x820;
                kick = 1;
            }
            break;
        case 6:
            if (n > 0 && (clip & 0xFFF))
                kick = 1;
            break;
        case 5:
            if (n == 0 && (clip & 0x3F)) {
                D_00130480.u.flags |= 0x10;
                kick = 1;
            }
            if (n >= 2 && (clip & 0xFFF)) {
                if (!((clip & 0x41) == 0x41 || (clip & 0x82) == 0x82 || (clip & 0x104) == 0x104 ||
                      (clip & 0x208) == 0x208 || (clip & 0x410) == 0x410 ||
                      (clip & 0x820) == 0x820))
                    adc = 1;
                else if (((int)(D_00130480.u.flags >> 4) & 1))
                    adc = 0;
                else
                    adc = 1;
                kick = 1;
            }
            if ((int)(D_00130480.u.flags >> 4) & 1) {
                adc = 1;
                kick = 1;
            }
            break;
        case 3:
        case 4:
        default:
            if (n >= 2 && (clip & 0x3FFFF)) {
                if (!((clip & 0x1041) == 0x1041 || (clip & 0x2082) == 0x2082 ||
                      (clip & 0x4104) == 0x4104 || (clip & 0x8208) == 0x8208 ||
                      (clip & 0x10410) == 0x10410))
                    adc = (clip & 0x20820) != 0x20820;
                kick = 1;
            }
            break;
        }
        {
            GlState *g = &D_00130480;

            kick |= g->u.w.kick > 0;
            if (kick) {
                if (g->u.w.kick > 0)
                    g->u.w.kick--;
                GL_XYZF(g, 0xC);
            } else {
                GL_XYZF(g, 4);
            }
        }

        return adc;
    }

    if (D_00130480.ctx == 0)
        return;
    if ((int)(D_00130480.u.flags >> 3) & 1)
        D_00130480.adc[n] = clipped(&D_00130480.v[n].view, &D_00130480.v[n].pos,
                                    &D_00130480.v[n].st, &D_00130480.v[n].color);
    else
        func_000121E8(&D_00130480.v[n].view, &D_00130480.v[n].pos, &D_00130480.v[n].st,
                      &D_00130480.v[n].color);
    if (++D_00130480.n >= 256) {
        glEnd();
        {
            int l = D_00130480.layer;

            glBeginWithDlLayerNo(l, iosDlGetLayer());
        }
    }
}
