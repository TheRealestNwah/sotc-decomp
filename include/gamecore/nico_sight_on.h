#ifndef GAMECORE_NICO_SIGHT_ON_H
#define GAMECORE_NICO_SIGHT_ON_H

#include "port.h"
#include "common.h"
#include "gamecore/nico_yaw_pitch_cntrl.h"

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
    EE_LONG l[2];
} Vec4f;

typedef struct {
    char geo[0x40];
    Vec4 pos;
} ClipResult;

/* A value following a target through two springs (MANAGER's *_double_spring_interp_cntrl). */
typedef struct {
    float param[4];
    float epsilon;
    int radi;    /* the value is an angle */
    float mid;   /* 0x18 */
    float value; /* 0x1C */
} SpringInterp;

typedef struct {
    float param[4];
    float epsilon;
    int radi[3];
    Vec4 mid;   /* 0x20 */
    Vec4 value; /* 0x30 */
} SpringInterp3D;

/* The sight-on work. Angles are in radians. */
typedef struct {
    int mode; /* 0x0: 0 off, 1 free, 2 turning toward the boss */
    void *owner; /* 0x4 */
    void *collision; /* 0x8: for the snipe ray */
    NicoYawPitchCntrl yawPitch; /* 0xC */
    int stopBase; /* 0x14C: the owner cannot turn further */
    Vec4 bossDir; /* 0x150: yaw and pitch toward the boss */
    SpringInterp3D bossSpring; /* 0x160 */
    int turning; /* 0x1A0 */
    int hasRidePos; /* 0x1A4 */
    Vec4 ridePos; /* 0x1B0: of the owner on the horse, last frame */
    Vec4 start; /* 0x1C0: snipe ray */
    Vec4 end; /* 0x1D0 */
    int hit; /* 0x1E0 */
    Vec4 aimDir; /* 0x1F0: from the owner to end */
    float aimYaw; /* 0x200 */
    float aimPitch; /* 0x204 */
    float hopeYaw; /* 0x208: aimYaw with hopeOffset */
    SpringInterp hopeOffset; /* 0x20C */
    SpringInterp offsetYaw; /* 0x22C */
    SpringInterp3D base; /* 0x250: yaw and pitch of the owner */
    int turnOwner; /* 0x290: the owner turns by motions, not with the base yaw */
    int bodyMode; /* 0x294: 2 turns the body to base, 1 stops at the limit */
    int flipRideYaw; /* 0x298 */
    float eyeHeight; /* 0x29C */
    float hopeOffsetMax; /* 0x2A0: while not turning */
    float hopeOffsetMin; /* 0x2A4 */
    float hopeOffsetPlus; /* 0x2A8: while turning */
    float hopeOffsetMinus; /* 0x2AC */
    float freeMax; /* 0x2B0: offset allowed before base follows */
    float freeMin; /* 0x2B4 */
    int limitBase; /* 0x2B8 */
    int limitHopeMax; /* 0x2BC */
    int limitHopeMin; /* 0x2C0 */
    float limitCenter; /* 0x2C4: the limits are relative to the owner */
    float hopeMax; /* 0x2C8 */
    float hopeMin; /* 0x2CC */
    float baseMax; /* 0x2D0 */
    float baseMin; /* 0x2D4 */
} NicoSightOn;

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

void constructor_nico_sight_on(NicoSightOn *s);
void doit_nico_sight_on(NicoSightOn *s, float f0, float f1, float f2);
float get_object_local_merge_yaw_nico_sight_on(NicoSightOn *s);
void get_radiate_direction_nico_sight_on(void *out, NicoSightOn *s);
int is_enable_reach_src_yaw_nico_sight_on(float *out, NicoSightOn *s, float yaw);
void set_parameter_nico_sight_on(NicoSightOn *s, int turnOwner, int bodyMode, int flipRideYaw, int limitBase,
    int limitHopeMax, int limitHopeMin, float eyeHeight, float hopeOffsetMax, float hopeOffsetMin,
    float hopeOffsetPlus, float hopeOffsetMinus, float freeMax, float freeMin, float limitCenter, float y0,
    float y1, float y2, float y3, float bd1, float bd3, float oy0, float oy1, float oy2, float oy3, float oy4,
    float oy5, float oy6, float oy7, float oy8, int byMode, float by0, float by1, float by2, float by3, float by4,
    float by5, float op1, float op2, float op3, float op4, float op5, float op6, float op7, float op8, int bpMode,
    float bp0, float bp1, float bp2, float bp3, float bp4, float bp5);
void set_option_parameter_nico_sight_on(NicoSightOn *s, int yaw, int pitch, float ratio);
void begin_nico_sight_on(NicoSightOn *s, void *target, int arg, float f);
void end_nico_sight_on(NicoSightOn *s);
int is_doing_nico_sight_on(NicoSightOn *s);
float get_ofst_yaw_nico_sight_on(NicoSightOn *s);
float get_ofst_pitch_nico_sight_on(void);
float get_base_yaw_nico_sight_on(NicoSightOn *s);
float get_object_local_base_yaw_nico_sight_on(NicoSightOn *s);
float get_base_pitch_nico_sight_on(NicoSightOn *s);
float get_merge_yaw_nico_sight_on(NicoSightOn *s);
float get_merge_pitch_nico_sight_on(NicoSightOn *s);
float get_hope_yaw_nico_sight_on(NicoSightOn *s);
float get_hope_pitch_nico_sight_on(NicoSightOn *s);
void get_snipe_position_nico_sight_on(char *dst, NicoSightOn *s);
int get_predict_hit_position_nico_sight_on(Vec4 *out, NicoSightOn *s);
void get_hope_camera_direction_nico_sight_on(void *out, NicoSightOn *s);
void nico_setOmakeItemFlag(void *obj);

#endif /* GAMECORE_NICO_SIGHT_ON_H */
