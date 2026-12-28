#ifndef MANAGER_PARTICLE_MANAGER_H
#define MANAGER_PARTICLE_MANAGER_H

/* MANAGER particle manager (src/xff/MANAGER/particle_manager.c): particle segments read from NPE
 * files, emitters grouped per particle geometry display, and their particles. */

#include "common.h"

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

/* One particle (0xB0 bytes), on the free list or on an emitter's list. */
typedef struct GWork {
    Vec4 pos;
    Vec4 vel;
    Vec4 x20;
    Vec4 x30;
    float life;
    float age;
    float x48;
    float size;
    float sizeVel;
    float x54;
    float fadeIn;
    float fadeOut;
    float fadeInRate;
    float fadeOutRate;
    float x68, x6C, x70, x74, x78, x7C;
    float x80;
    float x84;
    float x88;
    float x8C;
    float frame;
    float frameVel;
    float angle;
    float angleVel;
    float xA0;
    int hit;
    struct GWork *next;
    char xAC[4];
} GWork;

typedef struct {
    int num;
    GWork *head;
    GWork *tail;
} GWorkList;

/* A running emitter; EmitterNode.emitter. */
typedef struct {
    Vec4 x00;
    Vec4 pos;
    Vec4 quat;
    Vec4 dir;
    Vec4 oldPos;
    Vec4 oldQuat;
    Vec4 oldDir;
    Vec4 color;
    Vec4 x80;
    Vec4 x90;
    Vec4 planePos;
    Vec4 planeNormal;
    int axis;
    int follow;
    char xC8[8];
    char geometry[0x40];
    int lit;
    int ended;
    int lod;
    float x11C;
    int count;
    GWorkList works;
    float distance;
    float depth;
    float x138;
    float distanceFade;
    float alpha;
    float size;
    int onWater;
    float waterY;
    float lower;
    float upper;
    int callbackOn;
    void (*callback)(int);
    int callbackArg;
    int disp;
    int generate;
    float blendRatio;
    char finder[0x14];
    float rayTimer;
    int rayHit;
    struct PtclEffect *sheet;
    int x190;
    float x194;
    int alive;
    char x19C[4];
} Emitter;

struct PtclEffect;

/* One of an effect LOD's 0x1BC-byte entries. get_particle_parameter_blend_disp/doit blend two
 * entries' leading parameters into a 0x160-byte copy, read through the same type. */
typedef struct {
    int mode;
    char x004[4];
    int x008; /* texture id, or the particle count limit */
    int type; /* also the spread of the emit direction, as a float */
    int x010;
    int blendFunc;
    float x018;
    float x01C;
    float x020;
    float x024;
    float x028;
    float x02C;
    float x030;
    float x034;
    float x038;
    float x03C;
    float x040;
    float x044;
    float x048;
    float x04C;
    float x050;
    float x054;
    float x058;
    float x05C;
    float x060;
    float x064;
    float x068;
    float x06C;
    float x070;
    float x074;
    float x078;
    float x07C;
    float x080;
    float x084;
    float x088;
    float x08C;
    float x090;
    float x094;
    float x098;
    float x09C;
    float x0A0;
    float x0A4;
    float x0A8;
    float x0AC;
    float x0B0;
    float x0B4;
    int x0B8;
    float x0BC;
    float x0C0;
    float x0C4;
    int x0C8; /* float in the blended parameters */
    float x0CC;
    float x0D0;
    float x0D4;
    float x0D8;
    float x0DC;
    float x0E0;
    float x0E4;
    float x0E8;
    float x0EC;
    float x0F0;
    float x0F4;
    float x0F8;
    float x0FC;
    float x100;
    int x104; /* collision mode; a float in the blended parameters */
    float x108;
    int x10C; /* float in the blended parameters */
    float x110;
    float x114;
    float x118;
    int x11C; /* float in the blended parameters */
    float x120;
    float x124;
    float x128;
    float x12C;
    float x130;
    float x134;
    float x138;
    float x13C;
    float x140;
    float x144;
    float x148;
    float x14C;
    float x150;
    float x154;
    float x158;
    int x15C; /* lower bound mode; a float in the blended parameters */
    int x160;
    int x164;
    int x168;
    int x16C;
    int x170;
    int x174;
    char x178[0x18C - 0x178];
    int x18C;
    char x190[0x1B4 - 0x190];
    int x1B4;
    float x1B8;
} PtclItem;

