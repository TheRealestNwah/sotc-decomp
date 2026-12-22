#include "gamecore/camera_pause_place.h"

typedef struct {
    s128 q;
} QuadCopy;

typedef struct {
    float x;
    float y;
} Key;

typedef struct {
    Vector position;
    Vector target;
    char pad20[0x10];
    float first;
    float second;
    float last;
} PauseParameters;

extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern struct {
    char pad[0x170];
    float speed;
} gcGlobalVar;
extern float RO_00181008;
extern QuadCopy ZeroPoint;
extern QuadCopy ZeroVector;
extern float RO_00180F90;
extern Key RO_00180F68[];
extern Key RO_00180FD0[];
extern Key RO_00180F98[];
extern Key RO_00181010[];
extern int *DldSysUndefSymbol;
extern char SH_SCameraModeConditionParamNORMAL[];
extern void *memset(void *, int, unsigned int);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);
extern void iosApplyRotMatrix(float *, float *, float *);
extern void CAM_get_camera_position_by_look_at(float *, float *, float *, float);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, float *, float *);
extern void set_camera_parameter_cameraman(void *, float *, float *, float *, float);
extern float get_view_angle_camera_view_angle_cntrl(void *control);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern void *CAM_get_target_obj(void *);
extern float GAMEUTIL_get_object_move_noise(void *);
extern void *is_this_camera_region_alive(void *, int);
extern int get_region_type_camera_region(void *);
extern float get_hit_region_ofst_camera_region(void *);
extern void GAMEUTIL_set_parameter_col_plane_info_filter(char *, float, float);
extern void GAMEUTIL_doit_col_plane_info_filter(char *, char *, float);
extern void *get_camera_obj(void *);
extern int GAMEUTIL_is_boss_booting(void);
extern void *get_apply_camera_region(void *, int, unsigned long, void *, void *, int);
extern int get_priority_camera_region(void *);
extern float get_change_grace_time_camera_region(void *);
extern int get_manage_object_id_camera_region(void *);
extern void *GAMEUTIL_get_boss_obj(void);
extern int GetCollisionCameraAttributeShareArrayNumber(int);
extern void GetCollisionCameraAttributeShareArray(void *, int);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern float GetCharacterClassCurAnimationCurFrame(void *);
extern void GAMEUTIL_constructor_col_plane_info_filter(void *);
extern int is_parent_obj_boss_camera_region(void *);
extern int GAMEUTIL_get_segment_num_and_data(int *, char *);

static float get_pose_ratio_camera_pause_rise(unsigned int *s);
static float get_roll_ratio_camera_pause_rise(unsigned int *s);
static void get_end_angle_camera_pause_rise(Quad *out, float *dir);
static float get_key_value_camera_pause_rise(Key *tab, int n, float *s);
static void update_hit_region_camera_place_status(char *c, char *cam, void *x, float dt);
static void update_on_boss_col_attr_camera_place_status(char *c, char *arg1, float dt);
static void reset_on_boss_col_attr_camera_place_status();

static inline void quatToMatrix(Vec4 *m, float *q)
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
                         : : "r"(m), "r"(q) : "memory");
}

