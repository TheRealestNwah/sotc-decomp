/* MANAGER particle manager (create_particle_texture_and_get_id .. func_000C73B8, one Original source file):
 * particle segments read from NPE files, emitters, their particles and their drawing. Built with
 * -fno-strict-aliasing. */
#include "manager/particle_manager.h"
#include "vu0.h"

/* The head of a particle geometry display's emitter list, in its class data. */
#define PTCL_EMITTERS(display) ((EmitterNode **)((display) + 0xE8))

typedef union {
    float f[4];
    s128 q;
} Col;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef struct {
    float f[4];
} __attribute__((aligned(8))) F4;

typedef struct {
    Vec4 v[4];
} Matrix;

typedef struct {
    float m[16];
} FMatrix;

typedef float Mat[4][4] __attribute__((aligned(16)));

typedef struct {
    float x, y;
    int z;
    float w;
} __attribute__((aligned(16))) Vertex;

typedef struct {
    float u, v;
    int a, b;
} __attribute__((aligned(8))) UV;

typedef struct {
    float a, b, c, d;
} __attribute__((aligned(8))) Env;

typedef struct {
    float v[4];
} Quat;

typedef struct {
    float m[16];
} Geom;

typedef struct {
    float f[16];
} F16;

typedef struct {
    float f[16];
} __attribute__((aligned(8))) F16A;

typedef struct {
    Vec4 v;
    float s;
    float a;
    float b;
    float c;
    float d;
} Step;

typedef struct {
    Vec4 vel;
    Vec4 mtx[4];
} Move;

typedef struct {
    Vec4 pos;
    Vec4 color;
    char pad20[0x10];
    Vec4 dir;
    float w;
    char pad44[0xC];
} Sprite;

typedef struct {
    char pad[0x40];
    s128 pos;
} CollisionHit;

typedef struct {
    char pad0[0x20];
    Vec4 projected;
    float clipState;
} ParticleGeoClip;

typedef struct {
    char pad0[0x10];
    Vec4 position;
    char pad20[0xA0];
    unsigned long flags;
} ParticleGeoLight;

typedef struct {
    char pad0[0xC];
    int size;
} DldType;

typedef struct {
    char pad0[8];
    DldType *type;
    char padC[4];
    char *data;
} DldTable;

extern PtclTexture g_ainParticleTextureStore[40];
extern PtclSegment g_ainParticleSegment[50];
extern const char g_sPtclNullName[];
extern int *DldSysUndefSymbol;
extern GWorkList B_001499B0;
extern char B_001499C0[];
extern ParticleTimer B_001499C8;
extern ParticleTimer B_001499D8;
extern ParticleTimer B_001499E8;
extern unsigned char B_00149A00[];
extern float B_00149A84;
extern float B_00149A8C;
extern int B_00149A90;
extern unsigned char D_001370C8[];
extern char *D_001370CC;
extern int D_001370D0;
extern int D_001370D4;
extern ParticleTimer *D_001370D8;
extern int D_001370DC;
extern int D_001370E0;
extern int D_001370E4;
extern int D_001370E8;
extern Matrix D_001370F0;
extern int D_00137130;
extern int D_00137134;
extern Matrix UnitMatrix;
extern Vec4 ZeroVector, All1Vector, YUnitVector, YUnitVectorInv, ZUnitVector;
extern char ZeroPoint[];
extern int info[];
extern char rootPtn[];
extern char InitialCollisionFinder[];

extern int CollisionPlaneJudgeCallbackParticle();
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int (*)(), int, int, int (*)(), void *);
extern void AddCollisionDB(void *, int, int, Vec4 *, Vec4 *, float);
extern int CheckCollisionFinderAlive(void *);
extern int ClipCollisionDirect(void *, int, V4, int);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionVariableXZSurfaceNoBottomCheck(void *, void *, void *, int);
extern void CopyCollisionFinder(char *, char *);
extern void CopyGeometryPointer(char *, int);
extern void GetCollisionDB(void *, int, int, Vec4 *, Vec4 *, float);
extern int GetCrossPositionPlaneLine(void *, void *, void *, void *);
extern char *GetGeoDispClass(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern char *GetLayoutClass(int);
extern void GetQuaternionByAxisDirZY(void *, Vec4 *, Vec4 *);
extern void GetQuaternionFromDir(void *out, void *from, void *to, int flag);
extern float GetScreenRadiusParticle(void *, float, float);
extern int GetWaterSurfacePositionY(float *, char *, int, float, float);
extern int GetWaterSurfacePositionYExtend(float, float, void *, void *, int, float, int);
extern Vec4 *GetWindVector(int, void *);
extern int InitCollisionFinder(void *, void *, int);
extern int IsWaterSurfaceExistAround(void *, void *, int, float, float);
extern void ReleaseCollisionFinder(void *);
extern void SendDamageLetter(int, int, void *, Vec4 *);
extern int SetGeoDispClassLightColMan(void *geo);
extern void SetGeometryPointerGlobalState(void *geom, void *quat, void *pos);
extern int clipByMinMaxCube(void *a, void *b, void *m);
extern int clipBySphere(void *sphere);
extern void create_original_view_matrix(void *, void *, void *, void *);
extern int getDrawScreenHeight(void);
extern int getDrawScreenWidth(void);
extern int *getFogUnderWater(void);
extern void getZ(void *out, void *sphere, void *matrix);
extern void *get_fast_get_malloc_partition(void);
extern void get_particle_parameter_blend_disp(float *, void *, void *, int, float);
extern void get_particle_parameter_blend_doit(void *, char *, int, int, float);
extern int glBegin(int); /* int: the result keeps $v0 busy after the call */
extern void glBlendFuncParticle(int);
extern void glColor4f(float, float, float, float);
extern void glColor4fv(float *);
extern void glDisable(int);
extern void glEnable(int);
extern void glEnd(void);
extern void glLoadMatrixf(void *);
extern float glSetFogFactor(s128 *);
extern void glSetFogFactorDirect(int);
extern void glSetReg(long reg, long data);
extern void glTexCoord2fv(void *);
extern void glVertex4fv(void *);
extern float gluGetBrightness(void *);
extern void gluSetWrapMode(int, int);
extern char *initParticleObject(void *, int);
extern void iosCopyMatrix(void *, void *);
extern void iosDlPopLayer(void);
extern void iosDlPushLayer(int);
extern void iosFree(void *);
extern float iosGetACosf(float);
extern char *iosGetCurrentDC(void);
extern float iosGetRandom(void);
extern void iosGetRandomVector(Vec4 *);
extern void iosGetReflectVector(void *, void *, Vec4 *);
extern void iosGetSinCosf(void *, float);
extern void iosPopVu0RegistersFromWork(char *);
extern void iosPushVu0RegistersToWork(char *);
extern void iosRotMatrixAxis(float *, float, float *, int);
extern void iosRotMatrixFromDirection(void *, void *, void *, int);
extern void iosRotMatrixZ(Matrix *, float);
extern void iosScaleMatrix(float *, float, float, float);
extern void iosTransposeMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern char *iosgluGetCameraContext(void);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysGroupForExit(void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysInitGroup(void *);
extern void isysRequestDeleteObj(int);
extern void *malloc_from_root_partition(int, const char *);
extern void *malloc_from_src_partition(void *, int, char *, int);
extern void *memset(void *, int, unsigned int);
extern void modelResetSurface(int);
extern void *ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildEnvPacket(void *, int, void *, void *, void *, float);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildVtxPacket(void *, int);
extern void ptclmanEnd(void);
extern void qsort(void *, unsigned int, unsigned int, void *);
extern int set_npe_file_data_to_particle_effect_lod(PtclLod *, void *, void *);
extern char *sheetFileGetDataAdrs(void *);
extern void sheetFileRead(void *, void *, int);
extern int strcmp(const char *, const char *);
extern void texTransRequest(int, int, int);
extern void transMicroCode(int);

static void func_000BEC80(int id);
static void func_000BF318(int mode);
static void func_000BF528(EmitterNode **list);
static void func_000BF688(EmitterNode **list, int key);
static void func_000BF850(EmitterNode **list);
static void func_000BFA28(EmitterNode *node, void *mtx, void *pos);
static void func_000BFC68(Emitter *e, PtclLod *a1, int a2);
static int func_000BFF48(Emitter *e, PtclLod *shape);
static void func_000C0178(Emitter *obj, PtclLod *prm, PtclItem *a2, Vec4 *v, float *m0);
static int func_000C0380(Emitter *e, PtclLod *p, int arg);
static int func_000C0698(Emitter *e, PtclLod *p, PtclItem *s, PtclItem *prm, int flag);
static void func_000C0F18(GWork *p, char *pos, Emitter *e, PtclLod *ctx, PtclItem *res, PtclItem *prm);
static void func_000C1638(GWork *a0, PtclLod *a1);
static int func_000C17C8(GWork *p, Emitter *e, PtclLod *ctx, PtclItem *res, PtclItem *prm, Move *mtx);
static int func_000C1FF0(GWork *w, Emitter *e, PtclLod *y, PtclItem *cfg, PtclItem *p, void *ext, void *acc);
static int func_000C2360(Vec4 *pos, Vec4 *plane, Emitter *obj, void *from, void *to, PtclItem *cfg);
static void func_000C2520(void *pos, void *dir, PtclEffect *def);
static void func_000C2968(Emitter *a0, PtclItem *a1, PtclLod *a2, unsigned a3, int a4);
static void func_000C2C10(Emitter *e, PtclItem *a1, PtclLod *a2);
static void func_000C2F88(Emitter *e, PtclItem *p, PtclLod *b, float *blend, Matrix *m);
static void func_000C3438(Emitter *e, PtclItem *a1, PtclLod *a2, void *a3);
static void func_000C36B0(Emitter *e, PtclItem *a1, PtclLod *a2);
static void func_000C39B0(Emitter *e, PtclItem *a1, PtclLod *a2);
static void get_polygon_scale_rotation_matrix(PtclLod *e);
static PtclLod *create_and_init_particle_effect_lod(void *a, void *b, void *c, void *d, void *e);
static void *func_000C5328(void **pp, int a, int b, int c);
static PtclSegment *func_000C53A0(void);
static void *func_000C54B0(int on);
static int func_000C54B8(PtclEffect *def, int a, int b, int c, int d);
static void func_000C5608(void);
static int func_000C5650(Emitter *e, PtclLod *d);
static EmitterNode *func_000C5718(EmitterNode **head, void *pos, PtclEffect *def, int a3, int t0, int t1, int t2);
static EmitterNode *func_000C58E0(void *ptn, PtclEffect *def, int a2, int a3, int t0, int t1);
static int func_000C5980(EmitterNode *n);
static int func_000C59F0(EmitterNode *p);
static void func_000C5A50(Emitter *e, int g, int a2, int a3, int t0, PtclLod *d);
static int func_000C5BD0(Emitter *a, PtclLod *b, PtclItem *c);
static int T_000C5C18(EmitterNode **a, EmitterNode **b);
static void func_000C5C40(EmitterNode *s, int x, int y);
static int func_000C5CC0(float *out, Emitter *b, PtclItem *c, PtclLod *d);
static int func_000C5D48(Emitter *a, PtclItem *b);
static int func_000C5DF0(PtclLod *p);
static int func_000C5E00(PtclLod *p);
static void func_000C5E40(Emitter *a, PtclLod *b);
static void func_000C5EC0(Emitter *o, PtclLod *p);
static void func_000C5FA0(Emitter *e, void *a1, PtclItem *p);
static void func_000C6170(Emitter *o, PtclItem *p);
static void func_000C6288(Emitter *e, PtclItem *d);
static int func_000C6400(void *p);
static void func_000C6450(GWork *out, Vec4 *dir, float *speed, Emitter *e, int unused, PtclItem *p);
static void func_000C65B0(GWork *o, PtclItem *prm, int flag);
static void func_000C6648(GWork *out, Emitter *a, PtclLod *b);
static float func_000C6688(float x);
static void func_000C66D8(GWork *o, float *acc, Emitter *e, float *ext, void *unused, PtclItem *mode, PtclItem *prm);
static void func_000C68E0(GWork *e, Emitter *x, PtclLod *y, PtclItem *p);
static void func_000C6A50(Vec4 *pos, Vec4 *plane, CollisionHit *g);
static void func_000C6A90(Emitter *e, PtclItem *b, PtclLod *c, char *d);
static int func_000C6BF0(PtclLod *d);
static void func_000C6C18(void *out, void *mat, void *dir, PtclLod *c, int view);
static float func_000C6DA0(GWork *p);
static void func_000C6DF0(Emitter *a, PtclItem *b, PtclLod *c);
static void func_000C6EB8(void);
static int func_000C6F08(float *out, GWork *p);
static void func_000C6FA0(PtclItem *p);
static void func_000C7048(char *out, char *in, GWork *p, char *item);
static void func_000C70C0(Sprite *d, float *uv, float *m2);
static void func_000C7360(Emitter *a, PtclLod *b);
static void *func_000C73B8(void *file, int size);

/* The strings ahead of init_particle_manager's in .rodata: the allocation names of func_000C73B8 (".npe data"),
 * recreate_particle_effects and create_particle_effect_lod (EUC-JP "particle", "particle LOD"). */
static const char RO_0011A8C0[] = ".npe\xA5\xC7\xA1\xBC\xA5\xBF";
static const char RO_0011A8D0[] = "\xA5\xD1\xA1\xBC\xA5\xC6\xA5\xA3\xA5\xAF\xA5\xEB";
static const char RO_0011A8E0[] = "\xA5\xD1\xA1\xBC\xA5\xC6\xA5\xA3\xA5\xAF\xA5\xEB" "LOD";

static inline int *dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline int is_same_texture(PtclTexture *p, int tex)
{
    if (p->tex == tex && tex != 0)
        return 1;
    return 0;
}

static inline int is_free_texture(PtclTexture *p)
{
    if (p->tex == 0)
        return 1;
    return 0;
}

int create_particle_texture_and_get_id(PtclTexDef *def)
{
    int tex = dldData(&def->h)[3];
    int i;

    if (tex != 0) {
        for (i = 0; i < 40; i++) {
            if (is_same_texture(&g_ainParticleTextureStore[i], tex) == 1) {
                PtclTexture *q = &g_ainParticleTextureStore[i];
                q->users++;
                return i;
            }
        }
        for (i = 0; i < 40; i++) {
            PtclTexture *p = &g_ainParticleTextureStore[i];
            if (is_free_texture(p) == 1) {
                p->name = def->name;
                p->users = 1;
                p->tex = tex;
                return i;
            }
        }
        __asm__ __volatile__("break 0");
    }
    return -1;
}

static inline void *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != (int *)DldSysUndefSymbol)
        return (void *)(t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3]);
    return 0;
}

void add_particle_segment(int *s)
{
    char vu0Registers[0x400] __attribute__((aligned(16)));
    PtclSegment *ps;
    int i;

    if (s == 0)
        return;
    iosPushVu0RegistersToWork(vu0Registers);
    ps = func_000C53A0();
    ps->name = (char *)s[0];
    ps->id = (int)s;
    ps->count = s[3];
    ps->effects = (PtclEffect *)s[4];
    for (i = 0; i < ps->count; i++) {
        PtclEffect *e = &ps->effects[i];
        int tex = create_particle_texture_and_get_id(dldElem(&e->texture));
        e->lod[0] = func_000C5328(&e->npeFile, tex, (int)s, (int)e);
        e->lod[1] = func_000C5328(&e->subNpeFile, -1, (int)s, (int)e);
    }
    iosPopVu0RegistersFromWork(vu0Registers);
}

static inline int has_tex(PtclTexture *p)
{
    return p->tex != 0;
}

