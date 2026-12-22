typedef struct {
    float m[4][4];
} __attribute__((aligned(16))) Matrix;

/* A bounding box tree node; children are indices into the same array, or -1. */
typedef struct {
    float min[4];
    float max[4];
    int left;
    int right;
    char pad28[0x4];
    int clip; /* 0 partly inside, 1 outside, 2 inside */
} ClipNode;

typedef struct {
    char pad0[0x18];
    union {
        unsigned long d;
        unsigned int w[2]; /* flags, texture count */
    } flags;
    char pad20[0xC];
    int texture0;
    char pad30[0xC];
    int texture1;
    char pad40[0xE0];
} Surface;

typedef struct {
    char pad0[0x10];
    void *obj;
    char pad14[0xC];
} Texture;

typedef struct {
    int valid;
    int lod;
    int surface;
    int node;
    char pad10[0xC];
    char *dl;
} Element;

typedef struct {
    int unk0;
    char *packets;
} SurfacePackets;

typedef struct {
    char pad0[0xC];
    int unkC;
    char pad10[0x4];
    SurfacePackets *packets;
    int flags;
    unsigned int lods;
    char pad20[0x10];
    ClipNode *nodes[4];
    Texture *textures;
    char pad44[0xC];
    Surface *surfaces;
    int noClip;
    char pad58[0x8];
    Element *elements;
} ModelData;

typedef struct {
    char pad0[0xD0];
    float specularity;
    char padD4[0x8];
    float alpha;
} DispPacket;

typedef struct {
    struct {
        char pad0[0x20];
        ModelData *data;
    } *model;
    char pad4[0x8];
    DispPacket *packet;
    char pad10[0x234];
    float fade;
    float fade2;
    float specularity;
    struct {
        long pad : 40;
        long lod : 3;
    } b250;
    unsigned int layers;
    char pad25C[0x4];
    unsigned long flags;
} DispModel;

