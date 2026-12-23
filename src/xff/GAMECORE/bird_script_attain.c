/* Bird boss script functions: the landing position and the rotation motion keys. */
#include "script_ctrl_work.h"
#include "object_class.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct ScriptCtrlDef {
    int unk0;
    int status;
} ScriptCtrlDef;

extern ScriptCtrlDef *ScriptCtrlDef_SCRStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopR;

extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(int);
extern ObjLayout *GetLayoutClass(int);
extern ObjCharacter *GetCharacterClass(int);
extern int *GetAnimationClass(int);
extern int getPointPosFromEvent(void *, int, Vec4 *);
extern void setAttainmentPosAndDir(void *, Vec4 *, Vec4 *);
extern void analyzeMotionProperty(int, int, float, float, int, int, float *);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, int);

void SCRFuncBirdSetLandingPos(void *obj, int from, int to)
{
    char *w = GetSCRCharaAIWorkPtr(obj) + 0x10;
    Vec4 p1;
    Vec4 p2;
    Vec4 dir;

    if (getPointPosFromEvent(w, from, &p1) && getPointPosFromEvent(w, to, &p2)) {
        vu0_sub4(&dir, &p1, &p2);
        dir.y = 0.0f;
        vu0_normalize3(&dir, &dir);
        dir.w = 1.0f;
        setAttainmentPosAndDir(w, &p1, &dir);
    }
}

void SCRFuncBirdInitRotMode(void *actor)
{
    *(int *)(GetSCRCharaAIWorkPtr(actor) + 0x41D0) = 1;
}

static inline void quatPosMatrix(void *m0, void *q, void *p)
{
    register void *m __asm__("$2") = m0; /* the pin gives the matrix address its register */

    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(p) : "memory");
}

static inline void invMatrix(void *m)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void SCRFuncBirdInputRotateMotionKey(int chara, float limit)
{
    float mtx[4][4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float prop;
    char *ai;
    SCRDataCtrlWork *ctrl;
    ObjLayout *layout;
    ObjCharacter *cc;
    float ang;

    ai = ((char *(*)(void))GetSCRCharaAIWorkPtr)();
    ctrl = getSCRDataCtrlWork(chara);
    layout = GetLayoutClass(chara);
    cc = GetCharacterClass(chara);
    if (*(signed char *)((char *)cc + 0x360) != 0) {
        prop = 0.0f;
        analyzeMotionProperty(chara, *GetAnimationClass(chara), 1.0f, 0.0f, 0, 0, &prop);
        if (prop > 0.0f)
            (*(int *)(ai + 0x41D0))--;
        else if (prop < 0.0f)
            (*(int *)(ai + 0x41D0))++;
        if (*(int *)(ai + 0x41D0) < 0)
            *(int *)(ai + 0x41D0) = 0;
        else if (*(int *)(ai + 0x41D0) >= 3)
            *(int *)(ai + 0x41D0) = 2;
    }
    {
    register int one __asm__("$3") = 1; /* pinned: keeps the store's register */
    *(int *)(ai + 0x41D0) = one;
    }
    quatPosMatrix(mtx, cc->motionQuat, layout->worldPos);
    invMatrix(mtx);
    vu0_apply(dir, mtx, ctrl->perception);
    dir[1] = 0.0f;
    vu0_normalize3(dir, dir);
    ang = iosGetATan2fExact(dir[0], dir[2]);
    if (ang > limit * 0.017453293f && *(int *)(ai + 0x41D0) != 0) {
        CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRStopR->status);
        return;
    }
    if (ang < -(limit * 0.017453293f) && *(int *)(ai + 0x41D0) != 2)
        CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRStopL->status);
}
