/* MANAGER model.c: the model resource. modelInitialize prepares a loaded model,
 * modelInitDispModelClass sets up an instance, modelClipSolid and modelClipSkin pick its level of
 * detail, and modelDisp sends its packets to the draw layers. */
#include "manager/model.h"

#define BIT(f, n) ((int)((f) >> (n)) & 1)

extern char rootPtn[];

extern void *memset(void *, int, unsigned int);
extern void *iosMallocAlign(void *, int, int);
extern void *iosAllocPacketPtrPath1(int);
extern int iosDlGetLayer();
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosDlLockObj(void *);
extern void iosDlChainTail(int, void *);
extern void iosDlChainTailCurrent(void *);
extern ModelCamera *iosgluGetCameraContext(void);
extern void iosUnitMatrix(void *);
extern void iosCopyMatrix(void *, void *);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void transMicroCode(int);
extern void texTransRequest(void *, int, int);
extern void texTransRequestMulti(void *, void *, int);
extern volatile int gsRegBegin(void);
extern void gsReg(int, unsigned long);
extern void gsRegEnd(void);
extern void setLight(void *, void *);
extern float *getSpecularity(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern float getFogFactor0(void);
extern float getFogFactor1(void);
extern float getZFogNear(void);
extern float *getZFogScissorMargin(void);
extern int *getFogUnderWater(void);
extern int getNowBossEffect(void);
extern void setBossEffectTexture(void);
extern void setShadowEffect(void);
extern int clipByMinMaxCube(void *, void *, void *);

int modelGetDlLayer(Model *model, ModelSurface *surface, int alpha);
static float func_0001E9C0(void *out, DispModel *obj, void *sphere, void *matrix, ModelCamera *cam);

static ModelSurface **D_001360B8 = 0;      /* per draw layer: the surface whose texture it has */
static EnvironmentPacket **D_001360BC = 0; /* per draw layer: its environment packet */
static int D_001360C0 = 0;                 /* the number of draw layers */
static int D_001360C4 = 1;                 /* near clipping on */

#define F(n, m) ((int)((long)surface->flags.d >> (n)) & (m))

/* The VU1 microprogram address that draws a surface. */
static int func_0001B340(Model *model, ModelSurface *surface)
{
    register unsigned int t __asm__("$5");
    if (F(12, 1)) {
        t = surface->flags.w[1];
        if (t == 1) {
            return 0x14;
        }
        if (t != 2) {
            goto out;
        }
        return 0x16;
    }
    if (F(5, 1)) {
        if (model->u18.w.flags & 1) {
            int tbl[6] = {0x28, 0x20, 0x22, 0x20, 0x26, 0x28};
            return tbl[surface->index];
        } else {
            int tbl[6] = {0x2A, 0x20, 0x22, 0x20, 0x26, 0x28};
            return tbl[surface->index];
        }
    }
    t = surface->flags.w[1];
    if (t != 0) {
        if (t < 2) {
            if (!(model->u18.w.flags & 1)) {
                if (!F(4, 1)) {
                    return F(17, 1) ? 0x1C : 0x10;
                }
                return 0x14;
            }
            if (F(4, 1)) {
                if (F(28, 1)) {
                    return 0x1E;
                }
                if (F(17, 1)) {
                    return 0x1A;
                }
                if (F(20, 7)) {
                    return 0x14;
                }
                return F(27, 1) ? 0x1C : 0x10;
            }
            return 0x10;
        }
        if (t == 2) {
            if (!(model->u18.w.flags & 1)) {
                return !F(4, 1) ? 0x12 : 0x16;
            }
            if (F(4, 1) && !F(28, 1)) {
                return F(20, 7) ? 0x16 : 0x12;
            }
            return 0x10;
        }
    } else {
        if (!(model->u18.w.flags & 1)) {
            return !F(4, 1) ? 0x18 : 0x1A;
        }
        if (F(4, 1)) {
            return 0x18;
        }
    }
out:
    return 0x10;
}

#undef F

void modelCreatePacketTransPacket(void *heap, Model *model)
{
    ModelPacketSet *packetSet;
    ModelElement *d;
    unsigned int i;

    packetSet = iosMallocAlign(heap, sizeof(ModelPacketSet), 16);
    model->packetSet = packetSet;
    packetSet->surfaces = iosMallocAlign(heap, model->surfaceCount * sizeof(SurfacePacket), 16);
    for (i = 0; i < model->surfaceCount; i++) {
        ModelSurface *surface = &model->surfaces[i];
        SurfacePacket *p = &packetSet->surfaces[i];
        unsigned long f;

        p->w8 = 0;
        p->wC = 0;
        p->tag0.d = ((unsigned long)(int)surface->packet << 32) | 0x50000000;
        p->end0.d = 0x60000000;
        p->w18 = 0;
        p->w1C = 0;
        f = surface->flags.d;
        if (((int)(f >> 25) & 1) || (f & 0x2200) == 0x2200) {
            p->tag1.d = ((unsigned long)(int)surface->packet2 << 32) | 0x50000000;
            p->w28 = 0;
            p->w2C = 0;
            p->end1.d = 0x60000000;
            p->w38 = 0;
            p->w3C = 0;
        }
        surface->alpha = surface->alpha * 255 / 128;
    }
    packetSet->elements = iosMallocAlign(heap, model->elementCount * sizeof(ElementPacket), 16);
    d = model->elements;
    for (i = 0; i < model->elementCount; i++) {
        ModelSurface *surface = &model->surfaces[d->surface];
        ElementPacket *draw = &packetSet->elements[i];

        draw->w8 = 0;
        draw->wC = 0;
        draw->tag.d = ((unsigned long)(int)surface->packet << 32) | 0x50000000;
        draw->dma.d = (unsigned int)((d->addr >> 4) | 0x30000000) | ((unsigned long)d->size << 32);
        draw->direct.w[0] = func_0001B340(model, surface) | 0x14000000;
        draw->direct.w[1] = 0;
        draw->end.d = 0x60000000;
        draw->w28 = 0;
        draw->w2C = 0;
        d->packet = draw;
        d++;
    }
}

/* The draw layer a surface goes to; `alpha` when the whole model is translucent. */
int modelGetDlLayer(Model *model, ModelSurface *surface, int alpha)
{
    int mode = model->work != 0 ? model->work->layerMode : 0;
    unsigned long f = surface->flags.d;

    if (f & 0x01020000) {
        return 8;
    }
    if (BIT(f, 23)) {
        return 10;
    }
    if (BIT(f, 25)) {
        return 16;
    }
    if (BIT(f, 9)) {
        return 17;
    }
    if (BIT(f, 10)) {
        if (BIT(f, 8) || alpha) {
            return 13;
        }
        return 12;
    }
    if (BIT(f, 14)) {
        return 1;
    }
    if (BIT(f, 15)) {
        return 18;
    }
    if (BIT(f, 8) || alpha) {
        return mode == 1 ? 6 : 3;
    }
    return mode == 1 ? 5 : 2;
}

/* A surface's flags under a mask. */
static inline unsigned long surfaceFlags(ModelSurface *s, unsigned long mask)
{
    return s->flags.d & mask;
}

void modelInitDispModelClass(int unused, DispModel *d, ModelObj *obj, Model *m, int c)
{
    DispPacket *b0, *b1;
    float s, one;
    unsigned int i;
    int i1;
    int j;
    int k8, kC, kg;
    unsigned long kt;

    int *p = (int *)m->packetSet;
    d->obj = obj;
    m->u18.b.links++;
    if (p) {
        d->unk4 = p[0];
        d->unk8 = p[1];
    } else {
        d->unk4 = 0;
        d->unk8 = 0;
    }
    kt = 0x2000000F;
    k8 = 0x1000101;
    kC = 0x6C0E03D8;
    b0 = &d->packets[0];
    d->packet = b0;
    b0->tag = ((unsigned long)d->packets[0].blocks << 32) | kt;
    b0->w8 = k8;
    b0->wC = kC;
    setLight(b0->light2, b0->light);
    iosUnitMatrix(b0->mtx);
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->packets[0].params));
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->packets[0].v1));
    kg = 0x14000008;
    one = 1.0f;
    s = *getSpecularity();
    b0->params[2] = s;
    b0->params[1] = s;
    b0->params[3] = one;
    b0->wF0 = kg;
    b0->wF4 = 0;
    b0->wF8 = 0;
    b0->wFC = 0;
    b1 = &d->packets[1];
    b1->tag = ((unsigned long)d->packets[1].blocks << 32) | kt;
    b1->w8 = k8;
    b1->wC = kC;
    setLight(b1->light2, b1->light);
    iosUnitMatrix(b1->mtx);
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->packets[1].params));
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->packets[1].v1));
    s = *getSpecularity();
    b1->params[2] = s;
    b1->params[1] = s;
    b1->params[3] = one;
    b1->wF0 = kg;
    b1->wF4 = 0;
    b1->wF8 = 0;
    b1->wFC = 0;
    d->flags.b.f1 = 0;
    d->flags.b.f2 = 0;
    d->flags.b.f3 = 0;
    for (i1 = 0; i1 < m->surfaceCount; i1++) {
        ModelSurface *e = &m->surfaces[i1];
        d->flags.b.f1 = d->flags.b.f1 | e->flags.b.b4;
        d->flags.b.f2 = d->flags.b.f2 | e->flags.b.b12;
    }
    d->layers = 0;
    for (i = 0; i < m->surfaceCount; i++) {
        ModelSurface *e = &m->surfaces[i];
        for (j = 0; j < 2; j++)
            d->layers |= 1 << modelGetDlLayer(m, e, j);
        if ((int)(e->flags.d >> 25) & 1)
            d->layers |= 0x4000;
        else if (surfaceFlags(e, 0x2200) == 0x2200)
            d->layers |= 0x8200;
    }
    d->u250.s.unk254 = c;
    d->flags.b.f4 = 0;
    d->flags.b.f5 = 0;
    d->flags.b.f6 = 0;
    d->flags.b.f7 = 0;
    d->flags.b.f8 = 0;
    d->flags.b.f9 = 0;
    d->flags.b.f10 = 0;
    d->u250.s.lod = 2;
    d->u250.s.scale = 1.0f;
    d->fade = 0;
    d->fade2 = 0;
    d->specularity = 0;
    for (i1 = 0; i1 < 3; i1++)
        d->dist[i1] = 0;
    d->unk270.q = m->sphere.q;
}

