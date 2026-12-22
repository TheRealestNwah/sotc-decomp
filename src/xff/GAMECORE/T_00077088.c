typedef int s128 __attribute__((mode(TI)));
typedef struct { float f[4]; } Vec4;
#define ALIGNED __attribute__((aligned(16)))
typedef struct { Vec4 row[4]; } Matrix;

#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define L(p, o) (*(long *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define ABS(x) __builtin_fabsf(x)
/* A rate of the motion now playing, or 0 without one. */
#define MOTION_RATE(o, off) (*GetAnimationClass(o) != 0 ? F(*GetAnimationClass(o), off) : 0.0f)

typedef struct { char pad0[0x180]; float dt; char pad184[0xAC]; char collision[4]; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern int *DldSysUndefSymbol;
extern int playerEnableDeath;
extern int ControlMode_PLAYER_PRAY;
extern int *ScriptCtrlDef_SCRPlayerLifeEmpty;
extern int *ScriptCtrlDef_SCRPlayerBreathless;
extern int *ScriptCtrlDef_SCRPlayerBreathlessEndStop;
extern int *ScriptCtrlDef_SCRPlayerJump;
extern int SkelFocusDef_PLAYER_HEAD;
extern Vec4 XUnitVector, XUnitVectorInv, YUnitVector, YUnitVectorInv, ZUnitVector, ZUnitVectorInv;
extern char *GetSCRCharaAIWorkPtr(void *);
extern void func_00076A80(void *, char *);
extern void func_00076CE8(void *, char *, float);
extern float getPlayerHp(void);
extern void setPlayerHp(float);
extern void addPlayerHp(float);
extern float getPlayerHpRatio(void);
extern float getPlayerGrip(void);
extern float getPlayerMaxGrip(void);
extern void addPlayerGrip(float);
extern char *GetDamageClass(void *);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern char **GetAnimationClass(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuatPos(void *, void *);
extern int GetDamagerClassDamageSheetType(char *);
extern void ExecEff(void *, void *, void *, int, void *);
extern void GetYRotQuaternionFromDir(void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void gameflowGameOver(void);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int nico_GetPlayerCharacterRidingHorseObject(void *);
extern void SCRGetCharNodePos(void *, void *, int);
extern int ClipCollisionVariableXZSurface(void *, void *, void *, void *);
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern float getNowPowerRatio(void);
extern void setrollup(float);
extern void player_updateSlipEffect(void *, void *);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern int is_hit_leave_plane_game_camera(void *);
extern void ResetCharacterObjGeoDynamics(void *);
extern void player_AvoidDangerCliff(void *, void *);
extern void player_updateAttrStatusAndFindHangPosWithFallDown(void *, void *, int);

static inline void mulMat4(void *dst, void *vec, void *mat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(vec), "r"(mat) : "memory");
}

static inline void matInverse(void *dst, void *src)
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

static inline void quatToMatrix(void *m, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         :
                         : "r"(q), "r"(m));
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    register void *place __asm__("$5") = position;

    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(place)
                         : "memory");
}

static inline void normalize3(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out) : "memory");
}

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void scale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline float len2xz(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void quatMul(void *out, void *a, void *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* The same block as mulMat4, as a macro, so a pinned pointer keeps its register. */
#define XFORM(dst_, vec_, mat_) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "lqc2 vf14, 0x0(%2)\n" \
                         "lqc2 vf15, 0x10(%2)\n" \
                         "lqc2 vf16, 0x20(%2)\n" \
                         "lqc2 vf17, 0x30(%2)\n" \
                         "vmulax.xyzw ACC, vf14, vf8x\n" \
                         "vmadday.xyzw ACC, vf15, vf8y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf17, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(dst_), "r"(vec_), "r"(mat_) : "memory")

/* Turns the layout's root to face against a world direction. */
static inline void turnAgainst(char *layout, void *dir)
{
    Matrix m ALIGNED;
    Vec4 local ALIGNED;
    Vec4 turn ALIGNED;

    quatToMatrix(&m, P(layout, 0x13C));
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&m.row[3]) : "memory");
    matInverse(&m, &m);
    mulMat4(&local, dir, &m);
    local.f[1] = 0.0f;
    normalize3(&local, &local);
    scale3(&local, &local, -1.0f);
    GetYRotQuaternionFromDir(&turn, &local);
    quatMul(&turn, P(layout, 0x13C), &turn);
    SetLayoutClassRootQuaternion(layout, &turn);
}

static inline void geometryPlacement(Vec4 *at, void *geometry) { GetGeometryPointerQuatPos(at, geometry); }

