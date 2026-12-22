typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    int f0;
    int status;
} ScriptDef;
typedef struct {
    char pad0[0x190];
    float delta;
} GlobalView;

extern GlobalView gcGlobalVar;
extern int ControlMode_GEX_RE_FALL;
extern int ControlMode_GEX_RE_FALL_DEATH;
extern int ControlMode_GEX_RE_CUT_TAIL;
extern int ControlMode_GEX_RE_FALL_CUT_TAIL;
extern ScriptDef *ScriptCtrlDef_SCRDash;
extern ScriptDef *ScriptCtrlDef_SCRGoF;
extern ScriptDef *ScriptCtrlDef_SCRBack;
extern ScriptDef *ScriptCtrlDef_SCRStop;
extern ScriptDef *ScriptCtrlDef_SCRStopL;
extern ScriptDef *ScriptCtrlDef_SCRStopR;
extern ScriptDef *ScriptCtrlDef_SCRReFall;
extern ScriptDef *ScriptCtrlDef_SCRAccel;
extern ScriptDef *ScriptCtrlDef_SCRJump;
extern ScriptDef *ScriptCtrlDef_SCRDeath;
extern ScriptDef *ScriptCtrlDef_SCRDeathFall;
extern ScriptDef *ScriptCtrlDef_SCRShock;
extern ScriptDef *ScriptCtrlDef_SCRTailDamage;
extern ScriptDef *ScriptCtrlDef_SCRTailFallDamage;
extern int isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern int GetGeometryPointerObject(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern int AI_CheckNormZero(void *);
extern void *memset(void *, int, unsigned int);
extern void SCRSetRootScaleRatio(int, float);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(int, float);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void func_000B0160(char *, void *, int, float);
extern void func_000B0350(char *);
extern void func_000B0A90(char *);
extern void func_000B0D08(char *);
extern void func_000B0E28(char *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatConj(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(q), "r"(out) : "memory");
}

static inline void normalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float vdot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

/* Stands still or looks around: steps away from a target that is close and aware, otherwise picks a random idle. */
static inline void idle(char *s)
{
    int me = isysGetThisSubThread();
    float r = iosGetRandom();

    if ((F(s, 0x13C) >= 2.0f && F(s, 0x90) < 2.0f) || (F(s, 0x13C) >= 3.0f && F(s, 0x90) < 3.0f)) {
        if (F(s, 0x9C) >= 0.0f)
            I(s, 0x1A0) = 0x2A;
        else
            I(s, 0x1A0) = 0x29;
        I(s, 0x19C) = 5;
    } else if (r < 0.002f) {
        I(s, 0x1A0) = 0x2C;
        I(s, 0x19C) = 6;
    } else if (r < 0.004f) {
        I(s, 0x1A0) = 0x2D;
        I(s, 0x19C) = 7;
    } else if (r < 0.006f) {
        I(s, 0x1A0) = 0x2A;
        I(s, 0x19C) = 5;
    } else {
        I(s, 0x1A0) = 0x2B;
        I(s, 0x19C) = 5;
    }
}

static inline void turnToTarget(char *s)
{
    int me = isysGetThisSubThread();
    Vec4 v;
    void *q = s + 0x180;

    rotateTo(&v, s + 0xD0, q);
    if (v.f[0] >= 0.0f) {
        I(s, 0x19C) = 6;
        I(s, 0x1A0) = 0x2C;
    } else {
        I(s, 0x19C) = 7;
        I(s, 0x1A0) = 0x2D;
    }
}

static inline int isFalling(int me)
{
    int mode = I(GetCharacterClass(me), 0x750);
    int falling = 1;

    if (mode == ControlMode_GEX_RE_FALL)
        goto done;
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_FALL_DEATH;

        if (mode == ref)
            goto done;
    }
    {
        register int ref __asm__("$2") = ControlMode_GEX_RE_CUT_TAIL;

        if (mode == ref)
            goto done;
    }
    falling = mode == ControlMode_GEX_RE_FALL_CUT_TAIL;
done:
    return falling;
}

/* 1 when the ground under the animal is steeper than 45 degrees. */
static inline int onSteepGround(int me)
{
    char *layout = GetLayoutClass(me);
    Vec4 n;

    memset(&n, 0, 0x10);
    n.f[1] = 1.0f;
    if (I(layout, 0x124))
        n.q = GetCollisionDBPlane(layout + 0xC0)->q;
    if (n.f[1] <= 0.70710665f)
        return 1;
    return 0;
}

static inline void moveUp(int me, float speed)
{
    F(P(GetLayoutClass(me), 0x134), 4) += gcGlobalVar.delta * speed;
}

static inline void goHome(char *s)
{
    Vec4 v;
    float ratio;

    I(s, 0x1A0) = 0x29;
    v.q = *(s128 *)(s + 0xC0);
    v.f[1] = 0.0f;
    if (AI_CheckNormZero(&v)) {
        normalize(&v);
        {
            register float one __asm__("$f1") = 1.0f;

            ratio = (v.f[2] + one) * 0.5f;
        }
    } else
        ratio = 0.0f;
    func_000B0160(s, s + 0xD0, 12, ratio);
}

