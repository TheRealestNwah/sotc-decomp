#ifndef MANAGER_CAMERA_LWS_H
#define MANAGER_CAMERA_LWS_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct { s128 q; } Vector;
typedef Vector Vec4;
typedef struct {
    int id;
    int frame;
    int next;
    int pad0C;
    Vec4 rot;
    Vec4 rot_speed;
    Vec4 pos;
    Vec4 pos_speed;
    int unk50;
    int unk54;
    int pad58[2];
    Vec4 target;
    Vec4 target_speed;
    int unk80;
    int unk84;
    int unk88;
    float scale;
} CameraLwsAnimeData;
typedef struct { float x, y, z; int w; } __attribute__((aligned(8))) V;
typedef struct {
    char prefix[0x10];
    Vector position;
    char pad20[0x10];
    int auxiliary;
    char tail[0x2C];
} AnimationSample;
typedef struct {
    char *mot;
    int a;
    float b;
    float c;
    int pad10;
    int pad14;
    int d;
    float e;
    int f;
    int g;
    float ratio;
    float inv;
    char table[1];
} AnimClass;
typedef struct CameraAnimation {
    int id;
    AnimClass animation;
    char animationReserved[0x40 - sizeof(AnimClass)];
    int field44, geometryReference, reserved4C;
    char geometry[0x40];
    Vector position;
    int callbackActive;
    void (*callback)(void *);
    void *callbackArg;
    int fieldAC, fieldB0, fieldB4;
    char reservedB8[8];
} CameraAnimation;
typedef struct {
    int ref;
    char pad[0xBC];
} CamLwsRef;
typedef struct {
    char pad0[0x10];
    int flags;
} LwsDef;
typedef struct {
    LwsDef *def;
    char anim[0x40];
    int motion;
    int usePos;
    int x4C;
    char gp[0x40];
    s128 pos;
    int xA0;
    void (*callback)(int);
    int callbackArg;
    int xAC;
    int started;
    int xB4;
    char padB8[0xC0 - 0xB8];
} CameraLwsAnime;
typedef struct ShapeObj {
    char pad0[0x64];
    int type;
    float in[3];
    float out[3];
} ShapeObj;
typedef struct ShapeSlot {
    ShapeObj *obj;
    char pad4[0x4C];
    char geo[0x40];
    s128 pos;
} ShapeSlot;
typedef struct Color {
    float r, g, b, a;
} __attribute__((aligned(8))) Color;
typedef struct Ctx {
    char data[0x40];
} Ctx;
typedef union PairW {
    EE_LONG l;
    float f[2];
} PairW;
typedef struct Pair {
    PairW a, b;
} Pair;
typedef struct DebugObj {
    char pad0[0x18];
    unsigned int ref;
    float radius;
} DebugObj;
typedef struct DebugSlot {
    DebugObj *obj;
    char pad4[0x8C];
    char xform[0x30];
} DebugSlot;
typedef struct { char pad[0x10]; unsigned int lo:3; unsigned int type:3; } AnimObj;
typedef struct { const char *name; char pad4[0xC4]; } CameraLwsParam;
typedef struct {
    char pad0[0xC8];
} CameraLwsAnimation;
typedef struct {
    char pad0[0xC];
    int count;
    CameraLwsAnimation *animations;
} CameraLwsSegment;
typedef union { s128 q; float f[4]; } QF;
typedef struct {
    char pad0[0x18];
    unsigned int ref;
    float radius;
} EffectDef;
typedef struct {
    char pad0[0x90];
    QF pos;
    char padA0[0xB4 - 0xA0];
    int active;
} EffectObj;
typedef struct {
    char pad0[0x134];
    float *pos;
} LayoutClass;

void *get_cur_camera_context(void);
int get_blend_sub_camera_lws_animation(CameraLwsAnimeData *out, int a, int b, const Vector *ref);
void disp_camera_lws_animation_debug_info(void);
void constructor_camera_lws_anime_data(CameraLwsAnimeData *d);
int get_camera_lws_animation_param(int *arg0);
int is_camera_lws_animation_using(int *arg0);
int get_camera_lws_animation_data(CameraLwsAnimeData *out, int *anim, int a, int b, int frame, const Vector *ref, int unk50);
int get_interest_type_camera_lws_animation_data(CameraLwsAnimeData *out, int *anim, int param);
int get_motion_data_camera_lws_animation(char *p);
int get_animation_class_camera_lws_animation(int arg0);
int get_boot_obj_camera_lws_animation(void *arg0);
int is_loop_camera_lws_animation(void *arg0);
int is_main_type_camera_lws_animation(void *arg0);
int is_sub_type_camera_lws_animation(void *arg0);
int is_interest_type_camera_lws_animation(void *arg0);
int is_fixed_point_type_camera_lws_animation(void *arg0);
int is_main_type_camera_lws_animation_update(void);
void reset_main_type_camera_lws_animation_update_flag(void);
CameraLwsParam *get_camera_lws_animation_parameter_by_name(unsigned int *resource, const char *name);
int is_same_camera_lws_animation(unsigned int i, int anim);
void *get_main_type_camera_lws_animation(void);
void *get_interest_type_camera_lws_animation(void);
void *get_fixed_point_type_camera_lws_animation(void);
int boot_camera_lws_animation_by_script(void *anim);
int stop_camera_lws_animation_geometry_pointer_reference(unsigned int i);
int stop_camera_lws_animation_callback(unsigned int i);
int end_camera_lws_animation(unsigned int index);
int end_camera_lws_animation_by_paramID(int id);
void init_camera_lws_animation_manager(void);
void doit_camera_lws_animation_manager(int arg0, int arg1, float time);
void add_camera_lws_animation_segment(void);
void free_camera_lws_animation_segment(CameraLwsSegment *seg);

#endif /* MANAGER_CAMERA_LWS_H */
