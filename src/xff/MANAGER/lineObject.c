/* MANAGER lineObject.c: debug line objects. lineObjectInit builds one draw packet per shape (with
 * and without antialiasing); line objects and the debugLineObject calls chain them with their own
 * colour, matrix and scale. The builders' q++ steps over the header reproduce the Original's loop
 * size, which decides what gcc hoists out of the outer loop. */
#include "manager/lineObject.h"

#define LINE_SHAPES 26

extern char rootPtn[];

extern LineObj *_isysCreateObj(void *, int, int, int, void *, int);
extern void isysRequestDeleteObj(void *);
extern void isysInitGroup(void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void *iosMallocAlign(void *, int, int);
extern void *iosAllocPacketPtrPath1(int);
extern int iosDlGetWorkBufId(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosDlLockObj(void *);
extern void iosDlChainTailCurrent(void *);
extern char *iosgluGetCameraContext(void);
extern void iosUnitMatrix(void *);
extern void iosCopyMatrix(void *, void *);
extern void iosUnitRotation(void *);
extern void iosScaleMatrixV(void *, void *, void *);
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern void transMicroCode(int);
extern void *memset(void *, int, unsigned int);

static void func_0001B338(void);

/* The attribute packet last chained by debugLineObjectSetAttribute, or -1. */
static int D_00135C58 = -1;
/* The matrix packets of debugLineObjectSetMatrix and debugLineObjectSetBillboardMatrix. */
static LinePacket D_00135C60 = {{0x60000003, 0x68048000, 0, 0, 0, 0, 0, 0x1500001000000000}};
static LinePacket D_00135CA0 = {{0x60000003, 0x68048000, 0, 0, 0, 0, 0, 0x1500001000000000}};

static int B_00148730[LINE_SHAPES]; /* the shapes' DrawPacketSets */
static char B_00148798[0x10];       /* the group of live line objects */

/* dst = a * b */
static inline void mtxMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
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
                         "sqc2 vf24, 0x0(%2)\n"
                         "sqc2 vf25, 0x10(%2)\n"
                         "sqc2 vf26, 0x20(%2)\n"
                         "sqc2 vf27, 0x30(%2)\n"
                         :
                         : "r"(a), "r"(b), "r"(dst));
}

#define COLOUR_BITS(r, g, b, a)                                                                \
    ((u64)(unsigned int)(r) | ((u64)(unsigned int)(g) << 8) | ((u64)(unsigned int)(b) << 16) | \
     ((u64)(unsigned int)(a) << 24) | ((u64)0x3F800000 << 32))
#define COLOUR_BITSF(r, g, b, a) COLOUR_BITS((r) * 255.0f, (g) * 255.0f, (b) * 255.0f, (a) * 128.0f)
#define ATTR_TEST(width, flag) (((u64)((width) + 1) << 17) | ((flag) == 0 ? 0x11001 : 0x11000))

/* Allocates and fills a GS setup packet for the debugLineObject calls. */
static inline void *createAttr(int mode, int width, int flag, float r, float g, float b, float a)
{
    u64 *p = iosAllocPacketPtrPath1(sizeof(LineAttrPacket));

    p[0] = 0x60000005;
    ((int *)p)[2] = 0x10000000;
    ((int *)p)[4] = 0x1000101;
    ((int *)p)[5] = 0x3000000;
    ((int *)p)[6] = 0x20001C0;
    ((int *)p)[7] = 0x50000004;
    p[4] = 0x1000000000008003;
    p[5] = 0xE;
    ((int *)p)[3] = 0;
    p[6] = COLOUR_BITSF(r, g, b, a);
    p[7] = 1;
    p[8] = ATTR_TEST(width, flag);
    p[9] = 0x47;
    p[10] = mode == 2 ? 0x8000000048 : mode == 3 ? 0x8000000042 : 0x8000000044;
    p[11] = 0x42;
    return p;
}

/* Chains an attribute packet unless it is already the current one. */
static inline void setAttr(int attr)
{
    if (D_00135C58 == -1 || attr != D_00135C58) {
        if (attr != -1)
            iosDlChainTailCurrent((void *)attr);
        D_00135C58 = attr;
    }
}

/* Builds and chains an attribute packet unless the current one already has the same colour and
 * test. */
