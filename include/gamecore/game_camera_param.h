#ifndef GAMECORE_GAME_CAMERA_PARAM_H
#define GAMECORE_GAME_CAMERA_PARAM_H

#include "common.h"
#include "vu0.h"

typedef struct {
    int count;
    char a[0x48];
    char b[0x194];
    char c[0xCC];
    char d[0x84];
    char e[0xD0];
    char f[0xE4];
    char g[0xE4];
    char h[0x8C];
} Tables;

typedef struct { int w[0x48 / 4]; } A48;

typedef struct { int w[0x194 / 4]; } A194;

typedef struct { int w[0xCC / 4]; } ACC;

typedef struct { int w[0x84 / 4]; } A84;

typedef struct { int w[0xD0 / 4]; } AD0;

typedef struct { int w[0xE4 / 4]; } AE4;

typedef struct { int w[0x8C / 4]; } A8C;

typedef struct {
    int head;
    A48 a;
    A194 b;
    ACC c;
    A84 d;
    AD0 e;
    AE4 f;
    AE4 g;
    A8C h;
} CamParamCopy;

typedef struct {
    void *head;
    A48 a;
    A194 b;
    ACC c;
    A84 d;
    AD0 e;
    AE4 f;
    AE4 g;
    A8C h;
} CamParam;

typedef struct {
    int pad0[5];
    unsigned int *b;
    int pad18;
    unsigned int *c;
    int pad20;
    unsigned int *d;
    int pad28;
    unsigned int *e;
    int pad30;
    unsigned int *f;
    int pad38;
    unsigned int *g;
    int pad40;
    unsigned int *h;
} CamSrc;

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    int n;
    int items;
} CamParamList;

typedef union { float f; int i; } U;

typedef struct {
    int k;
    float a[15];
    float ang;
    float b[14];
    float c;
    float d;
} PoseWide;

typedef struct {
    int k;
    float a[3];
    float p[3];
    float b[12];
    float ang;
    float c[14];
    float d;
    float e;
    union { int i; float f; } sel;
    float g[14];
    float h;
} PoseNarrow;

typedef struct {
    char pad0[0x4C];
    float a[6];
    char pad64[0x128 - 0x64];
    float b[6];
    char pad140[0x150 - 0x140];
    float c;
    char pad154[0x160 - 0x154];
    float d;
    float e;
} Base;

typedef struct {
    int k;
    float a[3];
    float p[3];
    float b[13];
    float ang;
    float c[14];
    float d;
    float e;
    float f[4];
    union { int i; float f; } sel;
    float g[14];
    float h;
} Pose;

/* A union: its member accesses get alias set 0, which keeps the int loads
   from g ordered after the float stores, as in the Original. */
typedef union {
    float f[16];
    int i[16];
} ModeParam;

typedef struct {
    char pad0[0x20];
    float interpTime;
    char pad24[0x670 - 0x24];
    float defaultInterpTime;
} CameraParamManager;

typedef struct {
    int num;
    char *ents;
} UpdManager;

typedef struct {
    float value;
    int mode;
    char param[0x654];
} CameraParamUpdateData;

typedef struct {
    int pad;
    /* The char member lets stores through the data pointer alias it, so it is
       reloaded after every store, as in the original. */
    union {
        CameraParamUpdateData *data;
        char alias;
    } data;
} CameraParamUpdateDataManager;

typedef struct {
    int unk0[7];
    float dist;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float fov;
    float unk3C;
} CameraModeLocal;

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct {
    char pad0[0x150];
    float filterBaseDist;
} CameraModeCommonData;

typedef struct { char pad[0xC8]; float yaw; float pitch; } PoseAngles;

typedef struct {
    char p0[0x8C];
    int type;
    int kind;
    char p94[0xA8 - 0x94];
    int id;
} Sub;

typedef struct {
    char p0[0x4C];
    Sub sub;
} Obj;

typedef struct {
    float score;
    int a;
    int b;
    char pad[0x65C - 0xC];
} Candidate;

typedef struct {
    int count;
    Candidate *items;
} CandidateList;

typedef union {
    float f;
    char *p;
} Slot;

extern void *memset(void *, int, unsigned int);
extern int *DldSysUndefSymbol;
int is_reset_or_lws_movie_or_cutout_game_camera(void *object);
extern unsigned int *get_cutout_mode_manager_segment_camera_place_status(int *, void *);
extern int get_base_default_direction(void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch_limit_clip(int, int, float, float, float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern void *GAMEUTIL_get_boss_obj(void);
extern char *GetLayoutClass(void *);
extern int strcmp(const char *, const char *);
extern const char RO_001812B8[];
int is_boss_interest_mode_game_camera(int mode, char *cam);
extern float CAM_get_interp_ratio_by_time(int, float, float, float, float);
extern char rootPtn[];
extern void iosFree(void *);
extern char *iosMallocAlign(void *, int, int);
extern void fsEffectSetParamSheetSeg(unsigned int *reference);

void doit_game_camera_param_manager(char *m, int a1, int a2, int a3, float dt);
char *get_best_mode_manager(char *list, char *a1, char *a2);
void get_game_camera_mode_local_parameter(ModeParam *d, char *g);
void constructor_game_camera_param_manager(void *arg0);
int get_cur_base_mode_condition_game_camera_param_manager(void *arg0);
int get_cur_base_mode_manager_game_camera_param_manager(void *arg0);
int is_base_mode_manager_update_game_camera_param_manager(int *arg0);
int get_interp_game_camera_param_game_camera_param_manager(int arg0);
float get_interp_time_game_camera_param_manager(CameraParamManager *manager);
float get_interp_ratio_game_camera_param_manager(char *m);
int is_base_default_dir_attr_change_game_camera_param_manager(int *p);
int act_camera_cutout_game_camera_param_manager(int *param, char *camera);
void drop_camera_cutout_flag_game_camera_param_manager(void *arg0);
void constructor_game_camera_param_update_data_manager(char *p);
void reset_game_camera_param_update_data_manager(UpdManager *m, int n);
void set_update_data_game_camera_param_update_data_manager(CameraParamUpdateDataManager *mgr, int index, int mode,
    int a, int b, float value);
int is_already_set_game_camera_param_update_data_manager(void *arg0, int arg1);
void constructor_game_camera_mode_local_parameter(CameraModeLocal *p);
float get_mode_common_data_filter_base_dist_to_look_at(CameraModeCommonData **mode);

#endif
