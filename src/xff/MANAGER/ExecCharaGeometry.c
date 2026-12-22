#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef int SphereFunc(void *, void *, void *, float, void *);

/* A motion that is playing, with the anime tables that run along with it. */
typedef struct {
    char *motion;
    int unk4;
    float frame;
    char padC[0x20];
    float rate;
    int tables;
} Playing;

typedef struct {
    int geometry;
    Playing playing;
    char pad38[0xC];
    int node;
    char pad48[0x38];
} SubGeometry;

extern char *DldSysUndefSymbol;
extern Vec4 ZeroVector;
extern Vec4 IdentityQuaternion;
extern void *MotRootDyn_XZFIT;
extern char *MotRootDyn_ADDITIONAL;
extern char *MotRootDyn_AFTERADD;
extern char *MotRootDyn_AFTERPOSADD;
extern char *MotRootDyn_AFTERPOSADD_NOSKEL;
extern char *MotRootDyn_AFTERPOSADD_NOSKEL_STEMONLY;
extern int GetMotionColSphereInfo(void *, void *, float);
extern void resourceRot(void *, void *, void *, int, void *);
static void SetCharacterObjColSphereOverrideFunc(void *, void *, void *);
static void func_00041260(char *);
static int CalcNodeInterp(void *, char *, void *, float);
static void CalcNodeQuaternionWithIK(void *, char *, void *, int, float, float);
static void func_00041068(char *);
static void func_00041488(char *);
extern void GetCharaRootDynamics(void *, void *, int, int, void *, void *, float, float, float,
                                 float);
extern void CalcRootFitting(void *, char *, void *, float, float);
extern void AddSubGeometry(void *, void *, void *, void *, void *, void *, void *, float, float,
                           float, void *, void *, void *, void *);
extern void AddCharacterClassSubGeometries(void *, void *, void *, char *, void *, float, char *);
extern void AddCharacterClassSubGeometriesOfMatrix(void *, void *, char *, void *, void *, void *,
                                                   char *, float);
extern int GetMotionGazeDirInfo(void *, void *, float);
extern float GetQuaternionAxisRotInfo(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetCharaRootDynamicsAfter(char *, void *, float, float);
extern void GetCharacterClassGazeAddMotions(void *, char *);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern void UpdateLayoutClassGeometry(char *);
extern void UpdateLayoutClassPastGeometry(char *);
extern char *GetLayoutClass(void *);
extern void *GetGeometryPointerObject(void *);
extern void GetLayoutClassWindGeometry(void *, void *);
extern void GetClothDynamics(void *, float, float, int, void *);
extern void ResetClothDynamics(void *);
extern void ExecAnimeTableInfo(void *, void *, float);

/* dst = a * b */
#define VU_MUL_MATRIX(dst, a, b)                           \
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"            \
                         "lqc2 vf15, 0x10(%1)\n"           \
                         "lqc2 vf16, 0x20(%1)\n"           \
                         "lqc2 vf17, 0x30(%1)\n"           \
                         "lqc2 vf24, 0x0(%2)\n"            \
                         "lqc2 vf25, 0x10(%2)\n"           \
                         "lqc2 vf26, 0x20(%2)\n"           \
                         "lqc2 vf27, 0x30(%2)\n"           \
                         "vmulax.xyzw ACC, vf14, vf24x\n"  \
                         "vmadday.xyzw ACC, vf15, vf24y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf24z\n" \
                         "vmaddw.xyzw vf24, vf17, vf24w\n" \
                         "vmulax.xyzw ACC, vf14, vf25x\n"  \
                         "vmadday.xyzw ACC, vf15, vf25y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf25z\n" \
                         "vmaddw.xyzw vf25, vf17, vf25w\n" \
                         "vmulax.xyzw ACC, vf14, vf26x\n"  \
                         "vmadday.xyzw ACC, vf15, vf26y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf26z\n" \
                         "vmaddw.xyzw vf26, vf17, vf26w\n" \
                         "vmulax.xyzw ACC, vf14, vf27x\n"  \
                         "vmadday.xyzw ACC, vf15, vf27y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf27z\n" \
                         "vmaddw.xyzw vf27, vf17, vf27w\n" \
                         "sqc2 vf24, 0x0(%0)\n"            \
                         "sqc2 vf25, 0x10(%0)\n"           \
                         "sqc2 vf26, 0x20(%0)\n"           \
                         "sqc2 vf27, 0x30(%0)\n"           \
                         :                                 \
                         : "r"(dst), "r"(a), "r"(b)        \
                         : "memory")

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;

    return offset != 0 ? *(char **)((char *)reference - offset) : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    char *module = dldModule(reference);

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((*reference >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline char *characterClass(unsigned char *object)
{
    switch (object[8]) {
    case 9:
        return (char *)object + 0x90;
    case 0x16:
        return (char *)object + 0x90;
    default:
        return 0;
    }
}

static inline void zeroVector(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline void scaleXYZ(void *out, void *t, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(t), "r"(s)
                         : "memory");
}

static inline void subXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline void rotateAndMove(void *out, void *q, void *pos, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(pos));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion), "r"(point)
                         : "memory");
}

