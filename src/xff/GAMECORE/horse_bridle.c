/* Horse bridle and creature cloth: the script calls that set the horse's bridle type and terminal parent points,
   the horse bridle and horse cloth updates, the Minotaur A/C and Guard A cloth updates, and the static
   getClothDynamics callbacks that keep their cloth points clear of the collision volumes. */

typedef struct {
    int unk0;
    int rows;
    int cols;
    char pad0C[0x1C];
    float *params;
} ClothDesc;

typedef struct {
    ClothDesc *desc;
    int unk4;
    int unk8;
    char *rowTab;
} ClothObj;

typedef struct {
    float mat[16];
    float inv[16];
    float lim;
    float ofs;
    int sign;
} BridleParam;

typedef struct { char data[0x40]; } GeometryPointer;
typedef struct { char data[0x90]; } ClothChain;
typedef struct { ClothChain *chains; short count; } ClothChainList;
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; struct { float x, y, z, w; } v; } Vec4;

typedef struct {
    int unk0;
    short count;
    short pad6;
} ClothList;

/* Reading layout pointers through a union with a float keeps each load after the preceding float stores, like the
   Original. */
typedef union { char *p; float f; } PU;

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern char *GetSCRCharaAIWorkPtr(void *);
extern void *GetCharacterClass(void *character);
extern char *GetLayoutClass();
extern void gStatUnloadHorseChara(void);
extern void GetGeometryPointerPosition(float *, void *);
extern int GetGeometryPointerObject(void *);
extern void clothmath_doubleTensionMove(float *, float *, float *, float, float, float);
extern void iosTransMatrixF(void *, void *, float, float, float);
extern void iosMulRotMatrixYInt16(void *, void *, int);
extern void iosMulRotMatrixXInt16(void *, void *, int);
extern int getClothDynamics(void *, void *, float, float, int, void *, void *);
extern void SetGeometryPointerNodePosState(GeometryPointer *, void *, int, float *, void *);
extern void SetClothSingleFixedChainLeafFixGeometryPointer(ClothChain *, GeometryPointer *);
extern void SetClothSingleFixedChainLeafFixNodeOffset(void *, int);
extern void SetClothWorkDispFlag(void *, int, int);
extern void ParentLayoutObj(void *, GeometryPointer *);

extern const unsigned char RO_0017D4F0[][4];
extern const signed char RO_0017D500[];
extern Vec4 RO_0017D510;
extern float IdentityQuaternion[4];

static void func_0005D2C8(void *character);

static inline void mulMat4(float *dst, float *vec, void *mat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(vec), "r"(mat) : "memory");
}

/* The same block as mulMat4, as a statement macro: func_0005E108 needs it written out in the loop body so that
   loop invariant motion hoists the delta buffer pointer as in the Original. */
#define MUL_MAT4(dst, vec, mat)                \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
    "lqc2 vf14, 0x0(%2)\n"                     \
    "lqc2 vf15, 0x10(%2)\n"                    \
    "lqc2 vf16, 0x20(%2)\n"                    \
    "lqc2 vf17, 0x30(%2)\n"                    \
    "vmulax.xyzw ACC, vf14, vf8x\n"            \
    "vmadday.xyzw ACC, vf15, vf8y\n"           \
    "vmaddaz.xyzw ACC, vf16, vf8z\n"           \
    "vmaddw.xyzw vf10, vf17, vf8w\n"           \
    "sqc2 vf10, 0x0(%0)\n"                     \
    : : "r"(dst), "r"(vec), "r"(mat) : "memory")

