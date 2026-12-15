#ifdef NONMATCHING /* 12 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 15 without; was 21). The first-object search is a static inline shaped like GetFirstSortObj (for loop, separate found variable). Remaining: the result in $t0 instead of $a1, the missing count copy, and the next pointer in $v1 instead of $v0. */
typedef struct Obj {
    char pad[8];
    struct Obj *next;
} Obj;

typedef struct {
    Obj **arr;
    int count;
    int pad[2];
    int idx;
} SortList;

static inline Obj *first(SortList *l)
{
    int i; Obj *found = 0; int n = l->count;
    for (i = 0; i < n; i++) {
        l->idx = i;
        if (l->arr[i]) { found = l->arr[i]; break; }
    }
    return found;
}
Obj *GetNextSortObj(SortList *l, Obj *cur)
{
    Obj *o;
    int n;

    if (cur == 0)
        return first(l);
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(cur->next));
    o = cur->next;
    if (o == 0) {
        n = l->count;
        do {
            l->idx++;
            if (l->idx == n) {
                return 0;
            }
            o = l->arr[l->idx];
        } while (o == 0);
    }
    return o;
}
#endif
