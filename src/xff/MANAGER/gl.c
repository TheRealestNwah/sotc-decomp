/* The GL-style immediate mode layer: state, the matrix stack, vertices collected between glBegin
 * and glEnd, clipping of the primitives that need it, and the GS packets for all of it. */
#include "port.h"
#include "manager/gl.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern GlState D_00130480;
extern Matrix B_00147AA0[];       /* the matrix stack */
extern int B_001482A0;            /* its top */
extern unsigned int D_001356B0[]; /* bit number in the clip flags, per clip plane */
extern float D_001356C8[];        /* limit, per side of a clip plane */
extern char D_001356D0[];
extern Vec4 YUnitVector;
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern int iosDlGetLayer(void);
extern void iosDlChainTailCurrent(void *);
extern unsigned EE_LONG *iosGetPacketPtrPath1(void);
extern void iosSetPacketPtrPath1(unsigned EE_LONG *);
extern void iosFTOI4Vector(int *, void *);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void iosCopyMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern void iosGetSinCosf(float *out, float angle);
extern void setLight(void *, void *);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void *get_cur_camera_context(void);
extern float getFogFactor0(void);
extern float getFogFactor1(void);
extern void *memset(void *, int, unsigned int);

static void func_00010B10(GlPrim *prim);
static void func_00010EF8(GlPrim *in, GlPrim *out);
static void func_00011348(GlPrim *prim);
static void func_00011730(GlPrim *in, GlPrim *out);
static void func_00011AF0(void);
static void func_000120C8(int transform);
static void func_000124A0(int n);
static void func_000145C8(GlPrim *dst, GlPrim *src, int i);

/* The vertex functions reload the count for every store, as in the Original. */
#define VERTEX_COUNT (((volatile GlState *)&D_00130480)->n)

static const int RO_0013C9E0[8] = {1, 2, 2, 3, 3, 2, 2, 0};
static const int RO_0013CA00[8] = {0, 1, 2, 3, 3, 4, 5, 6};

static inline void pktAdd(GlState *g, unsigned EE_LONG data, unsigned EE_LONG reg)
{
    *g->pkt++ = data;
    *g->pkt++ = reg;
}

/* GS XYZ2/XYZ3 with fog. The data word goes through a pointer to the packet pointer and the
 * register word through the global, so gcc reloads the packet pointer between them. */
#define GL_XYZF(g, reg)                                                                        \
    {                                                                                          \
        unsigned EE_LONG **pp = &(g)->pkt;                                                        \
        unsigned EE_LONG *p = *pp;                                                                \
        *p++ = (unsigned EE_LONG)xyz[0] | (unsigned EE_LONG)xyz[1] << 16 |                           \
               (unsigned EE_LONG)(unsigned int)((float)(xyz[2] >> 4) * D_00130480.zScale) << 32 | \
               (unsigned EE_LONG)D_00130480.fog << 56;                                            \
        *pp = p;                                                                               \
        *D_00130480.pkt++ = reg;                                                               \
    }

/* The same for positions already in screen space, at the nearest depth. */
#define GL_XYZF2(g, reg)                                                            \
    {                                                                               \
        unsigned EE_LONG **pp = &(g)->pkt;                                             \
        unsigned EE_LONG *p = *pp;                                                     \
                                                                                    \
        *p++ = (unsigned EE_LONG)xyz[0] | (unsigned EE_LONG)xyz[1] << 16 |                \
               (unsigned EE_LONG)0xFFFFFF << 32 | (unsigned EE_LONG)D_00130480.fog << 56; \
        *pp = p;                                                                    \
        *D_00130480.pkt++ = reg;                                                    \
    }

#define GS_SET_ALPHA(a, b, c, d, fix)                                             \
    ((unsigned EE_LONG)(a) | ((unsigned EE_LONG)(b) << 2) | ((unsigned EE_LONG)(c) << 4) | \
     ((unsigned EE_LONG)(d) << 6) | ((unsigned EE_LONG)(fix) << 32))

inline static void Lerp(void *dst, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(29, (char *)(a));
        vu0_load(30, (char *)(b));
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(31) = vu0_bits(g8, 16);
        vu0_sub(&VF(30), VU0_XYZW, VF(30), VF(29));
        vu0_mul(&VF(30), VU0_XYZW, VF(30), vu0_bc(VF(31), 0));
        vu0_add(&VF(30), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(dst), 30);
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"
                         "lqc2 vf30, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf31\n"
                         "vsub.xyzw vf30, vf30, vf29\n"
                         "vmulx.xyzw vf30, vf30, vf31x\n"
                         "vadd.xyzw vf30, vf29, vf30\n"
                         "sqc2 vf30, 0x0(%0)\n"
                         :
                         : "r"(dst), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
#endif
}

inline static int Clip(void *dst, void *src)
{
    int c;
#ifdef TARGET_PC
    {
        vu0_load(27, (char *)(src));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(27), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(27), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(27), 2));
        vu0_madd(&VF(27), VU0_XYZW, VF(14), vu0_bc(VF(27), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(27), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(27), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(17), vu0_bc(VF(27), 2));
        vu0_madd(&VF(27), VU0_XYZW, VF(18), vu0_bc(VF(27), 3));
        vu0_clipw(VF(27), vu0_bc(VF(27), 3));
        vu0_store((char *)(dst), 27);
        c = vu0_clip;
    }
#else
    __asm__ __volatile__("lqc2 vf27, 0x0(%2)\n"
                         "vmulax.xyzw ACC, vf11, vf27x\n"
                         "vmadday.xyzw ACC, vf12, vf27y\n"
                         "vmaddaz.xyzw ACC, vf13, vf27z\n"
                         "vmaddw.xyzw vf27, vf14, vf27w\n"
                         "vmulax.xyzw ACC, vf15, vf27x\n"
                         "vmadday.xyzw ACC, vf16, vf27y\n"
                         "vmaddaz.xyzw ACC, vf17, vf27z\n"
                         "vmaddw.xyzw vf27, vf18, vf27w\n"
                         ".word 0x4BDBD9FF\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         "sqc2 vf27, 0x0(%1)\n"
                         "cfc2.ni %0, $vi18\n"
                         : "=&r"(c)
                         : "r"(dst), "r"(src));
#endif
    return c;
}

static inline void mulCurrentMatrix(Matrix *src)
{
    Matrix *m = &B_00147AA0[B_001482A0];
#ifdef TARGET_PC
    {
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 0x10);
        vu0_load(16, (char *)(m) + 0x20);
        vu0_load(17, (char *)(m) + 0x30);
        vu0_load(24, (char *)(src));
        vu0_load(25, (char *)(src) + 0x10);
        vu0_load(26, (char *)(src) + 0x20);
        vu0_load(27, (char *)(src) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(24), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(24), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(24), 2));
        vu0_madd(&VF(24), VU0_XYZW, VF(17), vu0_bc(VF(24), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(25), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(25), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(25), 2));
        vu0_madd(&VF(25), VU0_XYZW, VF(17), vu0_bc(VF(25), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(26), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(26), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(26), 2));
        vu0_madd(&VF(26), VU0_XYZW, VF(17), vu0_bc(VF(26), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(27), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(27), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(27), 2));
        vu0_madd(&VF(27), VU0_XYZW, VF(17), vu0_bc(VF(27), 3));
        vu0_store((char *)(m), 24);
        vu0_store((char *)(m) + 0x10, 25);
        vu0_store((char *)(m) + 0x20, 26);
        vu0_store((char *)(m) + 0x30, 27);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "lqc2 vf24, 0x0(%1)\n"
                         "lqc2 vf25, 0x10(%1)\n"
                         "lqc2 vf26, 0x20(%1)\n"
                         "lqc2 vf27, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         ".set reorder\n"
                         :
                         : "r"(m), "r"(src)
                         : "memory");
#endif
}

static inline void copyVector(void *dst, void *src)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        __builtin_memcpy(g8, (char *)(src), 16);
        __builtin_memcpy((char *)(dst), g8, 16);
    }
#else
    __asm__ __volatile__("lq $8, 0x0(%1)\n"
                         "sq $8, 0x0(%0)\n"
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "memory");
#endif
}