static inline float len2xz(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline float len2xy(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void scaleXZ(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
}

static inline void scaleXY(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline int checkClothSurface(char *characterClass, float limit)
{
    int result = 1;

    if (*(signed char *)(characterClass + 0x362)) {
        if (*(float *)(characterClass + 0x10C4) > limit) {
            return 0;
        }
        return result;
    }
    return 1;
}

void SCRHorseUnLoad(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0005D2C8);
}

void nico_setHorseBridleObjToHorseWork(void *actor, void *bridle)
{
    *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248) = bridle;
}

int nico_horseClothOverSurfDetectFunc(void *character)
{
    return checkClothSurface(GetCharacterClass(character), 1.2f);
}

static void func_0005D2C8(void *character)
{
    gStatUnloadHorseChara();
}

/* Cloth callback for the horse bridle strips: keeps each point beside the bridle frame (x limited by side, then a
   0.38-radius cylinder around the offset y/z and the xy plane), relaxes the strip toward the two geometry anchor
   points with clothmath_doubleTensionMove, and holds the last segment's length. */
static void func_0005D2E0(ClothObj *cloth, char *lay, BridleParam *bp)
{
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int i;
    float *tbuf;
    float *inv = bp->inv;
    /* Only inv is taken from the parameter itself; every other access goes
       through this copy, so inv is computed from the incoming $a2. */
    register BridleParam *b asm("$20") = bp;
    float *tp;

    tbuf = tmp; /* taking tmp's address before the loop (permuter find) */
    for (i = 0; i < 1; i++) {
        ClothDesc *desc = cloth->desc;
        char *row = cloth->rowTab;
        float *params = desc->params;
        int cols = desc->cols;
        float f20 = params[1];
        float f21 = params[2];
        float f22 = f20 * f20;
        float *p = *(float **)(row + 0x10) + 4;
        int j = cols - 3;
        int c;
        float lim = b->lim;
        float ofs = b->ofs;
        int n;
        int k;
        char *geo;
        int m;
        float *q;

        int last = cols - 1;
        int isign = b->sign;

        if (j != -1) {
            tp = tbuf;

            do {
                float off;
                float d;

                mulMat4(tp, p, inv);
                if (tmp[0] * (float)isign < lim * (float)isign)
                    tmp[0] = lim;
                off = ofs + tp[1];
                tmp[2] = tmp[2] - off;
                d = len2xz(tmp);
                if (d < 0.1444f)
                    scaleXZ(tp, fsqrt(0.1444f / d));
                tmp[2] = tmp[2] + off;
                if (ofs < tmp[2]) {
                    if (0.0f < tmp[1]) {
                        tmp[0] = (float)isign * 0.38f;
                        mulMat4(p, tp, b->mat);
                    } else {
                        d = len2xy(tmp);
                        if (d < 0.1444f)
                            scaleXY(tp, fsqrt(0.1444f / d));
                    }
                }
                mulMat4(p, tp, b->mat);
                p += 4;
            } while (--j != -1);
        }
        geo = (char *)cloth + 0x30;
        k = *(unsigned char *)(geo + 0x41);
        n = last - k;
        GetGeometryPointerPosition(*(float **)(row + 0x10) + n * 4, geo);
        c = n - 2;
        m = n - 1;
        q = *(float **)(row + 0x10) + 4;
        if (c != -1) {
            do {
                clothmath_doubleTensionMove(q, q + 4, q - 4, f22, f20, f21);
                q += 4;
            } while (--c != -1);
        }
        q = *(float **)(row + 0x10) + m * 4;
        c = m - 1;
        if (c != -1) {
            do {
                clothmath_doubleTensionMove(q, q - 4, q + 4, f22, f20, f21);
                q -= 4;
            } while (--c != -1);
        }
        if (k != 0) {
            float *r;
            GetGeometryPointerPosition(*(float **)(row + 0x10) + last * 4, (char *)cloth + 0x30);
            r = *(float **)(row + 0x10) + desc->cols * 4 - k * 4;
            c = k - 1;
            if (c != -1) do {
                float *nx;
                if (c != 0) {
                    nx = r + 4;
                    clothmath_doubleTensionMove(r, nx, r - 4, f22, f20, f21);
                } else {
                    float qq;
                    int qi;
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsub.xyzw vf8, vf5, vf6\n"
                                         "vmul.xyz vf7, vf8, vf8\n"
                                         "vaddy.x vf7, vf7, vf7y\n"
                                         "vaddz.x vf7, vf7, vf7z\n"
                                         "vrsqrt Q, vf0w, vf7x\n"
                                         "sqc2 vf8, 0x0(%3)\n"
                                         "vwaitq\n"
                                         "cfc2.ni %0, $vi22\n"
                                         : "=r"(qi) : "r"(r), "r"(r - 4), "r"(delta) : "memory");
                    __asm__("mtc1 %1, %0" : "=f"(qq) : "r"(qi));
                    nx = r + 4;
                    if (qq < f21) {
                        float s = f20 * qq;
                        __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                             "lqc2 vf5, 0x0(%1)\n"
                                             "mfc1 $8, %2\n"
                                             "qmtc2.ni $8, vf6\n"
                                             "vmulx.xyz vf5, vf5, vf6x\n"
                                             "vadd.xyz vf7, vf7, vf5\n"
                                             "sqc2 vf7, 0x0(%3)\n"
                                             : : "r"(r - 4), "r"(delta), "f"(s), "r"(r) : "$8", "memory");
                    }
                }
                r = nx;
            } while (--c != -1);
        }
    }
}

