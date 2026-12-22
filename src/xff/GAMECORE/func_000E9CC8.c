#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern Vec4 ZeroPoint;
extern char *get_camera_lws_animation_param(int);
extern void *get_boot_obj_camera_lws_animation(int);
extern void *CAM_get_parent_obj_by_base_space(int, void *, void *, void *);
extern void *CAM_get_target_obj(void *);
extern char *GetLayoutClass(void *);
extern int get_camera_lws_animation_data(void *, int, void *, void *, void *, void *, void *);
extern void CAM_get_base_space_posi_and_axisXYZ(void *, void *, void *, void *, int, void *, void *, int, int, int,
                                                void *, int);
extern int GAMEUTIL_get_offset_position_by_option_space(void *, void *, void *, int, void *, void *, void *);
extern int func_000ED400(int);
extern void GAMEUTIL_get_camera_target_look_at_position(void *, void *);
extern int CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(void *, int, void *, void *, void *, float, float,
                                                               float);
extern void GetQuaternionByEulerYXZExact(void *, float, float, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetEulerYXZFromQuaternion(void *, void *);

#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

static inline int isInvertZ(char *prm)
{
    return (*(unsigned int *)(prm + 0x10) >> 12) & 1;
}

static inline float getViewDist(char *data)
{
    if (I(data, 0x80) == 1) {
        __asm__("");
        return F(data, 0x84);
    }
    return -1.0f;
}

static inline float distance(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatDirection(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline float getLookLength(int kind, void *target, void *look, void *posi)
{
    Vec4 v;
    register float len __asm__("$f14");

    if (func_000ED400(kind) == 1) {
        len = distance(look, posi);
    } else {
        GAMEUTIL_get_camera_target_look_at_position(&v, CAM_get_target_obj(target));
        len = distance(&v, posi);
    }
    if (len < 1.0f)
        len = 1.0f;
    if (len > 100.0f)
        len = 100.0f;
    return len;
}

static inline void setLookLength(void *look, void *posi, float len)
{
    Vec4 v;

    vu0_sub3(&v, look, posi);
    {
        float ratio = len / vu0_length3(&v);

        vu0_scale3(&v, &v, ratio);
        __asm__("" : "+m"(v) : "f"(len));
    }
    vu0_add3(look, posi, &v);
}

static inline void fixLookLength(void *out, void *look, int kind, void *target, void *posi)
{
    float len = getLookLength(kind, target, look, posi);

    setLookLength(out, posi, len);
}

/* Works out the LWS animation camera: the base spaces of its position and look at point, both points from the
   animation data, the roll angle and the view angle. */
static void func_000E9CC8(char *m, char *cm, void *cam)
{
    char *data;
    char *prm;
    void *posiSheet;
    void *lookSheet;
    char *target;
    char *cur;
    void *boot;
    void *posiObj;
    void *lookObj;
    char *posi;
    char *look;
    float len;

    target = cm + 0x23C;
    cur = cm + 0x60;
    data = m + 0x170;
    prm = get_camera_lws_animation_param(I(m, 0x90));
    posiSheet = prm + 0x40;
    lookSheet = prm + 0x50;
    boot = get_boot_obj_camera_lws_animation(I(m, 0x90));
    posiObj = CAM_get_parent_obj_by_base_space(I(prm, 0x3C), posiSheet, boot, cam);
    lookObj = CAM_get_parent_obj_by_base_space(I(prm, 0x4C), lookSheet, boot, cam);
    if (get_camera_lws_animation_data(data, I(m, 0x90), cur,
                                      *(void **)(GetLayoutClass(CAM_get_target_obj(target)) + 0x134), posiObj,
                                      cm + 0x70, lookObj) == 0)
        __asm__ __volatile__("break 0");
    if (I(prm, 0x44) == 0 || I(m, 0x84) == 1)
        CAM_get_base_space_posi_and_axisXYZ(m, m + 0x10, m + 0x20, m + 0x30, I(prm, 0x3C), posiSheet, boot,
                                            I(data, 8), 0, 1, cam, I(prm, 0x48));
    if (I(prm, 0x54) == 0 || I(m, 0x84) == 1)
        CAM_get_base_space_posi_and_axisXYZ(m + 0x40, m + 0x50, m + 0x60, m + 0x70, I(prm, 0x4C), lookSheet, boot,
                                            I(data, 0x54), 0, 1, cam, I(prm, 0x58));
    if (isInvertZ(prm) == 1) {
        F(data, 0x40) = -F(data, 0x40);
        F(data, 0x48) = -F(data, 0x48);
    }
    posi = m + 0x200;
    GAMEUTIL_get_offset_position_by_option_space(posi, m, data + 0x40, 1, m + 0x10, m + 0x20, m + 0x30);
    if (I(data, 0) == 0) {
        len = getLookLength(I(prm, 0x3C), target, m, posi);

        look = m + 0x210;
        CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(look, 0, &ZeroPoint, posi, m + 0x70, F(data, 0x20),
                                                            F(data, 0x24), len);
    } else {
        look = m + 0x210;
        GAMEUTIL_get_offset_position_by_option_space(look, m + 0x40, data + 0x70, 1, m + 0x50, m + 0x60, m + 0x70);
        fixLookLength(m + 0x210, look, I(prm, 0x4C), target, posi);
    }
    {
        Vec4 dir;
        Vec4 euler;
        Vec4 quat;
        Vec4 base;
        Vec4 rot;

        GetQuaternionByEulerYXZExact(&rot, F(data, 0x20), F(data, 0x24), F(data, 0x28));
        GetQuaternionByAxisDirZY(&base, m + 0x30, m + 0x20);
        vu0_quatMul(&quat, &base, &rot);
        GetEulerYXZFromQuaternion(&euler, &quat);
        F(m, 0x220) = euler.f[2];
        if (isInvertZ(prm) == 1) {
            quatDirection(&dir, &quat);
            vu0_scale3(&dir, &dir, 4.5f);
            vu0_add3(look, posi, &dir);
        }
    }
    if (I(data, 0x80) == 1) {
        __asm__("");
        F(m, 0x224) = F(data, 0x84);
    } else {
        F(m, 0x224) = -1.0f;
    }
    F(m, 0x228) = F(data, 0x8C);
}
