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
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(d), "r"(ai + 0x5AF0), "r"(ai + 0x5AE0) : "memory");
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