int modelReInitialize(void *heap, Model *model)
{
    ModelPacketSet *packetSet = model->packetSet;
    ElementPacket *draw = packetSet->elements;
    ModelElement *d;
    unsigned int i;

    for (i = 0; i < model->surfaceCount; i++) {
        ModelSurface *surface = &model->surfaces[i];
        SurfacePacket *p = &packetSet->surfaces[i];
        unsigned long f;

        p->tag0.d = ((unsigned long)(int)surface->packet << 32) | 0x50000000;
        f = surface->flags.d;
        if (((int)(f >> 25) & 1) || (f & 0x2200) == 0x2200) {
            p->tag1.d = ((unsigned long)(int)surface->packet2 << 32) | 0x50000000;
        }
    }
    d = model->elements;
    for (i = 0; i < model->elementCount; i++) {
        ModelSurface *surface = &model->surfaces[d->surface];

        draw->tag.d = ((unsigned long)(int)surface->packet << 32) | 0x50000000;
        draw->dma.d = (unsigned int)((d->addr >> 4) | 0x30000000) | ((unsigned long)d->size << 32);
        draw->direct.w[0] = func_0001B340(model, surface) | 0x14000000;
        d->packet = draw;
        d++;
        draw++;
    }
    for (i = 0; i < model->textureCount; i++) {
        model->textures[i].u.obj = model->textures[i].u.ref->data->packet;
    }
    return 1;
}

