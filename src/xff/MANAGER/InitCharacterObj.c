typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

typedef struct {
    long w[34];
} EdgeInfo;

typedef struct {
    long w[12];
} ParentInfo;

typedef struct {
    long w[4];
} InterpInfo;

/* An extra part of a character: how much work memory it needs, and its constructor. */
typedef struct {
    int (*size)(char *);
    void (*init)(unsigned char *, char *, void *);
} ExtraPart;

typedef struct {
    char pad0[0x10FC];
    ExtraPart *part[4];
    void *work[4];
    int x111C[5];
} Extras;

typedef struct {
    int b0 : 1;
} Bit0;

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))
#define I(o) FIELD(c, int, o)
#define F(o) FIELD(c, float, o)
#define B(o) FIELD(c, char, o)
#define P(o) FIELD(c, char *, o)
#define Q(o) FIELD(c, s128, o)
#define H(o) FIELD(c, short, o)
#define L(o) FIELD(c, long, o)

extern DldSym *DldSysUndefSymbol;
extern Vec4 ZeroPoint, ZeroVector, All1Vector, XUnitVector, YUnitVector, ZUnitVector,
    IdentityQuaternion;
extern void *MotRootDyn_DIRECTPLAY;
extern EdgeInfo D_001365F0;
extern ParentInfo D_00136700;
extern InterpInfo D_00136760;

extern void *iosMallocAlign(void *, int, int);
extern int CharacterClassMalloc(void *, char *, int, int);
extern void GetInitialInverseMatrix(void *, void *);
extern void InitGazeAddChannelDef(void *, void *);
extern void _isysCreateSubMsgQueue(void *, void *, int, int);
extern int InitCollisionFinderWithRelyNumber(void *, void *, int, int);
extern void iosJumpRecoverPoint(const char *);
extern int InitCollisionEdgeLinkDB(void *, int);
extern void InitTwoWayLink(void *, void *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float iosGetTableCos(short);
extern void InitScriptControlButtonCallBack(void *);
extern void resetExpressionLocalHeightDiff(char *);
extern void InitDamageClass(void *);
extern int GetMotionResourceOriginalFrames(void *);
extern float iosFloatModulo(float, float);
extern void InitAnimationClassWithFrame(void *, void *, float);
extern void InitAnimationClass(void *, void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void isysInitGroup(void *);
extern int InitLayoutObj(void *, void *);
extern void SetLayoutObjCollisionEnableFlag(void *, int);
extern char *GetLayoutClass(void *);
extern void charrootdyn_getRegularColFinderPosition(void *, char *, void *, void *);
extern void iosCopyMatrix(void *, void *);
extern void UpdateLayoutClassGeometry(char *);
extern void UpdateLayoutClassPastGeometry(char *);
extern void InitViewIntervalClip(char *);
extern void InitMotionBoolInfo(void *);
extern void OptimizeMotionOrient(void *);
extern void InitJudgeVolumeClass(void *, void *, void *);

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

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->data + ((*h >> 18) & 0xFFF) * t->type[3] : 0;
}

static inline int dldCount(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->count : 0;
}

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%1)\n"
                         "lqc2 vf15, 16(%1)\n"
                         "lqc2 vf16, 32(%1)\n"
                         "lqc2 vf17, 48(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void rotate(void *d, void *q, void *v)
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
                         : "r"(d), "r"(q), "r"(v));
}

static inline void mulXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void unitQuat(void *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(q) : "memory");
}

static inline void zeroVec(void *v)
{
    __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(v) : "memory");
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

static inline unsigned char copyRootQuaternion(char *character)
{
    return character[0x1BC] & 1;
}

static inline void updateGeometry(char *character)
{
    UpdateLayoutClassGeometry(character);
    if (character[0x1BC] & 8) {
        int i;
        for (i = 0; i < *(short *)(character + 0x1B4); ++i) {
            VU_MUL_MATRIX((void *)(i * 64 + *(int *)(character + 0x160)),
                          (void *)(i * 64 + *(int *)(character + 0x15C)),
                          (void *)(i * 64 + *(int *)(character + 0x2D8)));
        }
    }
    if (copyRootQuaternion(character))
        *(s128 *)(character + 0x450) = **(s128 **)(character + 0x154);
}