static inline int checkUnder(Vec4 *top, Vec4 *bottom) { return CheckUnderVariableXZSurface(0, top, bottom, gcGlobalVar.collision); }

static inline void updateGeoDynamics(void *obj)
{
    char *work = GetSCRCharaAIWorkPtr(obj);
    char *cc = GetCharacterClass(obj);

    if (I(work, 0x1C78) != 0 && I(cc, 0x124) != 0 && (L(work, 0x1C80) & 1) == 1 && (L(cc, 0x690) & 1) != 1)
        ResetCharacterObjGeoDynamics(obj);
    I(work, 0x1C78) = I(cc, 0x124);
    L(work, 0x1C80) = L(cc, 0x690);
}

/* The player's control callback: takes the damage received, then updates health and grip. */
static void T_00077088(void *obj)
{
    Vec4 pos ALIGNED;
    Vec4 a ALIGNED;
    Vec4 b ALIGNED;
    char *work = GetSCRCharaAIWorkPtr(obj);
    char *damage;
    float hp;
    int resting;

    func_00076A80(obj, work);
    hp = getPlayerHp();
    I(work, 0x180) = 0;
    damage = GetDamageClass(obj);
    switch (I(damage, 0)) {
    case 2:
        if (I(damage, 0x60) == -3) {
            float height = F(damage, 0x5C);
            char *param = P(work, 0x184);

            if (F(param, 0x30) <= height)
                setPlayerHp(0.0f);
            else if (F(param, 0x2C) < height)
                addPlayerHp(-(height - F(param, 0x2C)) * 100.0f / (F(param, 0x30) - F(param, 0x2C)));
        } else if (I(damage, 0x60) == -4)
            addPlayerHp(-F(damage, 0x5C));
        break;
    case 1: {
        char *layout = GetLayoutClass(obj);

        GetGeometryPointerPosition(&pos, damage + 0x10);
        sub4(&a, P(layout, 0x134), &pos);
        normalize3(&b, &a);
        scale3(&a, &b, F(damage, 0x64) * F(P(work, 0x184), 0x3C) + 1.0f);
        if (GetDamagerClassDamageSheetType(damage) == 2)
            setPlayerHp(0.0f);
        else if (P(damage, 0x50) != 0 && 0.0f < F(damage, 0x64)) {
            char *cc = GetCharacterClass(obj);
            int type;

            addPlayerHp(-F(damage, 0x64));
            if (dldResolve((unsigned int *)(P(damage, 0x50) + 0x28)) != 0)
                ExecEff(P(damage, 0x50) + 0x28, obj, obj, 0, 0);
            if (I(work, 0xD98) == 0 && I(cc, 0x750) != ControlMode_PLAYER_PRAY) {
                Vec4 *axis;

                switch (I(P(damage, 0x50), 0x20)) {
                case 0x21:
                    if (0.01f * 0.01f < len2xz(&a)) {
                        turnAgainst(layout, &b);
                        I(work, 0x180) = 1;
                    }
                    break;
                case 0x26: axis = &ZUnitVector; goto turn;
                case 0x27: axis = &ZUnitVectorInv; goto turn;
                case 0x24: axis = &YUnitVector; goto turn;
                case 0x25: axis = &YUnitVectorInv; goto turn;
                case 0x22: axis = &XUnitVector; goto turn;
                case 0x23: axis = &XUnitVectorInv;
                turn: {
                    Vec4 dir ALIGNED;
                    Matrix m ALIGNED;
                    Vec4 at[2] ALIGNED;
                    register Vec4 *world __asm__("$4");

                    do {
                        geometryPlacement(at, damage + 0x10);
                    } while (0);
                    placementMatrix(&m, &at[0], &at[1]);
                    world = &dir;
                    XFORM(world, axis, &m);
                    turnAgainst(layout, &dir);
                    I(work, 0x180) = 1;
                    break;
                }
                }
            }
            type = GetDamagerClassDamageSheetType(damage);
            if (type >= 10)
                switch (type) {
                case 13:
                    addPlayerHp(-F(damage, 0x64) * gcGlobalVar.dt);
                    break;
                }
        }
        func_00076CE8(obj, damage, F(P(work, 0x184), 0x40));
        break;
    }
    }
    if (I(work, 0x134) == 0 && getPlayerHp() <= 0.0f) {
        if (playerEnableDeath != 0) {
            I(work, 0x134) = 1;
            gameflowGameOver();
        } else
            setPlayerHp(0.01f);
    }
    if (getPlayerHp() <= 0.0f && playerEnableDeath != 0)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLifeEmpty[1]);
    if (0.0f < getPlayerHp()) {
        if (MOTION_RATE(obj, 0xB4) < 0.0f || getPlayerHp() < hp)
            F(work, 0x13C) = 0.0f;
        else
            F(work, 0x13C) += gcGlobalVar.dt;
        if (0.0f < MOTION_RATE(obj, 0xB4)) {
            if (F(P(work, 0x184), 0x5C) < F(work, 0x13C))
                addPlayerHp(MOTION_RATE(obj, 0xB4) * F(P(work, 0x184), 0x58) * gcGlobalVar.dt);
        } else if (MOTION_RATE(obj, 0xB4) < 0.0f)
            addPlayerHp(MOTION_RATE(obj, 0xB4) * F(P(work, 0x184), 0x60) * gcGlobalVar.dt);
    }
    if (getPlayerHpRatio() <= F(P(work, 0x184), 0xC) && nico_GetPlayerCharacterRidingHorseObject(obj) == 0) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathless[1]);
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBreathlessEndStop[1]);
    }
    resting = 0;
    if (F(work, 0x138) < 0.0f) {
        addPlayerGrip(F(work, 0x138) * F(P(work, 0x184), 0));
        if (getPlayerGrip() == 0.0f)
            F(work, 0x140) = F(P(work, 0x184), 8);
    }
    if (*(signed char *)(GetCharacterClass(obj) + 0x362) != 0) {
        float height;

        SCRGetCharNodePos(&pos, obj, SkelFocusDef_PLAYER_HEAD);
        scale4(&a, &YUnitVector, F(P(work, 0x184), 0x24));
        add3(&a, &a, &pos);
        a.f[3] = 1.0f;
        height = 3.0f;
        if (MOTION_RATE(obj, 0xB8) < 0.0f) {
            if (ClipCollisionVariableXZSurface(0, &a, &pos, gcGlobalVar.collision) != 0 ||
                height <= F(GetCharacterClass(obj), 0x10CC)) {
                resting = 1;
                I(work, 0x16C) = resting;
                addPlayerGrip(MOTION_RATE(obj, 0xB8) * gcGlobalVar.dt);
            }
        } else {
            scale4(&b, &YUnitVector, F(P(work, 0x184), 0x28));
            add3(&b, &b, &pos);
            b.f[3] = 1.0f;
            if (checkUnder(&a, &b) != 0 ||
                height <= F(GetCharacterClass(obj), 0x10CC)) {
                resting = 1;
                I(work, 0x16C) = resting;
                addPlayerGrip(-ABS(F(P(work, 0x184), 0x10)) * gcGlobalVar.dt);
            }
        }
    }
    if (0.0f < F(work, 0x140)) {
        F(work, 0x140) -= gcGlobalVar.dt;
        if (F(work, 0x140) < 0.0f)
            F(work, 0x140) = 0.0f;
    }
    if (resting == 0) {
        if (MOTION_RATE(obj, 0xB0) < 0.0f) {
            addPlayerGrip(gcGlobalVar.dt * MOTION_RATE(obj, 0xB0) * F(P(work, 0x184), 0));
            if (getPlayerGrip() == 0.0f)
                F(work, 0x140) = F(P(work, 0x184), 8);
        } else if (getPlayerGrip() <= getPlayerMaxGrip()) {
            if (I(work, 0x16C) != 0) {
                addPlayerGrip(ABS(F(P(work, 0x184), 0x14)) * gcGlobalVar.dt);
                F(work, 0x140) = 0.0f;
                if (getPlayerGrip() == getPlayerMaxGrip())
                    I(work, 0x16C) = 0;
            } else if (0.0f < MOTION_RATE(obj, 0xB0) && 0.0f <= F(work, 0x138))
                addPlayerGrip(MOTION_RATE(obj, 0xB0) * F(P(work, 0x184), 4) * gcGlobalVar.dt);
        }
    }
    F(work, 0x138) = 0.0f;
    if (getPlayerGrip() <= 0.0f)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerJump[1]);
    setrollup(getNowPowerRatio());
    player_updateSlipEffect(obj, work + 0x1C68);
    if (is_hit_leave_plane_game_camera(get_game_camera(get_main_cameraman())) != 0) {
        char *cc = GetCharacterClass(obj);

        F(cc, 0x51C) = 1000.0f;
        F(cc, 0x520) = 1000.0f;
        *(s128 *)(cc + 0x10B0) = *(s128 *)P(cc, 0x134);
        F(cc, 0x10B4) += 1000.0f;
    }
    updateGeoDynamics(obj);
    player_AvoidDangerCliff(obj, work + 0x1BB0);
    player_updateAttrStatusAndFindHangPosWithFallDown(obj, work + 0x1AC0, I(work, 0xD98));
}
