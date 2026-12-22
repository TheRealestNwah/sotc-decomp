typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    int f0;
    int status;
} ScriptDef;

extern Vec4 ZUnitVector;
extern Vec4 ZUnitVectorInv;
extern ScriptDef *ScriptCtrlDef_SCRGoL;
extern ScriptDef *ScriptCtrlDef_SCRGoR;
extern int isysGetThisSubThread(void);
extern int AI_CheckHorseParent(int);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern char *GetLayoutClass(int);
extern void AI_GetHitPosPerpendicular(void *, void *, void *, void *, int);
extern float iosGetRandom(void);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void SCRCharaTurnDirectInput(int, float);
extern void func_000B0160(char *, void *, int, float);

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

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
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

/* Picks the next turn (5 none, 6 left, 7 right) once the timer passes the current one's length. */
#define chooseTurn(s, time, left, right) \
    { \
        float r = iosGetRandom(); \
        if (F(s, 0x12C) < F(s, 0x130)) { \
            if (r < left) \
                I(s, 0x19C) = 6; \
            else if (r < right) \
                I(s, 0x19C) = 7; \
            else \
                I(s, 0x19C) = 5; \
            F(s, 0x12C) = time; \
            F(s, 0x130) = 0.0f; \
        } \
    }

/* Steers a rider's mount away from its target: decides on a turn from the distance, the direction and the horse. */
static void func_000B0350(char *s)
{
    Vec4 d;
    Vec4 from;
    Vec4 ahead;
    Vec4 hit;
    Vec4 local;
    int me = isysGetThisSubThread();
    float ratio;
    float len;
    float dot;
    char *target;
    char *mine;

    I(s, 0x1A0) = 0x28;
    if (AI_CheckHorseParent(I(s, 0x44)))
        ratio = AI_GetInterRatioOutCut(F(s, 0x140), 0.0f, 1.0f, 1.0f, 1.1f);
    else
        ratio = AI_GetInterRatioOutCut(F(s, 0x140), 3.0f, 10.0f, 1.0f, 1.1f);
    if (F(s, 0x200) < ratio)
        F(s, 0x200) = ratio;
    target = GetLayoutClass(I(s, 0x44));
    mine = GetLayoutClass(me);
    {
        void *q = P(target, 0x13C);

        rotateTo(&ahead, &ZUnitVector, q);
    }
    vadd3(&ahead, P(target, 0x134), &ahead);
    from.q = *(s128 *)P(target, 0x134);
    AI_GetHitPosPerpendicular(&hit, P(mine, 0x134), &from, &ahead, 0);
    vsub3(&d, &hit, P(mine, 0x134));
    len = vlen(&d);
    if (len > 0.0001f)
        vscale4(&d, &d, 1.0f / len);
    else
        d.q = ZUnitVector.q;
    rotateTo(&local, &d, s + 0x180);
    local.f[1] = 0.0f;
    normalize(&local);
    dot = vdot(&ZUnitVectorInv, &local);
    if (len < 0.1f)
        dot = -1.0f;
    if (AI_CheckHorseParent(I(s, 0x44)) && F(s, 0x140) > 3.0f) {
        if (F(s, 0x9C) > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (F(s, 0x90) < 5.0f) {
        if (dot > 0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else if (dot > -0.5f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, (dot + 1.0f) * 0.5f);
        }
    } else if (F(s, 0x90) < 10.0f) {
        if (dot >= 0.0f) {
            chooseTurn(s, 0.0f, 0.5f, 1.0f);
            func_000B0160(s, &d, 13, 1.0f);
        } else {
            I(s, 0x19C) = 5;
            F(s, 0x204) = 0.0f;
            F(s, 0x12C) = 0.0f;
        }
    } else {
        float time = iosGetRandom();

        chooseTurn(s, time, 0.2f, 0.4f);
        switch (I(s, 0x19C)) {
        case 5:
            F(s, 0x204) = 0.0f;
            break;
        case 7:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoR->status);
            F(s, 0x204) = F(s, 0x1A4) * 0.25f;
            SCRCharaTurnDirectInput(me, F(s, 0x204));
            break;
        case 6:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGoL->status);
            F(s, 0x204) = F(s, 0x1A4) * -0.25f;
            SCRCharaTurnDirectInput(me, F(s, 0x204));
            break;
        }
    }
}
