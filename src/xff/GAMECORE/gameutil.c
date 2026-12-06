/*
 * GAMEUTIL: gameplay utility functions (GAMECORE Source group
 * GAMEUTIL_get_boss_interest_position .. getFreeModeRevAngleVelRatio).
 * No Original file name is known; the name follows the GAMEUTIL_ prefix.
 * Functions are in Original address order. The file is built with
 * -fno-strict-aliasing (config/ee_cflags.json): two of its functions
 * only match without type-based alias analysis.
 */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    float x, y, z, w;
} Vec4f;
typedef struct {
    char p0[0x2B0];
    char playerGroup[8];
    char bossGroup[4];
} GcGlobalVar;
typedef struct {
    char p0[0x54];
    int node;
    char p58[0x18];
    s128 ofs;
    char p80[0x10];
} InterestData;
typedef struct {
    float angle;   /* 0x00 */
    float len;     /* 0x04 */
    float diff;    /* 0x08 */
    float ratio;   /* 0x0C */
    int crossed;   /* 0x10 */
    int near;      /* 0x14 */
    int mode;      /* 0x18 */
    char cntrl[0x20]; /* 0x1C */
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
} Look;
typedef struct {
    char *obj;
    int valid;
    int attr;
    int pad0C;
    long parent;
    long pad18;
    s128 normal;
    s128 pos;
    s128 q40;
    char *geom;
} ColPlaneInfo;
typedef union { s128 q; float f[4]; } U128;
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct {
    char pad0[0x134];
    Vec4 *pos;
} LayoutClass;
typedef struct { int x0; int x4; int x8; int xC; int x10; } PadManagerData;
typedef struct {
    float current;
    float target;
    float velocity;
    float ratio;
    int changedSide;
    int active;
    int mode;
    char interpolation[0x20];
} LookAtOffset;
typedef struct { int a, b, c, pad; long d; long pad2; Vec4 n; Vec4 p0; Vec4 p1; int e; } ColPlane;
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef union {
    u_long128 words[3];
    struct {
        u_long128 first;
        u_long128 second;
        int count;
    } fields;
} PositionFilter;
typedef struct {
    Vec4 current;
    Vec4 previous;
    int updated;
    float threshold;
} PositionFilterState;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { int a; int b; void *buf; int c; } RecordInfo;
typedef struct {
    int size;
    int max;
    char *buf;
    int n;
} DataRecord;
typedef struct {
    int cur;
    int prev;
    int last_changed;
    float time;
} StatusManager;

