#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

typedef struct {
    Vec4 position;
    Vec4 previous;
    Vec4 plane;
    Vec4 normal;
    Vec4 entry;
    char pad50[0x30];
    int highest;
    int pad84[3];
} SlideResult;

typedef struct {
    signed char passWater;
    signed char passSoft;
    signed char unk2;
    signed char unk3;
    signed char hit;
} SlideOptions;

extern char *GetCharacterClass(void *);
extern void ForceUnparentLayoutObj(void *);
extern void charrootdyn_getRegularColFinderPosition(void *, char *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, void *, float);
extern void charrootdyn_acceptMotionRootOffset(void *, char *, float);
extern int charrootdyn_HslidecollisionCB(void *, void *, void *, void *, float, float, void *,
                                         void *, void *, void *, void *);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int charrootdyn_slideExceptionJudgeCB();
extern int func_000649C8();
extern int func_00064A88();
extern int func_00064AB8();
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, void *);
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern int GetCollisionDBLastPointOnCurrentPlane(void *, void *, void *);
extern void *GetCollisionDBPlane(void *);
extern void *GetGeometryPointerCollisionDB(void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern float GetDistanceSquare(void *, void *);
extern void charrootdyn_setLandingStatus(void *, void *, float);
extern int GetCharaVCollisionStatus(char *);
extern void charrootdyn_getChainStatus(void *);
extern void *memset(void *, int, unsigned int);

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion)
                         : "memory");
}

/* rotatePoint with the final store apart, as the first use needs. */
static inline void rotateBy(void *out, void *point, void *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         :
                         : "r"(quaternion)
                         : "memory");
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)" : : "r"(out) : "memory");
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

static inline void scaleXYZW(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(v), "r"(s)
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

static inline float squareLength3(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(v)
                         : "$2");
    return r;
}

static inline void normalize3(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void zero(void *v) { __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(v) : "memory"); }

static inline int *judgeArgument(int *out, char *motion, int flag)
{
    out[0] = ((FIELD(motion, unsigned int, 0x68) >> 11) & 1) ? flag : 0;
    out[1] = (FIELD(motion, unsigned int, 0x68) >> 15) & 1;
    return out;
}

static inline int clip(Hit *hit, Vec4 *from, Vec4 *to, void *finder, void *callback, void *argument)
{
    if (callback != 0)
        return ClipCollisionFinderCallBack(hit, from, to, finder, callback, argument);
    return ClipCollisionFinder(hit, from, to, finder);
}

/* Finds the ground below or ahead, unless the character would be under its plane. */
static inline int findLanding(Hit *hit, Vec4 *start, Vec4 *center, Vec4 *velocity, void *finder,
                              void *callback, void *argument, float height)
{
    Vec4 ahead;
    Vec4 below;
    Vec4 direction;
    int found;

    normalize3(&direction, velocity);
    scaleXYZ(&direction, &direction, height);
    addXYZ(&ahead, start, &direction);
    below.q = start->q;
    below.f[1] -= height;
    found = clip(hit, start, &below, finder, callback, argument);
    if (found == 0) {
        if (callback != 0)
            found = ClipCollisionFinderCallBack(hit, start, &ahead, finder, callback, argument);
        else
            found = ClipCollisionFinder(hit, start, &ahead, finder);
    }
    if (found) {
        Vec4 last;
        Vec4 landed;
        Vec4 moved;
        void *entry = GetGeometryPointerCollisionDB(hit);

        subXYZ(&moved, &hit->pos, start);
        addXYZ(&landed, center, &moved);
        GetCollisionDBLastPointOnCurrentPlane(&last, entry, &landed);
        return -0.001f <= GetPointDistanceFromPlane(GetCollisionDBPlane(entry), &last);
    }
    return 0;
}

