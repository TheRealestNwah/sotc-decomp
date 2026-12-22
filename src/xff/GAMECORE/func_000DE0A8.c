typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern Vec4 YUnitVector;
extern float get_view_angle_camera_view_angle_cntrl(void *);
extern void *memset(void *, int, unsigned int);
extern void iosRotMatrixAxis(void *, void *, float, int);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void GAMEUTIL_get_camera_target_look_at_position(void *, int);
extern void GAMEUTIL_set_parameter_look_at_vs_offset(float, void *, float, float, float, float);
extern int func_000E1B48(int);
extern int func_000E1B58(int);
extern int func_000E1B68(int, void *);
extern int func_000E1C10(void *, float);
extern void GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(void *, int);
extern void GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(void *, float);
extern float GAMEUTIL_doit_look_at_vs_offset(void *, void *, void *, float, void *, int, void *, void *, float);
extern float GAMEUTIL_doit_look_at_vs_offset_vec(void *, void *, float, void *, int, void *, void *, float);
extern char *GetLayoutClass(int);
extern int GAMEUTIL_check_and_get_normalize_vector(void *, int, void *);
extern void GAMEUTIL_get_local_directionZ(void *, int);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern void doit_aim_angle_interp_cntrl(void *, float, float, int, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);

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

/* No "memory" clobber: the Original reloads constants and rebuilds addresses after it. */
static inline void cross2(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b));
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

static inline void sub3(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static float func_000DE0A8(char *obj, int *prm0, char *cam, int forced, float dt)
{
    register int *prm asm("$18") = prm0;
    Vec4 la;
    Vec4 side;
    Vec4 m[4];
    Vec4 fwd;
    Vec4 v70;
    Vec4 dir;
    Vec4 dir2;
    Vec4 diff;
    Vec4 *ps = &side;
    Vec4 *py;
    Vec4 *pd;
    Vec4 *pf;
    long tmp[11];
    float yaw, pitch;
    int r;
    float ang;
    float res = 1.0f;
    float sc;
    int own;
    long *lo;
    char *sub;
    Vec4 *up;

    up = (Vec4 *)(cam + 0xC0);
    sub = cam + 0xA0;
    ang = get_view_angle_camera_view_angle_cntrl(cam + 0x1C8);
    own = *(int *)(cam + 0x23C);
    memset(ps, 0, 0x10);
    side.f[1] = 1.0f;
    iosRotMatrixAxis(m, up, *(float *)(cam + 0x1C0), 1);
    sc = 0.0f;
    cross(&fwd, &YUnitVector, up);
    normalize(&fwd);
    py = &v70;
    cross2(py, up, &fwd);
    iosApplyRotMatrix(ps, m, py);
    lo = (long *)(obj + 0xD0);
    GAMEUTIL_get_camera_target_look_at_position(&la, own);
    GAMEUTIL_set_parameter_look_at_vs_offset(*(float *)&prm[7], lo, *(float *)&prm[8], *(float *)&prm[9], *(float *)&prm[10], 1.0f);
    if (func_000E1B48(prm[6]) == 1) {
        if (prm[11] == 1) {
            if (func_000E1C10(cam, 1.0f) == 1)
                sc = 0.61086518f;
            GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(lo, func_000E1B68(own, cam));
            GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(lo, sc);
            res = GAMEUTIL_doit_look_at_vs_offset(lo, sub, sub + 0x20, ang, &la, own, prm + 0xC, ps, dt);
        }
        *(int *)(obj + 0xB0) = prm[6];
    } else if (func_000E1B58(prm[6]) == 1) {
        int ok = 1;

        if (prm[6] == 2) {
            char *lay = GetLayoutClass(own);
            pd = &dir;
            sub3(pd, obj + 0xC0, *(void **)(lay + 0x134));
            ok = GAMEUTIL_check_and_get_normalize_vector(pd, 0, pd);
        } else {
            pd = &dir;
            GAMEUTIL_get_local_directionZ(pd, own);
        }
        if (ok == 1) {
            r = GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, pd);
            if (r == ok) {
                int chg = prm[6] != *(int *)(obj + 0xB0);

                doit_aim_angle_interp_cntrl(obj + 0x124, yaw, 0.0f, chg, dt);
                doit_aim_angle_interp_cntrl(obj + 0x134, pitch, 0.0f, chg, dt);
                GAMEUTIL_get_direction_by_yaw_pitch(&dir2, *(float *)(obj + 0x130), *(float *)(obj + 0x140));
                pf = &diff;
                sub3(pf, &la, sub);
                GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(lo, 0);
                __asm__("" : : "r"(lo));
                if (func_000E1C10(cam, 2.0f) == r) {
                    long *src = (long *)(obj + 0xD0);
                    float f;

                    __builtin_memcpy(tmp, src, 0x54);
                    res = 2.4434609f;
                    GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(&tmp, res);
                    f = *(float *)&tmp;
                    if (f * GAMEUTIL_doit_look_at_vs_offset_vec(&tmp, sub + 0x20, ang, pf, own, pd, ps, dt) <= 0.0f)
                        sc = res;
                }
                GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(lo, sc);
                res = GAMEUTIL_doit_look_at_vs_offset_vec(lo, sub + 0x20, ang, pf, own, &dir2, ps, dt);
                *(int *)(obj + 0xB0) = prm[6];
                goto end;
            }
        }
        if (prm[6] != *(int *)(obj + 0xB0))
            *(int *)(obj + 0xB0) = 0;
    }
end:
    return res * *(float *)(obj + 0xDC);
}
