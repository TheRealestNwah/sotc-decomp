/* Sets up the fallen-leaf effect work: the leaves are scattered either in a circle around the object or on a
 * jittered grid, each with a random angle and two random factors, and the leaf groups behind them are cleared
 * and chained. Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x20];
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int pad34;
    int next;
    int pad3C;
} LeafGroup;

typedef struct {
    int count;
    LeafGroup *list;
} LeafGroups;

#define I(b, o) (*(int *)((char *)(b) + (o)))
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define P(b, o) (*(char **)((char *)(b) + (o)))
#define Q(b, o) (*(s128 *)((char *)(b) + (o)))

extern int *getSpecialEffectObjWork(void *);
extern void func_00052EA8(void *, void *);
extern void AI_GetRandomCircleOfsXZ(void *, float, float);
extern float iosGetRandom(void);
extern void iosGetSinCosf(void *, float);

static inline void zeroVec(void *p)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory");
}

static inline void addTo(void *v, void *add)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(add), "r"(v) : "memory");
}

static inline void initLeaf(char *leaf, int *w)
{
    float angle = iosGetRandom() * 6.2831853f;
    char *motion;

    F(leaf, 0x1C) = angle;
    iosGetSinCosf(leaf + 0x30, angle);
    zeroVec(leaf + 0x50);
    motion = leaf + 0x60;
    zeroVec(motion);
    I(motion, 0x10) = 0;
    I(motion, 0x14) = 0;
    I(motion, 0x18) = 1;
    I(leaf, 0x8) = 0;
    I(leaf, 0xC) = 0;
    I(leaf, 0x14) = 0;
    F(leaf, 0x10) = 1.0f;
    I(leaf, 0x18) = 0;
    Q(leaf, 0x40) = Q(leaf, 0x20);
    F(leaf, 0x4) = iosGetRandom();
    I(leaf, 0x0) = w[0];
    F(leaf, 0x8) = iosGetRandom();
}

static inline void clearGroup(LeafGroup *g)
{
    zeroVec(g);
    g->next = 0;
    g->x20 = 0;
    g->x24 = 0;
    g->x28 = 0;
    g->x30 = 0;
    g->x2C = 0;
}

static inline void linkGroups(LeafGroups *groups, void *list)
{
    LeafGroup *g = list;
    int i;

    groups->list = g;
    for (i = 0; i < groups->count; i++, g++) {
        clearGroup(g);
        if (i < groups->count - 1)
            g->next = (int)(g + 1);
        else
            g->next = 0;
    }
}

void fallenLeafInit(char *obj)
{
    int *w = getSpecialEffectObjWork(obj);
    char *work = (char *)w + 0x10;
    char *leaf;
    char *groups;
    char *param;
    s128 base[1];
    s128 row[1];
    int i;
    int j;

    w[1] = (int)((char *)w + 0x170);
    w[0] = (int)work;
    func_00052EA8(work, obj);
    groups = (char *)w[1] + (I(work, 0xF4) << 7);
    leaf = (char *)w[1];
    w[2] = (int)groups;
    param = P(obj, 0x1C);
    base[0] = Q(obj, 0x20);
    if (I(param, 0x30) != 0) {
        float r0;
        float r1;
        int n;

        i = I(param, 0x3C);
        r1 = F(param, 0x38);
        r0 = F(param, 0x34);
        for (n = 0; n < i; n++) {
            char *pos = leaf + 0x20;

            AI_GetRandomCircleOfsXZ(pos, r0, r1);
            addTo(pos, base);
            initLeaf(leaf, w);
            leaf += 0x80;
        }
    } else {
        ((float *)base)[0] -= F(P(obj, 0x1C), 0x20) * 0.5f;
        ((float *)base)[2] -= F(P(obj, 0x1C), 0x24) * 0.5f;
        for (j = 0; j < I(P(obj, 0x1C), 0x2C); j++) {
            row[0] = base[0];
            for (i = 0; i < I(P(obj, 0x1C), 0x28); i++) {
                Q(leaf, 0x20) = row[0];
                F(leaf, 0x20) += iosGetRandom() * F(P(obj, 0x1C), 0x20);
                F(leaf, 0x28) += iosGetRandom() * F(P(obj, 0x1C), 0x24);
                initLeaf(leaf, w);
                leaf += 0x80;
            }
        }
    }
    linkGroups((LeafGroups *)(work + 0x120), groups);
}
