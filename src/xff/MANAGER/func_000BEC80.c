typedef union {
    struct {
        char *name;
        int users;
        int tex;
    } s;
} PT;

extern PT g_ainParticleTextureStore[];
extern char g_sPtclNullName[];
extern void *isysGroupForFirst(void *, int);
extern void *isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern void *get_top_emitter_list_from_particle_geodisp(void *);
extern void func_000BF688(void *, void *);
extern void iosFree(void *);

typedef struct {
    char pad0[8];
    unsigned int tex;
    char padC[0x1BC - 0xC];
} LodItem;

typedef struct {
    char pad0[0xD0];
    int count;
    LodItem *items;
} Lod;

static inline int has_tex(PT *p)
{
    return p->s.tex != 0;
}

static inline int is_proper_particle_texture_id(unsigned int i)
{
    if (i < 40 && has_tex(&g_ainParticleTextureStore[i]))
        return 1;
    return 0;
}

static inline void quit_particle_texture_user_by_id(unsigned int i)
{
    PT *texture;

    if (is_proper_particle_texture_id(i) == 1) {
        texture = &g_ainParticleTextureStore[i];
        if (--texture->s.users <= 0) {
            texture->s.name = g_sPtclNullName;
            texture->s.users = 0;
            texture->s.tex = 0;
        }
    }
}

static inline void check_free_particle_effect_lod(Lod *lod)
{
    int i;

    if (lod == 0)
        return;
    for (i = 0; i < lod->count; i++)
        quit_particle_texture_user_by_id(lod->items[i].tex);
    {
        LodItem **pp = &lod->items;

        if (*pp) {
            iosFree(*pp);
            *pp = 0;
        }
    }
    iosFree(lod);
}

typedef struct {
    char pad0[0x48];
    Lod *lod[2];
    char pad50[4];
} PtclEffect;

typedef struct {
    char *name;
    int id;
    int count;
    PtclEffect *effects;
} PtclSegment;

extern PtclSegment g_ainParticleSegment[];
extern char B_001499C0[];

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
                func_000BF688(get_top_emitter_list_from_particle_geodisp(disp), e);
            }
            if (disp != 0)
                isysGroupForExit(disp, 0);
            check_free_particle_effect_lod(e->lod[0]);
            check_free_particle_effect_lod(e->lod[1]);
            /* The int store keeps the reload of seg->count after it, as in the Original. */
            *(int *)&e->lod[0] = 0;
            e->lod[1] = 0;
        }
        seg->effects = 0;
        seg->id = 0;
        seg->count = 0;
        seg->name = g_sPtclNullName;
        return;
    }
}
