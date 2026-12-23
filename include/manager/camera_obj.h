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
/* A camera object. */
typedef struct CameraObj {
    char pad000[0x20];
    char layout[0x1C0];
    Vec4 position;
    Vec4 direction;
    Vec4 up;
    char viewMatrix[0x40];
    int clipScreen;
    int transformMatrixSet;
    char pad258[0x8];
} CameraObj;

void set_camera_obj_screen_size(CameraObj *camera, int width, int height);
LayoutObj *dynamic_cast_to_camera_obj(LayoutObj *p);
void update_camera_obj(CameraObj *cam);
void set_camera_position(CameraObj *dst, Vec4 *src);
void set_camera_direction(CameraObj *a0, Vec4 *a1);
void set_camera_up_direction(CameraObj *a0, Vec4 *a1);
Vec4 *get_camera_position(CameraObj *cam);
Vec4 *get_camera_direction(CameraObj *cam);
Vec4 *get_camera_up_direction(CameraObj *cam);
char *get_camera_obj_layout_class(CameraObj *cam);
void *get_clip_screen(CameraObj *cam);
void *get_transform_matrix_set(CameraObj *cam);
int create_original_view_matrix(char *a, char *b, char *c, char *d);

#endif /* MANAGER_CAMERA_OBJ_H */