void debugLineObjectCreateAndSetAttributreIfChange(int mode, int width, int flag, float r, float g,
                                                   float b, float a)
{
    if (D_00135C58 != -1) {
        LineAttrPacket *cur = (LineAttrPacket *)D_00135C58;
        u64 rgbaq = COLOUR_BITSF(r, g, b, a);

        if (cur->rgbaq == rgbaq && cur->test == ATTR_TEST(width, flag))
            return;
    }
    setAttr((int)createAttr(mode, width, flag, r, g, b, a));
}

static inline LineObj *createLine(int type, int r, int g, int b, int a, int prim, int iip)
{
    LineObj *obj;
    Line *l;
    int i;

    obj = _isysCreateObj(rootPtn, 0x1B, sizeof(LineObj), 0x100, func_0001B338, 0x10);
    l = &obj->l;
    obj->l.set = (DrawPacketSet *)B_00148730[type];
    l->attr.tag = 0x60000005;
    l->attr.w8 = 0x10000000;
    l->attr.wC = 0;
    l->attr.w10 = 0x01000101;
    l->attr.w14 = 0x03000000;
    l->attr.w18 = 0x020001C0;
    l->attr.w1C = 0x50000004;
    l->attr.d20 = 0x1000000000008003;
    l->attr.d28 = 0xE;
    l->attr.rgbaq = COLOUR_BITS(r, g, b, a);
    l->attr.d38 = 1;
    l->attr.test = iip ? 0x50000 : 0x30000;
    l->attr.d48 = 0x47;
    switch (prim) {
    case 0:
    case 1:
        l->attr.prim = 0x8000000044;
        break;
    case 2:
        l->attr.prim = 0x8000000048;
        break;
    case 3:
        l->attr.prim = 0x8000000042;
        break;
    }
    l->attr.d58 = 0x42;
    iosUnitMatrix(&obj->l.mtx);
    for (i = 0; i < 2; i++) {
        LineMatrixPacket *p = &l->buf[i];

        p->tag = 0x60000005;
        p->w8 = 0;
        p->wC = 0x6C048000;
        mtxMul(&p->m, iosgluGetCameraContext() + 0x1A0, &l->mtx);
        p->w50 = 0x14000010;
        p->w54 = 0;
        p->w58 = 0;
        p->w5C = 0;
    }
    obj->l.visible = 1;
    obj->l.billboard = 0;
    isysAddGroupWithLinkParam(obj, B_00148798, 0, 0);
    return obj;
}

LineObj *lineObjectCreatef(int type, int prim, int iip, float r, float g, float b, float a)
{
    return createLine(type, r * 255.0f, g * 255.0f, b * 255.0f, a * 128.0f, prim, iip);
}

void lineObjectDispImmediate(int type, Mtx *mtx, int r, int g, int b, int a, int prim, int iip,
                             float sx, float sy, float sz, int billboard)
{
    Mtx cam;
    LineObj *obj;
    Line *l;

    obj = createLine(type, r, g, b, a, prim, iip);
    l = &obj->l;
    iosCopyMatrix(&l->mtx, mtx);
    obj->l.scale.f[0] = sx;
    obj->l.scale.f[1] = sy;
    obj->l.scale.f[2] = sz;
    obj->l.billboard = billboard;
    iosCopyMatrix(&cam, iosgluGetCameraContext() + 0x1A0);
    if (l->billboard) {
        mtxMul(&l->buf[l->set->cur].m, &cam, &l->mtx);
        iosUnitRotation(&l->buf[l->set->cur].m);
        iosScaleMatrixV(&l->buf[l->set->cur].m, &l->buf[l->set->cur].m, &obj->l.scale);
    } else {
        iosScaleMatrixV(&l->buf[l->set->cur].m, &l->mtx, &obj->l.scale);
        mtxMul(&l->buf[l->set->cur].m, &cam, &l->buf[l->set->cur].m);
    }
    transMicroCode(0xB);
    iosDlLockObj(obj);
    iosDlChainTailCurrent(l);
    iosDlChainTailCurrent(&l->buf[l->set->cur]);
    iosDlChainTailCurrent(l->set->pkt[l->set->cur]);
    isysRequestDeleteObj(obj);
}

#define STEP4(q) \
    q++;         \
    q++;         \
    q++;         \
    q++
#define STEP16(q) \
    STEP4(q);     \
    STEP4(q);     \
    STEP4(q);     \
    STEP4(q)
#define STEP20(q) \
    STEP16(q);    \
    STEP4(q)

