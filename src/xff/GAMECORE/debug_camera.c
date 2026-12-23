/* Debug camera Source group: doit_debug_camera and DebugGetCameraWithManual, in Original
   order. Built with -fno-strict-aliasing: doit_debug_camera's mode 4 and the second half of
   mode 5 share an inline helper (storeRel) whose 96-byte inline frame block is reused for
   mode 5's ref/qp, which gcc 2.96 only does without strict aliasing.

   DebugGetCameraWithManual moves the free debug camera with the second controller's
   translation and the right stick's yaw/pitch (dead zone, squared response, pitch clamp). */

#include "gamecore/debug_camera.h"

extern void GAMEUTIL_get_yaw_pitch_by_direction(void *, void *, int);
extern unsigned char D_0017B690[];
extern unsigned char D_0017B694[];
extern float D_0017B710;
extern int D_0017B714;
extern float D_0017B698;
extern float D_0017B69C;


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
                         : : "r"(dst), "r"(src) );
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) );
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) );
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
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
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

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) );
}

static inline void vecSub(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) );
}

extern int get_camera_obj(void);
extern int DEBUG_is_locking_debug_camera(void);
extern float *get_camera_position(int);
extern float *get_camera_direction(int);
extern char *get_camera_obj_layout_class(int);
extern int get_cur_camera_mode(int);
extern int get_cur_camera_target(int);
static void func_000E41A0(VecU *, VecU *, int, float *, float *);
extern void DebugGetCameraWithPursue2(float *, float *, int, void *, void *);
static int func_000E45D0(VecU *, VecU *, int, VecU *);
extern char *GetLayoutClass(int);
extern void CopyGeometryPointer(void *, void *);
extern void GetGeometryPointerQuatPos(float *, void *);
extern int CAM_get_camera_space_axisXY(int, float *, float *, float);
extern void set_camera_position(int, float *);
extern void set_camera_direction(int, float *);
extern void set_camera_up_direction(int, float *);
extern Vec4 YUnitVector;
extern int D_0017B6A0;
extern Vec4 D_0017B6B0;
extern Vec4 D_0017B6C0;
extern unsigned char D_0017B6D0[];
static inline void storeRel(float *p, float *u)
{
    Vec4 qp[2];
    Vec4 m[4];

    GetGeometryPointerQuatPos(qp[0], D_0017B6D0);
    quatPosToMatrix(m[0], qp[0], qp[1]);
    matInverse(m[0], m[0]);
    matApply(D_0017B6B0, m[0], p);
    matApply(D_0017B6C0, m[0], u);
}

void doit_debug_camera(int arg)
{
    VecQ pos;
    Vec4 look;
    VecQ up;
    Vec4 dir;
    int cam = get_camera_obj();
    float rot = 0.0f;
    char *lay;
    int mode;
    int target;

    up.q = *(u_long128 *)YUnitVector;
    if (DEBUG_is_locking_debug_camera() == 1) {
        pos.q = *(u_long128 *)get_camera_position(cam);
        vecAdd(look, get_camera_position(cam), get_camera_direction(cam));
    } else {
        lay = get_camera_obj_layout_class(cam);
        mode = get_cur_camera_mode(arg);
        target = get_cur_camera_target(arg);
        if (mode == 2 || mode == 6) {
            DebugGetCameraWithManual((VecU *)pos.f, (VecU *)look, *(VecU **)(lay + 0x134), (float *)D_0017B690, (float *)D_0017B694);
            if (mode == 6)
                rot = 1.5707963f;
        } else if (mode == 3) {
            func_000E41A0(pos.f, look, target, D_0017B690, D_0017B694);
        } else if (mode == 4) {
            DebugGetCameraWithPursue2(pos.f, look, target, D_0017B690, D_0017B694);
            if (target != 0) {
                char *tl = GetLayoutClass(target);
                if (*(int *)(tl + 0x124) != 0) {
                    CopyGeometryPointer(D_0017B6D0, tl + 0xC0);
                    storeRel(*(float **)(lay + 0x134), YUnitVector);
                }
                D_0017B6A0 = *(int *)(tl + 0x124);
            } else {
                D_0017B6A0 = 0;
            }
        } else if (mode == 5) {
            Vec4 ref;
            Vec4 qp[2];
            Vec4 m[4];

            if (target == 0)
                D_0017B6A0 = 0;
            if (D_0017B6A0 != 0) {
                GetGeometryPointerQuatPos(qp[0], D_0017B6D0);
                quatPosToMatrix(m[0], qp[0], qp[1]);
                {
                    float *v = D_0017B6B0;
                    __asm__ __volatile__("" :: "r"(v));
                    matApply(ref, m[0], v);
                }
                __asm__ __volatile__("");
                matApply(up.f, m[0], D_0017B6C0);
            } else {
                *(u_long128 *)ref = **(u_long128 **)(lay + 0x134);
            }
            if (func_000E45D0(pos.f, look, target, ref) != 0) {
                storeRel(pos.f, up.f);
            }
        } else {
            __asm__ __volatile__("break 0");
        }
    }
    {
        float *d = dir;
        vecSub(d, look, pos.f);
        vecNormalize(d, d);
        CAM_get_camera_space_axisXY(0, up.f, d, rot);
        set_camera_position(cam, pos.f);
        set_camera_direction(cam, d);
    }
    set_camera_up_direction(cam, up.f);
}

