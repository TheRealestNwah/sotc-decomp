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

Obj *GetNextSortObj(SortList *l, Obj *cur)
{
    register Obj *next asm("$3");
    Obj *o;
    int n;

    if (cur == 0) {
        int i = 0;
        register int limit asm("$3") = l->count;
        int count;

        /* Keep the initial load separate from the loop bound copy. */
        __asm__("" : "+r"(limit));
        count = limit;
        for (; i < count; i++) {
            l->idx = i;
            if (l->arr[i]) {
                cur = l->arr[i];
                break;
            }
        }
        return cur;
    }
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(cur->next));
    next = cur->next;
    o = next;
    if (next == 0) {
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
