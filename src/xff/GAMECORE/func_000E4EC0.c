/* Picks the game camera mode: held (0), LWS fixed point (7) or main (8), look around (3), stick moved (6), boss (4) or
   object interest (5), direction reset (2) and normal (1). Clears the boss interest lock on a reset or cutout. */
extern float D_0017B720;
extern int D_0017B72C;
extern int D_0017B730;
extern int D_0017B734;
extern int func_000EB8D0(void *, void *);
extern int func_000EB958(void *);
extern void func_000EC1B8(void *);
extern int CAM_motion_kind_get_interest_dir_reset_attr_target(void *);
extern int CAM_motion_kind_is_look_around_motion_target(void *);
extern void *CAM_get_target_obj(void *);
extern int CheckSwordIndicateAimPoint(void *);
extern int GAMEUTIL_get_boss_interest_position(float *, int);
extern void *GAMEUTIL_get_horse_obj(void);
extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int GAMEUTIL_is_push_or_down_1p_button(int, int);
extern int *GetPlayerControlButtonContext(void);
extern int act_camera_cutout_game_camera_param_manager(int *, char *);
extern void *get_cur_camera_target(void *);
extern void *get_fixed_point_type_camera_lws_animation(void);
extern void *get_main_type_camera_lws_animation(void);

static inline int isHeld(char *g)
{
    if (*(int *)(g + 0x2C40) > 0)
        return 1;
    return 0;
}

static inline int isFixedPointLws(char *lws)
{
    return func_000EB8D0(lws, get_fixed_point_type_camera_lws_animation());
}

static inline int isMainLws(char *lws)
{
    return func_000EB8D0(lws, get_main_type_camera_lws_animation());
}

static inline int isStickMoved(char *cam)
{
    if (*(int *)(cam + 8) == 1 && (*(float *)(cam + 0xC) != 0.0f || *(float *)(cam + 0x10) != 0.0f))
        return 1;
    return 0;
}

static inline int isPushInterestButton(char *g)
{
    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 1
        || (*(int *)(g + 0x3110) == 1
            && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1))
        return 1;
    return 0;
}

static inline int isBossInterest(int mode, char *g)
{
    char *cam = g + 0x1370;
    float pos[4];

    if (*(int *)(cam + 4) == 1 && !func_000EB958(cam) && !D_0017B730 && isPushInterestButton(g) == 1) {
        if (mode == 4)
            return 1;
        if (GAMEUTIL_get_boss_interest_position(pos, 0) == 1
            || CheckSwordIndicateAimPoint(CAM_get_target_obj(cam + 0x23C)) > 0)
            return 1;
    }
    return 0;
}

static inline int isPushObjectButton(char *g)
{
    if (*(int *)(g + 0x3110) == 0 && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1)
        return 1;
    return 0;
}

static inline int isObjectInterest(char *g, void *arg)
{
    char *cam = g + 0x1370;
    void *target = get_cur_camera_target(arg);

    if (*(int *)(cam + 4) == 1 && !func_000EB958(cam) && GAMEUTIL_get_horse_obj() != 0
        && GAMEUTIL_get_riding_horse_object(target) == 0 && *(int *)(g + 0x3114) == 1 && isPushObjectButton(g) == 1) {
        *(void **)(g + 0x3118) = GAMEUTIL_get_horse_obj();
        return 1;
    }
    *(int *)(g + 0x3114) = 0;
    *(int *)(g + 0x3118) = 0;
    return 0;
}

static inline int isReset(char *g)
{
    int r = 0;
    char *dir = g + 0x2D20;

    if (D_0017B720 > 0.0f) {
        if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B734) == 1) {
            *(int *)(dir + 0x94) = 1;
            *(int *)(dir + 0x98) = 3;
            r = 1;
        } else if (CAM_motion_kind_get_interest_dir_reset_attr_target(g + 0x15AC) != 0) {
            *(int *)(dir + 0x94) = 1;
            if (*(int *)(dir + 0x98) == 0)
                *(int *)(dir + 0x98) = CAM_motion_kind_get_interest_dir_reset_attr_target(g + 0x15AC);
            r = 1;
        }
    }
    if (r == 0) {
        if (*(int *)(dir + 0x94) != 0) {
            r = 1;
            *(int *)(dir + 0x94) = 2;
        }
        if (r == 0) {
            *(int *)(dir + 0x94) = 0;
            *(int *)(dir + 0x98) = 0;
        }
    }
    return r;
}

static inline int resetOrMovieOrCutout(char *camera)
{
    int mode = *(int *)(camera + 0x1360);
    int reset;

    if (mode == 0 || mode == 8)
        reset = 1;
    else
        reset = 0;
    if (reset == 1 || act_camera_cutout_game_camera_param_manager((int *)(camera + 0x50), camera) == 1)
        return 1;
    return 0;
}

static int func_000E4EC0(char *g, void *arg)
{
    char *cam = g + 0x1370;
    int mode;

    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 0)
        D_0017B730 = 0;
    func_000EC1B8(cam);
    if (isHeld(g) == 1)
        mode = 0;
    else if (isFixedPointLws(g + 0x3270) == 1)
        mode = 7;
    else if (isMainLws(g + 0x34E0) == 1)
        mode = 8;
    else if (CAM_motion_kind_is_look_around_motion_target(g + 0x15AC) == 1)
        mode = 3;
    else if (isStickMoved(cam) == 1)
        mode = 6;
    else if (isBossInterest(*(int *)(g + 0x1364), g) == 1)
        mode = 4;
    else if (isObjectInterest(g, arg) == 1)
        mode = 5;
    else if (isReset(g) == 1)
        mode = 2;
    else
        mode = 1;
    if (resetOrMovieOrCutout(g) == 1) {
        D_0017B730 = 0;
        *(float *)(cam + 0x1828) = 0.0f;
    }
    return mode;
}
