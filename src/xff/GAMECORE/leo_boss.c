/* Leo boss Source group: the torch-grab loop leoTorch, the torch sub-thread
   (func_00063C70), nico_leoBossStart and its delete callback (func_00064200). */

#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/leo_boss.h"

static void func_00064200(void);

static inline void qposmul(void *v0_, void *q, void *pos)
{
    register void *v __asm__("$2") = v0_;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(v), "r"(q), "r"(pos)
                         : "memory");
}

void leoTorch(void)
{
    Vec p0;
    Vec p1;
    Vec pos;
    Vec c;
    Vec q;
    s128 rq;
    int th;
    int tg;
    Vec *pc3;
    ObjLayout *layTh;
    ObjLayout *layTg;
    Vec *pz; Vec *pc; Vec *pp1; Vec *pc2; Vec *prq; Vec *pq; Vec *ppos;

    th = (int)isysGetThisSubThread();
    tg = (int)SCRGetFirstObj(gcGlobalVar + 0x2B0);
    layTh = GetLayoutClass((void *)th);
    layTg = GetLayoutClass((void *)tg);
    pc = &c;
    p0.q = *(s128 *)layTh->worldPos;
    pz = &ZUnitVector; pc3 = &c; pp1 = &p1; prq = (Vec *)&rq; pq = &q; ppos = &pos;
    p0.q = *(s128 *)layTh->worldPos;
    while (1) {
        p1.q = *(s128 *)layTg->worldPos;
        if (vu0_dist3b(&p0, pp1) < 2.0f) {
            GetMotionNodeQuaternionPosToolCoord(pq, ppos, tg, 0x10000, 1);
            do {
                { register int a1 asm("$5") = -0x8000; SetQuaternionByAxisRotateVWithNoRegularize((void *)&rq, a1, &YUnitVector); }
                vu0_quatMul(pq, pq, prq);
                vu0_scale3(pc, pz, 0.65f);
                c.w = 1.0f;
                qposmul(pc, pq, ppos);
                pc = (pc2 = pc3);
            } while (0);
            if (vu0_dist3b(&p0, pc2) < 1.0f)
                torchAttached(tg, *(float *)(ScrParam_leoTorchLimit + 1));
        }
        scrRunM(1);
    }
}

/* Leo torch sub-thread loop: boss pre/post process; once all four torch layouts exist, the four
   TORCH_ANIM layouts get SCRLeoTorchFinish / SCRTorchRebirth ctrl status depending on
   B_0018AF80 (0 idle, 1 finished, 2 reset). */
static void func_00063C70(int *arg)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();
        void *torch;
        SCRExecBossPreProcess(arg[0]);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        if (*(int *)(StageLayout_LEO_TORCH0 + 0x48) &&
            *(int *)(StageLayout_LEO_TORCH1 + 0x48) &&
            *(int *)(StageLayout_LEO_TORCH2 + 0x48) &&
            *(int *)(StageLayout_LEO_TORCH3 + 0x48)) {
            torch = getTorchObj(SCRGetFirstObj(gcGlobalVar + 0x2B0));
            if (_omakeGetFlagChk(0x10)) {
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH0_ANIM + 0x48), ScriptCtrlDef_SCRLeoTorchFinish[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH1_ANIM + 0x48), ScriptCtrlDef_SCRLeoTorchFinish[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH2_ANIM + 0x48), ScriptCtrlDef_SCRLeoTorchFinish[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH3_ANIM + 0x48), ScriptCtrlDef_SCRLeoTorchFinish[1]);
                B_0018AF80 = 1;
            }
            if (B_0018AF80 == 2) {
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH0_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH1_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH2_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH3_ANIM + 0x48));
                B_0018AF80 = 0;
            }
            if (GetLayoutClass((void *)*(int *)(StageLayout_LEO_TORCH0 + 0x48))[0x1B8] == 0 &&
                GetLayoutClass((void *)*(int *)(StageLayout_LEO_TORCH1 + 0x48))[0x1B8] == 0 &&
                GetLayoutClass((void *)*(int *)(StageLayout_LEO_TORCH2 + 0x48))[0x1B8] == 0 &&
                GetLayoutClass((void *)*(int *)(StageLayout_LEO_TORCH3 + 0x48))[0x1B8] == 0 &&
                B_0018AF80 == 1 && torch != 0 &&
                ((ObjLayout *)GetLayoutClass(torch))->hasParent != 0 &&
                (nico_GetGeometryPointerAttr(((ObjLayout *)GetLayoutClass(torch))->parentPoint) & 0x1E00000) != 0x200000 &&
                (nico_GetGeometryPointerAttr(((ObjLayout *)GetLayoutClass(torch))->parentPoint) & 0x1E00000) != 0x400000) {
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH0_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH1_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH2_ANIM + 0x48));
                CharaCtrlResetAllScriptCtrlStatus((void *)*(int *)(StageLayout_LEO_TORCH3_ANIM + 0x48));
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH0_ANIM + 0x48), ScriptCtrlDef_SCRTorchRebirth[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH1_ANIM + 0x48), ScriptCtrlDef_SCRTorchRebirth[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH2_ANIM + 0x48), ScriptCtrlDef_SCRTorchRebirth[1]);
                CharaCtrlSetScriptCtrlStatus(*(int *)(StageLayout_LEO_TORCH3_ANIM + 0x48), ScriptCtrlDef_SCRTorchRebirth[1]);
                B_0018AF80 = 2;
            }
        }
        isysGetThisSubThread();
        SCRExecBossPostProcess(arg[0]);
        scrRunM(1);
    }
}

void nico_leoBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4203);
    char *c;
    LeoWork *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (LeoWork *)_SCRMallocAlign(part, sizeof(LeoWork), 0x10);
    *(LeoWork **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    scrRunM(1);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    if (_gameFlagChk(0x125) == 0) {
        w->armor[0] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER0, th, SkelFocusDef_LEO_NECK_A);
        _SCRStartLWS(w->armor[0], -1, 2, 0);
        w->armor[1] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER1, th, SkelFocusDef_LEO_CHEST);
        _SCRStartLWS(w->armor[1], -1, 2, 0);
        w->armor[2] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER2, th, SkelFocusDef_LEO_WAIST);
        _SCRStartLWS(w->armor[2], -1, 2, 0);
        w->armor[3] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER3, th, SkelFocusDef_LEO_TAIL_A);
        _SCRStartLWS(w->armor[3], -1, 2, 0);
        w->armorStage = 0;
    } else {
        w->armorStage = 2;
    }
    B_0018AF80 = 0;
    {
        char *t;

        t = StageLayout_LEO_TORCH0;
        SetLayoutObjAccessSwitch(*(int *)(t + 0x48), 0);
        t = StageLayout_LEO_TORCH1;
        SetLayoutObjAccessSwitch(*(int *)(t + 0x48), 0);
        t = StageLayout_LEO_TORCH2;
        SetLayoutObjAccessSwitch(*(int *)(t + 0x48), 0);
        t = StageLayout_LEO_TORCH3;
        SetLayoutObjAccessSwitch(*(int *)(t + 0x48), 0);
    }
    SetScriptObjDeleteCallBackFunc(th, func_00064200, 0);
    isysJumpSubThread((void (*)(void))func_00063C70, w);
}

static void func_00064200(void)
{
    torchObjRelease(SCRGetFirstObj(gcGlobalVar + 0x2B0));
}
