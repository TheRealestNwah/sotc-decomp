/* Refreshes the path table B_001A03E0 every frame: the first script object with its character, and for each of the
 * four path lists the points of its objects and their total count. */
typedef struct {
    int v[9];
} PathPoint;

typedef struct {
    PathPoint pt[4];
    int count;
    int total;
} PathGroup;

typedef struct {
    char pad0[0x5408];
    PathGroup group[4];
    int first;
    int chr;
} PathInfo;

extern char gcGlobalVar[];
extern PathInfo B_001A03E0;
extern PathGroup B_001A57E8[4]; /* B_001A03E0.group */
extern int SCRGetFirstObj(void *);
extern int GetCharacterClass(int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);

#define I(b, o) (*(int *)((char *)(b) + (o)))

static inline void setPoint(PathPoint *p, char *obj)
{
    p->v[0] = I(obj, 0x38);
    p->v[1] = I(obj, 0x3C);
    p->v[2] = I(obj, 0x40);
    p->v[3] = I(obj, 0x44);
    p->v[4] = I(obj, 0x48);
    p->v[5] = I(obj, 0x4C);
    p->v[6] = I(obj, 0x50);
    p->v[7] = I(obj, 0x54);
    p->v[8] = I(obj, 0x58);
}

static inline void addPoint(PathGroup *g, char *obj)
{
    PathPoint *p = &g->pt[g->count];

    setPoint(p, obj);
    if (p->v[1] != 0)
        g->total += *(int *)p->v[1];
    g->count++;
}

static inline void setFirst(int first)
{
    B_001A03E0.first = first;
    if (first != 0)
        B_001A03E0.chr = GetCharacterClass(first);
    else
        B_001A03E0.chr = 0;
}

void updatePathInfo(void)
{
    PathGroup *base;
    void **it;
    char *obj;
    int i;

    setFirst(SCRGetFirstObj(gcGlobalVar + 0x2B0));
    base = B_001A57E8;
    for (i = 0; i < 4; i++) {
        /* Setting g twice keeps the loop from stepping it as a pointer, as in the Original. */
        PathGroup *g = base;

        g = (PathGroup *)(i * 0x98 + (int)base);
        g->count = 0;
        g->total = 0;
        obj = 0;
        for (it = isysGroupForFirst(gcGlobalVar + 0x2EC + i * 4, 0); it != 0; it = isysGroupForNext(*&it, 0)) {
            obj = *it;
            addPoint(g, obj);
        }
        if (obj != 0)
            isysGroupForExit(obj, 0);
    }
}