extern struct { char pad[0x170]; float speed; } gcGlobalVar;
extern unsigned char padManagerData[];
extern float D_0017B71C;
extern int DebugGetGlobalDiffWith2ndController(VecU *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(VecU *, float, float);
extern float D_0017B718;
extern int GAMEUTIL_get_node_posi_by_id(VecU *, int, int);
extern int GetSkeletonFocusNodeDirect(int);
extern int get_main_cameraman_camera_obj(void);
extern void DebugGlobalMoveWith1stController(VecU *, VecU *);
extern void DebugGlobalMoveWith2ndController(VecU *, VecU *);
extern void GetMoveVectorOnWV(VecU *, float *, float *, int, float);
extern void iosPadGetXZInputR(float *, void *);
extern void *memset(void *, int, unsigned int);
extern char iosDefaultPadData[];

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void vecScale(void *d, void *s, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s), "r"(k) : "memory");
}

static inline void vecAddXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float dz(float v, float a, float d)
{
    return (v < 0.0f ? -v : v) < d ? 0.0f : (v < 0.0f ? -1.0f : 1.0f) * (((v < 0.0f ? -v : v) - d) * (a / (a - d)));
}

static inline float lenXZsq(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)
"
                         "vmul.xz vf7, vf7, vf7
"
                         "vaddz.x vf7, vf7, vf7z
"
                         "qmfc2.ni %0, vf7
"
                         : "=r"(d) : "r"(v));
    return d;
}

void DebugGetCameraWithManual(VecU *pos, VecU *out, VecU *src, float *yaw, float *pitch)
{
    VecU dir;
    VecU diff;
    int r;
    float sx, sy;
    float t, mag, inv, ax, ay, dx, dy, nx, ny;

    GAMEUTIL_get_direction_by_yaw_pitch(&dir, *yaw, *pitch);
    pos->q = src->q;
    r = DebugGetGlobalDiffWith2ndController(&diff);
    if (0.7999999523162842f < lenXZsq(&diff))
        D_0017B71C += gcGlobalVar.speed;
    else
        D_0017B71C = 1.0f;
    vecScale(&diff, &diff, gcGlobalVar.speed * 30.0f * D_0017B71C);
    vecAddXYZ(pos, pos, &diff);
    if (r == 0) {
        sx = padManagerData[0xFEF] / 127.5f - 1.0f;
        sy = padManagerData[0xFEE] / 127.5f - 1.0f;
        t = sy * sy + sx * sx;
        if (t < 0.15999997f) {
            sx = 0.0f;
            sy = sx;
        } else {
            mag = fsqrt(t);
            inv = 1.0f / mag;
            ny = sy * inv;
            nx = sx * inv;
            if (1.0f < mag) {
                sy = ny;
                sx = nx;
            } else {
                ay = ny;
                if (ay < 0.0f)
                    ay = -ay;
                ax = nx;
                if (ax < 0.0f)
                    ax = -ax;
                dy = ay * 0.39999998f;
                dx = ax * 0.39999998f;
                sy = dz(sy, ay, dy);
                sx = dz(sx, ax, dx);
            }
        }
        sy = sy < 0.0f ? sy * -sy : sy * sy;
        sx = sx < 0.0f ? sx * -sx : sx * sx;
        sy = sy * 1.5f;
        sx = sx * 1.5f;
        *yaw += sy * gcGlobalVar.speed + D_0017B698;
        *pitch += -sx * gcGlobalVar.speed + D_0017B69C;
        if (*pitch < 0.0f ? *pitch <= -1.5550882f : 1.5550882f <= *pitch)
            *pitch = *pitch < 0.0f ? -1.5550882f : 1.5550882f;
    }
    vecAddXYZ(out, pos, &dir);
}