/* The second, unused operand ranks the pointer first for $v0, as in the Original. */
static inline void setUnitW(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v), "r"(v) : "memory");
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecAdd(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float distanceXZ(Vector *a, Vector *b)
{
    float distance;
    __asm__ __volatile__(
        "lqc2 vf5, 0(%1)\n"
        "lqc2 vf6, 0(%2)\n"
        "vsub.xyzw vf7, vf5, vf6\n"
        "vmul.xz vf7, vf7, vf7\n"
        "vaddz.x vf7, vf7, vf7z\n"
        "vsqrt Q, vf7x\n"
        "vwaitq\n"
        "cfc2 $2, $vi22\n"
        "mtc1 $2, %0\n"
        : "=f"(distance) : "r"(a), "r"(b) : "$2");
    return distance;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int dldCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static inline int get_attr_kind(CamRegion *r, long *kind)
{
    CamPlaceStatus *p = &r->placeStatus;
    *kind = p->colAttr;
    if (p->status == 1) {
        *kind &= 0xF000L << 30;
        return 1;
    }
    return 0;
}

void doit_camera_pause_rise(PauseRise *s, int *g, void *arg)
{
    Vec4 pos;
    Vec4 fwd;
    Vec4 up;
    Vec4 dir;
    Vec4 quat;
    Vec4 m[4];
    Vec4 rot;
    Vec4 target;
    Vec4 ofs;
    float dist;
    float ratio;
    float rollRatio;
    float len;

    len = 4.5f;
    dist = len;
    memset(rot, 0, 16);
    memset(target, 0, 16);
    if (s->state == 0)
        s->time = 0.0f;
    else
        s->time += gcGlobalVar.speed;
    ratio = get_pose_ratio_camera_pause_rise(s);
    rollRatio = get_roll_ratio_camera_pause_rise(s);
    len = GAMEUTIL_get_interp_value(100.0f, s->dist, ratio);
    get_end_angle_camera_pause_rise(target, s);
    rot[0] = GAMEUTIL_get_interp_yaw(s->yaw, target[0], ratio);
    rot[1] = GAMEUTIL_get_interp_pitch(s->pitch, target[1], ratio);
    rot[2] = GAMEUTIL_get_interp_yaw(s->roll, target[2], rollRatio);
    GetQuaternionByEulerYXZ(quat, -rot[1], rot[0], rot[2]);
    {
        Vec4 *out = m;

        __asm__("" : "+r"(out)); /* keeps the matrix address out of a saved register, as in the Original */
        quatToMatrix(out, quat);
        setUnitW(m[3]);
    }
    iosApplyRotMatrix(fwd, m[0], ZUnitVector);
    iosApplyRotMatrix(up, m[0], YUnitVector);
    CAM_get_camera_position_by_look_at(pos, fwd, s->look, len);
    vecSub(dir, pos, s->look);
    dir[1] = 0.0f;
    if (GAMEUTIL_check_and_get_normalize_vector(dir, &dist, dir) == 1 && dist > s->maxDist) {
        vecSub(ofs, pos, s->look);
        vecScale(ofs, ofs, s->maxDist / dist);
        vecAdd(pos, s->look, ofs);
    }
    set_camera_parameter_cameraman(arg, pos, fwd, up, s->fov);
    if (s->state == 2 && RO_00181008 <= s->time)
        s->state = 0;
}

void constructor_camera_pause_rise(void *work)
{
    *(int *)work = 0;
    *(int *)((char *)work + 4) = 0;
    *(QuadCopy *)((char *)work + 0x10) = ZeroPoint;
    *(QuadCopy *)((char *)work + 0x20) = ZeroPoint;
    *(QuadCopy *)((char *)work + 0x30) = ZeroVector;
    *(float *)((char *)work + 0x44) = 4.5f;
    *(float *)((char *)work + 0x40) = 4.5f;
    *(float *)((char *)work + 0x48) = 45.0f;
}

void init_camera_pause_rise(PauseRiseSetup *work, char *camera)
{
    PauseParameters *parameters = (PauseParameters *)(camera + 0x1490);
    work->state = 1;
    work->counter = 0;
    work->position.q = parameters->position.q;
    work->target.q = parameters->target.q;
    work->first = parameters->first;
    work->second = parameters->second;
    work->height = *(float *)(camera + 0x1534);
    work->unknown3C = 0.0f;
    work->last = parameters->last;
    work->distance = distanceXZ(&parameters->position, &parameters->target);
    work->viewAngle = get_view_angle_camera_view_angle_cntrl(camera + 0x1538);
}

void request_end_camera_pause_rise(void *arg0)
{
    (*(int *)((char *)(arg0) + 4)) = 0;
    (*(int *)((char *)(arg0) + 0)) = 2;
}

int is_end_camera_pause_rise(int *arg0)
{
    return *arg0 == 0;
}

float get_begin_interp_finish_time_camera_pause_rise(void)
{
    return RO_00180F90;
}

float get_end_interp_finish_time_camera_pause_rise(void)
{
    return RO_00181008;
}

static float get_pose_ratio_camera_pause_rise(unsigned int *s)
{
    switch (*s) {
    case 0:
        break;
    case 1:
        return get_key_value_camera_pause_rise(RO_00180F68, 6, s);
    case 2:
        return get_key_value_camera_pause_rise(RO_00180FD0, 8, s);
    }
    return 0.0f;
}

static float get_roll_ratio_camera_pause_rise(unsigned int *s)
{
    switch (*s) {
    case 0:
        break;
    case 1:
        return get_key_value_camera_pause_rise(RO_00180F98, 7, s);
    case 2:
        return get_key_value_camera_pause_rise(RO_00181010, 6, s);
    }
    return 0.0f;
}

static void get_end_angle_camera_pause_rise(Quad *out, float *dir)
{
    out->q = ZeroVector.q;
    out->f[0] = dir[12];
    out->f[1] = -1.5707963f;
    out->f[2] = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(3.1415926f, dir[12]);
}

static float get_key_value_camera_pause_rise(Key *tab, int n, float *s)
{
    int i;

    for (i = 0; i < n - 1; i++) {
        if (tab[i].x >= s[1])
            break;
    }
    if (i <= 0)
        return tab[0].y;
    return GAMEUTIL_get_interp_value(tab[i].y, tab[i - 1].y,
                                     GAMEUTIL_get_dist_ratio(s[1], tab[i - 1].x, tab[i].x));
}

static void update_hit_region_camera_place_status(char *c, char *cam, void *x, float dt)
{
    void *tgt = CAM_get_target_obj(cam + 0x15AC);
    float noise = GAMEUTIL_get_object_move_noise(tgt);
    char *f;
    void *reg;
    int change;

    *(void **)(c + 0xC) = is_this_camera_region_alive(*(void **)(c + 0xC), *(int *)(c + 0x10));
    if (get_region_type_camera_region(*(void **)(c + 0xC)) == 1 && noise < get_hit_region_ofst_camera_region(*(void **)(c + 0xC)))
        noise = get_hit_region_ofst_camera_region(*(void **)(c + 0xC));
    f = c + 0xD0;
    GAMEUTIL_set_parameter_col_plane_info_filter(f, noise, 2.0f);
    GAMEUTIL_doit_col_plane_info_filter(f, cam + 0x27B0, dt);
    {
        void *co = get_camera_obj(x);

        change = 1;

        reg = get_apply_camera_region(tgt, *(int *)(f + 8), *(unsigned long *)(f + 0x10), *(void **)(c + 0xC), co, GAMEUTIL_is_boss_booting());
    }
    if (*(void **)(c + 0xC) != 0 && *(void **)(c + 0xC) != reg) {
        if (get_priority_camera_region(*(void **)(c + 0xC)) >= get_priority_camera_region(reg)) {
            *(float *)(c + 0x14) += dt;
            if (*(float *)(c + 0x14) <= get_change_grace_time_camera_region(*(void **)(c + 0xC)))
                change = 0;
        }
    }
    if (change == 1) {
        *(void **)(c + 0xC) = reg;
        *(float *)(c + 0x14) = 0.0f;
    }
    if (*(void **)(c + 0xC) != 0)
        *(int *)(c + 0x10) = get_manage_object_id_camera_region(*(void **)(c + 0xC));
    else
        *(int *)(c + 0x10) = -1;
}

/* The share-array count goes to memory from its own local; the scan is guarded by found < n (found is
 * still 0, in $s4; the unused asm operand keeps it live so the test result goes to $v0) and counts down
 * over a pointer copy. */
static void update_on_boss_col_attr_camera_place_status(char *c, char *arg1, float dt)
{
    char *f = c + 0x150;
    register long best __asm__("$19");
    float bestw;
    register int found __asm__("$20") = 0;
    int st;
    int obj;

    GAMEUTIL_set_parameter_col_plane_info_filter(f, 0.0f, 2.0f);
    GAMEUTIL_doit_col_plane_info_filter(f, arg1 + 0x27B0, dt);
    st = *(int *)(f + 8);
    if (st == 1 && (*(long *)(f + 0x10) & 1L) == 1) {
        obj = (int)GAMEUTIL_get_boss_obj();
        *(int *)(c + 0x18) = obj;
        if (obj != 0) {
            best = *(long *)(c + 0xC0);
            if (*(int *)(c + 0x1B0) == st) {
                float *p;
                int n;
                int i;

                bestw = -1.0f;
                { int m = GetCollisionCameraAttributeShareArrayNumber(*(int *)(f + 0x50));
                *(int *)(c + 0x1C) = m;
                if (m >= 0xB)
                    __asm__ __volatile__("break 0"); }
                GetCollisionCameraAttributeShareArray(c + 0x20, *(int *)(f + 0x50));
                p = (float *)(c + 0x20);
                n = *(int *)(c + 0x1C);
                if (found < n) {
                    __asm__("" : : "r"(found));
                    { float *q = p; i = n;
                    do {
                    if (bestw < q[2]) {
                        best = *(long *)q;
                        bestw = q[2];
                    }
                    q += 4;
                    } while (--i != 0);
                    }
                }
            }
            *(long *)(c + 0xC0) = best;
            found = 1;
        }
    }
    if (found == 0) {
        *(int *)(c + 0x1C) = 0;
        *(long *)(c + 0xC0) = -1;
        *(int *)(c + 0x18) = 0;
    }
}

/* Finds the camera-place entry (0x18-byte records: two dld refs, a frame range lo/hi and the status
 * value at +0x14) of a managed object whose motion kind (cc+0x750) and sub-kind (cc+0x578) match and
 * whose range contains the current animation frame, returning its status or 0. The base is read inline
 * into its variable, each dld handle dereferences the layout pointer again (typed differently, so not
 * CSE-d), and the loop indexes the table by i so the entry and its +4 handle become loop givs. */
int get_manage_obj_status_camera_place_status(char *obj)
{
    char *found = 0;
    char *lc;
    char *cc;
    int s3;
    int s2;

    if (*(void **)(obj + 8) != 0) {
        lc = GetLayoutClass(*(void **)(obj + 8));
        if (lc != 0 && *(char **)(lc + 0x1A8) != 0 && **(char ***)(lc + 0x1A8) != 0) {
            cc = GetCharacterClass(*(void **)(obj + 8));
            if (cc != 0 && (s3 = *(int *)(cc + 0x750)) != 0 && (s2 = *(int *)(cc + 0x578)) != 0) {
                char *p = *(char **)(lc + 0x1A8);
                int n = dldCount(*(unsigned int **)p + 8);
                char *e;
                char *q;
                float f;
                int i;
                unsigned int *h = (unsigned int *)(*(char **)p + 0x20);
                int off = *h & 0x3FFFF;
                int *t = off != 0 ? *(int **)((char *)h - off) : 0;

                if (t != 0 && t != DldSysUndefSymbol)
                    e = (char *)t[4];
                else
                    e = 0;
                f = GetCharacterClassCurAnimationCurFrame(cc);

                for (i = 0; i < n; i++) {
                    char *a;
                    char *b;
                    q = e + i * 0x18;
                    a = dldResolve((unsigned int *)q);
                    b = dldResolve((unsigned int *)(e + i * 0x18 + 4));

                    if (a != 0 && a != (char *)s3)
                        continue;
                    if (b != 0 && b != (char *)s2)
                        continue;
                    if (!(*(float *)(q + 8) <= 0.0f || *(float *)(q + 8) <= f))
                        continue;
                    if (*(float *)(q + 0xC) <= 0.0f || f <= *(float *)(q + 0xC)) {
                        found = q;
                        break;
                    }
                }
            }
        }
    }
    return found != 0 ? *(int *)(found + 0x14) : 0;
}

void init_camera_place_status(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x10)) = -1;
    (*(int *)((char *)(arg0) + 0)) = 0;
    (*(int *)((char *)(arg0) + 4)) = 0;
    (*(int *)((char *)(arg0) + 8)) = 0;
    (*(int *)((char *)(arg0) + 0xC)) = 0;
    (*(int *)((char *)(arg0) + 0x14)) = 0;
    reset_on_boss_col_attr_camera_place_status();
    GAMEUTIL_constructor_col_plane_info_filter(arg0 + 0xD0);
    GAMEUTIL_constructor_col_plane_info_filter(arg0 + 0x150);
}