extern s128 YUnitVector;
extern s128 ZeroPoint;
extern char gcGlobalVar[];
extern int D_00179AE8;
extern s128 D_00179AF0;
extern int *isysGroupForFirst(void *, int);
extern void isysGroupForExit(void *, int);
extern int *isysGroupForNext(int *, int);
extern int nico_playerIsActingSightOn(void *);
extern int func_0000A898(s128 *);
extern int bossStatBootChk(void);
extern int get_interest_type_camera_lws_animation(void);
extern int get_interest_type_camera_lws_animation_data(InterestData *, int, void *);
extern int GAMEUTIL_get_node_quaternion_posi_by_id(void *, void *, void *, int);
extern void GetOffsetPositionQuaternion(s128 *, s128 *, s128 *, s128 *);
extern char *GetCharacterClass(void *);
extern int GetSkeletonFocusNode(void *);
extern int GAMEUTIL_get_node_posi_by_id(void *, void *, int);
extern char *bossStatGetActiveBoss(void);
extern void bossStatGetBossCloudPos(s128 *, void *);
extern void iosGetExceptAxisVector(void *, void *, void *);
extern int GAMEUTIL_check_and_get_normalize_vector(void *, float *, void *);
extern float iosGetACosfExact(float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_doit_interp_ratio_cntrl(void *, float);
extern float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern void *GAMEUTIL_get_parent_object(void *);
extern int GAMEUTIL_get_parent_collision_attribute(long *, char *);
extern char *GetLayoutClass(void *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern char RO_0017C728[];
extern char RO_0017C738[];
extern char RO_0017C750[];
extern char RO_0017C768[];
extern char RO_0017C778[];
extern char RO_0017C788[];
extern void kColor(int, float, float, float, float);
extern void kPrintf(int x, int y, const char *fmt, ...);
void GAMEUTIL_set_parameter_col_plane_info_filter(char *p, float f1, float f2);
extern int D_00179AD0;
extern int D_00179AD4;
extern int D_00179AD8;
extern int D_00179ADC;
extern int D_00179AE0;
extern int D_00179AE4;
extern char *GetScriptCharacterClass(int);
extern int *DldSysUndefSymbol;
extern s128 All1Vector;
extern PadManagerData padManagerData;
void GAMEUTIL_get_1p_left_analog_input_extend(float *x, float *z, int mode, float threshold);
extern void iosPadGetXZInputLwithThreshold(float *, void *, float);
extern void iosPadGetXZInputLwithThresholdIndepAxis(float *, void *, float);
extern void iosPadGetXZInputR(float *, void *);
int GAMEUTIL_is_horse_obj_contact_ground(void **output, void *actor);
int GAMEUTIL_get_horse_move_status(int *out, void *actor);
int GAMEUTIL_is_player_obj(void *actor);
extern int ControlMode_PLAYER_SWIM;
extern int ControlMode_PLAYER_SWIM_MOVE;
extern int ControlMode_PLAYER_SWIM_DASH;
extern int GAMEUTIL_check_parent_flag(void *);
extern void *get_main_cameraman_camera_obj(void);
extern void *get_camera_position(void *);
extern void GetStageCenter(Vec4 *, void *);
extern int ControlMode_PLAYER_RIDING_STAND;
extern int ControlMode_PLAYER_RIDING_STAND_END;
extern int ControlMode_PLAYER_RIDINGSTAND_WEAPON;
extern int ControlMode_PLAYER_RIDING_STD_BOW;
extern int ControlMode_PLAYER_RIDING_STD_BOW_NO_SYNC;
extern int ControlMode_PLAYER_RIDING_STD_BOW_CANCEL;
extern void GetMotionNodePos(void *, void *, int, int);
extern char *GAMEUTIL_get_motion_kind(void *);
extern int *SkelFocusDef_PLAYER_HEAD;
extern int ControlMode_HORSE_WALK;
extern int ControlMode_HORSE_TURN_WALK;
extern int ControlMode_HORSE_RUN_N;
extern int ControlMode_HORSE_TURN_RUN_N;
extern int ControlMode_HORSE_RUN;
extern int ControlMode_HORSE_TURN_RUN;
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
void GAMEUTIL_reset_move_angle(int *arg0);
extern float GAMEUTIL_get_interp_value_ratio_pow(float, float, float, float);
extern float GAMEUTIL_get_new_velocity(float, float, float, float, float);
extern float GAMEUTIL_get_velocity_by_diff_move(int, float, float, float, float);
extern void GAMEUTIL_constructor_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *, int);
void GAMEUTIL_reset_look_at_vs_offset(LookAtOffset *offset);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_param_interp_ratio_cntrl(void *, float, float);
float GAMEUTIL_doit_look_at_vs_offset_vec(Look *s, void *unused, void *dir, void *mtx, void *target, void *axis, float unused_f, float speed);
void GAMEUTIL_init_col_plane_info_filter(char *f, float first, float second);
extern char RO_0017C798[];
extern char RO_0017C7B8[];
float GAMEUTIL_disp_col_plane_info_debug(char *plane, float x, float y, float dy);
void GAMEUTIL_reset_position_filter(PositionFilter *filter, u_long128 *position);
void GAMEUTIL_set_parameter_position_filter(void *arg0, float fparg0);
extern void ConstructorCollisionDynamics(int);
extern s128 ZeroVector;
extern void ConvertFromCollisionPointToDynamics(s128 *, void *);
void GAMEUTIL_set_data_by_dynamics_collision_info(char *o, void *src, int filter);
extern void FilterCopyCollisionDynamics(void *, void *);
extern void CopyCollisionDynamics(void *, void *);
extern void GetCollisionDBCurrentPointOnLastPlane(void *, void *, void *);
extern int GAMEUTIL_is_nearly_equal_zero3D(void *, float);
extern void iosFree(void *);
extern void *iosMallocAlign(void *, int, int);
extern void *memcpy(void *, const void *, unsigned int);

int GAMEUTIL_get_boss_interest_position(s128 *out, int mode)
{
    InterestData data;
    s128 q;
    s128 p;
    void **it;
    void *boss = 0;
    void *player;
    void *obj;
    s128 *pq;
    s128 *pp;
    void *b;
    int ok;
    int type;

    obj = 0;
    for (it = isysGroupForFirst(((GcGlobalVar *)gcGlobalVar)->bossGroup, 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = *it;
        boss = obj;
        break;
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    obj = 0;
    player = 0;
    for (it = isysGroupForFirst(((GcGlobalVar *)gcGlobalVar)->playerGroup, 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = *it;
        player = obj;
        break;
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    ok = nico_playerIsActingSightOn(player);
    if (ok == 1 && func_0000A898(out) == ok)
        return ok;
    if (D_00179AE8 == 0) {
        *out = D_00179AF0;
        return 1;
    }
    if (boss != 0) {
        ok = bossStatBootChk() > 0;
        if (ok == 1) {
            type = get_interest_type_camera_lws_animation();
            if (type != 0) {
                if (get_interest_type_camera_lws_animation_data(&data, type, boss) == ok &&
                    GAMEUTIL_get_node_quaternion_posi_by_id(pq = &q, pp = &p, boss, data.node) == ok) {
                    GetOffsetPositionQuaternion(out, pp, &data.ofs, pq);
                    return 1;
                }
            } else {
                if (GAMEUTIL_get_node_posi_by_id(out, boss,
                        GetSkeletonFocusNode(*(char **)(GetCharacterClass(boss) + 0x750) + 0x10)) == ok)
                    return ok;
            }
        }
    }
    if (mode == 1) {
        b = bossStatGetActiveBoss();
        if (b != 0) {
            bossStatGetBossCloudPos(out, b);
            ((Vec4f *)out)->y += 140.0f;
            return 1;
        }
    }
    *out = ZeroPoint;
    return 0;
}

static inline float vdot(void *a, void *b)
{
    register float r asm("$2");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b) : "memory");
    return r;
}

static inline void vcross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vscale(void *out, void *a, float s)
{
    __asm__ __volatile__("mfc1 $2, %2
"
                         "lqc2 vf5, 0x0(%1)
"
                         "qmtc2.ni $2, vf6
"
                         "vmulx.xyz vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(a), "f"(s) : "$2", "memory");
}

static inline void vsub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

float GAMEUTIL_doit_look_at_vs_offset_vec(Look *s, void *unused, void *dir, void *mtx, void *target, void *axis,
                                          float unused_f, float speed)
{
    s128 v[4];
    float len;
    float res;
    float diff;
    float prev;
    int ok;

    len = 0.0f;
    diff = len;
    res = s->angle;
    iosGetExceptAxisVector(&v[0], dir, axis);
    iosGetExceptAxisVector(&v[1], target, axis);
    ok = GAMEUTIL_check_and_get_normalize_vector(&v[0], &len, &v[0]);
    if (ok == 1 && GAMEUTIL_check_and_get_normalize_vector(&v[1], 0, &v[1]) == ok) {
        prev = s->angle;
        diff = iosGetACosfExact(vdot(&v[0], &v[1]));
        if (diff <= s->f40) {
            res = s->f48;
        } else if (s->f44 <= diff) {
            res = s->f4C;
        } else {
            res = GAMEUTIL_get_interp_value(s->f4C, s->f48, (diff - s->f40) / (s->f44 - s->f40));
        }
        if (diff <= s->f50 || prev == 0.0f) {
            float lim = s->f3C;
            vcross(&v[2], &v[0], &v[1]);
            if (vdot(&v[2], axis) < 0.0f) {
                res = -res;
            }
            if (prev * res < 0.0f && diff < lim) {
                res = s->f48;
                if (prev < 0.0f) {
                    res = -res;
                }
            }
            s->near = 1;
        } else {
            if (prev < 0.0f) {
                res = -res;
            }
            s->near = 0;
        }
    }
    if (s->mode == 1) {
        GAMEUTIL_doit_interp_ratio_cntrl(s->cntrl, speed);
    } else {
        GAMEUTIL_doit_interp_ratio_cntrl(s->cntrl, -speed);
    }
    if (0.0f < GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(s->cntrl) && mtx != 0) {
        GAMEUTIL_get_local_directionZ(&v[2], mtx);
        vscale(&v[3], axis, vdot(&v[2], axis));
        vsub(&v[2], &v[2], &v[3]);
        if (GAMEUTIL_check_and_get_normalize_vector(&v[2], 0, &v[2]) == 1) {
            float a;
            if (vdot(&v[2], &v[0]) < 0.0f) {
                a = -vdot(&v[2], &v[0]);
            } else {
                a = vdot(&v[2], &v[0]);
            }
            a = iosGetACosfExact(a);
            s->ratio = (1.5707963f - a) / 1.5707963f;
            s->ratio = GAMEUTIL_get_dist_ratio(s->ratio, 0.099999996f, 0.79999995231628418f);
            s->ratio = GAMEUTIL_get_interp_value(s->ratio, 1.0f, GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(s->cntrl));
        }
    } else {
        s->ratio = 1.0f;
    }
    {
        int c = 0;
        if (s->angle != res) {
            c = 1;
            if (!(s->angle * res <= 0.0f)) {
                c = 0;
            }
        }
        if (c) {
            s->crossed = 1;
        } else {
            s->crossed = 0;
        }
    }
    s->diff = diff;
    s->angle = res;
    s->len = len;
    return res;
}

void GAMEUTIL_set_col_plane_info(ColPlaneInfo *cp, char *obj)
{
    cp->obj = obj;
    if (obj != 0) {
        char *src = obj;
        char *parent = GAMEUTIL_get_parent_object(obj);
        int attr;

        if (parent != 0) {
            char *cc = GetCharacterClass(parent);
            int kind = cc != 0 ? *(short *)(cc + 0x370) : -1000000;
            src = kind == 3 ? parent : obj;
        }
        attr = GAMEUTIL_get_parent_collision_attribute(&cp->parent, src);
        cp->attr = attr;
        if (attr == 1) {
            cp->geom = GetLayoutClass(src) + 0xC0;
            cp->normal = *GetGeometryPointerSurfacePlane(cp->geom);
            GetGeometryPointerPosition(&cp->pos, cp->geom);
            cp->q40 = **(s128 **)(GetLayoutClass(obj) + 0x134);
        } else {
            cp->attr = 0;
            cp->parent = 0;
            cp->normal = ((U128 *)&YUnitVector)->q;
            cp->pos = ((U128 *)&ZeroPoint)->q;
            cp->q40 = ((U128 *)&ZeroPoint)->q;
            cp->geom = 0;
        }
        cp->valid = 1;
    } else {
        cp->obj = 0;
        cp->valid = 0;
        cp->attr = 0;
        cp->parent = 0;
        cp->normal = ((U128 *)&YUnitVector)->q;
        cp->pos = ((U128 *)&ZeroPoint)->q;
        cp->q40 = ((U128 *)&ZeroPoint)->q;
        cp->geom = 0;
    }
}

float GAMEUTIL_disp_col_plane_info_debug(char *plane, float x, float y, float dy)
{

    kColor(0, 0.6f, 1.0f, 0.6f, 1.0f);
    if (*(int *)(plane + 8) == 1) {
        kPrintf((int)x, (int)y, RO_0017C728);
        y += dy;
        kPrintf((int)x, (int)y, RO_0017C738, *(float *)(plane + 0x20), *(float *)(plane + 0x24), *(float *)(plane + 0x28));
        y += dy;
        kPrintf((int)x, (int)y, RO_0017C750, *(float *)(plane + 0x30), *(float *)(plane + 0x34), *(float *)(plane + 0x38));
        y += dy;
        if (*(int *)(plane + 0x50) != 0)
            kPrintf((int)x, (int)y, RO_0017C768);
        else
            kPrintf((int)x, (int)y, RO_0017C778);
        y += dy;
    } else {
        kPrintf((int)x, (int)y, RO_0017C788);
        y += dy;
    }
    return y;
}

#define I(p, o) (*(int *)((p) + (o)))

#define U(p, o) (*(unsigned int *)((p) + (o)))

#define F(p, o) (*(float *)((p) + (o)))

#define P(p, o) (*(char **)((p) + (o)))

void GAMEUTIL_doit_col_plane_info_filter(char *f, char *in, float add)
{
    char *target;
    float d;
    int type;

    I(f, 0x60) = 0;
    I(f, 0x64) = 0;
    type = I(in, 4);
    if (type == 1) {
        target = 0;
        if (P(in, 0) != 0) {
            target = P(GetCharacterClass(P(in, 0)), 0x578);
            if (target != 0 && ((U(target, 0x6C) >> 8) & 1) == type)
                P(f, 0x68) = target;
        }
        if (I(in, 8) != 0) {
            if (I(f, 8) != 0 && !(F(f, 0x70) <= 0.0f)) {
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xyz vf7, vf7, vf7\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "qmfc2.ni $2, vf7\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(d) : "r"(f + 0x30), "r"(in + 0x30) : "$2");
                F(f, 0x64) = d;
                if (!(F(f, 0x70) * F(f, 0x70) <= d)) {
                    if (P(f, 0x68) == 0 || P(f, 0x68) == target)
                        goto keep;
                }
            }
            *(long *)(f + 0x10) = *(long *)(in + 0x10);
            *(s128 *)(f + 0x20) = *(s128 *)(in + 0x20);
            *(s128 *)(f + 0x30) = *(s128 *)(in + 0x30);
            *(s128 *)(f + 0x40) = *(s128 *)(in + 0x40);
            I(f, 0x60) = 1;
            I(f, 0x68) = 0;
        keep:
            I(f, 0x6C) = 0;
            I(f, 8) = 1;
            I(f, 0x50) = I(in, 0x50);
        } else {
            F(f, 0x6C) += add;
            if (F(f, 0x74) <= F(f, 0x6C))
                I(f, 8) = 0;
            I(f, 0x50) = 0;
        }
        return;
    }
    {
        float p0 = F(f, 0x70), p1 = F(f, 0x74);
    I(f, 0) = 0;
    I(f, 4) = 0;
    I(f, 8) = 0;
    *(long *)(f + 0x10) = 0;
    *(s128 *)(f + 0x20) = YUnitVector;
    *(s128 *)(f + 0x30) = ZeroPoint;
    *(s128 *)(f + 0x40) = ZeroPoint;
    I(f, 0x50) = 0;
    I(f, 0x60) = 0;
    I(f, 0x64) = 0;
    I(f, 0x68) = 0;
    I(f, 0x6C) = 0;
        GAMEUTIL_set_parameter_col_plane_info_filter(f, p0, p1);
    }
}

#undef I

#undef U

#undef F

#undef P

int convert_from_button_value_to_bool(int arg0)
{
    return arg0 != 0;
}

float convert_from_slide_bar_value_to_ratio(int v, float lo, float hi)
{
    if (v == 8)
        return 1.0f;
    if (v < 8)
        return GAMEUTIL_get_interp_value(1.0f, lo, GAMEUTIL_get_dist_ratio(v, 0.0f, 8.0f));
    return GAMEUTIL_get_interp_value(hi, 1.0f, GAMEUTIL_get_dist_ratio(v, 8.0f, 15.0f));
}

void GAMEUTIL_set_sight_on_reverse_cntrlLR(int arg0)
{
    D_00179AD0 = arg0;
}

int GAMEUTIL_get_sight_on_reverse_cntrlLR_int(void)
{
    return D_00179AD0;
}

int GAMEUTIL_get_sight_on_reverse_cntrlLR_bool(void)
{
    return D_00179AD0 != 0;
}

void GAMEUTIL_set_sight_on_reverse_cntrlUD(int arg0)
{
    D_00179AD4 = arg0;
}

int GAMEUTIL_get_sight_on_reverse_cntrlUD_int(void)
{
    return D_00179AD4;
}

int GAMEUTIL_get_sight_on_reverse_cntrlUD_bool(void)
{
    return D_00179AD4 != 0;
}

void GAMEUTIL_set_sight_on_angle_vel_ratio(int arg0)
{
    D_00179AD8 = arg0;
}

int GAMEUTIL_get_sight_on_angle_vel_ratio_int(void)
{
    return D_00179AD8;
}

float GAMEUTIL_get_sight_on_angle_vel_ratio_float(void)
{
    int v = D_00179AD8;
    float r;

    if (v == 8)
        return 1.0f;
    if (v < 8)
        r = GAMEUTIL_get_interp_value(1.0f, 0.5f, GAMEUTIL_get_dist_ratio(v, 0.0f, 8.0f));
    else
        r = GAMEUTIL_get_interp_value(2.0f, 1.0f, GAMEUTIL_get_dist_ratio(v, 8.0f, 15.0f));
    return r;
}

void GAMEUTIL_set_game_camera_free_mode_reverse_cntrlLR(int arg0)
{
    D_00179ADC = arg0;
}

int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_int(void)
{
    return D_00179ADC;
}

int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool(void)
{
    return D_00179ADC != 0;
}

void GAMEUTIL_set_game_camera_free_mode_reverse_cntrlUD(int arg0)
{
    D_00179AE0 = arg0;
}

int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_int(void)
{
    return D_00179AE0;
}

int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool(void)
{
    return D_00179AE0 != 0;
}

void GAMEUTIL_set_game_camera_free_mode_angle_vel_ratio(int arg0)
{
    D_00179AE4 = arg0;
}

int GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_int(void)
{
    return D_00179AE4;
}

float GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float(void)
{
    int v = D_00179AE4;
    float r;

    if (v == 8)
        return 1.0f;
    if (v < 8)
        r = GAMEUTIL_get_interp_value(1.0f, 0.5f, GAMEUTIL_get_dist_ratio(v, 0.0f, 8.0f));
    else
        r = GAMEUTIL_get_interp_value(2.0f, 1.0f, GAMEUTIL_get_dist_ratio(v, 8.0f, 15.0f));
    return r;
}

void *GAMEUTIL_get_first_obj(void *group)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(group, 0); g != 0; ) {
        o = (void *)*g;
        found = o;
        break;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    return found;
}

void GAMEUTIL_get_camera_target_look_at_position(Vec4 *pos, int id)
{
    char *chara = GetScriptCharacterClass(id);

    if (chara != 0) {
        GAMEUTIL_get_node_posi_by_id(pos, (void *)id, *(int *)(chara + 0x11F0));
        return;
    }
    pos->q = ((LayoutClass *)GetLayoutClass((void *)id))->pos->q;
}

int GAMEUTIL_get_obj_from_stagelayout_sheet(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p;
    p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return *(int *)(p + 0x48);
}

#define NULL ((void *)0)

void GAMEUTIL_get_object_scale(s128 *arg0, void *arg1) {
    void *temp_v0;

    if (arg1 != NULL) {
        temp_v0 = GetLayoutClass(arg1);
        if (temp_v0 != NULL) {
            *arg0 = (*(s128 *)((char *)(temp_v0) + 0x90));
            return;
        }
    }
    *arg0 = All1Vector;
}

int GAMEUTIL_is_push_or_down_1p_button(int kind, int bit)
{
    register int mask __asm__("$4"); register int v __asm__("$3");
    if (kind == 1) { mask = 1 << bit; v = padManagerData.x8; }
    else if (kind == 2) { mask = 1 << bit; v = padManagerData.xC; }
    else if (kind == 3) { mask = 1 << bit; v = padManagerData.x10; }
    else goto dflt;
    v &= mask;
    if (v) goto one;
    return 0;
dflt:
    mask = 1 << bit;
    v = padManagerData.x0;
    v &= mask;
    if (!v) goto zero;
one:
    __asm__ __volatile__("");
    return 1;
zero:
    {
        register int r __asm__("$2");
        r = 0;
        __asm__ __volatile__("" : "+r"(r));
        return r;
    }
}

void GAMEUTIL_get_1p_left_analog_input(float *x, float *z)
{
    GAMEUTIL_get_1p_left_analog_input_extend(x, z, 1, 0.4f);
}

void GAMEUTIL_get_1p_left_analog_input_extend(float *x, float *z, int mode, float threshold)
{
    float v[4];

    if (mode == 1)
        iosPadGetXZInputLwithThreshold(v, &padManagerData, threshold);
    else
        iosPadGetXZInputLwithThresholdIndepAxis(v, &padManagerData, threshold);
    *x = v[0];
    *z = v[2];
}

void GAMEUTIL_get_1p_right_analog_input(float *x, float *z)
{
    float v[4] __attribute__((aligned(16)));
    iosPadGetXZInputR(v, &padManagerData);
    *x=v[0];
    *z=v[2];
}

static inline void vecSubXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(float *a, float *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

int GAMEUTIL_is_overtake_aim_position(float *base, float *a, float *b, int flat)
{
    float da[4];
    float db[4];

    vecSubXYZ(da, a, base);
    vecSubXYZ(db, b, base);
    if (flat) {
        da[1] = db[1] = 0.0f;
    }
    return vecDot(da, db) <= 0.0f;
}

int GAMEUTIL_is_advance_near_dir_to_aim_position(float *base, float *a, float *b, int flat)
{
    float da[4];
    float db[4];

    vecSubXYZ(da, a, base);
    vecSubXYZ(db, b, a);
    if (flat) {
        da[1] = db[1] = 0.0f;
    }
    return vecDot(da, db) <= 0.0f;
}

int GAMEUTIL_get_character_type(void *actor)
{
    char *c;
    if (actor != 0) {
        c = GetCharacterClass(actor);
        if (c != 0)
            return *(short *)(c + 0x370);
    }
    return -1000000;
}

float GAMEUTIL_get_object_move_noise(void *o)
{
    int st = 0;
    int c = GAMEUTIL_is_horse_obj_contact_ground(&st, o);
    float f = 0.5f;
    if (c == 1) {
        f = 0.3f;
        if (GAMEUTIL_get_horse_move_status(0, st) != c)
            f = 1.0f;
    }
    return f;
}

float GAMEUTIL_get_object_move_noise_square(void *o)
{
    int st = 0;
    int c = GAMEUTIL_is_horse_obj_contact_ground(&st, o);
    float f = 0.5f;
    if (c == 1) {
        f = 0.3f;
        if (GAMEUTIL_get_horse_move_status(0, st) != c)
            f = 1.0f;
    }
    return f * f;
}

int GAMEUTIL_is_swimming_now(void *o)
{
    int m;
    if (GAMEUTIL_is_player_obj(o) == 1) {
        m = *(int *)(GetCharacterClass(o) + 0x750);
        if (m == ControlMode_PLAYER_SWIM || m == ControlMode_PLAYER_SWIM_MOVE || m == ControlMode_PLAYER_SWIM_DASH)
            return 1;
    }
    return 0;
}

int GAMEUTIL_is_floating_now(int arg0)
{
    int temp_a0;
    int var_a1;
    int var_v0;

    if (GAMEUTIL_check_parent_flag((void *)arg0) == 0) {
        if ((GAMEUTIL_is_player_obj(arg0) != 1) || ((temp_a0 = (*(int *)((char *)(GetCharacterClass(arg0)) + 0x750)), var_a1 = 1, (temp_a0 != ControlMode_PLAYER_SWIM)) && (temp_a0 != ControlMode_PLAYER_SWIM_MOVE) && (temp_a0 != ControlMode_PLAYER_SWIM_DASH))) {
            var_a1 = 0;
        }
        var_v0 = 1;
        if (var_a1 != 0) {
            goto block_7;
        }
    } else {
block_7:
        var_v0 = 0;
    }
    return var_v0;
}

int GAMEUTIL_is_sign_change(float fparg0, float fparg1)
{
    int var_v0;

    var_v0 = 0;
    if (fparg0 != fparg1) {
        var_v0 = 1;
        if (!((fparg0 * fparg1) <= 0.0f)) {
            var_v0 = 0;
        }
    }
    return var_v0;
}

void GAMEUTIL_get_add_cur_stage_ofst_position(Vec4 *out, Vec4 *ofs)
{
    Vec4 c;
    GetStageCenter(&c, get_camera_position(get_main_cameraman_camera_obj()));
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vadd.xyz vf05, vf05, vf06\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(out), "r"(ofs), "r"(&c) : "memory");
}

void *GAMEUTIL_get_player_obj(void)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(gcGlobalVar + 0x2B0, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        found = o;
        break;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    return found;
}

static inline int get_character_type(void *actor)
{
    char *c;
    if (actor != 0) {
        c = GetCharacterClass(actor);
        if (c != 0)
            return *(short *)(c + 0x370);
    }
    return -1000000;
}

int GAMEUTIL_is_player_obj(void *actor)
{
    return get_character_type(actor) == 2;
}

static inline int is_player_obj(void *actor)
{
    return get_character_type(actor) == 2;
}

int GAMEUTIL_is_player_obj_standing_on_horse(void *actor)
{
    if (is_player_obj(actor)) {
        int mode = *(int *)(GetCharacterClass(actor) + 0x750);

        if (mode == ControlMode_PLAYER_RIDING_STAND || mode == ControlMode_PLAYER_RIDING_STAND_END
            || mode == ControlMode_PLAYER_RIDINGSTAND_WEAPON || mode == ControlMode_PLAYER_RIDING_STD_BOW
            || mode == ControlMode_PLAYER_RIDING_STD_BOW_NO_SYNC || mode == ControlMode_PLAYER_RIDING_STD_BOW_CANCEL)
            return 1;
    }
    return 0;
}

static inline int is_player(void *actor)
{
    return get_character_type(actor) == 2;
}

int GAMEUTIL_get_weapon_release_position_of_player_obj(void *out, void *actor)
{
    if (is_player(actor)) {
        GetMotionNodePos(out, actor, 0x10000, 0);
        return 1;
    }
    *(s128 *)out = **(s128 **)(GetLayoutClass(actor) + 0x134);
    return 0;
}

int GAMEUTIL_get_player_look_around_direction(float *out, void *obj)
{
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    int t = get_character_type(obj) ^ 2;
    int isPlayer = t == 0;
    char *mk;
    int flag;
    int r;

    if (t == 0) {
        mk = GAMEUTIL_get_motion_kind(obj);
        if (mk != 0) {
            flag = (*(unsigned int *)(mk + 0x68) >> 28) & 1;
            if (flag == isPlayer) {
                r = GAMEUTIL_get_node_quaternion_posi_by_id(q, pos, obj, SkelFocusDef_PLAYER_HEAD[2]);
                if (r == flag) {
                    __asm__ __volatile__("lqc2 vf04, 0(%1)\n"
                                         "vmul.xyzw vf05, vf04, vf04\n"
                                         "vmr32.xyzw vf06, vf04\n"
                                         "vmul.xyzw vf07, vf06, vf04\n"
                                         "vaddy.z vf06, vf00, vf07y\n"
                                         "vsubw.z vf06, vf06, vf07w\n"
                                         "vsubx.y vf06, vf00, vf05x\n"
                                         "vsubz.y vf06, vf06, vf05z\n"
                                         "vaddz.x vf06, vf07, vf07z\n"
                                         "vsub.w vf06, vf00, vf00\n"
                                         "vadd.w vf05, vf00, vf00\n"
                                         "vmulw.xyz vf06, vf06, vf05w\n"
                                         "vaddw.y vf06, vf06, vf00w\n"
                                         "sqc2 vf06, 0(%0)\n"
                                         : : "r"(out), "r"(q) : "memory");
                    return r;
                }
            }
        }
    }
    GAMEUTIL_get_local_directionZ(out, obj);
    return 0;
}

void *GAMEUTIL_get_horse_obj(void)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(gcGlobalVar + 0x2B4, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        found = o;
        break;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    return found;
}

int GAMEUTIL_is_horse_obj(void *actor)
{
    return get_character_type(actor) == 3;
}

void *GAMEUTIL_get_riding_horse_object(void *obj)
{
    char *c = GetCharacterClass(obj);

    if (c != 0) {
        void *h = *(void **)(c + 0x950);

        if (obj != h)
            return h;
    }
    return 0;
}

static inline void *ridingHorse(void *obj)
{
    char *c = GetCharacterClass(obj);

    if (c != 0) {
        void *h = *(void **)(c + 0x950);

        if (obj != h)
            return h;
    }
    return 0;
}

static inline int isHorse(void *actor)
{
    return get_character_type(actor) == 3;
}

int GAMEUTIL_is_horse_obj_contact_ground(void **output, void *actor)
{
    int result = 0;
    void *horse = ridingHorse(actor);
    if (horse != 0) {
        result = 1;
    } else if (isHorse(actor)) {
        horse = actor;
        result = 1;
    }
    if (output != 0)
        *output = horse;
    return result;
}

static inline int is_horse_obj(void *actor)
{
    return get_character_type(actor) == 3;
}

int GAMEUTIL_get_horse_move_status(int *out, void *actor)
{
    int mode = 0;
    int moving = 0;

    if (is_horse_obj(actor)) {
        int m = *(int *)(GetCharacterClass(actor) + 0x750);

        if (m == ControlMode_HORSE_WALK || m == ControlMode_HORSE_TURN_WALK) {
            mode = 2;
            moving = 1;
        } else if (m == ControlMode_HORSE_RUN_N || m == ControlMode_HORSE_TURN_RUN_N) {
            mode = 3;
            moving = 1;
        } else if (m == ControlMode_HORSE_RUN || m == ControlMode_HORSE_TURN_RUN) {
            mode = 4;
            moving = 1;
        } else {
            mode = 1;
        }
    }
    if (out != 0)
        *out = mode;
    return moving;
}

void *GAMEUTIL_get_boss_obj(void)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(gcGlobalVar + 0x2B8, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        found = o;
        break;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    return found;
}

static inline int is_boss(void *actor)
{
    return get_character_type(actor) == 4;
}

/* Reading p through a pointer (found by the permuter) keeps the inlined null
   check inside the loop, as in the original. */
int GAMEUTIL_is_boss_obj(void *actor, int parents)
{
    void *p;

    if (parents == 0)
        return is_boss(actor);
    for (p = actor; p != 0; p = GAMEUTIL_get_parent_object(p)) {
        void **pp = &p;

        if (get_character_type(*pp) == 4)
            return 1;
    }
    return 0;
}

static inline long bossFlag(const long *attribute)
{
    return *attribute & 1L;
}

int GAMEUTIL_is_parent_collision_attribute_boss(char *actor)
{
    long attr[2];
    int result = GAMEUTIL_get_parent_collision_attribute(attr, actor);
    if (result == 1) {
        if (bossFlag(attr)) {
            return result;
        }
    }
    return 0;
}

int GAMEUTIL_is_boss_booting(void)
{
    return bossStatBootChk() > 0;
}

void GAMEUTIL_set_auto_get_flag_boss_interest_position(int arg0)
{
    D_00179AE8 = arg0;
}

void GAMEUTIL_set_custom_boss_interest_position(s128 *v)
{
    D_00179AF0 = *v;
}

static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

int GAMEUTIL_is_boss_battle_area(void *pos)
{
    char buf[0x60];
    char *boss = bossStatGetActiveBoss();
    char *cls;
    void *vol;

    if (boss != 0 && (cls = dldBase((unsigned int *)(boss + 0xE0))) != 0 && (vol = *(void **)(cls + 8)) != 0
        && dldElem((unsigned int *)(boss + 0xE4)) != 0)
        return CheckPositionInsideOfJudgeVolumeObject(buf, vol, boss + 0xE4, pos);
    return 0;
}

void GAMEUTIL_constructor_move_angle(void *work)
{
    GAMEUTIL_reset_move_angle((int *)work);
    {
        float limit = 1.0471975f;
        float weight = 0.8f;
        float speed = 1.74532926f;
        float step = 0.0174532925f;
        float angle = 0.87266463f;

        /* These stores retain the original order under ee-gcc 2.96. */
        *(volatile float *)((char *)work + 8) = limit;
        *(float *)((char *)work + 0x18) = step;
        *(volatile float *)((char *)work + 0xC) = angle;
        *(float *)((char *)work + 0x10) = weight;
        *(float *)((char *)work + 0x14) = speed;
        *(volatile float *)((char *)work + 4) = angle;
    }
}

void GAMEUTIL_reset_move_angle(int *arg0)
{
    *arg0 = 0;
}

void GAMEUTIL_set_parameter_move_angle(float *p, float a, float b, float c, float d, float e, float f)
{
    float k = 0.0174532925f;
    p[1] = a * k;
    p[2] = b * k;
    p[3] = c * k;
    p[4] = d;
    p[5] = e * k;
    p[6] = f * k;
}

void GAMEUTIL_begin_move_angle(int *arg0)
{
    *arg0 = 0;
}

float GAMEUTIL_update_and_get_move_angle(float *m, float diff, float rate)
{
    float dist;
    float maxv;
    float v;
    float step;

    dist = diff;
    if (diff < 0.0f) {
        dist = -diff;
    }
    maxv = m[5];
    if (dist < m[3]) {
        maxv = GAMEUTIL_get_interp_value_ratio_pow(maxv, m[6], dist / m[3], m[4]);
    }
    v = GAMEUTIL_get_new_velocity(m[0], m[1], m[2], maxv, rate);
    m[0] = v;
    step = v * rate;
    if (dist <= step) {
        m[0] = GAMEUTIL_get_velocity_by_diff_move(1, v, 0.0f, dist, rate);
        return diff;
    }
    if (diff >= 0.0f) {
        return step;
    }
    return -step;
}

float GAMEUTIL_get_cur_velocity_move_angle(float *arg0)
{
    return *arg0;
}

void GAMEUTIL_constructor_look_at_vs_offset(char *o)
{
    *(int *)(o + 0x18) = 0;
    GAMEUTIL_constructor_interp_ratio_cntrl(o + 0x1C);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(o + 0x1C, 1);
    *(float *)(o + 0x3C) = 0.17453293f;
    *(float *)(o + 0x40) = 0.17453293f;
    *(float *)(o + 0x44) = 0.69813170f;
    *(float *)(o + 0x48) = 0.8f;
    *(float *)(o + 0x4C) = 1.45f;
    *(float *)(o + 0x50) = 0.61086523f;
    *(int *)(o + 0x0) = 0;
    GAMEUTIL_reset_look_at_vs_offset(o);
}

void GAMEUTIL_set_parameter_look_at_vs_offset(char *p, float yaw, float pitch, float roll, float dist, float height)
{
    *(float *)(p + 0x3C) = yaw * 0.017453293f;
    *(float *)(p + 0x40) = pitch * 0.017453293f;
    *(float *)(p + 0x44) = roll * 0.017453293f;
    *(float *)(p + 0x48) = dist;
    *(float *)(p + 0x4C) = height;
}

void GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x18)) = arg1;
}

void GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x50)) = fparg0;
}

static inline int crossedZero(float oldValue, float newValue)
{
    if (oldValue != newValue)
        return oldValue * newValue <= 0.0f;
    return 0;
}

static inline void setOffset(LookAtOffset *offset, float value)
{
    if (crossedZero(offset->current, value))
        offset->changedSide = 1;
    else
        offset->changedSide = 0;
    offset->current = value;
}

void GAMEUTIL_reset_look_at_vs_offset(LookAtOffset *offset)
{
    setOffset(offset, 0.0f);
    offset->ratio = 1.0f;
    offset->target = 0.0f;
    offset->velocity = 0.0f;
    offset->active = 0;
    GAMEUTIL_reset_interp_ratio_cntrl(offset->interpolation);
    GAMEUTIL_set_param_interp_ratio_cntrl(offset->interpolation, 0.0f, 1.0f);
}

#define VU_SUB_XYZ(dst, a, b) \
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n" \
                         "lqc2 vf06, 0(%2)\n" \
                         "vsub.xyz vf05, vf05, vf06\n" \
                         "sqc2 vf05, 0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b) : "memory")

void GAMEUTIL_doit_look_at_vs_offset(void *c, float *base, void *b, float *p0, int d, float *p1, int e, float unused_f, float speed)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    VU_SUB_XYZ(v0, p0, base);
    VU_SUB_XYZ(v1, p1, base);
    GAMEUTIL_doit_look_at_vs_offset_vec(c, b, v0, (void *)d, v1, (void *)e, unused_f, speed);
}

