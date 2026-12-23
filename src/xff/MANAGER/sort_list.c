/* Lists of MANAGER objects sorted by depth, spread over 2^n buckets. mode 0 goes from the smallest z up and
 * mode 1 from the largest z down. */

#include "port.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct SortObj {
    void *object;
    float z;
    struct SortObj *next;
    struct SortObj *prev;
} SortObj;

typedef struct SortList {
    SortObj **buckets;
    int count;
    float scale;
    int mode;
    int current; /* bucket of the object returned last */
} SortList;

extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);

/* Inserts o into the sorted object list. One combined compare re-reads l->mode for both sort directions,
 * the head is kept in its own local, the clamp is an if/else-if, the loop breaks to a shared append tail,
 * and o->prev is stored before o->next. */
void AddSortObj(SortList *l, SortObj *o)
{
    float z = o->z;
    int n = l->count;
    int i = z * l->scale;
    int k;
    int j;
    SortObj *p;
    SortObj *top;
    int mode;
    if (i >= n)
        k = n - 1;
    else if (i < 0)
        k = 0;
    else
        k = i;
    mode = l->mode;
    j = k;
    if (mode == 1)
        j = n - k - 1;
    top = l->buckets[j];
    if (top == 0)
    {
        l->buckets[j] = o;
        o->prev = 0;
        o->next = 0;
        return;
    }
    p = top;
    for (;;)
    {
        if ((l->mode == 0 && p->z < z) || (l->mode == 1 && z < p->z))
        {
            if (p->next == 0)
                break;
            p = p->next;
            continue;
        }
        if (p->prev == 0)
        {
            l->buckets[j] = o;
            o->prev = 0;
            o->next = p;
            p->prev = o;
            return;
        }
        p->prev->next = o;
        o->prev = p->prev;
        o->next = p;
        p->prev = o;
        return;
    }
    o->next = 0;
    o->prev = p;
    p->next = o;
}

/* The object after cur, or the first one when cur is 0. */
SortObj *GetNextSortObj(SortList *l, SortObj *cur)
{
    register SortObj *next REGPIN("$3");
    SortObj *o;
    int n;

    if (cur == 0) {
        int i = 0;
        register int limit REGPIN("$3") = l->count;
        int count;

        /* Keep the initial load separate from the loop bound copy. */
        ASM_BARRIER("" : "+r"(limit));
        count = limit;
        for (; i < count; i++) {
            l->current = i;
            if (l->buckets[i]) {
                cur = l->buckets[i];
                break;
            }
        }
        return cur;
    }
#ifdef TARGET_PC
    {
    }
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(cur->next));
#endif
    next = cur->next;
    o = next;
    if (next == 0) {
        n = l->count;
        do {
            l->current++;
            if (l->current == n) {
                return 0;
            }
            o = l->buckets[l->current];
        } while (o == 0);
    }
    return o;
}

SortObj *GetFirstSortObj(SortList *list)
{
    int i = 0;
    SortObj *found = 0;

    if (list->count > 0) {
        list->current = 0;
        for (; i < list->count; i++) {
            list->current = i;
            if (list->buckets[i]) {
                found = list->buckets[i];
                break;
            }
        }
    }
    return found;
}

void InitSortObj(SortObj *o, void *object)
{
    o->object = object;
    o->prev = 0;
    o->next = 0;
}

void ClearSortList(SortList *list)
{
    int i;

    for (i = 0; i < list->count; i++)
        list->buckets[i] = 0;
    list->current = 0;
}

SortList *CreateSortList(int bits, int mode, float range)
{
    SortList *list = iosMallocAlign(rootPtn, sizeof(SortList), 4);
    int count = 1 << bits;
    int i;

    list->mode = mode;
    list->count = count;
    list->scale = (float)count / range;
    list->buckets = iosMallocAlign(rootPtn, count * sizeof(SortObj *), 4);
    for (i = 0; i < list->count; ++i)
        list->buckets[i] = 0;
    list->current = 0;
    return list;
}

void DeleteSortList(SortList *list)
{
    iosFree(list->buckets);
    iosFree(list);
}