static void func_000E41A0(VecU *out, VecU *focus, int obj, float *yaw, float *pitch)
{
    VecU dir;
    VecU node;
    char *lay;
    float dist;
    float sx, sy;
    float t, mag, inv, ax, ay, dx, dy, nx, ny;

    dist = D_0017B718;
    lay = GetLayoutClass(obj);
    sx = 0.0f;
    if (*(char **)(lay + 0x1A8) != 0
        && GAMEUTIL_get_node_posi_by_id(&node, obj, GetSkeletonFocusNodeDirect(*(int *)(*(char **)(lay + 0x1A8) + 8))) == 1)
        focus->q = node.q;
    else
        focus->q = (*(VecU **)(lay + 0x134))->q;
    if (!(*(int *)padManagerData & 1))
        sx = padManagerData[0x57] / 127.5f - 1.0f;
    sy = -(padManagerData[0x56] / 127.5f - 1.0f);
    t = sy * sy + sx * sx;
    if (t < 0.15999997f) {
        sx = 0.0f;
        sy = sx;
    } else {
        mag = fsqrt(t);
        inv = 1.0f / mag;
        ny = sy * inv;
        nx = sx * inv;
        if (1.0f < mag) {
            sy = ny;
            sx = nx;
        } else {
            ay = ny;
            if (ay < 0.0f)
                ay = -ay;
            ax = nx;
            if (ax < 0.0f)
                ax = -ax;
            dy = ay * 0.39999998f;
            dx = ax * 0.39999998f;
            sy = dz(sy, ay, dy);
            sx = dz(sx, ax, dx);
        }
    }
    sy = sy < 0.0f ? sy * -sy : sy * sy;
    sx = sx < 0.0f ? sx * -sx : sx * sx;
    sy = sy * 1.5f;
    sx = sx * 1.5f;
    *yaw += sy * gcGlobalVar.speed;
    *pitch += sx * gcGlobalVar.speed;
    if (*pitch < 0.0f ? *pitch <= -1.5550882f : 1.5550882f <= *pitch)
        *pitch = *pitch < 0.0f ? -1.5550882f : 1.5550882f;
    GAMEUTIL_get_direction_by_yaw_pitch(&dir, *yaw, *pitch);
    if (0.0f < *(float *)(*(char **)(GetLayoutClass(obj) + 0x1A8) + 0xC))
        dist = *(float *)(*(char **)(GetLayoutClass(obj) + 0x1A8) + 0xC);
    vecScale(&dir, &dir, -dist);
    vecAddXYZ(out, focus, &dir);
}

static inline float distSq(VecU *a, VecU *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

static int func_000E45D0(VecU *pos, VecU *focus, int obj, VecU *src)
{
    VecU old;
    VecU move;
    float stick[4];
    float v1[4];
    float v2[4];
    VecU node;
    char *layout;
    char *cam;
    char *target;

    old.q = src->q;
    if ((*(int *)padManagerData & 1))
        DebugGlobalMoveWith1stController(pos, src);
    else
        pos->q = old.q;
    DebugGlobalMoveWith2ndController(pos, pos);
    cam = GetLayoutClass(get_main_cameraman_camera_obj());
    memset(v1, 0, 0x10);
    memset(v2, 0, 0x10);
    iosPadGetXZInputR(stick, iosDefaultPadData + 0x78);
    stick[0] = stick[0] < 0.0f ? stick[0] * -stick[0] : stick[0] * stick[0];
    stick[2] = stick[2] < 0.0f ? stick[2] * -stick[2] : stick[2] * stick[2];
    v1[0] = -stick[0];
    if ((*(int *)padManagerData & 1))
        v1[2] = stick[2];
    GetMoveVectorOnWV(&move, v1, v2, *(int *)(cam + 0x164), gcGlobalVar.speed * 30.0f);
    vecAddXYZ(pos, pos, &move);
    layout = GetLayoutClass(obj);
    target = *(char **)(layout + 0x1A8);
    if (target != 0 && GAMEUTIL_get_node_posi_by_id(&node, obj, GetSkeletonFocusNodeDirect(*(int *)(target + 8))) == 1)
        focus->q = node.q;
    else
        focus->q = **(u_long128 **)(layout + 0x134);
    return distSq(pos, &old) > 0.009999998f;
}

/* Updates the debug camera's yaw and pitch from a direction. */
void update_debug_camera_yaw_pitch(int arg0)
{
    GAMEUTIL_get_yaw_pitch_by_direction(D_0017B690, D_0017B694, arg0);
}

/* Returns the debug camera view angle. */
float get_debug_camera_view_angle(void)
{
    return D_0017B710;
}

/* Returns the address of the debug camera view angle. */
void *get_debug_camera_view_angle_pointer(void)
{
    return &D_0017B710;
}

/* Returns whether the game camera model is shown. */
int is_disp_game_camera_model_ok(void)
{
    return D_0017B714;
}

/* Returns the address of the camera model display flag. */
void *is_disp_game_camera_model_ok_pointer(void)
{
    return &D_0017B714;
}

/* Returns the address of the debug camera distance. */
void *get_debug_camera_dist_to_look_at_pointer(void)
{
    return &D_0017B718;
}

/* Sets the debug camera's movement deltas. */
void set_debug_camera_move_diff(float fparg0, float fparg1)
{
    D_0017B698 = fparg0;
    D_0017B69C = fparg1;
}
