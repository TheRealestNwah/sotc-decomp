/* MANAGER script interrupt threads (getStackViewFlag .. T_00087E18): the child threads and jumps a script
   segment owns. */

/* flags bit 32: jumps is set up; bit 33: threads is set up. */

#include "port.h"

typedef struct {
    unsigned EE_LONG flags;
    char jumps[8];
    char threads[8];
} IntrSeg;

typedef struct {
    char pad0[0xC];
    int num;
    IntrSeg *segs;
} IntrSegList;

typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[0x14];
    int *unk38;
    int *unk3C;
} ScriptClass;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    void *unk10;
} IntrDef;

typedef struct {
    void *unk0;
    int unk4;
    int *unk8;
} IntrNode;

extern void isysInitGroup(void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, void *);
extern void isysDeleteGroupWithLinkParam(int, void *, int, int);
extern void isysDeleteGroupAllObj(void *);
extern int isysDeleteAllGroup();

extern IntrNode *isysGroupForFirst(void *, int);
extern IntrNode *isysGroupForNext(IntrNode *, int);
extern void isysGroupForExit(void *, int);
extern ScriptClass *GetScriptClass(void *);
extern void *createScriptObj(int, int, void *, int, int, int, void *, int);
extern char rootPtn[];
extern unsigned char D_00136D58[];

static int func_00087DF0(unsigned int *link);
static int T_00087E18(unsigned int *link);

void *getStackViewFlag(void)
{
    return D_00136D58;
}

/* Raises a signal: makes the threads waiting for it jump, and starts the scripts bound to it. */
void scriptIntrSignal(IntrSeg *sig)
{
    IntrNode *node;
    IntrNode *n2;
    void *last;
    ScriptClass *cls;
    IntrDef *d;

    if ((int)((EE_LONG)sig->flags >> 32) & 1) {
        last = 0;
        for (node = isysGroupForFirst(sig->jumps, 0); node != 0; node = isysGroupForNext(node, 0)) {
            last = node->unk0;
            cls = GetScriptClass(node->unk0);
            if (cls->unk38 == 0 || *cls->unk38 < *(int *)sig) {
                cls->unk38 = (int *)sig;
                cls->unk3C = node->unk8;
            }
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }
    if ((int)(sig->flags >> 33) & 1) {
        last = 0;
        for (n2 = isysGroupForFirst(sig->threads, 0); n2 != 0; n2 = isysGroupForNext(n2, 0)) {
            last = n2->unk0;
            d = (IntrDef *)n2->unk8;
            cls = GetScriptClass(d->unk10);
            createScriptObj(d->unk4, d->unk8, rootPtn, 0x1000, 0, cls->unk20, d->unk10, 0);
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }
}

/* Makes a signal jump the thread to link. */
void scriptIntrEntryJump(IntrSeg *seg, void *thread, void *link)
{
    void *group = seg->jumps;

    if (!((int)(seg->flags >> 32) & 1)) {
        isysInitGroup(group);
        seg->flags |= 1ULL << 32;
    }
    isysAddGroupWithLinkParam(thread, group, 0, link);
}

void scriptIntrDeleteJump(IntrSeg *seg, int thread, int c)
{
    if (((int *)&seg->flags)[1] & 1)
        isysDeleteGroupWithLinkParam(thread, seg->jumps, c, 0);
}

int scriptIntrAllDeleteJump(int a, int b, int c, int d)
{
#ifdef TARGET_PC
    ((void (*)(int, int))isysDeleteAllGroup)(a, (int)func_00087DF0);
    return 0;
#else
    return isysDeleteAllGroup(a, (int)func_00087DF0, c, d);
#endif
}

void scriptIntrEntryChildThread(IntrSeg *seg, void *thread, char *link, void *parameter)
{
    void *group = seg->threads;

    if (!((int)(seg->flags >> 33) & 1)) {
        isysInitGroup(group);
        seg->flags |= 1ULL << 33;
    }
    *(void **)(link + 8) = parameter;
    *(void **)(link + 0x10) = thread;
    isysAddGroupWithLinkParam(thread, group, 0, link);
}

void scriptIntrDeleteChildThread(IntrSeg *seg, int a, int c)
{
    if ((int)(seg->flags >> 33) & 1) {
        isysDeleteGroupWithLinkParam(a, seg->threads, c, 0);
    }
}

int scriptIntrAllDeleteSubThread(int a, int b, int c, int d)
{
#ifdef TARGET_PC
    ((void (*)(int, int))isysDeleteAllGroup)(a, (int)T_00087E18);
    return 0;
#else
    return isysDeleteAllGroup(a, (int)T_00087E18, c, d);
#endif
}

void scriptIntrSegInit(void)
{
}

void scriptIntrSegDelete(IntrSegList *l)
{
    IntrSeg *segs;
    IntrSeg *s;
    void *jumps;
    void *threads;
    int i;

    segs = l->segs;
    for (i = 0; i < l->num; i++) {
        s = &segs[i];
        jumps = s->jumps;
        threads = s->threads;
        if ((int)(s->flags >> 32) & 1) {
            isysDeleteGroupAllObj(jumps);
        }
        if ((unsigned int)(s->flags >> 33) & 1) {
            isysDeleteGroupAllObj(threads);
        }
    }
}

static int func_00087DF0(unsigned int *link)
{
    if (link && *link == 0xA5A5A5A5)
        return 1;
    return 0;
}

static int T_00087E18(unsigned int *link)
{
    if (link && *link == 0xA5A5A5A4)
        return 1;
    return 0;
}