/* Inlined copy of nico_setHorseBridleTerminalParentPoint, used by nico_resetHorseBridleTerminalParentPoint. */
static inline void inl_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs)
{
    GeometryPointer pointer[2];
    Vec4 p;
    GeometryPointer *first, *second;
    ClothChainList *list;
    ClothChain *chain;
    int i, count;

    p.q = pos->q;
    p.v.x = pos->v.x - ofs;
    SetGeometryPointerNodePosState(&pointer[0], target, node, IdentityQuaternion, &p);
    p.v.x = pos->v.x + ofs;
    SetGeometryPointerNodePosState(&pointer[1], target, node, IdentityQuaternion, &p);
    first = &pointer[0];
    list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    count = list->count;
    chain = list->chains;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : &pointer[1]);
    ParentLayoutObj(obj, &pointer[0]);
}

void nico_resetHorseBridleTerminalParentPoint(void *obj)
{
    ClothChainList *list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    int count = list->count;
    const unsigned char *base = &RO_0017D4F0[0][0];
    const unsigned char *tbl;
    ClothChain *chain = list->chains;
    int i;

    tbl = base + 0xC;
    for (i = 0; i < count; i++, chain++) {
        SetClothSingleFixedChainLeafFixNodeOffset(chain, *tbl++);
        SetClothWorkDispFlag(list, i, RO_0017D500[i]);
    }
    inl_setHorseBridleTerminalParentPoint(obj, *(void **)(GetLayoutClass(obj) + 0x194), 0, &RO_0017D510, 0.0f);
}

/* Cloth callback for the horse strips past the first two: keeps each point out of a 0.5-radius cylinder around
   the bone at layout +0x158 (offset -0.43 in z and rotated about X), then pulls it back toward the previous point
   when the segment gets too long. */
static void func_0005D888(ClothObj *cloth, char *lay)
{
    float m[16] __attribute__((aligned(16)));
    float im[16] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    ClothDesc *desc;
    char *row;
    int r;
    int cols;
    float *params;
    float f3;
    float f4;
    int c;

    iosTransMatrixF(m, *(char **)(lay + 0x158), 0.0f, 0.0f, -0.43f);
    iosMulRotMatrixXInt16(m, m, -0x4800);
    matInverse(im, m);
    desc = cloth->desc;
    row = cloth->rowTab;
    r = desc->rows;
    cols = desc->cols;
    params = desc->params;
    f3 = params[1];
    f4 = params[2];
    if (--r != -1) do {
        float *prev = *(float **)(row + 0x10);
        c = cols - 2;
        if (c != -1) do {
            float *p = prev + 4;
            float d;

            mulMat4(tmp, p, im);
            d = len2xy(tmp);
            if (d < 0.25f) {
                scaleXY(tmp, fsqrt(0.25f / d));
                mulMat4(p, tmp, m);
            }
            {
                float q;
                int qi;
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=r"(qi) : "r"(p), "r"(prev), "r"(delta) : "memory");
                __asm__("mtc1 %1, %0" : "=f"(q) : "r"(qi));
                if (q < f4) {
                    float s = f3 * q;
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "lqc2 vf5, 0x0(%1)\n"
                                         "mfc1 $8, %2\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%3)\n"
                                         : : "r"(prev), "r"(delta), "f"(s), "r"(p) : "$8", "memory");
                }
            }
            prev = p;
        } while (--c != -1);
        row += 0x18;
    } while (--r != -1);
}

/* Cloth callback for the first two horse strips: keeps each point out of the three anchor cylinders built by
   nico_execHorseCloth, then pulls it back toward the previous point when the segment gets too long. */
