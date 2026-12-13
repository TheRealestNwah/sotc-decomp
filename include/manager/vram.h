#ifndef MANAGER_VRAM_H
#define MANAGER_VRAM_H

typedef struct VramInfo {
    int state;
    union {
        struct {
            unsigned int flag : 1;
            unsigned int size : 15;
            unsigned int base : 15;
            unsigned int top : 1;
        } b;
        unsigned int w;
    } attr;
    struct VramPool *pool;
    struct VramBlock *block;
    struct VramInfo *prev;
    struct VramInfo *next;
} VramInfo;

/* Accessing the span through a union preserves the link and state store order. */
typedef union { VramInfo info; } VramSpan;

typedef struct VramBlock {
    struct VramBlock *prev;
    struct VramBlock *next;
    VramSpan span;
} VramBlock;

/* The union keeps count reloads ordered after list head updates. */
typedef union VramBlockList {
    struct {
        VramBlock *head;
        int count;
    } s;
} VramBlockList;

typedef struct VramWork {
    struct VramPool *pools;
    int pad4;
    VramBlock *blocks;
    VramBlockList free;
} VramWork;

typedef struct VramPool {
    char pad0[0x40];
    int mode;
    int base;
    int size;
    int used;
    VramBlock *last;
    VramBlockList free_list;
    VramBlockList used_list;
    struct VramPool *next;
} VramPool;

extern VramWork D_00136548;

static inline void vramListPush(VramBlockList *list, VramBlock *block)
{
    if (list->s.head != 0) {
        list->s.head->prev = block;
    }
    block->prev = 0;
    block->next = list->s.head;
    list->s.head = block;
    list->s.count++;
}

void texSetModelName(int name);
VramBlock *vramAlloc(VramPool *pool, int format, int width, int height, int levels);
VramPool *vramCreateBlock(const char *name, int type, int base, int size);
void vramDeleteBlock(VramPool *pool);
void vramFree(VramBlock *block);
void vramReset(void);
void vramEnd(void);
void vramInit(void);
VramBlock *vramAllocByTBPSize(VramPool *pool, int size);

#endif /* MANAGER_VRAM_H */