/* GS PRIM: the primitive type with AA1 when aa is set, alpha blending otherwise. */
static inline s64 gsPrim(int type, int aa)
{
    return ((s64)aa << 7) | (aa == 0 ? type | 0x40 : type);
}

/* Defines a builder for a packet of `count` table vertices: a setup tag with primitive `type` and
 * NLOOP `first`, then the vertices as one strip of `type2`, drawn by the VIF code `kick`. `index`
 * is the vertex loop's type. A macro rather than an inline function: gcc must see the constants
 * before its loop pass. */
#define SHAPE_BUILDER(name, id_, type, first, type2, verts, count, kick, index)                   \
    static void *name(int aa)                                                                     \
    {                                                                                             \
        DrawPacketSet *set = iosMallocAlign(rootPtn, (count + 7) * 0x20, 0x10);                   \
        int i;                                                                                    \
                                                                                                  \
        set->id = id_;                                                                            \
        set->pkt[0] = (int *)((char *)set + 0x20);                                                \
        set->pkt[1] = (int *)((char *)set + 0x20 + (count + 6) * 0x10);                           \
        set->cur = 0;                                                                             \
        for (i = 0; i < 2; i++) {                                                                 \
            index j;                                                                              \
            int *q;                                                                               \
                                                                                                  \
            *(s64 *)(set->pkt[i] + 0) = 0x60000005 + count;                                       \
            set->pkt[i][2] = 0x10000000;                                                          \
            set->pkt[i][3] = 0;                                                                   \
            set->pkt[i][4] = 0;                                                                   \
            set->pkt[i][5] = 0;                                                                   \
            set->pkt[i][6] = 0x1000101;                                                           \
            set->pkt[i][7] = 0x6C0103A0;                                                          \
            *(s64 *)(set->pkt[i] + 8) = (gsPrim(type, aa) << 47) | 0x1000400000008000L | first;   \
            *(s64 *)(set->pkt[i] + 10) = 4;                                                       \
            set->pkt[i][12] = 0;                                                                  \
            set->pkt[i][13] = 0;                                                                  \
            set->pkt[i][14] = 0;                                                                  \
            set->pkt[i][15] = 0x6C018000 + (count << 16);                                         \
            *(s64 *)(set->pkt[i] + 18) = 0xDF00000004L;                                           \
            *(s64 *)(set->pkt[i] + 16) = (gsPrim(type2, aa) << 47) | 0x1000400000008000L | count; \
            q = set->pkt[i];                                                                      \
            STEP20(q);                                                                            \
            for (j = 0; j < count; j++) {                                                         \
                *(s128 *)q = *(s128 *)&verts[j];                                                  \
                q += 4;                                                                           \
            }                                                                                     \
            *q++ = kick;                                                                          \
            *q++ = 0;                                                                             \
            *q++ = 0;                                                                             \
            *q++ = 0x10000000;                                                                    \
        }                                                                                         \
        return set;                                                                               \
    }

static Vec D_00135CE0[] = {
    {{-0.5f, 0.0f, 0.0f, 1.0f}}, {{-0.5f, 0.0f, 1.0f, 1.0f}}, {{0.5f, 0.0f, 1.0f, 1.0f}},
    {{0.5f, 0.0f, 0.0f, 1.0f}},  {{-0.5f, 0.0f, 0.0f, 1.0f}},
};

SHAPE_BUILDER(func_00018228, 0, 2, 2, 2, D_00135CE0, 5, 0x14000012, unsigned int)

static Vec D_00135D30[] = {
    {{0.0f, 0.0f, 0.0f, 1.0f}},
    {{0.5f, 0.0f, 1.0f, 1.0f}},
    {{-0.5f, 0.0f, 1.0f, 1.0f}},
    {{0.0f, 0.0f, 0.0f, 1.0f}},
};

SHAPE_BUILDER(func_000183F0, 0, 2, 2, 2, D_00135D30, 4, 0x14000012, unsigned int)

static Vec D_00135D70[] = {
    {{-0.5f, -0.5f, 0.0f, 1.0f}}, {{-0.5f, 0.5f, 0.0f, 1.0f}},  {{0.5f, 0.5f, 0.0f, 1.0f}},
    {{0.5f, -0.5f, 0.0f, 1.0f}},  {{-0.5f, -0.5f, 0.0f, 1.0f}},
};