static inline int is_proper_particle_texture_id_inl(unsigned int i)
{
    if (i < 40 && has_tex(&g_ainParticleTextureStore[i]))
        return 1;
    return 0;
}

static inline void quit_particle_texture_user_by_id_inl(unsigned int i)
{
    PtclTexture *texture;

    if (is_proper_particle_texture_id_inl(i) == 1) {
        texture = &g_ainParticleTextureStore[i];
        if (--texture->users <= 0) {
            texture->name = (char *)g_sPtclNullName;
            texture->users = 0;
            texture->tex = 0;
        }
    }
}

static inline void check_free_particle_effect_lod_inl(PtclLod *lod)
{
    int i;

    if (lod == 0)
        return;
    for (i = 0; i < lod->count; i++)
        quit_particle_texture_user_by_id_inl(lod->items[i].x008);
    {
        PtclItem **pp = &lod->items;

        if (*pp) {
            iosFree(*pp);
            *pp = 0;
        }
    }
    iosFree(lod);
}

/* Frees particle segment id: detaches each of its effects from every particle geometry display,
   releases both LODs' textures and work, and clears the segment slot. */
static void func_000BEC80(int id)
{
    int i;
    int j;

    if (id == 0)
        return;
    for (i = 0; i < 50; i++) {
        PtclSegment *seg = &g_ainParticleSegment[i];

        if (seg->id != id)
            continue;
        for (j = 0; j < seg->count; j++) {
            PtclEffect *e = &seg->effects[j];
            void **it;
            void *disp = 0;

            for (it = isysGroupForFirst(B_001499C0, 0); it != 0; it = isysGroupForNext(it, 0)) {
                disp = *it;
                func_000BF688(get_top_emitter_list_from_particle_geodisp(disp), (int)e);
            }
            if (disp != 0)
                isysGroupForExit(disp, 0);
            check_free_particle_effect_lod_inl(e->lod[0]);
            check_free_particle_effect_lod_inl(e->lod[1]);
            e->lod[0] = e->lod[1] = 0;
        }
        seg->effects = 0;
        seg->id = 0;
        seg->count = 0;
        seg->name = (char *)g_sPtclNullName;
        return;
    }
}

static inline void particleGWorkAppend(GWorkList *list, GWork *work)
{
    if (work == 0) {
        return;
    }
    if (list->tail != 0) {
        list->tail->next = work;
    } else {
        list->head = work;
    }
    work->next = 0;
    list->tail = work;
    list->num++;
}

static inline void resetTimer(ParticleTimer *t)
{
    t->accum = t->dt = t->half = 0.0f;
    t->ticks = 0;
}

void init_particle_manager(void)
{
    int i;
    register char **pool asm("$16") = &D_001370CC;

    *pool = malloc_from_root_partition(0x22600,
        "\xA5\xD1\xA1\xBC\xA5\xC6\xA5\xA3\xA5\xAF\xA5\xEB\xA5\xEF\xA1\xBC\xA5\xAF");
    B_001499B0.num = 0;
    B_001499B0.head = 0;
    B_001499B0.tail = 0;
    for (i = 0; i < 800; i++) {
        particleGWorkAppend(&B_001499B0, (GWork *)(*pool + i * 0xB0));
    }
    isysInitGroup(B_001499C0);
    for (i = 0; i < 40; i++) {
        g_ainParticleTextureStore[i].name = (char *)g_sPtclNullName;
        g_ainParticleTextureStore[i].users = 0;
        g_ainParticleTextureStore[i].tex = 0;
    }
    for (i = 0; i < 50; i++) {
        g_ainParticleSegment[i].name = (char *)g_sPtclNullName;
        g_ainParticleSegment[i].id = 0;
        g_ainParticleSegment[i].count = 0;
        g_ainParticleSegment[i].effects = 0;
    }
    resetTimer(&B_001499C8);
    resetTimer(&B_001499D8);
    resetTimer(&B_001499E8);
    func_000C5608();
}

static inline void stepTimer(ParticleTimer *t, float dt)
{
    t->dt = dt;
    t->half = dt * 0.5f * dt;
    t->accum += dt;
    t->ticks = (int)(t->accum * 30.0f);
    t->accum -= (float)t->ticks * 0.033333328f;
}

static const char RO_0011A908[] = "\xA5\xD1\xA1\xBC\xA5\xC6\xA5\xA3\xA5\xAF\xA5\xEB Emitter List";

/* Steps the three frame timers, the camera state and the displays, then every emitter by pass (4..0). */
void doit_particle_manager(int a0, int a1, int a2, int a3, float dt0, float dt1)
{
    void **it;
    int member = 0;
    int pass;
    void **it2;
    int m2;

    D_001370D0 = a0;
    D_001370D4 = a1;
    D_001370DC = a2;
    stepTimer(&B_001499C8, dt0);
    stepTimer(&B_001499D8, 0.033333335f);
    stepTimer(&B_001499E8, dt1);
    func_000BF318(a3);
    for (it = isysGroupForFirst(B_001499C0, 0); it != 0; it = isysGroupForNext(it, 0)) {
        int g;
        member = (int)*it;
        g = member;
        doit_particle_geodisp((void *)member);
        auto_end_check_and_check_free_particle_geodisp(&g);
    }
    if (member != 0)
        isysGroupForExit((void *)member, 0);
    D_001370E4 = 0;
    for (pass = 4; pass >= 0; pass--) {
        m2 = 0;
        for (it2 = isysGroupForFirst(B_001499C0, 0); it2 != 0; it2 = isysGroupForNext(it2, 0)) {
            EmitterNode *e;
            m2 = (int)*it2;
            for (e = *get_top_emitter_list_from_particle_geodisp((void *)m2); e != 0; e = e->next) {
                int *d = (int *)e->effect;
                if (d[10] == pass)
                    {
                    Emitter *b = &e->emitter;
                    b->alive = func_000C5650(b, (PtclLod *)d[18]);
                }
            }
        }
        if (m2 != 0)
            isysGroupForExit((void *)m2, 0);
    }
}

static void func_000BF318(int mode)
{
    union { s128 q; float f[4]; } buf[8];
    char *cam = (char *)iosgluGetCameraContext();
    PtclCameraState *b = (PtclCameraState *)B_00149A00;
    PtclCameraState *b2;
    float *m;
    float zero = 0.0f;
    int *fog;

    iosCopyMatrix(b, cam + 0x1A0);
    b->view[14] = zero;
    b->view[13] = zero;
    b->view[12] = zero;
    iosTransposeMatrix(b, b);
    buf[0].q = *(s128 *)(cam + 0x150);
    buf[0].f[1] = zero;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(buf) : "memory");
    m = b->m40;
    create_original_view_matrix(m, ZeroPoint, buf, &YUnitVector);
    iosTransposeMatrix(m, m);
    b->y88 = b->waterY;
    if (mode == 1) {
        b->water = GetWaterSurfacePositionYExtend(100.0f, -500.0f, &b->waterY, cam + 0x140, D_001370D0, 1.0f, 1);
    } else {
        buf[6].q = *(s128 *)(cam + 0x140);
        buf[6].f[1] = 100.0f;
        buf[7].q = *(s128 *)(cam + 0x140);
        buf[7].f[1] = -500.0f;
        if (ClipCollisionVariableXZSurfaceNoBottomCheck(&buf[1], &buf[6], &buf[7], D_001370D0)) {
            b->water = 1;
            b->waterY = buf[5].f[1];
        } else {
            b->water = 0;
        }
    }
    b2 = (PtclCameraState *)B_00149A00;
    if (b2->water == 0) {
        b2->water = IsWaterSurfaceExistAround(&b2->waterY, cam + 0x140, D_001370D0, 50.0f, 1.0f);
        if (b2->water == 0)
            b2->waterY = -10000.0f;
    }
    b2 = (PtclCameraState *)B_00149A00;
    b2->depth = b2->waterY - b2->y88;
    fog = getFogUnderWater();
    if (*fog)
        b2->underWater = 1;
    else
        b2->underWater = 0;
}

