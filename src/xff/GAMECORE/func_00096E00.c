/* Script loop of the shaman in the ending: lights the event lines next to Dormin, starts the end camera when Dormin
 * reaches its trigger, and while the guards A and B are walking turns to Dormin and casts the freezing spell on it when
 * it comes near the shaman or the guards C and E. */
typedef float Vec4[4] __attribute__((aligned(16)));
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef union { u_long128 q; Vec4 f; } VecQ;

extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern int *GetAnimationClass(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern void allResetLineAttr(char *);
extern void setEventLinePrio(char *, int, int);
extern void setEventLineAttr(char *, int, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void updateUserPathWork(void *, char *);
extern void updateHumanCtrlWork(void *, char *, char *);
extern void updateGazeIKWork(char *, void *);
extern int getLastPassagePointIdx(char *);
extern int getLastPassageAreaIdx(char *);
extern char *getPointDataByAreaIdx(char *, int, int);
extern void _SCRStartLWS(void *, int, int, int);
extern int getWayFinish(char *);
extern float iosGetATan2fExact(float, float);
extern float iosGetRandom(void);
extern float calcProgRotRatio(float, float, float, float, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern void scrRunM(int);
extern int endingFlowShamanStat;
typedef struct { char pad0[0x190]; float dt; } GlobalVar;
extern GlobalVar gcGlobalVar;
extern void **GameObject_DORMIN_P;
extern void **GameObject_END_PLAYABLE1_END_CAM_TRIGGER;
extern void **GameObject_GUARD_A_P;
extern void **GameObject_GUARD_B_P;
extern void **GameObject_GUARD_C_P;
extern void **GameObject_GUARD_E_P;
extern int MotionKind_SHAMAN_SPELL_START;
extern int MotionKind_SHAMAN_SPELL_LOOP;
extern int MotionKind_SHAMAN_SPELL_END;
extern int *ScriptCtrlDef_SCRShamanSpell;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern int *ScriptCtrlDef_SCRDorminFreeze;

static inline void vecNormalize(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatRot(float *out, float *quat)
{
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
                         : : "r"(out), "r"(quat) : "memory");
}

static inline void setTrans(float *out, float *pos)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    quatRot(out, quat);
    setTrans(out, pos);
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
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
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline float distXZ(float *a, float *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void setPrio(char *w, int i)
{
    setEventLinePrio(w + 0x10, i, 0x81);
    setEventLinePrio(w + 0x10, i + 100, 0x81);
}

static inline void updateLines(char *w, char *pw, char *dl)
{
    float x, z;
    int i, k;
    float q;

    allResetLineAttr(pw);
    z = ((float *)*(void **)(dl + 0x134))[2];
    x = ((float *)*(void **)(dl + 0x134))[0];
    z = __builtin_fabsf(z - -2690.0f);
    for (i = 0; i < 2; i++) {
        q = z + (float)(i + 1) * 5.0f;
        k = (int)(q / 5.0f);
        if ((unsigned)k < 14)
            setPrio(w, k);
        q = z - (float)i * 5.0f;
        k = (int)(q / 5.0f);
        if ((unsigned)k < 14) {
            setPrio(w, k);
            if (x < 2698.0f)
                setEventLineAttr(pw, k, 4);
            else if (x > 2702.0f)
                setEventLineAttr(pw, k + 100, 4);
        }
    }
}

static inline void updateCtrl(char *w)
{
    void *d = GameObject_DORMIN_P[2];
    void *th = isysGetThisSubThread();

    CharaCtrlResetAllScriptCtrlStatus(th);
    updateUserPathWork(th, w + 0x10);
    updateHumanCtrlWork(th, w + 0x3C70, w + 0x10);
    updateGazeIKWork(GetCharacterClass(th), *(void **)(GetLayoutClass(d) + 0x134));
}

static inline char *lastPoint(char *pw)
{
    int p = getLastPassagePointIdx(pw);
    return getPointDataByAreaIdx(pw, p, getLastPassageAreaIdx(pw));
}

static void func_00096E00(char *w)
{
    char *pw = w + 0x10;
    void *th = isysGetThisSubThread();

    endingFlowShamanStat = 1;
    for (;;) {
        void *dormin = GameObject_DORMIN_P[2];
        char *dl = GetLayoutClass(dormin);
        char *ml = GetLayoutClass(th);
        int busy;
        void *gb;
        char *pa;
        char *pb;
        float *edit;
        Vec4 m[4];
        VecQ d;
        float a;
        float r;

        updateLines(w, pw, dl);
        updateCtrl(w);
        if (*(int *)(w + 0x3CB0) == 0 && lastPoint(pw) != 0) {
            short k = *(short *)(lastPoint(pw) + 0x1C);
            if (k == 1) {
                *(int *)(w + 0x3CB0) = k;
                _SCRStartLWS(GameObject_END_PLAYABLE1_END_CAM_TRIGGER[2], -1, 4, 0);
                endingFlowShamanStat = 2;
            }
        }
        if (*(float *)(w + 0x3CB4) > 0.0f
            && MotionKind_SHAMAN_SPELL_START != *GetAnimationClass(th)
            && MotionKind_SHAMAN_SPELL_LOOP != *GetAnimationClass(th)
            && MotionKind_SHAMAN_SPELL_END != *GetAnimationClass(th)) {
            float t = *(float *)(w + 0x3CB4) - gcGlobalVar.dt;
            float u = 0.0f;
            *(float *)(w + 0x3CB4) = t;
            if (!(t <= u))
                u = t;
            *(float *)(w + 0x3CB4) = u;
        }
        busy = 0;
        gb = GameObject_GUARD_B_P[2];
        pa = GetSCRCharaAIWorkPtr(GameObject_GUARD_A_P[2]) + 0x10;
        pb = GetSCRCharaAIWorkPtr(gb) + 0x10;
        if (getWayFinish(pa) == 0 || getWayFinish(pb) == 0)
            busy = 1;
        if (busy) {
            if (*(int *)(w + 0x3CB8) != 0)
                goto turn;
            edit = *(float **)(w + 0x3CBC);
            if (*(float *)(w + 0x3CB4) <= 0.0f) {
                if (distXZ(*(float **)(dl + 0x134), *(float **)(ml + 0x134)) <= edit[0])
                    goto turn;
            } else {
                __asm__(""); /* keeps the Original's jump over this arm */
            }
            if (distXZ(*(float **)(dl + 0x134), *(float **)(GetLayoutClass(GameObject_GUARD_C_P[2]) + 0x134)) <= edit[3])
                goto turn;
            edit = *(float **)(w + 0x3CBC);
            if (distXZ(*(float **)(dl + 0x134), *(float **)(GetLayoutClass(GameObject_GUARD_E_P[2]) + 0x134)) <= edit[3]) {
            turn:
                quatPosToMatrix(m[0], *(float **)(ml + 0x13C), *(float **)(ml + 0x134));
                matInverse(m[0], m[0]);
                matApply(d.f, m[0], *(float **)(dl + 0x134));
                d.f[1] = 0;
                vecNormalize(d.f, d.f);
                a = iosGetATan2fExact(d.f[0], d.f[2]);
                if (__builtin_fabsf(a) < 0.087266464f) {
                    float rnd = iosGetRandom();
                    *(float *)(w + 0x3CB4) = (*(float **)(w + 0x3CBC))[1] + rnd * (*(float **)(w + 0x3CBC))[2];
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRShamanSpell[1]);
                } else {
                    char *p = *(char **)GetAnimationClass(th);
                    r = calcProgRotRatio(a, (float)*(int *)(p + 0x74) * 0.017453294f, gcGlobalVar.dt,
                                         *(float *)(GetCharacterClass(th) + 0x72C) * 0.017453294f, *(float *)(p + 0x78));
                    if (a > 0.0f) {
                        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR[1]);
                        SCRCharaTurnDirectInput(th, r);
                    } else if (a < 0.0f) {
                        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL[1]);
                        SCRCharaTurnDirectInput(th, -r);
                    }
                }
            }
        }
        if (MotionKind_SHAMAN_SPELL_LOOP == *GetAnimationClass(th)) {
            CharaCtrlSetOutsideScriptCtrlStatus(dormin, ScriptCtrlDef_SCRDorminFreeze[1]);
            *(int *)(w + 0x3CB8) = 0;
        }
        isysGetThisSubThread();
        scrRunM(1);
    }
}
