#ifdef NONMATCHING /* Parked: 7 diffs, same size. Fast-leg turn control: picks a target angle (stored, or atan2 of the target in local space, then collision-adjusted), then either sets a turn/stop/go script status or, mid-turn, updates the motion ratio at p+0x110. Needs -fno-strict-aliasing, the memory barrier before the p+0x70 store, and the float pins. Remaining: in the second applyMatrix the vector and matrix pointers land in a0/v0 instead of v0/a0; the asm on w that stops w+0x20 being shared with the first call is what decides it, and operand order, temporaries, pins and a 30-minute permuter run don't change it. */
typedef float Vec4[4] __attribute__((aligned(16)));

typedef union {
    float f;
    int *q;
} FloatOrPtr;

extern char gcGlobalVar[];
extern float RO_00181490;
extern int *ScriptCtrlDef_SCRBack;
extern int *ScriptCtrlDef_SCRFastR;
extern int *ScriptCtrlDef_SCRFastL;
extern int *ScriptCtrlDef_SCRStopR;
extern int *ScriptCtrlDef_SCRStopL;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern int *ScriptCtrlDef_SCRStop;
extern float iosGetATan2fExact(float, float);
extern float adjustCurveAngleForCollision(void *actor, float angle, float threshold, float distance);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern float calcNextMotRatio(void *, void *, float, float);
extern void SCRSetCharaRootTurnScaleRatio(void *, float);
extern int func_001073E0(char *, int);
extern int func_001074D0(char *, int, float, float);
extern void func_00106C80(char *, int);
extern void func_00106B68(char *, int, float);
static inline void vecSub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void applyMatrix(void *d, void *m, void *v)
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

static inline float vecLength(void *v)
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

static inline void vecNormalize(void *v)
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

static inline int isTurnMot(char *w)
{
    char *q = *(char **)(w + 0xCC);
    int m = **(int **)(w + 0x1C);
    if (*(int *)(q + 0xA0) == m || *(int *)(q + 0xA4) == m || *(int *)(q + 0xAC) == m || *(int *)(q + 0xB0) == m
        || *(int *)(q + 0xB4) == m || *(int *)(q + 0xB8) == m)
        return 1;
    return 0;
}

static void func_001065D0(char *w, int flag, int mode)
{
    Vec4 d;
    Vec4 d2;
    char *p;
    char *lay;
    char *q;
    int cur;
    int *cp;
    int ok;
    int in;
    int r;
    register float len asm("$f23");
    register float ratio asm("$f24");
    register float sel asm("$f0");
    float ang, dang, lim;

    p = *(char **)(w + 0xCC);
    lay = *(char **)(w + 4);
    vecSub(d, p + 0x60, *(void **)(*(char **)(w + 0x18) + 0x134));
    d[3] = 1.0f;
    applyMatrix(d, w + 0x20, d);
    d[1] = 0.0f;
    len = vecLength(d);
    vecNormalize(d);
    if (flag != 0 && *(int *)(w + 0x14C) != 0 && mode == 1)
        ang = *(float *)(w + 0x170);
    else
        ang = iosGetATan2fExact(d[0], d[2]);
    if (*(int *)(p + 0x48) != 0)
        ang = adjustCurveAngleForCollision(w, ang, 1.5707962f, 2.0f);
    dang = (ang - *(float *)(p + 0x70)) / *(float *)(gcGlobalVar + 0x190);
    dang *= *(float *)(w + 0xA0);

    if ( *(float *)(p + 0x84) > *(float *)(p + 0x50) )
        sel = *(float *)(p + 0xC8);
    else
        sel = *(float *)(p + 0xC4);
    ratio = len / (sel / *(float *)(w + 0xB0));

     __asm__("" ::: "memory"); *(float *)(p + 0x70) = ang;     in = isTurnMot(w);
    cp = *(int **)(w + 0x1C);
    if (in == 0) {
        lim = 0.0523598716f;
        if (*(int *)(w + 0x148) != 0 && *(int *)(w + 0x144) != 0) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRBack[1]);
            return;
        }
        if (flag == 0)
            lim = *(float *)(p + 0x78) * 0.5f;
        if (func_001073E0(w, flag))
            sel = *(float *)(p + 0xE0);
        else
            sel = *(float *)(p + 0xDC);
        r = func_001074D0(w, flag, sel * 1.3f, *(float *)(p + 0xD0));
        ok = r == 0;
        if (__builtin_fabsf(ang) / *(float *)(p + 0x78) < ratio && (flag == 0 || *(float *)(lay + 0x3F4) < len)
            && *(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && ok) {
            func_00106C80(w, flag);
            return;
        }
        if (*(int *)(p + 0x3C) == 0) {
            if (*(float *)(p + 0x9C) < ang) {
                *(float *)(p + 0x110) = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastR[1]);
                return;
            }
            if (ang < -*(float *)(p + 0x9C)) {
                *(float *)(p + 0x110) = RO_00181490;
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRFastL[1]);
                return;
            }
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && lim < ang && ang < *(float *)(p + 0xA8)) {
            *(float *)(p + 0x110) = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStopR[1]);
            return;
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20) && ang < -lim && -*(float *)(p + 0xA8) < ang) {
            *(float *)(p + 0x110) = RO_00181490;
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStopL[1]);
            return;
        }
        if (lim < ang && -lim <= ang + dang) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoR[1]);
            return;
        }
        if (ang < -lim && ang + dang <= lim) {
            CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRGoL[1]);
            return;
        }
        if (flag != 0) {
            if (*(int *)(lay + 0xE0) == 0 && mode == 1) {
                CharaCtrlSetScriptCtrlStatus(*(void **)(w + 8), ScriptCtrlDef_SCRStop[1]);
                return;
            }
            func_00106B68(w, mode, ang);
            return;
        }
        if (*(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x20)
            || *(int *)(*(char **)(w + 0x14) + 0x750) == *(int *)(p + 0x98))
            func_00106C80(w, 0);
    } else {
        if (*(float *)(p + 0x110) == RO_00181490) {
            if (*(int *)(p + 0xF0) == *cp) {
                __asm__("" : "+r"(w));
                applyMatrix(d2, w + 0x20, lay + 0xB0);
                d2[1] = 0.0f;
                vecNormalize(d2);
                ang = iosGetATan2fExact(d2[0], d2[2]);
            }
            *(float *)(p + 0x110) = calcNextMotRatio(*(void **)(w + 8), *(void **)(w + 0x1C), ang, *(float *)(w + 0xB4));
        }
        SCRSetCharaRootTurnScaleRatio(*(void **)(w + 8), *(float *)(p + 0x110));
    }
}
#endif
