/* Source cleanup of the GAMECORE lizard_berry .. nico_SmallLizardTailStart Source group
   (ADR 0004): the small lizard tail's script setup, main loop and state handlers, in
   Original address order. No Original file name is known. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    char pad0[4];
    int ctrl;
} ScriptCtrlDef;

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
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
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
    register int r __asm__("$5");
    int c = ClipCollisionDirectCallBack(geom, p, tgt, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0);
    register char *g __asm__("$4") = geom;
    __asm__("" : "+r"(g));
    r = 0;
    if (c != 0) {
        *plane = *(s128 *)GetCollisionDBPlane(GetGeometryPointerCollisionDB(g, 0));
        *out = *(s128 *)(geom + 0x40);
        r = 1;
    }
    return r;
}

static int func_000B4690(char *a, s128 *out, s128 *plane)
{
    float tgt[4] __attribute__((aligned(16)));
    float diff[4] __attribute__((aligned(16)));
    float push[4] __attribute__((aligned(16)));
    char *p;
    int th = isysGetThisSubThread();
    char *lc = GetLayoutClass(th);
    register char *cc __asm__("$20") = GetCharacterClass(th);
    float eps = 0.05f;
    float len;
    int ok;

    p = a + 0x50;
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
                         : "=f"(len) : "r"(*(char **)(lc + 0x134)), "r"(p), "r"(diff) : "$2", "memory");
    len += eps;
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(push), "r"(diff), "f"(len) : "$2", "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(p), "r"(push), "r"(tgt) : "memory");
    ok = clipTarget(p, tgt, out, plane);
    if (ok != 0) {
        AI_GetNegaVector(push, diff);
        __asm__ __volatile__("mfc1 $2, %1\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(push), "f"(eps) : "$2", "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(out), "r"(push) : "memory");
        return 1;
    }
    if (*(int *)(cc + 0xFF0) != 0 && *(float *)(cc + 0x1004) < *(float *)(*(char **)(lc + 0x134) + 4)) {
        do {
            s128 *pl;
            register float h __asm__("$f1");
            *out = *(s128 *)(cc + 0x1000);
            pl = (s128 *)GetCollisionDBPlane(cc + 0xFF8);
            h = 0.5f;
            __asm__("" : "+f"(h));
            *plane = *pl;
            __asm__ __volatile__("" ::: "memory");
            return h < *(float *)((char *)plane + 4);
        } while (0);
    }
    return 0;
}

/* Tail-state handler for a boss part. On a state change to 3 (death) it publishes the stored
   quadword and switches the script control to SCRDeath; on 2 it detaches the layout object, resets
   the sync mode, rotates YUnitVector by the layout's orientation quaternion (VU0) and picks
   SCRTailDamage or SCRTailFallDamage by the sign of the rotated Y component. */
typedef struct {
    char pad0[0x20];
    int owner;
    int old;
    int state;
    int flag;
    s128 value;
} PartState;

static inline void rotateByQuat(Vec4 *out, Vec4 *q, Vec4 *v)
{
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
}

static void func_000B48A8(PartState *p)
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
            rotateByQuat(&vel[1], *(Vec4 **)(GetLayoutClass(t2) + 0x13C), &YUnitVector);
            if (vel[1].f[1] >= 0.0f)
                CharaCtrlSetScriptCtrlStatus(t2, ScriptCtrlDef_SCRTailDamage->ctrl);
            else
                CharaCtrlSetScriptCtrlStatus(t2, ScriptCtrlDef_SCRTailFallDamage->ctrl);
            SetCharacterObjCollisionProcFlag(thread, 1);
            break;
        }
        case 3:
            if (p->flag != 0)
                **(s128 **)(GetLayoutClass(thread) + 0x134) = p->value;
            CharaCtrlSetScriptCtrlStatus(isysGetThisSubThread(), ScriptCtrlDef_SCRDeath->ctrl);
            break;
        }
    }
}

/* Main script loop of the tail of a boss (gextail). Per frame: finds the geometry
   under the layout, resets the script control and advances a small state machine at +0x24/+0x28
   (1: wait for the owner's sub-object to be armed, then 2; 2: until the tail-death control mode or
   func_000B4690 reports done, then 3), runs func_000B48A8, and by state keeps the tail points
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
                __asm__("");
            }
        }
    }
    return r;
}

static inline int isDone(char *p, char *pos, char *aux)
{
    if (*(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750) == ControlMode_GEX_TAIL_DEATH)
        return 1;
    return (*(int *)(p + 0x2C) = func_000B4690(p, (s128 *)pos, (s128 *)aux)) != 0;
}

static void func_000B4A80(char *p)
{
    int self = isysGetThisSubThread();
    char *pos = p + 0x30;
    char *aux = p + 0x40;
    int frame = (int)(p + 0x14);

    for (;;) {
        char *layout;
        int next;
        int t;

        *(int *)(p + 0x20) = GetGeometryPointerObject(GetLayoutClass(self) + 0xC0);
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
        func_000B48A8(p);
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
            *(s128 *)(p + 0x60) = **(s128 **)(layout + 0x13C);
            __asm__ volatile("" ::: "memory");
            *(s128 *)(p + 0x70) = **(s128 **)(layout + 0x13C);
            *(s128 *)(p + 0x50) = **(s128 **)(GetLayoutClass(o2) + 0x134);}
            break;
        }
        case 2:
            *(s128 *)(p + 0x50) = **(s128 **)(layout + 0x134);
            break;
        case 3:
            if (*(int *)(p + 0x2C) != 0)
                **(s128 **)(layout + 0x134) = *(s128 *)(p + 0x30);
            **(s128 **)(layout + 0x13C) = *(s128 *)(p + 0x60);
            break;
        }
        AI_OptFloatFrameSample(self, frame);
        { register int c __asm__("$3") = *(int *)(p + 0x28); *(int *)(p + 0x24) = c; }
        t = isysGetThisSubThread();
        {
        register float y __asm__("$f0") = *(float *)(*(char **)(GetLayoutClass(t) + 0x134) + 4);
        register float k __asm__("$f1") = -1000.0f;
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
    char *l;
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
    if (*(int *)(l + 0x124) != 0) {
        g = GetGeometryPointerObject(l + 0xC0);
        *(int *)(w + 0x20) = g;
        if (g != 0)
            SendCharaMotionSyncStartMsg(th, g);
        SCRSimpleExecCharaGeometry(th);
        ((Vec4 *)(w + 0x50))->q = (*(Vec4 **)(GetLayoutClass(*(int *)(w + 0x20)) + 0x134))->q;
        *(int *)(w + 0x28) = 1;
    } else {
        *(int *)(w + 0x20) = 0;
        ((Vec4 *)(w + 0x50))->q = ((Vec4 *)*(int *)(l + 0x134))->q;
        *(int *)(w + 0x28) = 0;
    }
    cc[0x536] = 0;
    AI_InitAnimalWork(w, 5);
    AI_InitAnimalOptimize(w + 0x14);
    g = GetGeometryPointerObject(GetLayoutClass(isysGetThisSubThread()) + 0xC0);
    if (g != 0 && (d = dldBase(*(unsigned int **)(GetScriptClass(g) + 0x48))) != 0)
        *(float *)(w + 0x18) = *(float *)(d + 4);
    *(int *)(w + 0x2C) = 0;
    ((Vec4 *)(w + 0x30))->q = ((Vec4 *)*(int *)(l + 0x134))->q;
    ((Vec4 *)(w + 0x40))->q = YUnitVector.q;
    isysJumpSubThread((void (*)(void))func_000B4A80, w);
}
