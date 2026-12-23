#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/*
 * GAMEUTIL: gameplay utility functions (GAMECORE Source group
 * GAMEUTIL_get_boss_interest_position .. getFreeModeRevAngleVelRatio).
 * No Original file name is known; the name follows the GAMEUTIL_ prefix.
 * Functions are in Original address order. The file is built with
 * -fno-strict-aliasing (config/ee_cflags.json): two of its functions
 * only match without type-based alias analysis.
 */

#include "port.h"
#include "stage_layout.h"
#include "skeleton.h"
#include "motion_class.h"
#include "dld.h"
#include "gc_global.h"
#include "boss_status.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/gameutil.h"

extern s128 YUnitVector;
extern s128 ZeroPoint;
extern int D_00179AE8;
extern s128 D_00179AF0;
extern int *isysGroupForFirst(void *, int);
extern void isysGroupForExit(void *, int);
extern int *isysGroupForNext(int *, int);
extern int nico_playerIsActingSightOn(void *);
static int getBossSightTargetPos(s128 *);
extern int bossStatBootChk(void);
extern int get_interest_type_camera_lws_animation(void);
extern int get_interest_type_camera_lws_animation_data(InterestData *, int, void *);
extern int GAMEUTIL_get_node_quaternion_posi_by_id(void *, void *, void *, int);
extern void GetOffsetPositionQuaternion(s128 *, s128 *, s128 *, s128 *);
extern char *GetCharacterClass(void *);
extern int GetSkeletonFocusNode(void *);
extern int GAMEUTIL_get_node_posi_by_id(void *, void *, int);
extern BossStatus *bossStatGetActiveBoss(void);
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
extern int GAMEUTIL_get_parent_collision_attribute(EE_LONG *, char *);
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
extern int D_00179AD0;
extern int D_00179AD4;
extern int D_00179AD8;
extern int D_00179ADC;
extern int D_00179AE0;
extern int D_00179AE4;
extern ScriptCharacter *GetScriptCharacterClass(int);
extern s128 All1Vector;
extern PadManagerData padManagerData;
extern void iosPadGetXZInputLwithThreshold(float *, void *, float);
extern void iosPadGetXZInputLwithThresholdIndepAxis(float *, void *, float);
extern void iosPadGetXZInputR(float *, void *);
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
extern SkelFocusDef *SkelFocusDef_PLAYER_HEAD;
extern int ControlMode_HORSE_WALK;
extern int ControlMode_HORSE_TURN_WALK;
extern int ControlMode_HORSE_RUN_N;
extern int ControlMode_HORSE_TURN_RUN_N;
extern int ControlMode_HORSE_RUN;
extern int ControlMode_HORSE_TURN_RUN;
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern float GAMEUTIL_get_interp_value_ratio_pow(float, float, float, float);
extern float GAMEUTIL_get_new_velocity(float, float, float, float, float);
extern float GAMEUTIL_get_velocity_by_diff_move(int, float, float, float, float);
extern void GAMEUTIL_constructor_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *, int);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_param_interp_ratio_cntrl(void *, float, float);
extern char RO_0017C798[];
extern char RO_0017C7B8[];
extern void ConstructorCollisionDynamics(int);
extern s128 ZeroVector;
extern void ConvertFromCollisionPointToDynamics(s128 *, void *);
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
    for (it = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = *it;
        boss = obj;
        break;
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    obj = 0;
    player = 0;
    for (it = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_PLAYER], 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = *it;
        player = obj;
        break;
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    ok = nico_playerIsActingSightOn(player);
    if (ok == 1 && getBossSightTargetPos(out) == ok)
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
                        GetSkeletonFocusNode(*(char **)&((ObjCharacter *)GetCharacterClass(boss))->controlMode + 0x10)) == ok)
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
    register float r REGPIN("$2");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        o0 = vu0_qmfc2(6);
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b) : "memory");
#endif
    return r;
}

static inline void vscale(void *out, void *a, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG((float)(s));
        EeReg r2 = {{0}};
        r2 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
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
#endif
}

