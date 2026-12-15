/* Nico's sight-on control: the aiming camera work used while Wander draws the
 * bow or raises the sword. It wraps a nico_yaw_pitch_cntrl (+0xC) with spring
 * interpolators for the base yaw/pitch, the hope (target) yaw and the radiate
 * direction, turns the player or horse toward the aim, and computes the snipe
 * ray. The file ends with the omake item flag setter and the time attack
 * completion check it calls.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    } v;
    s128 q;
} Vec;

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4a;

typedef union {
    float f[4];
    long l[2];
} Vec4f;

typedef struct {
    char geo[0x40];
    Vec4 pos;
} ClipResult;

/* The sight-on work as func_0006ED88 sees it. */
typedef struct {
    char pad0[4];
    void *owner;
    void *col;
    char padC[0x1C0 - 0xC];
    Vec4 start;
    Vec4 end;
    int hit;
} Snipe;

/* The sight-on work as begin/end see it. */
typedef struct {
    int on;
    void *target;
    int arg;
    char yp[0x14C - 0xC];
    int f14C;
    s128 q150;
    char spring[0x1A0 - 0x160];
    int f1A0;
    int f1A4;
    char pad1A8[8];
    s128 q1B0;
} Sight;

typedef struct {
    int pad;
    /* The char member lets the local float stores alias this load, so it
       stays after them, as in the original. */
    union {
        void *obj;
        char alias;
    } obj;
    char pad8[0x240];
    float merge;
    char pad24C[0x34];
    float yaw;
} Nico;

typedef struct {
    int pad0;
    void *obj;
} SightActor;

typedef struct {
    int normalFlag;
    int pad4;
    int hardFlag;
    int padC;
    int pad10;
} TimeAttackItem;

typedef struct {
    int pad0[3];
    int count;
    TimeAttackItem *items;
} TimeAttackItemList;

extern s128 ZeroVector;
extern s128 ZeroPoint;
extern s128 ZUnitVector;
extern float YUnitVector[];
extern struct {
    char pad[0x180];
    float dt;
} gcGlobalVar;
extern int ScriptCtrlDef_SCRPlayerSightOnTurnLeft;
extern int ScriptCtrlDef_SCRHorseSightOnTurnLeft;
extern int ScriptCtrlDef_SCRPlayerSightOnTurnRight;
extern int ScriptCtrlDef_SCRHorseSightOnTurnRight;
extern int ScriptCtrlDef_SCRHorseSightOnTurnNone;
extern TimeAttackItemList SH_TimeAttackItemListDEFAULT;
extern int dispCompleteAlertNormal;
extern int dispCompleteAlertHard;
extern int *DldSysUndefSymbol;

extern void *memset(void *, int, unsigned int);

extern void constructor_nico_yaw_pitch_cntrl(void *);
extern void begin_nico_yaw_pitch_cntrl(void *, float, float);
extern void end_nico_yaw_pitch_cntrl(void *);
extern void doit_nico_yaw_pitch_cntrl(void *, float, float);
extern int is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(void *, float, float);
extern int is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(void *);
extern int is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(void *);
extern float get_base_yaw_nico_yaw_pitch_cntrl(void *);
extern float get_base_pitch_nico_yaw_pitch_cntrl(void *);
extern float get_base_yaw_move_nico_yaw_pitch_cntrl(void *);
extern float get_merge_yaw_nico_yaw_pitch_cntrl(void *);
extern float get_merge_pitch_nico_yaw_pitch_cntrl(void *);
extern void set_base_yaw_nico_yaw_pitch_cntrl(void *, float);
extern void update_base_yaw_nico_yaw_pitch_cntrl(void *, float);
extern void update_base_pitch_nico_yaw_pitch_cntrl(void *, float);
extern void set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(void *, int);
extern void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(void *, float, float, float, float);
extern void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(void *, float, float, float, float, float, float, float,
                                                          float, float);
extern void set_base_yaw_parameter_nico_yaw_pitch_cntrl(void *, int, float, float, float, float, float, float);
extern void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(void *, float, float, float, float, float, float, float,
                                                            float, float);
extern void set_base_pitch_parameter_nico_yaw_pitch_cntrl(void *, int, float, float, float, float, float, float);
extern void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(void *, float, float);
extern void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *, float);
extern void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(void *, int);
extern void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(void *, int);
extern void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *, float);

extern void constructor_double_spring_interp_cntrl(void *, float);
extern void constructor_double_spring_interp_cntrl3D(void *, float, float);
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern void set_rot_radi_value_flag_double_spring_interp_cntrl3D(void *, int, int, int);
extern void reset_double_spring_interp_cntrl(void *, float);
extern void reset_double_spring_interp_cntrl3D(void *, void *);
extern void doit_double_spring_interp_cntrl(void *, float, float, int);
extern void doit_double_spring_interp_cntrl3D(void *, void *, int, float);

extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void get_snipe_position_decide_parameter_game_camera(float *, float *, void *);
extern int get_boss_interest_position_game_camera(void *, void *);
extern void get_look_at_position_game_camera(void *, void *);
extern int CAM_get_camera_space_axisXY(float *, float *, float *, float);

extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int GAMEUTIL_get_horse_move_status(void *, int);
extern int GAMEUTIL_is_player_obj_standing_on_horse(int);
extern int GAMEUTIL_is_player_obj(void *);
extern char *GAMEUTIL_get_motion_kind(int);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(void *, void *, void *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(void *, int, void *);
extern void GAMEUTIL_get_divide_vector_value(float *, float *, int, void *, float *, float *, float *);
extern void GAMEUTIL_get_offset_position_by_option_space(float *, float *, float *, int, float *, float *, float *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_limit_clip_yaw_abs(int, float, float, float, float);
extern int GAMEUTIL_is_between_yaw_and_yaw_extend_abs(float, float, float, float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
/* Declared with the float before the axis: same registers as the real
   (void *, float *, float), but only this order sets them up as the original does. */
extern void GAMEUTIL_act_axis_rot_root_quaternion_abs(void *, float, float *);

extern char *GetLayoutClass(void *);
extern int CollisionObjectJudgeCallbackExceptOneObj();
extern int CollisionPlaneJudgeCallbackArrow();
extern int ClipCollisionDirectCallBack(ClipResult *, float *, float *, void *, int (*)(), int, int, int (*)(),
                                       void *);
extern void SCRPlayableCharaTurnDirectInput(int, float);
extern void setHorseForceScriptKey(void *, int);
extern void SCRRequestMotionDirect(void *, int);
extern void gameflowSetPauseEnable(int);
extern void *SCRGetGetGeometryPointerLegalParentObj(void *);
extern void gStatGobjDispGflagSet(void *);
extern int getGameHardMode(void);
extern void mcGetCompleteTimeAttack(int *, int *);
extern void mcSetCompleteTimeAttack(int, int);
extern int _omakeGetFlagChk(int);
extern void _omakeGetFlagSet(int);

int is_doing_nico_sight_on(int *);
void get_hope_camera_direction_nico_sight_on(void *, char *);
static void func_0006EF28(float *, char *, float *, float *, float *);
static void func_0006F578(char *, int, float);
static void func_0006F8E0(char *, float, float);
static void func_0006FC58(char *, float, float);
static float func_000706D0(void *);
static void func_00070710(void **, float);
static void func_00070760(void *);
static void func_00070788(void *);
static void func_000707B0(char *, int, int);
static void func_000708C0(void *);
static void func_000708E0(SightActor *, int, int);
static void func_00070978(void);

static inline void vecScale(float *out, float *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

#define I(o) (*(int *)(w + (o)))
#define F(o) (*(float *)(w + (o)))
#define Q(o) (*(s128 *)(w + (o)))

void constructor_nico_sight_on(char *w)
{
    I(0x0) = 0;
    I(0x4) = 0;
    I(0x8) = 0;
    constructor_nico_yaw_pitch_cntrl(w + 0xC);
    I(0x14C) = 0;
    Q(0x150) = ZeroVector;
    constructor_double_spring_interp_cntrl3D(w + 0x160, 0.0001f, 0.0f);
    set_param_double_spring_interp_common(w + 0x160, 9.0f, 3.1415926f, 4.5f, -1.0f);
    set_rot_radi_value_flag_double_spring_interp_cntrl3D(w + 0x160, 1, 0, 0);
    I(0x1A0) = 0;
    I(0x1A4) = 0;
    Q(0x1B0) = ZeroPoint;
    Q(0x1C0) = ZeroPoint;
    Q(0x1D0) = ZeroPoint;
    I(0x1E0) = 0;
    Q(0x1F0) = ZUnitVector;
    F(0x208) = 0.0f;
    F(0x204) = 0.0f;
    F(0x200) = 0.0f;
    constructor_double_spring_interp_cntrl(w + 0x20C, 0.0001f);
    set_param_double_spring_interp_common(w + 0x20C, 9.0f, -1.0f, 4.5f, -1.0f);
    constructor_double_spring_interp_cntrl(w + 0x22C, 0.0001f);
    set_param_double_spring_interp_common(w + 0x22C, 12.0f, -1.0f, 6.0f, -1.0f);
    constructor_double_spring_interp_cntrl3D(w + 0x250, 0.0001f, 0.0f);
    set_param_double_spring_interp_common(w + 0x250, 12.0f, -1.0f, 6.0f, -1.0f);
    set_rot_radi_value_flag_double_spring_interp_cntrl3D(w + 0x250, 1, 0, 0);
    I(0x290) = 0;
    F(0x29C) = 0.0f;
    F(0x2A4) = 0.0f;
    F(0x2A0) = 0.0f;
    F(0x2AC) = 0.0f;
    F(0x2A8) = 0.0f;
    F(0x2B4) = 0.0f;
    F(0x2B0) = 0.0f;
    F(0x2D4) = 0.0f;
    F(0x2D0) = 0.0f;
    F(0x2CC) = 0.0f;
    F(0x2C8) = 0.0f;
    F(0x2C4) = 0.0f;
    I(0x298) = 0;
    I(0x2C0) = 0;
    I(0x2BC) = 0;
    I(0x2B8) = 0;
    I(0x294) = 0;
}

/* Snipe ray: from the camera's snipe position along the aim direction, by
   len, clipped against the collision unless noClip. */
static void func_0006ED88(Snipe *s, int noClip, float len)
{
    Vec4 pos;
    Vec4 param;
    Vec4 ax;
    Vec4 ay;
    Vec4 dir;
    Vec4 fwd;
    Vec4 tmp;
    ClipResult clip;
    void *cam = get_game_camera(get_main_cameraman());

    get_snipe_position_decide_parameter_game_camera(pos.f, param.f, cam);
    get_hope_camera_direction_nico_sight_on(dir.f, (char *)s);
    CAM_get_camera_space_axisXY(ax.f, ay.f, dir.f, 0.0f);
    GAMEUTIL_get_offset_position_by_option_space(s->start.f, pos.f, param.f, 1, ax.f, ay.f, dir.f);
    func_0006EF28(fwd.f, (char *)s, ax.f, ay.f, dir.f);
    vecScale(tmp.f, fwd.f, -param.f[2]);
    vecAdd(s->start.f, s->start.f, tmp.f);
    vecScale(tmp.f, fwd.f, len);
    vecAdd(s->end.f, s->start.f, tmp.f);
    s->hit = 0;
    if (noClip == 0) {
        int r = ClipCollisionDirectCallBack(&clip, s->start.f, s->end.f, s->col,
                                            CollisionObjectJudgeCallbackExceptOneObj, 0, 0,
                                            CollisionPlaneJudgeCallbackArrow,
                                            GAMEUTIL_get_riding_horse_object(s->owner));

        if (r == 1) {
            s->end.q = clip.pos.q;
            s->hit = r;
        }
    }
}

/* Riding camera nudge from the change in player position relative to the horse.
 * The yaw clamp reads -yaw through a pointer to the yaw local (taken just before
 * the multiply), so gcc keeps the scaled yaw in $f20 through the clamp and flip.
 * The pitch scale is copied from the yaw scale after the status call and passed
 * through an empty asm that also reads the yaw scale, so the limit is copied
 * from $f22 rather than $f20. */
static void func_0006EF28(float *dst, char *w, float *p2, float *p3, float *p4)
{
    struct {
        Vec d;
        Vec p;
        Vec q;
        int one;
        float yaw;
        float pitch;
    } L __attribute__((aligned(16)));
    int horse;
    int st;
    float f20;
    float f21;
    register float f22 asm("$f22");
    float *yp;
    float yaw;

    f20 = 0.0f;
    L.yaw = f20;
    L.pitch = f20;
    horse = (int)GAMEUTIL_get_riding_horse_object(*(void **)(w + 4));
    if (horse != 0) {
        L.one = 1;
        st = GAMEUTIL_get_horse_move_status(&L.one, horse);
        f22 = f20;
        __asm__("" : "+f"(f22) : "f"(f20));
        f21 = f22;
        if (GAMEUTIL_is_player_obj_standing_on_horse(*(int *)(w + 4)) == 1) {
            f20 = 2.0f;
            f22 = 0.299999985f;
            f21 = 0.015f;
        } else if (st == 1) {
            f22 = 0.19999999f;
            f21 = 0.01f;
            f20 = f22;
        }
        if (0.0f < f21) {
            char *layout;

            L.p.q = *(s128 *)*(char **)(GetLayoutClass(*(void **)(w + 4)) + 0x134);
            layout = GetLayoutClass((void *)horse);
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 :
                                 : "r"(&L.d), "r"(&L.p), "r"(*(char **)(layout + 0x134))
                                 : "memory");
            if (*(int *)(w + 0x1A4) == 1) {
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyz vf5, vf5, vf6\n"
                                     "sqc2 vf5, 0x0(%0)\n"
                                     :
                                     : "r"(&L.q), "r"(&L.d), "r"(w + 0x1B0)
                                     : "memory");
                GAMEUTIL_get_divide_vector_value(&L.yaw, &L.pitch, 0, &L.q, p2, p3, p4);
                yp = &f20;
                f20 = L.yaw * f20;
                L.yaw = f20;
                L.pitch = L.pitch * f22;
                if (f20 < 0.0f ? f21 < -*yp : f21 < f20) {
                    if (0.0f <= f20)
                        L.yaw = f21;
                    else {
                        f20 = -f21;
                        L.yaw = f20;
                    }
                }
                if (L.pitch < 0.0f ? f21 < -L.pitch : f21 < L.pitch) {
                    if (0.0f <= L.pitch)
                        L.pitch = f21;
                    else
                        L.pitch = -f21;
                }
                if (*(int *)(w + 0x298) == 1) {
                    f20 = -L.yaw;
                    L.yaw = f20;
                }
            }
            *(int *)(w + 0x1A4) = 1;
            *(s128 *)(w + 0x1B0) = L.d.q;
        } else {
            *(int *)(w + 0x1A4) = 0;
        }
    } else {
        *(int *)(w + 0x1A4) = 0;
    }
    yaw = GAMEUTIL_increase_yaw(0, get_merge_yaw_nico_yaw_pitch_cntrl(w + 0xC), L.yaw);
    GAMEUTIL_get_direction_by_yaw_pitch(dst, yaw,
                                        GAMEUTIL_increase_pitch(0, 0, get_merge_pitch_nico_yaw_pitch_cntrl(w + 0xC),
                                                                L.pitch, 1.4835299f, -1.4835299f));
}

/* Sight-on camera yaw update: takes the actor's local Z direction (yaw/pitch at
 * sp+0x20/0x24), aims from the target layout position (+0x29C height offset,
 * VU0 vsub.xyz into +0x1F0) to get yaw/pitch at +0x200/+0x204, adds
 * func_0006F578's offset into +0x208 and clamps it against +0x2C4..+0x2CC when
 * +0x2BC or +0x2C0 is set. Mode 1 resets the two spring interpolators (+0x22C,
 * +0x250); otherwise they are driven by gcGlobalVar.dt with the dead zone
 * +0x2B0/+0x2B4, then +0x280 is clamped when +0x2B8 is set. The yaw zero store
 * comes before the pitch one. The $f1 pin on the +0x208 load in the
 * dead-zone-free path is needed. func_0006F578 is called as returning a float
 * (its tail call's result) and with both float arguments in place. */
static void func_0006F230(char *w, float a, float b, int mode)
{
    Vec dir;
    Vec v;
    float yaw;
    float pitch;
    float y;
    float lo;
    float hi;
    float d;
    int in;
    char *n = w + 0x1F0;

    {
        int o4 = I(4);
        yaw = 0.0f;
        pitch = 0.0f;
        GAMEUTIL_get_local_directionZ(&dir, (void *)o4);
    }
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, &dir);
    y = yaw;
    memset(&v, 0, 0x10);
    dir.q = **(s128 **)(GetLayoutClass((void *)I(4)) + 0x134);
    dir.v.y += F(0x29C);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(n), "r"(w + 0x1D0), "r"(&dir)
                         : "memory");
    GAMEUTIL_check_and_get_normalize_vector(n, 0, n);
    GAMEUTIL_get_yaw_pitch_by_direction(w + 0x200, w + 0x204, n);
    F(0x208) = GAMEUTIL_increase_yaw(0, F(0x200),
                                     ((float (*)(char *, float, float, int))func_0006F578)(w, a, b, mode));
    if (I(0x2BC) == 1 || I(0x2C0) == 1) {
        lo = GAMEUTIL_increase_yaw(0, y, F(0x2C4));
        hi = GAMEUTIL_increase_yaw(0, y, F(0x2C8));
        F(0x208) = GAMEUTIL_get_limit_clip_yaw_abs(0, F(0x208), lo, hi, GAMEUTIL_increase_yaw(0, y, F(0x2CC)));
    }
    if (mode == 1) {
        reset_double_spring_interp_cntrl(w + 0x22C, 0.0f);
        v.v.x = y;
        reset_double_spring_interp_cntrl3D(w + 0x250, &v);
        return;
    }
    v.v.y = F(0x204);
    if (F(0x2B0) == 0.0f && F(0x2B4) == 0.0f) {
        doit_double_spring_interp_cntrl(w + 0x22C, 0.0f, gcGlobalVar.dt, 0);
        {
            register float t asm("$f1") = F(0x208);
            v.v.x = t;
        }
        doit_double_spring_interp_cntrl3D(w + 0x250, &v, 0, gcGlobalVar.dt);
    } else {
        in = 1;
        d = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(F(0x280), F(0x208));
        if (0.0f <= d) {
            if (d < F(0x2B0))
                in = 0;
        } else if (F(0x2B4) < d)
            in = 0;
        {
            float x = in == 1 ? F(0x248) : d;
            doit_double_spring_interp_cntrl(w + 0x22C, x, gcGlobalVar.dt, 0);
        }
        if (in == 1)
            v.v.x = GAMEUTIL_increase_yaw(0, F(0x208), -F(0x248));
        else
            v.v.x = F(0x280);
        doit_double_spring_interp_cntrl3D(w + 0x250, &v, 0, gcGlobalVar.dt);
    }
    if (I(0x2B8) == 1) {
        lo = GAMEUTIL_increase_yaw(0, y, F(0x2C4));
        hi = GAMEUTIL_increase_yaw(0, y, F(0x2D0));
        F(0x280) = GAMEUTIL_get_limit_clip_yaw_abs(0, F(0x280), lo, hi, GAMEUTIL_increase_yaw(0, y, F(0x2D4)));
    }
}

