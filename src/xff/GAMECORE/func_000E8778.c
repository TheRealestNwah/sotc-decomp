extern float D_0017B720;
extern void *CAM_get_target_obj(void *);
extern int GAMEUTIL_get_player_look_around_direction(void *, void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern void doit_double_spring_interp_cntrl3D(void *, void *, int, float);

#define F(b, o) (*(float *)((char *)(b) + (o)))

static void func_000E8778(char *cam, char *arg)
{
    char *p = *(char **)cam;
    float dir[4];
    float yaw;
    float pitch;
    float yawSpd = F(p, 0x4C) * 0.017453293f;
    float pitchSpd = F(p, 0x84) * 0.017453293f;
    int r;

    if (yawSpd < 0.0f)
        yawSpd = 0.0f;
    if (pitchSpd < 0.0f)
        pitchSpd = 0.0f;
    r = GAMEUTIL_get_player_look_around_direction(dir, CAM_get_target_obj(arg + 0x23C));
    if (r == 1 && GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir) == r)
        F(cam, 0xE0) = GAMEUTIL_increase_yaw(0, yaw, F(arg, 0xC) * yawSpd);
    else
        F(cam, 0xE0) = F(cam, 0xD0);
    F(cam, 0xE4) = GAMEUTIL_increase_pitch(0, 0, 0.0f, F(arg, 0x10) * pitchSpd, F(p, 0x7C) * 0.017453293f, F(p, 0x80) * 0.017453293f);
    set_param_double_spring_interp_common(cam + 0xA0, F(p, 0x10), F(p, 0x18) * 0.017453293f, F(p, 0x14), -1.0f);
    doit_double_spring_interp_cntrl3D(cam + 0xA0, cam + 0xE0, 0, D_0017B720);
}