int glBeginWithDlLayerNo(int mode, int layer)
{
    GlState *gl;
    int aa1 = 0;
    int prim;

    D_00130480.n = 0;
    D_00130480.mode = mode;
    iosDlPushLayer(layer);
    switch (mode) {
    case 1:
    case 2:
        aa1 = D_00130480.lineSmooth;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        aa1 = D_00130480.polygonSmooth;
        break;
    case 0:
    case 8:
        break;
    default:
        return 1;
    }
    gl = &D_00130480;
    if (gl->pkt != 0)
        return -1;
    gl->suspended = 0;
    gl->pkt = iosGetPacketPtrPath1();
    gl->tag = (GlTag *)gl->pkt;
    if (gl->pkt == 0) {
        gl->suspended = 1;
        goto end;
    }
    gl->tag->giftag.q = 0;
    gl->tag->giftag.bits.eop = 1;
    gl->tag->giftag.bits.nreg = 1;
    gl->tag->giftag.bits.regs0 = 0xE;
    gl->pkt += 4;
    if (mode == 8)
        return 0;
    prim = RO_0013CA00[mode];
    gl->gouraud = 1;
    gl->prim = prim;
    gl->f1B8 = 0;
    gl->flags.w.kick = RO_0013C9E0[prim] - 1;
    gl->flags.bits.fanClipped = 0;
    if (gl->zWrite != 0) {
        unsigned EE_LONG **pp = &gl->pkt;
        unsigned EE_LONG *q = *pp;
        *q = ((unsigned EE_LONG)(gl->zTest + 1) << 17) | 0x1164A;
        q++;
        *pp = q + 1;
        *q = gl->context2 ? 0x48 : 0x47;
    } else {
        unsigned EE_LONG **pp = &gl->pkt;
        unsigned EE_LONG *q = *pp;
        *q = ((unsigned EE_LONG)(gl->zTest + 1) << 17) | 0x11001;
        q++;
        *pp = q + 1;
        *q = gl->context2 ? 0x48 : 0x47;
    }
    {
        GlState *g = &D_00130480;
        unsigned EE_LONG **pp = &g->pkt;
        unsigned EE_LONG *q = *pp;
        *q++ = (unsigned EE_LONG)g->prim | ((unsigned EE_LONG)g->gouraud << 3) |
               ((unsigned EE_LONG)g->texture << 4) | ((unsigned EE_LONG)g->fogEnable << 5) |
               ((unsigned EE_LONG)g->blend << 6) | ((unsigned EE_LONG)aa1 << 7) |
               ((unsigned EE_LONG)g->uv << 8) | ((unsigned EE_LONG)g->context2 << 9);
        *pp = q;
        *q = 0;
        *pp = q + 1;
    }
end:
    return 0;
}

/* Draws a clipped polygon. */
static void func_00010B10(GlPrim *pr)
{
    int xyz[4];
    int rgba[4];
    int st[4];
    int i;

    if (pr->n < 3)
        return;
    glBeginWithDlLayerNo(6, iosDlGetLayer());
#ifdef TARGET_PC
    {
        vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
        vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
        vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
        vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
        vu0_load(15, (char *)(D_00130480.camera + 0x5E0));
        vu0_load(16, (char *)(D_00130480.camera + 0x5E0) + 0x10);
        vu0_load(17, (char *)(D_00130480.camera + 0x5E0) + 0x20);
        vu0_load(18, (char *)(D_00130480.camera + 0x5E0) + 0x30);
        vu0_load(19, (char *)(D_00130480.camera + 0x660));
        vu0_load(20, (char *)(D_00130480.camera + 0x660) + 0x10);
        vu0_load(21, (char *)(D_00130480.camera + 0x660) + 0x20);
        vu0_load(22, (char *)(D_00130480.camera + 0x660) + 0x30);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x10(%0)\n"
                         "lqc2 vf13, 0x20(%0)\n"
                         "lqc2 vf14, 0x30(%0)\n"
                         "lqc2 vf15, 0x0(%1)\n"
                         "lqc2 vf16, 0x10(%1)\n"
                         "lqc2 vf17, 0x20(%1)\n"
                         "lqc2 vf18, 0x30(%1)\n"
                         "lqc2 vf19, 0x0(%2)\n"
                         "lqc2 vf20, 0x10(%2)\n"
                         "lqc2 vf21, 0x20(%2)\n"
                         "lqc2 vf22, 0x30(%2)\n"
                         :
                         : "r"(&B_00147AA0[B_001482A0]), "r"(D_00130480.camera + 0x5E0),
                           "r"(D_00130480.camera + 0x660));
#endif
    for (i = 0; i < pr->n; i++) {
        float q;

        if (D_00130480.persp) {
#ifdef TARGET_PC
            {
                int g2[4] = {0};
                vu0_load(27, (char *)(&pr->pos[i]));
                vu0_load(28, (char *)(&pr->st[i]));
                vu0_load(29, (char *)(&pr->color[i]));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(14), vu0_bc(VF(27), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(27), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_mr32(&VF(28), 12, VF(0));
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_mul(&VF(28), VU0_XYZ, VF(28), vu0_qreg());
                vu0_ftoi(&VF(27), VU0_XYZW, VF(27), 4);
                vu0_ftoi(&VF(29), VU0_XYZW, VF(29), 0);
                vu0_store((char *)(xyz), 27);
                vu0_store((char *)(st), 28);
                vu0_store((char *)(rgba), 29);
                __builtin_memcpy(g2, &vu0_q, 4);
                { int t_ = (int)(g2[0]);
                { __typeof__((q) + 0) d_; __builtin_memcpy(&d_, &t_, 4); q = d_; }
                }
            }
#else
            __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                                 "lqc2 vf28, 0x0(%2)\n"
                                 "lqc2 vf29, 0x0(%3)\n"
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
                                 "vmulq.xyz vf28, vf28, Q\n"
                                 "vftoi4.xyzw vf27, vf27\n"
                                 "vftoi0.xyzw vf29, vf29\n"
                                 "sqc2 vf27, 0x0(%4)\n"
                                 "sqc2 vf28, 0x0(%5)\n"
                                 "sqc2 vf29, 0x0(%6)\n"
                                 "cfc2.ni $2, $vi22\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(q)
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz),
                                   "r"(st), "r"(rgba)
                                 : "memory");
#endif
        } else {
#ifdef TARGET_PC
            {
                int g2[4] = {0};
                vu0_load(27, (char *)(&pr->pos[i]));
                vu0_load(28, (char *)(&pr->st[i]));
                vu0_load(29, (char *)(&pr->color[i]));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(14), vu0_bc(VF(27), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(27), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_mr32(&VF(28), 12, VF(0));
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_ftoi(&VF(27), VU0_XYZW, VF(27), 4);
                vu0_ftoi(&VF(29), VU0_XYZW, VF(29), 0);
                vu0_store((char *)(xyz), 27);
                vu0_store((char *)(st), 28);
                vu0_store((char *)(rgba), 29);
                __builtin_memcpy(g2, &vu0_q, 4);
                { int t_ = (int)(g2[0]);
                { __typeof__((q) + 0) d_; __builtin_memcpy(&d_, &t_, 4); q = d_; }
                }
            }
#else
            __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                                 "lqc2 vf28, 0x0(%2)\n"
                                 "lqc2 vf29, 0x0(%3)\n"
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
                                 "vftoi4.xyzw vf27, vf27\n"
                                 "vftoi0.xyzw vf29, vf29\n"
                                 "sqc2 vf27, 0x0(%4)\n"
                                 "sqc2 vf28, 0x0(%5)\n"
                                 "sqc2 vf29, 0x0(%6)\n"
                                 "cfc2.ni $2, $vi22\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(q)
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz),
                                   "r"(st), "r"(rgba)
                                 : "memory");
#endif
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0: {
                unsigned EE_LONG **pp = &D_00130480.pkt;
                unsigned EE_LONG *p = *pp;

                *p++ = (unsigned int)st[0] | (unsigned EE_LONG)(unsigned int)st[1] << 32;
                *pp = p;
                *D_00130480.pkt++ = 2;
            } break;
            case 1:
                iosFTOI4Vector(st, &pr->st[i]);
                {
                    unsigned EE_LONG **pp = &D_00130480.pkt;
                    unsigned EE_LONG *p = *pp;

                    *p++ = (unsigned int)st[0] | (unsigned EE_LONG)(unsigned int)st[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)*(unsigned int *)&q << 32,
                   1);
        else
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)0x3F800000 << 32,
                   1);
        {
            GlState *g = &D_00130480;
            unsigned EE_LONG **pp = &g->pkt;
            unsigned EE_LONG *p = *pp;

            *p++ = (unsigned EE_LONG)xyz[0] | (unsigned EE_LONG)xyz[1] << 16 |
                   (unsigned EE_LONG)(unsigned int)((float)(xyz[2] >> 4) * g->zScale) << 32 |
                   (unsigned EE_LONG)g->fog << 56;
            *pp = p;
            *D_00130480.pkt++ = 4;
        }
    }
    glEnd();
}

