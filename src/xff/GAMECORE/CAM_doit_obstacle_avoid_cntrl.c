#ifdef NONMATCHING
/* 58 diffs (65 before the sweep's empty asm and ids pinned to $23), 4 words short (148 vs 152; was 124). Draft from the asm. w[0] is the tracked obstacle id, w[1]/w[2] a distance and a timer, w[3] a "closer than before" flag, w[4] a running maximum. The scan asks func_000E1FA8 for a count and an id list (stack: n, ids[1], hit[1]), re-measures the tracked id, or adopts the first id when slot 0 is free. GetLayoutClass takes one argument here (the Original never sets a1); 0.0f is a local set before the loop so it stays in $f21; the distance test is a goto ladder (set/clr/done) so the likely branches jump to shared stores as in the Original; the slot loop walks a hit pointer alongside the slot pointer; ids/hits are locals. Remaining: ids and hits swap s7/fp (the call's L.ids argument is CSEd with the ids local), the reset-path stores are scheduled differently, the w[4] reload at the end is hoisted above the w[4] = 0 store (int store, float load), and the loop tail uses bnez where the Original has bnel. */
extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
extern void func_000E1FA8(int *n, int *ids);
extern char *GetLayoutClass(int);
extern float func_000E1ED8(int, char *, char *, void *);

void CAM_doit_obstacle_avoid_cntrl(int *w, void *a1, void *a2, float dt)
{
    struct {
        int n;
        int ids[1];
        int hit[1];
    } L;
    float *wf = (float *)w;
    int i;
    register int * ids asm("$23");
    int *hits;
    float zero;

    if (is_reset_or_lws_movie_or_cutout_game_camera(a2) == 1) {
        w[4] = 0;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        __asm__ volatile("");
        w[3] = 0;
        return;
    }
    L.n = 0;
    L.hit[0] = 0;
    func_000E1FA8(&L.n, L.ids);
    zero = 0.0f;
    hits = L.hit;
    ids = L.ids;
    for (i = 0; i < L.n; i++) {
        int found = 0;
        int *hp = hits;

        if (w[0] == ids[i]) {
            char *lc = GetLayoutClass(w[0]);
            char *s1 = *(char **)(*(char **)(lc + 0x1A8) + 4);
            float f2 = func_000E1ED8(w[0], lc, s1, a1);

            if (!(zero < wf[1]))
                goto set;
            if (wf[1] <= f2)
                goto set;
            if (*(float *)(s1 + 0x28) <= f2)
                goto clr;
            wf[2] += dt;
            if (*(float *)(s1 + 0x2C) < wf[2])
                wf[1] = f2;
            goto done;
        set:
            wf[1] = f2;
        clr:
            w[2] = 0;
        done:
            *hp = 1;
            found = 1;
        }
        if (!found) {
            int j;
            int *s = w;
            int *idp = &ids[i];

            for (j = 0; j <= 0; j++, s += 3, hp++) {
                if (s[0] == 0) {
                    int id = *idp;
                    char *lc = GetLayoutClass(id);

                    s[0] = id;
                    ((float *)s)[1] = func_000E1ED8(id, lc, *(char **)(*(char **)(lc + 0x1A8) + 4), a1);
                    s[2] = 0;
                    *hp = 1;
                    break;
                }
            }
        }
    }
    if (*hits == 0) {
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
    }
    w[4] = 0;
    {
        float cur = wf[1];
        float mx = wf[4];
        float old = mx;

        if (mx < cur) {
            wf[4] = cur;
            mx = cur;
        }
        w[3] = old < mx;
    }
}
#endif
