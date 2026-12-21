/* func_000EA788: camera mode 7, the sibling of func_000EAAC0 (mode 8), whose locals and
   updateDir inline it shares. It copies only the first point, then falls back to
   CAM_get_camera_position_by_look_at when the direction to the second can't be normalized.
   hit is a TImode scalar plus four padding scalars (like dyn), so &hit is rebuilt as
   addiu sp,0x10 at each call instead of being held in $fp. The padding scalars' "m" asm sits
   before ConvertFromCollisionPointToDynamics, so they take their stack slots after hit and
   before dyn (sp+0x60). The first updateDir takes self + 0xA0, not pa, so its addresses fold
   off self like the Original's. ps is pinned to $16 (otherwise s0/s1/s2/s5 rotate). Continues
   in func_000EAA88 (CAM_doit_camera_warp_cntrl and the epilogue). */
typedef int s128 __attribute__((mode(TI)));
extern char *get_game_camera(void *);
extern void func_000ED440(char *, int);
extern int func_000ED530(void *, s128 *, s128 *, void *, void *);
extern void ConvertFromCollisionPointToDynamics(void *, void *);
extern int get_camera_position_float_by_hit_collision(void *, void *, void *, void *, void *, void *, int, float, float);
extern int check_camera_position_float_by_collision(void *, void *, void *, void *, void *, void *, int, float, float);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, float *);
extern void CAM_doit_subjective_target_visibility_and_update_cam_data(char *, char *, char *, char *, char *, void *, float, float);
extern void CAM_doit_post_update_new_camera_data_target_offset(char *, char *, char *, void *, float);
extern void CAM_doit_camera_warp_cntrl(char *, char *, float, float, float, float);
extern float D_0017B720;
extern int GAMEUTIL_check_and_get_normalize_vector(float *, int, float *);
extern int GAMEUTIL_is_yaw_pitch_get_direction(float *);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);

static inline void updateDir(char *data)
{
    float *dir = (float *)(data + 0x20);
    float len;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(data + 0x10), "r"(data) : "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(dir) : "$2");
    *(float *)(data + 0x38) = len;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2 %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(1.0f / len) : "memory");
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(data + 0x30), (float *)(data + 0x34), dir);
}

static void func_000EA788(char *self, char *src, void *arg)
{
    s128 tmp[1];
    s128 hit;
    s128 h1;
    s128 h2;
    s128 h3;
    s128 h4;
    s128 dyn;
    s128 padA;
    s128 padB;
    char *cam;
    char *cam2;
    int mode;
    int flag;
    char *pa;
    char *pb;
    char *pe;
    register char *ps asm("$16");

    cam = get_game_camera(arg);
    ps = src + 0x230;
    func_000ED440(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    *(s128 *)(self + 0xA0) = *(s128 *)ps;
    pa = self + 0xA0;
    pb = self + 0xB0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(tmp), "r"(pb), "r"(pa) : "memory");
    if (GAMEUTIL_check_and_get_normalize_vector((float *)tmp, 0, (float *)tmp) == 0 ||
        GAMEUTIL_is_yaw_pitch_get_direction((float *)tmp) == 0)
        CAM_get_camera_position_by_look_at(pa, self + 0x80, pb, *(float *)(self + 0x98));
    updateDir(self + 0xA0);
    mode = *(int *)(src + 0xB8);
    if (mode == 1) {
        ps = *(char **)(src + 0xCC);
        pe = self + 0xE0;
        if (func_000ED530(&hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            __asm__("" : : "m"(h1), "m"(h2), "m"(h3), "m"(h4));
            ConvertFromCollisionPointToDynamics(&dyn, &hit);
            { register s128 *d2 asm("$6") = &dyn;
            get_camera_position_float_by_hit_collision(pe, pb, d2, self + 0x1814, arg, ps, 0,
                                                       *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            }
            *(int *)(src + 0x260) = mode;
        } else {
            int r = check_camera_position_float_by_collision(pe, 0, self + 0x1814, pa, arg, ps, 0,
                                                             *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            if (r == mode)
                *(int *)(src + 0x260) = r;
        }
    } else {
        *(s128 *)(self + 0xE0) = *(s128 *)(self + 0xA0);
        pe = self + 0xE0;
    }
    *(s128 *)(self + 0xF0) = *(s128 *)(self + 0xB0);
    updateDir(self + 0xE0);
    cam2 = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(self + 0x520, pe, self, pe, self + 0xF0, arg,
                                                         *(float *)(pe + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(self + 0x1030, self, cam2, arg, D_0017B720);
    flag = *(int *)(self + 0x17B0);
    *(int *)(self + 0x1830) = flag;
    if (flag == 1 && *(int *)(self + 0x17BC) != 1 && *(int *)(self + 0x17B8) == 0)
        *(int *)(self + 0x1834) = 0;
    else
        *(int *)(self + 0x1834) = 1;
    *(int *)(self + 0x1838) = *(int *)(self + 0x17BC);
    CAM_doit_camera_warp_cntrl(self + 0x1840, self, -1.0f, -1.0f, -1.0f, D_0017B720);
    __asm__("" : : "m"(padA), "m"(padB));
}