/* Clips a polygon against the six planes of the view volume, one plane at a time. */
static void func_00010EF8(GlPrim *in, GlPrim *out)
{
    GlPrim *buf[2];
    unsigned int plane;

    buf[0] = in;
    buf[1] = out;
#ifdef TARGET_PC
    {
        vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
        vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
        vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
        vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
        vu0_load(15, (char *)(D_00130480.camera + 0x5E0));
        vu0_load(16, (char *)(D_00130480.camera + 0x5E0) + 0x10);
        vu0_load(17, (char *)(D_00130480.camera + 0x5E0) + 0x20);
        vu0_load(18, (char *)(D_00130480.camera + 0x5E0) + 0x30);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x10(%0)\n"
                         "lqc2 vf13, 0x20(%0)\n"
                         "lqc2 vf14, 0x30(%0)\n"
                         "lqc2 vf15, 0x0(%1)\n"
                         "lqc2 vf16, 0x10(%1)\n"
                         "lqc2 vf17, 0x20(%1)\n"
                         "lqc2 vf18, 0x30(%1)\n"
                         :
                         : "r"(&B_00147AA0[B_001482A0]), "r"(D_00130480.camera + 0x5E0));
#endif
    for (plane = 0; plane < 6; plane++) {
        unsigned int a = D_001356B0[plane];
        int bit = 1 << a;
        unsigned int axis = a >> 1;
        unsigned int sgn = a & 1;
        unsigned int mask = (bit << 6) | bit;
        float d0;
        float d1;
        int i;
        GlPrim *t;

        Clip(&buf[0]->p[0], &buf[0]->pos[0]);
        d1 = buf[0]->p[0][axis] - buf[0]->p[0][3] * D_001356C8[sgn];
        if (d1 < 0.0f) {
            d1 = -d1;
        }
        buf[1]->n = 0;
        for (i = 0; i < buf[0]->n; i++) {
            int j = (i + 1) % buf[0]->n;
            int c = Clip(&buf[0]->p[j], &buf[0]->pos[j]);

            d0 = d1;
            d1 = buf[0]->p[j][axis] - buf[0]->p[j][3] * D_001356C8[sgn];
            if (d1 < 0.0f) {
                d1 = -d1;
            }
            c &= mask;
            if (c == 0) {
                func_000145C8(buf[1], buf[0], i);
            } else if (c == 1 << D_001356B0[plane]) {
                GlPrim *o;
                GlPrim *s;
                int n;
                float f;

                func_000145C8(buf[1], buf[0], i);
                o = buf[1];
                s = buf[0];
                n = o->n;
                f = d0 / (d0 + d1);
                Lerp(&o->pos[n], &s->pos[i], &s->pos[j], f);
                Lerp(&o->st[n], &s->st[i], &s->st[j], f);
                Lerp(&o->color[n], &s->color[i], &s->color[j], f);
                o->n = n + 1;
            } else if (c == (1 << D_001356B0[plane]) << 6) {
                GlPrim *o = buf[1];
                GlPrim *s = buf[0];
                int n = o->n;
                float f = d1 / (d0 + d1);

                Lerp(&o->pos[n], &s->pos[j], &s->pos[i], f);
                Lerp(&o->st[n], &s->st[j], &s->st[i], f);
                Lerp(&o->color[n], &s->color[j], &s->color[i], f);
                o->n = n + 1;
            }
        }
        t = buf[0];
        buf[0] = buf[1];
        buf[1] = t;
        t->n = 0;
    }
    func_00010B10(buf[0]);
}

/* Draws a clipped line. */
static void func_00011348(GlPrim *pr)
{
    int xyz[4];
    int rgba[4];
    int st[4];
    int i;

    glBeginWithDlLayerNo(1, iosDlGetLayer());
    {
        register char *m REGPIN("$3") = D_00130480.camera + 0x660;
#ifdef TARGET_PC
        {
            vu0_load(19, (char *)(m));
            vu0_load(20, (char *)(m) + 0x10);
            vu0_load(21, (char *)(m) + 0x20);
            vu0_load(22, (char *)(m) + 0x30);
        }
#else
        __asm__ __volatile__("lqc2 vf19, 0x0(%0)\n"
                             "lqc2 vf20, 0x10(%0)\n"
                             "lqc2 vf21, 0x20(%0)\n"
                             "lqc2 vf22, 0x30(%0)\n"
                             :
                             : "r"(m));
#endif
    }
    for (i = 0; i < pr->n; i++) {
        float q;

        if (D_00130480.persp) {
#ifdef TARGET_PC
            {
                int g2[4] = {0};
                vu0_load(27, (char *)(&pr->pos[i]));
                vu0_load(28, (char *)(&pr->st[i]));
                vu0_load(29, (char *)(&pr->color[i]));
                vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
                vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
                vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
                vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(14), vu0_bc(VF(27), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(27), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_mr32(&VF(28), 12, VF(0));
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_mul(&VF(28), 5, VF(28), vu0_qreg());
                vu0_ftoi(&VF(27), VU0_XYZ, VF(27), 4);
                vu0_ftoi(&VF(29), VU0_XYZW, VF(29), 0);
                vu0_store((char *)(xyz), 27);
                vu0_store((char *)(st), 28);
                vu0_store((char *)(rgba), 29);
                __builtin_memcpy(g2, &vu0_q, 4);
                { int t_ = (int)(g2[0]);
                { __typeof__((q) + 0) d_; __builtin_memcpy(&d_, &t_, 4); q = d_; }
                }
            }
#else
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
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz),
                                   "r"(st), "r"(rgba), "r"(&B_00147AA0[B_001482A0])
                                 : "memory");
#endif
        } else {
#ifdef TARGET_PC
            {
                int g2[4] = {0};
                vu0_load(27, (char *)(&pr->pos[i]));
                vu0_load(28, (char *)(&pr->st[i]));
                vu0_load(29, (char *)(&pr->color[i]));
                vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
                vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
                vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
                vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(14), vu0_bc(VF(27), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(27), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(27), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(27), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(27), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_mr32(&VF(28), 12, VF(0));
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_ftoi(&VF(27), VU0_XYZ, VF(27), 4);
                vu0_ftoi(&VF(29), VU0_XYZW, VF(29), 0);
                vu0_store((char *)(xyz), 27);
                vu0_store((char *)(st), 28);
                vu0_store((char *)(rgba), 29);
                __builtin_memcpy(g2, &vu0_q, 4);
                { int t_ = (int)(g2[0]);
                { __typeof__((q) + 0) d_; __builtin_memcpy(&d_, &t_, 4); q = d_; }
                }
            }
#else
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
                                 : "r"(&pr->pos[i]), "r"(&pr->st[i]), "r"(&pr->color[i]), "r"(xyz),
                                   "r"(st), "r"(rgba), "r"(&B_00147AA0[B_001482A0])
                                 : "memory");
#endif
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0: {
                unsigned EE_LONG **pp = &D_00130480.pkt;
                unsigned EE_LONG *p = *pp;

                *p++ = (unsigned int)st[0] | (unsigned EE_LONG)(unsigned int)st[1] << 32;
                *pp = p;
                *D_00130480.pkt++ = 2;
            } break;
            case 1:
                iosFTOI4Vector(st, &pr->st[i]);
                {
                    unsigned EE_LONG **pp = &D_00130480.pkt;
                    unsigned EE_LONG *p = *pp;

                    *p++ = (unsigned int)st[0] | (unsigned EE_LONG)(unsigned int)st[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)*(unsigned int *)&q << 32,
                   1);
        else
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)0x3F800000 << 32,
                   1);
        {
            GlState *g = &D_00130480;
            unsigned EE_LONG **pp = &g->pkt;
            unsigned EE_LONG *p = *pp;

            *p++ = (unsigned EE_LONG)xyz[0] | (unsigned EE_LONG)xyz[1] << 16 |
                   (unsigned EE_LONG)(unsigned int)((float)(xyz[2] >> 4) * g->zScale) << 32 |
                   (unsigned EE_LONG)g->fog << 56;
            *pp = p;
            *D_00130480.pkt++ = 4;
        }
    }
    glEnd();
}

