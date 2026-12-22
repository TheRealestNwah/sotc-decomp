/* Path passage update: picks the next passage entry, restarting the search (func_000F46B8) when the current one is blocked. The empty asm before `goto redo` keeps the Original's separate jump; the one after func_000F7908 keeps its two calls from merging. */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 q;
    int i10;
    short s14;
    short s16;
    short s18;
    short s1A;
    int i1C;
} Entry;

typedef struct {
    short pad0[2];
    short area;
    short next;
    short line;
    char pad0A[0xE];
} AreaLink;

typedef struct {
    char pad00[0xE];
    unsigned short kind;
} Line;

extern AreaLink B_001A03E8[];
extern int func_000F46B8(char *);
extern int func_000FAD10(char *, char *, void *);
extern int func_000FACE0(char *, char *, void *);
extern int func_000FAC10(char *, char *, void *);
extern int func_000F56B8(char *, int, int, int, int);
extern int func_000FA7E0(char *, int, int);
extern Line *getLineDataByAreaIdx(char *, int, int);
extern int memcmp(const void *, const void *, unsigned int);
extern void func_000F7908(char *, int);
extern void func_000F4F18(char *);
extern void func_000F5230(char *, int);
extern int getPathColiGroupByType(int);
extern int pathDetectCollision2(char *, void *, void *, void *, int);
extern char *GetCharacterClass(int);
extern char *getSCRDataCtrlWork(int);
extern int _getStopCtrlModeBaseMoveWork(char *);
extern Entry *getPassageWork(char *, int);

#define W(type, o) (*(type *)(w + (o)))

static inline Entry *getPassage(char *w, int i)
{
    if (i < 0x14 && (unsigned)i < (unsigned)W(int, 0x380))
        return (Entry *)(w + (i << 5) + 0x100);
    return 0;
}

static inline void setPassage(Entry *e, s128 *q, int area, int line, int idx, int flag)
{
    e->s14 = area;
    e->i1C = line;
    e->s16 = idx;
    e->q = *q;
    e->i10 = 0;
    e->s18 = 0;
    e->s1A = flag;
}

static int func_000F4AC0(char *w, int owner)
{
    s128 pos;
    Entry *e;
    unsigned int n = W(int, 0x380);

    if (n == 0) {
        if (!func_000F46B8(w))
            return 0;
        n = W(int, 0x380);
        if (n == 0)
            return 0;
    }
    if (W(int, 0x39C) != 0) {
        if (n < 2)
            goto end1;
        *getPassage(w, 0) = *getPassage(w, n - 1);
        W(int, 0x380) = 1;
        goto ret1;
    }
    if (W(int, 0x400) == 0) {
        e = (unsigned)W(int, 0x400) < n ? (Entry *)(w + 0x100) : 0;
        if (e == 0)
            return 0;
        if ((e->i10 != 0 && func_000FAD10(w, w, e)) || func_000FACE0(w, w, e))
            goto redo;
        if (W(int, 0x3C50) == 1 && W(int, 0x384) != 0) {
            if (!func_000FAC10(w, w, w + 0x70)) {
                __asm__("");
                goto redo;
            }
        }
        if (W(int, 0x41C) != -1 && e->s14 != -1 && W(int, 0x41C) != e->s14) {
            if (func_000F56B8(w, W(int, 0x41C), W(int, 0x420), e->s14, e->i1C)) {
                AreaLink *tbl = B_001A03E8;
                int found = 0;
                int i = func_000FA7E0(w, e->s14, e->i1C);

                while (i != tbl[i].next) {
                    Line *l = getLineDataByAreaIdx(w, tbl[i].line, tbl[i].area);
                    if (l != 0 && l->kind > 0x80) {
                        if (tbl[i].line != e->s16) {
                            found = 1;
                            break;
                        }
                        if (tbl[i].next == tbl[tbl[i].next].next)
                            break;
                    }
                    i = tbl[i].next;
                }
                if (found) {
                redo:
                    if (!func_000F46B8(w))
                        return 0;
                }
            }
        }
        n = W(int, 0x380);
    }
    if (n == 1) {
        if (memcmp(w + 0x70, w + 0x100, 0xC) == 0) {
            func_000F7908(w, owner);
        ret1:
            __asm__("");
            return 1;
        }
        n = W(int, 0x380);
    }
    if (n == 0)
        goto ret0;
    if (memcmp(w + 0x70, w + (n << 5) + 0xE0, 0xC) != 0)
        func_000F4F18(w);
    func_000F5230(w, W(int, 0x3C50) == 1);
    if (W(int, 0x3C50) == 1) {
    if (W(int, 0x3A0) == 0 && W(unsigned int, 0x380) < 4 && W(unsigned int, 0x380) >= 2) {
        Entry *a = getPassage(w, W(int, 0x3A0));
        Entry *b = getPassage(w, 1);

        if (pathDetectCollision2(w, &pos, a, b, getPathColiGroupByType(1))) {
            if (!func_000FACE0(w, w, &pos)) {
                Entry *d = (Entry *)(w + 0x100);
                setPassage(d, &pos, a->s14, a->i1C, -1, 1);
                W(int, 0x380) = 1;
                W(s128, 0x60) = pos;
                W(s128, 0x70) = pos;
                W(int, 0x80) = a->s14;
                W(int, 0x84) = a->i1C;
                if (W(int, 0xE0) == 0) {
                    char *cls = GetCharacterClass(owner);
                    if (*(int *)(cls + 0x750) != _getStopCtrlModeBaseMoveWork(getSCRDataCtrlWork(owner) + 0x3D10) && W(int, 0x380) != 0)
                        getPassageWork(w, 0)->s18 = 1;
                }
            }
        }
        func_000F5230(w, 0);
    }
    func_000F7908(w, owner);
    }
end1:
    return 1;
ret0:
    return 0;
}
