typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 pos;
    Vec4 dir;
    Vec4 tangent;
} Node;
typedef struct {
    Node node[32];
    float len;
    int idx;
    int cur;
    signed char full;
    signed char fresh[32];
} Trail;

extern int GetSCRCharaAIWorkPtr(int);

static inline void axisZ(Vec4 *out, Vec4 *quat)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%1)\n"
                         : : "r"(quat), "r"(out) : "memory");
}

static inline float distSq(Vec4 *a, Vec4 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Appends a node to a worm's trail, a ring of 32 nodes. A new trail is filled with the first node.
 * The Original computes the distance to the previous node without using it. */
static inline void pushTrail(Trail *t, Vec4 *pos, Vec4 *dir)
{
    int i, idx, prev;

    if (t->full != 0) {
        for (i = 0; i < 32; i++) {
            t->node[i].pos.q = pos->q;
            t->node[i].dir.q = dir->q;
            t->fresh[i] = 1;
        }
        t->full = 0;
    }
    prev = (t->idx + 31) % 32;
    distSq(&t->node[prev].pos, &t->node[t->idx].pos);
    idx = t->idx + 1;
    if (idx == 32)
        idx = 0;
    t->idx = idx;
    t->fresh[idx] = 0;
    (t->node + t->idx)->pos.q = pos->q;
    t->node[t->idx].dir.q = dir->q;
}

/* Restarts a worm's trail from the poses of its 32 IK joints, the last joint first. */
void nico_restartWormGenealogicalNodeFromOtherIK(int *obj)
{
    char *w = (char *)((GetSCRCharaAIWorkPtr(*obj) + 0x41B3) & ~0xF);
    Vec4 dir;
    int i;

    for (i = 0; i < 32; i++) {
        axisZ(&dir, (Vec4 *)(w + (32 - i) * 0x10 + 0xA20));
        pushTrail((Trail *)(w + 0x12A0), (Vec4 *)(w + (32 - i) * 0x50 + 0x10), &dir);
    }
    *(signed char *)(w + 0x1298) = 1;
}