void doit_camera_place_status(PlaceStatus *p, void *arg, void *x, float time)
{
    int status;
    void *base = 0;
    void *obj = 0;

    update_hit_region_camera_place_status(p, arg, x, time);
    update_on_boss_col_attr_camera_place_status(p, arg, time);
    if (p->target != 0) {
        status = 2;
        obj = p->target;
        base = obj;
    } else if (p->region != 0) {
        status = 1;
        base = *(void **)((char *)p->region + 0x10);
        if (is_parent_obj_boss_camera_region(p->region) == 1)
            obj = GAMEUTIL_get_boss_obj();
    } else {
        status = 0;
    }
    p->status = status;
    p->base = base;
    p->obj = obj;
}

int get_place_status_camera_place_status(int *arg0)
{
    return *arg0;
}

int get_manage_obj_camera_place_status(void *arg0)
{
    return (*(int *)((char *)(arg0) + 4));
}

int get_mode_condition_segment_camera_place_status(int *out, int type, CondSrc *s)
{
    int n = 0;
    char **p;
    char *sh;

    *out = 0;
    if (type == 1) {
        n = GAMEUTIL_get_segment_num_and_data(out, *(char **)(s->mode + 0x14) + 0x24);
    } else if (type == 2) {
        p = *(char ***)(GetLayoutClass(s->obj) + 0x1A8);
        if (p != 0) {
            if (*p != 0)
                n = GAMEUTIL_get_segment_num_and_data(out, *p + 0x24);
        }
    } else {
        sh = SH_SCameraModeConditionParamNORMAL;
        if (sh != 0 && (int *)sh != DldSysUndefSymbol) {
            *out = *(int *)(sh + 0xC);
            n = *(int *)(sh + 0x10);
        } else {
            __asm__ __volatile__("break 0");
        }
    }
    return n;
}

