#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Source cleanup of the GAMECORE lizard_berry .. nico_SmallLizardTailStart Source group
   (ADR 0004): the small lizard tail's script setup, main loop and state handlers, in
   Original address order. No Original file name is known. */

#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/small_lizard_tail.h"

extern char gcGlobalVar[];
extern char rootPtn[];
extern int *DldSysUndefSymbol;
extern Vec4 YUnitVector;
extern int ControlMode_GEX_TAIL_DEATH;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDeath;
extern ScriptCtrlDef *ScriptCtrlDef_SCRTailDamage;
extern ScriptCtrlDef *ScriptCtrlDef_SCRTailFallDamage;

extern int isysGetThisSubThread(void);
extern void isysJumpSubThread(void (*)(void), void *);
extern int iosCreatePartition(void *, int);
extern char *_SCRMallocAlign(int, int, int);
extern void scrRunM(int);
extern ObjLayout *GetLayoutClass(int);
extern ObjCharacter *GetCharacterClass(int);
extern char *GetScriptCharacterClass(int);
extern char *GetScriptClass(int);
extern int GetGeometryPointerObject(char *);
extern void *GetGeometryPointerCollisionDB(void *, int);
extern char *GetCollisionDBPlane(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(), int);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern void AI_GetNegaVector(void *, void *);
extern int AI_CheckDamage_Bow(int, int);
extern int AI_CheckDamage_SoundBow(int, int);
extern void AI_OptFloatFrameSample(int, int);
extern void AI_InitAnimalWork(void *, int);
extern void AI_InitAnimalOptimize(void *);
extern void CharaCtrlResetCtrlStatus(int);
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void ForceUnparentLayoutObj(int);
extern void ResetCharacterClassSyncMode(char *);
extern void SetCharacterObjCollisionProcFlag(int, int);
extern void SetLayoutObjAccessSwitch(int, int);
extern void SendCharaMotionSyncStartMsg(int, int);
extern void SCRSimpleExecCharaGeometry(int);

void lizard_berry(void)
{
}

/* cc is pinned to $s4 and the clip helper's result to $a1, where the Original
 * keeps them. The geom pointer is reloaded into a $a0 pin behind an empty asm
 * right after the clip call, and the result is cleared after it, so both land
 * before the beqz as in the Original. In the fallback, 0.5f is loaded after the
 * plane lookup returns, held in $f1 behind an empty asm, with a memory barrier
 * after the plane copy. */
static inline int clipTarget(void *p, void *tgt, s128 *out, s128 *plane)
{
    char geom[0x50] __attribute__((aligned(16)));
    register int r REGPIN("$5");
    int c = ClipCollisionDirectCallBack(geom, p, tgt, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0);
    register char *g REGPIN("$4") = geom;
    ASM_BARRIER("" : "+r"(g));
    r = 0;
    if (c != 0) {
        *plane = *(s128 *)GetCollisionDBPlane(GetGeometryPointerCollisionDB(g, 0));
        *out = *(s128 *)(geom + 0x40);
        r = 1;
    }
    return r;
}

static int tailMoveToHand(char *a, s128 *out, s128 *plane)
{
    float tgt[4] __attribute__((aligned(16)));
    float diff[4] __attribute__((aligned(16)));
    float push[4] __attribute__((aligned(16)));
    char *p;
    int th = isysGetThisSubThread();
    ObjLayout *lc = GetLayoutClass(th);
    register char *cc REGPIN("$20") = GetCharacterClass(th);
    float eps = 0.05f;
    float len;
    int ok;

    p = a + 0x50;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((char *)lc->worldPos);
        EeReg o2 = EE_REG(p);
        EeReg o3 = EE_REG(diff);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o3, 0x0), 5);
        vu0_load(7, EE_ADDR(o3, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        vu0_load(5, EE_ADDR(o3, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o3, 0x0), 5);
        EE_OUT(len, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf7, 0x0(%3)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : "=f"(len) : "r"((char *)lc->worldPos), "r"(p), "r"(diff) : "$2", "memory");
#endif
    len += eps;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(push);
        EeReg o1 = EE_REG(diff);
        EeReg o2 = EE_REG((float)(len));
        EeReg r2 = {{0}};
        r2 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r2);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(push), "r"(diff), "f"(len) : "$2", "memory");