static inline int particleGWorkRemove(GWorkList *list, GWork *work)
{
    GWork *prev;
    GWork *cur;
    GWork *head;

    head = list->head;
    if (head != 0) {
        cur = head;
        prev = 0;
        do {
            if (cur == work) {
                if (prev != 0) {
                    prev->next = work->next;
                }
                if (list->head == work) {
                    list->head = work->next;
                }
                if (list->tail == work) {
                    list->tail = prev;
                }
                list->num--;
                return 1;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != 0);
    }
    return 0;
}

static inline void releaseEmitter(Emitter *e)
{
    GWork *work;
    GWorkList *works;

    if (e == 0) {
        return;
    }
    e->ended = 1;
    if (e->callbackOn == 1 && e->callback != 0) {
        e->callback(e->callbackArg);
    }
    works = &e->works;
    while (works->head != 0) {
        work = works->head;
        particleGWorkRemove(works, work);
        particleGWorkAppend(&B_001499B0, work);
    }
    if (CheckCollisionFinderAlive(e->finder)) {
        ReleaseCollisionFinder(e->finder);
    }
}

static void func_000BF528(EmitterNode **list)
{
    EmitterNode *node;
    EmitterNode *next;

    node = *list;
    while (node != 0) {
        next = node->next;
        releaseEmitter(&node->emitter);
        iosFree(node);
        node = next;
    }
    *list = 0;
}

static inline void removeNode(EmitterNode **list, EmitterNode **pp, EmitterNode *prev)
{
    if (prev != 0) {
        prev->next = (*pp)->next;
    } else {
        *list = (*pp)->next;
    }
    releaseEmitter(&(*pp)->emitter);
    iosFree(*pp);
    *pp = prev;
}

/* Removes and frees every emitter node of the given effect. */
static void func_000BF688(EmitterNode **list, int key)
{
    EmitterNode *prev = 0;
    EmitterNode *cur = *list;

    while (cur != 0) {
        if ((int)cur->effect == key)
            removeNode(list, &cur, prev);
        if (cur == 0) {
            prev = 0;
            cur = *list;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}

static inline void releaseEmitterKnownOne(Emitter *e, int one)
{
    GWork *work;
    GWorkList *works;

    if (e == 0) {
        return;
    }
    e->ended = one;
    if (e->callbackOn == one && e->callback != 0) {
        e->callback(e->callbackArg);
    }
    works = &e->works;
    while (works->head != 0) {
        work = works->head;
        particleGWorkRemove(works, work);
        particleGWorkAppend(&B_001499B0, work);
    }
    if (CheckCollisionFinderAlive(e->finder)) {
        ReleaseCollisionFinder(e->finder);
    }
}

static inline void removeNodeKnownOne(EmitterNode **list, EmitterNode **pp, EmitterNode *prev, int one)
{
    if (prev != 0) {
        prev->next = (*pp)->next;
    } else {
        *list = (*pp)->next;
    }
    releaseEmitterKnownOne(&(*pp)->emitter, one);
    iosFree(*pp);
    *pp = prev;
}

static void func_000BF850(EmitterNode **list)
{
    EmitterNode *prev;
    EmitterNode *cur;
    int one;

    prev = 0;
    cur = *list;
    if (cur != 0) {
        one = 1;
        do {
            if (func_000C0380(&cur->emitter, cur->effect->lod[0], (int)cur->effect->lod[1]) == one) {
                removeNodeKnownOne(list, &cur, prev, one);
            }
            {
                register EmitterNode *n asm("a0");
                if (cur == 0) {
                    prev = 0;
                    n = *list;
                    cur = n;
                } else {
                    prev = cur;
                    n = cur->next;
                    cur = n;
                }
            }

        } while (cur != 0);
    }
}

/* Draws an emitter node chain: picks the display layer, then draws runs of nodes of one priority, depth sorted. */
static void func_000BFA28(EmitterNode *node, void *mtx, void *pos)
{
    PtclLod *ctx;
    PtclItem *res;
    unsigned int k;
    int layer;
    EmitterNode *start;
    int n;
    int i;

    if (node == 0) {
        return;
    }
    ctx = node->effect->lod[0];
    res = &ctx->items[node->emitter.lod];
    layer = 0xB;
    if (ctx->xC0 == 1 && B_00149A90 == 0) {
        return;
    }
    if (ctx->xC0 == 2 && B_00149A90 == 1) {
        return;
    }
    if (res->type == 4) {
        layer = 0x13;
    } else {
        k = ctx->xC4;
        if (B_00149A90 == 0) {
            if (k == 0) {
                layer = 0x12;
            }
        } else {
            switch (k) {
            case 0:
                break;
            case 1:
                layer = 0x12;
                break;
            case 2:
                layer = 0x16;
                break;
            }
        }
    }
    if (layer == 0x12) {
        modelResetSurface(0x12);
    }
    iosDlPushLayer(layer);
    do {
        start = node;
        n = 0;
        do {
            node = node->next;
            n++;
        } while (node != 0 && node->effect->prio == start->effect->prio);
        if (n < 2) {
            func_000C5C40(start, (int)mtx, (int)pos);
        } else {
            EmitterNode *arr[n];
            EmitterNode *q;

            q = start;
            for (i = 0; i < n; i++) {
                arr[i] = q;
                q = q->next;
            }
            qsort(arr, n, 4, T_000C5C18);
            for (i = 0; i < n; i++) {
                func_000C5C40(arr[i], (int)mtx, (int)pos);
            }
        }
    } while (node != 0);
    iosDlPopLayer();
}

static inline void axisX(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void axisY(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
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
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void axisZ(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void scaleXYZ(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static void func_000BFC68(Emitter *e, PtclLod *a1, int a2)
{
    e->oldPos.q = e->pos.q;
    e->oldQuat.q = e->quat.q;
    e->oldDir.q = e->dir.q;
    if (e->follow == 1) {
        GetGeometryPointerPosition(&e->pos, e->geometry);
        if (func_000C5DF0(a1) == 1)
            GetQuaternionByAxisDirZY(&e->quat, &YUnitVector, &ZUnitVector);
        else
            GetGeometryPointerQuaternion(&e->quat, e->geometry);
        switch ((unsigned int)e->axis) {
        case 0:
            axisX(&e->dir, &e->quat);
            break;
        case 1:
            axisY(&e->dir, &e->quat);
            break;
        case 2:
            axisZ(&e->dir, &e->quat);
            break;
        case 3:
            axisX(&e->dir, &e->quat);
            scaleXYZ(&e->dir, -1.0f);
            break;
        case 4:
            axisY(&e->dir, &e->quat);
            scaleXYZ(&e->dir, -1.0f);
            break;
        case 5:
        default:
            axisZ(&e->dir, &e->quat);
            scaleXYZ(&e->dir, -1.0f);
            break;
        }
    }
    if (a2 == 1) {
        e->oldPos.q = e->pos.q;
        e->oldQuat.q = e->quat.q;
        e->oldDir.q = e->dir.q;
    }
}

static inline void quatMatrix(void *dst0, void *q0, void *t0)
{
    register void *dst asm("$4") = dst0;
    register void *q asm("$6") = q0;
    register void *t asm("$5") = t0;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
}

static inline void mulMatrix(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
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
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Emitter visibility clip: a sphere (clip type 1) or an oriented box (type 2) against the camera. */
static int func_000BFF48(Emitter *e, PtclLod *shape)
{
    Vec4 center;
    Vec4 tmp;
    int ret = 0;

    vu0_scale3(&tmp, &e->dir, shape->clipOffset);
    vu0_add3(&center, &e->pos, &tmp);
    if (shape->clipType == 1) {
        center.f[3] = shape->clipSize;
        if (clipBySphere(&center))
            ret = 1;
    } else if (shape->clipType == 2) {
        PtclLod *s = shape;
        Vec lo = { -s->clipSize * 0.5f, -s->clipSizeY * 0.5f, -s->clipSizeZ * 0.5f, 0.0f };
        Vec hi = { s->clipSize * 0.5f, s->clipSizeY * 0.5f, s->clipSizeZ * 0.5f, 0.0f };
        struct { Vec4 r[4]; } m;
        Vec4 m2[4];

        quatMatrix(&m, &e->quat, &center);
        m.r[3].f[3] = 1.0f;
        mulMatrix(m2, iosgluGetCameraContext() + 0x5A0, &m);
        ret = clipByMinMaxCube(&lo, &hi, m2) != 0;
    }
    return ret;
}

static void func_000C0178(Emitter *obj, PtclLod *prm, PtclItem *a2, Vec4 *v, float *m0)
{
    register float *m __asm__("$12") = m0;
    Col c;
    int f;
    float *p;
    int i;

    if (obj->lit != 0) {
        return;
    }
    {
    static const Col init = { { 1.0f, 1.0f, 1.0f, 1.0f } };
    c = init;
    }
    f = 0;
    switch ((unsigned int)prm->x64) {
    case 1:
        c.q = v[3].q;
        f = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c.f), "r"(&v[0]), "r"(&v[1]) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c.f), "r"(c.f), "r"(&v[2]) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c.f), "r"(c.f), "r"(0.33333334f) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c.f), "r"(c.f), "r"(&v[3]) : "memory");
        f = 1;
        break;
    default:
        obj->color.q = All1Vector.q;
        break;
    }
    if (f == 1) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c.f), "r"(c.f), "r"(prm->x6C) : "memory");
        p = c.f;
        for (i = 0; i < 3; i++, p++) {
            if (*p < 0.0f) {
                *p = 0.0f;
            } else if (1.0f < *p) {
                *p = 1.0f;
            }
        }
        __asm__ __volatile__("mfc1 $8, %2\n"
                             "qmtc2.ni $8, vf7\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%3)\n"
                             "vsubx.w vf8, vf0, vf7x\n"
                             "vmulax.xyz ACC, vf5, vf7x\n"
                             "vmaddw.xyz vf5, vf6, vf8w\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             : : "r"(c.f), "r"(&obj->color), "f"(prm->x68), "r"(&All1Vector) : "$8", "memory");
    }
    obj->x80.q = v[3].q;
    if (prm->xB0 == 1 || a2->x164 == 2) {
        obj->x90.f[0] = m[0];
        obj->x90.f[1] = m[4];
        obj->x90.f[2] = m[8];
        obj->x90.f[3] = 0.0f;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "qmtc2.ni %2, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&obj->x90), "r"(&obj->x90), "r"(-1.0f) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&obj->x90) : "memory");
    }
    obj->lit = 1;
}

static inline float distanceXYZ(void *a, void *b)
{
    float len;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(a), "r"(b) : "$2");
    return len;
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static int func_000C0380(Emitter *e, PtclLod *p, int arg)
{
    char blend[0x160]; /* the blended parameters, read as a PtclItem */
    Vec4 d;
    Vec4 *dp;
    PtclItem *s;
    int flag;

    if (e != 0) {
    flag = 1;
    if (strcmp(p->sheet->name, "PAUSE_START") == 0 ||
        strcmp(p->sheet->name, "PAUSE_END") == 0) {
        D_001370D8 = &B_001499E8;
    } else if (func_000C5E00(p) == flag) {
        D_001370D8 = &B_001499D8;
    } else {
        D_001370D8 = &B_001499C8;
    }
    e->alive = 0;
    func_000BFC68(e, p, 0);
    e->distance = distanceXYZ(&e->pos, iosgluGetCameraContext() + 0x140);
    {
        char *c = iosgluGetCameraContext();
        dp = &d;
        vu0_sub3(dp, &e->pos, c + 0x140);
    }
    e->depth = ABS(vu0_dot3(dp, iosgluGetCameraContext() + 0x150));
    func_000C5E40(e, p);
    func_000C5EC0(e, p);
    s = &p->items[e->lod];
    if (p->xCC == 1) {
        switch ((unsigned int)s->x15C) {
        case 1:
            e->lower = s->x0B4;
            break;
        case 0:
            e->lower = 10000000.0f;
            break;
        case 2:
            e->lower = s->x0B4 + e->pos.f[1];
            break;
        default:
            e->lower = s->x0B4 + e->waterY;
            break;
        }
        switch ((unsigned int)s->x160) {
        case 1:
            e->upper = s->x140;
            break;
        case 0:
            e->upper = -10000000.0f;
            break;
        case 2:
            e->upper = s->x140 + e->pos.f[1];
            break;
        default:
            e->upper = s->x140 + e->waterY;
            break;
        }
    }
    flag = e->generate != 0;
    func_000C5FA0(e, p, s);
    get_particle_parameter_blend_doit(blend, (char *)p, arg, e->lod, e->blendRatio);
    return func_000C0698(e, p, s, (PtclItem *)blend, flag);
    }
    return 0;
}

static inline void quatRotation(void *dst, void *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatTranslationMatrix(void *dst, void *q, void *t)
{
    quatRotation(dst, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
}

static inline void matInverse(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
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
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
}

static inline GWork *particleGWorkGet(GWorkList *list)
{
    GWork *work = B_001499B0.head;

    if (work != 0) {
        if (particleGWorkRemove(&B_001499B0, work)) {
            particleGWorkAppend(list, work);
            return work;
        }
    }
    return 0;
}

/* Updates every particle of an emitter; returns how many are still alive. */
static inline int updateParticles(Emitter *e, PtclLod *p, PtclItem *s, PtclItem *prm, Move *move)
{
    int n = e->works.num;
    GWork *work = e->works.head;
    int alive = 0;
    int i;

    for (i = 0; i < n; i++) {
        GWork *next = work->next;

        if (work->life != 0.0f)
        {
            if (func_000C17C8(work, e, p, s, prm, move) == 0)
                alive++;
        }
        work = next;
    }
    return alive;
}

/* One frame of a particle emitter: how far it moved or turned, its wind, its live particles, then
   the new particles its rate allows. Returns 1 once a finished emitter has no particles left. */
static int func_000C0698(Emitter *e, PtclLod *p, PtclItem *s, PtclItem *prm, int flag)
{
    Vec4 scale;
    Move move;
    float rate;
    int i;

    vu0_scale3(&scale, &e->dir, *(float *)&prm->x004);
    if (s->mode == 1 || s->mode == 3) {
        vu0_sub3(&move.vel, &e->pos, &e->oldPos);
        if (func_000C5DF0(p) == 1)
            move.vel.f[1] = 0.0f;
    }
    if (s->mode == 2 || s->mode == 3) {
        if (e->oldQuat.f[0] != e->quat.f[0] || e->oldQuat.f[1] != e->quat.f[1]
            || e->oldQuat.f[2] != e->quat.f[2] || e->oldQuat.f[3] != e->quat.f[3]) {
            Vec4 a[4];
            Vec4 b[4];
            Vec4 inv[4];

            quatTranslationMatrix(a, &e->oldQuat, &e->oldPos);
            quatTranslationMatrix(b, &e->quat, &e->oldPos);
            matInverse(inv, a);
            matMul(move.mtx, b, inv);
            matMul(move.mtx, inv, move.mtx);
            matMul(move.mtx, a, move.mtx);
        } else {
            iosUnitMatrix(move.mtx);
        }
    }
    if (prm->x04C == 0.0f && prm->x154 == 0.0f)
        e->x00.q = ZeroVector.q;
    else
        e->x00.q = GetWindVector(0, &e->pos)->q;
    /* Lengthen e's live range by two instructions, which gives it $s1 as in the Original. */
    __asm__("");
    __asm__("");
    func_000C6170(e, s);
    if (e->ended == 1) {
        if (updateParticles(e, p, s, prm, &move))
            goto zero;
        return 1;
    }
    rate = 0.0f;
    if (flag == 1) {
        rate = (*(float *)&prm->x010 + *(float *)&prm->blendFunc * iosGetRandom()) * D_001370D8->dt;
        e->x11C += rate - (int)rate;
        if (e->x11C >= 1.0f) {
            e->x11C -= 1.0f;
            rate += 1.0f;
        }
        if (e->x190 == 1 && rate < 1.0f) {
            e->x11C = 0.0f;
            rate = 1.0f;
        }
        e->x190 = 0;
    } else {
        e->x11C = 0.0f;
    }
    if (s->x010 == 0) {
        updateParticles(e, p, s, prm, &move);
        if (flag == 1) {
            int n = p->maxParticles - e->works.num;

            for (i = 0; i < n; i++) {
                if (rate >= 1.0f) {
                    GWork *work = particleGWorkGet(&e->works);

                    if (work != 0)
                        func_000C0F18(work, (char *)&scale, e, p, s, prm);
                    e->count++;
                    rate -= 1.0f;
                } else {
                    break;
                }
            }
        }
        if (e->count >= prm->x008) {
            e->ended = 1;
            e->follow = 0;
        }
    } else {
        updateParticles(e, p, s, prm, &move);
        if (flag == 1) {
            int n = p->maxParticles - e->works.num;

            for (i = 0; i < n; i++) {
                if (rate >= 1.0f) {
                    GWork *work = particleGWorkGet(&e->works);

                    if (work != 0)
                        func_000C0F18(work, (char *)&scale, e, p, s, prm);
                    rate -= 1.0f;
                } else {
                    break;
                }
            }
        }
    }
zero:
    return 0;
}

/* The a0-a3 clobbers put the blend factor in t0, as in the Original. */
static inline void lerpXYZ(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(t) : "memory", "a0", "a1", "a2", "a3");
}

static inline int isFar(PtclLod *ctx)
{
    int n = ctx->tiles < 2;
    return n == 0;
}

static void func_000C0F18(GWork *p, char *pos, Emitter *e, PtclLod *ctx, PtclItem *res, PtclItem *prm)
{
    Vec4 dir;
    Vec4 rv;
    float speed;
    int far;

    speed = 0.0f;
    p->life = prm->x018 + prm->x01C * iosGetRandom();
    p->age = 0.0f;
    if (res->mode == 1 || res->mode == 3) {
        p->pos.q = e->pos.q;
        p->x48 = ctx->xA4 + iosGetRandom() * ctx->xA8;
    } else {
        lerpXYZ(p, &e->pos, &e->oldPos, iosGetRandom());
        p->x48 = 0.0f;
    }
    p->pos.f[1] += *(float *)&prm->mode;
    vu0_add3(p, p, pos);
    if (res->x0B8 != 0) {
        rv.f[0] = prm->x124 + iosGetRandom() * prm->x0C0;
        rv.f[1] = prm->x128 + iosGetRandom() * prm->x0C4;
        rv.f[2] = prm->x12C + iosGetRandom() * *(float *)&prm->x0C8;
        rv.f[3] = 0.0f;
        if (iosGetRandom() <= 0.5f) rv.f[0] = -rv.f[0];
        if (iosGetRandom() <= 0.5f) rv.f[1] = -rv.f[1];
        if (iosGetRandom() <= 0.5f) rv.f[2] = -rv.f[2];
        vu0_add3(p, p, &rv);
    }
    func_000C6450(p, &dir, &speed, e, (int)res, prm);
    p->x88 = prm->x04C + iosGetRandom() * prm->x154;
    p->x8C = prm->x050 + iosGetRandom() * prm->x158;
    p->x54 = prm->x110 + prm->x114 * iosGetRandom();
    p->fadeIn = prm->x020 + prm->x024 * iosGetRandom();
    p->fadeOut = p->life - (prm->x028 + prm->x02C * iosGetRandom());
    p->fadeInRate = 1.0f / p->fadeIn;
    p->fadeOutRate = 1.0f / (p->life - p->fadeOut);
    p->size = prm->x054 + prm->x058 * iosGetRandom();
    p->sizeVel = prm->x05C + prm->x060 * iosGetRandom();
    p->x68 = prm->x078 + prm->x07C * iosGetRandom();
    p->x6C = prm->x080 + prm->x084 * iosGetRandom();
    p->x70 = prm->x090 + prm->x094 * iosGetRandom();
    p->x74 = prm->x098 + prm->x09C * iosGetRandom();
    p->x78 = prm->x0A8 + prm->x0AC * iosGetRandom();
    p->x7C = prm->x0B0 + prm->x0B4 * iosGetRandom();
    if (res->x0C8 == 0) {
        p->x80 = 0.0f;
    } else {
        p->x80 = prm->x0CC + prm->x0D0 * iosGetRandom();
        if (res->x0C8 == 2 && 0.5f <= iosGetRandom()) p->x80 = -p->x80;
    }
    p->x84 = 0.0f;
    far = isFar(ctx);
    if (far == 1) {
        p->frameVel = ctx->x90 + iosGetRandom() * ctx->x94;
        if (ctx->x88 == 1 && 0.5f <= iosGetRandom()) p->frameVel = -p->frameVel;
        if (ctx->x84 == 1) {
            p->frame = iosGetRandom() * ctx->frames;
        } else if (0.0f <= p->frameVel) {
            p->frame = 0.0f;
        } else {
            p->frame = ctx->frames - 0.01f;
        }
    } else {
        p->frame = 0.0f;
        p->frameVel = 0.0f;
    }
    if (res->type == 0) {
        p->angle = 0.0f;
        p->angleVel = 0.0f;
        p->xA0 = 0.0f;
        __asm__ __volatile__("break 0");
    } else if (res->type == 1 || res->type == 4) {
        if (res->x164 == 1) {
            p->angle = iosGetRandom() * 6.2831850052f;
        } else if (res->x164 == 0) {
            p->angle = prm->x148;
        } else {
            p->angle = e->x194;
        }
        p->angleVel = prm->x0DC + prm->x0E0 * iosGetRandom();
        p->xA0 = 1.0f;
        if (iosGetRandom() <= 0.5f) {
            p->angleVel = -p->angleVel;
            p->xA0 = -p->xA0;
        }
        if (res->type == 1) {
            if (res->x18C == 1) {
                p->x30.f[0] = iosGetRandom() - 0.5f;
                p->x30.f[1] = iosGetRandom() - 0.5f;
                p->x30.f[2] = iosGetRandom() - 0.5f;
                p->x30.f[3] = 0.0f;
                vu0_normalize3(&p->x30, &p->x30);
            } else {
                p->x30.q = ZUnitVector.q;
            }
        } else if (res->type == 4) {
            func_000C65B0(p, prm, 1);
        } else {
            __asm__ __volatile__("break 0");
        }
    } else if (res->type == 2) {
        p->angle = prm->x0F8 + prm->x0FC * iosGetRandom();
        p->angleVel = prm->x100 + *(float *)&prm->x104 * iosGetRandom();
        p->xA0 = 0.0f;
        if (speed < 0.0f ? speed < -0.005f : 0.005f < speed) {
            p->x30.q = p->vel.q;
        } else {
            vu0_scale3(&p->x30, &dir, 0.005f);
        }
    } else if (res->type == 3) {
        p->angle = p->pos.f[0];
        p->angleVel = p->pos.f[1];
        p->xA0 = p->pos.f[2];
    }
    *(float *)&p->hit = 0.0f;
    func_000C1638(p, ctx);
    func_000C6648(p, e, ctx);
}

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
        ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

/* ClipCollisionDirect takes its vector by value; the damage-letter vector reuses the initializer's stack slot. */
static void func_000C1638(GWork *a0, PtclLod *a1)
{
    char out[0x50];

    if (D_001370DC != 0) {
        if (a1->sheet != 0) {
            if (dldElement((int *)&a1->sheet->damage) != 0) {
                V4 v = { a0->angle, a0->angleVel, a0->xA0, 1.0f };
                if (ClipCollisionDirect(out, *(int *)(GetLayoutClass(D_001370DC) + 0x134), v, D_001370D4) == 0) {
                    Vec4 w;
                    w.q = a0->pos.q;
                    w.f[3] = a0->size;
                    SendDamageLetter(0, info[2], dldElement((int *)&a1->sheet->damage), &w);
                }
            }
        }
    }
}

static inline void xformXYZW(void *v, void *m)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

/* Steps one particle; returns 1 when it has been freed. */
static int func_000C17C8(GWork *p, Emitter *e, PtclLod *ctx, PtclItem *res, PtclItem *prm, Move *mtx)
{
    Step l;
    Step *s;
    float k;

    p->age += D_001370D8->dt;
    if (p->life < p->age) {
        p->life = 0.0f;
        __asm__("");
        if (p != 0 && particleGWorkRemove(&e->works, (GWork *)p))
            particleGWorkAppend(&B_001499B0, (GWork *)p);
        return 1;
    }
    if (res->mode == 2 || res->mode == 3) {
        xformXYZW(p, mtx->mtx);
        xformXYZW(&p->vel, mtx->mtx);
        xformXYZW(&p->x20, mtx->mtx);
        if (res->type == 2)
            xformXYZW(&p->x30, mtx->mtx);
    }
    s = &l;
    if (prm->x040 <= 0.0f) {
        s->v.q = p->x20.q;
        s->s = prm->x03C;
    } else if (p->age < prm->x040) {
        vu0_scale3(s, &p->x20, prm->x038);
        s->s = prm->x03C;
    } else {
        vu0_scale3(s, &p->x20, prm->x044);
        s->s = prm->x048;
    }
    if (prm->x06C <= 0.0f || p->age < prm->x06C) {
        s->a = prm->x064;
        s->b = prm->x068;
    } else {
        s->a = prm->x070;
        s->b = prm->x074;
    }
    if (prm->x0EC <= 0.0f || p->age < prm->x0EC) {
        s->c = p->xA0 * prm->x0E4;
        s->d = prm->x0E8;
    } else {
        s->c = p->xA0 * prm->x0F0;
        s->d = prm->x0F4;
    }
    p->size += p->sizeVel * D_001370D8->dt;
    if (p->size < 0.0f)
        p->size = 0.0f;
    p->sizeVel += l.a * D_001370D8->dt;
    p->sizeVel *= func_000C6688(l.b);
    if (func_000C1FF0(p, e, ctx, res, prm, mtx, &l) == 1)
        return 1;
    p->vel.f[0] += l.v.f[0] * D_001370D8->dt;
    p->vel.f[1] += (l.v.f[1] - p->x8C) * D_001370D8->dt;
    p->vel.f[2] += l.v.f[2] * D_001370D8->dt;
    k = func_000C6688(l.s);
    if (k != 1.0f)
        vu0_scale3(&p->vel, &p->vel, k);
    p->x68 += p->x6C * D_001370D8->dt;
    if (p->x68 < 0.0f)
        p->x68 = 0.0f;
    if (p->x68 > 1.0f)
        p->x68 = 1.0f;
    p->x6C += prm->x088 * D_001370D8->dt;
    p->x6C *= func_000C6688(prm->x08C);
    p->x70 += p->x74 * D_001370D8->dt;
    if (p->x70 < 0.0f)
        p->x70 = 0.0f;
    if (p->x70 > 1.0f)
        p->x70 = 1.0f;
    p->x74 += prm->x0A0 * D_001370D8->dt;
    p->x74 *= func_000C6688(prm->x0A4);
    p->x78 += p->x7C * D_001370D8->dt;
    if (p->x78 < 0.0f)
        p->x78 = 0.0f;
    if (p->x78 > 1.0f)
        p->x78 = 1.0f;
    p->x7C += *(float *)&prm->x0B8 * D_001370D8->dt;
    p->x7C *= func_000C6688(prm->x0BC);
    if (isFar(ctx) == 1 && p->age >= ctx->xA0) {
        p->frame += p->frameVel * D_001370D8->dt;
        if (ctx->frames <= p->frame) {
            if (ctx->x8C == 1)
                p->frame -= ctx->frames;
            else
                p->frame = ctx->frames - 0.01f;
        } else if (p->frame < 0.0f) {
            if (ctx->x8C == 1)
                p->frame += ctx->frames;
            else
                p->frame = 0.0f;
        }
        if (ctx->x88 == 0 || 0.0f <= p->frameVel)
            p->frameVel += ctx->x98 * D_001370D8->dt;
        else
            p->frameVel -= ctx->x98 * D_001370D8->dt;
        p->frameVel *= func_000C6688(ctx->x9C);
    }
    if (res->type == 0) {
        __asm__ __volatile__("break 0");
    } else if (res->type == 1 || res->type == 4) {
        p->angle += p->angleVel * D_001370D8->dt;
        p->angleVel += l.c * D_001370D8->dt;
        p->angleVel *= func_000C6688(l.d);
        if (res->type == 4 && res->x174 != 0 && 0.0f < D_001370D8->dt) {
            p->x30.f[0] = prm->x14C + prm->x150 * iosGetRandom();
            p->x30.f[1] = prm->x14C + prm->x150 * iosGetRandom();
            p->x30.f[3] = 0.0f;
            p->x30.f[2] = 0.0f;
        }
    } else if (res->type == 2) {
        p->angle += p->angleVel * D_001370D8->dt;
        if (p->angle < 0.001f)
            p->angle = 0.001f;
        p->angleVel += prm->x108 * D_001370D8->dt;
        p->angleVel *= func_000C6688(*(float *)&prm->x10C);
    }
    func_000C1638(p, ctx);
    if (ctx->xC8 != 1) {
        if (ctx->xC8 == 0)
            return 0;
        if (ctx->xC8 == 2)
            p->pos.f[1] += B_00149A8C;
    }
    return 0;
}

static inline void particleGWorkAppendNonNull(GWorkList *list, GWork *work)
{
    if (list->tail != 0) {
        list->tail->next = work;
    } else {
        list->head = work;
    }
    work->next = 0;
    list->tail = work;
    list->num++;
}

/* Moves a particle, handles its collision hit (reflect, or return it to the free list) and applies jitter. */
static int func_000C1FF0(GWork *w, Emitter *e, PtclLod *y, PtclItem *cfg, PtclItem *p, void *ext, void *acc)
{
    if (cfg->x104 == 0) {
        func_000C66D8(w, acc, e, ext, y, cfg, p);
    } else {
        Vec4 old;
        Vec4 pos;
        Vec4 pl;
        int r;

        old.q = w->pos.q;
        func_000C66D8(w, acc, e, ext, y, cfg, p);
        if (w->hit == 0) {
            r = func_000C2360(&pos, &pl, e, &old, w, cfg);
            if (r == 1) {
                float f20, f21;
                w->hit = r;
                if (cfg->x16C == r) {
                    *(int *)&w->life = 0;
                    if (particleGWorkRemove(&e->works, (GWork *)w))
                        particleGWorkAppendNonNull(&B_001499B0, (GWork *)w);
                    return 1;
                }
                f20 = *(float *)&p->x11C;
                f21 = p->x120;
                w->pos.q = pos.q;
                if (cfg->type == 2) {
                    if ((f20 < 0.0f) ? (-0.0001f < f20) : (f20 < 0.0001f)) {
                        if (0.0f <= f20)
                            f20 = 0.0001f;
                        else
                            f20 = -0.0001f;
                    }
                }
                iosGetReflectVector(&w->vel, &w->vel, &pl);
                vu0_scale3(&w->vel, &w->vel, f20);
                iosGetReflectVector(&w->x20, &w->x20, &pl);
                vu0_scale3(&w->x20, &w->x20, f21);
                if (cfg->type == 2) {
                    w->xA0 = w->age;
                    w->x30.q = w->vel.q;
                }
            }
        }
    }
    if (cfg->x11C != 0 && 0.0f < D_001370D8->dt) {
        float h = p->x118 * 0.5f;
        w->pos.f[0] += iosGetRandom() * p->x118 - h;
        w->pos.f[1] += iosGetRandom() * p->x118 - h;
        w->pos.f[2] += iosGetRandom() * p->x118 - h;
    }
    func_000C68E0(w, e, y, p);
    return 0;
}

/* Finds a particle's collision hit by its item's collision mode; returns the hit position and plane. */
static int func_000C2360(Vec4 *pos, Vec4 *plane, Emitter *obj, void *from, void *to, PtclItem *cfg)
{
    char buf[0x50];
    int hit = 0;
    int mode = cfg->x104;

    if (mode == 1) {
        hit = ClipCollisionFinder(buf, from, to, obj->finder);
        if (hit == 1)
            func_000C6A50(pos, plane, (CollisionHit *)buf);
    } else if (mode == 2) {
        float r = cfg->x124;
        if (obj->rayHit == 1) {
            Vec4 cross;
            if (GetCrossPositionPlaneLine(&cross, &obj->planeNormal, from, to) == 1 &&
                (r <= 0.0f || vu0_distSq(&cross, &obj->planePos) <= r * r)) {
                pos->q = cross.q;
                plane->q = obj->planeNormal.q;
                plane->f[3] = 0.0f;
                if (*(void **)(&obj->sheet)) {
                    func_000C2520(pos, plane, *(void **)(&obj->sheet));
                    *(void **)(&obj->sheet) = 0;
                }
                hit = 1;
            }
        }
    } else {
        char *w = buf;
        hit = ClipCollisionDirectCallBack(w, from, to, D_001370D4, 0, 0, 0, CollisionPlaneJudgeCallbackParticle, 0);
        if (hit == 1) {
            func_000C6A50(pos, plane, (CollisionHit *)w);
            func_000C2520(pos, plane, *(void **)(&obj->sheet));
        }
    }
    return hit;
}

static inline void *resourceData(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
        ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void bootEffect(Geom *g, unsigned int *h)
{
    boot_particle_emitter_extend(get_particle_effect_id_from_sheet((int)resourceData(h)), (int)g, 0, 0, 0);
}

static void func_000C2520(void *pos, void *dir, PtclEffect *def)
{
    struct { Quat q; Geom g; } l;

    if (def != 0) {
        GetQuaternionFromDir(&l.q, &ZUnitVector, dir, 1);
        SetGeometryPointerGlobalState(&l.g, &l.q, pos);
        bootEffect(&l.g, &def->x38[0]);
        bootEffect(&l.g, &def->x38[1]);
        bootEffect(&l.g, &def->x38[2]);
    }
}

/* spimdisasm splits this at func_000C2930; this function covers both. */
void disp_particle_emitter(Emitter *e, PtclLod *b, void *c)
{
    float m[16];
    char *base;
    PtclItem *p;
    int type;

    if (e->alive != 1)
        return;
    base = *(char **)(&b->items);
    p = (PtclItem *)(base + e->lod * 0x1BC);
    type = p->type;
    if (type != 4) {
        texTransRequest(g_ainParticleTextureStore[*(int *)(base + 8)].tex, 0, 0);
        type = p->type;
    }
    if (type == 0) {
        __asm__ __volatile__("break 0");
        return;
    }
    if (type == 1) {
        if (p->x18C == 0) {
            if (b->xB0 == 1) {
                func_000C36B0(e, p, b);
            } else {
                int k = b->tiles < 2;
                /* keeps k opaque so == 0 is sltiu, not xori */
                __asm__("" : "+r"(k));
                if ((k == 0) == type) {
                get_world_matrixSR(m, &e->dir, b, (void *)1);
                func_000C3438(e, p, b, m);
            } else {
                int r = func_000C6BF0(b);
                if (r == 1)
                    get_world_matrixSR(m, &e->dir, b, (void *)0);
                else
                    get_world_matrixSR(m, &e->dir, b, (void *)1);
                func_000C2968(e, p, b, r, (int)m);
            }
            }
        } else {
            get_world_matrixSR(m, &e->dir, b, (void *)0);
            func_000C6A90(e, p, b, (char *)m);
        }
    } else if (type == 2) {
        if (b->xB0 == 1)
            func_000C39B0(e, p, b);
        else
            func_000C2C10(e, p, b);
    } else if (type == 3) {
    } else if (type == 4) {
        float blend[4];
        {
            float *bq = blend;

            __asm__("" : "+r"(bq));
            ((void (*)(float *, void *, void *, float, int))get_particle_parameter_blend_disp)(bq, b, c, e->blendRatio,
                                                                                                e->lod);
        }
        get_world_matrixSR(m, &e->dir, b, (void *)1);
        func_000C2F88(e, p, b, blend, (Matrix *)m);
    }
}

static inline void buildPackets(PtclItem *a1, PtclLod *a2, void *a3, int type)
{
    if (type == 7) {
        UV t;
        UV uv;
        float u = a2->uStep;
        float v = a2->vStep;
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(a1->blendFunc, 1.0f, 1.0f);
        ptclmanBuildEnvPacket(&t, 7, a3, 0, 0, 1.0f - a2->x24);
    } else {
        UV t;
        UV uv;
        float u = a2->u;
        float v = a2->v;
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(a1->blendFunc, u, v);
        ptclmanBuildEnvPacket(&t, type, a3, 0, 0, 1.0f - a2->x24);
    }
}

/* Display list of the animated quads; buildPackets is func_000C3438's with the mode 7 arm first. */
static void func_000C2968(Emitter *a0, PtclItem *a1, PtclLod *a2, unsigned a3, int a4)
{
    PtclVtx *dl;
    PtclVtx *p;
    GWork *src;
    char *p2;
    int n;
    unsigned i;

    dl = (PtclVtx *)ptclDisplayListGet(a2->maxParticles);
    if (dl != 0) {
        i = 0;
        src = a0->works.head;
        n = 0;
        if ((unsigned int)a0->works.num != 0) {
            p2 = (char *)&dl->x20;
            p = (PtclVtx *)dl;
            do {
                if (src->life != 0.0f) {
                    p->pos.q = src->pos.q;
                    p->pos.f[3] = a0->size * src->size;
                    p->color[0] = a0->color.f[0] * src->x68;
                    p->color[1] = a0->color.f[1] * src->x70;
                    p->color[2] = a0->color.f[2] * src->x78;
                    p->color[3] = a0->alpha * src->x54 * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p->color) : "memory");
                    iosGetSinCosf(p2, src->angle + 0.78539816f);
                    p++;
                    p2 += 0x30;
                    n++;
                }
                i++;
                src = src->next;
            } while (i < (unsigned int)a0->works.num);
        }
        if (n != 0 && D_001370E0 != 0) {
            ptclDisplayListPut(n);
            transMicroCode(7);
            ptclmanBegin();
            buildPackets(a1, a2, (void *)a4, a3);
            switch (a3) {
            case 1: case 2: case 3: case 4: case 5: case 7:
                ptclmanBuildVtxPacket(dl, n);
            }
            ptclmanEnd();
        }
    }
}

#define DRAW_LIST()                                                                                 \
    do {                                                                                            \
        float *mat = (float *)&UnitMatrix;                                                          \
        if (n != 0 && D_001370E0 != 0) {                                                            \
            float u, v;                                                                             \
            ptclDisplayListPut(n);                                                                  \
            transMicroCode(7);                                                                      \
            ptclmanBegin();                                                                         \
            u = a2->u;                                                                              \
            v = a2->v;                                                                              \
            uv = (UV){ u, v, 0, 0 };                                                                \
            t = uv;                                                                                 \
            ptclmanBuildMatPacket(a1->blendFunc, u, v);                                             \
            ptclmanBuildEnvPacket(&t, 3, mat, 0, 0, 1.0f - a2->x24);                                \
            ptclmanBuildVtxPacket(dl, n);                                                           \
            ptclmanEnd();                                                                           \
        }                                                                                           \
    } while (0)

static void func_000C2C10(Emitter *e, PtclItem *a1, PtclLod *a2)
{
    UV pad;
    UV t;
    UV uv;
    GWork *src;

    src = e->works.head;
    if (a1->x1B4 == 0) {
        char *dl; PtclVtx *p; unsigned i; int n;
        dl = (char *)ptclDisplayListGet(a2->maxParticles);
        if (dl != 0) {
        i = 0;
        n = 0;
        if ((unsigned int)e->works.num != 0) {
            p = (PtclVtx *)dl;
            do {
                if (src->life != 0.0f && func_000C6F08(&p->x20, src) != 0) {
                    p->pos.q = src->pos.q;
                    p->pos.f[3] = e->size * src->size;
                    p->color[0] = e->color.f[0] * src->x68;
                    p->color[1] = e->color.f[1] * src->x70;
                    p->color[2] = e->color.f[2] * src->x78;
                    p->color[3] = e->alpha * src->x54 * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p->color) : "memory");
                    p++;
                    n++;
                }
                i++;
                src = src->next;
            } while (i < (unsigned int)e->works.num);
        }
        DRAW_LIST();
        }
    } else {
        char *dl; PtclVtx *p; unsigned i; int n;
        dl = (char *)ptclDisplayListGet(a2->maxParticles);
        if (dl != 0) {
        i = 0;
        n = 0;
        if ((unsigned int)e->works.num != 0) {
            p = (PtclVtx *)dl;
            do {
                if (src->life != 0.0f) {
                    p->pos.q = src->pos.q;
                    p->pos.f[3] = e->size * src->size;
                    p->color[0] = e->color.f[0] * src->x68;
                    p->color[1] = e->color.f[1] * src->x70;
                    p->color[2] = e->color.f[2] * src->x78;
                    p->color[3] = e->alpha * src->x54 * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p->color) : "memory");
                    n++;
                    p->x20.q = e->pos.q;
                    p++;
                }
                i++;
                src = src->next;
            } while (i < (unsigned int)e->works.num);
        }
        DRAW_LIST();
        }
    }
}