static inline int getWaterStatus(char *c, Vec4 *out, void *group, void *finder, Vec4 *point,
                                 float height)
{
    Vec4 adjusted;
    Hit water;
    Hit obstacle;
    Vec4 finish;
    Hit obstacle2;
    Vec4 finish2;
    int ok;
    float below;

    adjusted.q = point->q;
    adjusted.f[1] += height;
    if (CheckUnderVariableXZSurface(&water, point, &adjusted, group)) {
        finish.q = point->q;
        finish.f[1] += height;
        if (ClipCollisionFinderCallBack(&obstacle, point, &finish, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0) &&
            obstacle.pos.f[1] > water.pos.f[1]) {
            ok = 0;
        } else {
            ok = 1;
            out->q = water.pos.q;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        finish2.q = out->q;
        finish2.f[1] += height + height;
        if (ClipCollisionFinderCallBack(&obstacle2, out, &finish2, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0)) {
            register float y __asm__("$f0") = out->f[1];

            below = y - obstacle2.pos.f[1];
        } else {
            below = -height * 2.0f;
        }
        *(float *)(c + 0x10C4) = below;
        __asm__ __volatile__("" : : : "memory");
        *(char *)(c + 0x362) = 1;
        *(float *)(c + 0x10C8) = out->f[1];
        *(float *)(c + 0x10CC) = out->f[1] - (point->f[1] + height);
    }
    return *(char *)(c + 0x362);
}

/* Root update while falling. With useMotion the motion's movement drives the root, otherwise
 * gravity does. Slides along walls, then checks landing, being under water and the water surface.
 */
static void func_0005D0B0(void *object, void *unused, void *movement, int unused2, int wind,
                          int useMotion, float unused3, float dt, float inverseDt)
{
    char *c = GetCharacterClass(object);
    Vec4 last;
    Vec4 motionStep;
    Vec4 step;
    Hit hit;
    SlideResult result;
    Vec4 offset;
    Vec4 rootOffset;
    Vec4 from;
    Vec4 to;
    SlideOptions options;
    SlideOptions work;
    Vec4 start;
    int argument[2];
    Vec4 *position = FIELD(c, Vec4 *, 0x134);
    Vec4 *velocity = (Vec4 *)(c + 0x30);
    void *group = FIELD(c, char *, 0xE38) + FIELD(c, short, 0x370) * 4;
    void *rotation = FIELD(c, void *, 0x13C);
    char **animation = (char **)(c + 0x1C0);
    char *motion = *animation;
    void *finder = c + 0xE20;
    void *finderPosition = c + 0x4C0;
    Vec4 *previous = FIELD(c, Vec4 *, 0x138);
    float finderRadius = FIELD(c, float, 0xE34);
    float radius;
    float height;
    int collided;
    unsigned int flags;
    int any;
    int low;
    int bit6;
    int bit11;

    last.q = previous->q;
    ForceUnparentLayoutObj(object);
    if (useMotion) {
        rotateBy(&motionStep, movement, c + 0xB40);
        scaleXYZW(&motionStep, dt);
        addXYZ(position, position, &motionStep);
        subXYZW(&step, position, previous);
        scaleXYZ(velocity, &step, inverseDt);
        *(int *)&velocity->f[3] = 0;
    } else {
        float gravity = FIELD(motion, float, 0x80) * -14.699999f;
        float time;
        float rate;

        velocity->f[1] += gravity * dt;
        time = motion != 0 ? FIELD(c, float, 0x3E8) + FIELD(motion, float, 0x7C)
                           : FIELD(c, float, 0x3E8) + 0.0f;
        rate = time < dt ? 0.0f : 1.0f - dt / time;
        velocity->f[0] *= rate;
        velocity->f[2] *= rate;
        scaleXYZ(&step, velocity, dt);
        step.f[1] += gravity * 0.5f * dt * dt;
        addXYZ(position, previous, &step);
    }
    if (wind) {
        Vec4 *drift;
        float weight;
        float power = FIELD(c, float, 0x3F0);

        if (FIELD(c, signed char, 0xC95) != 0) {
            scaleXYZ(&step, FIELD(c, char *, 0x19C) + 0x60,
                     dt * power * FIELD(*animation, float, 0x38));
            if (FIELD(c, int, 0x124) != 0)
                GetPlaneFittingVector(&step, GetGeometryPointerSurfacePlane(c + 0xC0), &step);
            FIELD(c, signed char, 0xC95) = 0;
        } else {
            zero(&step);
        }
        drift = (Vec4 *)(c + 0x9D0);
        weight = dt + dt;
        weight = 1.0f <= weight ? 1.0f : weight;
        lerp4(drift, &step, drift, weight);
        addXYZ(FIELD(c, void *, 0x134), FIELD(c, void *, 0x134), drift);
        squareLength3(drift);
    }
    charrootdyn_getRegularColFinderPosition(finderPosition, c, rotation, position);
    charrootdyn_getCollisionDB(finder, group, object, finderPosition, c + 0x4D0, motion,
                               finderRadius);
    rotatePoint(&offset, c + 0xE00, rotation);
    charrootdyn_acceptMotionRootOffset(&rootOffset, c, dt);
    radius = FIELD(c, float, 0xE0C);
    addXYZ(&from, previous, &offset);
    addXYZ(&to, position, &offset);
    if (((FIELD(FIELD(c, char *, 0x1140), unsigned int, 0x9C) >> 1) & 1) != 0 &&
        (flags = FIELD(motion, unsigned int, 0x68), bit6 = flags >> 6, low = (flags >> 9) | bit6,
         bit11 = flags >> 11, any = ((flags >> 8) | bit11 | low) & 1,
         ((flags >> 15) & 1) == 0 || any)) {
        memset(&work, 0, sizeof(work));
        work.passWater = (FIELD(motion, unsigned int, 0x68) >> 11) & 1;
        work.passSoft = (FIELD(motion, unsigned int, 0x68) >> 15) & 1;
        options = work;
        collided =
            charrootdyn_HslidecollisionCB(&result, &from, &to, &rootOffset, radius, 0.01f, finder,
                                          func_000649C8, func_00064A88, &options, func_00064AB8);
    } else {
        collided = charrootdyn_HslidecollisionCB(&result, &from, &to, &rootOffset, radius, 0.01f,
                                                 finder, 0, 0, 0, 0);
    }
    subXYZ(previous, &result.previous, &offset);
    subXYZ(position, &result.position, &offset);
    if (collided) {
        charrootdyn_setkeepcolhitstatus(c, &result.plane, position, &result.normal, &result.entry,
                                        FIELD(c, float, 0x3E4));
        GetCollisionDBLastPointOnCurrentPlane(&from, &result.plane, &last);
        if (GetDistanceSquare(&from, position) < 0.001f) {
            FIELD(c, char, 0x535) = 1;
            if (velocity->f[1] < -10.0f) {
                subXYZW(&to, position, &last);
                scaleXYZ(velocity, &to, inverseDt);
                *(int *)&velocity->f[3] = 0;
            }
        }
        charrootdyn_getRegularColFinderPosition(finderPosition, c, rotation, position);
    }
    height = FIELD(c, float, 0x3DC);
    {
        to.q = last.q;
        start.q = position->q;
        to.f[1] += offset.f[1];
        start.f[1] += offset.f[1];
        if (findLanding(
                &hit, &start, &to, velocity, finder, charrootdyn_slideExceptionJudgeCB,
                judgeArgument(argument, motion,
                              (FIELD(FIELD(c, char *, 0x1140), unsigned int, 0x9C) >> 1) & 1),
                height)) {
            charrootdyn_setLandingStatus(object, &hit, inverseDt);
        } else if (collided && result.normal.f[1] > 0.1f && squareLength3(velocity) > 25.0f) {
            scaleXYZ(velocity, velocity, 0.9f);
        }
    }
    {
        Vec4 adjusted;
        Hit surface;

        adjusted.q = position->q;
        adjusted.f[1] -= height;
        if (CheckUnderVariableXZSurface(&surface, position, &adjusted, group))
            FIELD(c, char, 0x361) = 1;
        getWaterStatus(c, &surface.pos, FIELD(c, char *, 0xE38) + FIELD(c, short, 0x370) * 4,
                       finder, position, -height);
    }
    GetCharaVCollisionStatus(c);
    charrootdyn_getChainStatus(object);
    if (FIELD(c, float, 0x10B4) < position->f[1])
        FIELD(c, s128, 0x10B0) = position->q;
}