static void T_0005DAB8(ClothObj *cloth, int unused, char *world)
{
    ClothDesc *desc = cloth->desc;
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    char *row = cloth->rowTab;
    int r = desc->rows;
    int cols = desc->cols;
    float *params = desc->params;
    float f3 = params[1];
    float f4 = params[2];
    int c;

    if (--r != -1) do {
        float *prev = *(float **)(row + 0x10);
        c = cols - 2;
        if (c != -1) do {
            float *p = prev + 4;
            float d;
            float lim;

            mulMat4(tmp, p, world + 0x40);
            if (tmp[2] < 0.0f) {
                d = len2xy(tmp);
                if (d < (lim = *(float *)(world + 0x180))) {
                    scaleXY(tmp, fsqrt(lim / d));
                    mulMat4(p, tmp, world);
                }
            } else {
                mulMat4(tmp, p, world + 0xC0);
                if (tmp[2] < 0.0f) {
                    d = len2xy(tmp);
                    if (d < (lim = *(float *)(world + 0x184))) {
                        scaleXY(tmp, fsqrt(lim / d));
                        mulMat4(p, tmp, world + 0x80);
                    }
                } else {
                    mulMat4(tmp, p, world + 0x140);
                    d = len2xy(tmp);
                    if (d < (lim = *(float *)(world + 0x188))) {
                        scaleXY(tmp, fsqrt(lim / d));
                        mulMat4(p, tmp, world + 0x100);
                    }
                }
            }
            {
                float q;
                int qi;
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=r"(qi) : "r"(p), "r"(prev), "r"(delta) : "memory");
                __asm__("mtc1 %1, %0" : "=f"(q) : "r"(qi));
                if (q < f4) {
                    float s = f3 * q;
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "lqc2 vf5, 0x0(%1)\n"
                                         "mfc1 $8, %2\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%3)\n"
                                         : : "r"(prev), "r"(delta), "f"(s), "r"(p) : "$8", "memory");
                }
            }
            prev = p;
        } while (--c != -1);
        row += 0x18;
    } while (--r != -1);
}

/* Horse cloth update: builds three anchor matrices (layout +0x158 plus 0x5C0, 0x580 and 0x40, rotated about X) and
   their inverses with three parameters, then runs getClothDynamics for every cloth in the list at +0x178 (stride
   0x90): the first two with T_0005DAB8 and the anchor data, the rest with func_0005D888. */
void nico_execHorseCloth(int unused, int a1, float f23, float f22)
{
    struct {
        float m1[16];
        float im1[16];
        float m2[16];
        float im2[16];
        float m3[16];
        float im3[16];
        float v[4];
    } L __attribute__((aligned(16)));
    char *lay;
    char *cl;
    char *p;
    int n;
    int i;

    lay = GetLayoutClass();
    iosTransMatrixF(L.m1, ((PU *)(lay + 0x158))->p + 0x5C0, 0.0f, 0x1.47ae1p-5f, 0x1.999998p-5f);
    iosMulRotMatrixXInt16(L.m1, L.m1, 0xB00);
    matInverse(L.im1, L.m1);
    L.v[0] = 0x1.47ae1p-5f;
    iosTransMatrixF(L.m2, ((PU *)(lay + 0x158))->p + 0x580, 0.0f, -0x1.47ae1p-4f, 0.0f);
    iosMulRotMatrixXInt16(L.m2, L.m2, 0xF00);
    matInverse(L.im2, L.m2);
    L.v[1] = 0x1.8c7e26p-5f;
    iosTransMatrixF(L.m3, ((PU *)(lay + 0x158))->p + 0x40, 0.0f, 0x1.d70a3cp-3f, 0.0f);
    iosMulRotMatrixXInt16(L.m3, L.m3, -0xC00);
    matInverse(L.im3, L.m3);
    L.v[2] = 0x1.be0deap-4f;
    cl = ((PU *)(lay + 0x178))->p;
    n = *(short *)(cl + 4);
    p = *(char **)cl;
    i = 0;
    if (n > 0) {
        do {
            int t = i < 2;
            i++;
            if (t) {
                getClothDynamics(p, lay, f23, f22, a1, (void *)T_0005DAB8, &L);
            } else {
                getClothDynamics(p, lay, f23, f22, a1, (void *)func_0005D888, 0);
            }
            p += 0x90;
        } while (i < n);
    }
}