SHAPE_BUILDER(func_000185B8, 4, 2, 2, 2, D_00135D70, 5, 0x14000012, int)

static void *func_00018778(int aa)
{
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x500, 0x10);
    int k;

    set->id = 6;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x290);
    set->cur = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int *q;
        s64 prim;
        int cycle;
        int unpack;
        int nloop = 4;
        s64 nregs = 0xDF00000000L;
        Quad *p = (Quad *)set->pkt[k];

        __asm__ volatile("");
        cycle = 0x1000101;
        __asm__ volatile("" : "+r"(cycle));
        unpack = 0x6C0103A0;
        __asm__ volatile("" : "+r"(unpack));
        p[1].w[2] = cycle;
        __asm__("" : "+m"(p[1].w[2]));
        p[1].w[3] = unpack;
        p[0].l[0] = 0x60000026;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        prim = ((s64)aa << 7) | (aa == 0 ? 0x42 : 2);
        p[2].l[0] = (prim << 47) | 0x1000400000008002L;
        p[2].l[1] = nloop;
        p[3].w[0] = 0x10000000;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        p[3].w[3] = 0x6C228000;
        p[4].l[0] = (prim << 47) | 0x1000400000008021L;
        p[4].l[1] = nregs | nloop;
        q = (int *)(p + 5);
        for (i = 0; i < 33; i++) {
            float a = (float)i * 6.2831853f * 0.03125f;
            union {
                Vec v;
                s128 q;
            } u;
            Vec v;

            v.f[0] = iosGetCosf(a);
            v.f[1] = iosGetSinf(a);
            v.f[2] = 0.0f;
            v.f[3] = 1.0f;
            u.v = v;
            *(s128 *)q = u.q;
            q += 4;
        }
        *q++ = 0x14000012;
        *q++ = 0;
        *q++ = 0;
        *q++ = 0x10000000;
    }
    return set;
}

static Vec D_00135DC0[] = {
    {{-1.0f, -1.0f, -1.0f, 1.0f}}, {{1.0f, -1.0f, -1.0f, 1.0f}},  {{1.0f, -1.0f, -1.0f, 1.0f}},
    {{1.0f, -1.0f, 1.0f, 1.0f}},   {{1.0f, -1.0f, 1.0f, 1.0f}},   {{-1.0f, -1.0f, 1.0f, 1.0f}},
    {{-1.0f, -1.0f, 1.0f, 1.0f}},  {{-1.0f, -1.0f, -1.0f, 1.0f}}, {{-1.0f, -1.0f, -1.0f, 1.0f}},
    {{-1.0f, 1.0f, -1.0f, 1.0f}},  {{1.0f, -1.0f, -1.0f, 1.0f}},  {{1.0f, 1.0f, -1.0f, 1.0f}},
    {{1.0f, -1.0f, 1.0f, 1.0f}},   {{1.0f, 1.0f, 1.0f, 1.0f}},    {{-1.0f, -1.0f, 1.0f, 1.0f}},
    {{-1.0f, 1.0f, 1.0f, 1.0f}},   {{-1.0f, 1.0f, -1.0f, 1.0f}},  {{1.0f, 1.0f, -1.0f, 1.0f}},
    {{1.0f, 1.0f, -1.0f, 1.0f}},   {{1.0f, 1.0f, 1.0f, 1.0f}},    {{1.0f, 1.0f, 1.0f, 1.0f}},
    {{-1.0f, 1.0f, 1.0f, 1.0f}},   {{-1.0f, 1.0f, 1.0f, 1.0f}},   {{-1.0f, 1.0f, -1.0f, 1.0f}},
};

static void *func_000189B0(int aa)
{
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x6A0, 0x10);
    int k;
    VifCode cycle;

    set->id = 8;
    cycle.w = 0x1000000;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x360);
    set->cur = 0;
    cycle.w |= 0x101;
    for (k = 0; k < 2; k++) {
        int i;
        int nloop = 4;
        s64 nregs = 0xDF00000000L;
        s64 tag;
        int *q;
        Quad *p = (Quad *)set->pkt[k];

        p[0].l[0] = 0x60000033;
        p[0].w[2] = 0x10000000;
        p[0].w[3] = 0;
        p[1].w[0] = 0;
        p[1].w[1] = 0;
        p[1].w[2] = cycle.w;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[2].l[1] = nloop;
        p[3].w[0] = 0;
        p[3].w[1] = 0;
        p[3].w[2] = 0;
        p[3].w[3] = 0x6C038000;
        q = (int *)p;
        STEP16(q);
        tag = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        for (i = 0; i < 12; i++) {
            *(s64 *)q = tag;
            q += 2;
            *(s64 *)q = nregs | nloop;
            q += 2;
            ((Quad *)q)->q = ((Quad *)&D_00135DC0[i * 2])->q;
            q += 4;
            ((Quad *)q)->q = ((Quad *)&D_00135DC0[i * 2 + 1])->q;
            q += 4;
            *q++ = 0x14000012;
            *q++ = 0;
            *q++ = 0;
            *q++ = i == 11 ? 0x10000000 : 0x6C038000;
        }
    }
    return set;
}