#undef VU_SUB_XYZ

void GAMEUTIL_constructor_col_plane_info(ColPlane *p)
{
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    p->n.q = ((Vec4 *)&YUnitVector)->q;
    p->p0.q = ((Vec4 *)&ZeroPoint)->q;
    p->p1.q = ((Vec4 *)&ZeroPoint)->q;
    p->e = 0;
}

void GAMEUTIL_constructor_col_plane_info_filter(char *filter)
{
    GAMEUTIL_init_col_plane_info_filter(filter, 0.0f, 0.0f);
}

void GAMEUTIL_init_col_plane_info_filter(char *f, float first, float second)
{
    *(int *)(f + 0) = 0;
    *(int *)(f + 4) = 0;
    *(int *)(f + 8) = 0;
    *(long *)(f + 0x10) = 0;
    *(s128 *)(f + 0x20) = YUnitVector;
    *(s128 *)(f + 0x30) = ZeroPoint;
    *(s128 *)(f + 0x40) = ZeroPoint;
    *(int *)(f + 0x50) = 0;
    *(int *)(f + 0x60) = 0;
    *(int *)(f + 0x64) = 0;
    *(int *)(f + 0x68) = 0;
    *(int *)(f + 0x6C) = 0;
    GAMEUTIL_set_parameter_col_plane_info_filter(f, first, second);
}

