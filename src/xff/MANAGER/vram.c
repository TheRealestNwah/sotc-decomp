#include "port.h"
#include "manager/vram.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern int D_00136540;
extern char rootPtn[];
extern char RO_0013E500[];
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void memprintf(const char *, ...);
extern int texGetTexTBPSize(int, int, int);
/* The free list at D_00136548 + 0xC is also addressed directly. */
extern VramBlockList D_00136554;

void texSetModelName(int name)
{
    D_00136540 = name;
}

static inline void vramListRemove(VramBlockList *list, VramBlock *block)
{
    if (list->s.head == block) {
        list->s.head = block->next;
    }
    if (block->prev != 0) {
        block->prev->next = block->next;
    }
    if (block->next != 0) {
        block->next->prev = block->prev;
    }
    list->s.count--;
}

static void func_00030440(VramBlock *node, VramBlock *other)
{
    VramSpan *a = &node->span;
    VramSpan *b = &other->span;
    VramPool *owner = a->info.pool;
    VramBlockList *list;
    VramBlockList *free;

    if (a->info.attr.b.size == b->info.attr.b.size) {
        if (b->info.prev != 0)
            b->info.prev->next = &a->info;
        if (b->info.next != 0)
            b->info.next->prev = &a->info;
        a->info.prev = b->info.prev;
        a->info.next = b->info.next;
        b->info.state = 0;
        list = &owner->free_list;
        free = &D_00136554;
        vramListRemove(list, other);
        vramListPush(free, other);
    } else {
        if (b->info.prev != 0)
            b->info.prev->next = &a->info;
        a->info.prev = b->info.prev;
        a->info.next = &b->info;
        b->info.prev = &a->info;
        b->info.attr.b.size = b->info.attr.b.size - a->info.attr.b.size;
        b->info.attr.b.base = b->info.attr.b.base + a->info.attr.b.size;
    }
    if (owner->last == other)
        owner->last = node;
}

static inline VramBlock *vramNewBlock(VramPool *pool, VramBlockList *list, int state, unsigned int base, int size)
{
    VramBlock *b = D_00136548.free.s.head;
    VramInfo *d;

    vramListRemove(&D_00136548.free, b);
    vramListPush(list, b);
    d = &b->span.info;
    d->state = state;
    d->attr.b.flag = 0;
    d->attr.w = (d->attr.w & 0x8000FFFF) | (base << 16);
    d->attr.b.size = size;
    d->pool = pool;
    d->block = b;
    d->prev = 0;
    d->next = 0;
    return b;
}

static VramBlock *func_000305B8(VramPool *pool, int size)
{
    VramBlock *res = 0;
    VramBlock *n = pool->free_list.s.head;

#ifdef TARGET_PC
    {
    }
#else
    __asm__ __volatile__("pref 0, 0x20(%0)" : : "r"(n));
#endif
    while (n != 0) {
        if (n->span.info.attr.b.size >= size) {
            int st = 2;
            res = vramNewBlock(pool, &pool->used_list, st, n->span.info.attr.b.base, size);
            func_00030440(res, n);
            break;
        }
        n = n->next;
#ifdef TARGET_PC
        {
        }
#else
        __asm__ __volatile__("pref 0, 0x20(%0)" : : "r"(n));
#endif
    }
    return res;
}

static inline int blockIsFree(VramInfo *b)
{
    int r;
    if (b != 0)
        r = b->state == 1;
    else
        r = 0;
    return r;
}

static inline void blockUnlink(VramInfo *b)
{
    if (b->prev)
        b->prev->next = b->next;
    if (b->next)
        b->next->prev = b->prev;
}

static inline void nodeRelease(VramBlock *n, VramPool *pool)
{
    VramBlockList *fl = &D_00136554;
    n->span.info.state = 0;
    vramListRemove(&pool->free_list, n);
    vramListPush(fl, n);
}

static void func_00030710(VramBlock *n)
{
    VramInfo *b = &n->span.info;
    VramInfo *next;
    VramInfo *prev;

    b->state = 1;
    {
        VramPool *pool = b->pool;
        VramBlockList *from = &pool->used_list;
        VramBlockList *to = &pool->free_list;
        next = b->next;
        prev = b->prev;
        vramListRemove(from, n);
        vramListPush(to, n);
    }
    if (blockIsFree(next)) {
        b->attr.b.size = b->attr.b.size + next->attr.b.size;
        blockUnlink(b->next);
        nodeRelease(next->block, b->pool);
    }
    if (blockIsFree(prev)) {
        prev->attr.b.size = prev->attr.b.size + b->attr.b.size;
        blockUnlink(b);
        nodeRelease(b->block, b->pool);
    }
}

