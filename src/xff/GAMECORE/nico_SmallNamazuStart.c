typedef int s128 __attribute__((mode(TI)));

extern char rootPtn[], gcGlobalVar[], ZeroVector[], XUnitVector[], IdentityQuaternion[];
extern char SH_SmallAnimalTypeDEFAULT[];
extern int ControlMode_NAMAZU_DEFAULT, ControlMode_NAMAZU_MOVE, ControlMode_NAMAZU_TURN, ControlMode_NAMAZU_DEATH;
extern float RO_001801CC;
extern int isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(int);
extern char *GetCharacterClass(int);
extern char *GetScriptClass(int);
extern char *GetLayoutClass(int);
extern char *getSObjNode(int);
extern void CharaCtrlResetCtrlStatus(int);
extern void CharaCtrlResetAllScriptCtrlStatus(int);
extern char *_SCRMallocAlign(char *, int, int);
extern char *getEditWorkInitData(int);
extern void scrRun(void);
extern char *SCRGetFirstObj(void *);
extern void AI_InitAnimalWork(char *, int);
extern void AI_InitAnimalOptimize(char *);
extern void GAMEUTIL_get_object_scale(char *, int);
extern void isysJumpSubThread(void (*)(void), int);
extern void func_000BB520(void);
extern void *DldSysUndefSymbol;

static inline char *dldData(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module != 0 && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10);
    return 0;
}