void GAMEUTIL_set_parameter_col_plane_info_filter(char *p, float f1, float f2)
{
    *(float *)(p + 0x70) = f1;
    *(float *)(p + 0x74) = f2;
}

static inline float fsqrt(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

float GAMEUTIL_disp_col_plane_info_filter_debug(char *plane, float x, float y0, float dy)
{
    float y = GAMEUTIL_disp_col_plane_info_debug(plane, x, y0, dy);
    kPrintf((int)x, (int)y, RO_0017C798, *(float *)(plane + 0x6C), *(float *)(plane + 0x74));
    y += dy;
    kPrintf((int)x, (int)y, RO_0017C7B8, fsqrt(*(float *)(plane + 0x64)), *(float *)(plane + 0x70));
    y += dy;
    return y + dy;
}

void GAMEUTIL_constructor_position_filter(PositionFilter *filter)
{
    GAMEUTIL_reset_position_filter(filter, (u_long128 *)&ZeroPoint);
    GAMEUTIL_set_parameter_position_filter(filter, 0.0f);
}

void GAMEUTIL_reset_position_filter(PositionFilter *filter, u_long128 *position) {
    filter->fields.first = *position;
    filter->fields.second = *position;
    filter->fields.count = 1;
}

void GAMEUTIL_set_parameter_position_filter(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x24)) = fparg0;
}

