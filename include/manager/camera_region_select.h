#ifndef MANAGER_CAMERA_REGION_SELECT_H
#define MANAGER_CAMERA_REGION_SELECT_H

typedef int s128 __attribute__((mode(TI)));

void *get_apply_camera_region(int layoutId, int type, unsigned long key, void *arg, void *camera,
                              int boss);
void disp_object_animation_camera_region_group(int mode, int arg);
int get_max_object_animation_camera_region(void);
int get_cur_total_object_animation_camera_region(void);
int *get_col_attr_cam_region_select_flag(void);
int *get_col_attr_cam_region_select_index(void);

#endif /* MANAGER_CAMERA_REGION_SELECT_H */
