#include "manager/vram.h"

/* This file alone needs -fno-strict-aliasing. */
static inline void vramListRemove(VramBlockList *list, VramBlock *block)
{
    VramBlock *head = list->s.head;

    /* Keep the head in a separate register for the comparison. */
    __asm__("" : "+r"(head));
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
    __asm__("" : "+r"(b) : "r"(d));
    vramListRemove(&D_00136548.free, b);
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