int get_hit_camera_region_camera_place_status(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0xC));
}

int get_cutout_mode_manager_segment_camera_place_status(int *out, CutoutSrc *s)
{
    int n = 0;
    char **p;
    int t = s->type;

    *out = 0;
    if (t == 1) {
        n = GAMEUTIL_get_segment_num_and_data(out, *(char **)(s->mode + 0x14) + 0x1C);
    } else if (t == 2) {
        p = *(char ***)(GetLayoutClass(s->obj) + 0x1A8);
        if (p != 0 && *p != 0)
            n = GAMEUTIL_get_segment_num_and_data(out, *p + 0x1C);
    }
    return n;
}

int get_cam_region_col_attr_camera_place_status(CamColAttr *attr, CamColAttrRegion *region)
{
    CamColAttrStatus *p = &region->placeStatus;
    *attr = p->colAttr;
    return p->status;
}

int get_on_boss_camera_col_attr_camera_place_status(CamColAttr *attr, OnBossCamera *camera)
{
    CamColAttrStatus *p = &camera->placeStatus;
    *attr = p->colAttr;
    return p->status;
}

int is_approach_rise_ok_camera_place_status(CamRegion *r)
{
    long k;
    if (get_attr_kind(r, &k) == 1 && (k == (0xC000L << 28) || k == (0xC000L << 29))) return 0;
    return 1;
}

