#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The gaze control work: its update, set-up and setters. */
#include "port.h"
#include "vu0.h"
#include "script_ctrl_work.h"
#include "common.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    float scale;
    int unk14;
    char pad18[0x8];
    s128 pos;
    int unk30;
    char link[0xC];
    int linked;
} GazeCtrlWork;

typedef struct Link { struct Link *next; struct Link *prev; } Link;

extern char *GetCharacterClass(int);
extern char *GetLayoutClass(void *);
extern char *getPassageWork(char *, int);
extern SCRDataCtrlWork *getSCRDataCtrlWork(int);
extern int memcmp(const void *, const void *, int);
extern void GetScaleQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern void setExecGazeIKWork(char *, int);
extern void setGazeModeGazeIKWork(char *, int);
extern void setGazeDirGazeIKWork(char *, void *);
extern void updateGazeIKWork(char *, void *);
extern int equipmentInvisibilityCloak(char *);
#ifdef TARGET_PC
#define equipmentInvisibilityCloak(...) ((int (*)())equipmentInvisibilityCloak)(0, 0, 0, 0)
#endif
extern int perceptionExec(int, char *, void *, void *);
extern int DeleteTwoWayLink(Link *);
extern void InitTwoWayLink(void *, int *);
extern int AddTwoWayLinkNext(int *, int *);
extern s128 IdentityQuaternion;

static inline void quatMul(void *d, void *a, void *bb)
{
    register void *b REGPIN("$3") = bb; /* the pin keeps the Original's register */
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_load(12, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o0, 0x0), 13);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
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
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
#endif
}

void updateGazeCtrlWork(int chara, GazeCtrlWork *w, char *arg2, char *arg3)
{
    s128 target[1];
    s128 dir[1];
    s128 tmp[1];
    char *chr;
    char *p0;
    char *p1;
    SCRDataCtrlWork *scr;
    char *p;
    char *q;
    char *e;
    s128 *head;
    int flag = 0;

    chr = GetCharacterClass(chara);
    p0 = getPassageWork(arg2, 0);
    p1 = getPassageWork(arg2, 1);
    head = *(s128 **)(chr + 0x110C);
    if (head == 0) {
        return;
    }
    if (w->unk30 != 0 && w->linked == 0) {
        w->unk30 = 0;
    }
    if (w->unk0 == 0) {
        setExecGazeIKWork(chr, 0);
        return;
    }
    if (w->unkC != 0) {
        scr = getSCRDataCtrlWork(chara);
        p = scr->moveCtrl;
        switch (scr->moveType) {
        case 4:
            p = (char *)scr + 0x3DC0;
        case 2:
            break;
        default:
            return;
        }
        q = p + 0x260;
        if (memcmp(q, &IdentityQuaternion, 0x10) != 0) {
            GetScaleQuaternion(tmp, q, w->scale);
            GetLimitationQuaternion(tmp, tmp, 1.3962634f);
            quatMul(tmp, tmp, *(char **)(chr + 0x13C));
            vu0_axisZ(dir, tmp);
            setExecGazeIKWork(chr, 1);
            setGazeModeGazeIKWork(chr, 1);
            setGazeDirGazeIKWork(chr, dir);
        } else {
            setExecGazeIKWork(chr, 1);
            setGazeModeGazeIKWork(chr, 2);
        }
        return;
    }
    setGazeModeGazeIKWork(chr, 0);
    if (w->unk14 != 0) {
        if (w->unk30 != 0) {
            *target = **(s128 **)(GetLayoutClass(w->unk30) + 0x134);
        } else {
            *target = w->pos;
        }
        flag = 1;
    } else if (p0 != 0) {
        if (p1 != 0 && vu0_dist3(*(char **)(chr + 0x134), p0) < *(float *)&w->unk8) {
            *target = *(s128 *)p1;
        } else {
            *target = *(s128 *)p0;
        }
    } else {
        if (*(int *)(arg2 + 0x94) != 0 && *(int *)(arg2 + 0x3A0) == 0) {
            *target = **(s128 **)(*(char **)(arg3 + 0x4C) + 0x134);
        } else {
            *target = *head;
        }
        flag = 1;
    }
    e = *(char **)(arg3 + 0x4C);
    if (w->unk4 == 0) {
        if (vu0_dist3(target, *(char **)(e + 0x134)) < 0.1f && equipmentInvisibilityCloak(e) != 0) {
            setExecGazeIKWork(chr, 0);
        } else {
            setExecGazeIKWork(chr, 1);
        }
        updateGazeIKWork(chr, target);
        return;
    }
    if (vu0_dist3(target, *(char **)(e + 0x134)) < 0.1f) {
        if (*(float *)(arg3 + 0x28) < 0.0f && equipmentInvisibilityCloak(e) == 0) {
            setExecGazeIKWork(chr, 1);
        } else {
            setExecGazeIKWork(chr, 0);
        }
        updateGazeIKWork(chr, arg3);
        return;
    }
    if (flag != 0) {
        perceptionExec(chara, arg3, dir, target);
        if (perceptionExec(chara, arg3, dir, target) != 0) {
            setExecGazeIKWork(chr, 1);
        } else {
            setExecGazeIKWork(chr, 0);
        }
    } else {
        setExecGazeIKWork(chr, 1);
    }
    updateGazeIKWork(chr, target);
}

void initGazeCtrlWork(GazeCtrlWork *w)
{
    InitTwoWayLink(w->link, &w->linked);
    w->linked = 0;
    w->unk4 = 1;
    w->unk0 = 0;
    w->unk8 = 0;
    w->unk14 = 0;
    if (w->linked != 0) {
        w->linked = 0;
        DeleteTwoWayLink((Link *)(w->link));
    }
    w->unk30 = 0;
    w->unkC = 0;
    w->scale = 1.0f;
}

void deleteGazeCtrlWork(GazeCtrlWork *w)
{
    if (w->linked != 0) {
        w->linked = 0;
        DeleteTwoWayLink((Link *)(w->link));
    }
}

void setExecGazeCtrlWork(int *arg0, int arg1)
{
    *arg0 = arg1;
}

void setViewJudgeGazeCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 4)) = arg1;
}

void setNextDistGazeCtrlWork(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 8)) = fparg0;
}

void setValidPosGazeCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x14)) = arg1;
}

void setPosGazeCtrlWork(char *p, s128 *v)
{
    *(s128 *)(p + 0x20) = *v;
    *(int *)(p + 0x30) = 0;
}

void setObjGazeCtrlWork(GazeCtrlWork *w, void *obj)
{
    if (w->linked != 0) {
        w->linked = 0;
        DeleteTwoWayLink((Link *)(w->link));
    }
    w->unk30 = (int)obj;
    if (obj != 0) {
        AddTwoWayLinkNext((int *)(((void *)GetLayoutClass(obj)) + 0x118), (int *)w->link);
        w->linked = 1;
    }
}

void setBirdModeGazeCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xC)) = arg1;
}

void setGazeCoffGazeCtrlWork(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x10)) = fparg0;
}