/* A particle effect's level of detail (0x140 bytes). */
typedef struct {
    int clipType;   /* 1: sphere, 2: box */
    float clipSize; /* the sphere's radius, or the box's x size */
    int lodCount;
    float x0C;
    float x10;
    float x14;
    float x18;
    int maxParticles;
    float clipOffset; /* along the emitter's direction */
    float x24;
    float x28;
    float x2C;
    float x30;
    int x34;
    char x38[8];
    float axisDir[4];
    float sx;
    float sy;
    float u;
    float v;
    int x60;
    int x64;
    float x68;
    float x6C;
    float clipSizeY;
    float clipSizeZ;
    char x78[4];
    int cols;
    int rows;
    int x84;
    int x88;
    int x8C;
    float x90;
    float x94;
    float x98;
    float x9C;
    float xA0;
    float xA4;
    float xA8;
    char xAC[4];
    int xB0;
    float xB4;
    float xB8;
    int cameraFollow;
    int xC0;
    int xC4;
    int xC8;
    int xCC;
    int count;
    PtclItem *items;
    struct PtclEffect *sheet; /* the effect this LOD belongs to */
    int scaled;
    float mat[4][4];
    int tiles;
    float frames;
    float colsF;
    float uStep;
    float vStep;
    float baseSize;
    char x138[8];
} PtclLod;

/* A particle effect of a segment (0x54 bytes). */
typedef struct PtclEffect {
    char x00[0x0C];
    void *npeFile;
    char x10[0x0C];
    void *subNpeFile;
    unsigned int texture; /* DLD reference */
    char *name;
    int x28;
    int id;
    float radius;
    int prio;
    unsigned int x38[3];  /* DLD references to the effects booted at a collision */
    unsigned int damage; /* DLD reference of the damage letter sent on a hit */
    PtclLod *lod[2];
    char x50[4];
} PtclEffect;

/* An emitter in a geometry display's list (0x1C0 bytes). */
typedef struct EmitterNode {
    PtclEffect *effect;
    char x04[0xC];
    Emitter emitter;
    struct EmitterNode *next;
} EmitterNode;

typedef struct {
    char *name;
    unsigned int h; /* DLD reference to the texture */
} PtclTexDef;

typedef struct {
    char *name;
    int users;
    int tex;
} PtclTexture;

typedef struct {
    char *name;
    int id;
    int count;
    PtclEffect *effects;
} PtclSegment;

/* A frame timer; D_001370D8 points at the one the current emitter runs on. */
typedef struct {
    float dt;
    float half;
    float accum;
    int ticks;
} ParticleTimer;

/* B_00149A00: the camera matrices and water state the particles see. */
typedef struct {
    float view[16];
    float m40[16];
    int water;
    float waterY;
    float y88;
    float depth;
    int underWater;
} PtclCameraState;

/* One particle in a display list. */
typedef struct {
    Vec4 pos; /* w: size */
    float color[4];
    Vec4 x20;
} PtclVtx;

#if __GNUC__ == 2
#define PTCL_OFF(t, m) ((int)&((t *)0)->m)
typedef char ptcl_assert_work[sizeof(GWork) == 0xB0 && PTCL_OFF(GWork, next) == 0xA8 && PTCL_OFF(GWork, angle) == 0x98
    && sizeof(PtclVtx) == 0x30
                                      ? 1 : -1];
typedef char ptcl_assert_emitter[sizeof(Emitter) == 0x1A0 && PTCL_OFF(Emitter, geometry) == 0xD0
                                         && PTCL_OFF(Emitter, works) == 0x124 && PTCL_OFF(Emitter, finder) == 0x170
                                         && PTCL_OFF(Emitter, alive) == 0x198
                                     ? 1 : -1];
typedef char ptcl_assert_item[sizeof(PtclItem) == 0x1BC && PTCL_OFF(PtclItem, x0B8) == 0xB8
                                      && PTCL_OFF(PtclItem, x104) == 0x104 && PTCL_OFF(PtclItem, x15C) == 0x15C
                                      && PTCL_OFF(PtclItem, x18C) == 0x18C
                                  ? 1 : -1];
typedef char ptcl_assert_lod[sizeof(PtclLod) == 0x140 && PTCL_OFF(PtclLod, axisDir) == 0x40
                                     && PTCL_OFF(PtclLod, cols) == 0x7C && PTCL_OFF(PtclLod, xB0) == 0xB0
                                     && PTCL_OFF(PtclLod, count) == 0xD0 && PTCL_OFF(PtclLod, tiles) == 0x120
                                 ? 1 : -1];