static inline float distanceSquared(void *a, void *b)
{
    float distance;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(distance) : "r"(a), "r"(b) : "$2");
    return distance;
}

int GAMEUTIL_doit_position_filter(PositionFilterState *filter, Vec4 *position, int mode)
{
    if (mode == 1 || distanceSquared(filter, position) >= filter->threshold * filter->threshold) {
        filter->previous.q = filter->current.q;
        filter->current.q = position->q;
        filter->updated = 1;
    } else {
        filter->updated = 0;
    }
    return filter->updated;
}

void GAMEUTIL_reset_collision_info(void *arg0)
{
    (*(int *)((char *)(arg0) + 0)) = 0;
    ConstructorCollisionDynamics(arg0 + 0x10);
    (*(s128 *)((char *)(arg0) + 0x40)) = (s128) ZeroPoint;
    (*(s128 *)((char *)(arg0) + 0x50)) = (s128) ZeroVector;
}

void GAMEUTIL_set_data_by_point_collision_info(void *out, void *point)
{
    s128 dynamics[3];
    ConvertFromCollisionPointToDynamics(dynamics, point);
    GAMEUTIL_set_data_by_dynamics_collision_info(out, dynamics, 0);
}

void GAMEUTIL_set_data_by_dynamics_collision_info(char *o, void *src, int filter)
{
    if (filter == 1)
        FilterCopyCollisionDynamics(o + 0x10, src);
    else
        CopyCollisionDynamics(o + 0x10, src);
    GetCollisionDBCurrentPointOnLastPlane(o + 0x40, o + 0x30, o + 0x10);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(o + 0x50), "r"(o + 0x10), "r"(o + 0x40) : "memory");
    if (GAMEUTIL_is_nearly_equal_zero3D(o + 0x50, 0.001f) == 1)
        *(int *)o = 1;
    else
        *(int *)o = 2;
}