/* Classifies a bounding box node and its children; returns 1 when the root is outside. */
static inline int func_0001E778(ClipNode *tree, ClipNode *node, int clip, int depth)
{
    if (clip == 0) {
        int all;
        int any;
        int v;

        __asm__ __volatile__("lqc2 vf1, 0x0(%2)\n"
                             "lqc2 vf2, 0x0(%3)\n"
                             "addiu %0, $0, 0x3F\n"
                             "addiu %1, $0, 0\n"
                             "vmove.xyz vf10, vf1\n"
                             "vmove.x vf11, vf1\n"
                             "vmove.yz vf11, vf2\n"
                             "vmove.y vf15, vf2\n"
                             "vmove.x vf16, vf2\n"
                             "vmulax.xyzw ACC, vf4, vf10x\n"
                             "vmadday.xyzw ACC, vf5, vf10y\n"
                             "vmaddaz.xyzw ACC, vf6, vf10z\n"
                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                             "vmove.y vf12, vf1\n"
                             "vmove.xz vf12, vf2\n"
                             "vmove.z vf13, vf1\n"
                             ".word 0x4BD4A1FF\n"
                             "vmulax.xyzw ACC, vf4, vf11x\n"
                             "vmadday.xyzw ACC, vf5, vf11y\n"
                             "vmaddaz.xyzw ACC, vf6, vf11z\n"
                             "vmaddw.xyzw vf21, vf7, vf0w\n"
                             "vmove.xy vf13, vf2\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD5A9FF\n"
                             "vmulax.xyzw ACC, vf4, vf12x\n"
                             "vmadday.xyzw ACC, vf5, vf12y\n"
                             "vmaddaz.xyzw ACC, vf6, vf12z\n"
                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                             "vmove.xy vf14, vf1\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD4A1FF\n"
                             "vmulax.xyzw ACC, vf4, vf13x\n"
                             "vmadday.xyzw ACC, vf5, vf13y\n"
                             "vmaddaz.xyzw ACC, vf6, vf13z\n"
                             "vmaddw.xyzw vf21, vf7, vf0w\n"
                             "vmove.z vf14, vf2\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD5A9FF\n"
                             "vmulax.xyzw ACC, vf4, vf14x\n"
                             "vmadday.xyzw ACC, vf5, vf14y\n"
                             "vmaddaz.xyzw ACC, vf6, vf14z\n"
                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                             "vmove.xz vf15, vf1\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD4A1FF\n"
                             "vmulax.xyzw ACC, vf4, vf15x\n"
                             "vmadday.xyzw ACC, vf5, vf15y\n"
                             "vmaddaz.xyzw ACC, vf6, vf15z\n"
                             "vmaddw.xyzw vf21, vf7, vf0w\n"
                             "vmove.yz vf16, vf1\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD5A9FF\n"
                             "vmulax.xyzw ACC, vf4, vf16x\n"
                             "vmadday.xyzw ACC, vf5, vf16y\n"
                             "vmaddaz.xyzw ACC, vf6, vf16z\n"
                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                             "vmove.xyz vf17, vf2\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD4A1FF\n"
                             "vmulax.xyzw ACC, vf4, vf17x\n"
                             "vmadday.xyzw ACC, vf5, vf17y\n"
                             "vmaddaz.xyzw ACC, vf6, vf17z\n"
                             "vmaddw.xyzw vf21, vf7, vf0w\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
                             ".word 0x4BD5A9FF\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "cfc2.ni $3, $vi18\n"
                             "and %0, %0, $3\n"
                             "or %1, %1, $3\n"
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
static inline int isOutside(Model *m, int lod, ModelCamera *camera, Matrix *world)
{
    Matrix mvp;

    mulMatrix(&mvp, camera->m5A0, world);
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
static inline void drawElement(DispModel *d, Model *m, ModelElement *e, ModelSurface *s)
{
    register ModelSurface *surface __asm__("$5");
    int alpha = d->fade > 0.0f;
    ModelPacketSet *packets = m->packetSet;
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
            texTransRequestMulti(m->textures[s->texture].u.obj, m->textures[s->texture2].u.obj, 0);
        } else if (s->flags.w[1] == 1) {
            texTransRequest(m->textures[s->texture].u.obj, 0, 0);
        }
        D_001360B8[layer] = s;
    }
chain:
    iosDlChainTailCurrent(e->packet);
pop:
    iosDlPopLayer();
    if (skip)
        return;
    g = s->flags.d;
    if (BIT(g, 25)) {
        iosDlPushLayer(14);
        iosDlChainTailCurrent(&packets->surfaces[e->surface].tag1);
        gsRegBegin();
        gsReg(0x42, 0x8000000064);
        gsReg(0x43, 0x8000000064);
        gsRegEnd();
        iosDlChainTailCurrent(&e->packet->dma);
        iosDlPopLayer();
    } else if ((g & 0x2200) == 0x2200) {
        iosDlPushLayer(9);
        iosDlChainTailCurrent(&packets->surfaces[e->surface].tag1);
        iosDlChainTailCurrent(&e->packet->dma);
        iosDlPopLayer();
        iosDlPushLayer(15);
        iosDlChainTailCurrent(&packets->surfaces[e->surface].tag1);
        iosDlChainTailCurrent(&e->packet->dma);
        iosDlPopLayer();
    }
}

void modelDisp(DispModel *d, Matrix *world)
{
    Model *m = d->obj->model;
    int lod = d->u250.b.lod;
    int clip = 0;
    ModelCamera *camera = iosgluGetCameraContext();
    ModelElement *e;

    if (!(m->u18.w.flags & 1)) {
        clip = m->surfaceCount != 1;
    }
    if (lod >= m->u18.w.lods) {
        if (m->u18.w.flags & 1) {
            lod = m->u18.w.lods - 1;
        }
    }
    if (clip) {
        if (isOutside(m, lod, camera, world))
            return;
    }
    if (d->flags.d & 4) {
        sendPacket(d, 4);
    } else if (m->u18.w.flags & 1) {
        float alpha = 1.0f - d->fade;

        if (m->fadeTable != 0) {
            alpha *= 1.0f - d->fade2;
        }
        if (d->packet->params[0] != d->specularity) {
            d->packet->params[0] = d->specularity;
        }
        if (alpha < 1.0f) {
            d->packet->params[3] = alpha;
            sendPacket(d, 6);
        } else {
            sendPacket(d, 5);
        }
    } else {
        float alpha = 1.0f - d->fade;

        if (m->fadeTable != 0) {
            alpha *= 1.0f - d->fade2;
        }
        if (alpha < 1.0f) {
            d->packet->params[3] = alpha;
            sendPacket(d, 3);
        } else {
            sendPacket(d, 0);
        }
    }
    iosDlLockObj(d->obj);
    for (e = m->elements; e->addr != 0; e++) {
        ModelSurface *s;

        if (e->lod != lod)
            continue;
        s = (ModelSurface *)(e->surface * sizeof(ModelSurface) + (int)m->surfaces);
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

static inline void applyMatrix(Vec4 *o, float *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(o), "r"(m), "r"(v)
                         : "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline float length(Vec4 *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a)
                         : "$2");
    return r;
}

static inline float dist(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline float dot3(Vec4 *a, float *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

/* The level of detail, or -3 when the model has faded out completely. Also sets the fade. */
static float func_0001CCF8(Model *vis, DispModel *obj, void *mtx, float lod)
{
    float m[16];
    Vec4 pos;
    Vec4 dir;
    float *t;
    float d;
    float r;
    float lodf;

    t = vis->fadeTable;
    d = -1.0f;
    iosCopyMatrix(m, mtx);
    switch ((int)((vis->u18.l << 29) >> 32) & 7) {
    case 0:
        return lod;
    case 1:
        d = obj->dist[1];
        break;
    case 2:
        pos.q = vis->sphere.q;
        pos.f[3] = 1.0f;
        applyMatrix(&pos, m, &pos);
        subXYZ(&pos, &pos, iosgluGetCameraContext()->pos.f);
        pos.f[1] = 0.0f;
        d = length(&pos);
        break;
    case 3:
        pos.q = vis->sphere.q;
        pos.f[3] = 1.0f;
        applyMatrix(&pos, m, &pos);
        d = dist(&pos, iosgluGetCameraContext()->pos.f);
        break;
    case 4:
        pos.q = vis->sphere.q;
        pos.f[3] = 1.0f;
        applyMatrix(&pos, m, &pos);
        if (pos.f[0] - iosgluGetCameraContext()->pos.f[0] < 0.0f)
            d = -(pos.f[0] - iosgluGetCameraContext()->pos.f[0]);
        else
            d = pos.f[0] - iosgluGetCameraContext()->pos.f[0];
        break;
    case 5:
        pos.q = vis->sphere.q;
        pos.f[3] = 1.0f;
        applyMatrix(&pos, m, &pos);
        if (pos.f[1] - iosgluGetCameraContext()->pos.f[1] < 0.0f)
            d = -(pos.f[1] - iosgluGetCameraContext()->pos.f[1]);
        else
            d = pos.f[1] - iosgluGetCameraContext()->pos.f[1];
        break;
    case 6:
        pos.q = vis->sphere.q;
        pos.f[3] = 1.0f;
        applyMatrix(&pos, m, &pos);
        if (pos.f[2] - iosgluGetCameraContext()->pos.f[2] < 0.0f)
            d = -(pos.f[2] - iosgluGetCameraContext()->pos.f[2]);
        else
            d = pos.f[2] - iosgluGetCameraContext()->pos.f[2];
        break;
    }
    /* Keeps gcc from stealing the next dsll into a beql likely slot on the
       switch range check; the Original fills the slot from the jump table. */
    __asm__ __volatile__("");
    if ((int)((vis->u18.l << 26) >> 32) & 1) {
        memset(&dir, 0, 16);
        dir.f[2] = -1.0f;
        iosApplyRotMatrix(&dir, mtx, &dir);
        if (dot3(&dir, iosgluGetCameraContext()->dir.f) < 0.0f)
            return -3.0f;
    }
    if (d < t[0])
        r = t[1];
    else if (d < t[2])
        r = t[1] + (t[3] - t[1]) * (d - t[0]) / (t[2] - t[0]);
    else if (d < t[4])
        r = t[3] + (t[5] - t[3]) * (d - t[2]) / (t[4] - t[2]);
    else if (d < t[6])
        r = t[5] + (t[7] - t[5]) * (d - t[4]) / (t[6] - t[4]);
    else
        r = t[7];
    lodf = 1.0f - r;
    obj->fade2 = lodf;
    if (lodf == 1.0f)
        return -3.0f;
    return lod;
}

/* The level of detail for the model at `matrix`, or a negative value when it is not drawn. */
float modelClipSkin(DispModel *obj, void *matrix)
{
    Vec4 pos;
    Vec4 sph;
    Vec4 tmp;
    Vec4 *p;
    ModelCamera *cam;
    Model *vis;
    ModelWork *info;
    unsigned int n;
    float scale;
    float d;
    float f;
    float h;
    float lod;
    float r;
    float cur;

    cam = iosgluGetCameraContext();
    vis = obj->obj->model;
    /* Keeps the loaded pointer live past the test, so info is a separate copy. */
    {
        ModelWork *ii = vis->work;
        ModelWork *ic = ii;
        info = ic;
        scale = 1.2f;
        if (ic != 0) {
            scale = ic->radiusScale;
        }
        __asm__ __volatile__("" : : "r"(ii));
    }
    if (!((int)((vis->u18.l << 8) >> 32) & 1)) {
        if (D_001360C4 != 0 && 0.0f < (f = info->nearClip) &&
            dist(((Matrix *)matrix)->m[3], &cam->pos.q) < f) {
            return -2.0f;
        }
    } else {
        return -2.0f;
    }
    sph.q = vis->sphere.q;
    sph.f[3] = sph.f[3] * (obj->u250.s.scale * scale);
    r = func_0001E9C0(&pos, obj, &sph, matrix, cam);
    if ((vis->u18.w.flags & 1) && sph.f[3] <= r) {
        return -2.0f;
    }
    n = vis->u18.w.lods;
    if (n == 1) {
        return 0.0f;
    }
    info = vis->work;
    p = &pos;
    switch (info->distMode) {
    case 0:
        d = obj->dist[1];
        break;
    case 1:
        d = obj->dist[2];
        break;
    case 2:
        d = obj->dist[0];
        break;
    case 3:
        tmp.q = iosgluGetCameraContext()->pos.q;
        p->f[1] = 0.0f;
        tmp.f[1] = 0.0f;
        d = dist(p, &tmp);
        info = vis->work;
        n = vis->u18.w.lods;
        break;
    case 4:
        d = dist(p, &iosgluGetCameraContext()->pos.q);
        info = vis->work;
        n = vis->u18.w.lods;
        break;
    default:
        d = 0.0f;
        break;
    }
    if (info->lodDist[2] < d) {
        lod = 3.0f;
    } else if (info->lodDist[1] < d) {
        lod = 2.0f;
    } else if (info->lodDist[0] < d) {
        lod = 1.0f;
    } else {
        lod = 0.0f;
    }
    h = info->lodMargin;
    if (0.0f < h && 0.0f <= lod) {
        cur = (float)(int)obj->u250.b.lod;
        if (cur < lod) {
            if (vis->work->lodDist[2] + h < d) {
                lod = 3.0f;
            } else if (vis->work->lodDist[1] + h < d) {
                lod = 2.0f;
            } else if (vis->work->lodDist[0] + h < d) {
                lod = 1.0f;
            }
        } else if (lod < cur) {
            if (d < vis->work->lodDist[0] - h) {
                lod = 0.0f;
            } else if (d < vis->work->lodDist[1] - h) {
                lod = 1.0f;
            } else if (d < vis->work->lodDist[2] - h) {
                lod = 2.0f;
            }
        }
    }
    if (!((unsigned int)(int)lod < n)) {
        if (info->hideFar != 0) {
            return -1.0f;
        }
        lod = (float)(n - 1);
    }
    if (vis->fadeTable != 0) {
        lod = func_0001CCF8(vis, obj, matrix, lod);
    }
    return lod;
}

float modelClipSolid(DispModel *obj, void *matrix)
{
    Vec4 pos;
    Vec4 sph;
    Vec4 tmp;
    Matrix mvp;
    Vec4 *p;
    ModelCamera *cam;
    Model *vis;
    ModelWork *info;
    float d;
    float f;
    float h;
    float lod;
    float r;
    float cur;
    float res;

    cam = iosgluGetCameraContext();
    vis = obj->obj->model;
    if (!((int)((vis->u18.l << 8) >> 32) & 1)) {
        if (D_001360C4 != 0 && 0.0f < (f = vis->work->nearClip) &&
            dist(((Matrix *)matrix)->m[3], &cam->pos.q) < f) {
            return -2.0f;
        }
    } else {
        return -2.0f;
    }
    sph.q = vis->sphere.q;
    sph.f[3] = sph.f[3] * obj->u250.s.scale;
    r = func_0001E9C0(&pos, obj, &sph, matrix, cam);
    info = vis->work;
    p = &pos;
    switch (info->distMode) {
    case 0:
        d = obj->dist[1];
        break;
    case 1:
        d = obj->dist[2];
        break;
    case 2:
        d = obj->dist[0];
        break;
    case 3:
        tmp.q = iosgluGetCameraContext()->pos.q;
        p->f[1] = 0.0f;
        tmp.f[1] = 0.0f;
        d = dist(p, &tmp);
        info = vis->work;
        break;
    case 4:
        d = dist(p, &iosgluGetCameraContext()->pos.q);
        info = vis->work;
        break;
    default:
        d = 0.0f;
        break;
    }
    if (info->lodDist[2] < d) {
        lod = 3.0f;
    } else if (info->lodDist[1] < d) {
        lod = 2.0f;
    } else if (info->lodDist[0] < d) {
        lod = 1.0f;
    } else {
        lod = 0.0f;
    }
    h = info->lodMargin;
    if (0.0f < h && 0.0f <= lod) {
        cur = (float)(int)obj->u250.b.lod;
        if (cur < lod) {
            if (vis->work->lodDist[2] + h < d) {
                lod = 3.0f;
            } else if (vis->work->lodDist[1] + h < d) {
                lod = 2.0f;
            } else if (vis->work->lodDist[0] + h < d) {
                lod = 1.0f;
            }
        } else if (lod < cur) {
            if (d < vis->work->lodDist[0] - h) {
                lod = 0.0f;
            } else if (d < vis->work->lodDist[1] - h) {
                lod = 1.0f;
            } else if (d < vis->work->lodDist[2] - h) {
                lod = 2.0f;
            }
        }
    }
    if (!((unsigned int)(int)lod < vis->u18.w.lods)) {
        if (info->hideFar != 0) {
            res = -1.0f;
            goto check;
        }
        lod = (float)(vis->u18.w.lods - 1);
    }
    if (vis->fadeTable != 0) {
        lod = func_0001CCF8(vis, obj, matrix, lod);
    }
    res = lod;
check:
    if (res < 0.0f) {
        return -1.0f;
    }
    if (0.0f <= r && vis->nodes != 0) {
        ClipNode *box = vis->nodes[(int)res];
        mulMatrix(&mvp, cam->m5A0, matrix);
        if (clipByMinMaxCube(box->min, box->max, &mvp) != 0) {
            return -2.0f;
        }
    }
    return res;
}

static inline void sendMicroCode(int layer, int program)
{
    iosDlPushLayer(layer);
    transMicroCode(program);
    iosDlPopLayer();
}

/* Loads every layer's microprogram set. */
static void func_0001DA30(void)
{
    sendMicroCode(2, 0);
    sendMicroCode(3, 0);
    sendMicroCode(5, 5);
    sendMicroCode(6, 5);
    sendMicroCode(0xa, 0);
    sendMicroCode(8, 0);
    sendMicroCode(0x12, 0);
    sendMicroCode(1, 0);
    sendMicroCode(9, 2);
    sendMicroCode(0x11, 0);
    sendMicroCode(0xc, 0);
    sendMicroCode(0xd, 0);
    sendMicroCode(0xf, 1);
    sendMicroCode(0xe, 1);
}

static inline EnvironmentPacket *buildEnvironment(void *m0, void *m1, void *m2, void *m3,
                                                  float specularity)
{
    float width = getDrawScreenWidth();
    float height = getDrawScreenHeight();
    EnvironmentPacket *packet = iosAllocPacketPtrPath1(sizeof(EnvironmentPacket));
    Environment *env = &packet->env;

    packet->dma = 0x60000014;
    packet->vif0 = 0x01000101;
    packet->vif1 = 0x6C1303C0;
    iosCopyMatrix(env->world, m0);
    iosCopyMatrix(env->m1, m1);
    iosCopyMatrix(env->m2, m2);
    iosCopyMatrix(env->m3, m3);
    env->fog.f[0] = getFogFactor0();
    env->fog.f[3] = getFogFactor1();
    env->fog.f[1] = specularity;
    env->fog.f[2] = specularity;
    env->fogCopy.q = env->fog.q;
    env->center[0] = 2048.0f - width * 0.5f;
    env->center[1] = 2048.0f - height * 0.5f;
    env->scale[0] = 1.0f / width;
    env->scale[1] = 1.0f / height;
    env->end[0] = 0x14000002;
    env->end[1] = 0;
    env->end[2] = 0;
    env->end[3] = 0;
    return packet;
}

static inline void setEnvironment(int layer, EnvironmentPacket *packet)
{
    iosDlChainTail(layer, packet);
    D_001360BC[layer] = packet;
}

static inline void makeProjection(float (*m)[4], ModelCamera *view)
{
    float xs = view->dist / (view->width * 0.5f);
    float ys = view->dist / (view->height * 0.5f);
    float near = getZFogNear();
    float far;

    near -= *getZFogScissorMargin();
    far = view->farz;
    if (near < 10.0f) {
        near = 10.0f;
    }
    iosUnitMatrix(m);
    m[0][0] = xs;
    m[1][1] = ys;
    m[2][2] = (far + near) / (far - near);
    m[2][3] = 1.0f;
    m[3][2] = far * near * -2.0f / (far - near);
    m[3][3] = 0.0f;
}

/* Builds the per-layer environment: matrices, fog and screen constants. */
static void func_0001DB90(float specularity)
{
    float projection[4][4];
    ModelCamera *camera = iosgluGetCameraContext();
    ModelCamera *view = iosgluGetCameraContext();
    EnvironmentPacket *packet;

    packet = buildEnvironment(camera->m4A0, camera->m220, camera->m260, camera->m1A0, specularity);
    setEnvironment(2, packet);
    setEnvironment(3, packet);
    setEnvironment(5, packet);
    setEnvironment(6, packet);
    setEnvironment(0xa, packet);
    setEnvironment(8, packet);
    setEnvironment(0x12, packet);
    setEnvironment(9, packet);
    setEnvironment(0x11, packet);
    setEnvironment(0xf, packet);
    setEnvironment(0xe, packet);
    packet = buildEnvironment(camera->m520, camera->m220, camera->m260, camera->m1A0, specularity);
    setEnvironment(0xC, packet);
    setEnvironment(0xD, packet);
    makeProjection(projection, view);
    packet = buildEnvironment(camera->m4A0, projection, projection, camera->m1A0, specularity);
    setEnvironment(1, packet);
}

void modelResetSurface(int layer) { D_001360B8[layer] = 0; }

void modelResetLayer(int layer)
{
    EnvironmentPacket *packet = D_001360BC[layer];

    if (packet != 0)
        iosDlChainTail(layer, packet);
}

int modelNameByObj(ModelObj *obj) { return obj->model->name; }

int modelNameByHeader(Model *model) { return model->name; }

/* Lays the DMA and VIF tags over a packet of matrices: blocks of up to 0x3F matrices (4 quadwords
 * each) with one unpack in front of every block, then the code that starts the microprogram. */
void modelSetMatrixTransTag(void *unused, DmaTag *p, int count, int usetops)
{
    int blocks = (count >> 6) + 1;
    int n;
    int rest;
    DmaTag *q = p;
    int i;

    n = count;
    if (n >= 0x40)
        n = 0x3F;
    rest = count - n;
    if (usetops) {
        q->tag = (blocks + (unsigned long)count * 4) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C000000;
    } else {
        q->tag = (blocks + (unsigned long)count * 4) | 0x60000000;
        q->stcycl = 0x01000101;
        q->unpack = (n << 18) | 0x6C008000;
    }
    q = (DmaTag *)((char *)p + (n << 6) + 0x10);
    for (i = 1; i < blocks; i++) {
        n = rest;
        if (n >= 0x40)
            n = 0x3F;
        rest -= n;
        if (usetops) {
            q->unpack = i * 0xFC | (n << 18) | 0x6C000000;
            ((unsigned int *)q)[2] = 0;
            ((unsigned int *)q)[1] = 0;
            ((unsigned int *)q)[0] = 0;
        } else {
            q->unpack = (n << 18) | 0x6C008000;
            ((unsigned int *)q)[2] = 0;
            ((unsigned int *)q)[1] = 0;
            ((unsigned int *)q)[0] = 0;
        }
        q = (DmaTag *)((char *)q + (n << 6) + 0x10);
    }
    ((unsigned int *)q)[0] = 0;
    ((unsigned int *)q)[1] = 0x14000006;
    ((unsigned int *)q)[2] = 0;
    ((unsigned int *)q)[3] = 0;
}

void *modelGetTextureObjByIndex(Model *model, int index) { return model->textures[index].u.obj; }

int modelGetTextureResourceByIndex(Model *model, int index)
{
    return *(int *)((char *)model->textures[index].u.obj + 0x20);
}

void modelDeleteDispModelClass(DispModel *d) { d->obj->model->u18.b.links--; }

int modelGetLinkCount(Model *model) { return model->u18.b.links; }

void modelIncLinkCount(Model *model) { model->u18.b.links++; }

void modelDecLinkCount(Model *model) { model->u18.b.links--; }

/* The heap modelInitialize needs: the packet set, its two arrays and their alignment. */
int modelGetWorkSize(Model *model)
{
    return model->elementCount * sizeof(ElementPacket) +
           model->surfaceCount * sizeof(SurfacePacket) + 0xA1;
}

int modelInitialize(void *heap, Model *model, ModelWork *work)
{
    unsigned int i;

    modelCreatePacketTransPacket(heap, model);
    model->work = work;
    for (i = 0; i < model->textureCount; i++) {
        model->textures[i].u.obj = model->textures[i].u.ref->data->packet;
    }
    model->u18.d &= ~0x180;
    for (i = 0; i < model->surfaceCount; i++) {
        model->surfaces[i].flags.d &= ~0xC0000000UL;
    }
    return 1;
}

int modelGetName(Model *model) { return model->name; }

void SetDisplayModelNearClippingSwitch(int on) { D_001360C4 = on; }

/* Chains a surface's textures, unless the current draw layer already has them, and its packet. */
void modelSetSurface(Model *model, int index)
{
    ModelPacketSet *packetSet = model->packetSet;
    ModelSurface *surface = &model->surfaces[index];
    int dl = iosDlGetLayer();

    if (surface != D_001360B8[dl]) {
        if (BIT(surface->flags.d, 5) || surface->flags.w[1] == 2) {
            texTransRequestMulti(model->textures[surface->texture].u.obj,
                                 model->textures[surface->texture2].u.obj, 0);
        } else if (surface->flags.w[1] == 1) {
            texTransRequest(model->textures[surface->texture].u.obj, 0, 0);
        }
        D_001360B8[dl] = surface;
    }
    iosDlChainTailCurrent(&packetSet->surfaces[index]);
}

int modelGetDlLayerIndex(Model *model, int index, int alpha)
{
    return modelGetDlLayer(model, &model->surfaces[index], alpha);
}

void modelSetEnviroment(void)
{
    int i;

    if (D_001360B8 != 0) {
        for (i = 0; i < D_001360C0; i++) {
            D_001360B8[i] = 0;
        }
    }
    if (D_001360BC != 0) {
        for (i = 0; i < D_001360C0; i++) {
            D_001360BC[i] = 0;
        }
    }
    func_0001DA30();
    func_0001DB90(*getSpecularity());
}

void modelInit(int layers)
{
    D_001360C0 = layers;
    D_001360B8 = iosMallocAlign(rootPtn, layers * 4, 16);
    D_001360BC = iosMallocAlign(rootPtn, D_001360C0 * 4, 16);
}

int ModelDispGetWorkSize(void) { return 0x2C3; }

/* Transforms a bounding sphere and tests it against the view volume. Returns -1 when it is
 * completely inside, otherwise the inverse of its distance to the camera. */
static float func_0001E9C0(void *out, DispModel *obj, void *sphere, void *matrix, ModelCamera *cam)
{
    float r;
    int clip;

    __asm__ __volatile__("di\n"
                         "lqc2 vf1, 0x0(%4)\n"
                         "lqc2 vf20, 0x0(%5)\n"
                         "lqc2 vf21, 0x10(%5)\n"
                         "lqc2 vf22, 0x20(%5)\n"
                         "lqc2 vf23, 0x30(%5)\n"
                         "vmulax.xyzw ACC, vf20, vf1x\n"
                         "vmadday.xyzw ACC, vf21, vf1y\n"
                         "vmaddaz.xyzw ACC, vf22, vf1z\n"
                         "vmaddw.xyzw vf25, vf23, vf0w\n"
                         "vaddw.x vf26, vf0, vf1w\n"
                         "vmove.yzw vf26, vf0\n"
                         "sqc2 vf25, 0x0(%2)\n"
                         "lqc2 vf3, 0x0(%6)\n"
                         "lqc2 vf4, 0x10(%6)\n"
                         "lqc2 vf5, 0x20(%6)\n"
                         "lqc2 vf6, 0x30(%6)\n"
                         "vmulax.xyzw ACC, vf3, vf26x\n"
                         "vmadday.xyzw ACC, vf4, vf26y\n"
                         "vmaddaz.xyzw ACC, vf5, vf26z\n"
                         "vmaddw.xyzw vf26, vf6, vf26w\n"
                         "lqc2 vf7, 0x0(%7)\n"
                         "lqc2 vf8, 0x10(%7)\n"
                         "lqc2 vf9, 0x20(%7)\n"
                         "lqc2 vf10, 0x30(%7)\n"
                         "vmulax.xyzw ACC, vf7, vf25x\n"
                         "vmadday.xyzw ACC, vf8, vf25y\n"
                         "vmaddaz.xyzw ACC, vf9, vf25z\n"
                         "vmaddw.xyzw vf27, vf10, vf0w\n"
                         "vaddx.w vf27, vf27, vf26x\n"
                         ".word 0x4BDBD9FF\n"
                         "lqc2 vf2, 0x0(%9)\n"
                         "lqc2 vf11, 0x0(%8)\n"
                         "lqc2 vf12, 0x10(%8)\n"
                         "lqc2 vf13, 0x20(%8)\n"
                         "lqc2 vf14, 0x30(%8)\n"
                         "cfc2.ni %1, $vi18\n"
                         "vmulax.xyzw ACC, vf11, vf20x\n"
                         "vmadday.xyzw ACC, vf12, vf20y\n"
                         "vmaddaz.xyzw ACC, vf13, vf20z\n"
                         "vmaddw.xyzw vf24, vf14, vf20w\n"
                         "vmulax.xyzw ACC, vf11, vf21x\n"
                         "vmadday.xyzw ACC, vf12, vf21y\n"
                         "vmaddaz.xyzw ACC, vf13, vf21z\n"
                         "vmaddw.xyzw vf25, vf14, vf21w\n"
                         "vmulax.xyzw ACC, vf11, vf22x\n"
                         "vmadday.xyzw ACC, vf12, vf22y\n"
                         "vmaddaz.xyzw ACC, vf13, vf22z\n"
                         "vmaddw.xyzw vf26, vf14, vf22w\n"
                         "vmulax.xyzw ACC, vf11, vf23x\n"
                         "vmadday.xyzw ACC, vf12, vf23y\n"
                         "vmaddaz.xyzw ACC, vf13, vf23z\n"
                         "vmaddw.xyzw vf27, vf14, vf23w\n"
                         "vmulax.xyzw ACC, vf11, vf20x\n"
                         "vmadday.xyzw ACC, vf12, vf20y\n"
                         "vmaddaz.xyzw ACC, vf13, vf20z\n"
                         "vmaddw.xyzw vf24, vf14, vf20w\n"
                         "vmulax.xyzw ACC, vf11, vf21x\n"
                         "vmadday.xyzw ACC, vf12, vf21y\n"
                         "vmaddaz.xyzw ACC, vf13, vf21z\n"
                         "vmaddw.xyzw vf25, vf14, vf21w\n"
                         "vmulax.xyzw ACC, vf11, vf22x\n"
                         "vmadday.xyzw ACC, vf12, vf22y\n"
                         "vmaddaz.xyzw ACC, vf13, vf22z\n"
                         "vmaddw.xyzw vf26, vf14, vf22w\n"
                         "vmulax.xyzw ACC, vf11, vf23x\n"
                         "vmadday.xyzw ACC, vf12, vf23y\n"
                         "vmaddaz.xyzw ACC, vf13, vf23z\n"
                         "vmaddw.xyzw vf27, vf14, vf23w\n"
                         "vmulax.xyzw ACC, vf24, vf1x\n"
                         "vmadday.xyzw ACC, vf25, vf1y\n"
                         "vmaddaz.xyzw ACC, vf26, vf1z\n"
                         "vmaddw.xyzw vf28, vf27, vf0w\n"
                         "vmr32.y vf28, vf28\n"
                         "vmr32.x vf28, vf28\n"
                         "vaddw.x vf28, vf28, vf1w\n"
                         "vsubw.z vf28, vf28, vf1w\n"
                         "sqc2 vf28, 0x0(%3)\n"
                         "andi $7, %1, 0x3F\n"
                         "beqz $7, 1f\n"
                         "nop\n"
                         "vsub.xyzw vf26, vf25, vf2\n"
                         "vmul.xyz vf26, vf26, vf26\n"
                         "vmulax.w ACC, vf0, vf26x\n"
                         "vmadday.w ACC, vf0, vf26y\n"
                         "vmaddz.w vf26, vf0, vf26z\n"
                         "vsubw.xyz vf27, vf0, vf0w\n"
                         ".word 0x4BBA03BD\n"
                         "vadd.xyz vf27, vf27, vf27\n"
                         "vwaitq\n"
                         "cfc2.ni $7, $vi22\n"
                         "mtc1 $7, %0\n"
                         "1:\n"
                         "ei\n"
                         : "=f"(r), "=r"(clip)
                         : "r"(out), "r"(obj->dist), "r"(sphere), "r"(matrix), "r"(cam->m1E0),
                           "r"(cam->m5A0), "r"(cam->m1A0), "r"(cam->pos.f)
                         : "$7", "memory");
    if ((clip & 0x3F) == 0) {
        r = -1.0f;
    }
    return r;
}
