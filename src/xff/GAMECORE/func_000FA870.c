/* Can the path point be used in this mode, and is it reachable from pos? mode 0 needs flag 1 on the point, mode 1 flag 2 (unless w+0x38C allows any); it must also have a usable line. With check set, the way between pos and the point is tested for collision, from the point when back is set. */
typedef int s128 __attribute__((mode(TI)));

typedef struct { char *data; int points; int lines; char pad0C[0x18]; } PathE;
typedef struct { PathE e[4]; int n; int pad; } PathSet;

typedef struct {
    s128 pos;
    unsigned int lineCount;
    int pad14;
    int flags;
} Point;

typedef struct {
    int pad0[2];
    int flags;
} Line;

extern PathSet B_001A57E8[];
extern Point *getPointData(int, int);
extern Line *getLineData(int, int);
extern unsigned short *getConnectLineArray(int, int);
extern int getPathColiGroupByType(int);
extern int func_000FAEC8(void *);
extern int func_000FACB0(void *, void *, void *, int, int, int (*)());
extern int func_000FADD0();
extern int pathJudgeFunc();

#define W(type, o) (*(type *)(w + (o)))

static inline PathE *getPathDataAddr(char *w, int id)
{
    PathSet *s = &B_001A57E8[W(int, 0x3C50)];
    int i;

    for (i = 0; i < s->n; i++) {
        if (id == *(int *)(s->e[i].data + 0x1C))
            return &s->e[i];
    }
    return 0;
}

static inline Point *getPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = getPathDataAddr(w, area);

    if (e != 0)
        return getPointData(e->points, b);
    return 0;
}

static inline Line *getLineDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = getPathDataAddr(w, area);

    if (e != 0)
        return getLineData(e->lines, b);
    return 0;
}

static inline unsigned short *getConnectLineArrayByAreaIdx(char *w, int b, int area)
{
    PathE *e = getPathDataAddr(w, area);

    if (e != 0)
        return getConnectLineArray(e->points, b);
    return 0;
}

static int func_000FA870(char *w, int point, int area, s128 *pos, int mode, int check, int back, int *tries)
{
    Point *p = getPointDataByAreaIdx(w, point, area);

    if ((mode == 0 && (p->flags & 1) != 0) || (mode == 1 && (W(int, 0x38C) != 0 || (p->flags & 2) != 0))) {
        int found = 0;
        unsigned short *list = getConnectLineArrayByAreaIdx(w, point, area);
        int mask = 1;
        unsigned int i;

        if (mode != 0)
            mask = mode == 1 ? 2 : 0;

        for (i = 0; i < p->lineCount; i++) {
            Line *line = getLineDataByAreaIdx(w, list[i], area);

            if ((line->flags & 4) != 0)
                continue;
            if ((mask & line->flags) != 0 || (mode == 1 && W(int, 0x38C) != 0)) {
                found = 1;
                break;
            }
        }
        if (found != 0) {
            if (check != 0) {
                char geom[0x50] __attribute__((aligned(16)));
                s128 from;
                s128 to;
                int (*judge)() = pathJudgeFunc;
                int group;

                if (tries != 0)
                    (*tries)++;
                if (back == 0) {
                    from = *pos;
                    to = p->pos;
                } else {
                    from = p->pos;
                    to = *pos;
                }
                if (back != 0 && W(int, 0x3C50) == 1)
                    judge = func_000FADD0;
                group = getPathColiGroupByType(W(int, 0x3C50));
                if (func_000FACB0(geom, &from, &to, group, func_000FAEC8(w), judge) != 0)
                    return 0;
            }
            return 1;
        }
    }
    return 0;
}
