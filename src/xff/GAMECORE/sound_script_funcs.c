#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The sound script's functions and conditions: active demos, sound playback and the player tests an event
 * script branches on. */
#include "port.h"
#include "common.h"

extern int *getSScriptWork();
extern void *getPlayerColCont2(void *);
extern void ColCont2_EventAttrReset(void *);
extern void activeDemoStandby(char *);
extern void activeDemoCancel(char *);
extern void activeDemoStart(char *);
extern char *bgmAutoStart(void *, int, void *, int);
extern void bgmStop(int, int, float);
extern int bgmScriptRecvSoundSignal(int);
extern int ColCont2_IsParentObj(void *, void *);
extern int ColCont2_IsEventColStatus(void *, EE_LONG, EE_LONG);
extern void *nico_GetPlayerCharacterRidingHorseObject(int);
extern char *GetLayoutClass(void *);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern int *DldSysUndefSymbol;

static void stopFinishedBgm(int a0, int a1, int a2, int a3, int no);

/* A script data reference: the table is h - (low 18 bits), the upper bits an element index. */
static inline int *dldTable(unsigned int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int *dldData(unsigned int *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void SCRFuncSoundResetPlayerAttrInfo(void)
{
    ColCont2_EventAttrReset(getPlayerColCont2(*(void **)getSScriptWork()));
}

void SCRFuncSoundSetDepth(void)
{
}

void SCRFuncActiveDemoStandby(void *a, int b, int c, int d, int e, int g, unsigned int *h)
{
    activeDemoStandby(dldResolve(h));
}

void SCRFuncActiveDemoCancel(void *a, int b, int c, int d, int e, int g, unsigned int *h)
{
    activeDemoCancel(dldResolve(h));
}

void SCRFuncActiveDemoStart(void *a, int b, int c, int d, int e, int g, unsigned int *h)
{
    activeDemoStart(dldResolve(h));
}

void SCRFuncSoundPlay(void *a, int b, int c, int d, int e, int f, unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *r = bgmAutoStart((t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0, 0, stopFinishedBgm, 0);
    *(char **)(r + 0x30) = r;
}

static void stopFinishedBgm(int a0, int a1, int a2, int a3, int no)
{
    bgmStop(no, 0, 100.0f);
}

int SCRConditionSoundSignal(int a, int b, int c, int d)
{
    return bgmScriptRecvSoundSignal(b);
}

int SCRSoundConditionPlayerParentColAttr(void *actor, int a1, int a2, int a3, EE_LONG type, EE_LONG val, int a6,
                                         unsigned int *h)
{
    int *w = getSScriptWork(actor);
    int *t = dldTable(h);
    void *o = (t != 0 && t != DldSysUndefSymbol) ? (void *)t[4] : 0;
    int ok;

    if (*w == 0)
        return 0;
    if (o != 0) {
        ok = 0;
        if (ColCont2_IsParentObj(getPlayerColCont2(*w), o))
            ok = 1;
    } else
        ok = dldTable(h) == 0;
    if (!ok)
        return 0;
    return ColCont2_IsEventColStatus(getPlayerColCont2(*w), type, val) != 0;
}

int SCREventConditionPlayerRidingHorse(void *actor)
{
    int p = *getSScriptWork(actor);
    if (p == 0)
        return 0;
    return nico_GetPlayerCharacterRidingHorseObject(p) != 0;
}

int SCREventConditionOverDistanceToPlayerWorldXZ(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                                 unsigned int *h, float dist)
{
    int *w = getSScriptWork(actor);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
    float d;

    if (*w == 0 || o == 0)
        return 0;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(*(float **)(GetLayoutClass((void *)o[2]) + 0x134));
        EeReg o2 = EE_REG(*(float **)(w[1] + 0x134));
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
                         : "r"(*(float **)(GetLayoutClass((void *)o[2]) + 0x134)), "r"(*(float **)(w[1] + 0x134))
                         : "$2");
#endif
    return dist <= d;
}

int SCREventConditionLessDistanceToPlayerWorldXZ(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                                 unsigned int *h, float dist)
{
    int *w = getSScriptWork(actor);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
    float d;

    if (*w == 0 || o == 0 || o[2] == 0)
        return 0;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(*(float **)(GetLayoutClass((void *)o[2]) + 0x134));
        EeReg o2 = EE_REG(*(float **)(w[1] + 0x134));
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
                         : "r"(*(float **)(GetLayoutClass((void *)o[2]) + 0x134)), "r"(*(float **)(w[1] + 0x134))
                         : "$2");
#endif
    return d <= dist;
}

int SCREventConditionVolumeCheckByGameObj(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                          unsigned int *h, unsigned int *vh)
{
    char work[0x60];
    s128 pos;
    int *w = getSScriptWork(actor);
    int *o = dldData(h);

    pos = **(s128 **)((char *)w[1] + 0x134);
    if (o != 0) {
        void *vol = (void *)o[2];

        if (vol != 0 && dldResolve(vh) != 0 && CheckPositionInsideOfJudgeVolumeObject(work, vol, vh, &pos) != 0)
            return 1;
    }
    return 0;
}
