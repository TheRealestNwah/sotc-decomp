/* MANAGER script interrupt threads (scriptIntrAllDeleteJump .. T_00087E18): the child threads and jumps a script
   segment owns. */

/* flags bit 32: jumps is set up; bit 33: threads is set up. */
typedef struct {
    unsigned long flags;
    char jumps[8];
    char threads[8];
} IntrSeg;

typedef struct {
    char pad0[0xC];
    int num;
    IntrSeg *segs;
} IntrSegList;

extern void isysInitGroup(void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, void *);
extern void isysDeleteGroupWithLinkParam(int, void *, int, int);
extern void isysDeleteGroupAllObj(void *);
extern int isysDeleteAllGroup();

static int func_00087DF0(unsigned int *link);
static int T_00087E18(unsigned int *link);

int scriptIntrAllDeleteJump(int a, int b, int c, int d)
{
    return isysDeleteAllGroup(a, (int)func_00087DF0, c, d);
}

void scriptIntrEntryChildThread(IntrSeg *seg, void *thread, char *link, void *parameter)
{
    void *group = seg->threads;

    if (!((int)(seg->flags >> 33) & 1)) {
        isysInitGroup(group);
        seg->flags |= 1UL << 33;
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
    return isysDeleteAllGroup(a, (int)T_00087E18, c, d);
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