static inline void initGazeAdd(void *ptn, char *c, char *init)
{
    unsigned int *ref = (unsigned int *)(init + 0x134);
    int size = dldCount(ref);

    if (size) {
        char *gaze;
        int n;

        P(0x334) = iosMallocAlign(ptn, size * 16, 4);
        gaze = P(0x334);
        n = dldCount(ref);
        if (n) {
            char *res = dldElem(ref);

            while (n--) {
                InitGazeAddChannelDef(gaze, res);
                gaze += 0x10;
                res += 0x14;
            }
        }
    }
}

static inline void clearParent(char *p)
{
    FIELD(p, int, 0x4C) = 0;
}

/* The frame a character starts its first motion at. */
static inline float startFrame(char *motion, int time)
{
    float frame;

    if (motion == 0 || time == 0)
        return 0.0f;
    frame = time * FIELD(motion, int, 0x5C) * 3 * (1.0f / 30.0f);
    return iosFloatModulo(frame, GetMotionResourceOriginalFrames(motion + 0x50));
}

static inline void initFinder(unsigned char *obj, float radius, int n, int rely)
{
    char *c = characterClass(obj);

    F(0xE34) = radius;
    I(0xE3C) = n;
    if (!InitCollisionFinderWithRelyNumber(c + 0xE20, *(void **)obj, rely ? (n ? n * 4 : 0) : n,
                                           rely ? n * 2 : -1))
        iosJumpRecoverPoint("char: InitCharacterObj: "
                            "CollisionFinder\275\351\264\374\262\275\244\307\244\255\244\272\n");
}

static inline void resetInterpRootOfs(char *c)
{
    char *motion = P(0x358);

    Q(0x6D0) = ZeroPoint.q;
    if (motion)
        F(0x6D4) = FIELD(motion, float, 0x14);
}

static inline void resetMotInterp(char *c)
{
    I(0x720) = 0;
    F(0x724) = 1.0f;
    I(0x728) = 0;
    I(0x72C) = 0;
    F(0x73C) = 1.0f;
    F(0x740) = FIELD(P(0x1140), float, 0x138);
    F(0x744) = 1.0f;
}

static inline void copyFront(void *d, char *c)
{
    *(s128 *)d = *FIELD(c, s128 *, 0x138);
}

static inline int isDirect(void **root)
{
    return *root == MotRootDyn_DIRECTPLAY;
}

static inline void clearFinder(char *f)
{
    f[0] = 0;
}

static inline void copyVec(s128 *d, s128 *a)
{
    *d = *a;
}

static inline void setParentPlaneJudge(unsigned char *obj, int func)
{
    char *c = characterClass(obj);

    I(0xC30) = func;
}

static inline void setColSphereOverride(unsigned char *obj, int func, int arg)
{
    char *c = characterClass(obj);

    I(0x584) = func;
    I(0x580) = arg;
}

static inline void setXZFitJudge(unsigned char *obj, int func, int flag)
{
    char *c = characterClass(obj);

    I(0xA8C) = func;
    B(0xA90) = flag;
}

static inline void setControlCallBack(unsigned char *obj, int func)
{
    char *c = characterClass(obj);

    I(0x9C8) = func;
}

static inline void setControlBypass(unsigned char *obj, int func)
{
    char *c = characterClass(obj);

    I(0x9CC) = func;
}

static inline void resetWaterStatus(char *c)
{
    B(0x361) = 0;
    B(0x362) = 0;
    I(0x10C8) = 0;
    I(0x10C4) = 0;
    I(0x10CC) = 0;
}

static inline void resetFallDown(char *c)
{
    B(0x35D) = 0;
    B(0x35C) = 0;
    B(0x10A7) = 0;
    I(0x51C) = 0;
    Q(0x10B0) = *(s128 *)P(0x134);
}

static inline void resetDemo(unsigned char *obj)
{
    char *c = characterClass(obj);

    if (c) {
        I(0x1070) = 0;
        resetInterpRootOfs(c);
    }
}

static inline void resetIKNodeInterp(char *c)
{
    int i;
    int n;

    if (P(0x358) == 0)
        return;
    n = FIELD(P(0x358), int, 4);
    for (i = 0; i < n; i++) {
        ((int *)I(0x320))[i] = 0;
        ((int *)I(0x324))[i] = 0;
    }
}