static inline void clampColor(Vec4 *c)
{
    __asm__ __volatile__(
        "lqc2 vf7, 0x0(%0)\n"
        "vminiw.xyzw vf7, vf7, vf0w\n"
        "vmaxx.xyzw vf7, vf7, vf0x\n"
        "sqc2 vf7, 0x0(%0)"
        : : "r"(c) : "memory");
}

static inline void mulMatrixOut(Matrix *out, Matrix *m, Matrix *n)
{
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%1)\n"
        "lqc2 vf15, 0x10(%1)\n"
        "lqc2 vf16, 0x20(%1)\n"
        "lqc2 vf17, 0x30(%1)\n"
        "lqc2 vf24, 0x0(%2)\n"
        "lqc2 vf25, 0x10(%2)\n"
        "lqc2 vf26, 0x20(%2)\n"
        "lqc2 vf27, 0x30(%2)\n"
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
        "sqc2 vf24, 0x0(%0)\n"
        "sqc2 vf25, 0x10(%0)\n"
        "sqc2 vf26, 0x20(%0)\n"
        "sqc2 vf27, 0x30(%0)"
        : : "r"(out), "r"(m), "r"(n) : "memory");
}

/* func_000C5FA0's reference direction; .rodata has it ahead of func_000C2F88's quad order. */
static const F4 RO_0011A980 = { { -0.707106948f, 0.707106948f, 0.0f, 0.0f } };

