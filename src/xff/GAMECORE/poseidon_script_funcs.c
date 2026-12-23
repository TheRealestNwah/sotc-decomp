#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Poseidon's layout script functions and conditions: revolution, miss attacks, terrace log, anger, damage time and
 * the tooth texture animations. */

typedef union {
    float value;
    int bits;
} TimerValue;

extern char *GetSCRCharaAIWorkPtr(void *);
extern void *SCRGetFirstObj(void *);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void bootTexAlphaAnim(void *, void *, float, float);
extern unsigned char gcGlobalVar[];
extern int *DldSysUndefSymbol;
extern int D_0017AF10[];
extern int D_0017AF28[];
extern int D_0017AF40[];

void SCRFuncPoseidonResetRevolutionDirection(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41C8) = 0;
}

int SCRConditionPoseidonGetRevolutionRayChack(void *actor)
{
    return *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41B0);
}

void SCRFuncPoseidonMissAttackInit(void *actor, int value)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41C4) = value;
}

void SCRFuncPoseidonMissAttackAdd(void *actor)
{
    char *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    *(int *)(temp_v0 + 0x41C4) = (int) (*(int *)(temp_v0 + 0x41C4) - 1);
}

int SCRConditionPoseidonMissAttackCheck(void *actor)
{
    return *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41C4) < 1;
}

void SCRFuncPoseidonSetPlayerTerrLog(void *actor, int value)
{
    char *w = GetSCRCharaAIWorkPtr(actor);

    if ((unsigned int)(value - 1) < 2U)
        *(int *)(w + 0x41CC) = value;
}

void SCRFuncPoseidonResetPlayerTerrLog(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41CC) = 0;
}

int SCRConditionPoseidonGetPlayerTerrLog(void *a, int n)
{
    char *w = GetSCRCharaAIWorkPtr(a);
    if (n == 1)
        return *(int *)(w + 0x41CC) == 1;
    if (n == 2)
        return *(int *)(w + 0x41CC) == 2;
    return 0;
}

void SCRFuncPoseidonAngryCountAdd(void *actor)
{
    char *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    *(int *)(temp_v0 + 0x41D0) = (int) (*(int *)(temp_v0 + 0x41D0) + 1);
}

void SCRFuncPoseidonAngryCountInit(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41D0) = 0;
}

int SCRConditionPoseidonAngryCountChack(int a, int n)
{
    return *(int *)(GetSCRCharaAIWorkPtr((void *)a) + 0x41D0) < n;
}

int SCRConditionPoseidonDamageCoreTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= *(float *)(GetSCRCharaAIWorkPtr(actor) + 0x41D8))) {
        var_v0 = 0;
    }
    return var_v0;
}

void SCRConditionPoseidonDamageFlagSet(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41BC) = 1;
}

void SCRConditionPoseidonDamageFlagReset(void *actor)
{
    char *w = (GetSCRCharaAIWorkPtr(actor));

    *(int *)(w + 0x41BC) = 0;
    *(int *)(w + 0x41D8) = 0;
}

void SCRConditionPoseidonDamageCoreTimeMain(void *actor)
{
    char *temp_v0;

    temp_v0 = GetSCRCharaAIWorkPtr(actor);
    if (*(int *)(temp_v0 + 0x41BC) != 0) {
        *(float *)(temp_v0 + 0x41D8) = (float) (*(float *)(temp_v0 + 0x41D8) + (*(float *)(gcGlobalVar + 0x180)));
    }
}

int SCRConditionPoseidonLessDistanceToGameobjWolrdXZ(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                                     unsigned int *h, float dist)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
    char *cp = GetLayoutClass(SCRGetFirstObj(gcGlobalVar + 0x2B0));
    float d;

    if (o == 0 || o[2] == 0 || GetCharacterClass((void *)o[2]) == 0)
        return 0;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(*(float **)(GetLayoutClass((void *)o[2]) + 0x134));
        EeReg o2 = EE_REG(*(float **)(cp + 0x134));
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[0]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(*(float **)(GetLayoutClass((void *)o[2]) + 0x134)), "r"(*(float **)(cp + 0x134))
                         : "$2");
#endif
    return d <= dist;
}

void SCRFuncPoseidonAngryMain(void *actor, int threshold, float timeout)
{
    float elapsed;
    char *work;

    work = GetSCRCharaAIWorkPtr(actor);
    if (*(int *)(work + 0x41D0) >= threshold) {
        elapsed = ((TimerValue *)(work + 0x41DC))->value
                  + *(float *)(gcGlobalVar + 0x180);
        ((TimerValue *)(work + 0x41DC))->value = elapsed;
        if (timeout <= elapsed) {
            *(volatile int *)(work + 0x41D0) = 0;
            ((volatile TimerValue *)(work + 0x41DC))->bits = 0;
        }
    }
}

static inline int texAnimEnd(unsigned int *f, unsigned int on, unsigned int end)
{
    if ((*f & end) != end) {
        if ((*f & on) == on)
            *f ^= on;
        *f |= end;
        return 1;
    }
    return 0;
}

void SCRFuncPoseidonToothMiLTexAnimStrat(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 0x20, 0x10))
        bootTexAlphaAnim(a, D_0017AF10, 1.0f, 0.05f);
}

void SCRFuncPoseidonToothMiLTexAnimEnd(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 0x10, 0x20))
        bootTexAlphaAnim(a, D_0017AF10, 0.0f, -0.05f);
}

void SCRFuncPoseidonToothMiFTexAnimStrat(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 2, 1))
        bootTexAlphaAnim(a, D_0017AF28, 1.0f, 0.05f);
}

void SCRFuncPoseidonToothMiFTexAnimEnd(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 1, 2))
        bootTexAlphaAnim(a, D_0017AF28, 0.0f, -0.05f);
}

void SCRFuncPoseidonToothMiRTexAnimStrat(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 8, 4))
        bootTexAlphaAnim(a, D_0017AF40, 1.0f, 0.05f);
}

void SCRFuncPoseidonToothMiRTexAnimEnd(void *a)
{
    if (texAnimEnd((unsigned int *)(GetSCRCharaAIWorkPtr(a) + 0x41D4), 4, 8))
        bootTexAlphaAnim(a, D_0017AF40, 0.0f, -0.05f);
}