/* Clips a line against the six planes of the view volume, one plane at a time. */
static void func_00011730(GlPrim *a0, GlPrim *a1)
{
    GlPrim *buf[2];
    unsigned int plane;
    buf[0] = a0;
    buf[1] = a1;
#ifdef TARGET_PC
    {
        vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
        vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
        vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
        vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
        vu0_load(15, (char *)(D_00130480.camera + 0x5E0));
        vu0_load(16, (char *)(D_00130480.camera + 0x5E0) + 0x10);
        vu0_load(17, (char *)(D_00130480.camera + 0x5E0) + 0x20);
        vu0_load(18, (char *)(D_00130480.camera + 0x5E0) + 0x30);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x10(%0)\n"
                         "lqc2 vf13, 0x20(%0)\n"
                         "lqc2 vf14, 0x30(%0)\n"
                         "lqc2 vf15, 0x0(%1)\n"
                         "lqc2 vf16, 0x10(%1)\n"
                         "lqc2 vf17, 0x20(%1)\n"
                         "lqc2 vf18, 0x30(%1)\n"
                         :
                         : "r"(&B_00147AA0[B_001482A0]), "r"(D_00130480.camera + 0x5E0));
#endif
    for (plane = 0; plane < 6; plane++) {
        unsigned int a = D_001356B0[plane];
        int bit = 1 << a;
        int bit6 = bit << 6;
        unsigned int axis = a >> 1;
        unsigned int mask = bit6 | bit;
        int sgn = a & 1;
        float d0;
        float d1;
        int c;
        Clip(&buf[0]->p[0], &buf[0]->pos[0]);
        c = Clip(&buf[0]->p[1], &buf[0]->pos[1]);
        if (c == 0xFFF) {
            break;
        }
        if ((c & 0x41) == 0x41) {
            return;
        }
        if ((c & 0x82) == 0x82) {
            return;
        }
        if ((c & 0x104) == 0x104) {
            return;
        }
        if ((c & 0x208) == 0x208) {
            return;
        }
        if ((c & 0x410) == 0x410) {
            return;
        }
        if ((c & 0x820) == 0x820) {
            return;
        }
        c &= mask;
        if (c == 0) {
            continue;
        }
        d0 = buf[0]->p[0][axis] - buf[0]->p[0][3] * D_001356C8[sgn];
        if (d0 < 0.0f) {
            d0 = -d0;
        }
        d1 = buf[0]->p[1][axis] - buf[0]->p[1][3] * D_001356C8[sgn];
        if (d1 < 0.0f) {
            d1 = -d1;
        }
        if ((c & mask) == bit) {
            GlPrim *o;
            GlPrim *s;
            int n;
            float f;
            func_000145C8(buf[1], buf[0], 0);
            o = buf[1];
            s = buf[0];
            n = o->n;
            f = d0 / (d0 + d1);
            Lerp(&o->pos[n], &s->pos[0], &s->pos[1], f);
            Lerp(&o->st[n], &s->st[0], &s->st[1], f);
            Lerp(&o->color[n], &s->color[0], &s->color[1], f);
            o->n = n + 1;
        } else if ((c & mask) == bit6) {
            GlPrim *o = buf[1];
            GlPrim *s = buf[0];
            int n = o->n;
            float f = d0 / (d0 + d1);
            Lerp(&o->pos[n], &s->pos[0], &s->pos[1], f);
            Lerp(&o->st[n], &s->st[0], &s->st[1], f);
            Lerp(&o->color[n], &s->color[0], &s->color[1], f);
            o->n = n + 1;
            func_000145C8(buf[1], buf[0], 1);
        }
        {
            GlPrim *t = buf[0];
            buf[0] = buf[1];
            buf[1] = t;
            t->n = 0;
        }
    }

    func_00011348(buf[0]);
}

/* Collects the marked primitives and clips them. */
static void func_00011AF0(void)
{
    int n = D_00130480.n;
    int i, j, k;

    switch (D_00130480.prim) {
    case 1:
    case 2:
        if (n < 2)
            return;
        for (i = 1; i < n; i++) {
            if (D_00130480.clipped[i]) {
                GlPrim *o, *o1;
                int c;
                j = i - 1;
                c = 2;
                ASM_BARRIER_VOLATILE("");
                o = &D_00130480.work[0];
                o1 = &D_00130480.work[1];
                for (k = 0; j <= i; j++, k++) {
                    GlVertex *src = &D_00130480.v[j];
                    *(s128 *)o->p[k] = src->q.view;
                    o->pos[k] = src->q.pos;
                    o->st[k] = src->q.st;
                    o->color[k] = src->q.color;
                }
                o->n = c;
                o1->n = 0;
                func_00011730(&D_00130480.work[0], &D_00130480.work[1]);
            }
        }
        break;
    case 3:
    case 4:
        if (n < 3)
            return;
        for (i = 2; i < n; i++) {
            if (D_00130480.clipped[i]) {
                GlPrim *o, *o1;
                int c;
                j = i - 2;
                c = 3;
                ASM_BARRIER_VOLATILE("");
                o = &D_00130480.work[0];
                o1 = &D_00130480.work[1];
                for (k = 0; j <= i; j++, k++) {
                    GlVertex *src = &D_00130480.v[j];
                    *(s128 *)o->p[k] = src->q.view;
                    o->pos[k] = src->q.pos;
                    o->st[k] = src->q.st;
                    o->color[k] = src->q.color;
                }
                o->n = c;
                o1->n = 0;
                func_00010EF8(&D_00130480.work[0], &D_00130480.work[1]);
            }
        }
        break;
    case 5:
        if (n < 3)
            return;
        for (i = 2; i < n; i++) {
            if (D_00130480.clipped[i]) {
                GlPrim *o = &D_00130480.work[0];
                GlPrim *o1 = &D_00130480.work[1];
                GlVertex *src = &D_00130480.v[0];
                *(s128 *)o->p[0] = src->q.view;
                o->pos[0] = D_00130480.v[0].q.pos;
                o->st[0] = D_00130480.v[0].q.st;
                o->color[0] = D_00130480.v[0].q.color;
                for (j = i - 1, k = 1; j <= i; j++, k++) {
                    GlVertex *src = &D_00130480.v[j];
                    *(s128 *)o->p[k] = src->q.view;
                    o->pos[k] = src->q.pos;
                    o->st[k] = src->q.st;
                    o->color[k] = src->q.color;
                }
                o->n = 3;
                o1->n = 0;
                func_00010EF8(&D_00130480.work[0], &D_00130480.work[1]);
            }
        }
        break;
    }
}

void glEnd(void)
{
    GlState *gl = &D_00130480;

    if (gl->pkt == 0)
        return;
    if (gl->suspended != 0) {
        gl->pkt = 0;
        return;
    }
    gl->tag->giftag.bits.nloop = (((unsigned int)gl->pkt - (unsigned int)gl->tag - 0x10) >> 4) - 1;
    gl->tag->dma = ((gl->tag->giftag.raw & 0x7FFF) + 1) | 0x60000000;
    gl->tag->vif0 = 0x10000000;
    gl->tag->vif1 = ((int)gl->tag->giftag.bits.nloop + 1) | 0x50000000;
    iosSetPacketPtrPath1(gl->pkt);
    iosDlChainTailCurrent(gl->tag);
    gl->pkt = 0;
    func_00011AF0();
    iosDlPopLayer();
}

void glBlendFunc(int sfactor, int dfactor)
{
    unsigned int a = 0, b = 1, c = 0, d = 1, fix = 0x80;
    GlState *gl;

    if (sfactor == 5 && dfactor == 6) {
        a = 0;
        b = 1;
        c = 0;
    } else if (sfactor == 5 && dfactor == 1) {
        a = 0;
        b = 2;
        c = 0;
    } else if (sfactor == 6 && dfactor == 1) {
        a = 2;
        b = 0;
        c = 0;
    } else if (sfactor == 7 && dfactor == 1) {
        a = 0;
        b = 2;
        c = 1;
    } else if (sfactor == 8 && dfactor == 1) {
        a = 0;
        b = 1;
        c = 1;
    } else {
        return;
    }
    gl = &D_00130480;
    if (gl->context2) {
        *gl->pkt++ = GS_SET_ALPHA(a, b, c, d, fix);
        *gl->pkt++ = 0x43;
    } else {
        *gl->pkt++ = GS_SET_ALPHA(a, b, c, d, fix);
        *gl->pkt++ = 0x42;
    }
}

void glBlendFuncParticle(int mode)
{
    unsigned int a = 0, b = 1, c = 0, d = 1, fix = 0x80;
    GlState *gl;

    switch (mode) {
    case 0:
        a = 0;
        b = 1;
        c = 0;
        d = 1;
        break;
    case 1:
        a = 0;
        b = 2;
        c = 0;
        d = 1;
        break;
    case 2:
        a = 2;
        b = 0;
        c = 0;
        d = 1;
        break;
    }
    gl = &D_00130480;
    if (gl->context2) {
        *gl->pkt++ = GS_SET_ALPHA(a, b, c, d, fix);
        *gl->pkt++ = 0x43;
    } else {
        *gl->pkt++ = GS_SET_ALPHA(a, b, c, d, fix);
        *gl->pkt++ = 0x42;
    }
}

/* Copies the current color (lit through the two light matrices when lighting is on and a normal is
 * set) and texture coordinates to the new vertex. */
