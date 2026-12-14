/* Parked at 1 difference in 193 words including the split tail func_0006F1F8.
 * Riding camera nudge from the change in player position relative to the horse.
 * The yaw clamp reads -yaw through a pointer to the yaw local (taken just before
 * the multiply), so gcc keeps the scaled yaw in $f20 through the clamp and flip
 * as in the Original (found by the permuter); f22 is copied to f21 behind an
 * empty asm. Remaining: the copy into f21 after the status call reads $f20
 * instead of $f22. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

extern int GAMEUTIL_get_riding_horse_object(int);
extern int GAMEUTIL_get_horse_move_status(void *, int);
extern int GAMEUTIL_is_player_obj_standing_on_horse(int);
extern char *GetLayoutClass(int);
extern void GAMEUTIL_get_divide_vector_value(float *, float *, int, void *, float *, float *, float *);
extern float get_merge_yaw_nico_yaw_pitch_cntrl(void *);
extern float get_merge_pitch_nico_yaw_pitch_cntrl(void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);

static void func_0006EF28(float *dst, char *w, float *p2, float *p3, float *p4)
{
    struct {
        Vec d;
        Vec p;
        Vec q;
        int one;
        float yaw;
        float pitch;
    } L __attribute__((aligned(16)));
    int horse;
    int st;
    float f20;
    float f21;
    register float f22 asm("$f22");
    float *yp;
    float yaw;

    f20 = 0.0f;
    L.yaw = f20;
    L.pitch = f20;
    horse = GAMEUTIL_get_riding_horse_object(*(int *)(w + 4));
    if (horse != 0) {
        L.one = 1;
        st = GAMEUTIL_get_horse_move_status(&L.one, horse);
        /* Keep the zero copy after the horse status call. */
        __asm__("" : "+f"(f20));
        f22 = f20;
        f21 = f22;
        __asm__("" : "+f"(f22));
        if (GAMEUTIL_is_player_obj_standing_on_horse(*(int *)(w + 4)) == 1) {
            f20 = 2.0f;
            f22 = 0.299999985f;
            f21 = 0.015f;
        } else if (st == 1) {
            f22 = 0.19999999f;
            f21 = 0.01f;
            f20 = f22;
        }
        if (0.0f < f21) {
            char *layout;

            L.p.q = *(s128 *)*(char **)(GetLayoutClass(*(int *)(w + 4)) + 0x134);
            layout = GetLayoutClass(horse);
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 :
                                 : "r"(&L.d), "r"(&L.p), "r"(*(char **)(layout + 0x134))
                                 : "memory");
            if (*(int *)(w + 0x1A4) == 1) {
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyz vf5, vf5, vf6\n"
                                     "sqc2 vf5, 0x0(%0)\n"
                                     :
                                     : "r"(&L.q), "r"(&L.d), "r"(w + 0x1B0)
                                     : "memory");
                GAMEUTIL_get_divide_vector_value(&L.yaw, &L.pitch, 0, &L.q, p2, p3, p4);
                yp = &f20;
                f20 = L.yaw * f20;
                L.yaw = f20;
                L.pitch = L.pitch * f22;
                if (f20 < 0.0f ? f21 < -*yp : f21 < f20) {
                    if (0.0f <= f20)
                        L.yaw = f21;
                    else {
                        f20 = -f21;
                        L.yaw = f20;
                    }
                }
                if (L.pitch < 0.0f ? f21 < -L.pitch : f21 < L.pitch) {
                    if (0.0f <= L.pitch)
                        L.pitch = f21;
                    else
                        L.pitch = -f21;
                }
                if (*(int *)(w + 0x298) == 1) {
                    f20 = -L.yaw;
                    L.yaw = f20;
                }
            }
            *(int *)(w + 0x1A4) = 1;
            *(s128 *)(w + 0x1B0) = L.d.q;
        } else {
            *(int *)(w + 0x1A4) = 0;
        }
    } else {
        *(int *)(w + 0x1A4) = 0;
    }
    yaw = GAMEUTIL_increase_yaw(0, get_merge_yaw_nico_yaw_pitch_cntrl(w + 0xC), L.yaw);
    GAMEUTIL_get_direction_by_yaw_pitch(dst, yaw, GAMEUTIL_increase_pitch(0, 0, get_merge_pitch_nico_yaw_pitch_cntrl(w + 0xC), L.pitch, 1.4835299f, -1.4835299f));
}
#endif
