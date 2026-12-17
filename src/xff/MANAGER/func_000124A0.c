#ifdef NONMATCHING /* Parked: 12 diffs (was 17; an empty asm after the color pointer setup, found by tools/sweep.py), same length. GL vertex emit: VU0 transform + clip, ST/RGBAQ/XYZF packet writes, per-prim kick/ADC rules, glEnd/glBegin at 256 vertices. Needs -fno-strict-aliasing (config/ee_cflags.json) for the Original packet store order. The else branch calls a GNU nested function (static chain in $v0, as in DebugSnapShot). Left: 12 diffs at 0x4C-0x8C (vertex base-address order and the n<<6 register), the iosFTOI4Vector argument registers at 0x284-0x290, bne vs bnel at 0x4CC, and sltiu vs slti at 0x4E8. Tried: decl-order and asm operand-order sweeps, 30 min permuter on an extern stand-in (pycparser cannot parse the nested function; best gain was a no-op duplicate branch). */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 view;
    u128 pos;
    u128 st;
    u128 color;
} GlVtx;

typedef struct {
    int n;
    int pad4[7];
    int xyz[4];
    int rgba[4];
    int st[4];
} GlOut;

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
extern void glEnd(void);
extern void glBeginWithDlLayerNo(int, int);

/* GS XYZ2/XYZ3 with fog. The data word goes through a pointer to the packet
   pointer and the register word through the global, so gcc reloads the
   packet pointer between them as the Original does. */
#define GL_XYZF(g, reg)                                                                                      {                                                                                                            unsigned long **pp = &(g)->pkt;                                                                          unsigned long *p = *pp;                                                                                                                                                                                           *p++ = (unsigned long)o.xyz[0] | (unsigned long)o.xyz[1] << 16 |                                                (unsigned long)(unsigned int)((float)(o.xyz[2] >> 4) * D_00130480.zscale) << 32 |                        (unsigned long)D_00130480.fog << 56;                                                              *pp = p;                                                                                                 *D_00130480.pkt++ = reg;                                                                             }

static inline void pktAdd(GlState *g, unsigned long data, unsigned long reg)
{
    *g->pkt++ = data;
    *g->pkt++ = reg;
}

static void func_000124A0(int n)
{
    GlOut o;
    GlOut *op;
    int clip;
    int kick;
    int adc;

    o.n = n;
    if (D_00130480.ctx == 0)
        return;
    if ((int)(D_00130480.u.flags >> 3) & 1) {
        u128 *view = &D_00130480.v[n].view;
        u128 *pos = &D_00130480.v[n].pos;
        u128 *st = &D_00130480.v[n].st;
        u128 *color = &D_00130480.v[n].color;
        __asm__ volatile("");

        op = &o;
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
                                 : "r"(pos), "r"(st), "r"(color), "r"(B_00147AA0[B_001482A0]), "r"(D_00130480.ctx + 0x660), "r"(view), "r"(o.xyz), "r"(o.st), "r"(o.rgba)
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
                                 : "r"(pos), "r"(st), "r"(color), "r"(B_00147AA0[B_001482A0]), "r"(D_00130480.ctx + 0x660), "r"(view), "r"(o.xyz), "r"(o.st), "r"(o.rgba)
                                 : "memory");
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                pktAdd(&D_00130480, (unsigned int)o.st[0] | (unsigned long)(unsigned int)o.st[1] << 32, 2);
                break;
            case 1:
                iosFTOI4Vector(op->st, st);
                pktAdd(&D_00130480, (unsigned int)o.st[0] | (unsigned long)(unsigned int)o.st[1] << 16, 3);
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned long)o.rgba[0] | (unsigned long)o.rgba[1] << 8 | (unsigned long)o.rgba[2] << 16 |
                       (unsigned long)o.rgba[3] << 24 | (unsigned long)o.xyz[3] << 32, 1);
        else
            pktAdd(&D_00130480,
                   (unsigned long)o.rgba[0] | (unsigned long)o.rgba[1] << 8 | (unsigned long)o.rgba[2] << 16 |
                       (unsigned long)o.rgba[3] << 24 | (unsigned long)0x3F800000 << 32, 1);
        switch (D_00130480.prim) {
        case 0:
            if (clip & 0x3F)
                kick = 1;
            break;
        case 1:
        case 2:
            if (op->n > 0 && (clip & 0xFFF)) {
                if (!((clip & 0x41) == 0x41 || (clip & 0x82) == 0x82 || (clip & 0x104) == 0x104 ||
                      (clip & 0x208) == 0x208 || (clip & 0x410) == 0x410))
                    adc = (clip & 0x820) != 0x820;
                kick = 1;
            }
            break;
        case 6:
            if (op->n > 0 && (clip & 0xFFF))
                kick = 1;
            break;
        case 5:
            if (op->n == 0 && (clip & 0x3F)) {
                D_00130480.u.flags |= 0x10;
                kick = 1;
            }
            if (op->n >= 2 && (clip & 0xFFF)) {
                if ((clip & 0x41) == 0x41 || (clip & 0x82) == 0x82 || (clip & 0x104) == 0x104 ||
                    (clip & 0x208) == 0x208 || (clip & 0x410) == 0x410 || (clip & 0x820) == 0x820)
                    adc = ((int)(D_00130480.u.flags >> 4) & 1) < 1;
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
            if (op->n >= 2 && (clip & 0x3FFFF)) {
                if (!((clip & 0x1041) == 0x1041 || (clip & 0x2082) == 0x2082 || (clip & 0x4104) == 0x4104 ||
                      (clip & 0x8208) == 0x8208 || (clip & 0x10410) == 0x10410))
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
        D_00130480.adc[o.n] = adc;
    } else {
        /* Nested in the Original: the caller passes the static chain in $v0. */
        auto void func_000121E8(void *view, void *pos, void *st, void *color) __asm__("func_000121E8");

        void func_000121E8(void *view, void *pos, void *st, void *color)
        {
        }

        func_000121E8(&D_00130480.v[n].view, &D_00130480.v[n].pos, &D_00130480.v[n].st, &D_00130480.v[n].color);
    }
    if (++D_00130480.n >= 256) {
        glEnd();
        { int l = D_00130480.layer; glBeginWithDlLayerNo(l, iosDlGetLayer()); }
    }
}
#endif