static void func_000120C8(int transform)
{
    GlState *g = &D_00130480;

    g->flags.bits.transform = transform;
    if ((g->flags.all & 0xB) == 0xB) {
        float *m1 = g->lightColor.m[0];
        s128 *color = &g->color.q;
        float *normal = g->normal;
        float *m0 = g->lightVector.m[0];
        register s128 *vtx REGPIN("$7") = &g->v[0].q.color;
        s128 *dst = &vtx[g->n * 4];

#ifdef TARGET_PC
        {
            vu0_load(24, (char *)(color));
            vu0_load(25, (char *)(normal));
            vu0_load(26, (char *)(m0));
            vu0_load(27, (char *)(m0) + 0x10);
            vu0_load(28, (char *)(m0) + 0x20);
            vu0_load(29, (char *)(m0) + 0x30);
        }
#else
        __asm__ __volatile__("lqc2 vf24, 0x0(%0)\n"
                             "lqc2 vf25, 0x0(%1)\n"
                             "lqc2 vf26, 0x0(%2)\n"
                             "lqc2 vf27, 0x10(%2)\n"
                             "lqc2 vf28, 0x20(%2)\n"
                             "lqc2 vf29, 0x30(%2)\n"
                             :
                             : "r"(color), "r"(normal), "r"(m0));
#endif
        {
            /* 255.0f is loaded into f1 and moved to a3 for the qmtc2. */
            register float kf_ REGPIN("$f1") = 255.0f;
            register int k_ REGPIN("$7");

#ifdef TARGET_PC
            {
                { float t_ = (kf_);
                { __typeof__((k_) + 0) d_; __builtin_memcpy(&d_, &t_, 4); k_ = d_; }
                }
            }
#else
            __asm__("mfc1 %0, %1" : "=r"(k_) : "f"(kf_));
#endif

#ifdef TARGET_PC
            {
                { __typeof__((k_) + 0) t_ = (k_); VF(30) = vu0_bits(&t_, sizeof(t_)); }
                vu0_mul(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(25), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(27), vu0_bc(VF(25), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(25), 2));
                vu0_madd(&VF(23), VU0_XYZW, VF(29), vu0_bc(VF(0), 3));
                vu0_load(26, (char *)(m1));
                vu0_load(27, (char *)(m1) + 0x10);
                vu0_load(28, (char *)(m1) + 0x20);
                vu0_load(29, (char *)(m1) + 0x30);
                vu0_max(&VF(23), VU0_XYZW, VF(23), vu0_bc(VF(0), 0));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(23), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(27), vu0_bc(VF(23), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(23), 2));
                vu0_madd(&VF(23), VU0_XYZW, VF(29), vu0_bc(VF(0), 3));
                vu0_mul(&VF(24), VU0_XYZ, VF(24), VF(23));
                vu0_mini(&VF(24), VU0_XYZW, VF(24), vu0_bc(VF(30), 0));
                vu0_store((char *)(dst), 24);
            }
#else
            __asm__ __volatile__("qmtc2.ni %2, vf30\n"
                                 "vmulax.xyzw ACC, vf26, vf25x\n"
                                 "vmadday.xyzw ACC, vf27, vf25y\n"
                                 "vmaddaz.xyzw ACC, vf28, vf25z\n"
                                 "vmaddw.xyzw vf23, vf29, vf0w\n"
                                 "lqc2 vf26, 0x0(%0)\n"
                                 "lqc2 vf27, 0x10(%0)\n"
                                 "lqc2 vf28, 0x20(%0)\n"
                                 "lqc2 vf29, 0x30(%0)\n"
                                 "vmaxx.xyzw vf23, vf23, vf0x\n"
                                 "vmulax.xyzw ACC, vf26, vf23x\n"
                                 "vmadday.xyzw ACC, vf27, vf23y\n"
                                 "vmaddaz.xyzw ACC, vf28, vf23z\n"
                                 "vmaddw.xyzw vf23, vf29, vf0w\n"
                                 "vmul.xyz vf24, vf24, vf23\n"
                                 "vminix.xyzw vf24, vf24, vf30x\n"
                                 "sqc2 vf24, 0x0(%1)\n"
                                 :
                                 : "r"(m1), "r"(dst), "r"(k_)
                                 : "memory");
#endif
        }
    } else {
        int n = g->n;
        GlVertex *v = g->v;

        v[n].q.color = g->color.q;
    }
    if (D_00130480.texture != 0) {
        D_00130480.v[D_00130480.n].f.st[0] = D_00130480.s;
        D_00130480.v[D_00130480.n].f.st[1] = D_00130480.t;
    }
    D_00130480.flags.bits.normalSet = 0;
}

/* Emits one vertex through one of two GNU nested functions: clipped (inlined by gcc, it reads n
   through the static chain) transforms the vertex and works out its clip flags, func_000121E8
   takes a position that is already in screen space. */
#ifdef TARGET_PC
static int nestedN; /* func_000124A0's n, which clipped() reads */
static
#else
static void func_000124A0(int n)
{
    auto int func_000121E8(s128 *, s128 *, s128 *, s128 *) __asm__("func_000121E8");
    auto inline int clipped(s128 *, s128 *, s128 *, s128 *);
#endif
    int func_000121E8(s128 * view, s128 * pos, s128 * st, s128 * color)
    {
        int xyz[4];
        int rgba[4];
        int stq[4];
        int x;
        int y;
        int w;
        int h;
        int outside;

#ifdef TARGET_PC
        {
            vu0_load(23, (char *)(pos));
            vu0_load(24, (char *)(st));
            vu0_load(25, (char *)(color));
            vu0_ftoi(&VF(23), VU0_XYZW, VF(23), 4);
            vu0_ftoi(&VF(25), VU0_XYZW, VF(25), 0);
            vu0_store((char *)(stq), 24);
            vu0_store((char *)(view), 23);
            vu0_store((char *)(xyz), 23);
            vu0_store((char *)(rgba), 25);
        }
#else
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
#endif
        xyz[0] += 0x8000;
        xyz[1] += 0x8000;
        pktAdd(&D_00130480,
               (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 | (unsigned EE_LONG)rgba[2] << 16 |
                   (unsigned EE_LONG)rgba[3] << 24 | (unsigned EE_LONG)0x3F800000 << 32,
               1);
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                pktAdd(&D_00130480,
                       (unsigned int)stq[0] | (unsigned EE_LONG)(unsigned int)stq[1] << 32, 2);
                break;
            case 1:
                iosFTOI4Vector(stq, st);
                {
                    unsigned EE_LONG **pp = &D_00130480.pkt;
                    unsigned EE_LONG *p = *pp;

                    *p++ = (unsigned int)stq[0] | (unsigned EE_LONG)(unsigned int)stq[1] << 16;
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
            D_00130480.flags.w.kick = RO_0013C9E0[D_00130480.prim];
        {
            GlState *g = &D_00130480;

            int kick = g->flags.w.kick > 0;

            if (kick) {
                if (g->flags.w.kick > 0)
                    g->flags.w.kick--;
                GL_XYZF2(g, 0xC);
            } else {
                GL_XYZF2(g, 4);
            }
        }

        return 0;
    }

#ifdef TARGET_PC
static
#endif
    inline int clipped(s128 * view, s128 * pos, s128 * st, s128 * color)
    {
#ifdef TARGET_PC
        int n = nestedN;
#endif
        int xyz[4];
        int rgba[4];
        int stq[4];
        int clip;
        int kick;
        int adc;

        kick = 0;
        adc = 0;
#ifdef TARGET_PC
        {
            vu0_load(15, (char *)(D_00130480.camera + 0x5E0));
            vu0_load(16, (char *)(D_00130480.camera + 0x5E0) + 0x10);
            vu0_load(17, (char *)(D_00130480.camera + 0x5E0) + 0x20);
            vu0_load(18, (char *)(D_00130480.camera + 0x5E0) + 0x30);
        }
#else
        __asm__ __volatile__("lqc2 vf15, 0x0(%0)\n"
                             "lqc2 vf16, 0x10(%0)\n"
                             "lqc2 vf17, 0x20(%0)\n"
                             "lqc2 vf18, 0x30(%0)\n"
                             :
                             : "r"(D_00130480.camera + 0x5E0));
#endif
        if (D_00130480.persp) {
#ifdef TARGET_PC
            {
                vu0_load(23, (char *)(pos));
                vu0_load(24, (char *)(st));
                vu0_load(25, (char *)(color));
                vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
                vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
                vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
                vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(23), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(23), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(23), 2));
                vu0_madd(&VF(10), VU0_XYZW, VF(14), vu0_bc(VF(23), 3));
                vu0_load(19, (char *)(D_00130480.camera + 0x660));
                vu0_load(20, (char *)(D_00130480.camera + 0x660) + 0x10);
                vu0_load(21, (char *)(D_00130480.camera + 0x660) + 0x20);
                vu0_load(22, (char *)(D_00130480.camera + 0x660) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(10), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(10), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(10), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(10), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(10), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(10), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(17), vu0_bc(VF(10), 2));
                vu0_madd(&VF(26), VU0_XYZW, VF(18), vu0_bc(VF(10), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_ftoi(&VF(25), VU0_XYZW, VF(25), 0);
                vu0_clipw(VF(26), vu0_bc(VF(26), 3));
                vu0_store((char *)(rgba), 25);
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_mul(&VF(27), VU0_W, VF(0), vu0_qreg());
                vu0_mul(&VF(24), VU0_XYZ, VF(24), vu0_qreg());
                clip = vu0_clip;
                vu0_store((char *)(stq), 24);
                vu0_ftoi(&VF(27), VU0_XYZ, VF(27), 4);
                vu0_store((char *)(view), 26);
                vu0_store((char *)(xyz), 27);
            }
#else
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
                                 : "r"(pos), "r"(st), "r"(color), "r"(&B_00147AA0[B_001482A0]),
                                   "r"(D_00130480.camera + 0x660), "r"(view), "r"(xyz), "r"(stq),
                                   "r"(rgba)
                                 : "memory");
#endif
        } else {
#ifdef TARGET_PC
            {
                vu0_load(23, (char *)(pos));
                vu0_load(24, (char *)(st));
                vu0_load(25, (char *)(color));
                vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
                vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
                vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
                vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(23), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(23), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(23), 2));
                vu0_madd(&VF(10), VU0_XYZW, VF(14), vu0_bc(VF(23), 3));
                vu0_load(19, (char *)(D_00130480.camera + 0x660));
                vu0_load(20, (char *)(D_00130480.camera + 0x660) + 0x10);
                vu0_load(21, (char *)(D_00130480.camera + 0x660) + 0x20);
                vu0_load(22, (char *)(D_00130480.camera + 0x660) + 0x30);
                vu0_mul(&vu0_acc, VU0_XYZW, VF(19), vu0_bc(VF(10), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(20), vu0_bc(VF(10), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(21), vu0_bc(VF(10), 2));
                vu0_madd(&VF(27), VU0_XYZW, VF(22), vu0_bc(VF(10), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(10), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(10), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(17), vu0_bc(VF(10), 2));
                vu0_madd(&VF(26), VU0_XYZW, VF(18), vu0_bc(VF(10), 3));
                vu0_divq(VF(0).f[3], VF(27).f[3]);
                vu0_ftoi(&VF(25), VU0_XYZW, VF(25), 0);
                vu0_clipw(VF(26), vu0_bc(VF(26), 3));
                vu0_store((char *)(rgba), 25);
                vu0_mul(&VF(27), VU0_XYZ, VF(27), vu0_qreg());
                vu0_mul(&VF(27), VU0_W, VF(0), vu0_qreg());
                clip = vu0_clip;
                vu0_store((char *)(stq), 24);
                vu0_ftoi(&VF(27), VU0_XYZ, VF(27), 4);
                vu0_store((char *)(view), 26);
                vu0_store((char *)(xyz), 27);
            }
#else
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
                                 : "r"(pos), "r"(st), "r"(color), "r"(&B_00147AA0[B_001482A0]),
                                   "r"(D_00130480.camera + 0x660), "r"(view), "r"(xyz), "r"(stq),
                                   "r"(rgba)
                                 : "memory");
#endif
        }
        if (D_00130480.texture) {
            switch (D_00130480.uv) {
            case 0:
                pktAdd(&D_00130480,
                       (unsigned int)stq[0] | (unsigned EE_LONG)(unsigned int)stq[1] << 32, 2);
                break;
            case 1:
                iosFTOI4Vector(stq, st);
                {
                    unsigned EE_LONG **pp = &D_00130480.pkt;
                    unsigned EE_LONG *p = *pp;

                    *p++ = (unsigned int)stq[0] | (unsigned EE_LONG)(unsigned int)stq[1] << 16;
                    *pp = p;
                    *D_00130480.pkt++ = 3;
                }
                break;
            }
        }
        if (D_00130480.persp)
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)xyz[3] << 32,
                   1);
        else
            pktAdd(&D_00130480,
                   (unsigned EE_LONG)rgba[0] | (unsigned EE_LONG)rgba[1] << 8 |
                       (unsigned EE_LONG)rgba[2] << 16 | (unsigned EE_LONG)rgba[3] << 24 |
                       (unsigned EE_LONG)0x3F800000 << 32,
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
                D_00130480.flags.all |= 0x10;
                kick = 1;
            }
            if (n >= 2 && (clip & 0xFFF)) {
                if (!((clip & 0x41) == 0x41 || (clip & 0x82) == 0x82 || (clip & 0x104) == 0x104 ||
                      (clip & 0x208) == 0x208 || (clip & 0x410) == 0x410 ||
                      (clip & 0x820) == 0x820))
                    adc = 1;
                else if (((int)(D_00130480.flags.all >> 4) & 1))
                    adc = 0;
                else
                    adc = 1;
                kick = 1;
            }
            if ((int)(D_00130480.flags.all >> 4) & 1) {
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

            kick |= g->flags.w.kick > 0;
            if (kick) {
                if (g->flags.w.kick > 0)
                    g->flags.w.kick--;
                GL_XYZF(g, 0xC);
            } else {
                GL_XYZF(g, 4);
            }
        }

        return adc;
    }
