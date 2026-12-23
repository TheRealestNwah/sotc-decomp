#ifndef GAMECORE_GAME_CAMERA_PARAM_H
#define GAMECORE_GAME_CAMERA_PARAM_H

#include "common.h"
#include "vu0.h"
#include "camera_work.h"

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
/* Camera parameter block b (0x194 bytes). xNNN fields are not understood yet. */
typedef struct CameraFollowParam {
    char pad000[0x1C];
    float x01C;
    float x020;
    float x024;
    float x028;
    char pad02C[0x8];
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
    char pad08C[0x20];
    float x0AC;
    float x0B0;
    char pad0B4[0x4];
    float x0B8;
    float x0BC;
    float x0C0;
    float x0C4;
    char pad0C8[0xC];
    float x0D4;
    float x0D8;
    float x0DC;
    float x0E0;
    float x0E4;
    char pad0E8[0x4];
    float x0EC;
    float x0F0;
    float x0F4;
    float x0F8;
    char pad0FC[0x4];
    float x100;
    float x104;
    float x108;
    float x10C;
    float x110;
    char pad114[0x8];
    float x11C;
    float x120;
    float x124;
    float x128;
    float x12C;
    float x130;
    float x134;
    float x138;
    float x13C;
    int x140;
    float x144;
    float x148;
    float x14C;
    float x150;
    float x154;
    float x158;
    float x15C;
    float x160;
    float x164;
    char pad168[0x8];
    float x170;
    float x174;
    float x178;
    float x17C;
    float x180;
    float x184;
    float x188;
    float x18C;
    char pad190[0x4];
} CameraFollowParam;

/* Camera parameter blocks f and g (0xE4 bytes). xNNN fields are not understood yet. */
typedef struct CameraModeParam {
    char pad000[0x4];
    float x004;
    char pad008[0x8C];
    float x094;
    float x098;
    float x09C;
    float x0A0;
    float x0A4;
    float x0A8;
    float x0AC;
    float x0B0;
    float x0B4;
    float x0B8;
    float x0BC;
    float x0C0;
    float x0C4;
    float x0C8;
    float x0CC;
    float x0D0;
    float x0D4;
    float x0D8;
    float x0DC;
    float x0E0;
} CameraModeParam;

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
void get_game_camera_mode_local_parameter(ModeParam *d, GameCamera *g);
void constructor_game_camera_param_manager(void *arg0);
int get_cur_base_mode_condition_game_camera_param_manager(void *arg0);
int get_cur_base_mode_manager_game_camera_param_manager(void *arg0);
int is_base_mode_manager_update_game_camera_param_manager(int *arg0);
int get_interp_game_camera_param_game_camera_param_manager(int arg0);
float get_interp_time_game_camera_param_manager(CameraParamManager *manager);
float get_interp_ratio_game_camera_param_manager(char *m);
int is_base_default_dir_attr_change_game_camera_param_manager(int *p);
int act_camera_cutout_game_camera_param_manager(int *param, GameCamera *camera);
void drop_camera_cutout_flag_game_camera_param_manager(void *arg0);
void constructor_game_camera_param_update_data_manager(char *p);
void reset_game_camera_param_update_data_manager(UpdManager *m, int n);
void set_update_data_game_camera_param_update_data_manager(CameraParamUpdateDataManager *mgr, int index, int mode,
    int a, int b, float value);
int is_already_set_game_camera_param_update_data_manager(void *arg0, int arg1);
void constructor_game_camera_mode_local_parameter(CameraModeLocal *p);
float get_mode_common_data_filter_base_dist_to_look_at(CameraModeCommonData **mode);

#endif
