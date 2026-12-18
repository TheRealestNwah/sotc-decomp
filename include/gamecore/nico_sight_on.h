#ifndef GAMECORE_NICO_SIGHT_ON_H
#define GAMECORE_NICO_SIGHT_ON_H

typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    } v;
    s128 q;
} Vec;

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4a;

typedef union {
    float f[4];
    long l[2];
} Vec4f;

typedef struct {
    char geo[0x40];
    Vec4 pos;
} ClipResult;

/* The sight-on work as func_0006ED88 sees it. */
typedef struct {
    char pad0[4];
    void *owner;
    void *col;
    char padC[0x1C0 - 0xC];
    Vec4 start;
    Vec4 end;
    int hit;
} Snipe;

/* The sight-on work as begin/end see it. */
typedef struct {
    int on;
    void *target;
    int arg;
    char yp[0x14C - 0xC];
    int f14C;
    s128 q150;
    char spring[0x1A0 - 0x160];
    int f1A0;
    int f1A4;
    char pad1A8[8];
    s128 q1B0;
} Sight;

typedef struct {
    int pad;
    /* The char member lets the local float stores alias this load, so it
       stays after them, as in the original. */
    union {
        void *obj;
        char alias;
    } obj;
    char pad8[0x240];
    float merge;
    char pad24C[0x34];
    float yaw;
} Nico;

typedef struct {
    int pad0;
    void *obj;
} SightActor;

typedef struct {
    int normalFlag;
    int pad4;
    int hardFlag;
    int padC;
    int pad10;
} TimeAttackItem;

typedef struct {
    int pad0[3];
    int count;
    TimeAttackItem *items;
} TimeAttackItemList;

void constructor_nico_sight_on(char *w);
void doit_nico_sight_on(char *o, float f0, float f1, float f2);
float get_object_local_merge_yaw_nico_sight_on(Nico *nico);
void get_radiate_direction_nico_sight_on(void *out, char *p);
int is_enable_reach_src_yaw_nico_sight_on(float *out, char *w, float yaw);
void set_parameter_nico_sight_on(char *p, int i290, int i294, int i298, int i2B8, int i2BC, int i2C0, float f29C, float a2A0, float a2A4, float a2A8, float a2AC, float a2B0, float a2B4, float a2C4, float y0, float y1, float y2, float y3, float bd1, float bd3, float oy0, float oy1, float oy2, float oy3, float oy4, float oy5, float oy6, float oy7, float oy8, int byMode, float by0, float by1, float by2, float by3, float by4, float by5, float op1, float op2, float op3, float op4, float op5, float op6, float op7, float op8, int bpMode, float bp0, float bp1, float bp2, float bp3, float bp4, float bp5);
void set_option_parameter_nico_sight_on(void *work, int yaw, int pitch, float ratio);
void begin_nico_sight_on(Sight *s, void *target, int arg, float f);
void end_nico_sight_on(Sight *s);
int is_doing_nico_sight_on(int *arg0);
float get_ofst_yaw_nico_sight_on(void *arg0);
float get_ofst_pitch_nico_sight_on(void);
float get_base_yaw_nico_sight_on(void *arg0);
float get_object_local_base_yaw_nico_sight_on(Nico *nico);
float get_base_pitch_nico_sight_on(void *arg0);
float get_merge_yaw_nico_sight_on(char *p);
float get_merge_pitch_nico_sight_on(char *p);
float get_hope_yaw_nico_sight_on(void *arg0);
float get_hope_pitch_nico_sight_on(void *arg0);
void get_snipe_position_nico_sight_on(char *dst, char *src);
int get_predict_hit_position_nico_sight_on(Vec4 *out, char *p);
void get_hope_camera_direction_nico_sight_on(void *out, char *w);
void nico_setOmakeItemFlag(void *obj);

#endif /* GAMECORE_NICO_SIGHT_ON_H */