#ifdef TARGET_PC
static void func_000124A0(int n)
{
    nestedN = n;
#endif

    if (D_00130480.camera == 0)
        return;
    if ((int)(D_00130480.flags.all >> 3) & 1)
        D_00130480.clipped[n] = clipped(&D_00130480.v[n].q.view, &D_00130480.v[n].q.pos,
                                        &D_00130480.v[n].q.st, &D_00130480.v[n].q.color);
    else
        func_000121E8(&D_00130480.v[n].q.view, &D_00130480.v[n].q.pos, &D_00130480.v[n].q.st,
                      &D_00130480.v[n].q.color);
    if (++D_00130480.n >= 256) {
        glEnd();
        {
            int l = D_00130480.mode;

            glBeginWithDlLayerNo(l, iosDlGetLayer());
        }
    }
}

static inline void rotateZ(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{sc[0], sc[1], 0.0f, 0.0f},
                        {-sc[1], sc[0], 0.0f, 0.0f},
                        {0.0f, 0.0f, 1.0f, 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

static inline void rotateY(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{sc[0], 0.0f, -sc[1], 0.0f},
                        {0.0f, 1.0f, 0.0f, 0.0f},
                        {sc[1], 0.0f, sc[0], 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

static inline void rotateX(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{1.0f, 0.0f, 0.0f, 0.0f},
                        {0.0f, sc[0], sc[1], 0.0f},
                        {0.0f, -sc[1], sc[0], 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

void glRotatef(int angle, float x, float y, float z)
{
    float a = angle;

    rotateZ(a * z * 3.1415927f / 360.0f);
    rotateY(a * y * 3.1415927f / 360.0f);
    rotateX(a * x * 3.1415927f / 360.0f);
}

void glReset(void)
{
    GlState *gl = &D_00130480;
    int i;

    gl->zScale = 1.0f;
    setLight(&gl->lightColor, &gl->lightVector);
    gl->blend = 0;
    gl->uv = 0;
    gl->context2 = 0;
    gl->zTest = 1;
    gl->zWrite = 1;
    gl->persp = 1;
    for (i = 0; i < 32; i++) {
        iosDlPushLayer(i);
        iosDlChainTailCurrent(D_001356D0);
        iosDlPopLayer();
    }
}

void glEnable(int cap)
{
    int on = 1;

    switch (cap) {
    case 0:
        D_00130480.texture = on;
        break;
    case 1:
        D_00130480.zTest = on;
        break;
    case 2:
        D_00130480.zWrite = on;
        break;
    case 3:
        D_00130480.blend = on;
        break;
    case 4:
        D_00130480.fogEnable = on;
        break;
    case 7:
        D_00130480.lineSmooth = on;
        break;
    case 8:
        D_00130480.polygonSmooth = on;
        break;
    case 9:
        D_00130480.context2 = on;
        break;
    case 10:
        D_00130480.flags.bits.lighting = on;
        break;
    case 19:
        D_00130480.persp = on;
        break;
    case 20:
        D_00130480.uv = on;
        break;
    }
}

void glDisable(int cap)
{
    switch (cap) {
    case 0:
        D_00130480.texture = 0;
        break;
    case 1:
        D_00130480.zTest = 0;
        break;
    case 2:
        D_00130480.zWrite = 0;
        break;
    case 3:
        D_00130480.blend = 0;
        break;
    case 4:
        D_00130480.fogEnable = 0;
        break;
    case 7:
        D_00130480.lineSmooth = 0;
        break;
    case 8:
        D_00130480.polygonSmooth = 0;
        break;
    case 9:
        D_00130480.context2 = 0;
        break;
    case 10:
        D_00130480.flags.bits.lighting = 0;
        break;
    case 19:
        D_00130480.persp = 0;
        break;
    case 20:
        D_00130480.uv = 0;
        break;
    }
}

void glMatrixMode(void) {}

void glBegin(int mode) { glBeginWithDlLayerNo(mode, iosDlGetLayer()); }

void glNormal3f(float x, float y, float z)
{
    float *destination = D_00130480.normal;
    float normal[4];

    normal[0] = x;
    normal[1] = y;
    normal[2] = z;
    normal[3] = 0.0f;

    iosApplyRotMatrix(destination, &B_00147AA0[B_001482A0], normal);
    vu0_normalize3(destination, destination);
    ((GlState *)((char *)destination - 0x80))->flags.all |= 1;
}

void glNormal3fv(float *values)
{
    float *destination = D_00130480.normal;
    Vector normal = {values[0], values[1], values[2], 0.0f};

    iosApplyRotMatrix(destination, &B_00147AA0[B_001482A0], &normal);
    vu0_normalize3(destination, destination);
    ((GlState *)((char *)destination - 0x80))->flags.all |= 1;
}

void glNormal4f(float x, float y, float z, float w)
{
    float *destination = D_00130480.normal;
    float normal[4];

    normal[0] = x;
    normal[1] = y;
    normal[2] = z;
    normal[3] = w;

    iosApplyRotMatrix(destination, &B_00147AA0[B_001482A0], normal);
    vu0_normalize3(destination, destination);
    ((GlState *)((char *)destination - 0x80))->flags.all |= 1;
}

void glNormal4fv(float *normal)
{
    float *destination = D_00130480.normal;

    iosApplyRotMatrix(destination, &B_00147AA0[B_001482A0], normal);
    vu0_normalize3(destination, destination);
    ((GlState *)((char *)destination - 0x80))->flags.all |= 1;
}

void glColor3f(float r, float g, float b)
{
    GlState *gl = &D_00130480;
    float *color;
    float value;
    int remaining = 3;
    float maximum;

    gl->color.f[0] = r * 255.0f;
    gl->color.f[1] = g * 255.0f;
    gl->color.f[2] = b * 255.0f;
    maximum = 255.0f;
    gl->color.f[3] = 128.0f;
    color = gl->color.f;
    do {
        value = *color;
        if (value > maximum) {
            *color = maximum;
            value = maximum;
        }
        if (value < 0.0f) {
            *color = 0.0f;
        }
        remaining--;
        color++;
    } while (remaining >= 0);
}

void glColor3fv(float *c)
{
    GlState *gl = &D_00130480;
    float *p;
    int i;

    gl->color.f[0] = c[0] * 255.0f;
    gl->color.f[1] = c[1] * 255.0f;
    gl->color.f[2] = c[2] * 255.0f;
    gl->color.f[3] = 128.0f;
    p = gl->color.f;
    for (i = 0; i < 4; i++, p++) {
        if (*p > 255.0f) {
            *p = 255.0f;
        }
        if (*p < 0.0f) {
            *p = 0.0f;
        }
    }
}

void glColor4f(float r, float g, float b, float a)
{
    GlState *gl = &D_00130480;
    float *color;
    float value;
    int remaining = 3;
    float maximum;

    gl->color.f[0] = r * 255.0f;
    gl->color.f[1] = g * 255.0f;
    gl->color.f[2] = b * 255.0f;
    maximum = 255.0f;
    gl->color.f[3] = a * 128.0f;
    color = gl->color.f;
    do {
        value = *color;
        if (value > maximum) {
            *color = maximum;
            value = maximum;
        }
        if (value < 0.0f) {
            *color = 0.0f;
        }
        remaining--;
        color++;
    } while (remaining >= 0);
}

void glColor4fv(float *c)
{
    GlState *gl = &D_00130480;
    float *p;
    int i;

    gl->color.f[0] = c[0] * 255.0f;
    gl->color.f[1] = c[1] * 255.0f;
    gl->color.f[2] = c[2] * 255.0f;
    gl->color.f[3] = c[3] * 128.0f;
    p = gl->color.f;
    for (i = 0; i < 4; i++, p++) {
        if (*p > 255.0f) {
            *p = 255.0f;
        }
        if (*p < 0.0f) {
            *p = 0.0f;
        }
    }
}

void glTexCoord2f(float s, float t)
{
    GlState *gl = &D_00130480;

    gl->s = s;
    gl->t = t;
    gl->r = 1.0f;
    gl->q = 0;
}

void glTexCoord2fv(float *v)
{
    GlState *gl = &D_00130480;

    gl->s = v[0];
    gl->t = v[1];
    gl->r = 1.0f;
    /* The empty loop keeps the q store after the others, as in the Original. */
    do {
    } while (0);
    gl->q = 0;
}

void glVertex2f(float x, float y)
{
    func_000120C8(0);
    D_00130480.v[VERTEX_COUNT].f.pos[0] = x;
    D_00130480.v[VERTEX_COUNT].f.pos[1] = y;
    D_00130480.v[VERTEX_COUNT].f.pos[2] = 3.40282347e+38f;
    D_00130480.v[VERTEX_COUNT].f.pos[3] = 1.0f;
    func_000124A0(VERTEX_COUNT);
}

void glVertex2fv(float *p)
{
    func_000120C8(0);
    D_00130480.v[VERTEX_COUNT].f.pos[0] = p[0];
    D_00130480.v[VERTEX_COUNT].f.pos[1] = p[1];
    D_00130480.v[VERTEX_COUNT].f.pos[2] = 3.40282347e+38f;
    func_000124A0(VERTEX_COUNT);
}

void glVertex3f(float x, float y, float z)
{
    func_000120C8(1);
    D_00130480.v[VERTEX_COUNT].f.pos[0] = x;
    D_00130480.v[VERTEX_COUNT].f.pos[1] = y;
    D_00130480.v[VERTEX_COUNT].f.pos[2] = z;
    D_00130480.v[VERTEX_COUNT].f.pos[3] = 1.0f;
    func_000124A0(VERTEX_COUNT);
}

void glVertex3fv(float *p)
{
    func_000120C8(1);
    (D_00130480.v + VERTEX_COUNT)->q.pos = *(s128 *)p;
    func_000124A0(VERTEX_COUNT);
}

void glVertex4f(float x, float y, float z, float w)
{
    func_000120C8(1);
    D_00130480.v[VERTEX_COUNT].f.pos[0] = x;
    D_00130480.v[VERTEX_COUNT].f.pos[1] = y;
    D_00130480.v[VERTEX_COUNT].f.pos[2] = z;
    D_00130480.v[VERTEX_COUNT].f.pos[3] = w;
    func_000124A0(VERTEX_COUNT);
}

void glVertex4fv(float *p)
{
    func_000120C8(1);
    (D_00130480.v + VERTEX_COUNT)->q.pos = *(s128 *)p;
    func_000124A0(VERTEX_COUNT);
}

void glGetColor(Vec4 *c)
{
    Vec4 *color = &D_00130480.color;

    c->q = color->q;
    c->f[0] *= 0.0039215688f;
    c->f[1] *= 0.0039215688f;
    c->f[2] *= 0.0039215688f;
    c->f[3] *= 0.0078125f;
}

int glGetZTest(void) { return D_00130480.zTest; }

void glLoadIdentity(void)
{
    B_001482A0 = 0;
    iosUnitMatrix(B_00147AA0);
}

void glLoadMatrixf(void *m) { iosCopyMatrix(&B_00147AA0[B_001482A0], m); }

void glGetMatrixf(void *m) { iosCopyMatrix(m, &B_00147AA0[B_001482A0]); }

void glPushMatrix(void)
{
    int *p = &B_001482A0;
    int n = *p + 1;
    *p = n;
    if (n >= 32) {
        *p = 32;
        return;
    }
    iosCopyMatrix(&B_00147AA0[n], &B_00147AA0[n - 1]);
}

void glPopMatrix(void)
{
    int *p = &B_001482A0;
    int n = *p - 1;

    if (n < 0) {
        n = 0;
    }
    *p = n;
}

void glTranslatef(float x, float y, float z)
{
    float v[4] __attribute__((aligned(16))) = {x, y, z, 1.0f};

    vu0_apply(B_00147AA0[B_001482A0].m[3], &B_00147AA0[B_001482A0], v);
}

void glScalef(float x, float y, float z)
{
    Matrix scale;

    memset(&scale, 0, sizeof(scale));
    scale.m[0][0] = x;
    scale.m[1][1] = y;
    scale.m[2][2] = z;
    scale.m[3][3] = 1.0f;
    mulCurrentMatrix(&scale);
}

void glRotatex(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{1.0f, 0.0f, 0.0f, 0.0f},
                        {0.0f, sc[0], sc[1], 0.0f},
                        {0.0f, -sc[1], sc[0], 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

void glRotatey(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{sc[0], 0.0f, -sc[1], 0.0f},
                        {0.0f, 1.0f, 0.0f, 0.0f},
                        {sc[1], 0.0f, sc[0], 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

void glRotatez(float angle)
{
    float sc[4];
    Matrix tmp;

    iosGetSinCosf(sc, angle);
    {
        tmp = (Matrix){{{sc[0], sc[1], 0.0f, 0.0f},
                        {-sc[1], sc[0], 0.0f, 0.0f},
                        {0.0f, 0.0f, 1.0f, 0.0f},
                        {0.0f, 0.0f, 0.0f, 1.0f}}};
    }
    mulCurrentMatrix(&tmp);
}

void glZOffset(float offset) { D_00130480.zScale = offset; }

void glSetReg(EE_LONG reg, EE_LONG data)
{
    GlState *gl = &D_00130480;

    *gl->pkt++ = data;
    *gl->pkt++ = reg;
}

void glGetCurrentMatrix(void *m) { iosCopyMatrix(m, &B_00147AA0[B_001482A0]); }

void glLightVector(float *v, int light)
{
    GlState *gl = &D_00130480;

    v[0] = gl->lightVector.m[0][light];
    v[1] = gl->lightVector.m[1][light];
    v[2] = gl->lightVector.m[2][light];
}

void glSetLightVector(void *m) { iosCopyMatrix(&D_00130480.lightVector, m); }

void glSetLightColor(void *m) { iosCopyMatrix(&D_00130480.lightColor, m); }

void gluSetWrapMode(int wrapS, int wrapT)
{
    unsigned EE_LONG flags;

    glBeginWithDlLayerNo(8, iosDlGetLayer());
    flags = (unsigned int)(wrapS == 0);
    if (wrapT == 0)
        flags |= 4;
    *D_00130480.pkt++ = flags;
    *D_00130480.pkt++ = 8;
    glEnd();
}

void *iosgluGetCameraContext(void) { return get_cur_camera_context(); }

float glSetFogFactor(float *position)
{
    Vec4 factor;
    GlState *gl;
    float result;

    factor.f[0] = getFogFactor0();
    factor.f[3] = getFogFactor1();
    gl = &D_00130480;
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        float gf1;
        vu0_load(27, (char *)(gl->camera + 0x660));
        vu0_load(28, (char *)(gl->camera + 0x660) + 0x10);
        vu0_load(29, (char *)(gl->camera + 0x660) + 0x20);
        vu0_load(30, (char *)(gl->camera + 0x660) + 0x30);
        vu0_load(23, (char *)(position));
        vu0_load(24, (char *)(&factor));
        gf1 = 255.0f;
        { float t_ = (gf1);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(26) = vu0_bits(g8, 16);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(27), vu0_bc(VF(23), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(23), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(29), vu0_bc(VF(23), 2));
        vu0_madd(&VF(23), VU0_XYZW, VF(30), vu0_bc(VF(23), 3));
        vu0_mr32(&VF(25), VU0_W, VF(24));
        vu0_max(&VF(23), VU0_W, VF(23), VF(0));
        vu0_divq(VF(0).f[3], VF(23).f[3]);
        vu0_mul(&vu0_acc, VU0_W, VF(24), VF(0));
        vu0_madd(&VF(31), VU0_W, VF(25), vu0_qreg());
        vu0_add(&VF(31), VU0_X, VF(0), vu0_bc(VF(31), 3));
        vu0_mini(&VF(31), VU0_X, VF(31), VF(26));
        vu0_max(&VF(31), VU0_X, VF(31), VF(0));
        __builtin_memcpy(g8, &VF(31), 16);
        { int t_ = (int)(g8[0]);
        { __typeof__((result) + 0) d_; __builtin_memcpy(&d_, &t_, 4); result = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                         "lqc2 vf28, 0x10(%1)\n"
                         "lqc2 vf29, 0x20(%1)\n"
                         "lqc2 vf30, 0x30(%1)\n"
                         "lqc2 vf23, 0x0(%2)\n"
                         "lqc2 vf24, 0x0(%3)\n"
                         "li.s $f1, 255.0\n"
                         "mfc1 $8, $f1\n"
                         "qmtc2.ni $8, vf26\n"
                         "vmulax.xyzw ACC, vf27, vf23x\n"
                         "vmadday.xyzw ACC, vf28, vf23y\n"
                         "vmaddaz.xyzw ACC, vf29, vf23z\n"
                         "vmaddw.xyzw vf23, vf30, vf23w\n"
                         "vmr32.w vf25, vf24\n"
                         "vmax.w vf23, vf23, vf0\n"
                         "vdiv Q, vf0w, vf23w\n"
                         "vwaitq\n"
                         "vmula.w ACC, vf24, vf0\n"
                         "vmaddq.w vf31, vf25, Q\n"
                         "vaddw.x vf31, vf0, vf31w\n"
                         "vmini.x vf31, vf31, vf26\n"
                         "vmax.x vf31, vf31, vf0\n"
                         "qmfc2.ni $8, vf31\n"
                         "mtc1 $8, %0\n"
                         : "=f"(result)
                         : "r"(gl->camera + 0x660), "r"(position), "r"(&factor)
                         : "$8", "$f1", "memory");
#endif
    gl->fog = result;
    return result;
}

void glSetFogFactorDirect(int fog) { D_00130480.fog = fog; }

void gluGetLookAtPosition(Vec4 *out, float s)
{
    Vec4 t;
    char *c = get_cur_camera_context();
    vu0_scale3(&t, (Vec4 *)(c + 0x150), s);
    vu0_add3(out, (Vec4 *)(c + 0x140), &t);
}

void iosgluGetViewCoordPosition(float *out, float *v)
{
#ifdef TARGET_PC
    {
        vu0_load(10, (char *)(v));
        vu0_load(11, (char *)(&B_00147AA0[B_001482A0]));
        vu0_load(12, (char *)(&B_00147AA0[B_001482A0]) + 0x10);
        vu0_load(13, (char *)(&B_00147AA0[B_001482A0]) + 0x20);
        vu0_load(14, (char *)(&B_00147AA0[B_001482A0]) + 0x30);
        vu0_load(15, (char *)(D_00130480.camera + 0x660));
        vu0_load(16, (char *)(D_00130480.camera + 0x660) + 0x10);
        vu0_load(17, (char *)(D_00130480.camera + 0x660) + 0x20);
        vu0_load(18, (char *)(D_00130480.camera + 0x660) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(11), vu0_bc(VF(10), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(12), vu0_bc(VF(10), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(13), vu0_bc(VF(10), 2));
        vu0_madd(&VF(19), VU0_XYZW, VF(14), vu0_bc(VF(0), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(19), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(19), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(17), vu0_bc(VF(19), 2));
        vu0_madd(&VF(20), VU0_XYZW, VF(18), vu0_bc(VF(19), 3));
        vu0_divq(VF(0).f[3], VF(20).f[3]);
        vu0_mul(&VF(20), VU0_XYZ, VF(20), vu0_qreg());
        vu0_mul(&VF(20), VU0_W, VF(0), vu0_qreg());
        vu0_store((char *)(out), 20);
    }
#else
    __asm__ __volatile__("lqc2 vf10, 0x0(%1)\n"
                         "lqc2 vf11, 0x0(%2)\n"
                         "lqc2 vf12, 0x10(%2)\n"
                         "lqc2 vf13, 0x20(%2)\n"
                         "lqc2 vf14, 0x30(%2)\n"
                         "lqc2 vf15, 0x0(%3)\n"
                         "lqc2 vf16, 0x10(%3)\n"
                         "lqc2 vf17, 0x20(%3)\n"
                         "lqc2 vf18, 0x30(%3)\n"
                         "vmulax.xyzw ACC, vf11, vf10x\n"
                         "vmadday.xyzw ACC, vf12, vf10y\n"
                         "vmaddaz.xyzw ACC, vf13, vf10z\n"
                         "vmaddw.xyzw vf19, vf14, vf00w\n"
                         "vmulax.xyzw ACC, vf15, vf19x\n"
                         "vmadday.xyzw ACC, vf16, vf19y\n"
                         "vmaddaz.xyzw ACC, vf17, vf19z\n"
                         "vmaddw.xyzw vf20, vf18, vf19w\n"
                         "vdiv Q, vf00w, vf20w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf20, vf20, Q\n"
                         "vmulq.w vf20, vf00, Q\n"
                         "sqc2 vf20, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(v), "r"(&B_00147AA0[B_001482A0]),
                           "r"(D_00130480.camera + 0x660)
                         : "memory");
#endif
    out[0] -= 2048.0f;
    out[1] -= 2048.0f;
}

void gluGetCameraSpaceXYZ(Vec4 *right, Vec4 *up, Vec4 *forward)
{
    char *context = get_cur_camera_context();

    forward->q = ((Vec4 *)(context + 0x150))->q;
    vu0_cross(right, &YUnitVector, forward);
    vu0_normalize3(right, right);
    vu0_cross(up, forward, right);
}

void gluUpdateCameraContext(void *camera) { D_00130480.camera = get_cur_camera_context(); }

float gluGetBrightness(void *color)
{
    float *c = color;

    return c[0] * 0.299f + c[1] * 0.587f + c[2] * 0.114f;
}

void printGifTag(void)
{
}

void printPrimReg(void)
{
}

int glGetZWrite(void) { return D_00130480.zWrite; }

int glGetLineSmooth(void) { return D_00130480.lineSmooth; }

/* Appends a vertex of src to dst. */
static void func_000145C8(GlPrim *dst, GlPrim *src, int i)
{
    int n = dst->n;

    copyVector(&dst->pos[n], &src->pos[i]);
    copyVector(&dst->st[n], &src->st[i]);
    copyVector(&dst->color[n], &src->color[i]);
    dst->n = n + 1;
}