extern Surface **D_001360B8;
extern char *iosgluGetCameraContext(void);
extern int modelGetDlLayer(ModelData *, Surface *, int);
extern int getNowBossEffect(void);
extern void setBossEffectTexture(void);
extern void setShadowEffect(void);
extern int *getFogUnderWater(void);
extern void texTransRequestMulti(void *, void *, int);
extern void texTransRequest(void *, int, int);
extern void iosDlLockObj(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosDlChainTailCurrent(void *);
extern void transMicroCode(int);
extern volatile int gsRegBegin(void);
extern void gsReg(int, unsigned long);
extern void gsRegEnd(void);

#define BIT(f, n) ((int)((f) >> (n)) & 1)

/* Classifies a bounding box node and its children; returns 1 when the root is outside. */
static inline int func_0001E778(ClipNode *tree, ClipNode *node, int clip, int depth)
{
    if (clip == 0) {
        int all;
        int any;
        int v;

        __asm__ __volatile__("lqc2 vf1, 0x0(%2)
                             "
                             "lqc2 vf2, 0x0(%3)
                             "
                             "addiu %0, $0, 0x3F
                             "
                             "addiu %1, $0, 0
                             "
                             "vmove.xyz vf10, vf1
                             "
                             "vmove.x vf11, vf1
                             "
                             "vmove.yz vf11, vf2
                             "
                             "vmove.y vf15, vf2
                             "
                             "vmove.x vf16, vf2
                             "
                             "vmulax.xyzw ACC, vf4, vf10x
                             "
                             "vmadday.xyzw ACC, vf5, vf10y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf10z
                             "
                             "vmaddw.xyzw vf20, vf7, vf0w
                             "
                             "vmove.y vf12, vf1
                             "
                             "vmove.xz vf12, vf2
                             "
                             "vmove.z vf13, vf1
                             "
                             ".word 0x4BD4A1FF
                             "
                             "vmulax.xyzw ACC, vf4, vf11x
                             "
                             "vmadday.xyzw ACC, vf5, vf11y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf11z
                             "
                             "vmaddw.xyzw vf21, vf7, vf0w
                             "
                             "vmove.xy vf13, vf2
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD5A9FF
                             "
                             "vmulax.xyzw ACC, vf4, vf12x
                             "
                             "vmadday.xyzw ACC, vf5, vf12y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf12z
                             "
                             "vmaddw.xyzw vf20, vf7, vf0w
                             "
                             "vmove.xy vf14, vf1
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD4A1FF
                             "
                             "vmulax.xyzw ACC, vf4, vf13x
                             "
                             "vmadday.xyzw ACC, vf5, vf13y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf13z
                             "
                             "vmaddw.xyzw vf21, vf7, vf0w
                             "
                             "vmove.z vf14, vf2
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD5A9FF
                             "
                             "vmulax.xyzw ACC, vf4, vf14x
                             "
                             "vmadday.xyzw ACC, vf5, vf14y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf14z
                             "
                             "vmaddw.xyzw vf20, vf7, vf0w
                             "
                             "vmove.xz vf15, vf1
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD4A1FF
                             "
                             "vmulax.xyzw ACC, vf4, vf15x
                             "
                             "vmadday.xyzw ACC, vf5, vf15y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf15z
                             "
                             "vmaddw.xyzw vf21, vf7, vf0w
                             "
                             "vmove.yz vf16, vf1
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD5A9FF
                             "
                             "vmulax.xyzw ACC, vf4, vf16x
                             "
                             "vmadday.xyzw ACC, vf5, vf16y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf16z
                             "
                             "vmaddw.xyzw vf20, vf7, vf0w
                             "
                             "vmove.xyz vf17, vf2
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD4A1FF
                             "
                             "vmulax.xyzw ACC, vf4, vf17x
                             "
                             "vmadday.xyzw ACC, vf5, vf17y
                             "
                             "vmaddaz.xyzw ACC, vf6, vf17z
                             "
                             "vmaddw.xyzw vf21, vf7, vf0w
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             ".word 0x4BD5A9FF
                             "
                             "vnop
                             "
                             "vnop
                             "
                             "vnop
                             "
                             "vnop
                             "
                             "vnop
                             "
                             "cfc2.ni $3, $vi18
                             "
                             "and %0, %0, $3
                             "
                             "or %1, %1, $3
                             "
                             : "=&r"(all), "=&r"(any)
                             : "r"(node), "r"(node->max)
                             : "$3", "memory");
        v = any;
        if (all != 0) {
            node->clip = 1;
        } else if (v == 0) {
            node->clip = 2;
        } else {
            node->clip = 0;
        }
    } else {
        node->clip = clip;
    }
    if (depth == 0) {
        if (node->clip == 1)
            return 1;
    }
    if (node->left != -1)
        func_0001E778(tree, &tree[node->left], node->clip, depth + 1);
    if (node->right != -1)
        func_0001E778(tree, &tree[node->right], node->clip, depth + 1);
    return 0;
}

static inline void mulMatrix(Matrix *d, void *m, Matrix *src)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "lqc2 vf24, 0x0(%1)\n"
                         "lqc2 vf25, 0x10(%1)\n"
                         "lqc2 vf26, 0x20(%1)\n"
                         "lqc2 vf27, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%2)\n"
                         "sqc2 vf25, 0x10(%2)\n"
                         "sqc2 vf26, 0x20(%2)\n"
                         "sqc2 vf27, 0x30(%2)\n"
                         ".set reorder\n"
                         :
                         : "r"(m), "r"(src), "r"(d)
                         : "memory");
}

static inline void loadClipMatrix(Matrix *mvp)
{
    __asm__ __volatile__("di\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x10(%0)\n"
                         "lqc2 vf6, 0x20(%0)\n"
                         "lqc2 vf7, 0x30(%0)\n"
                         :
                         : "r"(mvp));
}

/* Tests the bounding boxes of a level of detail against the view volume. */
static inline int isOutside(ModelData *m, int lod, char *camera, Matrix *world)
{
    Matrix mvp;

    mulMatrix(&mvp, camera + 0x5A0, world);
    if (m->nodes[lod] != 0) {
        loadClipMatrix(&mvp);
        if (func_0001E778(m->nodes[lod], m->nodes[lod], 0, 0)) {
            __asm__ __volatile__("ei");
            return 1;
        }
        __asm__ __volatile__("ei");
        return 0;
    }
    return 1;
}

/* Sends the model's packet to every layer in its mask, behind the layer's microprogram set. */
static inline void sendPacket(DispModel *d, int program)
{
    DispPacket *packet = d->packet;
    unsigned int i;

    for (i = 0; i < 32; i++) {
        if ((d->layers >> i) & 1) {
            iosDlPushLayer(i);
            if (i == 14 || i == 15) {
                transMicroCode(1);
            } else if (i == 9) {
                transMicroCode(2);
            } else {
                transMicroCode(program);
            }
            iosDlChainTailCurrent(packet);
            iosDlPopLayer();
        }
    }
}

