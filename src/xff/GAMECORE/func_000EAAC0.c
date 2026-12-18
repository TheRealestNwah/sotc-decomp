/* func_000EAAC0: Parked attempt, 3 diffs, same size (189 words). Alternate entry inside func_000EAA88.
   dyn is a TImode scalar (s128, not an array), so &dyn is rebuilt as addiu sp,0x50 at each call like the
   Original (an address-taken register-mode local isn't CSEd before the addressof pass). It is allocated
   after the arrays, so two more TImode locals kept in memory by an empty asm with "m" operands (it emits
   nothing) take the 0x20 bytes after it, which puts dyn at sp+0x50 (a plain s128 pad[2] array leaves it at
   0x70: 4 diffs). src pinned to $17 fixes the s0/s1 swap with src + 0x230 (was 25). Remaining: the
   argument moves before get_camera_position_float_by_hit_collision come out a3, t1, a2 instead of
   t1, a2, a3. */
#ifdef NONMATCHING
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

static void func_000EAAC0(char *self, char *src_, void *arg)
{
    register char *src asm("$17") = src_;
    s128 hit[5];
    s128 dyn;
    s128 padA;
    s128 padB;
    char *cam;
    char *cam2;
    int mode;
    int a0;
    int flag;
    char *pa;
    char *pb;
    char *pe;
    char *ps;

    cam = get_game_camera(arg);
    ps = src + 0x230;
    func_000ED440(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    *(s128 *)(self + 0xB0) = ((s128 *)ps)[1];
    *(s128 *)(self + 0xA0) = ((s128 *)ps)[0];
    pa = self + 0xA0;
    pb = self + 0xB0;
    updateDir(pa);
    mode = *(int *)(src + 0xB8);
    if (mode == 1) {
        ps = *(char **)(src + 0xCC);
        pe = self + 0xE0;
        if (func_000ED530(hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            ConvertFromCollisionPointToDynamics(&dyn, hit);
            get_camera_position_float_by_hit_collision(pe, pb, &dyn, self + 0x1814, arg, ps, 0,
                                                       *(float *)(src + 0xBC), *(float *)(src + 0xC0));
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

#endif
