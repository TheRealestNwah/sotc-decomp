/* func_0007EF00 (with its func_0007F100 tail), a static of the MANAGER LWS
 * orient Source group. For each active entry (stride 0x80, state != -2)
 * whose resource key matches the requested one, it calls the static
 * func_0007E9B8 with the entry's data; the share factor is 1/activeCount
 * when w->share is set. The resource reference uses the dld decode
 * (0x3FFFF offset, DldSysUndefSymbol) like func_00081388. Real structs with
 * indexed loops give the Original's table/n load order; the second loop
 * takes &e->ref before the state test and reads fields as w->table[i].x.
 * The call sits in an inline applyEntry whose parameter order sets the
 * f14/t2 order. The float is the second-to-last parameter, matching the
 * caller func_0007FD80's prototype. */
extern void *DldSysUndefSymbol;
typedef struct DldType { char pad[0xC]; int size; } DldType;
typedef struct DldTable { char pad[8]; DldType *type; int count; char *data; } DldTable;
typedef struct Ref { char pad0[8]; unsigned int key; char pad1[0x1C]; unsigned int key2; char pad2[0x24]; char obj[4]; } Ref;
typedef struct Entry { char pad0[4]; Ref *ref; char pad1[0x3C]; int state; char pad2[0xC]; float f54; char pad3[8]; char v60[0x10]; char v70[0x10]; } Entry;
typedef struct W { char pad0[0x304]; int *arr; char pad1[4]; Entry *table; char pad2[0xEC]; int n; char pad3[0x18]; int share; } W;

static inline char *resourceData(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

extern void func_0007E9B8(int, int, int, void *, void *, void *, void *, void *, int, int, int, float, float, float);
static inline void applyEntry(int arg0, int arg1, int arg2, Ref **rp, Ref *r, int t5, char *t2, char *t3, float f14, int e1, int e2, float scale, float inv)
{
    char *t1 = resourceData(&r->key2);
    if (r->obj != 0) {
        func_0007E9B8(arg0, arg1, arg2, rp, r, t1, t2, t3, t5, e1, e2, scale, inv, f14);
    }
}
static void func_0007EF00(int arg0, int arg1, int arg2, W *w, char *key, int e1, float scale, int e2)
{
    Entry *e;
    int count = 0;
    int i;
    float inv;

    e = w->table;
    for (i = 0; i < w->n; i++, e++) {
        if (e->state != -2) {
            count++;
        }
    }
    if (count == 0) {
        return;
    }
    inv = 1.0f;
    if (w->share != 0) {
        inv = 1.0f / (float)count;
    }
    e = w->table;
    for (i = 0; i < w->n; i++, e++) {
        Ref **rp = &e->ref;
        if (e->state >= 0) {
            Ref *r = *rp;
            if (resourceData(&r->key) == key) {
                applyEntry(arg0, arg1, arg2, rp, r, w->arr[i], w->table[i].v60, w->table[i].v70, w->table[i].f54, e1, e2, scale, inv);
            }
        }
    }
}
