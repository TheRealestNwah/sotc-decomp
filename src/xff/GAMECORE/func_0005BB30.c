/* Parked: 5 diffs, same size (153 words) (34, then 6 before), needs -fno-strict-aliasing. Plane and state share one local struct {plane, state} at sp+0x10/sp+0x20. Float params f2..f4 come after the stack ints in the signature (same registers, different pseudo order) and an empty do-while after the savedF load puts f12..f16 in f21..f25 in order. Remaining: the prologue schedules the stack-arg loads (fp, s7) before the ctx/zero stores into the state, where the Original stores first. */
#ifdef NONMATCHING

typedef long long s64;
typedef struct State State;
extern char *GetGeometryPointerSurfacePlane(void *);
extern s64 nico_GetGeometryPointerAttr(void *);
extern int func_0005ABD8(void *, void *, void *, int, int, State *, void *, void *, float, float, float, float,
                         float, int, int);

typedef struct {
    char pad0[8];
    float f8;
} Slot;

typedef struct {
    char pad0[0x1C0];
    s64 d1C0;
} Owner;

typedef int Quad __attribute__((mode(TI)));

struct State {
    int zero;
    void *ctx;
    s64 saved;
};

typedef struct {
    char pad[0x40];
    Quad q;
} Geo;

int func_0005BB30(void *ctx, Geo *g1, Quad *quad, Geo *g3, int hasA, int hasB, int hasC, Slot *slot, float f0, float f1, Owner *owner, int s7, int fp, float f2, float f3, float f4)
{
    int found = 0;
    Slot **sp;
    struct { Quad plane; State st; } L;
    float savedF;

    L.st.ctx = ctx;
    L.st.zero = 0;
    sp = &slot; /* reading slot through its address (permuter find) moves one prologue diff */
    savedF = (*sp)->f8;
    do {
    } while (0);
    L.st.saved = owner->d1C0;
    if (hasB != 0) {
        L.plane = *quad;
        found = func_0005ABD8(L.st.ctx, (char *)quad + 0x10, &L.plane, 0, hasB == 1, &L.st, slot, owner, f0, f1, f2, f3, f4,
                              s7, fp);
    } else if (hasA != 0) {
        int e = hasA == 1;
        L.plane = g1->q;
        found = func_0005ABD8(L.st.ctx, GetGeometryPointerSurfacePlane(g1), &L.plane, 0, e, &L.st, slot, owner, f0, f1,
                              f2, f3, f4, s7, fp);
    }
    if (L.st.zero != 0)
        return 1;
    if (hasC != 0) {
        s64 mask = (s64)0xF800 << 20;
        s64 c1 = (s64)0xC000 << 18;
        if ((nico_GetGeometryPointerAttr(g3) & mask) == c1 ||
            (nico_GetGeometryPointerAttr(g3) & mask) == ((s64)0xA000 << 19)) {
            s64 old = owner->d1C0;
            float oldF = slot->f8;
            int same = ((nico_GetGeometryPointerAttr(g3) & mask) ^ c1) == 0;
            owner->d1C0 = L.st.saved;
            slot->f8 = savedF;
            L.plane = g3->q;
            if (func_0005ABD8(L.st.ctx, GetGeometryPointerSurfacePlane(g3), &L.plane, 1, same, &L.st, slot, owner, f0, f1, f2,
                              f3, f4, s7, fp) != 0)
                return 2;
            owner->d1C0 = old;
            slot->f8 = oldF;
        }
    }
    return found != 0;
}

#endif
