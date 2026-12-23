#ifndef MANAGER_CAMERA_REGION_MANAGER_H
#define MANAGER_CAMERA_REGION_MANAGER_H

#include "port.h"
#include "manager/camera_region.h"

typedef struct {
    const char *name;
    char pad4[0x24];
} CameraRegionDefinition;

CameraRegion *is_this_camera_region_alive(CameraRegion *region, int id);
void init_camera_region_manager(void);
void doit_camera_region_manager(void *arg, float t);
CameraRegionDefinition *get_camera_region_resource_id_by_name(unsigned int *resource, const char *name);
int add_object_animation_camera_region(void *obj, CameraRegionMetadata *metadata, int shape);
int delete_object_animation_camera_region(void *obj);
void *get_apply_camera_region(void *obj, int type, unsigned EE_LONG key, CameraRegion *current, void *camera, int boss);
void disp_object_animation_camera_region_group(int mode, int count);
int get_max_object_animation_camera_region(void);
int get_cur_total_object_animation_camera_region(void);
int *get_col_attr_cam_region_select_flag(void);
int *get_col_attr_cam_region_select_index(void);

#endif /* MANAGER_CAMERA_REGION_MANAGER_H */