#ifdef NONMATCHING /* 7 diffs (29 before) with per-file -fno-strict-aliasing, same size (246 words). The partition from iosCreatePartition is stored at +0x11FC and used for the allocation, the death control mode selects 0x25, the +0x178 value comes from a switch on the mode code, the sub-thread jump gets the work object, and the thread values are pinned to $s0/$s1. The scheduler emits independent stores roughly in reverse source order, so the constant block is written 15C/160/164, 170, 174, 178, 16C (found by a 120-order sweep), the 0x270 copy comes before the 0x26C store, and the two float reads go into locals ahead of the float stores. Remaining, all in the float block at 0x120..0x138: the Original loads RO_001801CC into $f2 and builds 1.0 last in $f1, stores 24C, 264, 260; here 1.0 is built first in $f2. Order sweeps of the reads and stores (plain, locals, chained) do not move it. */
void nico_SmallNamazuStart(void)
{
    register int thr asm("$16") = isysGetThisSubThread();
    register char *s2 asm("$18");
    register char *s1 asm("$17");
    register char *o asm("$18");
    char *lay, *node, *tbl, *v;
    register int thr2 asm("$17");
    int mode, c, st;
    float sc;

    s2 = (char *)iosCreatePartition(rootPtn, 0x343);
    *(char **)(GetScriptCharacterClass(thr) + 0x11FC) = s2;
    CharaCtrlResetCtrlStatus(thr);
    CharaCtrlResetAllScriptCtrlStatus(thr);
    s1 = GetScriptCharacterClass(thr);
    o = _SCRMallocAlign(s2, 0x310, 0x10);
    *(char **)(s1 + 0x1200) = o;
    *(char **)(o + 0x64) = getEditWorkInitData(*(int *)(GetScriptClass(thr) + 0x40));
    CharaCtrlResetCtrlStatus(thr);
    while ((*(char **)(o + 0x40) = SCRGetFirstObj(gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(o, 3);
    AI_InitAnimalOptimize(o + 0x14);
    *(int *)(o + 0x158) = 0;
    *(int *)(o + 0x15C) = 1;
    *(int *)(o + 0x160) = 1;
    *(int *)(o + 0x164) = 1;
    *(int *)(o + 0x170) = 0x10;
    *(int *)(o + 0x174) = 0x10;
    *(int *)(o + 0x178) = 0x1A;
    *(int *)(o + 0x16C) = 0x1A;
    *(s128 *)(o + 0x210) = *(s128 *)ZeroVector;
    *(int *)(o + 0x234) = 0;
    *(int *)(o + 0x238) = 0;
    *(int *)(o + 0x23C) = 0;
    *(int *)(o + 0x184) = 0;
    {
        float fr = RO_001801CC;
        float fb = *(float *)(*(char **)(o + 0x64) + 0xB0);
        *(float *)(o + 0x180) = fb;
        *(float *)(o + 0x264) = 1.0f;
        *(float *)(o + 0x260) = 1.0f;
        *(float *)(o + 0x24C) = fr;
    }
    *(int *)(o + 0x304) = 1;
    *(int *)(o + 0x188) = 0;
    *(int *)(o + 0x18C) = 0;
    *(int *)(o + 0x190) = 0;
    *(int *)(o + 0x194) = 0;
    *(int *)(o + 0x198) = 0;
    *(int *)(o + 0x19C) = 0;
    *(int *)(o + 0x240) = 0;
    *(int *)(o + 0x2F4) = 0;
    *(int *)(o + 0x2A0) = 0;
    *(s128 *)(o + 0x130) = *(s128 *)XUnitVector;
    *(s128 *)(o + 0x1E0) = *(s128 *)ZeroVector;
    *(s128 *)(o + 0x200) = *(s128 *)ZeroVector;
    *(float *)(o + 0x1A4) = *(float *)(*(char **)(GetCharacterClass(isysGetThisSubThread()) + 0x1140) + 0x88);
    *(s128 *)(o + 0x290) = *(s128 *)IdentityQuaternion;
    *(s128 *)(o + 0x280) = *(s128 *)IdentityQuaternion;
    *(s128 *)(o + 0x270) = *(s128 *)XUnitVector;
    *(int *)(o + 0x26C) = 0;
    thr2 = isysGetThisSubThread();
    mode = *(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750);
    if (mode == ControlMode_NAMAZU_DEFAULT)
        c = 0x21;
    else if (mode == ControlMode_NAMAZU_MOVE)
        c = 0x22;
    else if (mode == ControlMode_NAMAZU_TURN)
        c = 0x23;
    else
        c = (mode == ControlMode_NAMAZU_DEATH) ? 0x25 : 0x21;
    *(int *)(o + 0x150) = c;
    switch (c) {
    case 0x21:
        *(int *)(o + 0x178) = 0x1B;
        break;
    case 0x22:
        *(int *)(o + 0x178) = 0x1A;
        break;
    default:
        *(int *)(o + 0x178) = 0x1B;
        break;
    }
    *(int *)(o + 0x17C) = 0x19;
    GAMEUTIL_get_object_scale(o + 0x50, thr2);
    sc = (*(float *)(o + 0x50) + *(float *)(o + 0x54) + *(float *)(o + 0x58)) / 3.0f;
    *(float *)(o + 0x60) = sc;
    *(char *)(GetCharacterClass(thr2) + 0xA25) = 1;
    thr = isysGetThisSubThread();
    node = getSObjNode(thr);
    lay = GetLayoutClass(thr);
    if (node) {
        tbl = *(char **)(SH_SmallAnimalTypeDEFAULT + 0x10);
        if (tbl)
            *(int *)(o + 0x304) = *(int *)(tbl + *(short *)(node + 0x34) * 0x34 + 0x2C);
        *(int *)(o + 4) = *(short *)(node + 0x50);
        *(int *)(o + 8) = *(short *)(node + 0x52);
        *(s128 *)(o + 0x20) = *(s128 *)(node + 0x20);
        *(float *)(o + 0x30) = *(float *)(node + 0x30);
        *(float *)(o + 0x34) = *(float *)(node + 0x40);
    } else {
        *(int *)(o + 8) = 0;
        *(int *)(o + 4) = -1;
        *(s128 *)(o + 0x20) = **(s128 **)(lay + 0x134);
        *(float *)(o + 0x30) = 10.0f;
        *(float *)(o + 0x34) = 3.0f;
    }
    v = dldData(*(unsigned int **)(GetScriptClass(isysGetThisSubThread()) + 0x48));
    if (v)
        *(float *)(o + 0x18) = *(float *)(v + 4);
    isysJumpSubThread(func_000BB520, (int)o);
}
#endif
