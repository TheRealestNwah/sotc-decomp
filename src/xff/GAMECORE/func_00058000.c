typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
#define fabsf __builtin_fabsf

typedef struct ScriptCtrlDef {
    int pad0;
    int status;
} ScriptCtrlDef;

extern int *DldSysUndefSymbol;

typedef struct GlobalVar {
    char pad0[0x190];
    float dt;
} GlobalVar;

extern GlobalVar gcGlobalVar;
extern Vec4 YUnitVector;
extern const float RO_0017D4A8;
extern const float RO_0017D4AC;
typedef struct CutCtrlmodeList {
    char pad0[0xC];
    int n;
    unsigned int *list;
} CutCtrlmodeList;

extern CutCtrlmodeList SH_HandleCutCtrlmodeListDEFAULT;

extern int ControlMode_HORSE_DEFAULT;
extern int ControlMode_HORSE_RUN;
extern int ControlMode_HORSE_RUN_N;
extern int ControlMode_HORSE_RUN_STOP;
extern int ControlMode_HORSE_RUN_STOP_TURN;
extern int ControlMode_HORSE_TURN;
extern int ControlMode_HORSE_TURN_RUN;
extern int ControlMode_HORSE_TURN_RUN_N;
extern int ControlMode_HORSE_TURN_WALK;
extern int ControlMode_HORSE_WALK;
extern int PHMotionKind_HORSE_DASH_START;

extern char *MotOriKind_ADD_ROOTPOS_OFFSET;
extern char *MotOriKind_AIRRESIST_MOVE;
extern char *MotOriKind_CTRLCHANGE;
extern char *MotOriKind_CURRENTOBJECTSELECTOR;
extern char *MotOriKind_GLOBAL_XM;
extern char *MotOriKind_GLOBAL_XP;
extern char *MotOriKind_GLOBAL_ZM;
extern char *MotOriKind_GLOBAL_ZP;
extern char *MotOriKind_MOTPLAYSPEEDDOWN;
extern char *MotOriKind_MOTPLAYSPEEDDOWN2;
extern char *MotOriKind_MOTPLAYSPEEDUP;
extern char *MotOriKind_NOCLIMBABLESLIP;
extern char *MotOriKind_RADICON_TURN;
extern char *MotOriKind_RADICON_TURN_INVERSE;
extern char *MotOriKind_SLIP;
extern char *MotOriKind_SLOPEHEAD_TURN;
extern char *MotOriKind_SLOPETAIL_TURN;
extern char *MotOriKind_TURN;
extern char *MotOriKind_WALLATTACKTURN;
extern char *MotOriKind_WALLAVOIDTURN;
extern char *MotOriKind_WINDDIR;
extern char *MotOriKind_WINDINVDIR;

extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDash;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRFastR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoF;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseDash;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseKicked;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseNeigh;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseRepeateAccele;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseShiftUp;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnLeft;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnNone;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSightOnTurnRight;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand1;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand2;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand3;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand4;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseStand5;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseSuperShiftUp;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTired;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerBreakDown;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLifeEmpty;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerWeaponChangeExec;
extern ScriptCtrlDef *ScriptCtrlDef_SCRSlowDown;