/* Glowing quads: a solid quad, then a strip out to the edge that fades; blend[0] is the solid part's share. */
static void func_000C2F88(Emitter *e, PtclItem *p, PtclLod *b, float *blend, Matrix *m)
{
    GWork *src = e->works.head;
    int i, j;

    func_000C6FA0(p);
    glLoadMatrixf(&UnitMatrix);
    for (i = 0; i < e->works.num; i++) {
        if (src->life != 0.0f) {
            Vec4 pos;
            Vec4 col;
            Vec4 unused; /* The Original leaves this slot empty. */
            float w, h;

            pos.q = src->pos.q;
            pos.f[3] = e->size * src->size;
            col.f[0] = e->color.f[0] * src->x68;
            col.f[1] = e->color.f[1] * src->x70;
            col.f[2] = e->color.f[2] * src->x78;
            col.f[3] = e->alpha * src->x54 * func_000C6DA0(src);
            clampColor(&col);
            w = pos.f[3] * 0.5f;
            h = w * blend[0];
            {
            Vertex vtx[8] = {
                { -h, h, 0, 1.0f },
                { -w, w, 0, 1.0f },
                { h, h, 0, 1.0f },
                { w, w, 0, 1.0f },
                { h, -h, 0, 1.0f },
                { w, -w, 0, 1.0f },
                { -h, -h, 0, 1.0f },
                { -w, -w, 0, 1.0f },
            };
            Vec4 uv[8];
            Vec4 out[8];
            Matrix mt;
            Matrix rot;
            memset(uv, 0, sizeof(uv));
            iosCopyMatrix(&mt, m);
            mt.v[3].q = pos.q;
            mt.v[3].f[3] = 1.0f;
            for (j = 0; j < 8; j++)
                vu0_apply(&out[j], &mt, (Vec4 *)&vtx[j]);
            func_000C7048((char *)uv, (char *)out, src, (char *)p);
            if (p->x170 != 0) {
                iosRotMatrixZ(&rot, src->angle);
                mulMatrixOut(&mt, m, &rot);
                mt.v[3].q = pos.q;
                mt.v[3].f[3] = 1.0f;
                for (j = 0; j < 8; j++)
                    vu0_apply(&out[j], &mt, (Vec4 *)&vtx[j]);
            }
            glBegin(5);
            {
                int order[4] = { 0, 2, 6, 4 };

                glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
                for (j = 0; j < 4; j++) {
                    glTexCoord2fv(&uv[order[j]]);
                    glVertex4fv(&out[order[j]]);
                }
            }
            glEnd();
            glBegin(5);
            for (j = 0; j < 8; j++) {
                if ((j & 1) == 0)
                    glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
                else
                    glColor4f(col.f[0], col.f[1], col.f[2], 0.0f);
                glTexCoord2fv(&uv[j]);
                glVertex4fv(&out[j]);
            }
            glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
            glTexCoord2fv(&uv[0]);
            glVertex4fv(&out[0]);
            glColor4f(col.f[0], col.f[1], col.f[2], 0.0f);
            glTexCoord2fv(&uv[1]);
            glVertex4fv(&out[1]);
            glEnd();
            }
        }
        src = src->next;
    }
    glEnable(0x13);
}

static inline void buildPacketsMode7Last(PtclItem *a1, PtclLod *a2, void *a3, int type)
{
    UV t;
    UV uv;
    UV pad;
    if (type != 7) {
        float u = a2->u;
        float v = a2->v;
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(a1->blendFunc, u, v);
    } else {
        float u = a2->uStep;
        float v = a2->vStep;
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(a1->blendFunc, 1.0f, 1.0f);
    }
    ptclmanBuildEnvPacket(&t, type, a3, 0, 0, 1.0f - a2->x24);
}

/* The empty asm after the life load keeps the two constants from being hoisted out of the loop. */
static void func_000C3438(Emitter *e, PtclItem *a1, PtclLod *a2, void *a3)
{
    char *dl;
    GWork *src;
    PtclVtx *p;
    unsigned i;
    int n;
    float inv;
    float k;

    dl = (char *)ptclDisplayListGet(a2->maxParticles);
    if (dl != 0) {
        i = 0;
        n = 0;
        inv = 1.0f / a2->colsF;
        src = e->works.head;
        if ((unsigned int)e->works.num != 0) {
            p = (PtclVtx *)dl;
            do {
                float t = src->life;
                __asm__ __volatile__("");
                if (t != 0.0f) {
                    k = (float)(int)(src->frame * inv);
                    p->pos.q = src->pos.q;
                    p->pos.f[3] = e->size * src->size;
                    p->color[0] = e->color.f[0] * src->x68;
                    p->color[1] = e->color.f[1] * src->x70;
                    p->color[2] = e->color.f[2] * src->x78;
                    p->color[3] = e->alpha * src->x54 * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p->color) : "memory");
                    n++;
                    iosGetSinCosf(&p->x20, src->angle + 0.78539816f);
                    p->x20.f[2] = (float)(int)(src->frame - k * a2->colsF) * a2->uStep;
                    p->x20.f[3] = k * a2->vStep;
                    p++;
                    __asm__ __volatile__("");
                }
                src = src->next;
            } while (++i < (unsigned int)e->works.num);
        }
        if (n != 0 && D_001370E0 != 0) {
            ptclDisplayListPut(n);
            transMicroCode(7);
            ptclmanBegin();
            buildPacketsMode7Last(a1, a2, a3, 7);
            ptclmanBuildVtxPacket(dl, n);
            ptclmanEnd();
        }
    }
}

static inline void mulMatrixInPlace(float *d, float *a, float *b)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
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
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         ".set reorder\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static void func_000C36B0(Emitter *e, PtclItem *a1, PtclLod *a2)
{
    float m[16] __attribute__((aligned(16)));
    Env env;
    Vec4 *col;
    char *dl;
    GWork *src;
    PtclVtx *p;
    char *q;
    unsigned i;
    int n;
    float b;
    float c;

    dl = (char *)ptclDisplayListGet(a2->maxParticles);
    b = a2->xB8 * gluGetBrightness(&e->x80);
    c = 1.0f < b ? 1.0f : (b < 0.0f ? 0.0f : b);
    if (dl != 0) {
        i = 0;
        n = 0;
        env = (Env){ c, 1.0f - c, 0.0f, a2->xB4 };
        src = e->works.head;
        if ((unsigned int)e->works.num != 0) {
            q = dl + 0x20;
            p = (PtclVtx *)dl;
            do {
                if (src->life != 0.0f) {
                    p->pos.q = src->pos.q;
                    p->pos.f[3] = e->size * src->size;
                    p->color[0] = e->color.f[0] * src->x68;
                    p->color[1] = e->color.f[1] * src->x70;
                    p->color[2] = e->color.f[2] * src->x78;
                    p->color[3] = e->alpha * src->x54 * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p->color) : "memory");
                    p++;
                    n++;
                    iosGetSinCosf(q, src->angle + 0.78539816f);
                    q += 0x30;
                }
                i++;
                src = src->next;
            } while (i < (unsigned int)e->works.num);
        }
        iosScaleMatrix(m, a2->sx, a2->sy, 1.0f);
        mulMatrixInPlace(m, B_00149A00, m);
        col = &e->x90;
        if (n != 0 && D_001370E0 != 0) {
            ptclDisplayListPut(n);
            transMicroCode(7);
            ptclmanBegin();
            {
                UV pad;
                UV pad2;
                UV t;
                UV uv;
                float u = a2->u;
                float v = a2->v;
                uv = (UV){ u, v, 0, 0 };
                t = uv;
                ptclmanBuildMatPacket(a1->blendFunc, u, v);
                ptclmanBuildEnvPacket(&t, 4, m, col, &env, 1.0f - a2->x24);
            }
            ptclmanBuildVtxPacket(dl, n);
            ptclmanEnd();
        }
    }
}

static inline void vecPos(char *out, Vec4 *v, Vec4 *a, GWork *p, float d, float t, float s)
{
    do {
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "qmtc2.ni %4, vf4\n"
                         "lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf9, 0x0(%3)\n"
                         "qmtc2.ni %5, vf5\n"
                         "qmtc2.ni %6, vf6\n"
                         "vmulx.xyz vf11, vf7, vf4x\n"
                         "vaddx.xyz vf11, vf8, vf11x\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "vsub.xyz vf10, vf9, vf11\n"
                         "vmulx.xyz vf11, vf7, vf6x\n"
                         "vsub.xyz vf10, vf10, vf11\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(a), "r"(p), "r"(d), "r"(t), "r"(s) : "a2");
    } while (0);
}

static inline int calcPos(char *out, GWork *src)
{
    char *o = out;
    float t;
    float s;

    t = src->angle;
    if (src->age - t < src->xA0) {
        t = src->age - src->xA0;
    }
    if (0.0f < t) {
        register float h asm("$f0") = 0.5f;
        vecPos(o, &src->x20, &src->x30, src, src->age - t, t, t * h * t);
        return 1;
    }
    return 0;
}

static inline void setParticle(PtclVtx *p, Emitter *e, GWork *src)
{
    p->pos.q = src->pos.q;
    p->pos.f[3] = e->size * src->size;
    p->color[0] = e->color.f[0] * src->x68;
    p->color[1] = e->color.f[1] * src->x70;
    p->color[2] = e->color.f[2] * src->x78;
    p->color[3] = e->alpha * src->x54 * func_000C6DA0(src);
    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                         "vminiw.xyzw vf7, vf7, vf0w\n"
                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(p->color) : "memory");
}

/* Trail display list. The empty asm on p, the pad UVs and vecPos's do/while(0) are needed to match. */
static void func_000C39B0(Emitter *e, PtclItem *a1, PtclLod *a2)
{
    float m[16] __attribute__((aligned(16)));
    Env env;
    Vec4 *col;
    GWork *src;
    PtclVtx *p;
    char *q;
    float b;
    float c;

    src = e->works.head;
    if (a1->x1B4 == 0) {
        char *dl;
        dl = (char *)ptclDisplayListGet(a2->maxParticles);
        b = a2->xB8 * gluGetBrightness(&e->x80);
        c = 1.0f < b ? 1.0f : (b < 0.0f ? 0.0f : b);
        if (dl != 0) {
            unsigned i;
            int n;
            i = 0;
            n = 0;
            env = (Env){ c, 1.0f - c, 0.0f, a2->xB4 };
            if ((unsigned int)e->works.num != 0) {
                p = (PtclVtx *)dl;
                __asm__("" : "+r"(p));
                q = dl + 0x20;
                do {
                    if (src->life != 0.0f) {
                        if (calcPos(q, src)) {
                            setParticle(p, e, src);
                            p++;
                            q += 0x30;
                            n++;
                        }
                    }
                    i++;
                    src = src->next;
                } while (i < (unsigned int)e->works.num);
            }
            iosScaleMatrix(m, a2->sx, a2->sy, 1.0f);
            mulMatrixInPlace(m, B_00149A00, m);
            col = &e->x90;
            if (n != 0 && D_001370E0 != 0) {
                ptclDisplayListPut(n);
                transMicroCode(7);
                ptclmanBegin();
                {
                    UV pad;
                    UV pad2;
                    UV t;
                    UV uv;
                    float u = a2->u;
                    float v = a2->v;
                    uv = (UV){ u, v, 0, 0 };
                    t = uv;
                    ptclmanBuildMatPacket(a1->blendFunc, u, v);
                    ptclmanBuildEnvPacket(&t, 5, m, col, &env, 1.0f - a2->x24);
                }
                ptclmanBuildVtxPacket(dl, n);
                ptclmanEnd();
            }
        }
    } else {
        char *dl;
        dl = (char *)ptclDisplayListGet(a2->maxParticles);
        b = a2->xB8 * gluGetBrightness(&e->x80);
        c = 1.0f < b ? 1.0f : (b < 0.0f ? 0.0f : b);
        if (dl != 0) {
            unsigned i;
            int n;
            i = 0;
            n = 0;
            env = (Env){ c, 1.0f - c, 0.0f, a2->xB4 };
            if ((unsigned int)e->works.num != 0) {
                p = (PtclVtx *)dl;
                do {
                    if (src->life != 0.0f) {
                        setParticle(p, e, src);
                        p->x20.q = e->pos.q;
                        p++;
                        n++;
                    }
                    i++;
                    src = src->next;
                } while (i < (unsigned int)e->works.num);
            }
            iosScaleMatrix(m, a2->sx, a2->sy, 1.0f);
            mulMatrixInPlace(m, B_00149A00, m);
            col = &e->x90;
            if (n != 0 && D_001370E0 != 0) {
                ptclDisplayListPut(n);
                transMicroCode(7);
                ptclmanBegin();
                {
                    UV pad;
                    UV t;
                    UV uv;
                    float u = a2->u;
                    float v = a2->v;
                    uv = (UV){ u, v, 0, 0 };
                    t = uv;
                    ptclmanBuildMatPacket(a1->blendFunc, u, v);
                    ptclmanBuildEnvPacket(&t, 5, m, col, &env, 1.0f - a2->x24);
                }
                ptclmanBuildVtxPacket(dl, n);
                ptclmanEnd();
            }
        }
    }
}