/* Hope yaw offset spring (+0x20C): driven toward the turn offset for the base
   yaw rotation direction. is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl
   is called here without its float arguments. */
static void func_0006F578(char *w, int reset, float speed)
{
    int dir;
    float v;
    char *ctl;

    if (reset == 1) {
        reset_double_spring_interp_cntrl(w + 0x20C, 0.0f);
        return;
    }
    ctl = w + 0xC;
    v = 0.0f;
    dir = 0;
    if (*(int *)w == 1) {
        if (((int (*)(void *))is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl)(ctl) == 1) {
            if (v < speed) {
                dir = 1;
            } else {
                dir = -1;
            }
        }
    } else {
        float radi = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(get_base_yaw_nico_yaw_pitch_cntrl(ctl),
                                                              *(float *)(w + 0x150));
        if (0.34906587f <= radi) {
            dir = 1;
        } else if (radi <= -0.34906587f) {
            dir = -1;
        }
    }
    if (dir == 1) {
        v = *(float *)(w + 0x2A8);
    } else if (dir == -1) {
        v = *(float *)(w + 0x2AC);
    } else {
        float lo = *(float *)(w + 0x2A0);
        float lim = *(float *)(w + 0x228);
        float hi;
        if (lo < lim) {
            v = lo;
        } else if (lim < (hi = *(float *)(w + 0x2A4))) {
            v = hi;
        } else {
            v = lim;
        }
    }
    doit_double_spring_interp_cntrl(w + 0x20C, v, gcGlobalVar.dt, 0);
}