#endif
    vu0_add3(tgt, p, push);
    ok = clipTarget(p, tgt, out, plane);
    if (ok != 0) {
        AI_GetNegaVector(push, diff);
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(push);
            EeReg o1 = EE_REG((float)(eps));
            EeReg r2 = {{0}};
            r2 = o1;
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_qmtc2(6, r2);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("mfc1 $2, %1\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(push), "f"(eps) : "$2", "memory");
#endif
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(out);
            EeReg o1 = EE_REG(push);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_load(6, EE_ADDR(o1, 0x0));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(out), "r"(push) : "memory");
#endif
        return 1;
    }
    if (*(int *)(cc + 0xFF0) != 0 && *(float *)(cc + 0x1004) < *(float *)((char *)lc->worldPos + 4)) {
        do {
            s128 *pl;
            register float h REGPIN("$f1");
            *out = *(s128 *)(cc + 0x1000);
            pl = (s128 *)GetCollisionDBPlane(cc + 0xFF8);
            h = 0.5f;
            ASM_BARRIER("" : "+f"(h));
            *plane = *pl;
            ASM_BARRIER_VOLATILE("" ::: "memory");
            return h < *(float *)((char *)plane + 4);
        } while (0);
    }
    return 0;
}

/* Tail-state handler for a boss part. On a state change to 3 (death) it publishes the stored
   quadword and switches the script control to SCRDeath; on 2 it detaches the layout object, resets
   the sync mode, rotates YUnitVector by the layout's orientation quaternion (VU0) and picks
   SCRTailDamage or SCRTailFallDamage by the sign of the rotated Y component. */

static inline void rotateByQuat(Vec4 *out, Vec4 *q, Vec4 *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(v);
        vu0_load(8, EE_ADDR(o2, 0x0));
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
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(q), "r"(v) : "memory");
#endif
}

static void tailEnterState(PartState *p)
{
    int thread = isysGetThisSubThread();

    if (p->old != p->state) {
        switch (p->state) {
        case 2: {
            int owner = p->owner;
            int self = isysGetThisSubThread();
            int t2;
            Vec4 vel[2];

            if (owner != 0) {
                char *cc = *(char **)(GetScriptCharacterClass(owner) + 0x1200);
                if (cc != 0) {
                    char *sub = *(char **)(cc + 0x10);
                    if (sub != 0)
                        *(int *)(sub + 0xC) = 1;
                }
                ForceUnparentLayoutObj(self);
                ResetCharacterClassSyncMode(GetCharacterClass(self));
            }
            t2 = isysGetThisSubThread();
            rotateByQuat(&vel[1], (Vec4 *)GetLayoutClass(t2)->worldQuat, &YUnitVector);
            if (vel[1].f[1] >= 0.0f)
                CharaCtrlSetScriptCtrlStatus(t2, ScriptCtrlDef_SCRTailDamage->ctrl);
            else
                CharaCtrlSetScriptCtrlStatus(t2, ScriptCtrlDef_SCRTailFallDamage->ctrl);
            SetCharacterObjCollisionProcFlag(thread, 1);
            break;
        }
        case 3:
            if (p->flag != 0)
                **(s128 **)((char *)GetLayoutClass(thread) + 0x134) = p->value;
            CharaCtrlSetScriptCtrlStatus(isysGetThisSubThread(), ScriptCtrlDef_SCRDeath->ctrl);
            break;
        }
    }
}

/* Main script loop of the tail of a boss (gextail). Per frame: finds the geometry
   under the layout, resets the script control and advances a small state machine at +0x24/+0x28
   (1: wait for the owner's sub-object to be armed, then 2; 2: until the tail-death control mode or
   tailMoveToHand reports done, then 3), runs tailEnterState, and by state keeps the tail points
   (+0x50/+0x60/+0x70) in sync with the layout (state 1 also forwards bow/sound-bow damage to the
   owner). When the layout falls below y = -1000 it disables layout access and idles forever.
   The +0x28 to +0x24 copy is pinned to $v1 and the y check's operands to $f0/$f1 as in the
   Original. The barrier between the two +0x13C copies forces the Original's reload, and the asm
   in isArmed keeps its branch-shaped 1/0 result. */
static inline int isArmed(int owner)
{
    char *cc = *(char **)(GetScriptCharacterClass(owner) + 0x1200);
    int *sub;
    int r = 0;

    if (cc != 0) {
        sub = *(int **)(cc + 0x10);
        if (sub != 0) {
            r = 1;
            if (*sub == 0) {
                r = 0;
                ASM_BARRIER("");
            }
        }
    }
    return r;
}

static inline int isDone(char *p, char *pos, char *aux)
{
    if (GetCharacterClass(isysGetThisSubThread())->controlMode == ControlMode_GEX_TAIL_DEATH)
        return 1;
    return (*(int *)(p + 0x2C) = tailMoveToHand(p, (s128 *)pos, (s128 *)aux)) != 0;
}

