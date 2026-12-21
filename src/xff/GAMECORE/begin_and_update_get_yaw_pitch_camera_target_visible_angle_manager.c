extern int GAMEUTIL_is_between_yaw_and_yaw(float, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern void func_000DBC18(int *, float **, char *);
extern int func_000DBC88(int, float **, char *, char *);
extern int func_000DBD88(float, float, float *, char *, char *);

/* Pick the visible angle nearest the reference yaw, wrapping the
   sorted list at both ends. Cache the selected yaw and pitch. */
int begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(float *out1, float *out2, float yaw, float pitch, char *a, char *b)
{
    float *list[20];
    int n;
    float **po;
    int prev;
    float ref;
    register int cur asm("$17");
    int idx;
    int next;

    n = 0;
    /* Taking the address keeps out1 in the original stack slot. */
    po = &out1;
    ref = *(float *)(b + 0xA94);
    **po = yaw;
    *out2 = pitch;
    func_000DBC18(&n, list, a);
    cur = func_000DBC88(n, list, a, b);
    if (cur >= 0) {
        idx = cur;
        if (n != 1) {
            /* Keep the unwrapped right neighbor separate so the compiler
               computes prev first without swapping the two registers. */
            register int right asm("$18");

            prev = idx - 1;
            right = idx + 1;
            next = right;
            if (prev < 0)
                prev = n - 1;
            if (!(next < n))
                next = 0;
            if (prev == next) {
                idx = GAMEUTIL_is_between_yaw_and_yaw(ref, list[idx][1], list[next][1]) != 1 ? next : idx;
            } else {
                float **pc = &list[idx];
                idx = next;
                if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)[1], list[prev][1]) != 1) {
                    idx = prev;
                    if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)[1], list[next][1]) != 1) {
                        float *previous = list[prev];
                        float *center = *pc;
                        float d1, d2;

                        /* Keep the center pointer in v0 for the first comparison. */
                        __asm__("" : "+r"(center));
                        d1 = GAMEUTIL_get_difference_yaw_and_yaw(previous[1], center[1]);
                        d2 = GAMEUTIL_get_difference_yaw_and_yaw(list[next][1], (*pc)[1]);
                        if (!(d1 < d2))
                            idx = next;
                    }
                }
            }
        }
        if (func_000DBD88(yaw, pitch, list[idx], a, b) == 1) {
            *out1 = *(float *)(a + 0x3D4);
            return 1;
        }
        {
            float *p = list[idx];
            *(float *)(a + 0x3D4) = p[1];
            *(float *)(a + 0x3D8) = p[2];
            *out1 = *(float *)(a + 0x3D4);
            *(int *)(a + 0x3D0) = 1;
        }
        return 1;
    }
    return 0;
}