/* func_0006ED88 is called with the float before the flag: with its own
   prototype the argument setup order differs from the Original. */
void doit_nico_sight_on(char *o, float f0, float f1, float f2)
{
    int on = is_doing_nico_sight_on((int *)o);

    if (on != 1)
        return;
    func_0006F8E0(o, f1, f2);
    ((void (*)(void *, float, int))func_0006ED88)(o, f0, 0);
    func_0006F230(o, f1, f2, 0);
    *(int *)(o + 0x14C) = 0;
    if (*(int *)(o + 0x294) == 2) {
        char *q = o + 0xC;
        int ok = 0;

        if (*(int *)o == on) {
            if (!GAMEUTIL_is_nearly_equal_zero(get_base_yaw_move_nico_yaw_pitch_cntrl(q), 0.0003f))
                ok = 1;
        } else {
            if (GAMEUTIL_get_difference_yaw_and_yaw(get_base_yaw_nico_yaw_pitch_cntrl(q), *(float *)(o + 0x150)) >=
                0.17453293f)
                ok = 1;
        }
        if (ok == 1) {
            float r = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(*(float *)(o + 0x280), *(float *)(o + 0x270));

            if (!GAMEUTIL_is_nearly_equal_zero(r, 0.0003f)) {
                if (r > 0.0f)
                    func_00070788(o);
                else
                    func_00070760(o);
            }
        }
        func_00070710((void **)o, *(float *)(o + 0x280));
    } else if (*(int *)(o + 0x294) == on) {
        on = *(int *)(o + 0x2B8);

        if (on == *(int *)(o + 0x294)) {
            float dir[4];
            float yp[2];
            float zero = 0.0f;

            yp[0] = zero;
            yp[1] = zero;
            GAMEUTIL_get_local_directionZ(dir, *(void **)(o + 4));
            GAMEUTIL_get_yaw_pitch_by_direction(&yp[0], &yp[1], dir);
            if (GAMEUTIL_get_difference_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yp[0], *(float *)(o + 0x2C4)),
                                                    *(float *)(o + 0x200)) >= 2.268927812576294f)
                *(int *)(o + 0x14C) = on;
        }
    }
}

