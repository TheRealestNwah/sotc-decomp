/* Parked: 4 diffs with -fno-strict-aliasing (42 before). Updates the camera target offset. Resets it when the
 * camera is in reset/movie/cutout, then getSideUp builds the camera rotation about the up axis by the roll and
 * rotates a forward and a side vector, and the offset at ctl+0x80 is eased with func_000DDAC0/DDD40/E19E0 using a
 * distance ratio. The helper is inlined: its matrix and vectors sit after the caller's
 * locals on the stack. The empty asm ranks the saved registers. Remaining: the order of the first four argument
 * moves of the func_000DDAC0 call. Permuter: 23,000 candidates, no improvement. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern Vec4 ZeroVector;
extern Vec4 YUnitVector;
extern void CAM_reset_target_offset(void *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern int act_camera_cutout_game_camera_param_manager(int, int);
extern void func_000DD928(void *, void *, int);
extern void func_000DDAC0(void *, void *, void *, int);
extern void func_000DDD40(void *, void *, void *, void *, float, void *, int, void *, float, void *, void *, int);
extern void func_000E19E0(void *, void *, void *, float, void *, void *, int, int, float);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void iosRotMatrixAxis(void *, void *, int, float);
extern int is_reset_or_lws_movie_or_cutout_game_camera(int);

static inline void cross(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

typedef struct { Vec4 x, y, z; } Axes;
static inline void getSideUp(Vec4 *a, Vec4 *b, char *cam)
{
    Vec4 matrix[4] __attribute__((aligned(16)));
    Vec4 fwd __attribute__((aligned(16)));
    Vec4 side __attribute__((aligned(16)));
    Vec4 *up = (Vec4 *)(cam + 0xC0);
    float roll = *(float *)(cam + 0x1C0);

    iosRotMatrixAxis(matrix, up, 1, roll);
    cross(&fwd, &YUnitVector, up);
    normalize(&fwd);
    iosApplyRotMatrix(a, matrix, &fwd);
    cross(&side, up, &fwd);
    iosApplyRotMatrix(b, matrix, &side);
}

typedef struct { char pad0[0x80]; Vec4 v80; char pad90[0xE0]; } TargetOffset;
typedef struct { Vec4 v[4]; } Target;

void CAM_doit_target_offset(TargetOffset *ctl, char *cam, int a2, int a3, float f)
{
    Vec4 outA __attribute__((aligned(16)));
    Vec4 outB __attribute__((aligned(16)));
    Target dyn;
    float ratio;
    Vec4 *up = (Vec4 *)(cam + 0xC0);
    Axes *ax = (Axes *)(cam + 0xA0);
    int forced;
    int r;

    forced = 0;
    r = is_reset_or_lws_movie_or_cutout_game_camera(a2);
    if (r == 1) {
        CAM_reset_target_offset(ctl);
        if (act_camera_cutout_game_camera_param_manager(a2 + 0x50, a2) != r)
            return;
        forced = 1;
    }
    func_000DD928(ctl, cam, a3);
    getSideUp(&outA, &outB, cam);
    __asm__("" : : "r"(ctl), "r"(cam));
    /* The loop note stops gcc from reusing addresses worked out before it. */
    do {
        func_000DDAC0(&dyn, ctl, cam, a2);
        ratio = GAMEUTIL_get_dist_ratio(*(float *)(cam + 0x1020), 0.5f, dyn.v[1].f[1]);
        ctl->v80.q = ZeroVector.q;
        func_000DDD40(&ctl->v80, ctl, &dyn, &ctl->v80, ratio, cam, a2, &outA, f, &outB, &ax->z, forced);
        func_000E19E0(&ctl->v80, ctl, &ctl->v80, ratio, &dyn, cam, a2, forced, f);
    } while (0);
}
#endif