static inline void resetIKInfo(char *c)
{
    if (P(0x358) != 0) {
        int n = FIELD(P(0x358), int, 0x20);
        char *ik = P(0x31C);

        while (n--) {
            FIELD(ik, char, 0xC4) = 0;
            FIELD(ik, int, 0xB0) = 0;
            FIELD(ik, float, 0xB8) = 1.0f;
            FIELD(ik, int, 0xB4) = 0;
            FIELD(ik, char, 0xC5) = 0;
            FIELD(ik, float, 0xBC) = 100.0f;
            FIELD(ik, int, 0xC0) = 0;
            ik += 0xD0;
        }
    }
}

static inline void resetOptionNodes(char *c)
{
    if (P(0x358) != 0) {
        int n = FIELD(P(0x358), int, 0x20);
        int i;

        for (i = 0; i < n; i++) {
            unitQuat((Vec4 *)P(0x2E4) + i);
            ((Vec4 *)P(0x34C))[i].q = ZeroPoint.q;
        }
    }
}

static inline void resetOptionNodeQuats(unsigned char *obj)
{
    char *c = characterClass(obj);
    int n = FIELD(P(0x358), int, 0x20);
    int i;

    for (i = 0; i < n; i++) {
        char *ik = P(0x31C) + i * 0xD0;

        FIELD(ik, s128, 0x40) = Q(0x460);
        FIELD(ik, s128, 0xA0) = IdentityQuaternion.q;
    }
}

static inline void resetSwing(char *c)
{
    char *p = P(0x32C);
    int n = FIELD(P(0x358), int, 0x20);
    int i;

    if (p) {
        for (i = 0; i < n; i++) {
            FIELD(p, s128, 0) = ZeroPoint.q;
            FIELD(p, s128, 0x10) = ZeroVector.q;
            FIELD(p, s128, 0x20) = ZeroVector.q;
            FIELD(p, s128, 0x30) = ZeroPoint.q;
            FIELD(p, float, 0x40) = -1.0f;
        }
    }
    for (i = 0; i < n; i++)
        P(0x330)[i] = -1;
}

static inline void flipOptionNodes(char *c)
{
    B(0x1130) = (FIELD(c, unsigned char, 0x1130) + 1) & 1;
    if (B(0x1130)) {
        I(0x34C) = I(0x2F8);
        I(0x350) = I(0x2F4);
    } else {
        I(0x34C) = I(0x2F4);
        I(0x350) = I(0x2F8);
    }
}

static inline void initMotionBools(char *c)
{
    char *setup = P(0x358);

    if (setup) {
        int n = FIELD(setup, int, 0x20);
        int i;

        for (i = 0; i < n; i++)
            InitMotionBoolInfo(P(0x2FC) + i * 3);
    }
}

static inline void initShiftEntries(int *p, void *ptn, int n)
{
    int i;

    p[0] = n;
    if (n) {
        int *e;
        int m;

        p[1] = (int)iosMallocAlign(ptn, n * 16, 4);
        e = (int *)p[1];
        m = p[0];
        for (i = 0; i < m; i++, e += 4) {
            e[0] = 0;
            e[1] = 0;
            e[2] = 0;
            e[3] = 0;
        }
    } else {
        p[1] = 0;
    }
}

static inline int optionCount(char *def)
{
    int n = -1;

    if (FIELD(def, char *, 0x84))
        n = FIELD(FIELD(FIELD(def, char *, 0x84), char *, 0x20), int, 0x20);
    return n;
}

#define DEF(type, o) FIELD(def, type, o)
#define INIT(type, o) FIELD(init, type, o)

/* Sets up a character from its definition: allocates its work memory, fills in every field from the
 * definition and its initial settings, starts its parts, animations and links, and places it in the
 * world. Returns 0 when an allocation fails. */