void disp_particle_manager(void)
{
    FMatrix *m = &(*(FMatrix *)&D_001370F0);
    FMatrix *cam;

    iosUnitMatrix(m);
    m->m[0] = 1.0f / (float)getDrawScreenWidth();
    m->m[5] = 1.0f / (float)getDrawScreenHeight();
    m->m[12] = -2048.0f / (float)getDrawScreenWidth() + 0.5f;
    m->m[13] = -2048.0f / (float)getDrawScreenHeight() + 0.5f;
    cam = (FMatrix *)(iosgluGetCameraContext() + 0x660);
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
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         ".set reorder\n"
                         : : "r"(m), "r"(cam) : "memory");
}

void free_all_emitter_and_particle_particle_manager(void)
{

}

EmitterNode **get_top_emitter_list_from_particle_geodisp(unsigned char *obj)
{
    if (obj != 0) {
        return PTCL_EMITTERS(GetGeoDispClass(obj));
    }
    return 0;
}

char *create_and_boot_particle_geodisp(void *resource, void *geometry,
                                     int lower_mode, int upper_mode, int end_mode)
{
    char *object = initParticleObject(get_fast_get_malloc_partition(), 0x1F3);
    if (object != 0) {
        char *display = GetGeoDispClass((unsigned char *)object);
        *PTCL_EMITTERS(display) = func_000C58E0(*(void **)object, resource,
                                                geometry, lower_mode,
                                                upper_mode, end_mode);
    }
    return object;
}

void check_free_particle_geodisp(int *arg0)
{
    int temp_v0;

    temp_v0 = *arg0;
    if (temp_v0 != 0) {
        func_000BF528(PTCL_EMITTERS(GetGeoDispClass(temp_v0)));
        isysRequestDeleteObj(*arg0);
        *arg0 = 0;
    }
}

int auto_end_check_and_check_free_particle_geodisp(int *arg0)
{
    int temp_v0;

    temp_v0 = *arg0;
    if ((temp_v0 != 0) && (*PTCL_EMITTERS(GetGeoDispClass(temp_v0)) == 0)) {
        isysRequestDeleteObj(*arg0);
        *arg0 = 0;
        return 1;
    }
    return 0;
}

void doit_particle_geodisp(void *obj)
{
    func_000BF850(obj ? PTCL_EMITTERS(GetGeoDispClass(obj)) : 0);
}

static inline EmitterNode **getParticleList(unsigned char *obj)
{
    if (obj)
        return PTCL_EMITTERS(GetGeoDispClass(obj));
    return 0;
}

void clip_particle_geodisp(unsigned char *obj)
{
    EmitterNode *particle = *getParticleList(obj);
    ParticleGeoClip *geo = (ParticleGeoClip *)GetGeoDispClass(obj);

    if (func_000C5980(particle) == 1) {
        Vec4 sphere;
        Vec4 projected;

        sphere.q = particle->emitter.pos.q;
        sphere.f[3] = 0.0f;
        geo->clipState = 0.0f;
        getZ(&projected, &sphere, (char *)iosgluGetCameraContext() + 0x1A0);
        geo->projected.f[2] = projected.f[2];
        geo->projected.f[1] = projected.f[1];
        geo->projected.f[0] = projected.f[0];
        if (geo->projected.f[0] <= 0.0f)
            geo->projected.f[0] = 0.01f;
    } else {
        geo->clipState = -1.0f;
    }
}

void calc_light_particle_geodisp(unsigned char *obj)
{
    ParticleGeoLight *geo = (ParticleGeoLight *)GetGeoDispClass(obj);
    EmitterNode *particle = *getParticleList(obj);

    if (func_000C59F0(particle) == 1) {
        geo->position.q = particle->emitter.pos.q;
        geo->flags &= ~1UL;
        geo->position.f[3] = 1.0f;
        SetGeoDispClassLightColMan(geo);
    }
}

static inline EmitterNode **getEmitterList(unsigned char *obj)
{
    if (obj)
        return PTCL_EMITTERS(GetGeoDispClass(obj));
    return 0;
}

void disp_particle_geodisp(void *context, unsigned char *obj)
{
    char *geo = GetGeoDispClass(obj);

    func_000BFA28(*getEmitterList(obj), geo + 0x80, geo + 0x40);
}

int is_loop_particle(int effect)
{
    if (effect != 0) {
        void *sheet = func_000C54B0(effect);
        void *lod = (void *)get_main_particle_effect_lod_from_sheet(sheet);
        PtclItem *particle = (PtclItem *)get_top_particle_effect_from_lod(lod);
        return particle->x010 == 1;
    }
    return 0;
}

int boot_particle_emitter(int a, int b, int c, int d)
{
    return boot_particle_emitter_extend(a, b, c, d, 0);
}

int boot_particle_emitter_extend(int on, int a, int b, int c, int d)
{
    int r;
    if (on != 0) {
        r = func_000C54B8(func_000C54B0(on), a, b, c, d);
        if (r == 0)
            r = -1;
        return r;
    }
    return 0;
}

int stop_particle_emitter_geometry_pointer_reference(void *a, int id)
{
    Emitter *e = get_particle_emitter_from_emitter_id(id);

    if (e == 0)
        return 0;
    e->follow = 0;
    return 1;
}

int stop_particle_emitter_callback(void *a, int id)
{
    Emitter *e = get_particle_emitter_from_emitter_id(id);

    if (e == 0)
        return 0;
    e->callbackOn = 0;
    return 1;
}

int set_generate_particle_flag(int a, int id, int flag)
{
    Emitter *e = get_particle_emitter_from_emitter_id(id);
    if (e == 0)
        return 0;
    e->generate = flag;
    return 1;
}

int set_npe_blend_ratio_particle_emitter(void *unused, int id, float ratio)
{
    Emitter *e = get_particle_emitter_from_emitter_id(id);

    if (e == 0) {
        return 0;
    }
    e->blendRatio = ratio;
    return 1;
}

int end_particle_emitter(int a, int id, int immediate)
{
    Emitter *e = get_particle_emitter_from_emitter_id(id);
    if (e == 0)
        return 0;
    e->ended = 1;
    if (immediate == 1)
        e->follow = 0;
    return 1;
}

static inline int resourceCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static inline void *resourceEntries(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (void *)t[4] : 0;
}

PtclEffect *get_particle_effect_id_by_name(unsigned int *resource, const char *name)
{
    if (resource != 0) {
        PtclEffect *effect = resourceEntries(resource);
        int i;
        for (i = 0; i < resourceCount(resource); i++) {
            if (strcmp(effect[i].name, name) == 0)
                return &effect[i];
        }
    }
    return 0;
}

int get_particle_effect_id_from_sheet(int arg0)
{
    return arg0;
}

int get_particle_name_from_effect_id(PtclEffect *p)
{
    if (p == 0) {
        return 0;
    }
    return *(int *)&p->name;
}

int get_particle_camera_follow_attr_from_effect_id(void *sheet)
{
    if (sheet != 0) {
        return ((PtclLod *)get_main_particle_effect_lod_from_sheet(sheet))->cameraFollow;
    }
    return -1;
}

Emitter *get_particle_emitter_from_emitter_id(char *p)
{
    if (p != 0) {
        return &((EmitterNode *)p)->emitter;
    }
    return 0;
}

int get_main_particle_effect_lod_from_sheet(void *arg0)
{
    return (int)((PtclEffect *)arg0)->lod[0];
}

int get_sub_particle_effect_lod_from_sheet(void *arg0)
{
    return (int)((PtclEffect *)arg0)->lod[1];
}

int get_top_particle_effect_from_lod(void *arg0)
{
    return (int)((PtclLod *)arg0)->items;
}

int get_particle_effect_from_lod(void *arg0, int arg1)
{
    return (int)&((PtclLod *)arg0)->items[arg1];
}

void reinit_particle_effect_lod(void *lod)
{
    init_particle_effect_lod(lod);
}

static inline int is_proper_particle_texture_id_quit(unsigned int i)
{
    if (i < 40 && g_ainParticleTextureStore[i].tex != 0)
        return 1;
    return 0;
}

void quit_particle_texture_user_by_id(unsigned int i)
{
    PtclTexture *texture;

    if (is_proper_particle_texture_id_quit(i) == 1) {
        texture = &g_ainParticleTextureStore[i];
        if (--texture->users <= 0) {
            texture->tex = 0;
            texture->users = 0;
            texture->name = (char *)g_sPtclNullName;
        }
    }
}

void set_particle_texture_by_id(int i)
{
    texTransRequest(g_ainParticleTextureStore[i].tex, 0, 0);
}

void *getPtclDisp(void)
{
    return &D_001370E0;
}

void *get_particle_printf_disp_level(void)
{
    return D_001370C8;
}

void *get_particle_camera_data(void)
{
    return B_00149A00;
}

int is_proper_particle_texture_id(unsigned int i)
{
    if (i < 40 && g_ainParticleTextureStore[i].tex != 0)
        return 1;
    return 0;
}

void *create_particle_effect_lod(void)
{
    /* EUC-JP "パーティクルLOD" (particle LOD) */
    PtclLod *p = malloc_from_root_partition(0x140, RO_0011A8E0);
    p->count = 0;
    *(int *)&p->items = 0;
    *(int *)&p->sheet = 0;
    p->scaled = 0;
    iosUnitMatrix(p->mat);
    return p;
}

int set_except_npe_file_data_to_particle_effect_lod(PtclLod *lod, int file_data, int unused, int npe)
{
    int i;

    for (i = 0; i < lod->count; i++) {
        ((PtclItem *)lod->items)[i].x008 = -1;
    }
    if (lod->count > 0) {
        ((PtclItem *)lod->items)[0].x008 = file_data;
    }
    lod->sheet = (PtclEffect *)npe;
    return 1;
}

void init_particle_effect_lod(PtclLod *effect)
{
    int width, height, tiles;
    int index, offset;
    PtclItem *particle;
    if (effect) {
        get_polygon_scale_rotation_matrix(effect);
        width = effect->cols;
        height = effect->rows;
        tiles = width * height;
        effect->tiles = tiles;
        if (tiles < 2) {
            effect->frames = 1.0f;
            effect->colsF = 1.0f;
            effect->uStep = 1.0f;
            effect->vStep = 1.0f;
        } else {
            effect->frames = (float)tiles;
            effect->colsF = (float)width;
            effect->uStep = 1.0f / (float)width;
            effect->vStep = 1.0f / (float)height;
        }
        if (effect->sx > effect->sy)
            effect->baseSize = effect->sx;
        else
            effect->baseSize = effect->sy;
        index = 0;
        effect->baseSize *= 0.5f;
        if (effect->count > 0) {
            offset = 0;
            do {
                particle = (PtclItem *)((char *)effect->items + offset);
                ++index;
                offset += 0x1BC;
                particle->x1B8 = get_radiate_range_coefficient(particle->x018);
            } while (index < effect->count);
        }
    }
}

int is_emitter_need_disp(Emitter *e)
{
    if (e != 0 && e->works.num > 0) {
        /* Keeps $v0 live on the fall-through, so the branch is "likely" as in the Original. */
        __asm__("" : : "r"(e->works.num));
        if (((int (*)(void))func_000BFF48)() == 0 && e->alpha > 0.0f)
            return 1;
    }
    return 0;
}

void check_free_particle_effect_lod(PtclLod *lod)
{
    int i;

    if (lod == 0)
        return;
    for (i = 0; i < lod->count; i++)
        quit_particle_texture_user_by_id_inl(lod->items[i].x008);
    {
        PtclItem **pp = &lod->items;

        if (*pp) {
            iosFree(*pp);
            *pp = 0;
        }
    }
    iosFree(lod);
}

int recreate_particle_effects(PtclLod *arg0, int arg1) {
    void *temp_v0;
    int temp_v0_2;

    temp_v0_2 = (*(int *)&arg0->items);
    if (temp_v0_2 != 0) {
        iosFree(temp_v0_2);
    }
    (arg0->count) = arg1;
    temp_v0 = malloc_from_root_partition(arg1 * 0x1BC, RO_0011A8D0);
    (*(int *)&arg0->items) = (int)temp_v0;
    return temp_v0 != 0;
}

/* Returns a particle from list to the free list. */
int particleGWorkPut(GWorkList *list, GWork *work)
{
    if (work != 0 && particleGWorkRemove(list, work)) {
        particleGWorkAppend(&B_001499B0, work);
        return 1;
    }
    return 0;
}

#define NOTNEAR(d) ((d) < 0.0f ? (d) < -0.099999995f : 0.099999995f < (d))