/* Sight-on base yaw driver: forces mode 1 when +0x14C is set, otherwise runs
 * func_0006FC58, then (while +0x290 is set) picks the turn state through
 * func_00070788/func_00070760/func_000708C0, either from
 * is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl (mode 1) or from the
 * yaw gap to +0x150 (15 degree threshold when the motion is still, 10 degrees
 * plus SCRPlayableCharaTurnDirectInput scaled by GAMEUTIL_get_dist_ratio
 * otherwise), records +0x1A0, then resets the base yaw from the actor's local Z
 * direction. Mode 2 sets the temporary stop flag before
 * doit_nico_yaw_pitch_cntrl. In the yaw/pitch join block the actor load comes
 * first (the Original copies it into the three branch delay slots) and the dir
 * address is pinned to $4 ahead of the zero stores, held there by an empty asm. */
static void func_0006F8E0(char *w, float a, float b)
{
    float dir[4];
    float yaw;
    float pitch;
    char *c = w + 0xC;
    int prev;
    int s;
    float d;
    float r;
    int still;
    int h;
    char *m;

    if (I(0x14C) == 1) {
        I(0) = 1;
        goto stop;
    }
    prev = I(0);
    func_0006FC58(w, a, b);
    if (I(0x290) == 0) {
        if (I(0) == 2)
            func_000707B0(w, prev, 1);
    } else {
        s = I(0);
        if (s == 1) {
            if (is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(c, a, b) == s) {
                if (a > 0.0f)
                    func_00070788(w);
                else if (a < 0.0f)
                    func_00070760(w);
                else
                    func_000708C0(w);
            } else {
                func_000708C0(w);
            }
        } else {
            d = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(get_base_yaw_nico_yaw_pitch_cntrl(c), F(0x150));
            h = (int)GAMEUTIL_get_riding_horse_object((void *)I(4));
            if (h == 0)
                h = I(4);
            m = GAMEUTIL_get_motion_kind(h);
            if (m != 0 && *(int *)(m + 0x74) != 0)
                still = 0;
            else
                still = 1;
            if (prev != 2)
                I(0x1A0) = 0;
            if (still == 1) {
                float t = 0.26179937f;
                if (d < 0.0f ? -d > t : d > t) {
                    if (d > 0.0f)
                        func_00070788(w);
                    else
                        func_00070760(w);
                    I(0x1A0) = 1;
                } else {
                    func_000708C0(w);
                    I(0x1A0) = 0;
                }
            } else {
                r = GAMEUTIL_get_dist_ratio(d < 0.0f ? -d : d, 0.17453293f, 0.6981317f);
                if (d < 0.0f ? d < -0.17453293f : d > 0.17453293f) {
                    if (d > 0.0f) {
                        func_00070788(w);
                        SCRPlayableCharaTurnDirectInput(I(4), r);
                    } else {
                        func_00070760(w);
                        SCRPlayableCharaTurnDirectInput(I(4), -r);
                    }
                    I(0x1A0) = 1;
                } else {
                    func_000708C0(w);
                    SCRPlayableCharaTurnDirectInput(I(4), r);
                    I(0x1A0) = 0;
                }
            }
            func_000707B0(w, prev, 0);
        }
        {
            int o = I(4);
            register float *dp __asm__("$4") = dir;
            __asm__ __volatile__("" : : "r"(dp));
            yaw = 0.0f;
            pitch = 0.0f;
            GAMEUTIL_get_local_directionZ(dp, (void *)o);
        }
        GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
        set_base_yaw_nico_yaw_pitch_cntrl(c, yaw);
    }
    if (I(0) == 2) {
stop:
        set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(c, 1);
    } else {
        set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(c, 0);
    }
    doit_nico_yaw_pitch_cntrl(c, a, b);
}