#define COLLIDE(p, col)                                           \
    do {                                                          \
        MUL_MAT4(tmp, p, (col) + 0x40);                           \
        if (*(float *)((col) + 0x84) < tmp[2] && tmp[2] < 0.0f) { \
            float d;                                              \
            __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"            \
                "vmul.xy vf7, vf7, vf7\n"                         \
                "vaddy.x vf7, vf7, vf7y\n"                        \
                "qmfc2.ni $2, vf7\n"                              \
                "mtc1 $2, %0\n"                                   \
                : "=f"(d) : "r"(tmp) : "$2");                     \
            if (d < *(float *)((col) + 0x80)) {                   \
                float s = *(float *)((col) + 0x80) / d;           \
                __asm__("sqrt.s %0, %1" : "=f"(s) : "f"(s));      \
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"        \
                    "mfc1 $8, %1\n"                               \
                    "qmtc2.ni $8, vf6\n"                          \
                    "vmulx.xy vf5, vf5, vf6x\n"                   \
                    "sqc2 vf5, 0x0(%0)\n"                         \
                    : : "r"(tmp), "f"(s) : "$8", "memory");       \
                MUL_MAT4(p, tmp, col);                            \
            }                                                     \
        }                                                         \
    } while (0)

/* Cloth constraint pass for the Minotaur cloth: for each row, pushes each point out of the collision volumes
   (COLLIDE), then pulls it back toward the previous point through VU0 inline asm. */
static void func_0005E108(ClothObj *cloth, int unused, char *world)
{
    ClothDesc *desc = cloth->desc;
    char *row = cloth->rowTab;
    int r = desc->rows;
    float *params = desc->params;
    int cols = desc->cols;
    float f3 = params[1];
    float f4 = params[2];
    float tmp[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    while (r-- != 0) {
        float *prev = *(float **)(row + 0x10);
        int c = cols - 1;

        if (c-- != 0) {
            do {
                float *p = prev + 4;
                char *col;
                int k = *(int *)(world + 0x120);

                col = world;
                while (k-- != 0) {
                    COLLIDE(p, col);
                    col += 0x90;
                }
                {
                    float q;

                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsub.xyzw vf8, vf5, vf6\n"
                                         "vmul.xyz vf7, vf8, vf8\n"
                                         "vaddy.x vf7, vf7, vf7y\n"
                                         "vaddz.x vf7, vf7, vf7z\n"
                                         "vrsqrt Q, vf0w, vf7x\n"
                                         "sqc2 vf8, 0x0(%3)\n"
                                         "vwaitq\n"
                                         "cfc2.ni $2, $vi22\n"
                                         "mtc1 $2, %0\n"
                                         : "=f"(q) : "r"(p), "r"(prev), "r"(delta) : "$2", "memory");
                    if (q < f4) {
                        float s = f3 * q;

                        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                             "lqc2 vf5, 0x0(%2)\n"
                                             "mfc1 $8, %3\n"
                                             "qmtc2.ni $8, vf6\n"
                                             "vmulx.xyz vf5, vf5, vf6x\n"
                                             "vadd.xyz vf7, vf7, vf5\n"
                                             "sqc2 vf7, 0x0(%0)\n"
                                             : : "r"(p), "r"(prev), "r"(delta), "f"(s) : "$8", "memory");
                    }
                }
                prev = p;
            } while (c-- != 0);
        }
        row += 0x18;
    }
}

/* Sibling of nico_execMinotaurA_Cloth with different anchor offsets (layout +0x158 directly, then +0x280), offsets
   scaled by 3.0 / -1.1 and -1.67, and size parameters -5 / 36 and -5 / 49. */
void nico_execMinotaurC_Cloth(int unused, int a1, float f25, float f24)
{
    struct {
        float m1[16];
        float im1[16];
        float v80[4];
        float m2[16];
        float im2[16];
        float v110[4];
        int two;
    } L __attribute__((aligned(16)));
    char *lay;
    float f20;
    float nz;
    float z;
    char *cl;
    char *p;
    char *m;
    float h;
    int n;

    lay = GetLayoutClass();
    L.two = 2;
    z = 0.0f;
    nz = -z;
    f20 = ((PU *)(lay + 0x90))->f;
    m = (char *)L.m1;
    iosTransMatrixF(L.m1, ((PU *)(lay + 0x158))->p, f20 * nz, f20 * -1.1f, f20 * 3.0f);
    iosMulRotMatrixYInt16(L.m1, L.m1, 0);
    iosMulRotMatrixXInt16(L.m1, L.m1, 0);
    matInverse(L.im1, (float *)m);
    L.v80[1] = f20 * -5.0f;
    L.v80[0] = f20 * 36.0f * f20 * 0.25f;
    h = ((PU *)(lay + 0x90))->f;
    m = (char *)L.m2;
    iosTransMatrixF(L.m2, ((PU *)(lay + 0x158))->p + 0x280, h * nz, h * -1.67f, 2.0f * h);
    iosMulRotMatrixYInt16(L.m2, L.m2, 0);
    iosMulRotMatrixXInt16(L.m2, L.m2, 0xE38);
    matInverse(L.im2, (float *)m);
    L.v110[1] = h * -5.0f;
    L.v110[0] = h * 49.0f * h * 0.25f;
    cl = ((PU *)(lay + 0x178))->p;
    n = *(short *)(cl + 4);
    p = *(char **)cl;
    if (n > 0) {
        int i = n;
        do {
            getClothDynamics(p, lay, f25, f24, a1, (**(short **)p != 0) ? 0 : (void *)func_0005E108, &L);
            p += 0x90;
        } while (--i != 0);
    }
}

