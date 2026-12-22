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
extern Vec4 ZeroVector;
extern ScriptDef *ScriptCtrlDef_SCRJump;
extern ScriptDef *ScriptCtrlDef_SCRFlapWing;
extern ScriptDef *ScriptCtrlDef_SCRFly;
extern ScriptDef *ScriptCtrlDef_SCRGlide;
extern ScriptDef *ScriptCtrlDef_SCRStop;
extern int isysGetThisSubThread(void);
extern void scrRunM(int);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void SCRCharaTurnDirectInput(int, float);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(int, float);
extern int AI_UpdateVelocity(void *, float, float);
extern int AI_CheckViewInCameraClipVolume(void *, void *);
extern int iosgluGetCameraContext(void);
extern float GetScreenRadius(int, void *, float);
extern void func_000AAC20(char *, float, float, float);
extern void func_000AAF70(char *);
extern void func_000AB220(char *);
extern void func_000AB330(char *, int);
extern void func_000AB478(char *, void *);
extern void func_000AB7C8(char *, void *);
extern void func_000ABA50(char *, void *);
extern void func_000ABC40(char *, void *);
extern void func_000ABE28(char *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))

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

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

/* Starts the take-off motion at the speed that moves it in one frame. */
static inline void takeOff(char *w)
{
    char *character = GetCharacterClass(isysGetThisSubThread());
    float dt = gcGlobalVar.delta;
    Vec4 step;

    dt = dt == 0.0f ? 0.03f : dt;
    vscale4(&step, character + 0x9E0, 1.0f / dt);
    Q(w, 0x2F0) = step.q;
    Q(w, 0x300) = ZeroVector.q;
    I(w, 0x26C) = 9;
    F(w, 0x2C4) = 1.0f;
    AI_UpdateVelocity(w + 0x310, 0.0f, 1.0f);
}

/* Skips the detailed motion for kites that are off screen or small on it. */
static inline void updateView(char *w)
{
    int me = isysGetThisSubThread();
    char *character = GetCharacterClass(me);
    char *layout = GetLayoutClass(me);
    Vec4 screen;

    I(w, 0x14) = AI_CheckViewInCameraClipVolume(&screen, P(layout, 0x134));
    if (I(w, 0x14) && !(GetScreenRadius(iosgluGetCameraContext(), P(layout, 0x134), 1.0f) < 30.0f))
        character[0x53A] = 0;
    else
        character[0x53A] = 1;
    character[0x53B] = 1;
}

static inline float remap(float x, float from0, float to0, float to1, float from1)
{
    float y = (x - from0) * (to1 - to0) / (from1 - from0) + to0;

    if (y < to0)
        y = to0;
    if (to1 < y)
        y = to1;
    return y;
}

/* Moves the kite by its velocity and drift, limited sideways and forwards, plus the motion's own step. */
static inline void applyMove(char *w, int me, void *velocity, void *drift)
{
    Vec4 v;
    Vec4 step;
    Vec4 walk;
    float x;
    char *motion;
    char *layout;

    func_000AAC20(w, (F(w, 0x310) + F(w, 0x2C0)) * F(w, 0x2D4), F(w, 0x318), 2.0f);
    motion = GetCharacterClass(me) + 0x9E0;
    layout = GetLayoutClass(isysGetThisSubThread());
    rotateTo(&v, drift, w + 0x2B0);
    vadd3(&step, velocity, &v);
    if (step.f[0] < 0.0f ? step.f[0] < -1.0f : step.f[0] > 1.0f)
        step.f[0] = step.f[0] < 0.0f ? -1.0f : 1.0f;
    x = step.f[2];
    if (x < 0.0f) {
        x = 0.0f;
        step.f[2] = x;
    }
    if (x > 12.0f)
        step.f[2] = 12.0f;
    rotateTo(&step, &step, w + 0x2A0);
    rotateTo(&walk, motion, w + 0x2A0);
    vscale4(&step, &step, gcGlobalVar.delta);
    vadd3(&step, &step, &walk);
    vadd3(P(layout, 0x134), P(layout, 0x134), &step);
}

/* Main loop of the small kite. */
static void func_000AC1C0(char *w)
{
    int me = isysGetThisSubThread();

    for (;;) {
        while (1.0f <= gcGlobalVar.delta)
            scrRunM(1);
        {
            int th = isysGetThisSubThread();

            CharaCtrlResetAllScriptCtrlStatus(th);
            SCRCharaTurnDirectInput(th, 0.0f);
        }
        func_000ABE28(w);
        func_000AAF70(w);
        func_000AB220(w);
        func_000AB330(w, 0);
        switch (I(w, 0x25C)) {
        case 0:
            if (I(w, 0x264) == 1)
                I(w, 0x26C) = 8;
            break;
        case 1:
            takeOff(w);
            break;
        case 2:
            func_000AB7C8(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            func_000AB478(w, w + 0x160);
            if (I(w, 0x264) == 3)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 4)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 10;
            break;
        case 3:
            func_000ABA50(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            func_000AB478(w, w + 0x160);
            if (I(w, 0x264) == 2)
                I(w, 0x26C) = 10;
            else if (I(w, 0x264) == 4)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 11;
            break;
        case 4:
            func_000ABC40(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            func_000AB478(w, w + 0x160);
            if (I(w, 0x264) == 2)
                I(w, 0x26C) = 10;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 11;
            break;
        case 5:
        case 6:
            func_000AB7C8(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            I(w, 0x26C) = 10;
            break;
        default:
            I(w, 0x26C) = 10;
            break;
        }
        switch (I(w, 0x26C)) {
        case 7:
            break;
        case 8:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRJump->status);
            break;
        case 9:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRFlapWing->status);
            break;
        case 10:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRFly->status);
            break;
        case 11:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGlide->status);
            break;
        case 12:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStop->status);
            break;
        }
        {
            updateView(w);
        }
        {
            float rate = F(w, 0x2C4);

            if (rate < 0.1f)
                rate = 0.1f;
            SCRSetCharaMotionPlaySpeedRatioDirect(me, rate);
        }
        {
            float value = F(w, 0x2CC);
            char *edit = P(w, 0x34);

            F(w, 0x2D4) = remap(value, F(edit, 0x28), F(edit, 0x38), F(edit, 0x3C), F(edit, 0x2C));
        }
        applyMove(w, me, w + 0x2F0, w + 0x300);
        I(w, 0x258) = I(w, 0x25C);
        I(w, 0x260) = I(w, 0x264);
        I(w, 0x254) = I(w, 0x250);
        F(w, 0x280) += gcGlobalVar.delta;
        F(w, 0x284) += gcGlobalVar.delta;
        F(w, 0x288) += gcGlobalVar.delta;
        F(w, 0x28C) += gcGlobalVar.delta;
        isysGetThisSubThread();
        scrRunM(1);
    }
}
