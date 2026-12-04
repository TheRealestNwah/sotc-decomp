extern float D_0017B720;
extern void constructor_camera_collision_data(void *);
extern void CAM_init_camera_warp_cntrl(void *, int, int, int);
extern void CAM_get_safety_cam_and_look_at_posi(void *, void *, void *, void *, void *, void *, int);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, float *);
extern void *get_game_camera(void *);
extern void CAM_doit_subjective_target_visibility_and_update_cam_data(void *, void *, void *, void *, void *, void *,
                                                                     float, float);
extern void CAM_doit_post_update_new_camera_data_target_offset(void *, void *, void *, void *, float);
extern void CAM_doit_camera_warp_cntrl(void *, void *, float, float, float, float);

#define I(o) (*(int *)(s + (o)))

static inline void vecSub(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(float *v)
{
    float f;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(f) : "r"(v) : "$2");
    return f;
}

static inline void vecScale(float *dst, float *src, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(k) : "memory");
}

/* Camera mode start: resets the collision data and the warp control, places the camera and
   look-at point safely, derives the view direction (0x100), distance (0x118) and yaw/pitch
   (0x110, 0x114), runs the first visibility and target offset update and the warp control,
   and counts the pending start down. */
static void func_000E6EC0(char *s, int *pending, void *arg)
{
    char *cam = s + 0xE0;
    char *look = s + 0xF0;
    char *col = s + 0x17B0;
    char *warp = s + 0x1840;
    float *dir;
    void *game;

    constructor_camera_collision_data(col);
    I(0x1830) = 0;
    I(0x1834) = 0;
    I(0x1838) = 0;
    CAM_init_camera_warp_cntrl(warp, 0, 0, 0);
    dir = (float *)(s + 0x100);
    CAM_get_safety_cam_and_look_at_posi(cam, look, s + 0xA0, s + 0xB0, s, arg, 0);
    vecSub(dir, (float *)look, (float *)cam);
    *(float *)(cam + 0x38) = vecLength(dir);
    vecScale(dir, dir, 1.0f / *(float *)(cam + 0x38));
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(s + 0x110), (float *)(s + 0x114), dir);
    game = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(s + 0x520, cam, s, cam, look, arg,
                                                           *(float *)(cam + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    I(0x1830) = *(int *)col;
    if (*(int *)col == 1 && I(0x17BC) != 1 && I(0x17B8) == 0)
        I(0x1834) = 0;
    else
        I(0x1834) = 1;
    I(0x1838) = I(0x17BC);
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
    (*pending)--;
}