static void *func_00018BC0(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x2BC0, 0x10);

    set->id = 0xA;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0x15F0);
    set->cur = 0;
    for (k = 0; k < 2; k++) {
        int i;
        int j;
        int nloop = 4;
        int *q;
        s64 vif;
        int regs = 0xDF;
        Vec u;
        Quad *p = (Quad *)set->pkt[k];

        vif = 0x6000015C;
        p[1].w[2] = 0x1000101;
        p[1].w[3] = 0x6C0103A0;
        p[2].l[0] = (gsPrim(2, aa) << 47) | 0x1000400000008002L;
        p[3].w[3] = 0x6C0E8000;
        p[0].l[0] = vif;
        p[0].w[2] = 0x10000000;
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
            STEP16(q);
            for (i = 0; i < 11; i++) {
                float a = ((float)i + 1.0f) * 3.1415927f / 12.0f;
                float s = iosGetSinf(a);
                float c = iosGetCosf(a);

                *(s64 *)q = prim | 0x100040000000800DL;
                q += 2;
                *(s64 *)q = (s64)regs << 32 | nloop;
                q += 2;
                for (j = 0; j < 13; j++) {
                    float t = (float)j * 6.2831853f / 12.0f;
                    Vec v;

                    v.f[0] = s * iosGetCosf(t);
                    v.f[1] = c;
                    v.f[2] = s * iosGetSinf(t);
                    v.f[3] = 1.0f;
                    u = v;
                    *(s128 *)q = ((Quad *)&u)->q;
                    q += 4;
                }
                *q++ = 0x14000012;
                *q++ = 0;
                *q++ = 0;
                *q++ = 0x6C0E8000;
            }
            for (i = 0; i < 12; i++) {
                float a = (float)i * 6.2831853f / 12.0f;
                float s = iosGetSinf(a);
                float c = iosGetCosf(a);

                *(s64 *)q = prim | 0x100040000000800DL;
                q++;
                q++;
                *(s64 *)q = (s64)regs << 32 | nloop;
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
    }
    return set;
}

static void *func_00019040(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x17A0, 0x10);

    set->id = 0xC;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0xBE0);
    set->cur = 0;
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
        STEP16(q);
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

static void *func_000194B8(int aa)
{
    int k;
    DrawPacketSet *set = iosMallocAlign(rootPtn, 0x1B40, 0x10);

    set->id = 0xE;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0xDB0);
    set->cur = 0;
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
    set->id = 0x10;
    set->pkt[1] = (int *)((char *)set + 0x120);
    set->cur = 0;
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
        STEP20(q);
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

