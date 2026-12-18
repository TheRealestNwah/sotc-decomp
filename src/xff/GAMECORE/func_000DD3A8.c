typedef int s128 __attribute__((mode(TI)));

extern int camera_collision_check_direct(void *, void *, void *, void *, int, int, void *, int);
extern int camera_collision_check_with_keep(void *, void *, void *, void *, void *, int);
extern void ConvertFromCollisionPointToDynamics(void *, void *);
extern void update_by_cam_and_look_at_posi_mode_common_camera_data(void *);
extern void update_by_yaw_pitch_mode_common_camera_data(void *);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern float GAMEUTIL_doit_interp_ratio_cntrl(void *, float);
extern void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(float, void *);
extern int is_acting_rewind_camera_dist_to_look_at(void *);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);

#define DIST_SQ(d, a, b)     __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"                          "lqc2 vf6, 0x0(%2)
"                          "vsub.xyzw vf7, vf5, vf6
"                          "vmul.xyz vf7, vf7, vf7
"                          "vaddy.x vf7, vf7, vf7y
"                          "vaddz.x vf7, vf7, vf7z
"                          "qmfc2.ni $2, vf7
"                          "mtc1 $2, %0
"                          : "=f"(d) : "r"(a), "r"(b) : "$2")

static inline int chk(void *a, void *b, void *c, void *d, int e, void *f) { return camera_collision_check_direct(a, b, c, d, e, 0, f, 1); }
static inline void conv(void *a, void *b) { ConvertFromCollisionPointToDynamics(a, b); }

static void func_000DD3A8(int outAddr, char *st0, char *co, int a3, int move, void *pos0, int camAddr, float dt)
{
    s128 *out = (s128 *)outAddr;
    char *cam = (char *)camAddr;
    register char *st __asm__("$16") = st0;
    register char *pos __asm__("$20") = pos0;
    char res[0x30] __attribute__((aligned(16)));
    char tmp[0x50] __attribute__((aligned(16)));
    char *prev;
    float dpos;
    float dprev;
    register int ok asm("$18");
    int one;
    register s128 v __asm__("$2");
    register float timerDt __asm__("$f12") = dt;

    one = 1;
    if (move == one) {
        if (*(int *)(st + 0x44) == 0) {
            prev = co + 0x60;
            __asm__("" : "+r"(pos));
            DIST_SQ(dpos, st, pos);
            DIST_SQ(dprev, st, prev);
            if (dprev < dpos) {
                ok = chk(tmp, st, pos, cam, move, *(void **)(co + 0x504)) == 0;
                if (ok) {
                    v = *(s128 *)pos;
                } else {
                    conv(res, tmp);
                    __asm__("" : "+r"(ok));
                    if (ok)
                        v = *(s128 *)pos;
                    else
                        v = *(s128 *)prev;
                    do { } while (0);
                }
            } else {
                v = *(s128 *)pos;
            }
        } else {
            if (camera_collision_check_with_keep(res, co, out, pos, cam, 0) == one)
                v = *(s128 *)res;
            else
                v = *(s128 *)pos;
        }
        *out = v;
        update_by_cam_and_look_at_posi_mode_common_camera_data(out);
        GAMEUTIL_reset_interp_ratio_cntrl(st + 0x110);
        return;
    }

    if (a3 == one) {
        int rewinding = is_acting_rewind_camera_dist_to_look_at(co + 0x11F0);
        timerDt = dt;
        if (!rewinding) {
            float r = GAMEUTIL_doit_interp_ratio_cntrl(st + 0x110, dt);
            if (r < 1.0f) {
                char *p = co + 0x60;
                *(s128 *)tmp = *out;
                *(float *)((char *)out + 0x30) = GAMEUTIL_get_interp_yaw(*(float *)(p + 0x30), *(float *)((char *)out + 0x30), r);
                *(float *)((char *)out + 0x34) = GAMEUTIL_get_interp_pitch(*(float *)(p + 0x34), *(float *)((char *)out + 0x34), r);
                update_by_yaw_pitch_mode_common_camera_data(out);
                if (camera_collision_check_with_keep(res, co, tmp, out, cam, 0) == a3) {
                    *out = *(s128 *)res;
                    update_by_cam_and_look_at_posi_mode_common_camera_data(out);
                }
            }
            return;
        }
    }
    GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(timerDt, st + 0x110);
}
