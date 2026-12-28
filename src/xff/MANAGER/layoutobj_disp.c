/*
 * MANAGER layout object display (func_00078538 .. func_0007A930): clips, lights and draws a camera's
 * display objects.
 */
#include "sce.h"
#include "port.h"
#include "manager/layoutobj_disp.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif


extern char *DldSysUndefSymbol;
extern DispMatrix UnitMatrix;
extern int D_00136BE4; /* sub-object display switch */
extern int D_00136BE8; /* camera reset flag */
extern int D_00136BEC; /* motion blur switch */
extern int D_00136BF0; /* display flag */
extern int D_00136BF4; /* motion blur test type */
extern int D_00136BF8; /* sort list: every visible object */
extern int D_00136BFC; /* sort list: the ones drawn here */

extern LayoutClass *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern GeoDisp *GetGeoDispClass(void *);
extern void *GetGeometryPointerObject(void *);
extern int GetLayoutDispObjGroup();
extern void UpdateLayoutClassSimpleGeometry(LayoutClass *, float);
extern void SetGeoDispClassLightColMan(void *);
extern void LoopExecPreLightColMan(void);
extern void LoopExecAfterLightColMan(void);
extern void SetCameraReverbFlag(void *);
extern float *getSpecularity(void);
extern void graphFsEffectReset(void);
extern void cameraBlurClearIntensityArray();
extern void solarFlareReset();
extern void DispCloth(int);

