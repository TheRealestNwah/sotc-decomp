#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef void DynamicsFunc(void *, Vec4 *, float, Vec4 *, float, float, int, float, int);

/* What to run when a character changes to this kind of root dynamics, per previous kind. */
typedef struct {
    unsigned int from;
    void (*start)(void *, char *, Vec4 *);
    int unk8;
    int unkC;
} DynamicsStart;

typedef void LinkFunc(void *, void *);

extern char *DldSysUndefSymbol;
extern unsigned int *MotRootDyn_FREEFALL;
extern unsigned int *MotRootDyn_FREEFALL_FORCESTOP;
extern unsigned int *MotRootDyn_DIRECTPLAY;
extern unsigned int *MotRootDyn_XZ;
extern unsigned int *MotRootDyn_XZFIT;
extern unsigned int *MotRootDyn_FALL_WITH_MOTION;
extern unsigned int *MotRootDyn_SWIM;
extern unsigned int *MotRootDyn_EDGEPOINT;
extern unsigned int *MotRootDyn_PARENTPOINTXZFIT;
extern unsigned int *MotRootDyn_EDGEXZ;
extern unsigned int *MotRootDyn_CHAINHANG;
extern unsigned int *MotRootDyn_CHARNODE_PARENT;
extern unsigned int *MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB;
extern unsigned int *MotRootDyn_NOROOTDYNAMICS_VEL;
extern unsigned int *MotRootDyn_NOROOTDYNAMICS_POS_FREE;
extern unsigned int *MotRootDyn_PENDULUM;
extern s128 ZeroVector;
extern s128 YUnitVector;

extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern int CheckLegalCollisionGP(void *);
extern void *GetGeometryPointerObject(void *);
extern void ResetCharacterClassWaterStatus(char *);
extern void UnlinkSecureParentInfo(void *);
extern void LinkSecureParentInfoByDBPos(void *, void *, void *);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern int DeleteTwoWayLink(void *);
extern int FlushCollisionWork(void *);
extern void StabilizeToYRotQuaternion(void *);
extern void ForceUnparentLayoutObj(void *);
extern char *IsParentCharOrLwsOrient(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void GetLayoutClassWindGeometry(void *, void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern DynamicsFunc xz, xzfit, edgepoint, parentpointxzfit, edgexz, pendulum, swim;
static void func_000586C0(char *c, float dt, float inverseDt);
static void func_0005D0B0(void *, Vec4 *, float, Vec4 *, float, float, int, float, int, int);
static DynamicsFunc charnodeparent, norootdynamics;
static void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
static void charrootdyn_getInterpPoint(void *, void *, void *, float);

static inline void zero(void *v) { __asm__ __volatile__("sq $0, 0(%0)" : : "r"(v) : "memory"); }

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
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

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZW(void *t, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(t), "r"(a), "r"(b)
                         : "memory");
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

static inline void mulXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void zeroPoint(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void rotateAndMove(void *out, void *v, void *pos, void *q)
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

static inline void quatDirY(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline float length(void *v)
{
    float result;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(result)
                         : "r"(v)
                         : "$2");
    return result;
}

static inline float lengthSquared(void *v)
{
    float result;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(result)
                         : "r"(v)
                         : "$2");
    return result;
}

static inline void resetSlide(char *c)
{
    FIELD(c, char, 0x10A1) = 0;
    FIELD(c, char, 0xC96) = 0;
    zero(c + 0xAB0);
    FIELD(c, char, 0xC95) = 0;
    zero(c + 0x9D0);
}

static inline void resetVelocity(char *c)
{
    zero(c + 0x30);
    *FIELD(c, s128 *, 0x19C) = FIELD(c, s128, 0x30);
    FIELD(FIELD(c, char *, 0x19C), s128, 0x10) = FIELD(c, s128, 0x30);
    FIELD(FIELD(c, char *, 0x19C), unsigned char, 0x8E) = FIELD(c, unsigned char, 0x124);
    FIELD(FIELD(c, char *, 0x19C), s128, 0x30) = ZeroVector;
    FIELD(FIELD(c, char *, 0x19C), int, 0x88) = 0;
}

static inline void resetGeoDynamics(char *c)
{
    FIELD(c, int, 0xA20) = 0;
    resetSlide(c);
    resetVelocity(c);
}

/* Runs the start function of the new kind for the kind it changes from. */
static inline void startDynamics(void *object, unsigned int *kind, void *from, Vec4 *velocity)
{
    DynamicsStart *start = dldEntry(kind);

    if (start != 0) {
        char *c = GetCharacterClass(object);
        void *entry;

        if (FIELD(c, char, 0xA27) != 0) {
            FIELD(c, char, 0xA27) = 0;
            from = 0;
        }
        do {
            entry = dldEntry(&start->from);
            if (entry == 0 || entry == from) {
                if (start->start != 0)
                    start->start(object, c, velocity);
                break;
            }
            start++;
        } while (entry != 0);
    }
}

/* ResetCharacterClassDynamicsElement, inlined. */
static inline void resetElement(char *p)
{
    *(char *)(p + 0x531) = 0;
    *(char *)(p + 0x10C0) = 0;
    *(char *)(p + 0x35D) = 0;
    *(char *)(p + 0x35C) = 0;
    *(char *)(p + 0x35E) = 0;
    *(char *)(p + 0x35F) = 0;
    *(int *)(p + 0xFC0) = 0;
    *(char *)(p + 0x530) = 0;
    *(char *)(p + 0x535) = 0;
    *(char *)(p + 0x10A4) = 0;
    *(char *)(p + 0x10A3) = 0;
    *(char *)(p + 0x10A1) = 0;
    *(char *)(p + 0x10A6) = 0;
    ResetCharacterClassWaterStatus(p);
    UnlinkSecureParentInfo(p + 0xF70);
    if (*(int *)(p + 0xF3C) != 0) {
        *(int *)(p + 0xF3C) = 0;
        DeleteTwoWayLink(p + 0xF30);
    }
    if (*(int *)(p + 0xE70) != 0) {
        *(int *)(p + 0xE70) = 0;
        DeleteTwoWayLink(p + 0xF60);
    }
    UnlinkSecureParentInfo(p + 0xDA0);
    *(int *)(p + 0xFD0) = 0;
    *(int *)(p + 0x610) = 0;
    *(int *)(p + 0x670) = 0;
    *(long *)(p + 0x690) = 0;
    *(int *)(p + 0x6B4) = 0;
    *(int *)(p + 0xEE8) = 0;
    *(int *)(p + 0x6B8) = 0;
    *(int *)(p + 0x6C0) = 0;
    *(s128 *)(p + 0x6A0) = YUnitVector;
    *(char *)(p + 0xA24) = 1;
    *(char *)(p + 0x10A7) = 0;
    *(char *)(p + 0xA95) = 0;
    *(char *)(p + 0xA94) = 0;
    if (*(int *)(p + 0xFF0) != 0) {
        *(int *)(p + 0xFF0) = 0;
        DeleteTwoWayLink(p + 0x1010);
    }
    *(int *)(p + 0xFF4) = 0;
}

static inline void advance(char *layout, float dt)
{
    Vec4 step;

    scaleXYZ(&step, layout + 0x30, dt);
    addXYZ(FIELD(layout, void *, 0x134), FIELD(layout, void *, 0x138), &step);
}

static inline void interpolate(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f)
        out->q = a->q;
    else
        lerp4(out, a, b, t);
    out->f[3] = 1.0f;
}

/* directplay, inlined. */
static inline void playDirectly(void *object, Vec4 *move, float t, float inverseDt)
{
    char *c = GetCharacterClass(object);
    void *rotation = FIELD(c, void *, 0x13C);
    void *turn = c + 0x60;
    Vec4 *position = FIELD(c, Vec4 *, 0x134);
    void *offset = c + 0x70;
    Vec4 *last = FIELD(c, Vec4 *, 0x138);
    Vec4 *velocity;
    Vec4 to;
    Vec4 scaled;
    Vec4 delta;

    ForceUnparentLayoutObj(object);
    zeroPoint(rotation);
    zeroPoint(turn);
    zero(offset);
    mulXYZ(&scaled, move, c + 0xA0);
    if (FIELD(c, int, 0x1070) == 1)
        addXYZ(&to, c + 0x1080, &scaled);
    else
        addXYZ(&to, c, &scaled);
    addXYZ(&to, &to, offset);
    interpolate(position, &to, position, t);
    velocity = (Vec4 *)(c + 0x30);
    subXYZW(&delta, position, last);
    scaleXYZ(velocity, &delta, inverseDt);
    *(int *)&velocity->f[3] = 0;
    last->q = position->q;
    charrootdyn_getRegularColFinderPosition(c + 0x4C0, c, rotation, position);
    if (FIELD(c, char *, 0x19C) != 0)
        FIELD(FIELD(c, char *, 0x19C), char, 0x8C) = 1;
}

static inline void slowDown(char *c, float dt)
{
    if (FIELD(c, float, 0x34) > 0.0f)
        FIELD(c, float, 0x34) += dt * (FIELD(c, float, 0x34) < 0.0f ? 20.0f : -20.0f);
}

static inline void transformBack(void *out, void *move, void *position, void *rotation)
{
    Vec4 back;

    scaleXYZ(&back, move, -1.0f);
    rotateAndMove(out, &back, position, rotation);
}

static inline void relink(void *parent, void *group, void *pos)
{
    UnlinkSecureParentInfo(parent);
    LinkSecureParentInfoByDBPos(parent, group, pos);
}

/* charrootdyn_memoryposition, inlined. */
static inline void memoryPosition(void *object, void *rotation, void *position, void *move, float t)
{
    char *c = GetCharacterClass(object);
    char **definition = (char **)(c + 0x1C0);
    Vec4 global;

    charrootdyn_getInterpPoint(c + 0x700, move, c + 0x700, t);
    if ((FIELD(*definition, unsigned int, 0x68) >> 25) & 1) {
        if (FIELD(c, int, 0x106C) == 0 && t >= 1.0f) {
            transformBack(&global, move, position, rotation);
            if (FIELD(c, int, 0x124) != 0 && (unsigned int)(FIELD(c, int, 0xF0) - 2) < 2u) {
                relink(c + 0x1020, c + 0xC0, &global);
            } else {
                SetGeometryPointerGlobalState(c + 0x1020, rotation, &global);
                FIELD(c, int, 0x106C) = 1;
            }
        }
    } else {
        UnlinkSecureParentInfo(c + 0x1020);
    }
}

/* Puts the character in the group of the object that it stands on. */
static inline void joinParentGroup(void *object, char *orient)
{
    void *gp = orient + 0xC0;
    void *parent = GetGeometryPointerObject(gp);

    if (parent != object) {
        char *c = GetCharacterClass(parent);
        char *layout = GetLayoutClass(parent);

        if (layout != 0 && FIELD(layout, void *, 0x18C) != 0)
            FIELD(layout, LinkFunc *, 0x18C)(object, gp);
        if (c != 0) {
            isysAddGroupWithLinkParam(object, c + 0x10E4, 0, 0);
        } else if (layout != 0) {
            gp = layout + 0xC0;
            if (gp != 0) {
                void *below = GetGeometryPointerObject(gp);

                if (below != 0) {
                    c = GetCharacterClass(below);
                    if (c != 0)
                        isysAddGroupWithLinkParam(object, c + 0x10E4, 0, 0);
                }
            }
        }
    }
}

/* Records the wind's and the speed's strengths along the ground. */
static inline void measureWind(char *c)
{
    Vec4 up;
    Vec4 alongWind;
    Vec4 alongSpeed;

    quatDirY(&up, FIELD(c, void *, 0x13C));
    GetPlaneFittingVector(&alongWind, &up, FIELD(c, char *, 0x19C) + 0x60);
    FIELD(c, float, 0x514) = length(&alongWind);
    GetPlaneFittingVector(&alongSpeed, &up, FIELD(c, char *, 0x19C) + 0x70);
    FIELD(c, float, 0x518) = lengthSquared(&alongSpeed);
}

/* Moves a character's root for the frame, by the kind of dynamics of its motion. */
void GetCharaRootDynamics(void *object, unsigned int *kind, int collide, int wind, Vec4 *move,
                          Vec4 *last, float speed, float t, float dt, float inverseDt)
{
    char *c = GetCharacterClass(object);
    Vec4 velocity;
    float unused;
    int unparent = 0;
    void *rotation = FIELD(c, void *, 0x13C);
    Vec4 *position = FIELD(c, Vec4 *, 0x134);

    velocity.q = move->q;
    if ((FIELD(c, unsigned int *, 0x438) == MotRootDyn_FREEFALL ||
         FIELD(c, unsigned int *, 0x438) == MotRootDyn_FREEFALL_FORCESTOP) &&
        FIELD(c, char, 0x529) != 0 && kind != FIELD(c, unsigned int *, 0x438)) {
        quatMul(rotation, c + 0x4B0, rotation);
        normalize4(rotation, rotation);
    }
    if (FIELD(c, unsigned int *, 0x438) == MotRootDyn_DIRECTPLAY)
        resetGeoDynamics(c);
    else
        func_000586C0(c, dt, inverseDt);
    if (FIELD(c, int, 0x124) != 0 && CheckLegalCollisionGP(c + 0xC0)) {
        char *layout = GetLayoutClass(GetGeometryPointerObject(c + 0xC0));

        if (FIELD(layout, float, 0x90) < 0.01f || FIELD(layout, float, 0x94) < 0.01f ||
            FIELD(layout, float, 0x9C) < 0.01f) {
            resetGeoDynamics(c);
            unparent = 1;
        }
    }
    startDynamics(object, kind, FIELD(c, void *, 0x438), &velocity);
    position->f[3] = 1.0f;
    resetElement(c);
    FlushCollisionWork(object);
    if (kind != MotRootDyn_XZ && kind != MotRootDyn_FREEFALL &&
        kind != MotRootDyn_FREEFALL_FORCESTOP && kind != MotRootDyn_FALL_WITH_MOTION &&
        kind != MotRootDyn_SWIM && kind != MotRootDyn_XZFIT)
        resetSlide(c);
    unused = t * 0.0f; /* Dead, but it keeps gcc from merging the two tests for XZ. */
    if (kind == MotRootDyn_XZ) {
        velocity.f[1] = velocity.f[1] > 0.01f ? velocity.f[1] : 0.01f;
        xz(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_XZFIT) {
        velocity.f[1] = velocity.f[1] > 0.01f ? velocity.f[1] : 0.01f;
        xzfit(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
        func_0005D0B0(object, &velocity, t, last, dt, inverseDt, collide, speed, wind, 0);
        FIELD(c, char, 0x10A7) = 1;
    } else if (kind == MotRootDyn_FALL_WITH_MOTION) {
        func_0005D0B0(object, &velocity, t, last, dt, inverseDt, collide, speed, wind, 1);
        FIELD(c, char, 0x10A7) = 1;
    } else if (kind == MotRootDyn_EDGEPOINT) {
        edgepoint(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_PARENTPOINTXZFIT) {
        parentpointxzfit(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_EDGEXZ) {
        edgexz(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_CHAINHANG) {
        pendulum(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_CHARNODE_PARENT) {
        /* Marks $2 as free here, for the branch type of the test above. */
        __asm__("" : : : "$2");
        charnodeparent(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB) {
        char *layout = GetLayoutClass(object);

        StabilizeToYRotQuaternion(FIELD(layout, void *, 0x13C));
        advance(layout, dt);
        norootdynamics(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_VEL) {
        advance(GetLayoutClass(object), dt);
        norootdynamics(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_NOROOTDYNAMICS_POS_FREE) {
        norootdynamics(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_DIRECTPLAY) {
        playDirectly(object, &velocity, t, inverseDt);
    } else if (kind == MotRootDyn_PENDULUM) {
        pendulum(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    } else if (kind == MotRootDyn_SWIM) {
        swim(object, &velocity, t, last, dt, inverseDt, collide, speed, wind);
    }
    if (kind == MotRootDyn_FREEFALL_FORCESTOP)
        slowDown(c, dt);
    position->f[3] = 1.0f;
    if (unparent) {
        FIELD(c, char, 0x531) = 1;
        ForceUnparentLayoutObj(object);
    }
    if (FIELD(c, int, 0x106C) != 0 && FIELD(c, int, 0x124) != 0) {
        void *gp = c + 0x1020;

        if (GetGeometryPointerObject(gp) != GetGeometryPointerObject(c + 0xC0))
            UnlinkSecureParentInfo(gp);
    }
    memoryPosition(object, rotation, position, move, t);
    FIELD(c, char, 0xC95) = 0;
    normalize4(rotation, rotation);
    FIELD(c, float, 0x51C) = FIELD(c, float, 0x10B4) - position->f[1];
    if (FIELD(c, char, 0x35D) != 0 || FIELD(c, char, 0x361) != 0)
        FIELD(c, float, 0x520) = FIELD(c, float, 0x51C);
    if ((unsigned int)(FIELD(c, unsigned short, 0x370) - 2) < 2u) {
        char *orient = IsParentCharOrLwsOrient(object);

        if (orient != 0)
            joinParentGroup(object, orient);
    }
    GetLayoutClassWindGeometry(c, FIELD(c, void *, 0x19C));
    measureWind(c);
}