/* Base yaw target: the camera's boss interest direction when the stick is
   idle (mode 2), otherwise zero (mode 1). */
static void func_0006FC58(char *o, float f0, float f1)
{
    struct {
        s128 boss;
        s128 look;
        s128 dir;
    } v;
    char *s4 = o + 0xC;
    void *cam;
    int a;
    int b;
    int c;
    int d;

    cam = get_game_camera(get_main_cameraman());
    a = is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(s4);
    if (a == 1) {
        b = is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(s4);
        if (b == a && f0 == 0.0f && f1 == 0.0f) {
            c = get_boss_interest_position_game_camera(&v.boss, cam);
            if (c == b) {
                get_look_at_position_game_camera(&v.look, cam);
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                     "lqc2 vf6, 0x0(%1)\n"
                                     "vsub.xyz vf5, vf5, vf6\n"
                                     "sqc2 vf5, 0x0(%2)\n"
                                     :
                                     : "r"(&v.boss), "r"(&v.look), "r"(&v.dir)
                                     : "memory");
                d = GAMEUTIL_check_and_get_normalize_vector(&v.dir, 0, &v.dir);
                if (d == c && GAMEUTIL_get_yaw_pitch_by_direction(o + 0x150, o + 0x154, &v.dir) == d) {
                    *(float *)(o + 0x150) =
                        GAMEUTIL_increase_yaw(0, *(float *)(o + 0x150), -*(float *)(s4 + 0x7C));
                    *(int *)o = 2;
                    return;
                }
            }
        }
    }
    {
        s128 z = ZeroVector;

        *(int *)o = 1;
        *(s128 *)(o + 0x150) = z;
    }
}

#undef I
#undef F
#undef Q

float get_object_local_merge_yaw_nico_sight_on(Nico *nico)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, nico->obj.obj);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return GAMEUTIL_increase_yaw(0, GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, nico->yaw), nico->merge);
}

void get_radiate_direction_nico_sight_on(void *out, char *p)
{
    float yaw = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x280), *(float *)(p + 0x248));
    float pitch =
        GAMEUTIL_increase_pitch(0, 0, *(float *)(p + 0x284), 0.0f, 1.483529806137085f, -1.483529806137085f);

    GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, pitch);
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int is_enable_reach_src_yaw_nico_sight_on(float *out, char *w, float yaw)
{
    float dir[4];
    float y;
    float p;
    float center;
    float left;
    float right;
    float yv;

    if (out != 0)
        *out = 0;
    if (*(int *)(w + 0x2B8) == 1) {
        y = 0.0f;
        p = 0.0f;
        GAMEUTIL_get_local_directionZ(dir, *(void **)(w + 4));
        GAMEUTIL_get_yaw_pitch_by_direction(&y, &p, dir);
        yv = y;
        center = GAMEUTIL_increase_yaw(0, yv, *(float *)(w + 0x2C4));
        if (*(int *)(w + 0x2BC) == 1)
            left = GAMEUTIL_increase_yaw(0, yv, *(float *)(w + 0x2C8));
        else
            left = GAMEUTIL_increase_yaw(0, yv, *(float *)(w + 0x2D0));
        if (*(int *)(w + 0x2C0) == 1)
            right = GAMEUTIL_increase_yaw(0, yv, *(float *)(w + 0x2CC));
        else
            right = GAMEUTIL_increase_yaw(0, yv, *(float *)(w + 0x2D4));
        if (GAMEUTIL_is_between_yaw_and_yaw_extend_abs(yaw, center, left, right))
            return 1;
        if (out != 0) {
            float d1 = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(left, yaw);
            float d2 = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(right, yaw);

            if (ABS(d1) < ABS(d2))
                *out = d1;
            else
                *out = d2;
        }
        return 0;
    }
    return 1;
}