static inline void matMulScale(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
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
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static void get_polygon_scale_rotation_matrix(PtclLod *e)
{
    Mat s;
    float d;

    iosRotMatrixFromDirection(e->mat, &ZUnitVector, e->axisDir, 0);
    if ((d = e->sx - 1.0f, NOTNEAR(d)) || (d = e->sy - 1.0f, NOTNEAR(d))) {
        e->scaled = 1;
        iosScaleMatrix(s, e->sx, e->sy, 1.0f);
        matMulScale(e->mat, e->mat, s);
    } else {
        e->scaled = 0;
    }
}

float get_radiate_range_coefficient(float fparg0)
{
    return (2.0f - fparg0) * 0.5f;
}

void constructor_particle_effect_lod_except_npe(PtclLod *p)
{
    p->count = 0;
    *(int *)&p->items = 0;
    *(int *)&p->sheet = 0;
    p->scaled = 0;
    iosUnitMatrix(p->mat);
}

void add_particle_texture_user(void *arg0)
{
    ((PtclTexture *)arg0)->users++;
}

static PtclLod *create_and_init_particle_effect_lod(void *a, void *b, void *c, void *d, void *e)
{
    PtclLod *lod;
    int ok;
    int r;

    ok = 0;
    lod = create_particle_effect_lod();
    if (lod != 0) {
        r = set_npe_file_data_to_particle_effect_lod(lod, a, b);
        if (r == 1 && set_except_npe_file_data_to_particle_effect_lod(lod, c, d, e) == r) {
            init_particle_effect_lod(lod);
            ok = 1;
        }
    }
    if (!ok) {
        check_free_particle_effect_lod_inl(lod);
        lod = 0;
    }
    return lod;
}

float get_particle_lod_base_size(Emitter *p)
{
    return GetScreenRadiusParticle(iosgluGetCameraContext(), p->distance, 1.0f);
}

void set_act_particle_lod_select_flag(int arg0)
{
    D_00137130 = arg0;
}

void set_disp_particle_collisin_debug_flag(int arg0)
{
    D_00137134 = arg0;
}

void get_world_matrixSR(void *a, void *b, PtclLod *c, void *d)
{
    func_000C6C18(a, c->mat, b, c, (int)d);
}

int radiate_particle_collision_check_ray(void *c, Vec4 *out, Emitter *p, float t)
{
    Vec4 d;
    vu0_scale3(&d, (Vec4 *)(&p->dir), t);
    vu0_add3(out, (Vec4 *)(&p->pos), &d);
    out->f[3] = 1.0f;
    return ClipCollisionDirectCallBack(c, (Vec4 *)(&p->pos), out, D_001370D4, 0, 0, 0
        , CollisionPlaneJudgeCallbackParticle, 0);
}

void init_texture_animation_parameter(PtclLod *t)
{
    int cols = t->cols;
    int rows = t->rows;

    t->tiles = cols * rows;
    if (t->tiles < 2) {
        t->frames = 1.0f; t->colsF = 1.0f; t->uStep = 1.0f; t->vStep = 1.0f;
        return;
    }
    t->colsF = cols;
    t->frames = t->tiles;
    t->uStep = 1.0f / (float)cols;
    t->vStep = 1.0f / (float)rows;
}

void *get_particle_geodispobj_group(void)
{
    return B_001499C0;
}

void *get_set_limit_gl_draw_particle_flag(void)
{
    return &D_001370E8;
}

int create_particle_texture(int *p)
{
    int *h = p + 1;
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    t = (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
    return t[3];
}

static void *func_000C5328(void **pp, int a, int b, int c)
{
    void *r = 0;

    if (*pp != 0) {
        r = create_and_init_particle_effect_lod(*pp, 0, a, b, c);
        if (r == 0)
            __asm__ __volatile__("break 0");
        iosFree(*pp);
        *pp = 0;
    }
    return r;
}

static PtclSegment *func_000C53A0(void)
{
    int i;

    for (i = 0; i < 50; i++) {
        if (g_ainParticleSegment[i].id == 0) {
            return &g_ainParticleSegment[i];
        }
    }
    return 0;
}

void free_particle_segment(int segment)
{
    func_000BEC80(segment);
}

void load_npe_file_main(void *a, int b, int c)
{
    PtclEffect *d = (PtclEffect *)sheetFileGetDataAdrs(a);
    d->npeFile = func_000C73B8(a, c);
}

void load_npe_file_sub(void *a, int b, int c)
{
    PtclEffect *d = (PtclEffect *)sheetFileGetDataAdrs(a);
    d->subNpeFile = func_000C73B8(a, c);
}

void unload_npe_file_main(void)
{

}

void unload_npe_file_sub(void)
{

}

static void *func_000C54B0(int on)
{
    return (void *)on;
}

static int func_000C54B8(PtclEffect *def, int a, int b, int c, int d)
{
    s128 pos;
    void **it;
    void *geo;
    int r;
    void *g;

    r = 0;
    if (def->id != 0) {
        geo = 0;
        GetGeometryPointerPosition(&pos, (void *)a);
        for (it = isysGroupForFirst(B_001499C0, 0); it != 0; it = isysGroupForNext(it, 0)) {
            geo = *it;
            r = func_000C5718(get_top_emitter_list_from_particle_geodisp(geo), &pos, def, a, b, c, d);
            if (r != 0) {
                break;
            }
        }
        if (geo != 0) {
            isysGroupForExit(geo, 0);
        }
    }
    if (r == 0) {
        g = create_and_boot_particle_geodisp(def, a, b, c, d);
        if (g != 0) {
            isysAddGroupWithLinkParam(g, B_001499C0, 0, 0);
            r = *get_top_emitter_list_from_particle_geodisp(g);
        }
    }
    return r;
}

/* Resets the particle manager's two matrices and its counters. */
static void func_000C5608(void)
{
    PtclCameraState *m = B_00149A00;

    iosUnitMatrix(m);
    iosUnitMatrix(m->m40);
    m->water = 0;
    *(int *)&m->waterY = 0;
    *(int *)&m->y88 = 0;
    *(int *)&m->depth = 0;
    m->underWater = 0;
}

static int func_000C5650(Emitter *e, PtclLod *d)
{
    int r = 0;
    PtclItem *s = &d->items[e->lod];

    if (D_001370E0 != 0) {
        int f = 1;

        switch ((unsigned int)s->type) {
        case 1:
            if (s->x18C == 0)
                f = 0;
            break;
        case 2:
            f = 0;
            break;
        case 3:
            f = 0;
            break;
        }
        if (f != 1) {
            r = 1;
        } else {
            D_001370E4 += e->works.num;
            if (D_001370E8 != 1 || D_001370E4 < 0x80)
                r = 1;
        }
    }
    return r;
}

static inline EmitterNode *newNode(void *ptn, PtclEffect *def, int a3, int t0, int t1, int t2)
{
    EmitterNode *node = malloc_from_src_partition(ptn, 0x1C0, (char *)RO_0011A908, 1);

    if (node != 0) {
        node->effect = def;
        func_000C5A50(&node->emitter, a3, t0, t1, t2, def->lod[0]);
        node->next = 0;
    }
    return node;
}

static EmitterNode *func_000C5718(EmitterNode **head, void *pos, PtclEffect *def, int a3, int t0, int t1, int t2)
{
    EmitterNode *first = *head;
    EmitterNode *ret = 0;
    EmitterNode *cur;
    EmitterNode *prev;
    int id;
    PtclEffect *fd;

    if (first == 0)
        goto end;
    id = def->id;
    fd = first->effect;
    if (id == 0)
        goto end;
    if (id != fd->id)
        goto end;
    if (!(vu0_distSq(pos, (char *)&first->emitter.pos) <= def->radius * def->radius))
        goto end;
    cur = first;
    prev = 0;
    goto test;
next:
    prev = cur;
    cur = cur->next;
    if (cur != 0)
        goto test;
    ret = newNode(get_fast_get_malloc_partition(), def, a3, t0, t1, t2);
    prev->next = ret;
    goto end;
test:
    if (!(def->prio < cur->effect->prio))
        goto next;
    ret = newNode(get_fast_get_malloc_partition(), def, a3, t0, t1, t2);
    if (ret == 0)
        goto end;
    if (prev != 0)
        prev->next = ret;
    else
        *head = ret;
    ret->next = cur;
end:
    return ret;
}

/* The standalone copy of the constructor, called from create_and_boot_particle_geodisp. */
static EmitterNode *func_000C58E0(void *ptn, PtclEffect *def, int a2, int a3, int t0, int t1)
{
    return newNode(ptn, def, a2, a3, t0, t1);
}

static int func_000C5980(EmitterNode *n)
{
    int r = 0;

    while (n != 0) {
        Emitter *p = &n->emitter;
        int v = ((int (*)(Emitter *, PtclLod *))is_emitter_need_disp)(p, n->effect->lod[0]);

        p->disp = v;
        if (v == 1)
            r = 1;
        n = n->next;
    }
    return r;
}

static int func_000C59F0(EmitterNode *p)
{
    while (p) {
        PtclLod *a = p->effect->lod[0];
        if (func_000C5BD0(&p->emitter, a, a->items) == 1)
            return 1;
        p = p->next;
    }
    return 0;
}

static void func_000C5A50(Emitter *e, int g, int a2, int a3, int t0, PtclLod *d)
{
    char *s = (char *)*(int *)&d->items;
    int *v;

    e->axis = t0;
    e->follow = 1;
    CopyGeometryPointer(e->geometry, g);
    e->x00.q = ZeroVector.q;
    func_000BFC68(e, d, 1);
    e->lit = 0;
    e->color.q = All1Vector.q;
    e->x80.q = All1Vector.q;
    e->x90.q = ZUnitVector.q;
    e->ended = 0;
    e->lod = 0;
    *(int *)&e->x11C = 0;
    e->count = 0;
    v = (int *)(&e->works);
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    *(int *)&e->distance = 0;
    *(int *)&e->depth = 0;
    e->x138 = 1.0f;
    e->distanceFade = 1.0f;
    e->alpha = 1.0f;
    e->size = 1.0f;
    e->onWater = func_000C5CC0(&e->waterY, e, s, d);
    if (d->xCC == 0 && func_000C5D48(e, s) == 0) {
        e->ended = 1;
        e->follow = 0;
    }
    *(int *)&e->callback = a2;
    e->callbackArg = a3;
    e->callbackOn = 1;
    e->generate = 1;
    e->disp = 0;
    *(int *)&e->blendRatio = 0;
    CopyCollisionFinder(e->finder, InitialCollisionFinder);
    *(int *)&e->rayTimer = 0;
    e->rayHit = 0;
    e->sheet = d->sheet;
    e->x190 = 1;
    *(int *)&e->x194 = 0;
    e->alive = 0;
}

static int func_000C5BD0(Emitter *a, PtclLod *b, PtclItem *c)
{
    if (a->lit == 0 && (b->x64 != 0 || b->xB0 == 1 || c->x164 == 2))
        return 1;
    else
        return 0;
}

static int T_000C5C18(EmitterNode **a, EmitterNode **b)
{
    if ((*a)->emitter.depth < (*b)->emitter.depth)
        return 1;
    return -1;
}

static void func_000C5C40(EmitterNode *s, int x, int y)
{
    Emitter *p = &s->emitter;

    func_000C0178(p, s->effect->lod[0], s->effect->lod[0]->items, x, y);
    if (p->disp == 1)
        disp_particle_emitter(p, (int)s->effect->lod[0], (int)s->effect->lod[1]);
}

static int func_000C5CC0(float *out, Emitter *b, PtclItem *c, PtclLod *d)
{
    if (c->x15C == 3 || c->x160 == 3 || d->xC8 == 1) {
        if (GetWaterSurfacePositionY(out, &b->pos, D_001370D0, 100.0f, -500.0f) == 1)
            return 1;
    }
    *out = b->pos.f[1];
    return 0;
}

static int func_000C5D48(Emitter *a, PtclItem *b)
{
    switch ((unsigned int)b->x15C) {
    case 0:
        a->lower = 10000000.0f;
        break;
    case 1:
        a->lower = b->x0B4;
        break;
    case 2:
        a->lower = b->x0B4 + a->pos.f[1];
        break;
    default:
        a->lower = b->x0B4 + a->waterY;
        break;
    }
    switch ((unsigned int)b->x160) {
    case 0:
        a->upper = -10000000.0f;
        break;
    case 1:
        a->upper = b->x140;
        break;
    case 2:
        a->upper = b->x140 + a->pos.f[1];
        break;
    default:
        a->upper = b->x140 + a->waterY;
        break;
    }
    return 1;
}

static int func_000C5DF0(PtclLod *p)
{
    return p->xC8 == 2;
}

static int func_000C5E00(PtclLod *p)
{
    if (func_000C5DF0(p) == 1 && p->xC0 == 2)
        return 1;
    return 0;
}

static void func_000C5E40(Emitter *a, PtclLod *b)
{
    float d = a->distance;

    if (d < b->x28)
        a->distanceFade = d / b->x28;
    else if (d < b->x2C)
        a->distanceFade = 1.0f;
    else if (d < b->x30)
        a->distanceFade = (b->x30 - d) / (b->x30 - b->x2C);
    else
        a->distanceFade = 0.0f;
    a->alpha = a->x138 * a->distanceFade;
}

static void func_000C5EC0(Emitter *o, PtclLod *p)
{
    float s;
    int cur;

    if (p->lodCount == 0) {
        o->lod = 0;
        return;
    }
    s = get_particle_lod_base_size(o);
    cur = o->lod;
    if (p->lodCount == 1) {
        if (s < p->x14)
            o->lod = 1;
        else if (s < p->x18)
            o->lod = cur;
        else
            o->lod = 0;
    } else {
        if (s < p->x0C)
            o->lod = 2;
        else if (s < p->x10)
            o->lod = cur;
        else if (s < p->x14)
            o->lod = 1;
        else if (s < p->x18)
            o->lod = cur;
        else
            o->lod = 0;
    }
}

/* Inverse of a rigid transform: transposed rotation, rotated negated translation. */
#define VU_INVERSE_MATRIX(dst, src) \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n" \
                         "vsubw.x vf25, vf0, vf0w\n" \
                         "vmulx.xyz vf28, vf24, vf25x\n" \
                         "vsub.w vf28, vf28, vf28\n" \
                         "lq $8, 0x0(%1)\n" \
                         "lq $9, 0x10(%1)\n" \
                         "lq $10, 0x20(%1)\n" \
                         "qmfc2 $11, vf0\n" \
                         "pextlw $12, $9, $8\n" \
                         "pextuw $13, $9, $8\n" \
                         "pextlw $14, $11, $10\n" \
                         "pextuw $15, $11, $10\n" \
                         "pcpyld $8, $14, $12\n" \
                         "pcpyud $9, $12, $14\n" \
                         "pcpyld $10, $15, $13\n" \
                         "pcpyud $11, $13, $15\n" \
                         "qmtc2 $8, vf24\n" \
                         "qmtc2 $9, vf25\n" \
                         "qmtc2 $10, vf26\n" \
                         "vmulax.xyzw ACC, vf24, vf28x\n" \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n" \
                         "vsub.w vf29, vf29, vf29\n" \
                         "vadd.w vf29, vf29, vf0\n" \
                         "sqc2 vf24, 0x0(%0)\n" \
                         "sqc2 vf25, 0x10(%0)\n" \
                         "sqc2 vf26, 0x20(%0)\n" \
                         "sqc2 vf29, 0x30(%0)\n" \
                         : : "r"(dst), "r"(src) \
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

static void func_000C5FA0(Emitter *e, void *a1, PtclItem *p)
{
    F4 ref;
    Vec4 dir;
    Vec4 cross;
    Vec4 m[4];

    if (p->x164 == 2) {
        ref = RO_0011A980;
        get_world_matrixSR(m, &e->dir, a1, 1);
        VU_INVERSE_MATRIX(m, m);
        vu0_apply(&dir, m, &e->x90);
        dir.f[2] = 0.0f;
        vu0_normalize3(&dir, &dir);
        vu0_scale3(&dir, &dir, -1.0f);
        e->x194 = iosGetACosf(vu0_dot3(&ref, &dir));
        vu0_cross(&cross, &ref, &dir);
        if (cross.f[2] < 0.0f)
            e->x194 = 6.28318548f - e->x194;
    }
}

static void func_000C6170(Emitter *o, PtclItem *p)
{
    int mode = p->x104;

    if (mode == 1) {
        func_000C6288(o, p);
    } else if (mode == 2) {
        float t = o->rayTimer;
        float r = p->x110 / 30.0f;
        float a = p->x108;

        if (t <= 0.0f) {
            struct {
                s128 dir;
                CollisionHit hit;
            } s;
            int res = radiate_particle_collision_check_ray(&s.hit, &s.dir, o, a);

            o->rayHit = res;
            if (res == 1) {
                o->planePos.q = s.hit.pos;
                o->planeNormal.q = *GetGeometryPointerSurfacePlane(&s.hit);
            }
            o->rayTimer = r;
        } else {
            o->rayTimer = t - D_001370D8->dt;
        }
    }
}

int ClipCollisionDirectForParticle(void *a, void *b, void *c, void *d)
{
    return ClipCollisionDirectCallBack(a, b, c, (int)d, 0, 0, 0, CollisionPlaneJudgeCallbackParticle, 0);
}

static void func_000C6288(Emitter *e, PtclItem *d)
{
    Vec4 base;
    Vec4 step;
    Vec4 pos;
    Vec4 ofs;
    int ok;

    ok = func_000C6400(e->finder);
    if (ok == 1) {
        float scale = d->x124;
        float radius = d->x108;
        int n = d->x10C;
        float len = d->x110;
        int i;

        vu0_scale3(&step, &e->dir, scale);
        vu0_add3(&base, &e->pos, &step);
        GetCollisionDB(e->finder, D_001370D4, 0, &base, &base, radius);
        if (n != ok) {
            vu0_scale3(&step, &e->dir, len);
            for (i = 1; i < n; i++) {
                vu0_scale3(&ofs, &step, (float)i);
                vu0_add3(&pos, &base, &ofs);
                AddCollisionDB(e->finder, D_001370D4, 0, &pos, &pos, radius);
            }
        }
    }
}

static int func_000C6400(void *p)
{
    if (CheckCollisionFinderAlive(p) || InitCollisionFinder(p, rootPtn, 0x40))
        return 1;
    return 0;
}

static void func_000C6450(GWork *out, Vec4 *dir, float *speed, Emitter *e, int unused, PtclItem *p)
{
    Vec4 r;
    Vec4 tmp;
    float s;

    iosGetRandomVector(&r);
    r.f[0] = r.f[0] * *(float *)&p->type - *(float *)&p->type * 0.5f;
    r.f[1] = r.f[1] * *(float *)&p->type - *(float *)&p->type * 0.5f;
    r.f[2] = r.f[2] * *(float *)&p->type - *(float *)&p->type * 0.5f;
    vu0_scale3(&tmp, &e->dir, *(float *)&p->x15C);
    vu0_add3(dir, &tmp, &r);
    vu0_normalize3(dir, dir);
    s = p->x030 + p->x034 * iosGetRandom();
    *speed = s;
    vu0_scale3(&out->vel, dir, s);
    if (p->x040 <= 0.0f)
        vu0_scale3(&out->x20, dir, p->x038);
    else
        out->x20.q = dir->q;
}

static void func_000C65B0(GWork *o, PtclItem *prm, int flag)
{
    if (0.0f < D_001370D8->dt || flag == 1) {
        o->x30.f[0] = prm->x14C + prm->x150 * iosGetRandom();
        o->x30.f[1] = prm->x14C + prm->x150 * iosGetRandom();
        o->x30.f[3] = 0.0f;
        o->x30.f[2] = 0.0f;
    }
}

static void func_000C6648(GWork *out, Emitter *a, PtclLod *b)
{
    switch ((unsigned int)b->xC8) {
    case 0:
        break;
    case 1:
        out->pos.f[1] = a->waterY;
        break;
    case 2:
        out->pos.f[1] = B_00149A84;
        break;
    }
}

static float func_000C6688(float x)
{
    float r = 1.0f;
    int i;

    if (x != 1.0f) {
        for (i = 0; i < D_001370D8->ticks; i++)
            r *= x;
    }
    return r;
}

static void func_000C66D8(GWork *o, float *acc, Emitter *e, float *ext, void *unused, PtclItem *mode, PtclItem *prm)
{
    s128 tmp;
    float d = o->x88 * D_001370D8->dt;
    int m;

    vu0_scale3((float *)&tmp, (float *)&o->vel, D_001370D8->dt);
    vu0_add3((float *)o, (float *)o, (float *)&tmp);
    vu0_scale3((float *)&tmp, acc, D_001370D8->half);
    vu0_add3((float *)o, (float *)o, (float *)&tmp);
    vu0_scale3((float *)&tmp, (float *)&e->x00, d);
    vu0_add3((float *)o, (float *)o, (float *)&tmp);
    m = mode->mode;
    if (m == 1 || m == 3) {
        vu0_scale3((float *)&tmp, ext, o->x48);
        vu0_add3((float *)o, (float *)o, (float *)&tmp);
    }
    if (mode->x0C8) {
        s128 sc, rel, cr;
        float r;
        float x;
        int i;

        vu0_scale3((float *)&sc, (float *)&e->dir, o->x80 * D_001370D8->dt);
        vu0_sub3((float *)&rel, (float *)o, (float *)&e->pos);
        vu0_cross((float *)&cr, (float *)&sc, (float *)&rel);
        vu0_add3((float *)o, (float *)o, (float *)&cr);
        if (mode->x0C8 == 1 || 0.0f <= o->x80) {
            o->x80 = o->x80 + prm->x0D4 * D_001370D8->dt;
        } else {
            o->x80 = o->x80 - prm->x0D4 * D_001370D8->dt;
        }
        x = prm->x0D8;
        r = 1.0f;
        if (x != 1.0f) {
            for (i = 0; i < D_001370D8->ticks; i++)
                r *= x;
        }
        o->x80 *= r;
    }
}

static void func_000C68E0(GWork *e, Emitter *x, PtclLod *y, PtclItem *p)
{
    float d = y->baseSize * e->size;
    float lo = x->lower - d;
    float hi = x->upper + d;

    if (lo <= e->pos.f[1]) {
        e->pos.f[1] = lo;
        iosGetReflectVector(&e->vel, &e->vel, &YUnitVectorInv);
        iosGetReflectVector(&e->x20, &e->x20, &YUnitVectorInv);
        vu0_scale3(&e->vel, &e->vel, p->x130);
        vu0_scale3(&e->x20, &e->x20, p->x134);
        e->x54 *= p->x138;
    }
    if (e->pos.f[1] <= hi) {
        e->pos.f[1] = hi;
        iosGetReflectVector(&e->vel, &e->vel, &YUnitVector);
        iosGetReflectVector(&e->x20, &e->x20, &YUnitVector);
        vu0_scale3(&e->vel, &e->vel, p->x13C);
        vu0_scale3(&e->x20, &e->x20, p->x140);
        e->x54 *= p->x144;
    }
}

static void func_000C6A50(Vec4 *pos, Vec4 *plane, CollisionHit *g)
{
    pos->q = g->pos;
    plane->q = *GetGeometryPointerSurfacePlane(g);
    plane->f[3] = 0.0f;
}

static inline void clampSpriteColor(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                         "vminiw.xyzw vf7, vf7, vf0w\n"
                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static void func_000C6A90(Emitter *e, PtclItem *b, PtclLod *c, char *d)
{
    UV uv;
    GWork *n;
    int i;

    uv = (UV){ c->u, c->v, 0, 0 };
    n = e->works.head;
    func_000C6DF0(e, b, c);
    glLoadMatrixf(&UnitMatrix);
    for (i = 0; i < e->works.num; i++) {
        if (n->life != 0.0f) {
            Sprite s;

            s.pos.q = n->pos.q;
            s.pos.f[3] = e->size * n->size;
            s.color.f[0] = e->color.f[0] * n->x68;
            s.color.f[1] = e->color.f[1] * n->x70;
            s.color.f[2] = e->color.f[2] * n->x78;
            s.color.f[3] = e->alpha * n->x54 * func_000C6DA0(n);
            clampSpriteColor(&s.color);
            s.dir.q = n->x30.q;
            s.w = n->angle;
            func_000C70C0((char *)&s, (float *)&uv, (float *)d);
        }
        n = n->next;
    }
    func_000C6EB8();
}

static int func_000C6BF0(PtclLod *d)
{
    if (d->x34 == 1 && d->scaled == 0)
        return 1;
    return 2;
}

/* The LOD's matrix, turned to the emitter's direction and, with view set, into the camera's space. */
static void func_000C6C18(void *out, void *mat, void *dir, PtclLod *c, int view)
{
    iosCopyMatrix(out, mat);
    if (c->x60 == 1) {
        float rot[16] __attribute__((aligned(16)));

        iosRotMatrixFromDirection(rot, &ZUnitVector, dir, 1);
        mulMatrix(out, rot, out);
    }
    if (view == 1) {
        if (c->x34 == 1)
            mulMatrix(out, ((PtclCameraState *)B_00149A00)->view, out);
        else if (c->x34 == 2)
            mulMatrix(out, ((PtclCameraState *)B_00149A00)->m40, out);
    }
}

static float func_000C6DA0(GWork *p)
{
    float t = p->age;
    if (t < p->fadeIn) {
        return t * p->fadeInRate;
    }
    if (t < p->fadeOut) {
        return 1.0f;
    }
    return (p->life - t) * p->fadeOutRate;
}

static void func_000C6DF0(Emitter *a, PtclItem *b, PtclLod *c)
{
    glBegin(8);
    glDisable(9);
    glEnable(3);
    glEnable(0);
    glEnable(7);
    glDisable(8);
    glEnable(4);
    glEnable(1);
    glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000 | 0x100000000L);
    glBlendFuncParticle(b->blendFunc);
    glEnd();
    gluSetWrapMode(1, 1);
    func_000C7360(a, c);
}

static void func_000C6EB8(void)
{
    glBegin(8);
    glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000);
    glDisable(0);
    glDisable(3);
    glDisable(4);
    glEnd();
}

static int func_000C6F08(float *out, GWork *p)
{
    float a = p->age;
    float lim = p->xA0;
    float d = p->angle;
    float rest;
    float half;

    if (a - d < lim)
        d = a - lim;
    if (0.0f < d) {
        float x = a - d;
        float sq = d * 0.5f;

        sq = sq * d;
        rest = x;
        half = sq;
        __asm__ __volatile__("mfc1 $7, %0\n"
                             "mfc1 $8, %1\n"
                             "mfc1 $9, %2\n"
                             "lqc2 vf7, 0x0(%3)\n"
                             "qmtc2.ni $7, vf4\n"
                             "lqc2 vf8, 0x0(%4)\n"
                             "lqc2 vf9, 0x0(%5)\n"
                             "qmtc2.ni $8, vf5\n"
                             "qmtc2.ni $9, vf6\n"
                             "vmulx.xyz vf11, vf7, vf4x\n"
                             "vaddx.xyz vf11, vf8, vf11x\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "vsub.xyz vf10, vf9, vf11\n"
                             "vmulx.xyz vf11, vf7, vf6x\n"
                             "vsub.xyz vf10, vf10, vf11\n"
                             "sqc2 vf10, 0x0(%6)\n"
                             : : "f"(a - d), "f"(d), "f"(d * 0.5f * d), "r"(&p->x20)
                                 , "r"(&p->x30), "r"(p), "r"(out) : "$6", "$7", "$8", "$9", "memory");
        return 1;
    }
    return 0;
}

static void func_000C6FA0(PtclItem *p)
{
    glBegin(8);
    glDisable(9);
    glEnable(3);
    glEnable(0);
    glEnable(7);
    glDisable(8);
    glDisable(4);
    glEnable(1);
    glSetReg(0x4E, *(int *)(iosGetCurrentDC() + 0x164) | 0x31000000 | 0x100000000UL);
    glBlendFuncParticle(p->blendFunc);
    glDisable(0x13);
    glEnd();
    gluSetWrapMode(1, 1);
}

static void func_000C7048(char *out, char *in, GWork *p, char *item)
{
    char *c = &p->x30;
    int i;

    for (i = 0; i < 8; i++) {
        __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                             "lqc2 vf9, 0x0(%1)\n"
                             "lqc2 vf14, 0x0(%2)\n"
                             "lqc2 vf15, 0x10(%2)\n"
                             "lqc2 vf16, 0x20(%2)\n"
                             "lqc2 vf17, 0x30(%2)\n"
                             "vmulax.xyzw ACC, vf14, vf8x\n"
                             "vmadday.xyzw ACC, vf15, vf8y\n"
                             "vmaddaz.xyzw ACC, vf16, vf8z\n"
                             "vmaddw.xyzw vf10, vf17, vf8w\n"
                             "vdiv Q, vf0w, vf10w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf10, vf10, Q\n"
                             "vadd.xy vf10, vf10, vf9\n"
                             "sqc2 vf10, 0x0(%0)\n"
                             : : "r"(out + i * 16), "r"(c), "r"(&D_001370F0), "r"(in + i * 16) : "memory");
    }
}