static void tailMain(char *p)
{
    int self = isysGetThisSubThread();
    char *pos = p + 0x30;
    char *aux = p + 0x40;
    int frame = (int)(p + 0x14);

    for (;;) {
        ObjLayout *layout;
        int next;
        int t;

        *(int *)(p + 0x20) = GetGeometryPointerObject(GetLayoutClass(self)->parentPoint);
        CharaCtrlResetAllScriptCtrlStatus(isysGetThisSubThread());
        switch (*(int *)(p + 0x24)) {
        case 1: {
            int owner = *(int *)(p + 0x20);
            int ok = 1;

            if (owner != 0)
                ok = isArmed(owner) != 0;
            if (ok != 0)
                *(int *)(p + 0x28) = 2;
            break;
        }
        case 2:
            if (isDone(p, pos, aux))
                *(int *)(p + 0x28) = 3;
            break;
        case 0:
            break;
        }
        tailEnterState(p);
        layout = GetLayoutClass(isysGetThisSubThread());
        next = *(int *)(p + 0x28);
        switch (next) {
        case 1: {
            int owner = *(int *)(p + 0x20);
            int th = isysGetThisSubThread();

            if ((AI_CheckDamage_Bow(0, th) != 0 || AI_CheckDamage_SoundBow(0, th) != 0) && owner != 0) {
                char *cc = *(char **)(GetScriptCharacterClass(owner) + 0x1200);
                if (cc != 0) {
                    int *sub = *(int **)(cc + 0x10);
                    if (sub != 0)
                        sub[1] = next;
                }
            }
            {
            int o2 = *(int *)(p + 0x20);
            *(s128 *)(p + 0x60) = *(s128 *)layout->worldQuat;
            ASM_BARRIER_VOLATILE("" ::: "memory");
            *(s128 *)(p + 0x70) = *(s128 *)layout->worldQuat;
            *(s128 *)(p + 0x50) = *(s128 *)GetLayoutClass(o2)->worldPos;}
            break;
        }
        case 2:
            *(s128 *)(p + 0x50) = *(s128 *)layout->worldPos;
            break;
        case 3:
            if (*(int *)(p + 0x2C) != 0)
                **(s128 **)((char *)layout + 0x134) = *(s128 *)(p + 0x30);
            **(s128 **)((char *)layout + 0x13C) = *(s128 *)(p + 0x60);
            break;
        }
        AI_OptFloatFrameSample(self, frame);
        { register int c REGPIN("$3") = *(int *)(p + 0x28); *(int *)(p + 0x24) = c; }
        t = isysGetThisSubThread();
        {
        register float y REGPIN("$f0") = *(float *)((char *)GetLayoutClass(t)->worldPos + 4);
        register float k REGPIN("$f1") = -1000.0f;
        if (!(y < k)) {
            scrRunM(1);
            continue;
        }
        }
        SetLayoutObjAccessSwitch(t, 0);
        for (;;)
            scrRunM(1);
    }
}

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

void nico_SmallLizardTailStart(void)
{
    int th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0xB3);
    char *c;
    char *w;
    ObjLayout *l;
    char *cc;
    int g;
    char *d;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x80, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    l = GetLayoutClass(th);
    cc = GetCharacterClass(th);
    *(int *)(w + 0x24) = 0;
    if (l->hasParent != 0) {
        g = GetGeometryPointerObject(l->parentPoint);
        *(int *)(w + 0x20) = g;
        if (g != 0)
            SendCharaMotionSyncStartMsg(th, g);
        SCRSimpleExecCharaGeometry(th);
        ((Vec4 *)(w + 0x50))->q = ((Vec4 *)GetLayoutClass(*(int *)(w + 0x20))->worldPos)->q;
        *(int *)(w + 0x28) = 1;
    } else {
        *(int *)(w + 0x20) = 0;
        ((Vec4 *)(w + 0x50))->q = ((Vec4 *)*(int *)((char *)l + 0x134))->q;
        *(int *)(w + 0x28) = 0;
    }
    cc[0x536] = 0;
    AI_InitAnimalWork(w, 5);
    AI_InitAnimalOptimize(w + 0x14);
    g = GetGeometryPointerObject(GetLayoutClass(isysGetThisSubThread())->parentPoint);
    if (g != 0 && (d = dldBase(*(unsigned int **)(GetScriptClass(g) + 0x48))) != 0)
        *(float *)(w + 0x18) = *(float *)(d + 4);
    *(int *)(w + 0x2C) = 0;
    ((Vec4 *)(w + 0x30))->q = ((Vec4 *)*(int *)((char *)l + 0x134))->q;
    ((Vec4 *)(w + 0x40))->q = YUnitVector.q;
    isysJumpSubThread((void (*)(void))tailMain, w);
}