/* Minotaur A cloth update: for two cloth anchor matrices (layout +0x158 plus 0x240 / 0x280, scaled by the layout
   size at +0x90, the second rotated 0xE38 about X) builds the matrix with iosTransMatrixF and the two rotate calls,
   inverts it into the next slot, stores two size-scaled parameters beside each, then runs getClothDynamics for
   every cloth in the list at +0x178 (stride 0x90), passing func_0005E108 unless the first entry's flag is nonzero.
   The matrices and the int 2 sit in one frame struct. */
void nico_execMinotaurA_Cloth(int unused, int a1, float f25, float f24)
{
    struct {
        float m1[16];
        float im1[16];
        float v80[4];
        float m2[16];
        float im2[16];
        float v110[4];
        int two;
    } L __attribute__((aligned(16)));
    char *lay;
    float f20;
    float nz;
    float z;
    char *cl;
    char *p;
    char *m;
    float h;
    int n;

    lay = GetLayoutClass();
    L.two = 2;
    z = 0.0f;
    nz = -z;
    f20 = ((PU *)(lay + 0x90))->f;
    m = (char *)L.m1;
    iosTransMatrixF(L.m1, ((PU *)(lay + 0x158))->p + 0x240, f20 * nz, f20 * z, 2.0f * f20);
    iosMulRotMatrixYInt16(L.m1, L.m1, 0);
    iosMulRotMatrixXInt16(L.m1, L.m1, 0);
    matInverse(L.im1, (float *)m);
    L.v80[1] = f20 * -6.0f;
    L.v80[0] = f20 * 20.25f * f20 * 0.25f;
    h = ((PU *)(lay + 0x90))->f;
    m = (char *)L.m2;
    iosTransMatrixF(L.m2, ((PU *)(lay + 0x158))->p + 0x280, h * nz, h * -0.6f, h * 1.8f);
    iosMulRotMatrixYInt16(L.m2, L.m2, 0);
    iosMulRotMatrixXInt16(L.m2, L.m2, 0xE38);
    matInverse(L.im2, (float *)m);
    L.v110[1] = h * -6.0f;
    L.v110[0] = h * 31.36f * h * 0.25f;
    cl = ((PU *)(lay + 0x178))->p;
    n = *(short *)(cl + 4);
    p = *(char **)cl;
    if (n > 0) {
        int i = n;
        do {
            getClothDynamics(p, lay, f25, f24, a1, (**(short **)p != 0) ? 0 : (void *)func_0005E108, &L);
            p += 0x90;
        } while (--i != 0);
    }
}

static inline void collide(float *p, char *col, float *tmp)
{
    mulMat4(tmp, p, col + 0x40);
    if (*(float *)(col + 0x84) < tmp[2] && tmp[2] < 0.0f) {
        float d;

        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xy vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(tmp) : "$2");
        if (d < *(float *)(col + 0x80)) {
            float s = *(float *)(col + 0x80) / d;

            __asm__("sqrt.s %0, %1" : "=f"(s) : "f"(s));
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "mfc1 $8, %1\n"
                                 "qmtc2.ni $8, vf6\n"
                                 "vmulx.xy vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(tmp), "f"(s) : "$8", "memory");
            mulMat4(p, tmp, col);
        }
    }
}

/* Cloth constraint pass for the Guard A cloth: pulls each point toward the previous one, pushes it out of the
   collision volumes, then pulls it back again. */
