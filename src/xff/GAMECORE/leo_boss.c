#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Leo boss Source group: the torch-grab loop leoTorch, the torch sub-thread
   (leoMain), nico_leoBossStart and its delete callback (leoDelete). */

#include "port.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/leo_boss.h"

static void leoDelete(void);

static inline void qposmul(void *v0_, void *q, void *pos)
{
    register void *v REGPIN("$2") = v0_;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(pos);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_load(18, EE_ADDR(o2, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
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
#endif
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
    tg = (int)SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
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
                { register int a1 REGPIN("$5") = -0x8000; SetQuaternionByAxisRotateVWithNoRegularize((void *)&rq, a1, &YUnitVector); }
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
static void leoMain(int *arg)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();
        void *torch;
        SCRExecBossPreProcess(arg[0]);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        if (StageLayout_LEO_TORCH0->obj &&
            StageLayout_LEO_TORCH1->obj &&
            StageLayout_LEO_TORCH2->obj &&
            StageLayout_LEO_TORCH3->obj) {
            torch = getTorchObj(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
            if (_omakeGetFlagChk(0x10)) {
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH0_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH1_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH2_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH3_ANIM->obj, ScriptCtrlDef_SCRLeoTorchFinish->status);
                B_0018AF80 = 1;
            }
            if (B_0018AF80 == 2) {
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH0_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH1_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH2_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH3_ANIM->obj);
                B_0018AF80 = 0;
            }
            if (GetLayoutClass((void *)StageLayout_LEO_TORCH0->obj)[0x1B8] == 0 &&
                GetLayoutClass((void *)StageLayout_LEO_TORCH1->obj)[0x1B8] == 0 &&
                GetLayoutClass((void *)StageLayout_LEO_TORCH2->obj)[0x1B8] == 0 &&
                GetLayoutClass((void *)StageLayout_LEO_TORCH3->obj)[0x1B8] == 0 &&
                B_0018AF80 == 1 && torch != 0 &&
                ((ObjLayout *)GetLayoutClass(torch))->hasParent != 0 &&
                (nico_GetGeometryPointerAttr(((ObjLayout *)GetLayoutClass(torch))->parentPoint) & 0x1E00000) != 0x200000 &&
                (nico_GetGeometryPointerAttr(((ObjLayout *)GetLayoutClass(torch))->parentPoint) & 0x1E00000) != 0x400000) {
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH0_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH1_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH2_ANIM->obj);
                CharaCtrlResetAllScriptCtrlStatus((void *)StageLayout_LEO_TORCH3_ANIM->obj);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH0_ANIM->obj, ScriptCtrlDef_SCRTorchRebirth->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH1_ANIM->obj, ScriptCtrlDef_SCRTorchRebirth->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH2_ANIM->obj, ScriptCtrlDef_SCRTorchRebirth->status);
                CharaCtrlSetScriptCtrlStatus(StageLayout_LEO_TORCH3_ANIM->obj, ScriptCtrlDef_SCRTorchRebirth->status);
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
    ScriptCharacter *c;
    LeoWork *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (LeoWork *)_SCRMallocAlign(part, sizeof(LeoWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    scrRunM(1);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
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
        StageLayout *t;

        t = StageLayout_LEO_TORCH0;
        SetLayoutObjAccessSwitch(t->obj, 0);
        t = StageLayout_LEO_TORCH1;
        SetLayoutObjAccessSwitch(t->obj, 0);
        t = StageLayout_LEO_TORCH2;
        SetLayoutObjAccessSwitch(t->obj, 0);
        t = StageLayout_LEO_TORCH3;
        SetLayoutObjAccessSwitch(t->obj, 0);
    }
    SetScriptObjDeleteCallBackFunc(th, leoDelete, 0);
    isysJumpSubThread((void (*)(void))leoMain, w);
}

static void leoDelete(void)
{
    torchObjRelease(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]));
}