/* Goes from b to a by t, along the shorter way. */
static inline void mixQuaternions(void *out, void *a, void *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((Vec4 *)b)->q;
    dot.f = dot4(a, &tmp);
    if (dot.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

static inline void blendQuaternion(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f) {
        out->q = a->q;
    } else {
        Vec4 tmp;
        Vec4 *from;
        union {
            float f;
            int i;
        } dot;

        from = &tmp;
        tmp.q = b->q;
        dot.f = dot4(a, &tmp);
        if (dot.i < 0)
            scale4(&tmp, &tmp, -1.0f);
        lerp4(out, a, from, t);
        normalize4(out, out);
    }
}

/* The collision sphere that a wall fitting motion sets itself. */
static inline int getFittingSphere(Vec4 *sphere, void *dynamics, char *motion)
{
    if (dynamics == MotRootDyn_XZFIT) {
        float *fitting = dldEntry((unsigned int *)(motion + 0xC));

        if (fitting != 0 && ((*(unsigned int *)fitting >> 4) & 1)) {
            sphere->f[0] = fitting[1];
            sphere->f[1] = fitting[2];
            sphere->f[2] = fitting[3];
            sphere->f[3] = fitting[4];
            return 1;
        }
    }
    return 0;
}

/* Updates the character's collision sphere: smooths it over time, and lets an override function
 * replace it. none and self are pinned so that they are set before the branches on the calls'
 * results, as in the Original. */
static inline void updateSphere(void *object, char *c, Playing *playing, char *motion,
                                void *resource, void *dynamics, void *position, void *turn,
                                float step)
{
    Vec4 sphere;
    Vec4 *smooth;
    Vec4 *out;

    if (!getFittingSphere(&sphere, dynamics, motion)) {
        int found = GetMotionColSphereInfo(&sphere, resource, playing->frame);
        register void *none __asm__("$4") = 0;

        if (found) {
            resourceRot(none, &sphere, 0, FIELD(motion, int, 0x34), 0);
            scale4(&sphere, &sphere, FIELD(c, float, 0x94));
            subXYZ(&sphere, &sphere, position);
        } else {
            rotatePoint(&sphere, c + 0x3B0, turn);
        }
    }
    smooth = (Vec4 *)(c + 0xE10);
    lerp4(smooth, &sphere, smooth, FIELD(c, float, 0x73C));
    out = &FIELD(c, Vec4, 0xE00);
    if (FIELD(c, SphereFunc *, 0x584) != 0) {
        int kept =
            FIELD(c, SphereFunc *, 0x584)(out, object, smooth, step, FIELD(c, void *, 0x580));
        register void *self __asm__("$4") = object;

        if (kept == 0)
            SetCharacterObjColSphereOverrideFunc(self, 0, 0);
    } else {
        /* Makes gcc form the address again instead of using out. */
        __asm__ __volatile__("" : : "r"(smooth));
        FIELD(c, s128, 0xE00) = smooth->q;
    }
}

static inline unsigned char copyRootQuaternion(char *c) { return c[0x1BC] & 1; }

static inline void updateGeometry(char *c)
{
    UpdateLayoutClassGeometry(c);
    if (c[0x1BC] & 8) {
        int i;

        for (i = 0; i < FIELD(c, short, 0x1B4); ++i) {
            VU_MUL_MATRIX((void *)(i * 64 + FIELD(c, int, 0x160)),
                          (void *)(i * 64 + FIELD(c, int, 0x15C)),
                          (void *)(i * 64 + FIELD(c, int, 0x2D8)));
        }
    }
    if (copyRootQuaternion(c))
        FIELD(c, s128, 0x450) = *FIELD(c, s128 *, 0x154);
}

/* acceptMotionShiftFunc, inlined. */
static inline void acceptMotionShift(void *object)
{
    char *c = characterClass(object);
    int count = FIELD(c, signed char, 0x53D);

    if (count > 0) {
        int n = count;
        void (**func)(void *) = (void (**)(void *))(c + 0x550);

        do {
            if (*func != 0) {
                (*func)(object);
                *func = 0;
            }
            n--;
            func++;
        } while (n != 0);
    }
    FIELD(c, char, 0x53D) = 0;
}

typedef struct {
    char pad0[0xC];
    int (*fn)(void *, void *);
    int x10;
} ClothCB;

/* getClothGeometry, inlined. */
static inline void moveCloth(void *cloth, void *obj, float a, float b)
{
    char *lay = GetLayoutClass(cloth);
    char *chr;
    signed char *flag;
    char *o;
    char *c2;
    ClothCB *cb;
    void *p;
    int n;
    int mode;

    if (*(int *)(lay + 0x180) == 0)
        return;
    chr = characterClass(obj);
    if (*(signed char *)(chr + 0x53C) != 0)
        return;
    if (cloth == obj && *(int *)(lay + 0x124) != 0) {
        o = GetGeometryPointerObject(lay + 0xC0);
        if (o != 0) {
            c2 = characterClass(o);
            if (c2 != 0 && (c2[0x52A] & 0x7F))
                chr[0x52A] = c2[0x52A] & 0x7F;
        }
    }
    flag = (signed char *)(chr + 0x52A);
    if (*flag != 0) {
        __asm__ volatile("sq $0, 0(%0)" : : "r"(lay + 0x30) : "memory");
        GetLayoutClassWindGeometry(lay, &ZeroVector);
        GetClothDynamics(cloth, a, b, 1, 0);
        ResetClothDynamics(cloth);
        n = *flag & 0x7F;
        while (n-- != 0)
            GetClothDynamics(cloth, a, b, 1, 0);
        *flag |= 0x80;
    }
    cb = *(ClothCB **)(lay + 0x178);
    p = (void *)(*(int *)(chr + 0xE38) + *(short *)(chr + 0x370) * 4);
    mode = 2;
    if (cb->x10 == 0) {
        if (cb->fn != 0)
            mode = cb->fn(obj, p) != 0;
        else
            mode = *(signed char *)(chr + 0x362) == 0;
    }
    GetClothDynamics(cloth, a, b, mode, p);
}

/* Runs the anime table entries that a motion has passed. */
static inline void runTables(Playing *playing, void *object)
{
    ExecAnimeTableInfo(&playing->tables, object, playing->frame * playing->rate);
}

static inline void runAllTables(void *object)
{
    char *c = characterClass(object);
    SubGeometry *sub;
    int n;
    int i;

    runTables((Playing *)(c + 0x1C0), object);
    if (FIELD(c, unsigned char, 0xD90) == 2 && FIELD(FIELD(c, char *, 0x750), int, 0xC) >= 0) {
        if (FIELD(c, int, 0xD20) != 0) {
            Playing *playing = (Playing *)(c + 0xD20);

            if (playing != 0)
                runTables(playing, object);
        }
    }
    sub = FIELD(c, SubGeometry *, 0x30C);
    n = FIELD(c, int, 0x3FC);
    for (i = 0; i < n; i++, sub++) {
        if (sub->node >= 0)
            runTables(&sub->playing, object);
    }
}

static inline int hasAdditions(char *c)
{
    return FIELD(c, int, 0x3FC) != 0 && FIELD(c, char, 0x52E) != 0;
}

static inline int movesRoot(char *c, char *motion)
{
    return !((FIELD(motion, unsigned int, 0x68) >> 26) & 1) && FIELD(c, char, 0x53B) == 0;
}

/* Moves the character's nodes to its motion's current frame. */
static inline void moveNodes(void *object, float step, float inverseStep)
{
    int interpolated;
    char *c = characterClass(object);
    Playing *playing = (Playing *)(c + 0x1C0);
    void *skeleton = FIELD(c, void *, 0x358);
    char *motion;
    void *resource;
    char *layout;
    Vec4 *position;
    Vec4 *shift;
    Vec4 *turn;
    int gaze;
    void *dynamics;
    Vec4 *direction;
    Vec4 *smooth;
    int add;
    int root;

    FIELD(c, unsigned char, 0x1130) = (FIELD(c, unsigned char, 0x1130) + 1) & 1;
    if (FIELD(c, unsigned char, 0x1130)) {
        FIELD(c, int, 0x34C) = FIELD(c, int, 0x2F8);
        FIELD(c, int, 0x350) = FIELD(c, int, 0x2F4);
    } else {
        FIELD(c, int, 0x34C) = FIELD(c, int, 0x2F4);
        FIELD(c, int, 0x350) = FIELD(c, int, 0x2F8);
    }
    if (playing->motion == 0)
        return;
    FIELD(c, char *, 0x578) = playing->motion;
    motion = playing->motion;
    resource = motion + 0x50;
    if (resource == 0)
        return;
    add = hasAdditions(c);
    root = movesRoot(c, motion);
    layout = FIELD(c, char *, 0x1140);
    position = &FIELD(c, Vec4, 0x4E0);
    shift = &FIELD(c, Vec4, 0x4F0);
    turn = &FIELD(c, Vec4, 0x490);
    gaze = (FIELD(layout, unsigned int, 0x38) >> 4) & 1;
    dynamics = FIELD(c, void *, 0x510);
    if (root)
        updateSphere(object, c, playing, motion, resource, dynamics, position, turn, step);
    func_00041260(c);
    if (FIELD(c, int, 0x438) != 0) {
        if (root) {
            int collide = 0;

            if ((FIELD(motion, unsigned int, 0x68) >> 19) & 1)
                collide = FIELD(c, int, 0xE3C) != 0;
            GetCharaRootDynamics(
                object, dynamics, collide, (FIELD(motion, unsigned int, 0x68) >> 20) & 1, position,
                shift, FIELD(motion, float, 0x70), FIELD(c, float, 0x724), step, inverseStep);
        }
    } else {
        FIELD(c, float, 0x724) = 1.0f;
    }
    {
        Vec4 back;

        scaleXYZ(&back, position, -1.0f);
        rotateAndMove(c + 0x460, FIELD(c, void *, 0x13C), FIELD(c, void *, 0x134), &back);
    }
    interpolated = CalcNodeInterp(object, motion, position, step);
    CalcRootFitting(object, motion, position, step, inverseStep);
    if (add) {
        Vec4 *identity = &IdentityQuaternion;
        char *additional = MotRootDyn_ADDITIONAL;
        void *quaternions = FIELD(c, void *, 0x2E8);

        if (FIELD(c, unsigned char, 0xD90) == 2 &&
            (FIELD(c, int, 0xD20) != 0 || FIELD(c, float, 0x734) < 1.0f)) {
            AddSubGeometry(0, 0, quaternions, c + 0xD20, FIELD(c, void *, 0x358), c + 0x90,
                           identity, inverseStep, 1.0f, FIELD(c, float, 0x734), c + 0xD60,
                           c + 0xD70, FIELD(c, void *, 0x318), 0);
        }
        AddCharacterClassSubGeometries(0, 0, quaternions, c, identity, inverseStep, additional);
    }
    {
        Vec4 *quaternion = FIELD(c, Vec4 *, 0x2E8);
        int n = FIELD(c, short, 0x1B4);

        while (n-- != 0) {
            normalize4(quaternion, quaternion);
            quaternion++;
        }
    }
    CalcNodeQuaternionWithIK(object, motion, position, interpolated, step, inverseStep);
    func_00041068(c);
    if (add) {
        {
            Vec4 offset;

            AddCharacterClassSubGeometries(c + 0x40, &offset, FIELD(c, void *, 0x2E8), c,
                                           FIELD(c, void *, 0x13C), inverseStep,
                                           MotRootDyn_AFTERADD);
            AddCharacterClassSubGeometries(c + 0x40, &offset, FIELD(c, void *, 0x2E8), c,
                                           FIELD(c, void *, 0x13C), inverseStep,
                                           MotRootDyn_AFTERPOSADD);
        }
    }
    direction = &FIELD(c, Vec4, 0x470);
    direction->q = *FIELD(c, s128 *, 0x13C);
    if ((FIELD(layout, unsigned int, 0x38) >> 3) & 1) {
        Vec4 *blended = &FIELD(c, Vec4, 0x480);
        float ratio = FIELD(c, float, 0x724);

        quatMul(direction, direction, turn);
        blendQuaternion(blended, direction, blended, ratio);
    }
    if (gaze) {
        Vec4 look;

        if (GetMotionGazeDirInfo(&look, resource, playing->frame)) {
            Vec4 axis;

            SetQuaternionByAxisRotateVWithNoRegularize(
                &look,
                (int)(GetQuaternionAxisRotInfo(&axis, &look) * FIELD(c, float, 0x574) * 32768.0f /
                      3.1415927f),
                &axis);
        } else {
            zeroVector(&look);
        }
        quatMul(&look, FIELD(c, void *, 0x13C), &look);
        smooth = &FIELD(c, Vec4, 0x710);
        if (FIELD(c, float, 0x744) < 1.0f) {
            mixQuaternions(smooth, &look, smooth, FIELD(c, float, 0x744));
            normalize4(smooth, smooth);
            normalize4(smooth, smooth);
        } else {
            smooth->q = look.q;
        }
        FIELD(c, s128, 0x590) = smooth->q;
    } else {
        FIELD(c, s128, 0x590) = *FIELD(c, s128 *, 0x13C);
    }
    if (root) {
        GetCharaRootDynamicsAfter(c, dynamics, step, inverseStep);
        FIELD(c, void *, 0x438) = dynamics;
    }
    if (gaze)
        GetCharacterClassGazeAddMotions(FIELD(c, void *, 0x2E8), c);
    GetMotionMatrix(FIELD(c, void *, 0x158), FIELD(c, void *, 0x154), skeleton,
                    FIELD(c, void *, 0x2E8), c + 0x40, c + 0x90);
    if (add) {
        AddCharacterClassSubGeometriesOfMatrix(
            FIELD(c, void *, 0x158), FIELD(c, void *, 0x154), c, skeleton, c + 0x40,
            FIELD(c, void *, 0x2E8), MotRootDyn_AFTERPOSADD_NOSKEL, FIELD(c, float, 0x1160));
        AddCharacterClassSubGeometriesOfMatrix(FIELD(c, void *, 0x158), FIELD(c, void *, 0x154), c,
                                               skeleton, c + 0x40, FIELD(c, void *, 0x2E8),
                                               MotRootDyn_AFTERPOSADD_NOSKEL_STEMONLY,
                                               FIELD(c, float, 0x1160));
    }
    if (interpolated) {
        FIELD(c, int, 0x344) = FIELD(c, int, 0x310);
        FIELD(c, int, 0x348) = FIELD(c, int, 0x314);
        FIELD(c, char, 0x533) = 0;
    } else {
        FIELD(c, int, 0x344) = FIELD(c, int, 0x158);
        FIELD(c, int, 0x348) = FIELD(c, int, 0x154);
        FIELD(c, char, 0x533) = 1;
    }
    updateGeometry(c);
    func_00041488(c);
    if (FIELD(c, char, 0x10A0) != 0) {
        FIELD(c, s128, 0x500) = *FIELD(c, s128 *, 0x138);
        UpdateLayoutClassPastGeometry(c);
        FIELD(c, s128, 0x4D0) = FIELD(c, s128, 0x4C0);
        updateGeometry(c);
        func_00041488(c);
    }
    acceptMotionShift(object);
}

static inline float vecDistSq(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

/* Moves a character's nodes, cloth and anime tables for the frame. */
void ExecCharaGeometry(void *object, void *camera)
{
    char *c = characterClass(object);
    float step = FIELD(c, float, 0xCE0);
    float inverseStep = FIELD(c, float, 0xCE4);
    float range;

    moveNodes(object, step, inverseStep);
    moveCloth(object, object, step, inverseStep);
    range = FIELD(FIELD(c, char *, 0x1140), float, 0x3C);
    if (range >= 0.0f) {
        float limit = range * range;

        if (vecDistSq(camera, FIELD(c, void *, 0x134)) < limit)
            runAllTables(object);
    }
    FIELD(c, char, 0xCEC) = 0;
}
