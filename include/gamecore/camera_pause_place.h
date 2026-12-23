#ifndef GAMECORE_CAMERA_PAUSE_PLACE_H
#define GAMECORE_CAMERA_PAUSE_PLACE_H

#include "port.h"
#include "common.h"
#include "camera_work.h"

/* GAMECORE pause-rise camera and camera place status
 * (src/xff/GAMECORE/camera_pause_place.c). */

typedef float Vec4[4] __attribute__((aligned(16)));
typedef union {
    s128 q;
    float f[4];
} Quad;

/* The pause-rise work as doit_camera_pause_rise reads it. */
typedef struct {
    int state;
    float time;
    char pad08[0x18];
    Vec4 look;
    float yaw;
    float pitch;
    float roll;
    char pad3C[4];
    float dist;
    float maxDist;
    float fov;
} PauseRise;

/* The same work as init_camera_pause_rise fills it. */
typedef union {
    u128 q;
    float f[4];
} Vector;

typedef struct {
    int state;
    int counter;
    char pad8[8];
    Vector position;
    Vector target;
    float first;
    float second;
    float height;
    float unknown3C;
    float last;
    float distance;
    float viewAngle;
} PauseRiseSetup;

typedef struct {
    int status;
    void *base;
    void *obj;
    void *region;
    int pad10[2];
    void *target;
} PlaceStatus;

typedef struct {
    int pad0;
    void *obj;
    char pad8[4];
    char *mode;
} CondSrc;

typedef struct {
    int type;
    void *obj;
    char pad8[4];
    char *mode;
} CutoutSrc;

typedef struct {
    int lo;
    int hi;
} __attribute__((aligned(8))) CamColAttr;

/* A col-plane filter inside the place status work: hit flag and collision attribute. */
typedef struct {
    char pad0[8];
    int status;
    char padC[4];
    CamColAttr colAttr;
} CamColAttrStatus;

typedef struct {
    char pad0[8];
    int status;
    char padC[4];
    EE_LONG colAttr;
} CamPlaceStatus;

typedef struct {
    char pad0[0xD0];
    CamPlaceStatus placeStatus;
} CamRegion;

typedef struct {
    char pad0[0xD0];
    CamColAttrStatus placeStatus;
} CamColAttrRegion;

typedef struct {
    char pad0[0x150];
    CamColAttrStatus placeStatus;
} OnBossCamera;

/* The camera place status work. xNNN fields are not understood yet. */
typedef struct CameraPlaceStatus {
    char pad000[0xC];
    void *x00C;
    int x010;
    float x014;
    int x018;
    int x01C;
    char x020[0xA0];
    EE_LONG x0C0;
    char pad0C8[0x8];
    char x0D0[0x80];
    char x150[0x60];
    int x1B0;
} CameraPlaceStatus;

void doit_camera_pause_rise(PauseRise *s, int *g, void *arg);
void constructor_camera_pause_rise(void *work);
void init_camera_pause_rise(PauseRiseSetup *work, char *camera);
void request_end_camera_pause_rise(void *arg0);
int is_end_camera_pause_rise(int *arg0);
float get_begin_interp_finish_time_camera_pause_rise(void);
float get_end_interp_finish_time_camera_pause_rise(void);
int get_manage_obj_status_camera_place_status(char *obj);
void init_camera_place_status(void *arg0);
void doit_camera_place_status(PlaceStatus *p, void *arg, void *x, float time);
int get_place_status_camera_place_status(int *arg0);
int get_manage_obj_camera_place_status(void *arg0);
int get_mode_condition_segment_camera_place_status(int *out, int type, CondSrc *s);
int get_hit_camera_region_camera_place_status(void *arg0);
int get_cutout_mode_manager_segment_camera_place_status(int *out, CutoutSrc *s);
int get_cam_region_col_attr_camera_place_status(CamColAttr *attr, CamColAttrRegion *region);
int get_on_boss_camera_col_attr_camera_place_status(CamColAttr *attr, OnBossCamera *camera);
int is_approach_rise_ok_camera_place_status(CamRegion *r);
int is_cliff_rise_ok_camera_place_status(CamRegion *r, char **o);
int is_cliff_rise_delay_camera_place_status(CamRegion *r);
int act_local_vs_ofst_camera_place_status(CamRegion *r, char **o);
int act_horse_look_at_ofst_decrease_camera_place_status(CamRegion *r);
int act_look_at_ofst_cut_camera_place_status(CamRegion *r);

#endif /* GAMECORE_CAMERA_PAUSE_PLACE_H */
