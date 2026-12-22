/* Matched (1088 words), needs -fno-strict-aliasing (config/ee_cflags.json). Fast-leg control step towards a passage point: shortcut search past walls, turn, stop, jump and slow-down decisions. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct { float x, y, z, w; } v;
    s128 q;
} Vec;

typedef union {
    struct { char pad[0x40]; Vec at; } hit;
    Vec v;
} Clip;

typedef struct { int pad; int x4; } ScriptDef;
typedef struct { char pad0[0x190]; float x190; char pad194[0x238 - 0x194]; char x238[1]; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern float chkTime2Int;
extern float RO_00181488;
extern float RO_0018148C;
extern ScriptDef *ScriptCtrlDef_SCRStop, *ScriptCtrlDef_SCRStopR, *ScriptCtrlDef_SCRStopL, *ScriptCtrlDef_SCRJump;
extern ScriptDef *ScriptCtrlDef_SCRSlowDown, *ScriptCtrlDef_SCRGoR, *ScriptCtrlDef_SCRGoL, *ScriptCtrlDef_SCRFastR, *ScriptCtrlDef_SCRFastL;
extern float adjustCurveAngleForCollision(void *, float, float, float);
extern float iosGetATan2fExact(float, float);
extern float calcTurnTime2(float, void *);
extern int analyzeMotionPropertyFromKey2(void *, int, float *, float *, int);
extern void estimateAttainPos2(void *, Vec *, float);
extern int chkAttainExecOffsetRadius(void *, Vec *, void *, void *, float);
extern void setLockPassageWork(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(void *), void *);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int, int);
extern long nico_GetGeometryPointerAttr(void *);
extern Vec *GetGeometryPointerSurfacePlane(void *);
extern float calcDownSpeedRatio(float, float, float);
extern int GetMotionResourceFrames(void *);
extern float calcProgRotRatioForMove2(void *, float);
extern void SCRCharaTurnDirectInput(void *, float);
static void func_00106C80(char *, int);
static int func_001073E0(char *, int);
static int func_001074D0(char *, int, float, float);
static int func_00107520(void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define ABS __builtin_fabsf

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

static inline void vadd3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static void func_00105498(Vec *pos, Vec *dir, int flag, int end, int stop, int r, char *w)
{
    Vec local;
    Vec dv;
    Vec d;
    Vec foot;
    Vec e;
    Vec p;
    Vec pd;
    Vec pl;
    Clip hit __attribute__((aligned(16)));
    Clip hit2 __attribute__((aligned(16)));
    Vec t;
    float r0;
    float r1;
    float r2;
    char *lay = P(w, 4);
    char *c = P(w, 0xCC);
    float ang0 = iosGetATan2fExact(dir->v.x, dir->v.z);
    int run = 0;
    int fast = 0;
    int done = 0;
    int avoid = 1;
    int jump;
    float k1, k2, dist0, time0, q, dist, ang, time, turn;

    if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0 && stop != 0 && I(lay, 0xE0) == 0)
        avoid = I(w, 0x14C) == 0;
    vsub(&d, pos, w + 0x110);
    d.v.y = 0.0f;
    dist0 = vlen(&d);
    time0 = dist0 / F(c, 0x114);
    normalize3(&d);
    k1 = dot3(&d, dir);
    vadd(&e, &d, dir);
    normalize3(&e);
    q = dist0 * k1 / dot3(&e, dir);
    scale3(&foot, &e, -q);
    local.q = pos->q;
    q = ABS(q);
    if (avoid) {
        float s;
        for (s = 0.2f; s <= 0.8f; s += 0.1f) {
            float len = q * s;
            float tm = len / F(c, 0x114);
            if (tm < 1.0f || time0 - tm < 1.0f || dist0 - len < 1.0f)
                continue;
            scale3(&p, &foot, s);
            vadd(&p, &p, pos);
            matVec(&pl, w + 0x60, &p);
            if (ClipCollisionDirectCallBack(&hit, P(P(w, 0x18), 0x134), &pl, gcGlobalVar.x238, 0, 0, 0, func_00107520, 0))
                continue;
            vsub(&pd, &p, w + 0x110);
            pd.v.y = 0.0f;
            normalize3(&pd);
            if (calcTurnTime2(iosGetATan2fExact(pd.v.x, pd.v.z) - ang0, w) < tm) {
                local.q = p.q;
                local.v.w = 1.0f;
                break;
            }
        }
    }
    vsub(&dv, &local, w + 0x110);
    dv.v.y = 0.0f;
    dist = vlen(&dv);
    normalize3(&dv);
    ang = iosGetATan2fExact(dv.v.x, dv.v.z);
    if (I(c, 0x48) != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    matVec(c + 0x60, w + 0x60, &local);
    time = dist / F(c, 0x114);
    F(c, 0x70) = ang;
    if (calcTurnTime2(ang, w) <= time) {
        if (F(c, 0x74) == F(w, 0xA4)) {
            if (!(ABS(ang) <= F(c, 0x78) * 0.5f) || !(ABS(ang) <= time * F(c, 0x78)))
                fast = 1;
        } else if (F(w, 0xA4) <= ABS(ang)) {
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) || I(c, 0x44) != 0)
                fast = 1;
        }
        if (ABS(ang) <= F(w, 0xA4) * 0.5f * time)
            run = 1;
    } else if (!(time < chkTime2Int * 10.0f) || !(ABS(ang) <= F(w, 0xA4) * time)) {
        if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) || (I(c, 0x44) != 0 && 1.0471975f <= ABS(ang)))
            fast = 1;
    }
    if (fast && F(c, 0x80) != F(P(w, 0x14), 0x5C4) && func_001073E0(w, stop) != 0 && I(c, 0x44) == 0) {
        fast = 0;
        run = 0;
    }
    if (F(c, 0x50) < F(w, 0xAC))
        run = 0;
    if (stop != 0) {
        if (I(lay, 0xE0) == 0) {
            int key, m, a;
            r0 = 0.0f;
            r1 = 0.0f;
            key = ScriptCtrlDef_SCRStop->x4;
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0 && I(w, 0x14C) != 0) {
                if (F(c, 0x4C) < ang0)
                    key = ScriptCtrlDef_SCRStopR->x4;
                else if (ang0 < -F(c, 0x4C))
                    key = ScriptCtrlDef_SCRStopL->x4;
            }
            m = analyzeMotionPropertyFromKey2(w, key, &r0, &r1, 0);
            if (m != 0) {
                estimateAttainPos2(w, &hit.v, r1);
                a = chkAttainExecOffsetRadius(lay, &hit.v, P(w, 0x18), P(w, 0x14), r0 * 0.75f);
                if (a == 1 || a == 5)
                    done = 1;
                if (done) {
                    I(c, 0xF0) = m;
                    if (ScriptCtrlDef_SCRStop->x4 != key) {
                        F(c, 0x110) = RO_00181488;
                        setLockPassageWork(lay, 1);
                    }
                    CharaCtrlSetScriptCtrlStatus(P(w, 8), key);
                } else if (I(c, 0xF0) == m) {
                    done = 1;
                }
            } else if (I(P(w, 0x1C), 0) == m) {
                done = 1;
            }
        } else if (I(lay, 0xE0) == 1) {
            if (F(c, 0x80) == F(P(w, 0x14), 0x5C4) && I(c, 0x40) != 0) {
                if (F(c, 0x4C) < ang)
                    setStatus(w, ScriptCtrlDef_SCRStopR);
                else if (ang < -F(c, 0x4C))
                    setStatus(w, ScriptCtrlDef_SCRStopL);
            }
        }
    }
    jump = 0;
    if (F(c, 0xC0) == 0.0f) {
        if (ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), w + 0x120, gcGlobalVar.x238)) {
            jump = 1;
            if ((nico_GetGeometryPointerAttr(&hit) & 0x7C000000) != 0x34000000)
                jump = 0;
        }
        if (!jump && stop != 0 && ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), P(w, 0xC), gcGlobalVar.x238)
            && (nico_GetGeometryPointerAttr(&hit) & 0x7C000000) == 0x34000000)
            jump = 1;
    } else if (ClipCollisionDirect(&hit, P(P(w, 0x18), 0x134), P(w, 0xC), gcGlobalVar.x238)) {
        long at = nico_GetGeometryPointerAttr(&hit) & 0x7C000000;
        if (at == 0x34000000 && xzlen(&hit.hit.at, P(P(w, 0x18), 0x134)) <= F(c, 0xC0)) {
            vsub(&t, P(w, 0xC), &hit.hit.at);
            t.v.y = 0.0f;
            normalize3(&t);
            scale3(&t, &t, 0.05f);
            vadd3(&t, &t, &hit.hit.at);
            t.v.w = 1.0f;
            if (ClipCollisionDirectCallBackDoubleSide(&hit2, &t, P(w, 0xC), gcGlobalVar.x238, 1, 0, 0, 0, 0, 0)) {
                jump = 1;
                if ((nico_GetGeometryPointerAttr(&hit2) & 0x7C000000) != at)
                    jump = 0;
            }
        }
    }
    if (jump) {
        *(s128 *)(c + 0x120) = GetGeometryPointerSurfacePlane(&hit)->q;
        F(c, 0x124) = 0.0f;
        normalize3(c + 0x120);
        scale3(c + 0x120, c + 0x120, -1.0f);
        matVec(&hit2.v, w + 0x20, c + 0x120);
        if (!(ABS(iosGetATan2fExact(hit2.v.v.x, hit2.v.v.z)) < 1.3962634f))
            setStatus(w, ScriptCtrlDef_SCRStop);
        else
            setStatus(w, ScriptCtrlDef_SCRJump);
    } else {
        r2 = 0.0f;
        if (analyzeMotionPropertyFromKey2(w, ScriptCtrlDef_SCRStop->x4, &r2, 0, 0) != 0) {
            switch (func_001074D0(w, stop, r2 * 1.3f, F(c, 0xD0))) {
            case 1:
                done = 1;
                setStatus(w, ScriptCtrlDef_SCRStop);
                break;
            case 2:
            case 3:
                if (func_001074D0(w, stop, r2 * 0.5f, F(c, 0xD0)) != 0) {
                    done = 1;
                    setStatus(w, ScriptCtrlDef_SCRStop);
                }
                break;
            }
        } else if (func_001074D0(w, stop, F(c, 0xD4) * F(c, 0x114), F(c, 0xD8)) != 0) {
            run = 0;
        }
    }
    if (!done) {
        turn = calcTurnTime2(ang, w);
        if (I(w, 0x148) == 0 && I(P(w, 0x14), 0x750) == I(c, 0x94)) {
            func_00106C80(w, stop);
        } else if (flag != 0 || run == 0) {
            char *chr = P(w, 0x14);
            float ratio = 1.0f;
            float acc = (F(chr, 0x5C8) - F(chr, 0x5C4)) / F(chr, 0x5D0);
            if (F(c, 0x80) == F(chr, 0x5C4) && F(chr, 0x5DC) < F(w, 0xAC)
                && F(w, 0xAC) - F(chr, 0x5DC) <= -(acc * F(w, 0xA0)) && func_001073E0(w, stop) != 0) {
                ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5DC), acc, F(w, 0xA0));
            } else if (F(c, 0x7C) < F(P(w, 0x1C), 0x1C) + acc * F(w, 0xA0)) {
                if (F(c, 0x7C) != F(P(w, 0x14), 0x5C8)) {
                    float dif = F(P(w, 0x14), 0x5DC) - F(P(w, 0x1C), 0x1C);
                    float qq = dif / acc;
                    if (dif < 0.0f && qq + 0.25f < turn) {
                        ratio = dif / restTime(w) / acc;
                        if (ratio < 1.0f)
                            ratio = 1.0f;
                    }
                } else if (F(P(w, 0x14), 0x5C8) < F(w, 0xAC) && F(w, 0xAC) - F(P(w, 0x14), 0x5C8) <= -(acc * F(w, 0xA0))) {
                    ratio = calcDownSpeedRatio(F(w, 0xAC) - F(P(w, 0x14), 0x5C8), acc, F(w, 0xA0));
                } else {
                    ratio = 0.0f;
                }
            }
            if (0.0f < ratio) {
                F(P(w, 0x14), 0x5E4) = ratio;
                setStatus(w, ScriptCtrlDef_SCRSlowDown);
            }
        } else if (end == 0 && F(c, 0x50) >= F(w, 0xAC)) {
            if (F(c, 0x80) != F(P(w, 0x14), 0x5C4)) {
                float acc = (F(P(w, 0x14), 0x5C4) - F(P(w, 0x14), 0x5C8)) / F(P(w, 0x14), 0x5CC);
                float dif = F(P(w, 0x14), 0x5D8) - F(P(w, 0x1C), 0x1C);
                float qq = dif / acc;
                if (0.0f < dif && qq + 2.0f < time - turn) {
                    float ratio = dif / restTime(w) / acc;
                    if (1.0f < ratio)
                        F(P(w, 0x14), 0x5E4) = ratio;
                }
            }
            func_00106C80(w, stop);
            {
                float cur = F(c, 0xEC);
                if (cur != RO_0018148C)
                    F(c, 0xEC) = cur + F(P(w, 0x14), 0x5D0) * gcGlobalVar.x190;
            }
        }
    } else {
        fast = 0;
    }
    {
        float a = ang;
        float rot;
        if (I(lay, 0xE0) == 0 && r == 1 && I(w, 0x14C) != 0)
            a = ang0;
        if (I(c, 0xBC) == I(P(w, 0x1C), 0)) {
            matVec(&hit.v, w + 0x20, c + 0x120);
            a = iosGetATan2fExact(hit.v.v.x, hit.v.v.z);
        }
        rot = calcProgRotRatioForMove2(w, a);
        if (rot != 0.0f) {
            if (I(P(w, 0x14), 0x750) == I(c, 0x94) && I(w, 0x144) != 0)
                rot = -rot;
            if (0.052359875f < a) {
                setStatus(w, ScriptCtrlDef_SCRGoR);
                SCRCharaTurnDirectInput(P(w, 8), rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastR);
            } else if (a < -0.052359875f) {
                setStatus(w, ScriptCtrlDef_SCRGoL);
                SCRCharaTurnDirectInput(P(w, 8), -rot);
                if (fast)
                    setStatus(w, ScriptCtrlDef_SCRFastL);
            }
        }
    }
}
