static inline int listHas(int *list, int v)
{
    int i;

    for (i = 0; list[i] >= 0; i++) {
        if (list[i] == v)
            return 1;
    }
    return 0;
}

static inline void unloadUnused(int *cur, int *req, void (*unload)(int))
{
    int i;

    for (i = 0; *(int *)((i << 2) + (int)cur) >= 0; i++) {
        if (!listHas(req, *(int *)((i << 2) + (int)cur)) && unload != 0)
            unload(*(int *)((i << 2) + (int)cur));
    }
}

static void func_0002ABB0(int *cur, int *req, void (*load)(int), void (*unload)(int), int first)
{
    int tmp[8];
    int n;
    int i, j;

    if (first) {
        unloadUnused(cur, req, unload);
    }
    n = 0;
    for (i = 0; req[i] >= 0; i++) {
        if (!listHas(cur, req[i]))
            tmp[n++] = req[i];
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (tmp[i] > tmp[j]) {
                int t = tmp[i];
                tmp[i] = tmp[j];
                tmp[j] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (load != 0)
            load(tmp[i]);
    }
    if (!first) {
        unloadUnused(cur, req, unload);
    }
    {
        int *p = cur;
        int k;

        for (k = 0; k < 5; k++)
            *p++ = -1;
    }
    for (i = 0; i < 5; i++)
        cur[i] = req[i];
}
