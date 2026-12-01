extern void func_000ED678(int *, int *);
extern void func_000EEA28(int *, int, int, int);
/* Defined as (char *, char *, char *, int, int, float, float); the floats travel in $f12/$f13 either way, and this order matches the Original's argument setup. */
extern void func_000EED00(int *, float, int *, float, int *, int, int);
extern int func_000F2700(int *, int *);
#ifdef NONMATCHING
static void func_000F27A0(char *, char *, char *, char *, int, float);
#else
extern void func_000F27A0(char *, char *, char *, char *, int, float);
#endif
extern void func_000F2970(void *, int *, int);
extern void func_000F29C0(void *);
extern void func_000F2A40(int);
extern float get_interp_ratio_game_camera_param_manager(void *);
extern float get_interp_time_game_camera_param_manager(void *);
extern int is_reset_or_lws_movie_or_cutout_game_camera(int);

#ifdef NONMATCHING /* 1 diff, same size: no register pins, so gcc's PRE re-materializes m+0x10 and m+0xCB8 in the else branch like the Original; func_000EED00 is declared with its float arguments interleaved (inv after the first pointer, r after sel) to get the Original's argument setup order. The `off` copy of 0x664 in the sp0 compare and the `m - -0x10` spelling of the test fix the saved-register assignment. Remaining: the sp0 store goes through m+0x664 instead of cp ($s0) */
void doit_game_camera_param_manager(char *m, int a1, int a2, int a3, float dt)
{
    int sp0;
    float r;
    int off;
    float inv;
    int *sel;
    int *cp;

    sp0 = 0;
    func_000F2970(m + 0x130C, &sp0, a1);
    func_000F27A0(m, *(char **)(m + 0x664), (char *)sp0, (char *)a2, a3, dt);
    cp = (int *)(m + 0x664);
    off = 0x664;
    sel = cp;
    if (sp0 != *(int *)(m + off)) {
        func_000ED678((int *)(m + 0x10), (int *)(m + 0xCB8));
        *(int *)m = 1;
        *(int *)(m + 0x664) = sp0;
    } else {
        *(int *)m = 0;
    }
    func_000EEA28(cp, sp0, a1, a3);
    if (is_reset_or_lws_movie_or_cutout_game_camera(a3) == 1) {
        *(float *)(m + 4) = get_interp_time_game_camera_param_manager(m);
    } else if (*(int *)m == 1) {
        *(float *)(m + 4) = 0.0f;
    } else {
        *(float *)(m + 4) = *(float *)(m + 4) + dt;
    }
    r = get_interp_ratio_game_camera_param_manager(m);
    inv = 1.0f - r;
    if (*(int *)(m - -0x10) != 0) sel = (int *)(m + 0x10);
    func_000ED678((int *)(m + 0xCB8), cp);
    func_000EED00((int *)(m + 0xCB8), inv, sel, r, cp, func_000F2700(cp, sel), a3);
    func_000F29C0(m);
    func_000F2A40(a1);
}
#endif

#ifdef NONMATCHING /* 2 diffs: only the order of the two moves that copy the last two arguments into $t7/$t2 differs; a 400-iteration permuter run found nothing better */
extern int *DldSysUndefSymbol;
extern unsigned int *get_cutout_mode_manager_segment_camera_place_status(int *, void *);

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static void func_000F27A0(char *m, char *cur, char *next, char *seg, int cam, float dt)
{
    int n;
    unsigned int *list;
    int i;
    int j;
    unsigned int *e;

    n = 0;
    list = get_cutout_mode_manager_segment_camera_place_status(&n, seg + 0x1270);
    *(int *)(m + 8) = 0;
    if (list == 0 || is_reset_or_lws_movie_or_cutout_game_camera(cam) == 1) {
        *(float *)(m + 0xC) = 0.0f;
        return;
    }
    *(float *)(m + 0xC) += dt;
    if (*(float *)(m + 0xC) >= 1.0f && cur != next) {
        unsigned int *l;
        if (n <= 0) return;
        l = list;
        i = n;
        do {
            if (cur == dldElem(l)) {
                for (j = 0; j < 2; j++) {
                    e = l + 1 + j;
                    if (next == dldElem(e)) {
                        *(int *)(m + 8) = 1;
                        *(float *)(m + 0xC) = 0.0f;
                    }
                }
            }
            l += 3;
        } while (--i != 0);
    }
}
#endif
