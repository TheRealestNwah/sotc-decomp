/* func_000EEA28: Parked attempt, 27 diffs with -fno-strict-aliasing (33 without), same size (with the split tail). Camera-param blend over a list. Remaining: s6/s7 swap (arg3 vs saved sp) and helper argument scheduling. */
#ifdef NONMATCHING
typedef struct {
    int n;
    int items;
} CamParamList;

extern void func_000EDCA8(char *, int);
extern void func_000EED00(char *, float, int, float, int, int, int);
extern void func_000F2610(char *, char *, char *, float, float);
extern void func_000F2A80(float *, int *, float *, int *, float, int, char *, int *);

static inline int isSameCamParam(char *a, char *b)
{
    char *x;
    int k;
    char *y;
    int v;
    int r;

    if (b != 0) {
        x = a + 0x4C;
        y = b + 0x4C;
        k = *(int *)(x + 0x8C);
        if (k == *(int *)(y + 0x8C)) {
            if (*(int *)(x + 0xA8) == *(int *)(y + 0xA8)) {
                if (k == 1) {
                    r = 1;
                } else {
                    v = *(int *)(x + 0x90);
                    if (v == *(int *)(y + 0x90)) {
                        if ((unsigned int)(v - 0x64) < 3) {
                            if (k == 0 || k == 4 || k == 5 || k == 6) {
                                r = 1;
                            } else {
                                r = 0;
                            }
                        } else {
                            r = 0;
                        }
                    } else {
                        r = 0;
                    }
                }
            } else {
                r = 0;
            }
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

void func_000EEA28(char *p, int sel, CamParamList *l, int a3)
{
    int i;
    int cnt;
    int last;
    float sum;
    float w;
    int i1;
    float w2;
    int i2;
    float inv;

    cnt = 0;
    sum = 0.0f;
    {
        int all[l->n];
        int same[l->n];

        func_000EDCA8(p, sel);
        if (l->n < 2) {
            return;
        }
        i1 = 0;
        i2 = 0;
        for (i = 0; i < l->n; i++) {
            all[i] = l->items + i * 0x65C;
        }
        for (i = 0; i < l->n - 1; i++) {
            func_000F2A80(&w, &i1, &w2, &i2, 1.0f, i, p, all);
            func_000EED00(p, w, i1, w2, i2, 0, a3);
        }
        for (i = 0; i < l->n; i++) {
            char *e = (char *)(l->items + i * 0x65C);
            if (isSameCamParam(p, e + 8) == 1) {
                same[cnt++] = (int)e;
                sum += *(float *)e;
            }
        }
        if (cnt < 2) {
            return;
        }
        inv = 1.0f / sum;
        last = cnt - 1;
        for (i = 0; i < last; i++) {
            func_000F2A80(&w, &i1, &w2, &i2, inv, i, p, same);
            func_000F2610(p + 0x4C, (char *)i1 + 0x4C, (char *)i2 + 0x4C, w, w2);
        }
    }
}

#endif
