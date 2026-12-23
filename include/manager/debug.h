#ifndef MANAGER_DEBUG_H
#define MANAGER_DEBUG_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

int DEBUG_update_direction(s128 *out, s128 *in, int pad2);
char *DEBUG_get_cur_using_anb_file_name(void *chr, char *dflt);
float DEBUG_disp_object_info(void *obj, void *ctx, float x, float y, float dy);
void DEBUG_disp_ray(s128 *a, s128 *b, int mode, s128 *c, float alpha, int t0);
void DEBUG_disp_cylinder_object(float *pos, float *quat, void *color, void *mode, float axis, float radius, float height);
float DEBUG_disp_collision_attribute_info(unsigned EE_LONG a, void *ctx, float x, float y, float h);
void DEBUG_disp_center_collision_attribute_info(unsigned EE_LONG a, void *ctx);
void doit_debug_utility(float fparg0);
void disp_debug_utility(void);
void DEBUG_set_update_position_method_pointer(int (*arg0)(s128 *, s128 *));
int DEBUG_is_locking_debug_camera(void);
int DEBUG_update_position(s128 *out, s128 *in);
void DEBUG_get_2d_font_disp_position(float *arg0, float *arg1, float fparg0, float fparg1);
float DEBUG_get_2d_font_default_height_offset(void);
char *DEBUG_get_cntrl_mode_name(void *actor, char *def);
char *DEBUG_get_latest_motion_name(void *actor, char *def);
char *DEBUG_get_base_name(char *s);
char *DEBUG_get_base_name_extention_cut(char *path);
char *DEBUG_get_parent_layout_name(void *actor, char *def);
void DEBUG_disp_region_object(int type, float *pos, float *quat, void *color, void *mode, float x, float y, float z);
void DEBUG_disp_sphere_object(float *pos, float *quat, void *color, void *mode, float sx, float sy, float sz);
void DEBUG_disp_box_object(float *pos, float *quat, float *size, float *color);
float DEBUG_disp_collision_attribute_info_extend(void *obj, void *ctx, float x, float y, float lineHeight);
float DEBUG_disp_collision_name(void *obj, void *ctx, float x, float y, float lineHeight);

#endif /* MANAGER_DEBUG_H */