float GAMEUTIL_doit_look_at_vs_offset_vec(LookAtOffset *s, void *unused, void *dir, void *mtx, void *target, void *axis,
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
        if (diff <= s->diffMin) {
            res = s->angleAtMin;
        } else if (s->diffMax <= diff) {
            res = s->angleAtMax;
        } else {
            res = GAMEUTIL_get_interp_value(s->angleAtMax, s->angleAtMin,
                                            (diff - s->diffMin) / (s->diffMax - s->diffMin));
        }
        if (diff <= s->changeSide || prev == 0.0f) {
            float lim = s->keepSide;
            vu0_cross(&v[2], &v[0], &v[1]);
            if (vdot(&v[2], axis) < 0.0f) {
                res = -res;
            }
            if (prev * res < 0.0f && diff < lim) {
                res = s->angleAtMin;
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
    if (s->needDirRatio == 1) {
        GAMEUTIL_doit_interp_ratio_cntrl(s->dirRatio, speed);
    } else {
        GAMEUTIL_doit_interp_ratio_cntrl(s->dirRatio, -speed);
    }
    if (0.0f < GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(s->dirRatio) && mtx != 0) {
        GAMEUTIL_get_local_directionZ(&v[2], mtx);
        vscale(&v[3], axis, vdot(&v[2], axis));
        vu0_sub3(&v[2], &v[2], &v[3]);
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
            s->ratio = GAMEUTIL_get_interp_value(s->ratio, 1.0f,
                                                 GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(s->dirRatio));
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
            ObjCharacter *cc = GetCharacterClass(parent);
            int kind = cc != 0 ? cc->type : -1000000;
            src = kind == 3 ? parent : obj;
        }
        attr = GAMEUTIL_get_parent_collision_attribute(&cp->attribute, src);
        cp->contact = attr;
        if (attr == 1) {
            cp->geom = GetLayoutClass(src) + 0xC0;
            cp->normal = *GetGeometryPointerSurfacePlane(cp->geom);
            GetGeometryPointerPosition(&cp->pos, cp->geom);
            cp->objPos = *(s128 *)((ObjLayout *)GetLayoutClass(obj))->worldPos;
        } else {
            cp->contact = 0;
            cp->attribute = 0;
            cp->normal = ((U128 *)&YUnitVector)->q;
            cp->pos = ((U128 *)&ZeroPoint)->q;
            cp->objPos = ((U128 *)&ZeroPoint)->q;
            cp->geom = 0;
        }
        cp->valid = 1;
    } else {
        cp->obj = 0;
        cp->valid = 0;
        cp->contact = 0;
        cp->attribute = 0;
        cp->normal = ((U128 *)&YUnitVector)->q;
        cp->pos = ((U128 *)&ZeroPoint)->q;
        cp->objPos = ((U128 *)&ZeroPoint)->q;
        cp->geom = 0;
    }
}

float GAMEUTIL_disp_col_plane_info_debug(ColPlaneInfo *plane, float x, float y, float dy)
{

    kColor(0, 0.6f, 1.0f, 0.6f, 1.0f);
    if (plane->contact == 1) {
        kPrintf((int)x, (int)y, RO_0017C728);
        y += dy;
        kPrintf((int)x, (int)y, RO_0017C738, ((float *)&plane->normal)[0],
                ((float *)&plane->normal)[1], ((float *)&plane->normal)[2]);
        y += dy;
        kPrintf((int)x, (int)y, RO_0017C750, ((float *)&plane->pos)[0],
                ((float *)&plane->pos)[1], ((float *)&plane->pos)[2]);
        y += dy;
        if (plane->geom != 0)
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

void GAMEUTIL_doit_col_plane_info_filter(ColPlaneInfoFilter *f, ColPlaneInfo *in, float add)
{
    char *target;
    float d;
    int type;

    f->changed = 0;
    f->moveSq = 0.0f;
    type = in->valid;
    if (type == 1) {
        target = 0;
        if (in->obj != 0) {
            target = ((ObjCharacter *)GetCharacterClass(in->obj))->motion;
            if (target != 0 && ((U(target, 0x6C) >> 8) & 1) == type)
                f->motion = target;
        }
        if (in->contact != 0) {
            if (f->info.contact != 0 && !(f->minMove <= 0.0f)) {
                d = vu0_distSq(&f->info.pos, &in->pos);
                f->moveSq = d;
                if (!(f->minMove * f->minMove <= d)) {
                    if (f->motion == 0 || f->motion == target)
                        goto keep;
                }
            }
            f->info.attribute = in->attribute;
            f->info.normal = in->normal;
            f->info.pos = in->pos;
            f->info.objPos = in->objPos;
            f->changed = 1;
            f->motion = 0;
        keep:
            f->lostTime = 0.0f;
            f->info.contact = 1;
            f->info.geom = in->geom;
        } else {
            f->lostTime += add;
            if (f->keepTime <= f->lostTime)
                f->info.contact = 0;
            f->info.geom = 0;
        }
        return;
    }
    {
        float p0 = f->minMove, p1 = f->keepTime;
    f->info.obj = 0;
    f->info.valid = 0;
    f->info.contact = 0;
    f->info.attribute = 0;
    f->info.normal = YUnitVector;
    f->info.pos = ZeroPoint;
    f->info.objPos = ZeroPoint;
    f->info.geom = 0;
    f->changed = 0;
    f->moveSq = 0.0f;
    f->motion = 0;
    f->lostTime = 0.0f;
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
    ScriptCharacter *chara = GetScriptCharacterClass(id);

    if (chara != 0) {
        GAMEUTIL_get_node_posi_by_id(pos, (void *)id, chara->cameraNode);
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
    return ((StageLayout *)p)->obj;
}

#define NULL ((void *)0)

void GAMEUTIL_get_object_scale(s128 *arg0, void *arg1) {
    ObjLayout *temp_v0;

    if (arg1 != NULL) {
        temp_v0 = GetLayoutClass(arg1);
        if (temp_v0 != NULL) {
            *arg0 = (*(s128 *)temp_v0->scale);
            return;
        }
    }
    *arg0 = All1Vector;
}

int GAMEUTIL_is_push_or_down_1p_button(int kind, int bit)
{
    register int mask REGPIN("$4"); register int v REGPIN("$3");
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
    ASM_BARRIER_VOLATILE("");
    return 1;
zero:
    {
        register int r REGPIN("$2");
        r = 0;
        ASM_BARRIER_VOLATILE("" : "+r"(r));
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

int GAMEUTIL_is_overtake_aim_position(float *base, float *a, float *b, int flat)
{
    float da[4];
    float db[4];

    vu0_sub3(da, a, base);
    vu0_sub3(db, b, base);
    if (flat) {
        da[1] = db[1] = 0.0f;
    }
    return vu0_dot3(da, db) <= 0.0f;
}

int GAMEUTIL_is_advance_near_dir_to_aim_position(float *base, float *a, float *b, int flat)
{
    float da[4];
    float db[4];

    vu0_sub3(da, a, base);
    vu0_sub3(db, b, a);
    if (flat) {
        da[1] = db[1] = 0.0f;
    }
    return vu0_dot3(da, db) <= 0.0f;
}

int GAMEUTIL_get_character_type(void *actor)
{
    ObjCharacter *c;
    if (actor != 0) {
        c = GetCharacterClass(actor);
        if (c != 0)
            return c->type;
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
        m = ((ObjCharacter *)GetCharacterClass(o))->controlMode;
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
        if ((GAMEUTIL_is_player_obj(arg0) != 1) || ((temp_a0 = (((ObjCharacter *)GetCharacterClass(arg0))->controlMode), var_a1 = 1, (temp_a0 != ControlMode_PLAYER_SWIM)) && (temp_a0 != ControlMode_PLAYER_SWIM_MOVE) && (temp_a0 != ControlMode_PLAYER_SWIM_DASH))) {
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
    vu0_add3(out, ofs, &c);
}

void *GAMEUTIL_get_player_obj(void)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_PLAYER], 0); g != 0; g = isysGroupForNext(g, 0)) {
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
    ObjCharacter *c;
    if (actor != 0) {
        c = GetCharacterClass(actor);
        if (c != 0)
            return c->type;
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
        int mode = ((ObjCharacter *)GetCharacterClass(actor))->controlMode;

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
    *(s128 *)out = *(s128 *)((ObjLayout *)GetLayoutClass(actor))->worldPos;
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
            flag = (((MotionDef *)mk)->flags68 >> 28) & 1;
            if (flag == isPlayer) {
                r = GAMEUTIL_get_node_quaternion_posi_by_id(q, pos, obj, SkelFocusDef_PLAYER_HEAD->node);
                if (r == flag) {
                    vu0_axisY(out, q);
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

    for (g = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_HORSE], 0); g != 0; g = isysGroupForNext(g, 0)) {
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
    ObjCharacter *c = GetCharacterClass(obj);

    if (c != 0) {
        void *h = c->controlTarget;

        if (obj != h)
            return h;
    }
    return 0;
}

static inline void *ridingHorse(void *obj)
{
    ObjCharacter *c = GetCharacterClass(obj);

    if (c != 0) {
        void *h = c->controlTarget;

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
        int m = ((ObjCharacter *)GetCharacterClass(actor))->controlMode;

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

    for (g = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); g != 0; g = isysGroupForNext(g, 0)) {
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

static inline EE_LONG bossFlag(const EE_LONG *attribute)
{
    return *attribute & 1LL;
}

int GAMEUTIL_is_parent_collision_attribute_boss(char *actor)
{
    EE_LONG attr[2];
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

int GAMEUTIL_is_boss_battle_area(void *pos)
{
    char buf[0x60];
    BossStatus *boss = bossStatGetActiveBoss();
    char *cls;
    void *vol;

    if (boss != 0 && (cls = dldData(&boss->battleArea)) != 0 && (vol = *(void **)(cls + 8)) != 0
        && dldResolve(&boss->battleAreaPart) != 0)
        return CheckPositionInsideOfJudgeVolumeObject(buf, vol, &boss->battleAreaPart, pos);
    return 0;
}

void GAMEUTIL_constructor_move_angle(MoveAngle *work)
{
    GAMEUTIL_reset_move_angle(work);
    {
        float limit = 1.0471975f;
        float weight = 0.8f;
        float speed = 1.74532926f;
        float step = 0.0174532925f;
        float angle = 0.87266463f;

        /* These stores retain the original order under ee-gcc 2.96. */
        *(volatile float *)&work->brake = limit;
        work->minVelocity = step;
        *(volatile float *)&work->slowAngle = angle;
        work->slowPower = weight;
        work->maxVelocity = speed;
        *(volatile float *)&work->accel = angle;
    }
}

void GAMEUTIL_reset_move_angle(MoveAngle *m)
{
    m->velocity = 0.0f;
}

void GAMEUTIL_set_parameter_move_angle(MoveAngle *p, float a, float b, float c, float d, float e, float f)
{
    float k = 0.0174532925f;
    p->accel = a * k;
    p->brake = b * k;
    p->slowAngle = c * k;
    p->slowPower = d;
    p->maxVelocity = e * k;
    p->minVelocity = f * k;
}

void GAMEUTIL_begin_move_angle(MoveAngle *m)
{
    m->velocity = 0.0f;
}

float GAMEUTIL_update_and_get_move_angle(MoveAngle *m, float diff, float rate)
{
    float dist;
    float maxv;
    float v;
    float step;

    dist = diff;
    if (diff < 0.0f) {
        dist = -diff;
    }
    maxv = m->maxVelocity;
    if (dist < m->slowAngle) {
        maxv = GAMEUTIL_get_interp_value_ratio_pow(maxv, m->minVelocity, dist / m->slowAngle, m->slowPower);
    }
    v = GAMEUTIL_get_new_velocity(m->velocity, m->accel, m->brake, maxv, rate);
    m->velocity = v;
    step = v * rate;
    if (dist <= step) {
        m->velocity = GAMEUTIL_get_velocity_by_diff_move(1, v, 0.0f, dist, rate);
        return diff;
    }
    if (diff >= 0.0f) {
        return step;
    }
    return -step;
}

float GAMEUTIL_get_cur_velocity_move_angle(MoveAngle *m)
{
    return m->velocity;
}

void GAMEUTIL_constructor_look_at_vs_offset(LookAtOffset *o)
{
    o->needDirRatio = 0;
    GAMEUTIL_constructor_interp_ratio_cntrl(o->dirRatio);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(o->dirRatio, 1);
    o->keepSide = 0.17453293f;
    o->diffMin = 0.17453293f;
    o->diffMax = 0.69813170f;
    o->angleAtMin = 0.8f;
    o->angleAtMax = 1.45f;
    o->changeSide = 0.61086523f;
    o->angle = 0.0f;
    GAMEUTIL_reset_look_at_vs_offset(o);
}

void GAMEUTIL_set_parameter_look_at_vs_offset(LookAtOffset *p, float keepSide, float diffMin, float diffMax,
                                              float angleAtMin, float angleAtMax)
{
    p->keepSide = keepSide * 0.017453293f;
    p->diffMin = diffMin * 0.017453293f;
    p->diffMax = diffMax * 0.017453293f;
    p->angleAtMin = angleAtMin;
    p->angleAtMax = angleAtMax;
}

void GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(LookAtOffset *offset, int on)
{
    offset->needDirRatio = on;
}

void GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(LookAtOffset *offset, float angle)
{
    offset->changeSide = angle;
}

static inline int crossedZero(float oldValue, float newValue)
{
    if (oldValue != newValue)
        return oldValue * newValue <= 0.0f;
    return 0;
}

static inline void setOffset(LookAtOffset *offset, float value)
{
    if (crossedZero(offset->angle, value))
        offset->crossed = 1;
    else
        offset->crossed = 0;
    offset->angle = value;
}

void GAMEUTIL_reset_look_at_vs_offset(LookAtOffset *offset)
{
    setOffset(offset, 0.0f);
    offset->ratio = 1.0f;
    offset->len = 0.0f;
    offset->diff = 0.0f;
    offset->near = 0;
    GAMEUTIL_reset_interp_ratio_cntrl(offset->dirRatio);
    GAMEUTIL_set_param_interp_ratio_cntrl(offset->dirRatio, 0.0f, 1.0f);
}

#ifdef TARGET_PC
#define VU_SUB_XYZ(dst, a, b) \
    { EeReg o0 = EE_REG(dst); \
        EeReg o1 = EE_REG(a); \
        EeReg o2 = EE_REG(b); \
        vu0_load(5, EE_ADDR(o1, 0)); \
        vu0_load(6, EE_ADDR(o2, 0)); \
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o0, 0), 5); }
#else
#define VU_SUB_XYZ(dst, a, b) \
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n" \
                         "lqc2 vf06, 0(%2)\n" \
                         "vsub.xyz vf05, vf05, vf06\n" \
                         "sqc2 vf05, 0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b) : "memory")
#endif

PS2_VOID(float) GAMEUTIL_doit_look_at_vs_offset(void *c, float *base, void *b, float *p0, int d, float *p1, int e, float unused_f, float speed)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    vu0_sub3(v0, p0, base);
    vu0_sub3(v1, p1, base);
    PS2_IMPLICIT(return) GAMEUTIL_doit_look_at_vs_offset_vec(c, b, v0, (void *)d, v1, (void *)e, unused_f, speed);
}

#undef VU_SUB_XYZ

void GAMEUTIL_constructor_col_plane_info(ColPlaneInfo *p)
{
    p->obj = 0;
    p->valid = 0;
    p->contact = 0;
    p->attribute = 0;
    p->normal = ((Vec4 *)&YUnitVector)->q;
    p->pos = ((Vec4 *)&ZeroPoint)->q;
    p->objPos = ((Vec4 *)&ZeroPoint)->q;
    p->geom = 0;
}

void GAMEUTIL_constructor_col_plane_info_filter(char *filter)
{
    GAMEUTIL_init_col_plane_info_filter(filter, 0.0f, 0.0f);
}

void GAMEUTIL_init_col_plane_info_filter(ColPlaneInfoFilter *f, float first, float second)
{
    f->info.obj = 0;
    f->info.valid = 0;
    f->info.contact = 0;
    f->info.attribute = 0;
    f->info.normal = YUnitVector;
    f->info.pos = ZeroPoint;
    f->info.objPos = ZeroPoint;
    f->info.geom = 0;
    f->changed = 0;
    f->moveSq = 0.0f;
    f->motion = 0;
    f->lostTime = 0.0f;
    GAMEUTIL_set_parameter_col_plane_info_filter(f, first, second);
}

void GAMEUTIL_set_parameter_col_plane_info_filter(ColPlaneInfoFilter *p, float f1, float f2)
{
    p->minMove = f1;
    p->keepTime = f2;
}

float GAMEUTIL_disp_col_plane_info_filter_debug(ColPlaneInfoFilter *plane, float x, float y0, float dy)
{
    float y = GAMEUTIL_disp_col_plane_info_debug(&plane->info, x, y0, dy);
    kPrintf((int)x, (int)y, RO_0017C798, plane->lostTime, plane->keepTime);
    y += dy;
    kPrintf((int)x, (int)y, RO_0017C7B8, vu0_sqrt(plane->moveSq), plane->minMove);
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

void GAMEUTIL_set_parameter_position_filter(PositionFilterState *filter, float threshold)
{
    filter->threshold = threshold;
}

int GAMEUTIL_doit_position_filter(PositionFilterState *filter, Vec4 *position, int mode)
{
    if (mode == 1 || vu0_distSq(filter, position) >= filter->threshold * filter->threshold) {
        filter->previous.q = filter->current.q;
        filter->current.q = position->q;
        filter->updated = 1;
    } else {
        filter->updated = 0;
    }
    return filter->updated;
}

void GAMEUTIL_reset_collision_info(CollisionInfo *info)
{
    info->contact = 0;
    ConstructorCollisionDynamics(info->dynamics);
    info->point = (s128) ZeroPoint;
    info->offset = (s128) ZeroVector;
}

void GAMEUTIL_set_data_by_point_collision_info(void *out, void *point)
{
    s128 dynamics[3];
    ConvertFromCollisionPointToDynamics(dynamics, point);
    GAMEUTIL_set_data_by_dynamics_collision_info(out, dynamics, 0);
}

void GAMEUTIL_set_data_by_dynamics_collision_info(CollisionInfo *o, void *src, int filter)
{
    if (filter == 1)
        FilterCopyCollisionDynamics(o->dynamics, src);
    else
        CopyCollisionDynamics(o->dynamics, src);
    GetCollisionDBCurrentPointOnLastPlane(&o->point, o->plane, o->dynamics);
    vu0_sub3(&o->offset, o->dynamics, &o->point);
    if (GAMEUTIL_is_nearly_equal_zero3D(&o->offset, 0.001f) == 1)
        o->contact = 1;
    else
        o->contact = 2;
}

void GAMEUTIL_constructor_record_info(RecordInfo *p)
{
    p->size = 0;
    p->max = 0;
    p->buf = 0;
    p->count = 0;
}

void GAMEUTIL_destructor_record_info(RecordInfo *r)
{
    if (r->buf != 0)
        iosFree(r->buf);
    r->size = 0;
    r->max = 0;
    r->buf = 0;
    r->count = 0;
}

void GAMEUTIL_init_record_info(RecordInfo *r, int size, int max, void *heap, int reset)
{
    if (reset == 1) {
        if (r->buf != 0)
            iosFree(r->buf);
        r->buf = 0;
        r->count = 0;
        r->size = 0;
        r->max = 0;
    }
    r->size = size;
    r->max = max;
    r->buf = iosMallocAlign(heap, size * max, 16);
    r->count = 0;
}

void GAMEUTIL_reset_record_info(RecordInfo *r)
{
    r->count = 0;
}

void GAMEUTIL_add_data_record_info(RecordInfo *r, void *data)
{
    int size = r->size;
    char *buf = r->buf;
    int i;

    if (r->count < r->max)
        r->count++;
    else
        r->count = r->max;
    for (i = r->count - 1; i > 0; i--)
        memcpy(buf + i * size, buf + (i - 1) * size, size);
    memcpy(buf, data, size);
}

int GAMEUTIL_get_data_record_info(RecordInfo *r, int index)
{
    if (index >= 0 && index < r->count)
        return (int)r->buf + index * r->size;
    return 0;
}

void GAMEUTIL_reset_status_manager(StatusManager *p, int status)
{
    p->time = 0.0f;
    p->last_changed = status;
    p->prev = status;
    p->cur = status;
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

void GAMEUTIL_reset_status_continue_time_status_manager(StatusManager *s)
{
    s->time = 0.0f;
}

int GAMEUTIL_is_status_change_status_manager(StatusManager *s)
{
    return s->time <= 0.0f;
}

float GAMEUTIL_get_status_continue_time_status_manager(StatusManager *s)
{
    return s->time;
}

int GAMEUTIL_get_cur_status_status_manager(StatusManager *s)
{
    return s->cur;
}

int GAMEUTIL_get_pre_status_status_manager(StatusManager *s)
{
    return s->prev;
}

int GAMEUTIL_get_pre_changed_status_status_manager(StatusManager *s)
{
    return s->last_changed;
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

static int getBossSightTargetPos(s128 *out)
{
    int *it;
    void *obj = 0;
    void *boss = 0;
    int ok;
    int st;

    for (it = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = (void *)*it;
        boss = obj;
        break;
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
    if (boss != 0) {
        st = bossStatBootChk();
        ok = st > 0;
        if (st > 0) {
            if (GAMEUTIL_get_node_posi_by_id(out, boss,
                    GetSkeletonFocusNode(*(char **)&((ObjCharacter *)GetCharacterClass(boss))->controlMode + 0x14)) == ok) {
                return ok;
            }
        }
    }
    *out = ZeroPoint;
    return 0;
}
