extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
static void func_000E2118(void *, int *, int, int, float);
static void func_000E2178(void *, int *, int, float);

void CAM_doit_look_at_spring(void *a, int *b, void *c, float f)
{
    int r = is_reset_or_lws_movie_or_cutout_game_camera(c);
    func_000E2118(a, b, *b, r, f);
    func_000E2178(a, b, r, f);
}

typedef float FVEC[4] __attribute__((aligned(16)));
extern void *memset(void *, int, unsigned int);
extern void set_param_double_spring_interp_common(char *, float, float, float, float);
extern float *doit_double_spring_interp_cntrl3D(char *, float *, int, float);
extern float func_000E2278(float, float, float);

/* Look-at spring step: per axis, the spring speed limit is |offset| / (scale * range), at least
   the minimum; then sets the double spring parameters from the camera parameters and steps it. */
static void func_000E2178(void *a, int *b, int reset, float rate)
{
    FVEC v;
    char *p = (char *)b + 0x14;
    char *q = (char *)b + 0xFC0;
    char *prm = *(char **)b;

    memset(v, 0, sizeof(v));
    v[0] = func_000E2278(*(float *)(p + 0x2C) * *(float *)(q + 0x40), *(float *)(q + 0x30), *(float *)(p + 0x20));
    v[1] = func_000E2278(*(float *)(p + 0x30) * *(float *)(q + 0x44), *(float *)(q + 0x34), *(float *)(p + 0x24));
    v[2] = func_000E2278(*(float *)(p + 0x34) * *(float *)((char *)b + 0xD8), *(float *)(q + 0x38), *(float *)(p + 0x28));
    set_param_double_spring_interp_common((char *)a + 0x40, *(float *)(prm + 0x11C), *(float *)(prm + 0x124),
                                          *(float *)(prm + 0x120), -1.0f);
    doit_double_spring_interp_cntrl3D((char *)a + 0x40, v, reset, rate);
}
