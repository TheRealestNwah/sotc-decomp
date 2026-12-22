/* Sets up the sight-on camera parameters from the control expression. Needs
 * -fno-strict-aliasing. */
extern void get_sight_on_cntrl_param_player_expression(int *, int *, int *, float *, float *, float *, float *, float *, float *, float *, int *, int *, int *, float *, float *, float *, float *, float *, float *, void *);
extern void set_parameter_nico_sight_on(void *, int, int, int, float, float, float, float, float, float, float, int, int, int, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, int, int, float, float, float, float, float, float);
extern int GAMEUTIL_get_sight_on_reverse_cntrlLR_bool(void);
extern int GAMEUTIL_get_sight_on_reverse_cntrlUD_bool(void);
extern float GAMEUTIL_get_sight_on_angle_vel_ratio_float(void);
extern void set_option_parameter_nico_sight_on(void *, int, int, float);

static void func_00079220(void *ctx, char *c)
{
    float *P = *(float **)(c + 0x184);
    float f12 = 0.0f;
    float h = P[0x80 / 4] * 0.5f;
    float v = P[0xB4 / 4] * 0.5f;
    int a = 0;
    int b = 0;
    int d = 0;
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;
    float f4 = 0.0f;
    float f5 = 0.0f;
    float f6 = 0.0f;
    int i0 = 0;
    int i1 = 0;
    int i2 = 0;
    float f7 = 0.0f;
    float f8 = 0.0f;
    float f9 = 0.0f;
    float f10 = 0.0f;
    float f11 = 0.0f;
    int lr, ud;

    get_sight_on_cntrl_param_player_expression(&a, &b, &d, &f0, &f1, &f2, &f3, &f4, &f5, &f6, &i0, &i1, &i2, &f7, &f8, &f9, &f10, &f11, &f12, ctx);
    set_parameter_nico_sight_on(c + 0x190,
        a,
        b,
        d,
        f0,
        f1,
        f2,
        f3,
        f4,
        f5,
        f6,
        i0,
        i1,
        i2,
        f7,
        f8,
        f9,
        f10,
        f11,
        (*(float **)(c + 0x184))[0x78 / 4],
        (*(float **)(c + 0x184))[0x7C / 4],
        f12,
        h,
        -h,
        (*(float **)(c + 0x184))[0x84 / 4],
        (*(float **)(c + 0x184))[0x88 / 4],
        (*(float **)(c + 0x184))[0x8C / 4],
        (*(float **)(c + 0x184))[0x90 / 4],
        (*(float **)(c + 0x184))[0x94 / 4],
        (*(float **)(c + 0x184))[0x98 / 4],
        (*(float **)(c + 0x184))[0x9C / 4],
        (*(float **)(c + 0x184))[0xA0 / 4],
        (*(float **)(c + 0x184))[0xA4 / 4],
        (*(float **)(c + 0x184))[0xA8 / 4],
        (*(float **)(c + 0x184))[0xAC / 4],
        (*(float **)(c + 0x184))[0xB0 / 4],
        v,
        -v,
        (*(float **)(c + 0x184))[0xB8 / 4],
        (*(float **)(c + 0x184))[0xBC / 4],
        (*(float **)(c + 0x184))[0xC0 / 4],
        (*(float **)(c + 0x184))[0xC4 / 4],
        (*(float **)(c + 0x184))[0xC8 / 4],
        (*(float **)(c + 0x184))[0xCC / 4],
        1,
        1,
        (*(float **)(c + 0x184))[0xD0 / 4],
        (*(float **)(c + 0x184))[0xD4 / 4],
        (*(float **)(c + 0x184))[0xD8 / 4],
        (*(float **)(c + 0x184))[0xDC / 4],
        (*(float **)(c + 0x184))[0xE0 / 4],
        (*(float **)(c + 0x184))[0xE4 / 4]);
    lr = GAMEUTIL_get_sight_on_reverse_cntrlLR_bool();
    ud = GAMEUTIL_get_sight_on_reverse_cntrlUD_bool();
    set_option_parameter_nico_sight_on(c + 0x190, lr, ud, GAMEUTIL_get_sight_on_angle_vel_ratio_float());
}
