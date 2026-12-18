/* Parked: 42 words off (50 before ratio and f moved in the two callee prototypes, so the float arguments are set up where the Original sets them; 58 before the sweep's empty asm). Updates the camera target offset. Resets it when the camera is in reset/
   movie/cutout, builds the camera rotation about cam+0xC0 by the roll at +0x1C0, derives a forward
   vector (YUnitVector x up, normalised) and a side vector (up x forward), rotates both, then eases
   the offset at ctl+0x80 with func_000DDAC0/DDD40/E19E0 using a distance ratio. Only `up` goes
   through the asm barrier; with `sub` in it too (87 diffs) the registers shift by one. Without it,
   gcc folds sub + 0x20 into up, so the Original's separate s7 = cam+0xA0 (and t4 = s7+0x20) is
   missing. Remaining: callee-saved numbering (Original: s2 cam, s3 ctl, s4 up, s5 a2, s6 forced,
   s7 cam+0xA0), and the matrix address, which the Original rematerializes while keeping &outA in
   s1. Pins on the parameters spill (130); permuter (-j2, 30 min) best rescored 81. */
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

void CAM_doit_target_offset(char *ctl, char *cam, int a2, int a3, float f)
{
    Vec4 outA __attribute__((aligned(16)));
    Vec4 outB __attribute__((aligned(16)));
    Vec4 dyn[4] __attribute__((aligned(16)));
    Vec4 matrix[4] __attribute__((aligned(16)));
    Vec4 fwd __attribute__((aligned(16)));
    Vec4 side __attribute__((aligned(16)));
    float ratio;
    char *sub = cam + 0xA0;
    Vec4 *up = (Vec4 *)(cam + 0xC0);
    int forced = 0;
    int r;
    __asm__("" : "+r"(up));
    r = is_reset_or_lws_movie_or_cutout_game_camera(a2);

    if (r == 1) {
        CAM_reset_target_offset(ctl);
        if (act_camera_cutout_game_camera_param_manager(a2 + 0x50, a2) != r)
            return;
        forced = 1;
    }
    func_000DD928(ctl, cam, a3);
    iosRotMatrixAxis(matrix, up, 1, *(float *)(cam + 0x1C0));
    cross(&fwd, &YUnitVector, up);
    normalize(&fwd);
    iosApplyRotMatrix(&outA, matrix, &fwd);
    cross(&side, up, &fwd);
    iosApplyRotMatrix(&outB, matrix, &side);
    __asm__ volatile("");
    func_000DDAC0(dyn, ctl, cam, a2);
    ratio = GAMEUTIL_get_dist_ratio(*(float *)(cam + 0x1020), 0.5f, dyn[1].f[1]);
    ((Vec4 *)(ctl + 0x80))->q = ZeroVector.q;
    __asm__ volatile("");
    func_000DDD40(ctl + 0x80, ctl, dyn, ctl + 0x80, ratio, cam, a2, &outA, f, &outB, sub + 0x20, forced);
    func_000E19E0(ctl + 0x80, ctl, ctl + 0x80, ratio, dyn, cam, a2, forced, f);
}
#endif
