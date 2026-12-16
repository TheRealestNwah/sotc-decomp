#ifdef NONMATCHING
/* 6 diffs with -fno-strict-aliasing, same size (138 words). Structure fixed: out1 is an address-taken parameter (&out1 -> the entry spill sw a0,0x54(sp) and reloads), n is a plain address-taken local at sp+0x50, func_000DBC18 takes a third arg (a, still in a2), body under if (cur >= 0) with return 0 last, the prev == next case is a ternary (xori/movn), the else arm takes pc = &list[idx] before idx = next (cur and idx share $s1), the cache path re-reads a+0x3D4 for *out1 and stores a+0x3D0 last, and func_000DBD88 is declared with its two float params first (ABI-identical under EABI; the sibling still matches with that order) which gives the Original arg-setup order. cur is pinned to $17 (without it idx/prev swap s0/s1, 19 diffs). Remaining: next = idx + 1 is computed before prev = idx - 1 (written prev-first, prev and next swap s0/s2, 18 diffs), and the first get_difference_yaw_and_yaw call loads list[prev] into v0 instead of v1. */
extern int GAMEUTIL_is_between_yaw_and_yaw(float, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern void func_000DBC18(int *, float **, char *);
extern int func_000DBC88(int, float **, char *, char *);
extern int func_000DBD88(float, float, float *, char *, char *);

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
    int r;

    n = 0;
    po = &out1;
    ref = *(float *)(b + 0xA94);
    **po = yaw;
    *out2 = pitch;
    func_000DBC18(&n, list, a);
    cur = func_000DBC88(n, list, a, b);
    if (cur >= 0) {
        idx = cur;
        if (n != 1) {
            next = idx + 1;
            prev = idx - 1;
            if (prev < 0) prev = n - 1;
            if (!(next < n)) next = 0;
            if (prev == next) {
                idx = GAMEUTIL_is_between_yaw_and_yaw(ref, list[idx][1], list[next][1]) != 1 ? next : idx;
            } else {
                float **pc = &list[idx];
                idx = next;
                if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)[1], list[prev][1]) != 1) {
                    idx = prev;
                    if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)[1], list[next][1]) != 1) {
                        float d1 = GAMEUTIL_get_difference_yaw_and_yaw(list[prev][1], (*pc)[1]);
                        float d2 = GAMEUTIL_get_difference_yaw_and_yaw(list[next][1], (*pc)[1]);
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
#endif