extern char *GetSCRCharaAIWorkPtr(int);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern int CheckCollisionInsideOfObjectBoundary(int, void *, float);
extern int CheckControlDef(int, char *, char *, char *);
extern int checkScriptControlDef(unsigned long, char *, int, char *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackObjAry(void *, void *, void *, int *, int, int, int, int, void *, int);
extern int ClipEdgeLinkDBFinder(void *, void *, void *, int, float);
extern int GetGeometryPointerCharColAttr(void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(void *, void *);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern float GetPlaneSlopeDegree(float *);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern void ReconstructCollisionEdgeLinkDBVWallFinder(int, void *);
extern float adjustAnglePI(float);
extern float getValueInterp(float, float, float, float);
extern float iosGetATan2fExact(float, float);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern char *getPassageWork(void *, int);
extern char *getLineDataByAreaIdx(void *, int, int);
extern long nico_GetGeometryPointerAttr(void *);
extern int func_0005A028(char *, float *, char *, char *, float);
extern int func_0005A320(int, float *, char *, float);
extern int func_0005A750(int, void *, void *, int, int, float *, char *, char *, float, float *, float *);
extern int func_0005B0E8(void);
extern int func_0005BA00();
extern int func_0005BA88();
extern int func_0005BB30(int, void *, void *, void *, int, int, int, float *, float, float, float, float, float,
                         char *, float *, float *);
extern void func_0005BD98(int, float *, float *, void *, float *);

#define W(o) (*(int *)(w + (o)))
#define WF(o) (*(float *)(w + (o)))
#define PRM (*(float **)(w + 0x41C4))
#define DT gcGlobalVar.dt
#define MODE (*(int *)(cc + 0x750))
#define CTRL (*(unsigned long *)(d + 0x1C0))
#define BIT(s) (1L << (s)->status)

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline void quatDir(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void normalize(void *out, void *in)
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
                         : : "r"(out), "r"(in) : "memory");
}

static inline void cross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void add4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void maskFlags(unsigned long *f, unsigned long m)
{
    *f &= m;
}

static inline float maxf(float a, float b)
{
    return a <= b ? b : a;
}

static inline float minf(float a, float b)
{
    return b <= a ? b : a;
}

static inline int collectObjs(void *group, int *list, int max, void *center, float r)
{
    int *it = isysGroupForFirst(group, 0);
    int n = 0;
    int o = 0;
    int over = 0;

    for (; it != 0; it = isysGroupForNext(it, 0)) {
        o = *it;
        if (CheckCollisionInsideOfObjectBoundary(o, center, r) != 0) {
            if (n >= max) {
                over = 1;
                break;
            }
            *list++ = o;
            n++;
        }
    }
    __asm__("" : : "r"(list));
    if (o != 0)
        isysGroupForExit(o, 0);
    return over ? -1 : n;
}

#define IS_RUN(m) (ControlMode_HORSE_RUN == (m) || ControlMode_HORSE_TURN_RUN == (m))
#define ATTR(g) (nico_GetGeometryPointerAttr(g) & 0x7C000000)

/* Horse control: filters the script controls and the stick, looks for walls ahead (objects, animals and the edge
   list) and turns the horse away from them. */
static void func_00058000(int obj, char *d)
{
    Vec4 hit0[5];
    Vec4 hit1[5];
    Vec4 edge[2];
    Vec4 start[3];
    Vec4 end[3];
    Vec4 dir;
    Vec4 side;
    Vec4 quat;
    int objs[32];
    Vec4 center;
    Vec4 slope;
    Vec4 target;
    float dist;
    float ang;
    float tdist;
    float tang;
    int self;
    char *lay;
    char *cc;
    char *ccw;
    int keep;
    unsigned long flags;
    char *sel;
    int hitA;
    int hitB;
    int res;
    int running;
    float *fp;
    char *w;
    int tick;
    int on;
    float turn;
    float cur;

    tick = 0;
    fp = (float *)(d + 0x80);
    self = obj;
    w = GetSCRCharaAIWorkPtr(self);
    lay = GetLayoutClass(self);
    cc = GetCharacterClass(self);
    keep = 0;
    ccw = cc + 0x1C0;
    if (*(int *)(cc + 0x960) != self) {
        int n;
        unsigned int *e;
        char *rider;
        int i;

        maskFlags((unsigned long *)(d + 0x1C0),
                  BIT(ScriptCtrlDef_SCRPlayerBreakDown) | BIT(ScriptCtrlDef_SCRPlayerLifeEmpty) |
                  BIT(ScriptCtrlDef_SCRPlayerWeaponChangeExec));
        n = SH_HandleCutCtrlmodeListDEFAULT.n;
        e = SH_HandleCutCtrlmodeListDEFAULT.list;
        rider = GetCharacterClass(*(int *)(cc + 0x960));
        for (i = 0; i < n; i++, e++) {
            if (*(int *)(rider + 0x750) == (int)dldResolve(e)) {
                fp[2] = 0.0f;
                break;
            }
        }
    }
    turn = fp[2];
    if (self == *(int *)(cc + 0x960)) {
        WF(0x41C8) = 0.0f;
        *(u_long128 *)(w + 0x41D0) = **(u_long128 **)(lay + 0x134);
    } else {
        int m = MODE;

        if ((ControlMode_HORSE_WALK == m || ControlMode_HORSE_RUN_N == m || ControlMode_HORSE_TURN_RUN_N == m ||
             ControlMode_HORSE_RUN == m || ControlMode_HORSE_TURN_RUN == m) &&
            *(char *)(cc + 0x530) != 0) {
            WF(0x41C8) = WF(0x41C8) + DT;
        } else {
            WF(0x41C8) = 0.0f;
            *(u_long128 *)(w + 0x41D0) = **(u_long128 **)(GetLayoutClass(self) + 0x134);
        }
    }
    W(0x41E0) = W(0x41E4);
    W(0x41E4) = 0;
    if (ControlMode_HORSE_TURN_WALK != MODE && ControlMode_HORSE_TURN != MODE) {
        W(0x41E0) = 0;
        W(0x41E8) = 0;
    }
    {
        float *t = (float *)(w + 0x4210);
        float zero = 0.0f;
        float off = RO_0017D4A8;
        int i;

        for (i = 2; i >= 0; i--, t++) {
            if (*t >= zero) {
                *t = *t + DT;
                if (PRM[41] < *t) {
                    *t = off;
                }
            }
        }
    }
    if (*(int *)(fp + 13) != 0) {
        {
            float *p = &WF(0x4218);

            p[0] = p[-1];
            p = &WF(0x4214);
            p[0] = p[-1];
        }
        W(0x4210) = 0;
    }
    if (WF(0x4218) != RO_0017D4A8 && WF(0x4218) <= PRM[41]) {
        WF(0x421C) = PRM[43];
        CTRL |= BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
    }
    if (WF(0x421C) > 0.0f) {
        tick = 1;
        WF(0x421C) = WF(0x421C) - DT;
    } else {
        WF(0x421C) = 0.0f;
    }
    if (self != *(int *)(cc + 0x960) && func_0005B0E8() != 0) {
        WF(0x41F0) = WF(0x41F0) + DT;
        if (PRM[5] < WF(0x41F0) && ControlMode_HORSE_DEFAULT != MODE) {
            CTRL |= BIT(ScriptCtrlDef_SCRSlowDown);
        }
    } else {
        WF(0x41F0) = 0.0f;
    }
    {
        unsigned long mask;
        unsigned long f = *(unsigned long *)(w + 0x4208);

        if (f != 0) {
            keep = 1;
            mask = BIT(ScriptCtrlDef_SCRHorseTired) |
                   BIT(ScriptCtrlDef_SCRHorseStand1) |
                   BIT(ScriptCtrlDef_SCRHorseStand2) |
                   BIT(ScriptCtrlDef_SCRHorseStand3) |
                   BIT(ScriptCtrlDef_SCRHorseStand4) |
                   BIT(ScriptCtrlDef_SCRHorseStand5) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnRight) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnLeft) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnNone) |
                   BIT(ScriptCtrlDef_SCRHorseKicked) |
                   BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
            CTRL |= f;
            *(unsigned long *)(w + 0x4208) = 0;
            if ((CTRL & ~mask) == 0) {
                keep = 0;
            }
        }
    }
    if (self != *(int *)(cc + 0x960)) {
        if (IS_RUN(MODE)) {
            float s = fp[2];

            if (fabsf(s) > 0.3) {
                float k = 1.4285714f;
                float a = 0.0f;
                float b = 0.0f;

                if (s > 0.3)
                    a = s - 0.3;
                else if (s < -0.3)
                    a = s - -0.3;
                a = a * k;
                if (WF(0x41EC) > 0.3)
                    b = WF(0x41EC) - 0.3;
                else if (WF(0x41EC) < -0.3)
                    b = WF(0x41EC) - -0.3;
                a = getValueInterp(b * k, a, PRM[4], DT) / k;
                if (a > 0.0f)
                    a = a + 0.3;
                else if (a < 0.0f)
                    a = a + -0.3;
                turn = a;
            } else {
                turn = getValueInterp(WF(0x41EC), 0.0f, PRM[4], DT);
            }
            turn = maxf(turn, -1.0f);
            turn = minf(turn, 1.0f);
        }
        if (IS_RUN(MODE) && tick == 0) {
            float lim = *(float *)(cc + 0x5C4) * PRM[42];

            if (lim < *(float *)(ccw + 0x1C)) {
                CTRL |= BIT(ScriptCtrlDef_SCRSlowDown);
            } else if (*(int *)(fp + 14) != 0 && lim - 0.01f < *(float *)(ccw + 0x1C)) {
                *(int *)(fp + 13) = 0;
                *(int *)(fp + 14) = 0;
                *(int *)(fp + 15) = 0;
                *(int *)(fp + 16) = 0;
                *(int *)(fp + 17) = 0;
                *(int *)(fp + 1) = 0;
            }
        }
    }
    {
        char *cc2 = GetCharacterClass(self);
        unsigned int *list = *(unsigned int **)(cc2 + 0x750);
        int pass;

        if (list != 0) {
            int n = dldCount(list);
            char *e = dldResolve(list);
            int i;

            sel = 0;
            flags = CTRL | *(unsigned long *)(d + 0x1C8);
            for (i = 0; i < n; i++, e += 0x10) {
                int r = CheckControlDef(self, cc2, d, e);

                if (checkScriptControlDef(flags, dldResolve((unsigned int *)(e + 4)), r,
                                          dldResolve((unsigned int *)(e + 8))) > 0) {
                    char *k = dldResolve((unsigned int *)(e + 8));

                    if (k != MotOriKind_TURN && k != MotOriKind_GLOBAL_XP && k != MotOriKind_GLOBAL_XM &&
                        k != MotOriKind_GLOBAL_ZP && k != MotOriKind_GLOBAL_ZM && k != MotOriKind_SLOPEHEAD_TURN &&
                        k != MotOriKind_WINDDIR && k != MotOriKind_WINDINVDIR && k != MotOriKind_ADD_ROOTPOS_OFFSET &&
                        k != MotOriKind_SLOPETAIL_TURN && k != MotOriKind_RADICON_TURN &&
                        k != MotOriKind_RADICON_TURN_INVERSE && k != MotOriKind_MOTPLAYSPEEDUP &&
                        k != MotOriKind_MOTPLAYSPEEDDOWN && k != MotOriKind_MOTPLAYSPEEDDOWN2 &&
                        k != MotOriKind_AIRRESIST_MOVE && k != MotOriKind_SLIP && k != MotOriKind_NOCLIMBABLESLIP &&
                        k != MotOriKind_SLIP && k != MotOriKind_CTRLCHANGE && k != MotOriKind_WALLAVOIDTURN &&
                        k != MotOriKind_WALLATTACKTURN) {
                        sel = k != MotOriKind_CURRENTOBJECTSELECTOR ? e : sel;
                    }
                }
            }
            if (ControlMode_HORSE_WALK == MODE || ControlMode_HORSE_TURN_WALK == MODE) {
                if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp) {
                    W(0x41FC) = 1;
                } else if (W(0x41FC) != 0) {
                    CTRL |= BIT(ScriptCtrlDef_SCRHorseShiftUp);
                }
            } else {
                W(0x41FC) = 0;
            }
            if (ControlMode_HORSE_RUN_N == MODE || ControlMode_HORSE_TURN_RUN_N == MODE) {
                if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp) {
                    W(0x41F8) = 1;
                } else if (W(0x41F8) != 0) {
                    CTRL |= BIT(ScriptCtrlDef_SCRHorseShiftUp);
                }
            } else {
                W(0x41F8) = 0;
            }
            pass = 0;
            if (W(0x4204) != 0) {
                char *pw = getPassageWork(w + 0x10, 0);

                if (pw != 0) {
                    char *ln = getLineDataByAreaIdx(w + 0x10, *(short *)(pw + 0x16), *(int *)(pw + 0x1C));

                    if (ln != 0) {
                        if (*(short *)(ln + 0x10) == 1 || *(short *)(ln + 0x12) == 1) {
                            pass = 1;
                        } else if (*(short *)(ln + 0x10) == 2 || *(short *)(ln + 0x12) == 2) {
                            pass = 2;
                        }
                    }
                }
            }
            if (*(int *)(lay + 0x124) != 0) {
                char *g = lay + 0xC0;

                if (ATTR(g) == 0x08000000 || pass == 1) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        func_0005A028(ccw, fp, sel, d, PRM[32]);
                        *(int *)(fp + 13) = 0;
                        W(0x41FC) = 0;
                        CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                        CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                    }
                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                    if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseDash) {
                        CTRL |= BIT(ScriptCtrlDef_SCRHorseNeigh);
                    }
                } else if (ATTR(g) == 0x0C000000 || pass == 2) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        func_0005A028(ccw, fp, sel, d, PRM[33]);
                        if (ControlMode_HORSE_RUN_N == MODE || ControlMode_HORSE_TURN_RUN_N == MODE ||
                            ControlMode_HORSE_RUN == MODE || ControlMode_HORSE_TURN_RUN == MODE) {
                            *(int *)(fp + 13) = 0;
                            W(0x41F8) = 0;
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                        }
                    }
                } else if (ATTR(g) == 0x10000000) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        func_0005A028(ccw, fp, sel, d, PRM[34]);
                    }
                }
                if ((ATTR(g) == 0x08000000 || ATTR(g) == 0x0C000000) && sel != 0) {
                    ScriptCtrlDef *k = (ScriptCtrlDef *)dldResolve((unsigned int *)(sel + 4));

                    if (k == ScriptCtrlDef_SCRDash) {
                        CTRL &= ~BIT(k);
                    }
                }
            }
            {
                if (keep != 0 || (self == *(int *)(cc + 0x960) && W(0x41F4) == 0)) {
                    fp[2] = turn;
                    WF(0x41EC) = turn;
                    W(0x4200) = 0;
                    return;
                }
                hitA = 0;
                hitB = 0;
                res = 0;
                running = 0;
                {
                    register int m asm("$5") = MODE;

                    if (IS_RUN(m))
                        running = 1;
                }
                GetMotionNodeQuaternionPos(quat, dir, self, *(int *)(cc + 0x378), 1);
                quatDir(dir, quat);
                if (dir[1] < 0.0f || PHMotionKind_HORSE_DASH_START == *(int *)(cc + 0x1C0)) {
                    dir[1] = 0.0f;
                    normalize(dir, dir);
                }
                cross(side, dir, YUnitVector);
                normalize(side, side);
                scale3(side, side, PRM[2]);
                side[3] = 0.0f;
                *(u_long128 *)start[0] = **(u_long128 **)(lay + 0x134);
                scale3(end[0], dir, PRM[6]);
                add3(end[0], end[0], *(void **)(lay + 0x134));
                end[0][3] = 1.0f;
                *(u_long128 *)start[1] = *(u_long128 *)start[0];
                *(u_long128 *)end[1] = *(u_long128 *)end[0];
                *(u_long128 *)start[2] = *(u_long128 *)start[0];
                *(u_long128 *)end[2] = *(u_long128 *)end[0];
                add4(start[1], start[1], side);
                add4(end[1], end[1], side);
                sub4(start[2], start[2], side);
                sub4(end[2], end[2], side);
                {
                    float half = PRM[6] * 0.5f;
                    float r = fsqrt(PRM[2] * PRM[2] + half * half);
                    float rad;
                    void *cb;
                    void *cb3;
                    int cnt;
                    int i;
                    int hit;
                    int hit3;

                    scale3(center, dir, half);
                    add3(center, center, start[0]);
                    rad = r * 1.05f;
                    center[3] = 1.0f;
                    cnt = collectObjs((char *)&gcGlobalVar + 0x234, objs, 32, center, rad);
                    cb = func_0005BA88;
                    cb3 = func_0005BA00;
                    for (i = 0; i < 3; i++) {
                        hit = 0;
                        if (cnt > 0) {
                            hit = ClipCollisionDirectCallBackObjAry(hit0, start[i], end[i], objs, cnt, 0, 0, 0,
                                                                    cb, 0);
                        } else if (cnt < 0) {
                            hit = ClipCollisionDirectCallBack(hit0, start[i], end[i], (char *)&gcGlobalVar + 0x234, 0, 0, 0,
                                                              cb, 0);
                        }
                        if (running && hit && (GetGeometryPointerCharColAttr(hit0) & 0x7C000000) == 0x04000000) {
                            float *pr;

                            GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(slope, hit0);
                            pr = PRM;
                            if (fabsf(GetTurnYAngleFromGlobalDir(slope, dir)) < pr[3]) {
                                hit = 0;
                            }
                        }
                        if (hit) {
                            hitA = i + 1;
                            break;
                        }
                    }
                    hit3 = ClipCollisionDirectCallBack(hit1, start[0], end[0], (char *)&gcGlobalVar + 0x234, 0, 0, 0,
                                                       cb3, 0);
                    if (running && hit3 && (GetGeometryPointerCharColAttr(hit1) & 0x7C000000) == 0x04000000) {
                        float *pr;

                        GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(slope, hit1);
                        pr = PRM;
                        if (fabsf(GetTurnYAngleFromGlobalDir(slope, dir)) < pr[3]) {
                            hit3 = 0;
                        }
                    }
                    ReconstructCollisionEdgeLinkDBVWallFinder(*(int *)(cc + 0xE40), cc + 0xE20);
                    for (i = 0; i < 3; i++) {
                        if (ClipEdgeLinkDBFinder(edge, start[i], end[i], *(int *)(cc + 0xE40), 3.0f) != 0) {
                            hitB = i + 1;
                            break;
                        }
                    }
                    if (hitA != 0 || hitB != 0 || hit3 != 0) {
                        int slip = 0;
                        int m;

                        if (hitA != 0 && ((nico_GetGeometryPointerAttr(hit0) & 0xF80000000L) == 0x200000000L ||
                                          (nico_GetGeometryPointerAttr(hit0) & 0xF80000000L) == 0xB80000000L)) {
                            slip = 1;
                        }
                        m = MODE;
                        if (ControlMode_HORSE_DEFAULT == m || ControlMode_HORSE_TURN == m) {
                            if (sel != 0 &&
                                (dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRAccel ||
                                 dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp ||
                                 dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseSuperShiftUp)) {
                                if (func_0005A750(self, hit0, edge, hitA, hitB, fp, d, sel, PRM[35], &dist, &ang) != 0) {
                                    *(int *)(fp + 13) = 0;
                                    *(int *)(fp + 14) = 0;
                                    *(int *)(fp + 15) = 0;
                                    *(int *)(fp + 16) = 0;
                                    *(int *)(fp + 17) = 0;
                                    res = 1;
                                    *(int *)(fp + 1) = 0;
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                                } else if (dist < PRM[39] && PRM[40] < fabsf(ang * 57.29578f)) {
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                }
                            }
                        } else if (ControlMode_HORSE_WALK == m || ControlMode_HORSE_TURN_WALK == m) {
                            if (slip != 0) {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[27], PRM[28],
                                                    PRM[29], PRM[30], PRM[31], d, &dist, &ang);
                            } else {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[14], PRM[15],
                                                    PRM[16], PRM[17], PRM[18], d, &dist, &ang);
                            }
                            if (sel != 0 &&
                                dldResolve((unsigned int *)(sel + 4)) != (char *)ScriptCtrlDef_SCRHorseDash &&
                                dldResolve((unsigned int *)(sel + 4)) != (char *)ScriptCtrlDef_SCRDash && res == 1 &&
                                dist < PRM[39] && PRM[40] < fabsf(ang * 57.29578f)) {
                                *(int *)(fp + 13) = 0;
                                *(int *)(fp + 14) = 0;
                                *(int *)(fp + 15) = 0;
                                *(int *)(fp + 16) = 0;
                                *(int *)(fp + 17) = 0;
                                *(int *)(fp + 1) = 0;
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                            }
                        } else if (ControlMode_HORSE_RUN_N == m || ControlMode_HORSE_TURN_RUN_N == m) {
                            if (slip != 0) {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[23], PRM[24], PRM[25],
                                                    PRM[26], PRM[31], d, &dist, &ang);
                            } else {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[10], PRM[11], PRM[12],
                                                    PRM[13], PRM[18], d, &dist, &ang);
                            }
                        } else if (ControlMode_HORSE_RUN == m || ControlMode_HORSE_TURN_RUN == m ||
                                   ControlMode_HORSE_RUN_STOP == m || ControlMode_HORSE_RUN_STOP_TURN == m) {
                            if (PHMotionKind_HORSE_DASH_START == *(int *)(cc + 0x1C0)) {
                                float *plane = 0;

                                if (hitB != 0) {
                                    plane = edge[1];
                                    *(u_long128 *)target = *(u_long128 *)edge[0];
                                } else if (hitA != 0) {
                                    *(u_long128 *)target = *(u_long128 *)hit0[4];
                                    plane = GetGeometryPointerSurfacePlane(hit0);
                                }
                                if (plane != 0) {
                                    float lim = *(float *)(cc + 0x400) * 57.29578f;

                                    if (lim <= fabsf(GetPlaneSlopeDegree(plane))) {
                                        float *pr;

                                        func_0005BD98(self, &tdist, &tang, target, plane);
                                        pr = PRM;
                                        if (tdist < pr[36]) {
                                            float a = pr[37] * 0.017453293f;
                                            float lo = a + -3.1415926f;

                                            if (tang <= lo || 3.1415926f - a <= tang) {
                                                int right = 0;

                                                if (fabsf(fp[2]) <= pr[0]) {
                                                    if (lo <= tang) {
                                                        right = 1;
                                                    }
                                                    if (right) {
                                                        CTRL |= BIT(ScriptCtrlDef_SCRFastR);
                                                        res = 1;
                                                    } else {
                                                        CTRL |= BIT(ScriptCtrlDef_SCRFastL);
                                                        res = 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            if (res != 0) {
                                goto done;
                            }
                            if (slip != 0) {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[19], PRM[20],
                                                    PRM[21], PRM[22], PRM[31], d, &dist, &ang);
                            } else {
                                res = func_0005BB30(self, hit0, edge, hit1, hitA, hitB, hit3, fp, PRM[6], PRM[7],
                                                    PRM[8], PRM[9], PRM[18], d, &dist, &ang);
                            }
                        }
                    }
                }
                if (res == 0) {
                    register float yaw asm("$f3") = WF(0x4224);

                    if (yaw != RO_0017D4AC) {
                        if (PRM[0] <= fabsf(cur = fp[2]) ||
                            (CTRL & (BIT(ScriptCtrlDef_SCRGoR) | BIT(ScriptCtrlDef_SCRGoL))) != 0) {
                            WF(0x4224) = RO_0017D4AC;
                            yaw = RO_0017D4AC;
                        }
                        if (yaw != RO_0017D4AC) {
                            float da;

                            quatDir(target, cc + 0x470);
                            target[1] = 0.0f;
                            normalize(target, target);
                            da = adjustAnglePI(WF(0x4224) - iosGetATan2fExact(target[0], target[2]));
                            if (((int (*)(int, float, float *, char *))func_0005A320)(self, da, fp, d) == 0) {
                                if (ControlMode_HORSE_TURN_WALK == MODE) {
                                    res = 3;
                                    CTRL |= BIT(ScriptCtrlDef_SCRGoF);
                                }
                            } else {
                                res = 3;
                            }
                        }
                    }
                }
                if (res != 0) {
                    goto done;
                }
                on = W(0x4200);
                if (on != 0) {
                    if (fabsf(WF(0x41EC)) < 0.3 || PRM[0] < fabsf(cur = fp[2])) {
                        W(0x4200) = 0;
                        on = 0;
                        cur = fp[2];
                    }
                }
                if (on == 0) {
                    fp[2] = turn;
                    cur = turn;
                }
                goto end;
            done:
                W(0x4200) = 1;
            }
        }
    }
    cur = fp[2];
end:
    WF(0x41EC) = cur;
}
