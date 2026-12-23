/* The GAMECORE motion speed control Source group (MotSpdCtrl_Init .. MotSpdCtrl_Reset). */

#include "object_class.h"
#include "gamecore/motspdctrl.h"

#ifdef TARGET_PC
#define PORT_MotSpdCtrl_StartExt_1(a0, a1, a2, a3, a4) ((int (*)(int, int, float))MotSpdCtrl_StartExt)(a0, a1, a4)
#else
#define PORT_MotSpdCtrl_StartExt_1 ((int (*)(int, int, int, int, float))MotSpdCtrl_StartExt)
#endif

extern char *GetCharacterClass(void *);

void MotSpdCtrl_Init(char *p, int a)
{
    MotSpdCtrl_Reset(p);
    *(int *)&((MotSpd *)p)->rate = a;
}

int MotSpdCtrl_Start(int a, int b, int c, int d)
{
    return PORT_MotSpdCtrl_StartExt_1(a, b, c, d, 1.0f);
}

int MotSpdCtrl_StartExt(MotSpd *m, void *obj, float spd)
{
    if (m->rate == 0)
        return 0;
    m->spd = spd;
    if (m->rate[1] == 0.0f && m->rate[2] == 0.0f)
        return 0;
    if (m->active == 0) {
        m->active = 1;
        m->start = ((ObjCharacter *)GetCharacterClass(obj))->motionSpeed;
        m->rot = 6.283185307179586f;
        m->dir = 0;
        return 1;
    }
    m->dir = 1;
    m->rot = 6.283185307179586f;
    m->end = ((ObjCharacter *)GetCharacterClass(obj))->motionSpeed;
    return 0;
}

void MotSpdCtrl_Reset(char *p)
{
    ((MotSpd *)p)->active = 0;
    *(int *)&((MotSpd *)p)->rot = 0;
    ((MotSpd *)p)->dir = 0;
}

int MotSpdCtrl_SetSpeed(void *work, void *actor, float speed)
{
    int result;
    int enabled;

    enabled = ((MotSpd *)work)->rate != 0;
    result = 0;
    if (enabled) {
        do {
            if (((MotSpd *)work)->active != 0) {
                return 0;
            }
            ((ObjCharacter *)GetCharacterClass(actor))->motionSpeed = speed;
            result = 1;
        } while (0);
        return result;
    }
    return result;
}

void MotSpdCtrl_SetParam(void *work, int rate)
{
    *(int *)&((MotSpd *)work)->rate = rate;
}