void set_parameter_nico_sight_on(char *p, int i290, int i294, int i298, int i2B8, int i2BC, int i2C0, float f29C,
                                 float a2A0, float a2A4, float a2A8, float a2AC, float a2B0, float a2B4, float a2C4,
                                 float y0, float y1, float y2, float y3, float bd1, float bd3, float oy0, float oy1,
                                 float oy2, float oy3, float oy4, float oy5, float oy6, float oy7, float oy8,
                                 int byMode, float by0, float by1, float by2, float by3, float by4, float by5,
                                 float op1, float op2, float op3, float op4, float op5, float op6, float op7,
                                 float op8, int bpMode, float bp0, float bp1, float bp2, float bp3, float bp4,
                                 float bp5)
{
    char *c;

    *(int *)(p + 0x290) = i290;
    *(int *)(p + 0x294) = i294;
    *(int *)(p + 0x298) = i298;
    *(int *)(p + 0x2B8) = i2B8;
    *(int *)(p + 0x2BC) = i2BC;
    *(int *)(p + 0x2C0) = i2C0;
    *(float *)(p + 0x2A0) = a2A0 * 0.017453292519943295f;
    *(float *)(p + 0x2AC) = a2AC * 0.017453292519943295f;
    *(float *)(p + 0x2B0) = a2B0 * 0.017453292519943295f;
    *(float *)(p + 0x2B4) = a2B4 * 0.017453292519943295f;
    *(float *)(p + 0x2C4) = a2C4 * 0.017453292519943295f;
    *(float *)(p + 0x2A4) = a2A4 * 0.017453292519943295f;
    *(float *)(p + 0x2A8) = a2A8 * 0.017453292519943295f;
    *(float *)(p + 0x29C) = f29C;
    *(float *)(p + 0x2C8) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x2C4), y0 * 0.017453292519943295f);
    *(float *)(p + 0x2CC) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x2C4), y1 * 0.017453292519943295f);
    *(float *)(p + 0x2D0) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x2C4), y2 * 0.017453292519943295f);
    *(float *)(p + 0x2D4) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x2C4), y3 * 0.017453292519943295f);
    c = p + 0xC;
    set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(c, 0.0f, bd1, 0.0f, bd3);
    set_offset_yaw_parameter_nico_yaw_pitch_cntrl(c, oy0, oy1, oy2, oy3, oy4, oy5, oy6, oy7, oy8);
    if (*(int *)(p + 0x290) == 0)
        set_base_yaw_parameter_nico_yaw_pitch_cntrl(c, byMode, by0, by1, by2, by3, by4, by5);
    else
        set_base_yaw_parameter_nico_yaw_pitch_cntrl(c, byMode, 0.0f, 0.0f, 0.0f, 0.0f, by4, by5);
    set_offset_pitch_parameter_nico_yaw_pitch_cntrl(c, 0.0f, op1, op2, op3, op4, op5, op6, op7, op8);
    set_base_pitch_parameter_nico_yaw_pitch_cntrl(c, bpMode, bp0, bp1, bp2, bp3, bp4, bp5);
    set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(c, 80.0f, -80.0f);
}

void set_option_parameter_nico_sight_on(void *work, int yaw, int pitch, float ratio)
{
    void *control;

    control = (char *)work + 0xC;
    set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(control, yaw);
    set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(control, pitch);
    set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(control, ratio);
    set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(control, ratio);
}

void begin_nico_sight_on(Sight *s, void *target, int arg, float f)
{
    Vec4a v2;
    Vec4a v;
    void *yp = s->yp;

    memset(&v, 0, sizeof(v));
    v.x = func_000706D0(target);
    s->on = 1;
    s->target = target;
    s->arg = arg;
    v2 = v;
    begin_nico_yaw_pitch_cntrl(yp, func_000706D0(target), 0.0f);
    s->f14C = 0;
    s->q150 = ZeroVector;
    reset_double_spring_interp_cntrl3D(s->spring, &v2);
    s->f1A0 = 0;
    s->f1A4 = 0;
    s->q1B0 = ZeroPoint;
    func_0006ED88((Snipe *)s, 1, f);
    func_0006F230((char *)s, 0.0f, 0.0f, 1);
}

void end_nico_sight_on(Sight *s)
{
    s->on = 0;
    s->target = 0;
    s->arg = 0;
    end_nico_yaw_pitch_cntrl(s->yp);
}

int is_doing_nico_sight_on(int *arg0)
{
    return *arg0 != 0;
}

float get_ofst_yaw_nico_sight_on(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x248));
}

float get_ofst_pitch_nico_sight_on(void)
{
    return 0.0f;
}

float get_base_yaw_nico_sight_on(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x280));
}

float get_object_local_base_yaw_nico_sight_on(Nico *nico)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, nico->obj.obj);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, nico->yaw);
}

float get_base_pitch_nico_sight_on(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x284));
}

float get_merge_yaw_nico_sight_on(char *p)
{
    return GAMEUTIL_increase_yaw(0, *(float *)(p + 0x280), *(float *)(p + 0x248));
}

float get_merge_pitch_nico_sight_on(char *p)
{
    return GAMEUTIL_increase_pitch(0, 0, *(float *)(p + 0x284), 0.0f, 1.48352985f, -1.48352985f);
}

float get_hope_yaw_nico_sight_on(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x208));
}

float get_hope_pitch_nico_sight_on(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x204));
}

void get_snipe_position_nico_sight_on(char *dst, char *src)
{
    *(s128 *)(dst + 0x0) = *(s128 *)(src + 0x1C0);
}

int get_predict_hit_position_nico_sight_on(Vec4 *out, char *p)
{
    out->q = ((Vec4 *)(p + 0x1D0))->q;
    return ((Vec4 *)(p + 0x1D0))[1].i[0];
}

void get_hope_camera_direction_nico_sight_on(void *out, char *w)
{
    float yaw;
    char *c;

    c = w + 0xC;
    yaw = get_base_yaw_nico_yaw_pitch_cntrl(c);
    GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, get_base_pitch_nico_yaw_pitch_cntrl(c));
}