int InitCharacterObj(unsigned char *obj, char *def)
{
    int hasModel = DEF(char *, 0x84) != 0;
    void *ptn = *(void **)obj;
    int nodes =
        DEF(char *, 0x84) ? FIELD(FIELD(DEF(char *, 0x84), char *, 0x20), int, 4) : DEF(int, 4);
    int optionNodes = optionCount(def);
    char *c = characterClass(obj);
    Vec4 *pos = DEF(Vec4 *, 0x2C) ? DEF(Vec4 *, 0x2C) : &ZeroPoint;
    Vec4 *scale = DEF(Vec4 *, 0x34) ? DEF(Vec4 *, 0x34) : &All1Vector;
    char *init = DEF(char *, 0x118);
    int i;

    P(0x334) = 0;
    P(0x1140) = init;
    if (DEF(char *, 0x84)) {
        if (CharacterClassMalloc(ptn, c, nodes, optionNodes) == 0)
            goto fail;
        P(0x354) = DEF(char *, 0x84);
        P(0x358) = FIELD(P(0x354), char *, 0x20);
        if ((P(0x300) = iosMallocAlign(ptn, nodes * 2, 2)) == 0)
            goto fail;
        GetInitialInverseMatrix(P(0x2D8), P(0x358));
        initGazeAdd(ptn, c, init);
    }
    I(0x34C) = I(0x2F8);
    B(0x1130) = 1;
    I(0x350) = I(0x2F4);
    for (i = 0; i < 4; i++) {
        unsigned int *ref = (unsigned int *)(DEF(char *, 0x118) + 0x13C + i * 4);
        ExtraPart *part = dldElem(ref);

        ((Extras *)c)->part[i] = part;
        if (part) {
            int (*size)(char *) = part->size;
            void (*start)(unsigned char *, char *, void *) = part->init;
            void *work = size ? iosMallocAlign(ptn, size(def), 0x10) : 0;

            ((Extras *)c)->work[i] = work;
            if (start)
                start(obj, def, work);
        } else {
            ((Extras *)c)->work[i] = 0;
        }
    }
    {
        int n = 4;
        int *p = (int *)(c + 0x5B0);

        while (n--)
            *p++ = 0;
    }
    B(0x533) = 0;
    if (hasModel)
        _isysCreateSubMsgQueue(c + 0x10D0, iosMallocAlign(ptn, 0x300, 4), 0x60, 8);
    initFinder(obj, DEF(float, 0xA0) * scale->f[2], DEF(int, 0x94),
               ((Bit0 *)(DEF(char *, 0x118) + 0x50))->b0);
    I(0xE40) = INIT(int, 0x50) & 2 ? InitCollisionEdgeLinkDB(*(void **)obj, DEF(int, 0x94)) : 0;
    B(0xC40) = 0;
    I(0x430) = 0;
    I(0x434) = 0;
    resetInterpRootOfs(c);
    Q(0x700) = ZeroPoint.q;
    Q(0x6E0) = ZeroPoint.q;
    Q(0x6F0) = ZeroVector.q;
    I(0x514) = 0;
    I(0x518) = 0;
    F(0x730) = DEF(float, 0xBC);
    InitTwoWayLink(c + 0xD04, 0);
    InitTwoWayLink(c + 0xD10, obj);
    B(0xD90) = 0;
    I(0xD00) = 0;
    B(0xD91) = 0;
    resetMotInterp(c);
    B(0x360) = 0;
    B(0xC40) = 0;
    B(0xC4C) = 0;
    I(0xC50) = 0;
    B(0xC96) = 0;
    B(0x10A4) = 0;
    B(0x10A3) = 0;
    B(0x10A1) = 0;
    B(0x10A2) = 0;
    B(0x10A6) = 0;
    B(0xA28) = 0;
    F(0x570) = 1.0f;
    B(0xA25) = 0;
    F(0x574) = 1.0f;
    B(0xA24) = 1;
    setParentPlaneJudge(obj, 0);
    SetCharacterObjDemoCutFinishFlag(obj, 0);
    setColSphereOverride(obj, 0, 0);
    B(0xAA0) = 0;
    clearFinder(c + 0xB10);
    B(0xB11) = 0;
    B(0xB20) = 0;
    I(0xB0C) = 0;
    InitTwoWayLink(c + 0xB00, c + 0xB0C);
    B(0x539) = 1;
    B(0x10A5) = dldCount((unsigned int *)(init + 0x10)) != 0;
    B(0xC94) = 0;
    F(0x524) = 1.0f;
    I(0xC54) = 0;
    I(0xC90) = 0;
    B(0x52A) = 0;
    I(0x578) = 0;
    B(0x52F) = 1;
    B(0x52B) = 1;
    B(0x52C) = 1;
    B(0x532) = INIT(unsigned int, 0x38) >> 1 & 1 ? 1 : 0;
    B(0x535) = 0;
    B(0x537) = 0;
    B(0x538) = 0;
    B(0x53B) = 0;
    B(0x53A) = 0;
    B(0x53C) = 0;
    B(0x536) = 1;
    I(0xE38) = DEF(int, 0x90);
    I(0x378) = DEF(int, 0x8C);
    H(0x370) = DEF(unsigned short, 0x80);
    H(0x372) = INIT(unsigned short, 0xA);
    if (P(0x2D8)) {
        Vec4 up;
        Vec4 front;

        transform(&up, P(0x2D8) + I(0x378) * 64, &YUnitVector);
        transform(&front, P(0x2D8) + I(0x378) * 64, &ZUnitVector);
        GetDifferencialQuaternionWithNoRegularize(c + 0x380, &ZUnitVector, &front, &YUnitVector);
    } else {
        unitQuat(c + 0x380);
    }
    {
        Vec v = {INIT(float, 0x68), INIT(float, 0x6C), INIT(float, 0x70), 1.0f};

        Q(0x3C0) = *(s128 *)&v;
    }
    I(0x41C) = dldCount((unsigned int *)(init + 0x134));
    I(0x420) = dldCount((unsigned int *)(init + 0x130));
    I(0x3FC) = DEF(int, 0x98);
    F(0x3D0) = DEF(float, 0xA8) * scale->f[1];
    F(0x3D4) = DEF(float, 0xB8);
    F(0x3D8) = DEF(float, 0xAC) * scale->f[1];
    F(0x374) = DEF(float, 0x9C);
    F(0x3E8) = DEF(float, 0xC0);
    F(0x3EC) = DEF(float, 0xC4);
    F(0x3F0) = DEF(float, 0xC8);
    F(0x3DC) = hasModel
                   ? (DEF(float, 0xB0) < 0.0f ? FIELD(P(0x358), float, 0x14) : DEF(float, 0xB0))
                   : DEF(float, 0xB0);
    F(0x3E0) = DEF(float, 0xB4);
    F(0x400) = DEF(float, 0xCC) * 0.0174532925f;
    F(0x404) = DEF(float, 0xD0);
    P(0x408) = dldElem(DEF(unsigned int *, 0xD8));
    I(0x414) = DEF(int, 0xE8);
    F(0x40C) = DEF(float, 0xDC);
    I(0x418) = DEF(int, 0xD4);
    F(0x410) = DEF(float, 0xE0);
    F(0x3E4) = DEF(float, 0xA4) * scale->f[1];
    F(0x3B0) = INIT(float, 0x7C);
    F(0x3B4) = INIT(float, 0x80);
    F(0x3B8) = INIT(float, 0x84);
    F(0x3BC) = F(0x3E4);
    F(0x424) = iosGetTableCos((short)(INIT(float, 0xA0) * 32768.0f / 180.0f));
    F(0x428) = iosGetTableCos((short)(INIT(float, 0xA4) * 32768.0f / 180.0f));
    F(0x42C) = iosGetTableCos((short)(INIT(float, 0xA8) * 32768.0f / 180.0f));
    I(0xC00) = 0;
    F(0x6B0) = 1.0f;
    B(0x534) = 1;
    rotate(c + 0xE10, &IdentityQuaternion, c + 0x3B0);
    F(0xE1C) *= 0.1f;
    Q(0xE00) = Q(0xE10);
    Q(0xAB0) = ZeroVector.q;
    if (hasModel)
        mulXYZ(c + 0x390, P(0x358) + 0x10, scale);
    else
        mulXYZ(c + 0x390, pos, scale);
    I(0x3F4) = DEF(int, 0xE4);
    zeroVec(c + 0x9E0);
    zeroVec(c + 0x9F0);
    I(0xA20) = 0;
    B(0xC95) = 0;
    zeroVec(c + 0x9D0);
    I(0x438) = 0;
    B(0x35F) = 1;
    I(0x43C) = 0;
    I(0x440) = 0;
    B(0x529) = 0;
    B(0x531) = 0;
    B(0x10C0) = 0;
    I(0xCC0) = 0;
    setXZFitJudge(obj, 0, 0);
    {
        float *d = (float *)(c + 0xA80);

        d[0] = ZeroPoint.f[0];
        d[1] = ZeroPoint.f[1];
        d[2] = ZeroPoint.f[2];
    }
    unitQuat(c + 0xA10);
    unitQuat(c + 0xA70);
    B(0xA26) = 0;
    B(0xA29) = 0;
    B(0x53D) = 0;
    {
        int j;

        for (j = 0; j < 8; j++)
            ((int *)(c + 0x550))[j] = 0;
    }
    I(0x57C) = DEF(int, 0x10C);
    I(0x106C) = 0;
    InitTwoWayLink(c + 0x1060, c + 0x106C);
    resetWaterStatus(c);
    unitQuat(c + 0xA00);
    Q(0x4B0) = IdentityQuaternion.q;
    Q(0xC80) = ZeroVector.q;
    Q(0x460) = ZeroVector.q;
    Q(0x450) = IdentityQuaternion.q;
    I(0x9C0) = 0;
    InitScriptControlButtonCallBack(c + 0xC98);
    InitScriptControlButtonCallBack(c + 0xCC4);
    setControlCallBack(obj, 0);
    setControlBypass(obj, 0);
    I(0x6B4) = 0;
    I(0x6B8) = 0;
    L(0x690) = 0;
    L(0x698) = 0;
    Q(0x6A0) = YUnitVector.q;
    resetExpressionLocalHeightDiff(c);
    FIELD(c, EdgeInfo, 0xE50) = D_001365F0;
    InitTwoWayLink(c + 0xF30, c + 0xF3C);
    InitTwoWayLink(c + 0xF60, c + 0xE70);
    FIELD(c, ParentInfo, 0xF70) = D_00136700;
    clearParent(c + 0xF70);
    InitTwoWayLink(c + 0xFB0, c + 0xFBC);
    FIELD(c, InterpInfo, 0xFD0) = D_00136760;
    B(0x530) = 0;
    I(0xFF0) = 0;
    I(0xFF4) = 0;
    InitTwoWayLink(c + 0x1010, c + 0xFF0);
    I(0xDF0) = DEF(int, 0x108);
    I(0xDEC) = 0;
    InitTwoWayLink(c + 0xDE0, c + 0xDEC);
    B(0x9C4) = 1;
    I(0x754) = I(0x750) = DEF(int, 0x88);
    B(0x52E) = 1;
    F(0x5E4) = 1.0f;
    FIELD(c, void *, 0x950) = obj;
    FIELD(c, void *, 0x960) = obj;
    B(0x9C5) = 0;
    B(0x52D) = 0;
    B(0x528) = 0;
    B(0x5E2) = 0;
    InitDamageClass(c + 0x200);
    InitAnimationClassWithFrame(c + 0x1C0, DEF(char *, 0x7C),
                                startFrame(DEF(char *, 0x7C), DEF(int, 0xEC)));
    P(0x510) = P(0x1C0) ? dldElem((unsigned int *)(P(0x1C0) + 8)) : 0;
    B(0xA27) = 0;
    CharaCtrlResetCtrlStatus(obj);
    InitAnimationClass(c + 0xD20, 0);
    B(0xD80) = 0;
    F(0x1160) = 1.0f;
    if (I(0x3FC)) {
        int stride = nodes * 16;
        char *p;

        P(0x308) = iosMallocAlign(ptn, I(0x3FC) * 8, 4);
        P(0x304) = P(0x308) + I(0x3FC) * 4;
        p = iosMallocAlign(ptn, (stride + 0x80) * I(0x3FC), 0x10);
        P(0x30C) = p;
        p += I(0x3FC) * 0x80;
        for (i = 0; i < I(0x3FC); i++) {
            InitAnimationClass(P(0x30C) + i * 0x80 + 4, 0);
            FIELD(P(0x30C) + i * 0x80, int, 0x44) = -2;
            ((char **)P(0x304))[i] = p;
            p += stride;
            isysInitGroup(P(0x30C) + i * 0x80);
        }
    }
    if (hasModel)
        DEF(int, 4) = nodes;
    InitLayoutObj(obj, def);
    if (isDirect(&P(0x510)))
        SetLayoutObjCollisionEnableFlag(obj, 0);
    Q(0x4E0) = Q(0x390);
    copyVec(&Q(0x4F0), &ZeroVector.q);
    {
        char *layout = GetLayoutClass(obj);

        charrootdyn_getRegularColFinderPosition(c + 0x4C0, c, FIELD(layout, void *, 0x13C),
                                                FIELD(layout, void *, 0x134));
        Q(0x500) = *FIELD(layout, s128 *, 0x138);
    }
    I(0x1134) = 0;
    I(0x1138) = 0;
    I(0x113C) = 0;
    Q(0x1150) = *FIELD(c, s128 *, 0x134);
    if (DEF(char *, 0x84)) {
        int n;

        F(0x1154) -= FIELD(P(0x358), float, 0x14);
        n = dldCount((unsigned int *)(init + 0x130));
        if (n) {
            Vec4 *p;
            Vec4 v;

            FIELD(c, Vec4 *, 0x338) = iosMallocAlign(ptn, n * 16, 0x10);
            p = FIELD(c, Vec4 *, 0x338);

            v.q = *FIELD(c, s128 *, 0x134);
            v.f[1] = 0.0f;
            while (n--) {
                p->q = v.q;
                p++;
            }
        }
    }
    {
        int j;

        for (j = 1; j < nodes; j++)
            iosCopyMatrix(P(0x158) + j * 64, P(0x158));
    }
    updateGeometry(c);
    copyFront(c + 0x500, c);
    UpdateLayoutClassPastGeometry(c);
    Q(0x4D0) = Q(0x4C0);
    updateGeometry(c);
    Q(0x470) = *FIELD(c, s128 *, 0x13C);
    Q(0x480) = *FIELD(c, s128 *, 0x13C);
    Q(0x590) = *FIELD(c, s128 *, 0x13C);
    unitQuat(c + 0x490);
    unitQuat(c + 0x4A0);
    unitQuat(c + 0x710);
    B(0x363) = 0;
    unitQuat(c + 0x5A0);
    resetFallDown(c);
    I(0x520) = 0;
    isysInitGroup(c + 0x10E4);
    isysInitGroup(c + 0xD92);
    isysInitGroup(c + 0xD96);
    resetDemo(obj);
    I(0x10E8) = DEF(int, 0xF4);
    I(0x10EC) = DEF(int, 0xF8);
    I(0x10F0) = DEF(int, 0xFC);
    I(0x10F4) = DEF(int, 0x100);
    I(0x10F8) = DEF(int, 0x104);
    InitViewIntervalClip(c);
    {
        int j;

        for (j = 0; j < 5; j++)
            ((Extras *)c)->x111C[j] = 0;
    }
    {
        char *orients = dldElem((unsigned int *)(init + 0xEC));

        if (orients)
            P(0x2B0) = orients;
        else
            P(0x2B0) = DEF(char *, 0x88);
    }
    I(0x2AC) = DEF(int, 0x110);
    B(0x2B4) = 0;
    I(0x2B8) = 0;
    I(0x2BC) = 0;
    I(0x2C4) = 0;
    I(0x2C0) = 0;
    if (DEF(char *, 0x84)) {
        resetIKNodeInterp(c);
        resetIKInfo(c);
        resetOptionNodes(c);
        resetOptionNodeQuats(obj);
        resetSwing(c);
    }
    flipOptionNodes(c);
    if (DEF(char *, 0x84))
        resetOptionNodes(c);
    initMotionBools(c);
    OptimizeMotionOrient(P(0x10EC));
    OptimizeMotionOrient(P(0x10F0));
    initShiftEntries((int *)(c + 0x2C8), ptn, INIT(int, 0x154));
    InitJudgeVolumeClass(c + 0x2A0, init + 0x158, ptn);
    B(0xCEC) = 0;
    I(0x1170) = 1;
    return 1;
fail:
    return 0;
}