static void func_0005E848(ClothObj *cloth, int unused, char *world)
{
    ClothDesc *desc = cloth->desc;
    char *row = cloth->rowTab;
    register int r __asm__("$11") = desc->rows;
    float *params = desc->params;
    int cols = desc->cols;
    float f3 = params[1];
    float f4 = params[2];
    int c, k;
    float d1[4] __attribute__((aligned(16)));
    float d2[4] __attribute__((aligned(16)));

    while (r-- != 0) {
        register float *prev __asm__("$9") = *(float **)(row + 0x10);

        c = cols - 1;
        while (c-- != 0) {
            float *p = prev + 4;
            char *col;

            {
                float q;

                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni $2, $vi22\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(q) : "r"(p), "r"(prev), "r"(d1) : "$2", "memory");
                if (q < f4) {
                    float s = f3 * q;

                    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                         "lqc2 vf5, 0x0(%2)\n"
                                         "mfc1 $8, %3\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p), "r"(prev), "r"(d1), "f"(s) : "$8", "memory");
                }
            }
            k = *(int *)(world + 0x120);
            col = world;
            while (k-- != 0) {
                collide(p, col, d2);
                col += 0x90;
            }
            {
                float q;

                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf8, vf5, vf6\n"
                                     "vmul.xyz vf7, vf8, vf8\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "vrsqrt Q, vf0w, vf7x\n"
                                     "sqc2 vf8, 0x0(%3)\n"
                                     "vwaitq\n"
                                     "cfc2.ni $2, $vi22\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(q) : "r"(p), "r"(prev), "r"(d2) : "$2", "memory");
                if (q < f4) {
                    float s = f3 * q;

                    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                                         "lqc2 vf5, 0x0(%2)\n"
                                         "mfc1 $8, %3\n"
                                         "qmtc2.ni $8, vf6\n"
                                         "vmulx.xyz vf5, vf5, vf6x\n"
                                         "vadd.xyz vf7, vf7, vf5\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p), "r"(prev), "r"(d2), "f"(s) : "$8", "memory");
                }
            }
            prev = p;
        }
        row += 0x18;
    }
}

/* Runs the Guard A cloth: when the layout has a geometry object, builds two collision frames (and inverses) from its
   bones at 0x300 and 0x280, scaled by its size, then steps every cloth strip with getClothDynamics. The geometry
   layout and strip pointer are pinned to $s1, as in the Original. */
void nico_execGuardACloth(int unused, int a1, float f24, float f23)
{
    struct {
        float m1[16];
        float im1[16];
        float v80[4];
        float m2[16];
        float im2[16];
        float v110[4];
        int two;
    } L __attribute__((aligned(16)));
    char *lay;
    register char *g __asm__("$17");
    float f20;
    float f21;
    char *cl;
    char *m;
    float h;
    register char *p __asm__("$17");
    int n;

    lay = GetLayoutClass();
    L.two = -1;
    if (*(int *)(lay + 0x124) != 0) {
        int geo = GetGeometryPointerObject(lay + 0xC0);
        if (geo != 0) {
            g = GetLayoutClass(geo);
            L.two = 2;
            f20 = ((PU *)(g + 0x90))->f;
            m = (char *)L.m1;
            {
                float y = f20 * 0.088f;
                iosTransMatrixF(L.m1, ((PU *)(g + 0x158))->p + 0x300, f20 * 0.149999997f, y, f20 * 0.036f);
            }
            iosMulRotMatrixYInt16(L.m1, L.m1, 0x4000);
            iosMulRotMatrixXInt16(L.m1, L.m1, 0);
            matInverse(L.im1, (float *)m);
            L.v80[1] = f20 * -0.29999998211860657f;
            L.v80[0] = f20 * 0.089999995f * f20 * 0.25f;
            h = ((PU *)(g + 0x90))->f;
            m = (char *)L.m2;
            f21 = h * 0.25f;
            iosTransMatrixF(L.m2, ((PU *)(g + 0x158))->p + 0x280, f21, h * 0.12f, h * -0.17999999225139618f);
            iosMulRotMatrixYInt16(L.m2, L.m2, 0x4000);
            iosMulRotMatrixXInt16(L.m2, L.m2, 0);
            matInverse(L.im2, (float *)m);
            L.v110[1] = h * -0.5f;
            L.v110[0] = f21 * h * 0.25f;
        }
    }
    if (L.two >= 0) {
        cl = ((PU *)(lay + 0x178))->p;
        n = *(short *)(cl + 4);
        p = *(char **)cl;
        if (n > 0) {
            int i = n;
            do {
                getClothDynamics(p, lay, f24, f23, a1, (void *)func_0005E848, &L);
                p += 0x90;
            } while (--i != 0);
        }
    }
}