static void *func_00019B78(int aa)
{
    DrawPacketSet *set;
    int i;
    float mh = -0.5f, two = 2.0f, ms = -0.8660254f, ps = 0.8660254f;
    float v[8][4] __attribute__((aligned(16))) = {
        {0.0f, 0.0f, 1.0f, 1.0f}, {ms, 0.0f, mh, 1.0f}, {0.0f, two, 0.0f, 1.0f},
        {0.0f, 0.0f, 1.0f, 1.0f}, {ps, 0.0f, mh, 1.0f}, {0.0f, two, 0.0f, 1.0f},
        {ms, 0.0f, mh, 1.0f},     {ps, 0.0f, mh, 1.0f},
    };

    set = iosMallocAlign(rootPtn, 0x1E0, 0x10);

    set->pkt[0] = (int *)((char *)set + 0x20);
    set->id = 0x12;
    set->pkt[1] = (int *)((char *)set + 0x100);
    set->cur = 0;
    for (i = 0; i < 2; i++) {
        unsigned int j;
        int *q;

        *(s64 *)(set->pkt[i] + 0) = 0x6000000D;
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
        set->pkt[i][15] = 0x6C098000;
        *(s64 *)(set->pkt[i] + 18) = 0xDF00000004L;
        *(s64 *)(set->pkt[i] + 16) = (gsPrim(2, aa) << 47) | 0x1000400000008008L;
        q = set->pkt[i];
        STEP20(q);
        for (j = 0; j < 8; j++) {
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

static Vec D_00135F40[] = {
    {{-0.5f, 0.0f, 0.0f, 1.0f}},
    {{-0.5f, 0.0f, 1.0f, 1.0f}},
    {{0.5f, 0.0f, 0.0f, 1.0f}},
    {{0.5f, 0.0f, 1.0f, 1.0f}},
};

SHAPE_BUILDER(func_00019DE0, 0x14, 5, 0, 4, D_00135F40, 4, 0x14000014, unsigned int)

static Vec D_00135F80[] = {
    {{0.0f, 0.0f, 0.0f, 1.0f}},
    {{0.5f, 0.0f, 1.0f, 1.0f}},
    {{-0.5f, 0.0f, 1.0f, 1.0f}},
};

SHAPE_BUILDER(func_00019FB8, 0, 5, 2, 4, D_00135F80, 3, 0x14000014, unsigned int)

static Vec D_00135FB0[] = {
    {{-0.5f, -0.5f, 0.5f, 1.0f}},  {{-0.5f, 0.5f, 0.5f, 1.0f}},  {{0.5f, -0.5f, 0.5f, 1.0f}},
    {{0.5f, 0.5f, 0.5f, 1.0f}},    {{0.5f, -0.5f, -0.5f, 1.0f}}, {{0.5f, 0.5f, -0.5f, 1.0f}},
    {{-0.5f, -0.5f, -0.5f, 1.0f}}, {{-0.5f, 0.5f, -0.5f, 1.0f}}, {{-0.5f, -0.5f, 0.5f, 1.0f}},
    {{-0.5f, 0.5f, 0.5f, 1.0f}},
};

SHAPE_BUILDER(func_0001A190, 0x14, 5, 0, 4, D_00135FB0, 10, 0x14000014, unsigned int)

void lineObjectFlip(void)
{
    Mtx cam;
    void **node;
    LineObj *obj;
    Line *l;
    void **it;
    void *last;
    int n;
    Mtx *cp;

    n = 0;
    last = 0;
    for (it = isysGroupForFirst(B_00148798, 0); it != 0; it = isysGroupForNext(it, 0)) {
        last = *it;
        n++;
    }
    if (last != 0) {
        isysGroupForExit(last, 0);
    }
    if (n != 0) {
        iosDlPushLayer(0x17);
        obj = 0;
        transMicroCode(0xB);
        iosCopyMatrix(&cam, iosgluGetCameraContext() + 0x1A0);
        for (node = isysGroupForFirst(B_00148798, 0); node != 0; node = isysGroupForNext(node, 0)) {
            obj = *node;
            cp = &cam;
            l = &obj->l;
            if (!l->visible) {
                continue;
            }
            if (l->billboard) {
                mtxMul(&l->buf[l->set->cur].m, cp, &obj->l.mtx);
                iosUnitRotation(&l->buf[l->set->cur].m);
                iosScaleMatrixV(&l->buf[l->set->cur].m, &l->buf[l->set->cur].m, &obj->l.scale);
            } else {
                iosScaleMatrixV(&l->buf[l->set->cur].m, &obj->l.mtx, &obj->l.scale);
                mtxMul(&l->buf[l->set->cur].m, cp, &l->buf[l->set->cur].m);
            }
            iosDlLockObj(obj);
            iosDlChainTailCurrent(l);
            iosDlChainTailCurrent(&l->buf[l->set->cur]);
            iosDlChainTailCurrent(l->set->pkt[l->set->cur]);
        }
        if (obj != 0) {
            isysGroupForExit(obj, 0);
        }
        iosDlPopLayer();
    }
    for (n = 0; n < LINE_SHAPES; n++) {
        ((DrawPacketSet *)B_00148730[n])->cur ^= 1;
    }
}

void debugLineObjectSetup(void)
{
    D_00135C58 = -1;
    transMicroCode(11);
}

void debugLineObjectSetAttribute(int attr) { setAttr(attr); }

void *debugLineObjectCreateAttributre(int mode, int width, int flag, float r, float g, float b,
                                      float a)
{
    return createAttr(mode, width, flag, r, g, b, a);
}

void debugLineObjectSetMatrix(float *matrix)
{
    float m[4][4] __attribute__((aligned(16)));
    LinePacket *pkt = iosAllocPacketPtrPath1(0x40);
    float *p;
    int i, j;

    *pkt = D_00135C60;
    mtxMul(m, iosgluGetCameraContext() + 0x1A0, matrix);
    p = (float *)pkt + 3;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            p[i * 3 + j] = m[i][j];
        }
    }
    iosDlChainTailCurrent(pkt);
}

void debugLineObjectSetBillboardMatrix(float *matrix, float sx, float sy, float sz)
{
    float m[4][4] __attribute__((aligned(16)));
    LinePacket *pkt = iosAllocPacketPtrPath1(0x40);
    float scale[4] __attribute__((aligned(16))) = {sx, sy, sz, 1.0f};
    float *p;
    int i, j;

    *pkt = D_00135CA0;
    mtxMul(m, iosgluGetCameraContext() + 0x1A0, matrix);
    iosUnitRotation(&m[0][0]);
    iosScaleMatrixV(&m[0][0], &m[0][0], scale);
    i = 0;
    p = (float *)pkt + 3;
    for (; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            p[i * 3 + j] = m[i][j];
        }
    }
    iosDlChainTailCurrent(pkt);
}