void GAMEUTIL_constructor_record_info(char *p)
{
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0xC) = 0;
}

void GAMEUTIL_destructor_record_info(RecordInfo *r)
{
    if (r->buf != 0)
        iosFree(r->buf);
    r->a = 0;
    r->b = 0;
    r->buf = 0;
    r->c = 0;
}

void GAMEUTIL_init_record_info(int *r, int a, int b, void *heap, int reset)
{
    if (reset == 1) {
        if (r[2] != 0)
            iosFree((void *)r[2]);
        r[2] = 0;
        r[3] = 0;
        r[0] = 0;
        r[1] = 0;
    }
    r[0] = a;
    r[1] = b;
    r[2] = (int)iosMallocAlign(heap, a * b, 16);
    r[3] = 0;
}

void GAMEUTIL_reset_record_info(void *arg0)
{
    (*(int *)((char *)(arg0) + 0xC)) = 0;
}

void GAMEUTIL_add_data_record_info(DataRecord *r, void *data)
{
    int size = r->size;
    char *buf = r->buf;
    int i;

    if (r->n < r->max)
        r->n++;
    else
        r->n = r->max;
    for (i = r->n - 1; i > 0; i--)
        memcpy(buf + i * size, buf + (i - 1) * size, size);
    memcpy(buf, data, size);
}