typedef char ptcl_assert_effect[sizeof(PtclEffect) == 0x54 && PTCL_OFF(PtclEffect, name) == 0x24
                                        && PTCL_OFF(PtclEffect, lod) == 0x48
                                    ? 1 : -1];
typedef char ptcl_assert_node[sizeof(EmitterNode) == 0x1C0 && PTCL_OFF(EmitterNode, next) == 0x1B0 ? 1 : -1];
#endif

/* The prototypes of the non-static functions of particle_manager.c. */
int create_particle_texture_and_get_id(PtclTexDef *def);
void add_particle_segment(int *s);
void init_particle_manager(void);
void doit_particle_manager(int a0, int a1, int a2, int a3, float dt0, float dt1);
void disp_particle_emitter(Emitter *e, PtclLod *b, void *c);
void disp_particle_manager(void);
void free_all_emitter_and_particle_particle_manager(void);
EmitterNode **get_top_emitter_list_from_particle_geodisp(unsigned char *obj);
char *create_and_boot_particle_geodisp(void *resource, void *geometry, int lower_mode, int upper_mode, int end_mode);
void check_free_particle_geodisp(int *arg0);
int auto_end_check_and_check_free_particle_geodisp(int *arg0);
void doit_particle_geodisp(void *obj);
void clip_particle_geodisp(unsigned char *obj);
void calc_light_particle_geodisp(unsigned char *obj);
void disp_particle_geodisp(void *context, unsigned char *obj);
int is_loop_particle(int effect);
int boot_particle_emitter(int a, int b, int c, int d);
int boot_particle_emitter_extend(int on, int a, int b, int c, int d);
int stop_particle_emitter_geometry_pointer_reference(void *a, int id);
int stop_particle_emitter_callback(void *a, int id);
int set_generate_particle_flag(int a, int id, int flag);
int set_npe_blend_ratio_particle_emitter(void *unused, int id, float ratio);
int end_particle_emitter(int a, int id, int immediate);
PtclEffect *get_particle_effect_id_by_name(unsigned int *resource, const char *name);
int get_particle_effect_id_from_sheet(int arg0);
int get_particle_name_from_effect_id(PtclEffect *p);
int get_particle_camera_follow_attr_from_effect_id(void *sheet);
Emitter *get_particle_emitter_from_emitter_id(char *p);
int get_main_particle_effect_lod_from_sheet(void *arg0);
int get_sub_particle_effect_lod_from_sheet(void *arg0);
int get_top_particle_effect_from_lod(void *arg0);
int get_particle_effect_from_lod(void *arg0, int arg1);
void reinit_particle_effect_lod(void *lod);
void quit_particle_texture_user_by_id(unsigned int i);
void set_particle_texture_by_id(int i);
void *getPtclDisp(void);
void *get_particle_printf_disp_level(void);
void *get_particle_camera_data(void);
int is_proper_particle_texture_id(unsigned int i);
void *create_particle_effect_lod(void);
int set_except_npe_file_data_to_particle_effect_lod(PtclLod *lod, int file_data, int unused, int npe);
void init_particle_effect_lod(PtclLod *effect);
#ifdef TARGET_PC
int is_emitter_need_disp(Emitter *e, void *lod);
#else
int is_emitter_need_disp(Emitter *e);
#endif
void check_free_particle_effect_lod(PtclLod *lod);
int recreate_particle_effects(PtclLod *arg0, int arg1);
int particleGWorkPut(GWorkList *list, GWork *work);
float get_radiate_range_coefficient(float fparg0);
void constructor_particle_effect_lod_except_npe(PtclLod *p);
void add_particle_texture_user(void *arg0);
float get_particle_lod_base_size(Emitter *p);
void set_act_particle_lod_select_flag(int arg0);
void set_disp_particle_collisin_debug_flag(int arg0);
void get_world_matrixSR(void *a, void *b, PtclLod *c, void *d);
int radiate_particle_collision_check_ray(void *c, Vec4 *out, Emitter *p, float t);
void init_texture_animation_parameter(PtclLod *t);
void *get_particle_geodispobj_group(void);
void *get_set_limit_gl_draw_particle_flag(void);
int create_particle_texture(int *p);
void free_particle_segment(int segment);
#ifdef TARGET_PC
void *load_npe_file_main(void *a, int b, int c);
void *load_npe_file_sub(void *a, int b, int c);
#else
void load_npe_file_main(void *a, int b, int c);
void load_npe_file_sub(void *a, int b, int c);
#endif
void unload_npe_file_main(void);
void unload_npe_file_sub(void);
int ClipCollisionDirectForParticle(void *a, void *b, void *c, void *d);

#endif
