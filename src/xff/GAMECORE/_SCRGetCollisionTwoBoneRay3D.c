/* Probes the ray between two node positions of a character (nodeB to nodeA) with ClipCollisionDirectCallBack (cb given), ClipCollisionFinderCallBack (f1 given) or ClipCollisionFinder, and copies the hit geometry into *out. Shaped like _SCRGetCollisionTwoBoneRay: the dead chr parameter doubles as the hit flag, the direct probe is an inline that stores the w components through a union, and cc + 0xE20 is computed once before the f1 test. */
typedef int s128 __attribute__((mode(TI)));

extern char *GetCharacterClass(void *);
extern int GetCharacterClassMotionInterpNodePosition(void *, void *, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern void *ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, void *);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern void CopyGeometryPointer(void *, void *);

typedef struct {
    s128 s;
    s128 e;
    char g[0x50];
} Ray;

static inline int ray(void *out, Ray *R, s128 *a, s128 *b, void *cb, void *f1, void *f2)
{
    int r;

    R->s = *a;
    R->e = *b;
    ((union { s128 q; float f[4]; } *)&R->s)->f[3] = 1.0f;
    ((union { s128 q; float f[4]; } *)&R->e)->f[3] = 1.0f;
    r = ClipCollisionDirectCallBack(R->g, &R->s, &R->e, cb, 0, 0, 0, f1, f2);
    if (r) {
        if (out)
            CopyGeometryPointer(out, R->g);
    }
    return r;
}

int _SCRGetCollisionTwoBoneRay3D(void *out, int nodeB, int nodeA, void *cb, int chr, void *f1, void *f2)
{
    struct {
        s128 curB;
        s128 curA;
        union {
            Ray R;
            char res[0x50];
        } u;
    } L;
    char *cc = GetCharacterClass((void *)chr);

    if (!GetCharacterClassMotionInterpNodePosition(&L.curA, cc, nodeA))
        return 0;
    chr = 0;
    GetCharacterClassMotionInterpNodePosition(&L.curB, cc, nodeB);
    if (cb) {
        if (ray(out, &L.u.R, &L.curB, &L.curA, cb, f1, f2))
            chr = 1;
    } else {
        void *k = cc + 0xE20;

        if (f1) {
            if (ClipCollisionFinderCallBack(L.u.res, &L.curB, &L.curA, k, f1, f2))
                chr = 1;
        } else {
            if (ClipCollisionFinder(L.u.res, &L.curB, &L.curA, k))
                chr = 1;
        }
        if (chr)
            CopyGeometryPointer(out, L.u.res);
    }
    return chr != 0;
}