int GAMEUTIL_get_data_record_info(void *arg0, int arg1)
{
    if ((arg1 >= 0) && (arg1 < (*(int *)((char *)(arg0) + 0xC)))) {
        return (*(int *)((char *)(arg0) + 8)) + (arg1 * (*(int *)((char *)(arg0) + 0)));
    }
    return 0;
}

void GAMEUTIL_reset_status_manager(char *p, int a1)
{
    *(int *)(p + 0xC) = 0;
    *(int *)(p + 0x8) = a1;
    *(int *)(p + 0x4) = a1;
    *(int *)(p + 0x0) = a1;
}

void GAMEUTIL_doit_status_manager(StatusManager *s, int state, int reset, float dt)
{
    int prev;

    if (reset == 1) {
        s->time = 0.0f;
        s->last_changed = state;
        s->prev = state;
        s->cur = state;
        return;
    }
    prev = s->cur;
    if (prev == state) {
        s->time += dt;
    } else {
        s->time = 0.0f;
        s->last_changed = prev;
    }
    s->prev = prev;
    s->cur = state;
}

void GAMEUTIL_reset_status_continue_time_status_manager(void *arg0)
{
    (*(int *)((char *)(arg0) + 0xC)) = 0;
}

int GAMEUTIL_is_status_change_status_manager(void *arg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(arg0) + 0xC)) <= 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}

float GAMEUTIL_get_status_continue_time_status_manager(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0xC));
}

int GAMEUTIL_get_cur_status_status_manager(int *arg0)
{
    return *arg0;
}

int GAMEUTIL_get_pre_status_status_manager(void *arg0)
{
    return (*(int *)((char *)(arg0) + 4));
}

int GAMEUTIL_get_pre_changed_status_status_manager(void *arg0)
{
    return (*(int *)((char *)(arg0) + 8));
}

void *getSightOnRevCntrlLR(void)
{
    return &D_00179AD0;
}

void *getSightOnRevCntrlUD(void)
{
    return &D_00179AD4;
}

void *getSightOnAngleVelRatio(void)
{
    return &D_00179AD8;
}

void *getFreeModeRevControlLR(void)
{
    return &D_00179ADC;
}

void *getFreeModeRevControlUD(void)
{
    return &D_00179AE0;
}

void *getFreeModeRevAngleVelRatio(void)
{
    return &D_00179AE4;
}
