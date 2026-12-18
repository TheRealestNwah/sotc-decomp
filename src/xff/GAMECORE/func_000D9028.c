extern void GAMEUTIL_set_parameter_col_plane_info_filter(char *, float, float);
extern void GAMEUTIL_doit_col_plane_info_filter(char *, char *, float);
extern int GAMEUTIL_get_boss_obj(void);
extern int GetCollisionCameraAttributeShareArrayNumber(int);
extern void GetCollisionCameraAttributeShareArray(void *, int);

/* The share-array count goes to memory from its own local; the scan is guarded by found < n (found is still 0, in $s4; the unused asm operand keeps it live so the test result goes to $v0) and counts down over a pointer copy. */
static void func_000D9028(char *c, char *arg1, float dt)
{
    char *f = c + 0x150;
    register long best __asm__("$19");
    float bestw;
    register int found __asm__("$20") = 0;
    int st;
    int obj;

    GAMEUTIL_set_parameter_col_plane_info_filter(f, 0.0f, 2.0f);
    GAMEUTIL_doit_col_plane_info_filter(f, arg1 + 0x27B0, dt);
    st = *(int *)(f + 8);
    if (st == 1 && (*(long *)(f + 0x10) & 1L) == 1) {
        obj = GAMEUTIL_get_boss_obj();
        *(int *)(c + 0x18) = obj;
        if (obj != 0) {
            best = *(long *)(c + 0xC0);
            if (*(int *)(c + 0x1B0) == st) {
                float *p;
                int n;
                int i;

                bestw = -1.0f;
                { int m = GetCollisionCameraAttributeShareArrayNumber(*(int *)(f + 0x50));
                *(int *)(c + 0x1C) = m;
                if (m >= 0xB)
                    __asm__ __volatile__("break 0"); }
                GetCollisionCameraAttributeShareArray(c + 0x20, *(int *)(f + 0x50));
                p = (float *)(c + 0x20);
                n = *(int *)(c + 0x1C);
                if (found < n) {
                    __asm__("" : : "r"(found));
                    { float *q = p; i = n;
                    do {
                    if (bestw < q[2]) {
                        best = *(long *)q;
                        bestw = q[2];
                    }
                    q += 4;
                    } while (--i != 0);
                    }
                }
            }
            *(long *)(c + 0xC0) = best;
            found = 1;
        }
    }
    if (found == 0) {
        *(int *)(c + 0x1C) = 0;
        *(long *)(c + 0xC0) = -1;
        *(int *)(c + 0x18) = 0;
    }
}
