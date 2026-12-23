#ifndef MANAGER_CLIP_SCREEN_H
#define MANAGER_CLIP_SCREEN_H

typedef float ClipMatrix[4][4];
typedef struct ClipScreen {
    int width;
    int height;
    float aspect;
    float viewAngle;
    ClipMatrix clip;
    ClipMatrix clip128;
    ClipMatrix clip256;
    ClipMatrix clipFovIgnore;
    ClipMatrix screen;
    ClipMatrix screen128;
    ClipMatrix screen256;
    int scissorW[2];
    int scissorH[2];
    ClipMatrix scissorClip[2];
} ClipScreen;

ClipScreen *create_clip_screen(int heap, int width, int height, float angle);
void check_free_clip_screen(ClipScreen **pp);
void set_screen_size(ClipScreen *p, int width, int height);
void set_screen_wide_and_progressive(int wide, int progressive);
void set_view_angle(ClipScreen *p, float angle);
void set_scissor_screen_size(ClipScreen *p, int i, int width, int height);
int get_screen_width(ClipScreen *p);
int get_screen_height(ClipScreen *p);
float get_aspect_ratio(ClipScreen *p);
float get_view_angle(ClipScreen *p);
float get_dist_from_eye_to_screen(ClipScreen *p);
float get_near_clip_z_clip_screen(void);
float get_far_clip_z_clip_screen(void);
float get_z_buf_min_clip_screen(void);
float get_z_buf_max_clip_screen(void);
void create_original_clip_matrix(float *m, float angle, float width, float near, float far);
void update_clip_screen(ClipScreen *p);
void create_directX_projection_matrix(float *m, float fov, float aspect, float zNear, float zFar);
void *get_screen_size_scale_screen_matrix(void);
void *get_clip_matrix(ClipScreen *p);
void *get_clip_matrix128(ClipScreen *p);
void *get_clip_matrix256(ClipScreen *p);
void *get_clip_matrix_fovignore(ClipScreen *p);
void *get_screen_matrix(ClipScreen *p);
void *get_screen_matrix128(ClipScreen *p);
void *get_screen_matrix256(ClipScreen *p);
void *get_scissor_clip_matrix(ClipScreen *p, int i);

#endif /* MANAGER_CLIP_SCREEN_H */