void debugLineObjectDisp(int type)
{
    DrawPacketSet *set = (DrawPacketSet *)B_00148730[type];

    iosDlChainTailCurrent(set->pkt[iosDlGetWorkBufId()]);
}

void lineObjectDispImmediatef(int type, Mtx *mtx, int prim, int iip, float sx, float sy, float sz,
                              float r, float g, float b, float a, int billboard)
{
    Mtx cam;
    LineObj *obj;
    Line *l;

    obj = lineObjectCreatef(type, prim, iip, r, g, b, a);
    l = &obj->l;
    iosCopyMatrix(&obj->l.mtx, mtx);
    obj->l.scale.f[0] = sx;
    obj->l.scale.f[1] = sy;
    obj->l.scale.f[2] = sz;
    obj->l.billboard = billboard;
    iosCopyMatrix(&cam, iosgluGetCameraContext() + 0x1A0);
    if (l->billboard) {
        mtxMul(&l->buf[l->set->cur].m, &cam, &obj->l.mtx);
        iosUnitRotation(&l->buf[l->set->cur].m);
        iosScaleMatrixV(&l->buf[l->set->cur].m, &l->buf[l->set->cur].m, &obj->l.scale);
    } else {
        iosScaleMatrixV(&l->buf[l->set->cur].m, &obj->l.mtx, &obj->l.scale);
        mtxMul(&l->buf[l->set->cur].m, &cam, &l->buf[l->set->cur].m);
    }
    transMicroCode(0xB);
    iosDlLockObj(obj);
    iosDlChainTailCurrent(l);
    iosDlChainTailCurrent(&l->buf[l->set->cur]);
    iosDlChainTailCurrent(l->set->pkt[l->set->cur]);
    isysRequestDeleteObj(obj);
}

LineObj *lineObjectCreate(int type, int r, int g, int b, int a, int prim, int iip)
{
    return createLine(type, r, g, b, a, prim, iip);
}

void lineObjectDelete(void *object) { isysRequestDeleteObj(object); }

/* The packet builders, each called without and with antialiasing. */
static void *(*D_00136050[LINE_SHAPES])(int aa) = {
    func_00018228, func_00018228, func_000183F0, func_000183F0, func_000185B8, func_000185B8,
    func_00018778, func_00018778, func_000189B0, func_000189B0, func_00018BC0, func_00018BC0,
    func_00019040, func_00019040, func_000194B8, func_000194B8, func_00019900, func_00019900,
    func_00019B78, func_00019B78, func_00019DE0, func_00019DE0, func_00019FB8, func_00019FB8,
    func_0001A190, func_0001A190,
};

void lineObjectInit(void)
{
    int i;

    for (i = 0; i < LINE_SHAPES; i++) {
        if (D_00136050[i] != 0)
            B_00148730[i] = (int)D_00136050[i](i & 1);
    }
    isysInitGroup(B_00148798);
}

/* The line objects' destructor: nothing to free. */
static void func_0001B338(void) {}
