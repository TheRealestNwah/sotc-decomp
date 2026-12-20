/* Leo boss Source group: the torch-grab loop leoTorch, the torch sub-thread
   (func_00063C70), nico_leoBossStart and its delete callback (func_00064200). */

#include "gamecore/leo_boss.h"

static void func_00064200(void);

static inline float vdist(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
    return d;
}

static inline void qmul(void *out, void *a, void *b)
{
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
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void vscale(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(in), "r"(s), "r"(out)
                         : "memory");
}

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
    char *layTh;
    char *layTg;
    Vec *pz; Vec *pc; Vec *pp1; Vec *pc2; Vec *prq; Vec *pq; Vec *ppos;

    th = (int)isysGetThisSubThread();
    tg = (int)SCRGetFirstObj(gcGlobalVar + 0x2B0);
    layTh = GetLayoutClass((void *)th);
    layTg = GetLayoutClass((void *)tg);
    pc = &c;
    p0.q = **(s128 **)(layTh + 0x134);
    pz = &ZUnitVector; pc3 = &c; pp1 = &p1; prq = (Vec *)&rq; pq = &q; ppos = &pos;
    p0.q = **(s128 **)(layTh + 0x134);
    while (1) {
        p1.q = **(s128 **)(layTg + 0x134);
        if (vdist(&p0, pp1) < 2.0f) {
            GetMotionNodeQuaternionPosToolCoord(pq, ppos, tg, 0x10000, 1);
            do {
                { register int a1 asm("$5") = -0x8000; SetQuaternionByAxisRotateVWithNoRegularize((void *)&rq, a1, &YUnitVector); }
                qmul(pq, pq, prq);
                vscale(pc, pz, 0.65f);
                c.w = 1.0f;
                qposmul(pc, pq, ppos);
                pc = (pc2 = pc3);
            } while (0);
            if (vdist(&p0, pc2) < 1.0f)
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
                *(int *)(GetLayoutClass(torch) + 0x124) != 0 &&
                (nico_GetGeometryPointerAttr(GetLayoutClass(torch) + 0xC0) & 0x1E00000) != 0x200000 &&
                (nico_GetGeometryPointerAttr(GetLayoutClass(torch) + 0xC0) & 0x1E00000) != 0x400000) {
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
    int *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41D0, 0x10);
    *(int **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    scrRunM(1);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    if (_gameFlagChk(0x125) == 0) {
        w[0x41B0 / 4] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER0, th, SkelFocusDef_LEO_NECK_A);
        _SCRStartLWS(w[0x41B0 / 4], -1, 2, 0);
        w[0x41B4 / 4] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER1, th, SkelFocusDef_LEO_CHEST);
        _SCRStartLWS(w[0x41B4 / 4], -1, 2, 0);
        w[0x41B8 / 4] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER2, th, SkelFocusDef_LEO_WAIST);
        _SCRStartLWS(w[0x41B8 / 4], -1, 2, 0);
        w[0x41BC / 4] = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_LEO_ARMER3, th, SkelFocusDef_LEO_TAIL_A);
        _SCRStartLWS(w[0x41BC / 4], -1, 2, 0);
        w[0x41C0 / 4] = 0;
    } else {
        w[0x41C0 / 4] = 2;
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