void nico_setHorseBridleType(void *obj, int type)
{
    char *layout;
    const unsigned char *t;
    char *cls;
    char *w;
    int n;
    int i;

    layout = GetLayoutClass(obj);
    i = type * 4;
    t = &RO_0017D4F0[0][0] + i;
    cls = *(char **)(layout + 0x178);
    n = *(short *)(cls + 4);
    w = *(char **)cls;
    for (i = 0; i < n; i++) {
        SetClothSingleFixedChainLeafFixNodeOffset(w, *t++);
        w += 0x90;
        SetClothWorkDispFlag(cls, i, RO_0017D500[i]);
    }
}

void nico_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs)
{
    GeometryPointer pointer[2];
    Vec4 p;
    GeometryPointer *first, *second;
    ClothChainList *list;
    ClothChain *chain;
    int i, count;

    p.q = pos->q;
    p.v.x = pos->v.x - ofs;
    SetGeometryPointerNodePosState(&pointer[0], target, node, IdentityQuaternion, &p);
    p.v.x = pos->v.x + ofs;
    SetGeometryPointerNodePosState(&pointer[1], target, node, IdentityQuaternion, &p);
    first = &pointer[0];
    second = &pointer[1];
    list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    count = list->count;
    chain = list->chains;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : second);
    ParentLayoutObj(obj, &pointer[0]);
}

void nico_setHorseBridleTerminalParentPointIndep(void *obj, void *target, int node0, void *pos0, int node1,
                                                 void *pos1)
{
    GeometryPointer pointer[2];
    GeometryPointer *first, *second;
    ClothChainList *list;
    ClothChain *chain;
    int i, count;

    SetGeometryPointerNodePosState(&pointer[0], target, node0, IdentityQuaternion, pos0);
    SetGeometryPointerNodePosState(&pointer[1], target, node1, IdentityQuaternion, pos1);
    first = &pointer[0];
    second = &pointer[1];
    list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    count = list->count;
    chain = list->chains;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : second);
    ParentLayoutObj(obj, &pointer[0]);
}

/* Horse bridle cloth step: builds the bridle matrix (translate 0.23 up the bone at layout+0x158, rotate -0x800
   about X), inverts it with one VU0 block, then steps every cloth strip with getClothDynamics and func_0005D2E0,
   alternating side sign per strip. The matrices and params share one stack block, passed as the last argument. */
void nico_execHorseBriddle(int arg0, int arg1, float f0, float f1)
{
    struct {
        float mat[16];
        float inv[16];
        float params[4];
    } w __attribute__((aligned(16)));
    char *lay = GetLayoutClass();
    ClothList *list;
    char *cloth;
    int i;
    int n;

    iosTransMatrixF(w.mat, (void *)(*(int *)(lay + 0x158) + 0x40), 0.0f, 0.23f, 0.0f);
    iosMulRotMatrixXInt16(w.mat, w.mat, -0x800);
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%1)\n"
                         "sqc2 vf25, 0x10(%1)\n"
                         "sqc2 vf26, 0x20(%1)\n"
                         "sqc2 vf29, 0x30(%1)\n"
                         : : "r"(w.mat), "r"(w.inv) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    list = *(ClothList **)(lay + 0x178);
    cloth = (char *)list->unk0;
    n = list->count;
    for (i = 0; i < n; ) {
        if (!(i & 1)) {
            w.params[0] = -0.01f;
            *(int *)&w.params[2] = -1;
            w.params[1] = -0.6f;
        } else {
            w.params[0] = 0.01f;
            *(int *)&w.params[2] = 1;
            w.params[1] = -0.6f;
        }
        i++;
        getClothDynamics(cloth, lay, f0, f1, arg1, (void *)func_0005D2E0, &w);
        cloth += 0x90;
    }
}

void nico_initHorseBriddle(void *obj)
{
    nico_resetHorseBridleTerminalParentPoint(obj);
}
