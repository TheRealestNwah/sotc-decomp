#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "gamecore/bird_motion.h"
#include "gamecore/script_main.h"

extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *));
extern char *getPointDataFromEvent(char *, int, int *);
extern void setAttainmentPos(void *, void *);
extern BirdLayout *GetLayoutClass(void *);
extern void _SCRStartLWS(void *, int, int, int *);

static void birdStartBreathShiftCallBack(void *obj);
static void birdStopBreathShiftCallBack(void *obj);
static void birdStartFlapShiftCallBack(void *obj);

void SCRBirdStartBreath(void *character)
{
    RequestCharacterMotionShiftFunc(character, birdStartBreathShiftCallBack);
}

void SCRBirdStopBreath(void *character)
{
    RequestCharacterMotionShiftFunc(character, birdStopBreathShiftCallBack);
}

void SCRBirdStartFlap(void *character)
{
    RequestCharacterMotionShiftFunc(character, birdStartFlapShiftCallBack);
}

static inline float distXZ2(char *a, char *b)
{
    float d;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
#endif
    return d;
}

void SCRFuncBirdSetAttainNearPosForPathData(void *obj, int ev0, int ev1)
{
    char *pt[2];
    int idx[2];
    char *w = GetSCRCharaAIWorkPtr(obj);
    BirdLayout *lc = GetLayoutClass(obj);
    char *pos;

    pt[0] = getPointDataFromEvent(w + 0x10, ev0, &idx[0]);
    pt[1] = getPointDataFromEvent(w + 0x10, ev1, &idx[1]);
    if (pt[0] == 0)
        return;
    if (pt[1] == 0) {
        setAttainmentPos(w + 0x10, pt[0]);
        return;
    }
    pos = lc->position;
    if (distXZ2(pt[0], pos) < distXZ2(pt[1], pos))
        setAttainmentPos(w + 0x10, pt[0]);
    else
        setAttainmentPos(w + 0x10, pt[1]);
}

int SCRConditionBirdPassingEachOther(void *actor)
{
    BirdMotionWork *work = GetSCRCharaAIWorkPtr(actor);
    int result = 1;

    if (!(work->previousDistance < work->distance))
        result = 0;
    return result;
}

int SCRConditionBirdBeginningApproaching(void *actor)
{
    BirdMotionWork *work = GetSCRCharaAIWorkPtr(actor);
    int result = 1;

    if (!(work->previousDistance > work->distance))
        result = 0;
    return result;
}

void SCRFuncBirdSetAttainFarPosForPathData(void *obj, int ev0, int ev1)
{
    char *work = GetSCRCharaAIWorkPtr(obj);
    char *w;
    BirdLayout *lc = GetLayoutClass(obj);
    char *p[2];
    int tmp[2];

    w = work + 0x10;
    p[0] = getPointDataFromEvent(w, ev0, &tmp[0]);
    p[1] = getPointDataFromEvent(w, ev1, &tmp[1]);
    if (p[0]) {
        if (!p[1]) {
            setAttainmentPos(w, p[0]);
        } else {
            char *me = lc->position;
            float d0 = distXZ2(p[0], me);
            float d1 = distXZ2(p[1], me);
            if (d1 < d0)
                setAttainmentPos(w, p[0]);
            else
                setAttainmentPos(w, p[1]);
        }
    }
}

static void birdStartBreathShiftCallBack(void *obj)
{
    BirdMotionWork *work = GetSCRCharaAIWorkPtr(obj);

    _SCRStartLWS(work->lws, -1, 4, 0);
}

static void birdStopBreathShiftCallBack(void *obj)
{
    BirdMotionWork *work = GetSCRCharaAIWorkPtr(obj);

    _SCRStartLWS(work->lws, -1, 1, 0);
}

static void birdStartFlapShiftCallBack(void *obj)
{
}