extern int CreateSortList(int, int, float);
extern void DeleteSortList(int);
extern void ClearSortList(int);
extern void AddSortObj(int, void *);
extern void **GetFirstSortObj(int);
extern void **GetNextSortObj(int, void **);
extern void **isysGroupForFirst(int, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysObjWaitSema(void);
extern void isysObjSignalSema(void);

extern void modelDisp(void *, void *);
extern void modelSetEnviroment(void);
extern float modelClipSolid(void *, void *);
extern float modelClipSkin(void *, void *);
extern void shadowDisp(void *, void *, void *, void *, int, void *, float, void *);

extern void iosScaleMatrix(void *, float, float, float);
extern void iosScaleNormalLightMatrix(void *, void *, void *);
extern void iosCopyMatrix(void *, void *);
extern void iosInverseMatrix(void *, void *);
extern void iosTransposeMatrix(void *, void *);
extern float iosCalcFColorToBrightness(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void iosDlLockObj(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int iosSetSyncNoReturnFunc(void (*func)(unsigned int vif1Stat));
extern char *iosgluGetCameraContext(void);
extern void iosgluGetViewCoordPosition(void *, void *);

extern void glEnable(int);
extern void glDisable(int);
extern void glLoadMatrixf(void *);
extern void glZOffset(float);
extern void glBegin(int);
extern void glEnd(void);
extern void glColor4f(float, float, float, float);
extern void glTexCoord2f(float, float);
extern void glVertex3fv(void *);
extern void glSetLightColor(void *);
extern void glSetLightVector(void *);

extern void gsRegBegin(void);
extern void gsReg(int reg, unsigned EE_LONG value);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void gsRegEnd(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
#ifdef TARGET_PC
extern int getFrameBufferSizeFBP(void);
#else
extern unsigned EE_LONG getFrameBufferSizeFBP(void);
#endif
extern int getFrameBufferSizeTBP(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern void spriteTexFast(int x0, int y0, int x1, int y1, int rgb, int *uv, int *color, int a7);

static void func_00079788(void *obj, LayoutModel *unused);
static void func_00079D28(int list, void *camera, int group);
static void func_0007A930(unsigned int vif1Stat);

#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((unsigned EE_LONG)(fbp) | ((unsigned EE_LONG)(fbw) << 16) | ((unsigned EE_LONG)(psm) << 24) | ((unsigned EE_LONG)(fbmsk) << 32))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((unsigned EE_LONG)(tbp) | ((unsigned EE_LONG)(tbw) << 14) | ((unsigned EE_LONG)(psm) << 20) \
     | ((unsigned EE_LONG)(tw) << 26) | ((unsigned EE_LONG)(th) << 30) | ((unsigned EE_LONG)(tcc) << 34) \
     | ((unsigned EE_LONG)(tfx) << 35) | ((unsigned EE_LONG)(cbp) << 37) | ((unsigned EE_LONG)(cpsm) << 51) \
     | ((unsigned EE_LONG)(csm) << 55) | ((unsigned EE_LONG)(csa) << 56) | ((unsigned EE_LONG)(cld) << 61))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((unsigned EE_LONG)(ofx) | ((unsigned EE_LONG)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((unsigned EE_LONG)(scax0) | ((unsigned EE_LONG)(scax1) << 16) | ((unsigned EE_LONG)(scay0) << 32) \
     | ((unsigned EE_LONG)(scay1) << 48))

/* Where node i's camera-space matrix goes. */
#define NODE(o, i) (&o->model->cur->nodes[0][i * 4 + ((i + 1) >> 6)])

/* m times the xyz of in, plus the translation. */
static inline void applyPoint(void *out, void *m, void *in)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(in));
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 0x10);
        vu0_load(16, (char *)(m) + 0x20);
        vu0_load(17, (char *)(m) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(0), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf0w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(in), "r"(m), "r"(out) : "memory");
#endif
}

static inline int dldCount(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

/* Copies the frame buffer into a 256x256 texture area, then restores the
   drawing environment (same as GAMECORE's func_000C3CF8 in sword.c). */
static void func_00078538(void)
{
    int width;
    int height;
    int center = 0x800;
    int texOfs = 4;

    gsRegBegin();
    width = getDrawScreenWidth();
    height = getDrawScreenHeight();
    gsReg(0x4C, SCE_GS_SET_FRAME(getFrameBufferSizeFBP(), 4, 0, 0));
    gsReg(0x18, 0x0000780000007800);
    gsReg(0x40, 0x00FF000000FF0000);
    gsReg(0x4A, 0);
    gsReg(0x3B, 0x0000008000000080);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x14, 0x60);
    {
        sceVu0IVECTOR rect = { -center, -center, center * 2, center * 2 };
        sceVu0IVECTOR color = { 0x80, 0x80, 0x80, 0x80 };
        sceVu0IVECTOR uv = { texOfs, texOfs, width << 4, height << 4 };

        gsReg(6, SCE_GS_SET_TEX0(getDrawBufferAddressTBP(), width / 64, 1, 9, 9, 1, 0, 0, 0, 0, 0, 0));
        spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv, color, 0);
    }
    gsReg(0x47, 0x5000D);
    gsReg(6, SCE_GS_SET_TEX0(getFrameBufferSizeTBP(), texOfs, 0, 8, 8, 1, 0, 0, 0, 0, 0, 0));
    gsReg(0x4C, SCE_GS_SET_FRAME(getDrawBufferAddressFBP(), (width >> 6) & 0x3F, 0, 0));
    gsReg(0x18, SCE_GS_SET_XYOFFSET((center - width / 2) << 4, (center - height / 2) << 4));
    gsReg(0x40, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    gsReg(8, 5);
    gsRegEnd();
}

#ifdef TARGET_PC
/* The object whose pose another is drawn with can be gone, its model, or be deleted and waiting to be freed (the
 * death of a colossus). The PS2 draws through what is left and carries on; here the model's packets are freed with
 * the stage, which crashes or loops the VU1 microprogram. */
static int sourceGone(void *source)
{
    LayoutClass *layout = GetLayoutClass(source);

    return layout == 0 || layout->model == 0 || *((signed char *)layout + 0x1BA); /* LayoutObjClass.flushed */
}
#endif

static void func_00078778(void *unused, LayoutClass *o, char *chr)
{
    void *source = o->source;
    LayoutModel *m;
    char *x;
    DispVec *src;
    DispVec *cam;
    int i;
    int n;

    if (source == 0) {
        DispMatrix sm;
        ModelScaleInfo *info;
        char *c;
        float scale;

        n = o->nodeCount;
        cam = (DispVec *)(iosgluGetCameraContext() + 0x1A0);
        src = o->nodes[0];
        for (i = 0; i < n; i++) {
            vu0_mulMatrix(NODE(o, i), cam, src);
            src += 4;
        }
        info = o->model->data->shape->scaleInfo;
        if (info != 0 && info->fixedSize != 0 && (c = iosgluGetCameraContext()) != 0)
            scale = 1.0f / (*(float *)(c + 0xC) / 500.0f);
        else
            scale = 1.0f;
        if (scale != 1.0f) {
            int n2 = o->nodeCount;
            iosScaleMatrix(sm, scale, scale, scale);
            i = 0;
            if (i < n2) {
            loop:
                vu0_mulMatrix(NODE(o, i), NODE(o, i), sm);
                i++;
                if (i >= n2)
                    goto out;
                goto loop;
            }
        out:;
        }
    } else {
#ifdef TARGET_PC
        if (sourceGone(source))
            return;
#endif
        o->model->cur = GetLayoutClass(source)->model->cur;
    }
    m = o->model;
    if (!(m->flags.bits & 0x20))
        modelDisp(m, o->nodes);
    if (o->source == 0) {
        x = o->model->shadow;
        if (x != 0) {
            iosDlLockObj(x);
            m = o->model;
            if (!(m->flags.bits & 0x40)) {
                void *s = *(void **)(m->shadow + 0x20);
                shadowDisp(m->cur, s, o->worldPos,
                           s ? o->nodes2 : o->nodes,
                           o->nodeCount, 0, 0.0f, 0);
            }
        }
    }
}

static void func_00078A60(void *unused, LayoutClass *o, char *chr)
{
    void *source = o->source;
    LayoutModel *m;
    char *x;
    DispVec *src;
    DispVec *cam;
    int i;
    int n;

    if (source == 0) {
        n = o->nodeCount;
        cam = (DispVec *)(iosgluGetCameraContext() + 0x1A0);
        src = o->nodes2[0];
        for (i = 0; i < n; i++) {
            vu0_mulMatrix(NODE(o, i), cam, src);
            src += 4;
        }
    } else {
#ifdef TARGET_PC
        if (sourceGone(source))
            return;
#endif
        o->model->cur = GetLayoutClass(source)->model->cur;
    }
    m = o->model;
    if (!(m->flags.bits & 0x20))
        modelDisp(m, o->nodes2);
    if (o->source == 0) {
        x = o->model->shadow;
        if (x != 0) {
            iosDlLockObj(x);
            m = o->model;
            if (!(m->flags.bits & 0x40)) {
                void *s = *(void **)(m->shadow + 0x20);
                shadowDisp(m->cur, s, o->worldPos,
                           s ? o->nodes2 : o->nodes,
                           o->nodeCount, chr + 0xE20, *(float *)(chr + 0xE34), *(void **)(chr + 0x358));
            }
        }
    }
}

/* Projects a point to the copied screen texture. Returns 1 if it is outside. */
static inline int projectToTexture(DispVec *uv, DispVec *point)
{
    float x;
    float y;
    int outside;

    iosgluGetViewCoordPosition(uv, point);
    x = (uv->x + getDrawScreenWidth() / 2) * 256.0f / getDrawScreenWidth();
    uv->x = x;
    y = (uv->y + getDrawScreenHeight() / 2) * 256.0f / getDrawScreenHeight();
    uv->y = y;
    outside = 0;
    if (x < 0.0f || y < 0.0f)
        outside = 1;
    else if (x >= 256.0f || y >= 256.0f)
        outside = 1;
    return outside;
}

static inline void trailVertex(float alpha, float *u, float *v, DispVec *point)
{
    glColor4f(0.5f, 0.5f, 0.5f, alpha);
    glTexCoord2f(*u, *v);
    glVertex3fv(point);
}

/* Draws the screen behind each moving segment again, stretched from where the segment is to where
 * it was. */
static void func_00078C28(LayoutClass *camera, char *chr, LayoutClass *layout)
{
    unsigned int *reference = (unsigned int *)(*(char **)(chr + 0x1140) + 0x10);
    int count = dldCount(reference);
    Trail *trail = dldEntry(reference);
    void *view = camera->view;
    DispVec *scale = &layout->scale;
    DispMatrix *nodes;
    DispMatrix *previousNodes;

    glEnable(0);
    glEnable(0x14);
    glDisable(2);
    glEnable(3);
    glDisable(8);
    glLoadMatrixf(UnitMatrix);
    iosDlPushLayer(0x17);
    func_00078538();
    glZOffset(1.05f);
    nodes = layout->nodes;
    previousNodes = layout->prevNodes;
    for (; count-- != 0; trail++) {
        int node = trail->node;
        int node2 = trail->node2;
        DispMatrix inverse;
        DispMatrix inverse2;
        DispVec local = (DispVec){trail->position[0], trail->position[1], trail->position[2], 1.0f};
        DispVec local2 = (DispVec){trail->position2[0], trail->position2[1], trail->position2[2], 1.0f};
        DispVec now;
        DispVec now2;
        DispVec old;
        DispVec old2;
        DispVec uv;
        DispVec uv2;
        DispVec middle;
        DispVec middle2;
        DispVec half;
        DispVec half2;
        float moved;
        float moved2;
        float ratio;
        float ratio2;
        float amount;
        float alpha;
        float alpha2;
        float inverseAmount;
        DispVec *start;
        DispVec *end;
        DispVec *screen;

        vu0_mul3(&old, &local, scale);
        vu0_mul3(&old2, &local2, scale);
        vu0_invert(inverse, previousNodes[node]);
        vu0_apply(&old, inverse, &old);
        vu0_apply(&old, view, &old);
        vu0_invert(inverse2, previousNodes[node2]);
        vu0_apply(&old2, inverse2, &old2);
        vu0_apply(&old2, view, &old2);
        vu0_apply(&now, nodes[node], &local);
        vu0_apply(&now2, nodes[node2], &local2);
        moved = vu0_distSq(&now, &old);
        ratio = trail->radius * trail->radius / moved;
        moved2 = vu0_distSq(&now2, &old2);
        ratio2 = trail->radius2 * trail->radius2 / moved2;
        if ((ratio < 0.001f && ratio2 < 0.001f) || (moved < 0.001f && moved2 < 0.001f))
            continue;
        amount = trail->amount;
        screen = &uv;
        start = &now;
        end = &now2;
        if (projectToTexture(screen, start))
            continue;
        if (projectToTexture(&uv2, &now2))
            continue;
        inverseAmount = 1.0f / amount;
        alpha = vu0_sqrt(ratio) * inverseAmount;
        alpha2 = vu0_sqrt(ratio2) * inverseAmount;
        vu0_lerp3(&middle, start, &old, amount);
        vu0_lerp3(&middle2, end, &old2, amount);
        vu0_lerp3(&half, start, &middle, 0.5f);
        vu0_lerp3(&half2, end, &middle2, 0.5f);
        ASM_BARRIER("");
        ASM_BARRIER("");
        ASM_BARRIER("");
        alpha = alpha <= 1.0f ? alpha : 1.0f;
        alpha2 = alpha2 <= 1.0f ? alpha2 : 1.0f;
        glBegin(5);
        trailVertex(alpha, &screen->x, &uv.y, &now);
        trailVertex(alpha2, &uv2.x, &uv2.y, &now2);
        trailVertex(alpha, &screen->x, &uv.y, &half);
        trailVertex(alpha2, &uv2.x, &uv2.y, &half2);
        glEnd();
        glBegin(5);
        trailVertex(alpha, &screen->x, &uv.y, &half);
        trailVertex(alpha2, &uv2.x, &uv2.y, &half2);
        trailVertex(alpha * 0.0f, &screen->x, &uv.y, &middle);
        trailVertex(alpha2 * 0.0f, &uv2.x, &uv2.y, &middle2);
        glEnd();
    }
    glZOffset(1.0f);
    glDisable(0);
    glDisable(0x14);
    glEnable(2);
    glEnable(3);
    glDisable(8);
    iosDlPopLayer();
}

void ClipLayoutObjModel(void *obj)
{
    LayoutClass *lc;
    GeoDisp *info;
    ModelShape *shape;
    char *cam;
    float scale;

    lc = GetLayoutClass(obj);
    info = lc->geo;
    info->clip = -1.0f;
    if (lc->model != 0 && (info->alpha = lc->model->x244) < 1.0f) {
        shape = lc->model->data->shape;
        if (shape->skinned & 1) {
            lc->model->radius.f = lc->scale.w;
            lc->model->radius.b.clip = (int)modelClipSkin(lc->model, lc->nodes2);
        } else {
            if (shape->scaleInfo != 0 && shape->scaleInfo->fixedSize != 0 && (cam = iosgluGetCameraContext()) != 0) {
                scale = 1.0f / (*(float *)(cam + 0xC) / 500.0f);
            } else {
                scale = 1.0f;
            }
            lc->model->radius.f = lc->scale.w * scale;
            lc->model->radius.b.clip = (int)modelClipSolid(lc->model, lc->nodes);
        }
        info->clip = (int)lc->model->radius.b.clip;
        info->dist = lc->model->x230;
        info->x28 = lc->model->x238;
        info->x24 = lc->model->x234;
    }
}

/* Fills in the model's light: the light directions in the model's or the camera's space, and the specular strength. */
static void func_00079788(void *obj, LayoutModel *unused)
{
    float m[4][4] __attribute__((aligned(16)));
    DispVec v;
    DispVec t;
    LayoutClass *c;
    u64 fl;

    c = GetLayoutClass(obj);
    fl = c->model->flags.bits;
    if (fl & 4) {
        if (fl & 8) {
            iosCopyMatrix(m, c->matrix);
            iosInverseMatrix(m, m);
            *(s128 *)&v = *(s128 *)c->model->cur->lightDir;
            v.w = 1.0f;
            vu0_apply(&v, m, &v);
            c->model->cur->lightDir[0][0] = v.x;
            c->model->cur->lightDir[0][1] = v.y;
            c->model->cur->lightDir[0][2] = v.z;
        } else {
            vu0_clear(c->model->cur->lightColor);
            *(int *)&c->model->cur->lightDir[0][3] = 0;
        }
    } else {
        float one = 1.0f;
        char *cam;
        float *spec;
        float dot;
        t.x = c->geo->lightDir[0][0];
        t.y = c->geo->lightDir[1][0];
        t.z = c->geo->lightDir[2][0];
        t.w = one;
        v = t;
        cam = iosgluGetCameraContext();
        spec = getSpecularity();
        c->model->cur->specular = *spec * iosCalcFColorToBrightness(c->geo->lightColor[3]);
        dot = vu0_dot3(cam + 0x150, &v);
        c->model->cur->specularDir = c->model->cur->specular * ((dot + one) * 0.25f + 0.5f);
        {
            char *ch = GetCharacterClass(obj);
            if (ch != 0 && *(short *)(ch + 0x370) == 4) {
                *(int *)&c->model->cur->lightDir[0][3] = 0;
                c->model->cur->lightDir[1][3] = one;
                *(int *)&c->model->cur->lightDir[2][3] = 0;
            }
        }
        iosCopyMatrix(m, iosgluGetCameraContext() + 0x1A0);
        vu0_clear(m[3]);
        iosTransposeMatrix(m, m);
        vu0_mulMatrix(c->model->cur->lightDir, c->model->cur->lightDir, m);
        c->model->cur->lightDir[0][3] *= -c->model->x288 * c->model->x28C;
        c->model->cur->lightDir[1][3] *= -c->model->x288 * c->model->x28C;
        c->model->cur->lightDir[2][3] *= -c->model->x288 * c->model->x28C;
    }
}

void CalcLightLayoutObj(void *obj)
{
    LayoutClass *c = GetLayoutClass(obj);
    GeoDisp *gd;
    void *gm;
    LayoutClass *node;
    LayoutClass *lc;
    void *cur;
    void *parent;
    void *po;
    char *ccur;
    char *cpo;

    if (c->model->flags.bits & 2) {
        gd = c->geo;
        cur = obj;
        parent = 0;
        node = GetLayoutClass(cur);
        lc = node;
        if (node->hasParent == 0) {
            node->lightParent = 0;
        } else {
            while (lc->hasParent != 0) {
                po = GetGeometryPointerObject(lc->geometryPointer);
                ccur = GetCharacterClass(cur);
                cpo = GetCharacterClass(po);
                lc = GetLayoutClass(po);
                if (cpo == 0 || lc == 0)
                    break;
                if (ccur != 0 && *(short *)(cpo + 0x370) != 3 && *(short *)(ccur + 0x370) == 2)
                    break;
                if (lc->model != 0) {
                    parent = po;
                    cur = parent;
                }
            }
            node->lightParent = parent;
        }
        if (c->lightParent != 0)
            return;
        {
            GeoDisp *geo = c->geo;
            LayoutModel *model = c->model;
            DispMatrix *m = c->nodes;
            ModelShape *shape = model->data->shape;

            applyPoint(&geo->sphere, m, shape->center);
        }
        gm = gd->lightDir;
        c->geo->sphere.f[3] = c->model->radius.f * c->model->data->shape->radius;
        c->geo->flags = (c->geo->flags & ~1ULL) | ((unsigned short)(c->model->flags.bits >> 2) & 1);
        gd->xEC = c->x130;
        SetGeoDispClassLightColMan(gd);
        {
            /* Pinned so that the second argument is set up last. */
            register void *a0 REGPIN("$4") = gm;
            register char *a2 REGPIN("$6") = (char *)&c->scale;

            iosScaleNormalLightMatrix(a0, gm, a2);
        }
        c->model->flags.bits = (c->model->flags.bits & ~8ULL) | ((u64)((unsigned char)(c->geo->flags >> 1) & 1) << 3);
        iosCopyMatrix(c->model->cur->lightColor, gd->lightColor);
        iosCopyMatrix(c->model->cur->lightDir, gm);
        glSetLightColor(c->model->cur->lightColor);
        glSetLightVector(c->model->cur->lightDir);
    }
}

/* Lights the listed objects: runs their light callbacks, then copies the light of those that share a parent's. */
static void func_00079D28(int list, void *camera, int group)
{
    void **s;

    LoopExecPreLightColMan();
    SetCameraReverbFlag(iosgluGetCameraContext() + 0x140);

    for (s = GetFirstSortObj(list); s != 0; s = GetNextSortObj(list, s)) {
        void *obj = *s;
        LayoutClass *lc = GetLayoutClass(obj);
        if (lc != 0) {
            GeoDisp *l = lc->geo;
            if ((lc->model->flags.bits & 2) && l != 0 && l->light != 0)
                l->light(obj);
        } else {
            GeoDisp *g = GetGeoDispClass(obj);
            if (g != 0 && g->light != 0)
                g->light(obj);
        }
    }

    for (s = GetFirstSortObj(list); s != 0; s = GetNextSortObj(list, s)) {
        void *obj = *s;
        float f;
        LayoutClass *c = GetLayoutClass(obj);
        if (c != 0) {
            LayoutModel *d = c->model;
            GeoDisp *l = c->geo;
            if ((d->flags.bits & 2) && l != 0 && l->light != 0 && c->lightParent == 0)
                func_00079788(obj, d);
            d = c->model;
            f = d->data->shape->scaleInfo->x2C;
            if (f != 1.0f) {
                void *v = d->cur->lightColor[3];

                vu0_scale4(v, v, f);
            }
        }
    }

    for (s = GetFirstSortObj(list); s != 0; s = GetNextSortObj(list, s)) {
        LayoutClass *c = GetLayoutClass(*s);
        LayoutClass *p;
        GeoDisp *l;
        if (c == 0)
            continue;
        l = c->geo;
        if ((c->model->flags.bits & 2) && l != 0 && l->light != 0 && c->lightParent != 0) {
            p = GetLayoutClass(c->lightParent);
            c->geo->sphere.q = p->geo->sphere.q;
            c->geo->flags = (c->geo->flags & ~1ULL) | (*(unsigned char *)&p->geo->flags & 1);
            c->model->flags.bits = (c->model->flags.bits & ~8ULL)
                                   | ((((unsigned short)(p->model->flags.bits >> 3)) & 1) << 3);
            iosCopyMatrix(c->model->cur->lightColor, p->model->cur->lightColor);
            iosCopyMatrix(c->model->cur->lightDir, p->model->cur->lightDir);
            c->model->cur->specular = p->model->cur->specular;
            c->model->cur->specularDir = p->model->cur->specularDir;
        }
    }

    LoopExecAfterLightColMan();
}

void DispDispObjGroupModel(void *camera)
{
    DispVec dirY;
    DispVec dirZ;
    int group;
    void *obj;
    void **it;

    group = GetLayoutDispObjGroup();
    if (!D_00136BF0) {
        return;
    }
    isysObjWaitSema();
    obj = 0;
    graphFsEffectReset();
    ClearSortList(D_00136BF8);
    for (it = isysGroupForFirst(group, 0); it != 0; it = isysGroupForNext(it, 0)) {
        LayoutClass *lc;
        obj = *it;
        lc = GetLayoutClass(obj);
        if (lc != 0) {
            int hidden, vis, upd;
            GeoDisp *geo;
            LayoutClass *parent;

            hidden = 1;
            parent = GetLayoutClass(camera);
            geo = lc->geo;
            vis = 1;
            upd = 0;
            if (lc->upd) {
                vu0_axisZ(&dirZ, parent->quat);
                vu0_axisY(&dirY, parent->quat);
                GetQuaternionByAxisDirZY(lc->quat, &dirZ, &dirY);
                vu0_quatMul(lc->quat, lc->quat, &lc->rot);
                upd = 1;
            }
            if (lc->updPos) {
                vu0_apply(lc->worldPos, parent->matrix, &lc->pos);
                vu0_quatMul(lc->quat, parent->quat, &lc->rot);
                upd = 1;
            }
            if (upd) {
                UpdateLayoutClassSimpleGeometry(lc, 0.0f);
            }
            if (lc->dispUpd) {
                if (geo->update) {
                    geo->update(obj);
                }
                if (geo->check) {
                    vis = geo->check(obj);
                }
                if (geo->dist > 0.0f && geo->clip >= 0.0f) {
                    hidden = vis == 0;
                }
            }
            if (hidden != ((unsigned short)(lc->model->flags.bits >> 8) & 1)) {
                char *chr = GetCharacterClass(obj);
                if (chr != 0 && *(void (**)(void *, int))(chr + 0xCC0)) {
                    (*(void (**)(void *, int))(chr + 0xCC0))(obj, hidden);
                }
            }
            if (!hidden) {
                geo->sortKey = geo->dist;
                AddSortObj(D_00136BF8, geo);
            }
            lc->model->flags.bits = (lc->model->flags.bits & ~0x100) | ((u64)hidden << 8);
        } else {
            GeoDisp *geo = GetGeoDispClass(obj);
            if (geo->update) {
                geo->update(obj);
            }
            if (geo->dist > 0.0f && geo->clip >= 0.0f) {
                geo->sortKey = geo->dist;
                AddSortObj(D_00136BF8, geo);
            }
        }
    }
    if (obj) {
        isysGroupForExit(obj, 0);
    }
    ClearSortList(D_00136BFC);
    {
        void **s = GetFirstSortObj(D_00136BF8);
        while (s) {
            void **next = GetNextSortObj(D_00136BF8, s);
            LayoutClass *lc = GetLayoutClass(*s);
            if (lc != 0) {
                if (!(lc->model->flags.bits & 0x10)) {
                    AddSortObj(D_00136BFC, s);
                }
            } else {
                AddSortObj(D_00136BFC, s);
            }
            s = next;
        }
    }
    if (GetFirstSortObj(D_00136BFC)) {
        int list;
        void **s;
        modelSetEnviroment();
        func_00079D28(D_00136BFC, camera, group);
        list = D_00136BFC;
        for (s = GetFirstSortObj(list); s != 0; s = GetNextSortObj(list, s)) {
            void *o = *s;
            LayoutClass *lc = GetLayoutClass(o);
            if (lc != 0) {
                GeoDisp *geo = lc->geo;
                if (o) {
                    iosDlLockObj(o);
                }
                if (geo->predraw) {
                    geo->predraw(camera, o, geo->arg);
                }
                geo->draw(camera, o);
            } else {
                GeoDisp *geo = GetGeoDispClass(o);
                if (o) {
                    iosDlLockObj(o);
                }
                geo->draw(camera, o);
            }
        }
    }
    isysObjSignalSema();
    D_00136BE8 = 0;
}

void SetVIF1MarkCallbackFunc(void)
{
    iosSetSyncNoReturnFunc(&func_0007A930);
}

void SetCameraResetSw(int on)
{
    D_00136BE8 = on;
}

void InitLayoutObjMatrix(void *camera)
{
    void *member = 0;
    void **it;

    for (it = isysGroupForFirst(GetLayoutDispObjGroup(camera), 0); it != 0; it = isysGroupForNext(it, 0)) {
        LayoutClass *layout;
        member = *it;
        layout = GetLayoutClass(member);
        if (layout != 0 && layout->model != 0) {
            layout->model->flags.b.side ^= 1;
            layout->model->cur = &layout->model->buffer[layout->model->flags.b.side];
        }
    }
    if (member != 0)
        isysGroupForExit(member, 0);
}

void DispLayoutObjModel(void *camera, void *obj)
{
    char *chr = GetCharacterClass(obj);
    LayoutClass *layout = GetLayoutClass(obj);

    if (layout->model->data->shape->skinned & 1) {
        func_00078A60(camera, layout, chr);
        if (chr != NULL) {
            if (*(signed char *)(chr + 0x10A5) != 0 && D_00136BE8 == 0)
                func_00078C28(GetLayoutClass(camera), chr, layout);
        }
    } else {
        func_00078778(camera, layout, chr);
    }
    if (D_00136BE4 == 0)
        return;
    if (layout->hasCloth == 0)
        return;
    if (layout->model->flags.bits & 0x80)
        return;
    DispCloth(layout->cloth);
}

void initSortDisplayObj(void)
{
    if (D_00136BF8 == 0)
        D_00136BF8 = CreateSortList(10, 1, 200.0f);
    if (D_00136BFC == 0)
        D_00136BFC = CreateSortList(10, 1, 200.0f);
}

void deleteSortLayoutObj(void)
{
    if (D_00136BF8 != 0) {
        DeleteSortList(D_00136BF8);
    }
    if (D_00136BFC != 0) {
        DeleteSortList(D_00136BFC);
    }
}

int GetResetCameraFlagForDisplay(void)
{
    return D_00136BE8;
}

void *getSubObjDispSw(void)
{
    return &D_00136BE4;
}

void *getMotionBlurSw(void)
{
    return &D_00136BEC;
}

void *motionBlurTestType(void)
{
    return &D_00136BF4;
}

void SetLayoutDisplayFlag(int on)
{
    solarFlareReset();
    cameraBlurClearIntensityArray();
    D_00136BF0 = on;
}

float GetAmbientBrightnessOfLayoutObject(void *obj)
{
    LayoutModel *model = GetLayoutClass(obj)->model;

    if (!(model->flags.bits & 0x10)) {
        if (model->flags.bits & 2)
            return iosCalcFColorToBrightness(model->cur->lightColor[3]);
    }
    return 0.0f;
}

static void func_0007A930(unsigned int vif1Stat)
{
}