/* Walks towards the target point, stopping when it is right behind. "live" keeps $a0 in use across the test, which
 * makes the branch a likely one as in the Original. */
static inline void approach(char *s)
{
    Vec4 d;
    Vec4 local;
    Vec4 inv;
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float ratio;
    float limit;
    register int live __asm__("$4");

    vsub3(&d, s + 0x110, P(layout, 0x134));
    quatConj(&inv, P(layout, 0x13C));
    rotateTo(&local, &d, &inv);
    I(s, 0x1A0) = 0x29;
    local.f[1] = 0.0f;
    if (AI_CheckNormZero(&local)) {
        normalize(&local);
        __asm__("" : "=r"(live));
        limit = -0.9f;
        if (local.f[2] < limit) {
            __asm__("" : : "r"(live));
            ratio = 0.0f;
        } else
            ratio = 1.0f;
    } else
        ratio = 0.0f;
    func_000B0160(s, &d, 12, ratio);
}

/* Runs one frame of the animal's action (0x194): chooses its movement (0x1A0) and starts the matching script. */
static void func_000B1378(char *s)
{
    int me = isysGetThisSubThread();

    switch (I(s, 0x194)) {
    case 4:
        func_000B0350(s);
        break;
    case 2:
        func_000B0A90(s);
        break;
    case 1:
        idle(s);
        F(s, 0x204) = 0.0f;
        break;
    case 14:
        if (I(s, 0x190) != I(s, 0x194)) {
            if (vdot(s + 0xD0, s + 0x160) >= 0.0f) {
                I(s, 0x19C) = 9;
                I(s, 0x1A0) = 0x29;
            } else {
                I(s, 0x19C) = 8;
                I(s, 0x1A0) = 0x2A;
            }
        }
        F(s, 0x204) = 0.0f;
        break;
    case 15:
        {
            turnToTarget(s);
        }
        F(s, 0x204) = 0.0f;
        break;
    case 26:
        F(s, 0x204) = 0.0f;
        break;
    case 16:
        func_000B0D08(s);
        break;
    case 20:
        {
            goHome(s);
        }
        break;
    case 17:
        {
            approach(s);
        }
        break;
    case 18:
    case 19:
        func_000B0E28(s);
        break;
    case 21:
        I(s, 0x1A0) = 0x2A;
        F(s, 0x204) = 0.0f;
        break;
    case 22:
        if (I(s, 0x19C) == 6)
            I(s, 0x1A0) = 0x2C;
        else
            I(s, 0x1A0) = 0x2D;
        break;
    case 10: {
        int th = isysGetThisSubThread();

        if (GetGeometryPointerObject(GetLayoutClass(I(s, 0x44)) + 0xC0) == th)
            F(s, 0x128) = 0.0f;
        F(s, 0x204) = 0.0f;
        break;
    }
    case 11:
        I(s, 0x1A0) = 0x34;
        break;
    case 23:
        if (isFalling(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x36;
        F(s, 0x204) = 0.0f;
        F(s, 0x1C4) = 0.0f;
        break;
    case 24:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x30;
        else
            I(s, 0x1A0) = 0x37;
        }
        F(s, 0x204) = 0.0f;
        F(s, 0x1C4) = 0.0f;
        break;
    case 25:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x30;
        else
            I(s, 0x1A0) = 0x28;
        }
        F(s, 0x204) = 0.0f;
        break;
    case 28:
        {
        if (onSteepGround(isysGetThisSubThread()))
            I(s, 0x1A0) = 0x33;
        }
        F(s, 0x204) = 0.0f;
        break;
    case 30:
        break;
    case 29: {
        int th = isysGetThisSubThread();

        if (F(s, 0x128) > 3.0f)
            moveUp(th, -0.1f);
        I(s, 0x1A0) = 0x27;
        break;
    }
    }
    SCRSetRootScaleRatio(me, F(s, 0x1A8));
    SCRSetCharaMotionPlaySpeedRatioDirect(me, F(s, 0x200));
    switch (I(s, 0x1A0)) {
    case 0x28:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDash->status);
        break;
    case 0x29:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoF->status);
        break;
    case 0x2A:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRBack->status);
        break;
    case 0x2B:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStop->status);
        break;
    case 0x2C:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStopL->status);
        break;
    case 0x2D:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStopR->status);
        break;
    case 0x30:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRReFall->status);
        break;
    case 0x31:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRAccel->status);
        break;
    case 0x34:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRJump->status);
        break;
    case 0x32:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDeath->status);
        break;
    case 0x33:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRDeathFall->status);
        break;
    case 0x35:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRShock->status);
        break;
    case 0x36:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRTailDamage->status);
        break;
    case 0x37:
        CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRTailFallDamage->status);
        break;
    case 0x27:
    case 0x2E:
    case 0x2F:
        break;
    }
}
