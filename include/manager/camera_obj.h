#ifndef MANAGER_CAMERA_OBJ_H
#define MANAGER_CAMERA_OBJ_H

typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;
typedef struct {
    char pad[8];
    unsigned char type;
} LayoutObj;
typedef struct {
    int pad0;
    int active;
    char pad8[0x3C - 0x8];
    int id;
} CamWork;

char *create_camera_obj(void *sys, void *a1, void *a2, float f);
void set_camera_obj_screen_size(char *camera, int width, int height);
LayoutObj *dynamic_cast_to_camera_obj(LayoutObj *p);
void update_camera_obj(char *cam);
void set_camera_position(char *dst, Vec4 *src);
void set_camera_direction(char *a0, Vec4 *a1);
void set_camera_up_direction(char *a0, Vec4 *a1);
Vec4 *get_camera_position(char *cam);
Vec4 *get_camera_direction(char *cam);
Vec4 *get_camera_up_direction(char *cam);
char *get_camera_obj_layout_class(char *cam);
void *get_clip_screen(char *cam);
void *get_transform_matrix_set(char *cam);
int create_original_view_matrix(char *a, char *b, char *c, char *d);

#endif /* MANAGER_CAMERA_OBJ_H */
