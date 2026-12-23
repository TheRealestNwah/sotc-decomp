#ifndef MANAGER_CAMERA_REGION_H
#define MANAGER_CAMERA_REGION_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4;
typedef union {
    s128 q;
    struct {
        float x, y, z, w;
    } f;
} QVec;
typedef struct {
    char pad[0x90];
    QVec scale;
} LayoutClass;
typedef struct {
    int unk0;
    int objectId;
    int parentKind; /* 1 or 2: the parent object is a boss */
    int kind;       /* 10000 always clear, 10001 clear once the parent is behind the camera */
    int priority;
    float hitOffset;
    float changeGraceTime;
} CameraRegionMetadata;
typedef struct {
    int type;
    int shape;
    EE_LONG unk8;
    void *object;
    CameraRegionMetadata *metadata;
    char pad18[8];
    Vec4 region;
} CameraRegion;

int get_view_matrix(int arg0);
void disp_camera_region(CameraRegion *region, float alpha, void *mode, int count);
void constructor_camera_region(CameraRegion *r);
CameraRegion *create_and_init_camera_region(int type, int shape, EE_LONG unk8, void *object, CameraRegionMetadata *metadata, void *heap);
void check_free_camera_region(void **arg0);
void doit_camera_region(CameraRegion *r, void *obj, float t);
int is_clear_camera_region_condition(float *pos, CameraRegion *region, void *arg, void *camera, int boss);
int get_manage_object_id_camera_region(CameraRegion *region);
int is_parent_obj_boss_camera_region(CameraRegion *region);
int get_priority_camera_region(CameraRegion *region);
float get_change_grace_time_camera_region(CameraRegion *region);
float get_hit_region_ofst_camera_region(CameraRegion *region);
int get_region_type_camera_region(CameraRegion *region);
int is_have_region_camera_region(CameraRegion *region);

#endif /* MANAGER_CAMERA_REGION_H */
