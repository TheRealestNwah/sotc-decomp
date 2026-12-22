/* Matched (762 words), needs -fno-strict-aliasing (config/ee_cflags.json). Horse control step towards a passage point: turn angle, stop, jump and slow-down decisions. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct { float x, y, z, w; } v;
    s128 q;
} Vec;

typedef struct { int pad; int x4; } ScriptDef;
typedef struct { char pad0[0x190]; float x190; char pad194[0x234 - 0x194]; char x234[1]; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern float RO_00181574;
extern ScriptDef *ScriptCtrlDef_SCRStop, *ScriptCtrlDef_SCRDash, *ScriptCtrlDef_SCRJump, *ScriptCtrlDef_SCRHorseShiftUp;
extern ScriptDef *ScriptCtrlDef_SCRSlowDown, *ScriptCtrlDef_SCRGoR, *ScriptCtrlDef_SCRGoL, *ScriptCtrlDef_SCRFastR, *ScriptCtrlDef_SCRFastL;
extern float adjustCurveAngleForCollision(void *, float, float, float);
extern float iosGetATan2fExact(float, float);
extern float calcTurnTime2(void *, float);
extern int analyzeMotionPropertyFromKey2(void *, int, float *, float *, int);
extern void estimateAttainPos2(void *, Vec *, float);
extern int chkAttainExecOffsetRadius(void *, Vec *, void *, void *, float);
extern int chkAttainExecLayout(void *, void *, void *, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), void *);
extern Vec *GetGeometryPointerSurfacePlane(void *);
extern float calcDownSpeedRatio(float, float, float);
extern int GetMotionResourceFrames(void *);
extern float calcProgRotRatioForMove2(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
static int func_0010A540(char *, int);
static int func_0010A908(char *, int, float, float);
static void func_0010A930(char *, int);
static int func_0010A9D0(void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

static inline float vlen(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline float xzlen(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void normalize3(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(v) : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void vadd(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float dot3(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void matVec(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline void setStatus(char *w, ScriptDef *d)
{
    CharaCtrlSetScriptCtrlStatus(P(w, 8), d->x4);
}

static inline float restTime(char *w)
{
    char *m = P(w, 0x1C);
    float t = F(m, 8);
    float n = GetMotionResourceFrames(P(m, 0) + 0x50);
    float d;

    m = P(w, 0x1C);
    d = I(P(m, 0), 0x5C);
    return (n - t) * F(m, 0x2C) / d;
}

static void func_00109420(Vec *pos, Vec *dir, int fast, int slow, int stop, char *w)
{
    Vec local;
    Vec dv;
    Vec d;
    Vec foot;
    Vec e;
    Vec est;
    struct { char hit[0x40]; Vec at; } col __attribute__((aligned(16)));
    float r0;
    float r1;
    float r2;
    int done = 0;
    char *lay = P(w, 4);
    int run = 0;
    char *c = P(w, 0xCC);
    float dist, ang, time, turn;

    {
        float len, k;
        vsub(&d, pos, w + 0x110);
        d.v.y = 0.0f;
        len = vlen(&d);
        normalize3(&d);
        k = dot3(&d, dir);
        vadd(&e, &d, dir);
        e.v.y = 0.0f;
        normalize3(&e);
        scale3(&foot, &e, -(len * k / dot3(&e, dir)));
    }
    local.q = pos->q;
    vsub(&dv, &local, w + 0x110);
    dv.v.y = 0.0f;
    dist = vlen(&dv);
    normalize3(&dv);
    ang = adjustCurveAngleForCollision(w, iosGetATan2fExact(dv.v.x, dv.v.z), 1.5707963f, 2.0f);
    matVec(c + 0x50, w + 0x60, &local);
    time = dist / F(c, 0xF0);
    F(c, 0x60) = ang;
    if (stop == 0 && I(c, 0xD4) == 0)
        run = 1;
    else if (((float (*)(float, void *))calcTurnTime2)(ang, w) <= time && __builtin_fabsf(ang) <= F(w, 0xA4) * 0.5f * time)
        run = 1;
    if (stop != 0 && I(lay, 0xE0) == 0) {
        int key, m;
        r0 = 0.0f;
        r1 = 0.0f;
        key = ScriptCtrlDef_SCRStop->x4;
        m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
        if (m != 0) {
            int a, b;
            estimateAttainPos2(w, &est, r1);
            a = chkAttainExecOffsetRadius(lay, &est, P(w, 0x18), P(w, 0x14), r0 * 0.75f);
            b = chkAttainExecLayout(lay, P(w, 0xC), P(w, 0x18), P(w, 0x14));
            if (a == 1 || a == 5 || b == 1 || b == 5)
                done = 1;
            if (done) {
                I(c, 0xAC) = m;
                CharaCtrlSetScriptCtrlStatus(P(w, 8), key);
            } else if (I(c, 0xAC) == m) {
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
            }
        } else if (I(P(w, 0x1C), 0) == I(c, 0xAC)) {
            done = 1;
            setStatus(w, ScriptCtrlDef_SCRStop);
        }
    }
    if (ClipCollisionDirectCallBack(&col, P(P(w, 0x18), 0x134), w + 0x120, gcGlobalVar.x234, 0, 0, 0, func_0010A9D0, 0)) {
        if (__builtin_fabsf(ang) < 1.0471975430846216 && xzlen(P(P(w, 0x18), 0x134), &col.at) < 5.0f)
            setStatus(w, ScriptCtrlDef_SCRDash);
        setStatus(w, ScriptCtrlDef_SCRJump);
        *(s128 *)(c + 0xC0) = GetGeometryPointerSurfacePlane(&col)->q;
        scale3(c + 0xC0, c + 0xC0, -1.0f);
        I(c, 0xD0) = 1;
    } else {
        int m, k;
        r2 = 0.0f;
        m = analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->x4, &r2, 0, 0);
        if (I(c, 0x38) != 0 && m != 0 && (I(c, 0x98) == I(P(w, 0x14), 0x750) || I(c, 0x9C) == I(P(w, 0x14), 0x750))) {
            k = func_0010A908(w, stop, r2 * 1.3f, F(c, 0x6C));
            switch (k) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (func_0010A908(w, stop, r2 * 0.5f, F(c, 0x6C)) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (func_0010A908(w, stop, F(c, 0x70) * F(c, 0xF0), F(c, 0x74)) != 0) {
            run = 0;
        }
    }
    if (I(c, 0xB0) == I(P(w, 0x1C), 0) && I(c, 0xD0) != 0) {
        matVec(&dv, w + 0x20, c + 0xC0);
        dv.v.y = 0.0f;
        normalize3(&dv);
        ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    } else {
        I(c, 0xD0) = 0;
    }
    if (!done) {
        turn = ((float (*)(float, void *))calcTurnTime2)(ang, w);
        if (I(c, 0x44) == 2 && F(P(c, 0x7C), 0xC) > F(P(w, 0x14), 0x5C4)) {
            fast = 0;
            run = 1;
            setStatus(w, ScriptCtrlDef_SCRHorseShiftUp);
        }
        if (fast != 0 || run == 0) {
            char *chr = P(w, 0x14);
            float ratio = 1.0f;
            float acc = (F(chr, 0x5C8) - F(chr, 0x5C4)) / F(chr, 0x5D0);
            if (I(c, 0x44) == 0) {
                if (F(P(c, 0x80), 0xC) == F(chr, 0x5C4) && F(chr, 0x5DC) < F(w, 0xAC)
                           && F(w, 0xAC) - F(chr, 0x5DC) <= -(acc * F(w, 0xA0)) && func_0010A540(w, stop) != 0) {
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5DC), acc, F(w, 0xA0));
                } else if (F(P(c, 0x78), 0) < F(P(w, 0x1C), 0x1C) + acc * F(w, 0xA0)) {
                    if (F(P(c, 0x80), 0xC) == F(P(w, 0x14), 0x5C4)) {
                        float dif = F(P(w, 0x14), 0x5DC) - F(P(w, 0x1C), 0x1C);
                        float q = dif / acc;
                        if (dif < 0.0f && q + 0.25f < turn) {
                            ratio = dif / restTime(w) / acc;
                            if (ratio < 1.0f)
                                ratio = 1.0f;
                        }
                    } else if (F(P(c, 0x78), 0) == F(P(w, 0x14), 0x5C8)) {
                        if (F(P(w, 0x14), 0x5C8) < F(w, 0xAC) && F(w, 0xAC) - F(P(w, 0x14), 0x5C8) <= -(acc * F(w, 0xA0)))
                            ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5C8), acc, F(w, 0xA0));
                        else
                            ratio = 0.0f;
                    }
                }
            } else {
                float lim = F(P(c, 0x78), 0);
                switch (I(c, 0x44)) {
                case 1:
                    break;
                case 2:
                    lim = F(P(c, 0x7C), 0);
                    break;
                case 3:
                    lim = F(P(c, 0x80), 0);
                    break;
                }
                if (lim < F(w, 0xAC) && -(acc * F(w, 0xA0)) <= F(w, 0xAC) - lim)
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - lim, acc, F(w, 0xA0));
                else
                    ratio = 0.0f;
            }
            if (0.0f < ratio) {
                F(P(w, 0x14), 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (slow == 0 && F(c, 0x40) >= F(w, 0xAC)) {
            if (F(P(c, 0x80), 0xC) != F(P(w, 0x14), 0x5C4)) {
                float acc = (F(P(w, 0x14), 0x5C4) - F(P(w, 0x14), 0x5C8)) / F(P(w, 0x14), 0x5CC);
                float dif = F(P(w, 0x14), 0x5D8) - F(P(w, 0x1C), 0x1C);
                float q = dif / acc;
                if (0.0f < dif && q + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        F(P(w, 0x14), 0x5E4) = ratio;
                }
            }
            func_0010A930(w, stop);
            {
                float cur = F(c, 0xA8);
                if (cur != RO_00181574)
                    F(c, 0xA8) = cur + F(P(w, 0x14), 0x5D0) * gcGlobalVar.x190;
            }
        }
    }
    {
        float r = calcProgRotRatioForMove2(w, ang);
        if (r != 0.0f) {
            if (0.052359879f < ang) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(P(w, 8), r);
            } else if (ang < -0.052359879f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(P(w, 8), -r);
            }
            if (I(P(w, 0x14), 0x750) == I(c, 0x90)) {
                if (0.52359879f < ang)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
                else if (ang < -0.52359879f)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}
