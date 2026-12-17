typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { char pad[0x190]; float dt; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern Vec4 ZeroVector;
extern char *ScriptCtrlDef_SCRFly;
extern char *ScriptCtrlDef_SCRStop;
extern char *ScriptCtrlDef_SCRDeath;
extern void *isysGetThisSubThread(void);
extern void scrRunM(int);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void SetLayoutObjAccessSwitch(void *, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void SCRCharaTurnDirectInput(void *, float);
extern void Kite_ResetEventFrameCheck(void *);
extern void AI_UpdateLeaderPathWork(int, void *);
extern void setDataHeaderFromAreaIdx(int);
extern void AI_UpdateChildPathWork(void *);
extern void func_0009D788(char *);
extern void func_0009DB78(char *);
extern void func_0009C2F0(char *);
extern void func_0009C4D8(char *);
extern void func_0009C820(char *, int);
extern void func_0009CC50(char *);
extern void func_0009CD78(char *, char *);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern int AI_UpdateVelocity(float *, float, float);
extern float AI_GetVelocity2(float, float, float, float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void AI_OptFloatFrameSample(void *, void *);

#define I(x) (*(int *)(o + (x)))
#define F(x) (*(float *)(o + (x)))
#define DT (gcGlobalVar.dt)

static inline void quatRotateVector(Vec4 *out, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *vec asm("$2") = vec0;
    register Vec4 *quat asm("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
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
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void vadd3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vscale4(Vec4 *out, Vec4 *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}
static inline void quatMul(Vec4 *dst, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
}

static inline void waitFrame(GcGlobal *g)
{
    while (1.0f <= g->dt)
        scrRunM(1);
}

#ifdef NONMATCHING /* Parked: 9 diffs. Small bat AI main loop: waits for the frame, updates the path work, the AI helpers and the collision flag, runs the per-state step, sets the script control status and integrates the velocity. Needs -fno-strict-aliasing. Remaining: stack slots of the hoisted o+0x228/o+0x14 pointers (0x3C/0x40 swapped) and the 0x1B4 switch splitting at 9 instead of 10. A 30-minute permuter run found nothing better. */
static void func_0009E060(char *o0)
{
    register char *o asm("$17") = o0;
    Vec4 q;
    Vec4 a;
    Vec4 b;
    void *th;
    void *t;
    char *l;
    char *c;
    int f;
    int v;
    int m;
    float s;
    char *pa0;
    char *p590;
    char *p224;
    char *p228;

    th = isysGetThisSubThread();
    pa0 = o + 0xA0;
    p590 = o + 0x590;
    p224 = o + 0x224;
    p228 = o + 0x228;
    for (;;) {
        while (1.0f <= gcGlobalVar.dt)
            scrRunM(1);
        if ((*(float **)(GetLayoutClass(th) + 0x134))[1] < -1000.0f) {
            SetLayoutObjAccessSwitch(th, 0);
            for (;;)
                scrRunM(1);
        }
        t = isysGetThisSubThread();
        CharaCtrlResetAllScriptCtrlStatus(t);
        SCRCharaTurnDirectInput(t, 0.0f);
        Kite_ResetEventFrameCheck(p590);
        {
        int f1 = 0;
        if (I(0x2C) != 0 && (I(0x1AC) == 8 || I(0x500) == I(0x520)))
            f1 = 1;
        if (f1)
            AI_UpdateLeaderPathWork(I(0x278), o + 0x280);
        else if (I(0x278) != 0)
            setDataHeaderFromAreaIdx(I(0x278));
        }
        {
        int f2 = 0;
        if (I(0x2C) == 0 && (I(0x1AC) == 8 || I(0x500) == I(0x520)))
            f2 = 1;
        if (f2)
            AI_UpdateChildPathWork(o + 0x280);
        }
        func_0009D788(o);
        func_0009DB78(o);
        func_0009C2F0(o);
        func_0009C4D8(o);
        func_0009C820(o, 0);
        {
            void *t2 = isysGetThisSubThread();
            int k;
            v = I(0x19C);
            if (v == 4)
                f = 1;
            else if (v == 5)
                f = 1;
            else {
                k = I(0x1AC);
                if ((unsigned)(k - 1) < 3)
                    f = v != 0;
                else if (k == 6)
                    f = I(0x26C) != 0;
                else
                    f = 0;
            }
            SetCharacterObjCollisionProcFlag(t2, f);
        }
        switch (I(0x19C)) {
        case 0:
            if (I(0x1A4) == 1)
                I(0x1B4) = 9;
            break;
        case 1:
            AI_UpdateVelocity((float *)(o + 0x220), F(0x210), *(float *)(*(char **)(o + 0x20) + 0x10));
            AI_UpdateVelocity((float *)(p224), F(0x214), *(float *)(*(char **)(o + 0x20) + 0x10));
            AI_UpdateVelocity((float *)(p228), F(0x218), *(float *)(*(char **)(o + 0x20) + 0x10));
            if (I(0x1A4) == 2)
                I(0x1B4) = 9;
            break;
        case 2:
            func_0009CC50(o);
            if (I(0x1A4) == 3)
                I(0x1B4) = 9;
            break;
        case 3:
            func_0009CD78(o, pa0);
            if (I(0x1A4) == 4)
                I(0x1B4) = 9;
            break;
        case 4:
            if (F(0x1BC) <= F(0x1B8)) {
                l = GetLayoutClass(isysGetThisSubThread());
                s = AI_GetVelocity2(F(0x264), F(0x268), 0.0f, F(0x1BC));
                SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(s * DT * 32768.0f / 3.1415926f), o + 0x250);
                quatMul(*(Vec4 **)(l + 0x13C), &q, *(Vec4 **)(l + 0x13C));
            }
            I(0x234) = 0;
            ((Vec4 *)(o + 0x220))->q = ZeroVector.q;
            if (I(0x1A4) == 0)
                I(0x1B4) = 10;
            break;
        case 5:
            I(0x1B4) = 11;
            break;
        case 6:
            I(0x1B4) = 7;
            break;
        }
        switch (I(0x1B4)) {
        case 9:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRFly + 4));
            break;
        case 10:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRStop + 4));
            break;
        case 11:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRDeath + 4));
            break;
        }
        if (I(0x19C) < 5) {
            l = GetLayoutClass(th);
            {
            Vec4 *cv = (Vec4 *)(GetCharacterClass(th) + 0x9E0);
            vscale4(&a, (Vec4 *)(o + 0x220), DT);
            quatRotateVector(&b, *(Vec4 **)(l + 0x13C), cv);
            }
            vadd3(&a, &a, &b);
            vadd3(*(Vec4 **)(l + 0x134), *(Vec4 **)(l + 0x134), &a);
        }
        t = isysGetThisSubThread();
        c = GetCharacterClass(t);
        AI_OptFloatFrameSample(t, o + 0x14);
        if (I(0x19C) == 5) {
            SetCharacterObjCollisionProcFlag(t, 1);
            c[0x53B] = 0;
        } else {
            SetCharacterObjCollisionProcFlag(t, 0);
            c[0x53B] = 1;
        }
        I(0x198) = I(0x19C);
        I(0x1A0) = I(0x1A4);
        I(0x194) = I(0x190);
        I(0x1A8) = I(0x1AC);
        F(0x1BC) += DT;
        F(0x1C4) += DT;
        F(0x1CC) += DT;
        F(0x1D0) += DT;
        isysGetThisSubThread();
        scrRunM(1);
    }
}
#endif
