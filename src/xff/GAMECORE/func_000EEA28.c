/* Camera-param blend over a list: blends every entry into p, then blends again over the entries whose param kind matches p's (isSameCamParam), weighted by 1/sum. Per-file -fno-strict-aliasing. What matters: the helper has one "return 0" at the end, reached by every failed test, and "return 1" at the two successes; the early exits jump to the end of the variable-length-array block instead of returning, so the saved stack pointer has one restore and is allocated after a3; the second func_000F2A80 call passes its float last (cast prototype) to set it up in the delay slot. */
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
    char *y;
    int k;
    int v;

    if (b != 0) {
        x = a + 0x4C;
        y = b + 0x4C;
        k = *(int *)(x + 0x8C);
        if (k == *(int *)(y + 0x8C)) {
            if (*(int *)(x + 0xA8) == *(int *)(y + 0xA8)) {
                if (k == 1) {
                    return 1;
                }
                v = *(int *)(x + 0x90);
                if (v == *(int *)(y + 0x90)) {
                    if ((unsigned int)(v - 0x64) < 3) {
                        if (k == 0 || k == 4 || k == 5 || k == 6) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

static void func_000EEA28(char *p, int sel, CamParamList *l, int a3)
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
            goto end;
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
            goto end;
        }
        inv = 1.0f / sum;
        last = cnt - 1;
        for (i = 0; i < last; i++) {
            ((void (*)(float *, int *, float *, int *, int, char *, int *, float))func_000F2A80)(&w, &i1, &w2, &i2, i, p, same, inv);
            func_000F2610(p + 0x4C, (char *)i1 + 0x4C, (char *)i2 + 0x4C, w, w2);
        }
end:;
    }
}

