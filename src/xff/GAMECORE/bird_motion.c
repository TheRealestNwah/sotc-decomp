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

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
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