/* Draws one element: its surface's texture and packet, then the extra passes some surfaces have. */
static inline void drawElement(DispModel *d, ModelData *m, Element *e, Surface *s)
{
    register Surface *surface __asm__("$5");
    int alpha = d->fade > 0.0f;
    SurfacePackets *packets = m->packets;
    int layer = modelGetDlLayer(m, (surface = s), alpha);
    int skip = 0;
    unsigned long f;
    unsigned long g;

    iosDlPushLayer(layer);
    f = s->flags.d;
    /* Keeps gcse from reusing this read of the flags for the test of bit 26, as in the Original. */
    __asm__("" : : : "memory");
    if (BIT(f, 17)) {
        if (!(getNowBossEffect() & 1)) {
            skip = 1;
            goto pop;
        }
        setBossEffectTexture();
        goto chain;
    }
    if (BIT(f, 24)) {
        setShadowEffect();
        if (!(getNowBossEffect() & 2)) {
            skip = 1;
            goto pop;
        }
    }
    if (BIT(s->flags.d, 26)) {
        if (*getFogUnderWater() != 0) {
            skip = 1;
            goto pop;
        }
    }
    if (s != D_001360B8[layer]) {
        if (BIT(s->flags.d, 5) || s->flags.w[1] == 2) {
            texTransRequestMulti(m->textures[s->texture0].obj, m->textures[s->texture1].obj, 0);
        } else if (s->flags.w[1] == 1) {
            texTransRequest(m->textures[s->texture0].obj, 0, 0);
        }
        D_001360B8[layer] = s;
    }
chain:
    iosDlChainTailCurrent(e->dl);
pop:
    iosDlPopLayer();
    if (skip)
        return;
    g = s->flags.d;
    if (BIT(g, 25)) {
        iosDlPushLayer(14);
        iosDlChainTailCurrent(packets->packets + e->surface * 64 + 0x20);
        gsRegBegin();
        gsReg(0x42, 0x8000000064);
        gsReg(0x43, 0x8000000064);
        gsRegEnd();
        iosDlChainTailCurrent(e->dl + 0x10);
        iosDlPopLayer();
    } else if ((g & 0x2200) == 0x2200) {
        iosDlPushLayer(9);
        iosDlChainTailCurrent(packets->packets + e->surface * 64 + 0x20);
        iosDlChainTailCurrent(e->dl + 0x10);
        iosDlPopLayer();
        iosDlPushLayer(15);
        iosDlChainTailCurrent(packets->packets + e->surface * 64 + 0x20);
        iosDlChainTailCurrent(e->dl + 0x10);
        iosDlPopLayer();
    }
}

void modelDisp(DispModel *d, Matrix *world)
{
    ModelData *m = d->model->data;
    int lod = d->b250.lod;
    int clip = 0;
    char *camera = iosgluGetCameraContext();
    Element *e;

    if (!(m->flags & 1)) {
        clip = m->noClip != 1;
    }
    if (lod >= m->lods) {
        if (m->flags & 1) {
            lod = m->lods - 1;
        }
    }
    if (clip) {
        if (isOutside(m, lod, camera, world))
            return;
    }
    if (d->flags & 4) {
        sendPacket(d, 4);
    } else if (m->flags & 1) {
        float alpha = 1.0f - d->fade;

        if (m->unkC != 0) {
            alpha *= 1.0f - d->fade2;
        }
        if (d->packet->specularity != d->specularity) {
            d->packet->specularity = d->specularity;
        }
        if (alpha < 1.0f) {
            d->packet->alpha = alpha;
            sendPacket(d, 6);
        } else {
            sendPacket(d, 5);
        }
    } else {
        float alpha = 1.0f - d->fade;

        if (m->unkC != 0) {
            alpha *= 1.0f - d->fade2;
        }
        if (alpha < 1.0f) {
            d->packet->alpha = alpha;
            sendPacket(d, 3);
        } else {
            sendPacket(d, 0);
        }
    }
    iosDlLockObj(d->model);
    for (e = m->elements; e->valid != 0; e++) {
        Surface *s;

        if (e->lod != lod)
            continue;
        s = (Surface *)(e->surface * sizeof(Surface) + (int)m->surfaces);
        if (BIT(s->flags.d, 29))
            continue;
        if (clip) {
            if (e->node == -1) {
                /* Shows the delay slot pass that $2 is free here, so the branch above stays plain.
                 */
                __asm__("" : : : "$2");
                drawElement(d, m, e, s);
            } else {
                int c = m->nodes[e->lod][e->node].clip;

                if (c == 0 || c == 2) {
                    drawElement(d, m, e, s);
                }
            }
        } else {
            drawElement(d, m, e, s);
        }
    }
}
