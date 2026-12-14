/* Parked: 241 differing words, 4 words shorter than the Original (612 words). Per-frame
   attack update: registers the motion-shift callbacks for the attack list, then (unless the
   invisibility cloak is on) picks the attack entry whose conditions and judge volume hit,
   sets its attain range from the entry's matrix-transformed volume, and when the player is
   inside it sets the script control states and the pin-attack IK target. From an archived
   draft at 254: the newly chosen entry is its own variable (ne), so the current-entry pointer
   e is no longer live across setTmpBasePos and sits in a temporary as in the Original, and
   the 5.969 bound is biased one ulp (0x40BF0242). Remaining: aw and the saved registers after
   it are one register off (a pin on aw gives 508), and the late dldResolve calls in the
   Original carry an e copy and dead nops after each branch (4 words). */
#ifdef NONMATCHING
extern int *DldSysUndefSymbol;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

typedef int s128 __attribute__((mode(TI)));

typedef struct { char pad[0x190]; float dt; } GcGlobalVar;
extern GcGlobalVar gcGlobalVar;
extern char *getSCRDataCtrlWork(void *);
extern char *GetLayoutClass(void *);
extern int equipmentInvisibilityCloak(void);
extern void SetCharacterObjMotionShiftCallBackEntry(void *, int, void *, void (*)(void), void (*)(void), void *);
extern void func_001148F8(void);
extern void func_001148B0(void);
extern int func_00114AF8(void *, void *);
extern int execCondition(void *, void *);
extern int func_00114480(void *, void *);
extern void *func_00114C00(void *, void *);
extern int func_00114A80(void *, void *);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern void *GetJudgeVolumeClass(void *);
extern void *GetJudgeVolumeClassObjectGroup(void *, void *);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern int ScriptAnimationObjOfJudgeVolumeObject(void *, int);
extern void setSCRAttainRange(void *, void *);
extern void resetAttackWork(void *);
extern void setTmpBasePos(void *, void *);
extern void ExchangeLWQuaternion(void *, void *);
extern void setAttainRangeData(void *, void *, float, float, float, float);
extern int getWayFinish(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void SCRSetCharacterObjPinAttackIKTargetInfo(void *, int, void *, void *, int);
extern void func_00114170(void *, void *);

void updateAttackWork(void *obj, void *arg)
{
    char buf[0x60] __attribute__((aligned(16)));
    s128 mtx[4];
    char *w = getSCRDataCtrlWork(obj);
    char *range = dldResolve(*(unsigned int **)(w + 0x409C));
    char *aw = w + 0x40C0;
    char *lay = GetLayoutClass(arg);
    char *list;
    char *p;
    char *e;
    float t;
    float z;
    int i;

    z = 0.0f;
    *(float *)(aw + 0x10) += gcGlobalVar.dt;
    t = *(float *)(aw + 0x14);
    *(float *)(aw + 0xC) += gcGlobalVar.dt;
    if (z < t) {
        float d = t - gcGlobalVar.dt;
        float r = z;

        *(float *)(aw + 0x14) = d;
        if (!(d <= r))
            r = d;
        *(float *)(aw + 0x14) = r;
    }
    if (*(char **)(aw + 4) != 0)
        func_00114AF8(obj, *(char **)(aw + 4));
    list = *(char **)aw;
    if (list == 0)
        return;
    p = list;
    i = 0;
    while (dldResolve((unsigned int *)(p + 0x24)) != 0) {
        SetCharacterObjMotionShiftCallBackEntry(obj, i++, dldResolve((unsigned int *)(p + 0x3C)), func_001148F8, func_001148B0, p);
        p += 0x54;
    }
    if (equipmentInvisibilityCloak() != 0) {
        *(char **)(aw + 4) = 0;
        e = 0;
    } else if ((e = *(char **)(aw + 4)) == 0 || *(float *)(e + 0x14) < *(float *)(aw + 0xC)) {
        void *jv = GetJudgeVolumeClass(obj);
        int found = -1;
        int first = -1;
        int hit;
        int o;
        int *it;

        for (p = list, i = 0; dldResolve((unsigned int *)(p + 0x24)) != 0; p += 0x54, i++) {
            if (dldResolve((unsigned int *)(p + 0x20)) != 0 && execCondition(obj, p + 0x1C) != 0 && func_00114480(obj, p + 0xC) != 0 &&
                CheckPositionInsideOfJudgeVolumeObject(buf, obj, p + 0x20, *(void **)(lay + 0x134)) != 0 && func_00114A80(obj, p) != 0) {
                found = i;
                break;
            }
            if (first == -1 && *(int *)(p + 0x10) == 1)
                first = i;
        }
        if (found == -1) {
            for (p = list, i = 0; dldResolve((unsigned int *)(p + 0x24)) != 0; p += 0x54, i++) {
                if (dldResolve((unsigned int *)(p + 0x24)) != 0 && execCondition(obj, p + 0x1C) != 0 && func_00114480(obj, p + 0xC) != 0 &&
                    CheckPositionInsideOfJudgeVolumeObject(buf, obj, func_00114C00(obj, p), *(void **)(lay + 0x134)) != 0 &&
                    func_00114A80(obj, p) != 0) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                if (first == found) {
                    setSCRAttainRange(w, range + 0x18);
                    resetAttackWork(obj);
                    return;
                }
                found = first;
            }
        }
        hit = 0;
        o = 0;
        for (it = isysGroupForFirst(GetJudgeVolumeClassObjectGroup(jv, list + found * 0x54 + 0x30), 0); it != 0; it = isysGroupForNext(it, 0)) {
            o = *it;
            if (ScriptAnimationObjOfJudgeVolumeObject(buf, o) != 0) {
                hit = 1;
                break;
            }
        }
        if (o != 0)
            isysGroupForExit(o, 0);
        if (hit == 0)
            return;
        {
            char *ne = list + found * 0x54;
            if (*(char **)(aw + 4) != ne) {
                *(float *)(aw + 0xC) = 0.0f;
                setTmpBasePos(obj, w);
            }
            *(char **)(aw + 4) = ne;
        }
        ExchangeLWQuaternion(buf + 0x30, buf + 0x30);
        __asm__ __volatile__(".set noreorder\n"
            "vaddw.xyz vf12, vf0, vf0w\n"
            "lqc2 vf11, 0x0(%0)\n"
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
            "sqc2 vf14, 0x0(%1)\n"
            "sqc2 vf15, 0x10(%1)\n"
            "sqc2 vf16, 0x20(%1)\n"
            ".set reorder\n"
            : : "r"(buf + 0x30), "r"(mtx) : "memory");
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&mtx[3]) : "memory");
        __asm__ __volatile__(".set noreorder\n"
            "lqc2 vf8, 0x0(%0)\n"
            "lqc2 vf14, 0x0(%1)\n"
            "lqc2 vf15, 0x10(%1)\n"
            "lqc2 vf16, 0x20(%1)\n"
            "lqc2 vf17, 0x30(%1)\n"
            "vmulax.xyzw ACC, vf14, vf8x\n"
            "vmadday.xyzw ACC, vf15, vf8y\n"
            "vmaddaz.xyzw ACC, vf16, vf8z\n"
            "vmaddw.xyzw vf10, vf17, vf8w\n"
            "sqc2 vf10, 0x0(%0)\n"
            ".set reorder\n"
            : : "r"(buf + 0x20), "r"(mtx) : "memory");
        if (*(int *)(buf + 0x50) == 0) {
            float a;
            float b;

            if (*(float *)(buf + 0x54) > 5.96902575f && *(float *)(buf + 0x58) == 0.0f) {
                a = 0.0f;
                b = 3.1415926f;
            } else {
                a = *(float *)(buf + 0x48) * *(float *)(buf + 0x58);
                b = *(float *)(buf + 0x54) * 0.5f;
            }
            setAttainRangeData(w, buf + 0x20, a, *(float *)(buf + 0x48), b, *(float *)(buf + 0x44));
        }
        e = *(char **)(aw + 4);
    }
    if (e == 0)
        return;
    if (!(*(float *)(aw + 0x14) <= 0.0f)) {
        if (*(int *)(e + 0x50) == 0)
            return;
        if (getWayFinish(w) == 0)
            return;
    }
    if (CheckPositionInsideOfJudgeVolumeObject(buf, obj, func_00114C00(obj, *(char **)(aw + 4)), *(void **)(lay + 0x134)) != 0 &&
        func_00114A80(obj, *(char **)(aw + 4)) != 0) {
        int *a;
        int *b;

        e = *(char **)(aw + 4);
        a = (int *)dldResolve((unsigned int *)(e + 0x34));
        b = (int *)dldResolve((unsigned int *)(e + 0x38));
        if (a != 0)
            CharaCtrlSetScriptCtrlStatus(obj, a[1]);
        if (b != 0)
            CharaCtrlSetScriptCtrlStatus(obj, b[1]);
        e = *(char **)(aw + 4);
        if (dldResolve((unsigned int *)(e + 0x40)) != 0)
            SCRSetCharacterObjPinAttackIKTargetInfo(obj, ((int *)dldResolve((unsigned int *)(e + 0x40)))[2], *(void **)(lay + 0x134), e + 0x44, *(int *)(e + 0x48));
    } else if (*(int *)(w + 0x4090) == 1) {
        func_00114170(obj, arg);
    }
}
#endif
