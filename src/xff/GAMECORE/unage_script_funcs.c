#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The Unage boss's script functions: its attack position and the time the boss has not been parented. */

#include "port.h"

extern char *GetSCRCharaAIWorkPtr(void *);
extern void *getSCRDataCtrlWork(void *);
extern void setAttainmentPosAndDir(void *, float *, float *);
extern void setAttainmentPosAndDirPosAndLock(void *, float *, float *);
extern void setAttainmentPos(void *, float *);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsColStatus(void *, EE_LONG, EE_LONG);
extern char gcGlobalVar[];

void SCRFuncUnageSetAttackPos(void *actor, int idx)
{
    char *ai = GetSCRCharaAIWorkPtr(actor);
    void *data = getSCRDataCtrlWork(actor);
    float d[4] __attribute__((aligned(16)));

    if (idx < 5) {
        if ((unsigned int)idx < 2) {
            setAttainmentPosAndDir(data, (float *)(ai + 0x5AD0 + idx * 16), (float *)(ai + 0x5B20));
        } else if (idx == 2) {
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(d);
                EeReg o1 = EE_REG(ai + 0x5AF0);
                EeReg o2 = EE_REG(ai + 0x5AE0);
                vu0_load(5, EE_ADDR(o1, 0x0));
                vu0_load(6, EE_ADDR(o2, 0x0));
                vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                vu0_store(EE_ADDR(o0, 0x0), 7);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(d), "r"(ai + 0x5AF0), "r"(ai + 0x5AE0) : "memory");
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(d);
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
                vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
                vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
                vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
                vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
                vu0_store(EE_ADDR(o0, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(d) : "memory");
#endif
            d[3] = 1.0f;
            setAttainmentPosAndDirPosAndLock(data, (float *)(ai + 0x5AF0), d);
        } else {
            setAttainmentPos(data, (float *)(ai + 0x5AD0 + idx * 16));
        }
    }
}

void SCRFuncUnageIncTblIdx(void *actor)
{
    char *w;

    w = GetSCRCharaAIWorkPtr(actor);
    *(int *)(w + 0x5ACC) = (*(int *)(w + 0x5ACC) + 0x11) & 0x1F;
}

void SCRFuncUnageInitBossNotParentTime(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x5B30) = 0;
}

void SCRFuncUnageMainBossNotParentTime(void *a)
{
    char *w = GetSCRCharaAIWorkPtr(a);
    if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(getSCRDataCtrlWork(a) + 0x4078)), 1, 1))
        *(float *)(w + 0x5B30) = 0.0f;
    else
        *(float *)(w + 0x5B30) += *(float *)(gcGlobalVar + 0x180);
}

int SCRConditionUnageBossNotParentTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 < *(float *)(GetSCRCharaAIWorkPtr(actor) + 0x5B30))) {
        var_v0 = 0;
    }
    return var_v0;
}
