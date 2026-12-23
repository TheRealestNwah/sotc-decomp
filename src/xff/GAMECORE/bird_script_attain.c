#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Bird boss script functions: the landing position and the rotation motion keys. */
#include "port.h"
#include "script_ctrl_def.h"
#include "motion_class.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern ScriptCtrlDef *ScriptCtrlDef_SCRStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStopR;

extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(int);
extern ObjLayout *GetLayoutClass(int);
extern ObjCharacter *GetCharacterClass(int);
extern MotionState *GetAnimationClass(int);
extern int getPointPosFromEvent(void *, int, Vec4 *);
extern void setAttainmentPosAndDir(void *, Vec4 *, Vec4 *);
extern void analyzeMotionProperty(int, int, float, float, int, int, float *);
#ifdef TARGET_PC
#define analyzeMotionProperty(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, float, float))analyzeMotionProperty)(a0, a1, a4, a5, a6, a2, a3)
#endif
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
    ((BirdWork *)GetSCRCharaAIWorkPtr(actor))->rotateMode = 1;
}

static inline void quatPosMatrix(void *m0, void *q, void *p)
{
    register void *m REGPIN("$2") = m0; /* the pin gives the matrix address its register */

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
#endif
}

static inline void invMatrix(void *m)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg r8 = {{0}};
        EeReg r9 = {{0}};
        EeReg r10 = {{0}};
        EeReg r11 = {{0}};
        EeReg r12 = {{0}};
        EeReg r13 = {{0}};
        EeReg r14 = {{0}};
        EeReg r15 = {{0}};
        vu0_load(24, EE_ADDR(o0, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&r8, EE_ADDR(o0, 0x0), 16);
        ee_load(&r9, EE_ADDR(o0, 0x10), 16);
        ee_load(&r10, EE_ADDR(o0, 0x20), 16);
        r11 = vu0_qmfc2(0);
        r12 = ee_pextlw(r9, r8);
        r13 = ee_pextuw(r9, r8);
        r14 = ee_pextlw(r11, r10);
        r15 = ee_pextuw(r11, r10);
        r8 = ee_pcpyld(r14, r12);
        r9 = ee_pcpyud(r12, r14);
        r10 = ee_pcpyld(r15, r13);
        r11 = ee_pcpyud(r13, r15);
        vu0_qmtc2(24, r8);
        vu0_qmtc2(25, r9);
        vu0_qmtc2(26, r10);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 24);
        vu0_store(EE_ADDR(o0, 0x10), 25);
        vu0_store(EE_ADDR(o0, 0x20), 26);
        vu0_store(EE_ADDR(o0, 0x30), 29);
    }
#else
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
#endif
}

void SCRFuncBirdInputRotateMotionKey(int chara, float limit)
{
    float mtx[4][4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float prop;
    BirdWork *ai;
    SCRDataCtrlWork *ctrl;
    ObjLayout *layout;
    ObjCharacter *cc;
    float ang;

    ai = (BirdWork *)((char *(*)(PS2_VOID()))GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(chara));
    ctrl = getSCRDataCtrlWork(chara);
    layout = GetLayoutClass(chara);
    cc = GetCharacterClass(chara);
    if (cc->motionChanged != 0) {
        prop = 0.0f;
        analyzeMotionProperty(chara, (int)GetAnimationClass(chara)->motion, 1.0f, 0.0f, 0, 0, &prop);
        if (prop > 0.0f)
            ai->rotateMode--;
        else if (prop < 0.0f)
            ai->rotateMode++;
        if (ai->rotateMode < 0)
            ai->rotateMode = 0;
        else if (ai->rotateMode >= 3)
            ai->rotateMode = 2;
    }
    {
    register int one REGPIN("$3") = 1; /* pinned: keeps the store's register */
    ai->rotateMode = one;
    }
    quatPosMatrix(mtx, cc->motionQuat, layout->worldPos);
    invMatrix(mtx);
    vu0_apply(dir, mtx, ctrl->perception);
    dir[1] = 0.0f;
    vu0_normalize3(dir, dir);
    ang = iosGetATan2fExact(dir[0], dir[2]);
    if (ang > limit * 0.017453293f && ai->rotateMode != 0) {
        CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRStopR->status);
        return;
    }
    if (ang < -(limit * 0.017453293f) && ai->rotateMode != 2)
        CharaCtrlSetScriptCtrlStatus(chara, ScriptCtrlDef_SCRStopL->status);
}
