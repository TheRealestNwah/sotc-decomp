/* Eases the pause menu's rising camera from its own angles towards the ones func_000D8D60 gives, places it
 * behind the look-at point, keeps it within f44 of that point horizontally, and hands the result to the
 * cameraman. State 2 ends once its time is up. */
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    int state;
    float time;
    char pad08[0x18];
    Vec4 look;
    float yaw;
    float pitch;
    float roll;
    char pad3C[4];
    float dist;
    float maxDist;
    float fov;
} PauseRise;

extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern struct {
    char pad[0x170];
    float speed;
} gcGlobalVar;
extern float RO_00181008;

extern void *memset(void *, int, unsigned int);
extern float func_000D8C70(void *);
extern float func_000D8CE8(void *);
extern void func_000D8D60(float *, void *);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);
extern void iosApplyRotMatrix(float *, float *, float *);
extern void CAM_get_camera_position_by_look_at(float *, float *, float *, float);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, float *, float *);
extern void set_camera_parameter_cameraman(void *, float *, float *, float *, float);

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
    ratio = func_000D8C70(s);
    rollRatio = func_000D8CE8(s);
    len = GAMEUTIL_get_interp_value(100.0f, s->dist, ratio);
    func_000D8D60(target, s);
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