int is_cliff_rise_ok_camera_place_status(CamRegion *r, char **o)
{
    long k;
    if (*(int *)(*o + 0xFC) == 1) {
        if (get_attr_kind(r, &k) == 1 && (k == (0x8000L << 29) || k == (0xC000L << 29))) return 0;
        return 1;
    }
    return 0;
}

int is_cliff_rise_delay_camera_place_status(CamRegion *r)
{
    long k;
    if (get_attr_kind(r, &k) == 1 && k == (0xA000L << 30)) return 1;
    return 0;
}

int act_local_vs_ofst_camera_place_status(CamRegion *r, char **o)
{
    long k;
    if (*(int *)(*o + 0x30) == 1) return 1;
    if (get_attr_kind(r, &k) == 1 && k == (0xA000L << 29)) return 1;
    return 0;
}

int act_horse_look_at_ofst_decrease_camera_place_status(CamRegion *r)
{
    long k;
    if (get_attr_kind(r, &k) == 1 && k == (0x9000L << 30)) return 1;
    return 0;
}

int act_look_at_ofst_cut_camera_place_status(CamRegion *r)
{
    long k;
    if (get_attr_kind(r, &k) == 1 && k == (0xB000L << 30)) return 1;
    return 0;
}

static void reset_on_boss_col_attr_camera_place_status(char *p)
{
    *(int *)(p + 0x18) = 0;
    *(int *)(p + 0x1C) = 0;
    *(long *)(p + 0xC0) = -1;
}