static inline void vramListRemoveKeepHead(VramBlockList *list, VramBlock *block)
{
    VramBlock *head = list->s.head;

    /* Keep the head in a separate register for the comparison. */
    ASM_BARRIER("" : "+r"(head));
    if (head == block) {
        list->s.head = block->next;
    }
    if (block->prev != 0) {
        block->prev->next = block->next;
    }
    if (block->next != 0) {
        block->next->prev = block->prev;
    }
    list->s.count--;
}

static void func_000309B8(VramPool *pool)
{
    VramBlock *b = D_00136548.free.s.head;
    VramInfo *d = &b->span.info;
    unsigned int base = (pool->base & 0x7FFF) << 16;
    int size = pool->size;
    int state;
    VramBlockList *available = &pool->free_list;

    /* Keep the info address available before removing the free block. */
    ASM_BARRIER("" : "+r"(b) : "r"(d));
    vramListRemoveKeepHead(&D_00136548.free, b);
    state = 1;
    vramListPush(available, b);
    d->state = state;
    d->attr.b.flag = 0;
    d->attr.w = (d->attr.w & 0x8000FFFF) | base;
    d->attr.b.size = size;
    d->block = b;
    d->pool = pool;
    d->prev = 0;
    d->next = 0;
    pool->last = b;
}

VramBlock *vramAlloc(VramPool *pool, int format, int width, int height, int levels)
{
    int total = 0;
    int i;
    for (i = 0; i < levels; ++i)
        total += texGetTexTBPSize(width >> i, height >> i, format);
    return func_000305B8(pool, total);
}

static inline void vramBlockInit(VramBlock *block)
{
    block->next = 0;
    block->prev = 0;
}

static inline void vramListInit(VramBlockList *list)
{
    list->s.head = 0;
    list->s.count = 0;
}

VramPool *vramCreateBlock(const char *name, int type, int base, int size)
{
    VramPool *pool = iosMallocAlign(rootPtn, sizeof(VramPool), 4);

    pool->next = D_00136548.pools;
    D_00136548.pools = pool;
    switch (type) {
    case 0:
        pool->base = base;
        pool->size = size;
        pool->mode = 0;
        pool->used = 0;
        break;
    case 1:
        pool->base = base;
        pool->size = size;
        pool->mode = 0;
        pool->used = 0;
        break;
    case 2:
        pool->base = base;
        pool->mode = 1;
        pool->size = size;
        pool->used = 0;
        break;
    case 3:
        pool->base = base;
        pool->mode = 2;
        pool->size = size;
        pool->used = 0;
        break;
    case 4:
        pool->base = base;
        pool->mode = 3;
        pool->size = size;
        pool->used = 0;
        break;
    }
    vramListInit(&pool->free_list);
    vramListInit(&pool->used_list);
    func_000309B8(pool);
    return pool;
}

void vramDeleteBlock(VramPool *pool)
{
    iosFree(pool);
}

/* Keep the release call from becoming a tail call. */
void vramFree(VramBlock *v)
{
    if (v->span.info.state == 2) {
        if (!v->span.info.attr.b.flag) {
            func_00030710(v);
            ASM_BARRIER_VOLATILE("");
        }
    }
}

#ifdef TARGET_PC
#define PREFETCH(p) do { \
} while (0)
#else
#define PREFETCH(p) __asm__ __volatile__("pref 0, 0x20(%0)" : : "r"(p))
#endif

void vramReset(void)
{
    VramPool *pool;
    VramBlock *v;
    VramBlock *next;

    for (pool = D_00136548.pools; pool != 0; pool = pool->next) {
        v = pool->used_list.s.head;
        PREFETCH(v);
        while (v != 0) {
            next = v->next;
            if (!v->span.info.attr.b.flag && v->span.info.state == 2) {
                func_00030710(v);
            }
            v = next;
            PREFETCH(v);
        }
        func_000305B8(pool, pool->used);
    }
}

void vramEnd(void)
{
    iosFree(D_00136548.blocks);
}

void vramInit(void)
{
    int i;

    D_00136548.pools = 0;
    vramListInit(&D_00136548.free);
    D_00136548.blocks = iosMallocAlign(rootPtn, 0x3000, 4);
    for (i = 0; i < 0x180; i++) {
        vramBlockInit(D_00136548.blocks);
        vramListPush(&D_00136548.free, &D_00136548.blocks[i]);
    }
    memprintf(RO_0013E500);
}

VramBlock *vramAllocByTBPSize(VramPool *pool, int size)
{
    return func_000305B8(pool, size);
}
