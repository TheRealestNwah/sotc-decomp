/* Extends the character's path by one step: from the last point it collects the reachable neighbours of the highest rank (chosen by turn angle), picks one of them at random and appends it. The candidate lists are variable-length arrays sized by a constant int, so the stack pointer moves; the loop is written with goto because the Original keeps its test at the bottom without a copy at the entry. */
typedef int s128 __attribute__((mode(TI)));
typedef union { struct { float x, y, z, w; } v; s128 q; } Vec4;

typedef struct {
    Vec4 pos;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} Pass;

typedef struct {
    Vec4 start;
    char pad10[0xF0];
    Pass pass[20];
    unsigned int count;
    int pad384[2];
    int all;
    int check;
    char pad394[0x3C50 - 0x394];
    int state;
} Path;

typedef struct {
    Vec4 pos;
    unsigned int lineCount;
    int pad14[3];
    short linkArea;
    short linkId;
} Point;

typedef struct {
    short from;
    short to;
    int pad4;
    int flags;
    short padC;
    unsigned short rank;
} Line;

extern const int RO_001812C4;
extern const float RO_001812DC;
extern int getPathColiGroupByType(int);
extern int func_000FAEC8(void *);
extern int func_000FACB0(void *, void *, void *, int, int, int (*)());
extern int pathJudgeFunc();
extern void func_000F5D30(Path *);
extern Point *getPointDataByAreaIdx(Path *, int, int);
extern unsigned short *getConnectLineArrayByAreaIdx(Path *, int, int);
extern Line *getLineDataByAreaIdx(Path *, int, int);
extern Point *getConnectPointData(Path *, int, int, int *);
extern void func_000FA2D8(Path *, int, int, int, int *, int *, int *, unsigned int *, int *, Point *, Vec4 *, float *);
extern float iosGetRandom(void);

static inline float distXZ(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline int passPoint(Path *w, int i)
{
    if ((unsigned int)i >= w->count)
        return -1;
    return w->pass[i].point;
}

static inline int passArea(Path *w, int i)
{
    if ((unsigned int)i >= w->count)
        return -1;
    return w->pass[i].area;
}

static inline Pass *passSlot(Path *w, int i) { return i < 20 ? &w->pass[i] : 0; }
static inline Pass *passAt(Path *w, int i) { return i < 20 && (unsigned int)i < w->count ? &w->pass[i] : 0; }

static inline int addPass(Path *w, Vec4 *pos, int point, int area, int line)
{
    if (w->count < 0x13) {
        Pass *e = passSlot(w, w->count);
        e->pos.q = pos->q;
        e->point = point;
        e->area = area;
        e->line = line;
        e->last = 0;
        e->x18 = 0;
        e->x1A = 1;
        w->count++;
        return 1;
    }
    return 0;
}

static inline int otherEnd(Line *line, int cur)
{
    if (cur == line->to)
        return line->from;
    return line->to;
}

static void func_000F4148(Path *w)
{
    Vec4 from;
    char geom[0x50] __attribute__((aligned(16)));
    int flag;
    float best;
    unsigned int found = 0;
    int link;
    int prev = -1;
    int points[RO_001812C4];
    int lines[RO_001812C4];
    int areas[RO_001812C4];
    int prevArea;
    int cur;
    int curArea;
    unsigned short rank;
    unsigned int i;
    unsigned short *list;
    Point *pt;
    Point *lp;

    if (w->count == 0)
        goto out;
    if (w->state != 2 && w->state != 3 && w->check != 0) {
        Vec4 *to = (Vec4 *)passAt(w, 0);
        int group = getPathColiGroupByType(w->state);

        if (func_000FACB0(geom, w, to, group, func_000FAEC8(w), pathJudgeFunc) != 0) {
            func_000F5D30(w);
            goto out;
        }
    }
    if (w->state == 1 || w->state == 3) {
        if (w->count >= 2)
            goto out;
        if (w->count == 1 && distXZ(&w->pass[0], w) >= 45.0f) {
            __asm__("");
            goto out;
        }
    } else if (w->count >= 3) {
        goto out;
    }
    if (w->count >= 2) {
        prev = passPoint(w, w->count - 2);
        prevArea = passArea(w, w->count - 2);
        if (prev >= 0)
            from.q = getPointDataByAreaIdx(w, prev, prevArea)->pos.q;
    } else {
        from.q = w->start.q;
    }
    cur = passPoint(w, w->count - 1);
    curArea = passArea(w, w->count - 1);
    if (cur < 0)
        goto out;
    if (curArea < 0)
        goto out;
    rank = 0;
    pt = getPointDataByAreaIdx(w, cur, curArea);
    list = getConnectLineArrayByAreaIdx(w, cur, curArea);
    flag = 0;
    best = RO_001812DC;
    i = 0;
    goto test;
next:
    {
        Line *line = getLineDataByAreaIdx(w, list[i], curArea);
        int other;

        if (w->all == 0 && (line->flags & 2) == 0)
            goto skip;
        if ((line->flags & 4) != 0)
            goto skip;
        if (line->rank < rank)
            goto skip;
        if (prev == line->from)
            goto skip;
        if (prev == line->to)
            goto skip;
        if (!((cur == line->to && (line->flags & 0x20) == 0) || (cur == line->from && (line->flags & 0x40) == 0)))
            goto skip;
        other = otherEnd(line, cur);
        if (rank < line->rank) {
            rank = line->rank;
            found = 0;
            flag = 0;
        }
        func_000FA2D8(w, other, curArea, list[i], points, lines, areas, &found, &flag, pt, &from, &best);
    }
skip:
    i++;
test:
    if (i < pt->lineCount)
        goto next;
    if (getConnectPointData(w, pt->linkArea, pt->linkId, &link) != 0)
        func_000FA2D8(w, link, pt->linkArea, -1, points, lines, areas, &found, &flag, pt, &from, &best);
    if (found != 0) {
        unsigned int k = (int)(iosGetRandom() * found);
        int point;
        int line;
        int area;

        if (k >= found)
            k = found - 1;
        point = points[k];
        area = areas[k];
        line = lines[k];
        lp = getPointDataByAreaIdx(w, point, area);
        if (lp == 0)
            goto out;
        if (addPass(w, &lp->pos, point, area, line) == 0)
            goto out;
        passAt(w, w->count - 1)->last = 1;
    } else if (w->count == 0) {
        func_000F5D30(w);
    }
out:;
}