static const F16 RO_0011A9A0 = {{ -0.5f, 0.5f, 0.0f, 1.0f,
    0.5f, 0.5f, 0.0f, 1.0f, -0.5f, -0.5f, 0.0f, 1.0f, 0.5f, -0.5f, 0.0f, 1.0f }};

static void func_000C70C0(Sprite *d, float *uv, float *m2)
{
    F16 verts;
    F16A tc;
    F16A tmp;
    float mat[16] __attribute__((aligned(16)));
    int i;

    verts = RO_0011A9A0;
    memset(&tmp, 0, 0x40);
    tmp.f[4] = uv[0];
    tmp.f[12] = uv[0];
    tmp.f[9] = uv[1];
    tmp.f[13] = uv[1];
    tc = tmp;
    iosRotMatrixAxis(mat, d->w, (float *)(&d->dir), 1);
    __asm__ __volatile__(
        "mfc1 $8, %0\n"
        "lqc2 vf14, 0x0(%1)\n"
        "lqc2 vf15, 0x10(%1)\n"
        "lqc2 vf16, 0x20(%1)\n"
        "qmtc2.ni $8, vf10\n"
        "lqc2 vf17, 0x30(%1)\n"
        "vmr32.xyzw vf26, vf0\n"
        "vmr32.xyzw vf25, vf26\n"
        "vmr32.xyzw vf24, vf25\n"
        "vmulx.y vf25, vf25, vf10x\n"
        "vmul.x vf24, vf24, vf10\n"
        "vmulax.xyzw ACC, vf14, vf26x\n"
        "vmadday.xyzw ACC, vf15, vf26y\n"
        "vmaddaz.xyzw ACC, vf16, vf26z\n"
        "vmaddw.xyzw vf26, vf17, vf26w\n"
        "vmulax.xyzw ACC, vf14, vf25x\n"
        "vmadday.xyzw ACC, vf15, vf25y\n"
        "vmaddaz.xyzw ACC, vf16, vf25z\n"
        "vmaddw.xyzw vf25, vf17, vf25w\n"
        "vmulax.xyzw ACC, vf14, vf24x\n"
        "vmadday.xyzw ACC, vf15, vf24y\n"
        "vmaddaz.xyzw ACC, vf16, vf24z\n"
        "vmaddw.xyzw vf24, vf17, vf24w\n"
        "lqc2 vf14, 0x0(%2)\n"
        "lqc2 vf15, 0x10(%2)\n"
        "lqc2 vf16, 0x20(%2)\n"
        "lqc2 vf17, 0x30(%2)\n"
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
        "lqc2 vf27, 0x0(%3)\n"
        "lqc2 vf20, 0x0(%4)\n"
        "lqc2 vf21, 0x10(%4)\n"
        "lqc2 vf22, 0x20(%4)\n"
        "vmove.w vf27, vf0\n"
        "lqc2 vf23, 0x30(%4)\n"
        "vmulax.xyzw ACC, vf24, vf20x\n"
        "vmadday.xyzw ACC, vf25, vf20y\n"
        "vmaddaz.xyzw ACC, vf26, vf20z\n"
        "vmaddw.xyzw vf20, vf27, vf0w\n"
        "vmulax.xyzw ACC, vf24, vf21x\n"
        "vmadday.xyzw ACC, vf25, vf21y\n"
        "vmaddaz.xyzw ACC, vf26, vf21z\n"
        "vmaddw.xyzw vf21, vf27, vf0w\n"
        "vmulax.xyzw ACC, vf24, vf22x\n"
        "vmadday.xyzw ACC, vf25, vf22y\n"
        "vmaddaz.xyzw ACC, vf26, vf22z\n"
        "vmaddw.xyzw vf22, vf27, vf0w\n"
        "vmulax.xyzw ACC, vf24, vf23x\n"
        "vmadday.xyzw ACC, vf25, vf23y\n"
        "vmaddaz.xyzw ACC, vf26, vf23z\n"
        "vmaddw.xyzw vf23, vf27, vf0w\n"
        "sqc2 vf20, 0x0(%5)\n"
        "sqc2 vf21, 0x10(%5)\n"
        "sqc2 vf22, 0x20(%5)\n"
        "sqc2 vf23, 0x30(%5)\n"
        :
        : "f"(d->pos.f[3]), "r"(mat), "r"(m2), "r"(d), "r"(&verts), "r"(&tmp)
        : "memory", "$8");
    glBegin(5);
    glColor4fv((float *)(&d->color));
    for (i = 0; i < 4; i++) {
        glTexCoord2fv(&tc.f[i * 4]);
        glVertex4fv(&tmp.f[i * 4]);
    }
    glEnd();
}

static void func_000C7360(Emitter *a, PtclLod *b)
{
    s128 v = a->pos.q;
    float f = glSetFogFactor(&v);
    glSetFogFactorDirect(255 - (int)((255.0f - f) * b->x24));
}

static void *func_000C73B8(void *file, int size)
{
    void *buffer = malloc_from_root_partition(size, RO_0011A8C0);
    sheetFileRead(file, buffer, size);
    return buffer;
}