static float func_000706D0(void *obj)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, obj);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return yaw;
}

/* Turns the horse being ridden (or the actor) to the given yaw. */
static void func_00070710(void **o, float ang)
{
    void *h = GAMEUTIL_get_riding_horse_object(o[1]);

    GAMEUTIL_act_axis_rot_root_quaternion_abs(h != 0 ? h : o[1], ang, YUnitVector);
}

static void func_00070760(void *a)
{
    func_000708E0(a, ScriptCtrlDef_SCRPlayerSightOnTurnLeft, ScriptCtrlDef_SCRHorseSightOnTurnLeft);
}

static void func_00070788(void *a)
{
    func_000708E0(a, ScriptCtrlDef_SCRPlayerSightOnTurnRight, ScriptCtrlDef_SCRHorseSightOnTurnRight);
}

/* Sets the camera spring target from the base yaw and pitch (resetting the
 * spring unless mode is 2, else storing the target directly), steps it, then
 * moves the base yaw (when flag is 1) and pitch toward it. The pinned `two` in
 * a2 is reused for the compare and the call argument; the target copy goes
 * through two 64-bit halves pinned to v1 and v0, as in the Original. */
static void func_000707B0(char *obj, int mode, int flag)
{
    Vec4f v, src;
    register int two __asm__("$6");
    src.f[0] = get_base_yaw_nico_yaw_pitch_cntrl(obj + 0xC);
    src.f[1] = get_base_pitch_nico_yaw_pitch_cntrl(obj + 0xC);
    src.f[2] = 0;
    src.f[3] = 0;
    two = 2;
    {
        register long a asm("$3") = src.l[0];
        register long b asm("$2") = src.l[1];
        v.l[0] = a;
        v.l[1] = b;
    }
    if (mode != two) {
        ((void (*)(void *, void *, int))reset_double_spring_interp_cntrl3D)(obj + 0x160, &v, two);
    } else {
        *(s128 *)(obj + 0x190) = *(s128 *)&v;
    }
    doit_double_spring_interp_cntrl3D(obj + 0x160, obj + 0x150, 0, gcGlobalVar.dt);
    if (flag == 1) {
        update_base_yaw_nico_yaw_pitch_cntrl(obj + 0xC,
                                             GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(
                                                 get_base_yaw_nico_yaw_pitch_cntrl(obj + 0xC), *(float *)(obj + 0x190)));
    }
    update_base_pitch_nico_yaw_pitch_cntrl(obj + 0xC,
                                           GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(
                                               get_base_pitch_nico_yaw_pitch_cntrl(obj + 0xC), *(float *)(obj + 0x194)));
}

static void func_000708C0(void *a)
{
    func_000708E0(a, 0, ScriptCtrlDef_SCRHorseSightOnTurnNone);
}

/* Requests the turn motion: on the horse when riding, else on the player. */
static void func_000708E0(SightActor *a, int playerKey, int horseKey)
{
    void *horse;

    if (GAMEUTIL_is_player_obj(a->obj) == 1) {
        horse = GAMEUTIL_get_riding_horse_object(a->obj);
        if (horse) {
            setHorseForceScriptKey(horse, horseKey);
        } else {
            SCRRequestMotionDirect(a->obj, playerKey);
        }
    }
}

/* Raises the time attack completion alert once every item of the current
   difficulty has been collected. */
static void func_00070978(void)
{
    TimeAttackItemList *list = &SH_TimeAttackItemListDEFAULT;
    int count = list->count;
    TimeAttackItem *e = list->items;
    int i;
    int hard = getGameHardMode();
    int normalOk;
    int hardOk;
    int done[2];

    dispCompleteAlertNormal = dispCompleteAlertHard = 0;
    normalOk = hard == 0;
    hardOk = hard != 0;
    mcGetCompleteTimeAttack(&done[0], &done[1]);
    for (i = 0; i < count; i++) {
        if (hard == 0) {
            if (normalOk && e[i].normalFlag && !_omakeGetFlagChk(e[i].normalFlag)) {
                normalOk = 0;
            }
        } else {
            if (hardOk && e[i].hardFlag && !_omakeGetFlagChk(e[i].hardFlag)) {
                hardOk = 0;
            }
        }
    }
    if (done[0] == 0) {
        if (normalOk || hardOk) {
            dispCompleteAlertNormal = done[0] = 1;
        }
    } else if (done[1] == 0) {
        if (normalOk || hardOk) {
            dispCompleteAlertHard = done[1] = 1;
        }
    }
    mcSetCompleteTimeAttack(done[0], done[1]);
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *dldResolveRe(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void nico_setOmakeItemFlag(void *obj)
{
    char *c = GetLayoutClass(obj);
    char *g;
    unsigned int *s;
    int *it;
    int f;

    gameflowSetPauseEnable(0);
    g = GetLayoutClass(SCRGetGetGeometryPointerLegalParentObj(c + 0xC0));
    s = (unsigned int *)dldResolve((unsigned int *)(*(char **)(g + 0x1A4) + 0x10));
    gStatGobjDispGflagSet(s);
    it = (int *)dldResolveRe(s);
    if (getGameHardMode())
        f = it[2];
    else
        f = it[0];
    if (f != 0) {
        _omakeGetFlagSet(f);
        func_00070978();
    }
}
