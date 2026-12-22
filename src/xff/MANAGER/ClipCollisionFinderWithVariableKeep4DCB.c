/* Clips a 4D segment against each collision finder entry, with a keep distance the callback chooses per
   object, and keeps the nearest hit. `live` only marks $v0 as used after the r == 0 test, which gives
   the Original's branch-likely form; it isn't needed
   once func_000A1580 is defined earlier in the same C file. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int f0; int id; } FinderEntry;
typedef struct { Vec4 position; Vec4 auxiliary; FinderEntry geometry; } KeepResult;
typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;
extern int func_0009D8F8(Vec4 *, FinderEntry *, Vec4 *, int);
extern int func_000A0DE8(CollisionPoint *, Vec4 *, Vec4 *, Vec4 *, float, FinderEntry *);
extern int func_000A1580(CollisionPoint *, Vec4 *, Vec4 *, Vec4 *, float, FinderEntry *);
extern int ClipCollisionDB(CollisionPoint *, Vec4 *, Vec4 *, FinderEntry *);

static inline void copy_finder_header(FinderEntry *destination, FinderEntry *source)
{
    destination->f0 = source->f0;
    destination->id = source->id;
}

static inline int keep_hit(CollisionPoint *point, Vec4 *auxiliary, Vec4 *start, Vec4 *cur, float keep, FinderEntry *entry)
{
    Vec4 local;
    Vec4 pos;
    int r;
    int k = 0;
    register int live __asm__("$2");
    func_0009D8F8(&local, entry, start, 1);
    pos.q = cur->q;
    r = func_000A0DE8(point, auxiliary, &local, &pos, keep, entry);
    if (r == 1) {
        k = 1;
        pos.q = point->position.q;
    }
    __asm__("" : "=r"(live));
    if (r == 0) {
        __asm__("" : "+m"(pos) : "r"(live));
        if (func_000A1580(point, auxiliary, &local, &pos, keep, entry))
            k = 1;
    }
    return k;
}

static inline int clip_hit(CollisionPoint *point, Vec4 *start, Vec4 *cur, FinderEntry *entry)
{
    Vec4 local;
    Vec4 pos;
    func_0009D8F8(&local, entry, start, 1);
    pos.q = cur->q;
    return ClipCollisionDB(point, &local, &pos, entry);
}

int ClipCollisionFinderWithVariableKeep4DCB(KeepResult *out, Vec4 *start, Vec4 *finish, int *finder,
                                            float (*getKeep)(int, void *), int (*filter)(FinderEntry *, void *),
                                            void (*onHit)(FinderEntry *, int, void *), void *user)
{
    int result = 0;
    int count;
    out->position.q = finish->q;
    count = finder[0];
    if (finder[1] < count)
        count = finder[1];
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        FinderEntry *entry = (FinderEntry *)finder[3];
        int last = 0;
        float keep = 0.0f;
        while (--count != -1) {
            int id = entry->f0;
            if (id != 0 && (filter == 0 || filter(entry, user))) {
                int r;
                if (last != id) {
                    keep = getKeep(id, user);
                    last = id;
                }
                if (0.0f < keep)
                    r = keep_hit(&point, &auxiliary, start, &out->position, keep, entry);
                else
                    r = clip_hit(&point, start, &out->position, entry);
                if (r != 0) {
                    result = r;
                    out->position.q = point.position.q;
                    out->auxiliary.q = auxiliary.q;
                    copy_finder_header(&out->geometry, entry);
                    if (onHit != 0)
                        onHit(entry, result, user);
                }
            }
            entry++;
        }
    }
    return result;
}
