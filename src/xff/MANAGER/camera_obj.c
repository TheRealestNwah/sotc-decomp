/* Camera objects: the layout object holding a camera's position, direction,
 * up direction, clip screen and transform matrix set. */

#include "vu0.h"
#include "manager/camera_obj.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern void *memset(void *, int, unsigned int);
extern char *_isysCreateObj(void *, int, int, int, void *, int);
extern void isysInitISYSLetterObj(void *);
extern void isysFlushISYSLetterObj(void *);
extern void InitLayoutObj(void *, void *);
extern int GetLayoutObjWorkSize(CamWork *);
extern int create_clip_screen(void *, void *, void *, float);
extern int create_transform_matrix_set(void *);
extern void check_free_clip_screen(void *);
extern void check_free_transform_matrix_set(void *);
extern void set_screen_size(void *, int, int);
extern void update_clip_screen(int);
extern void update_transform_matrix_set(int, void *, int);
extern void *get_WV_matrix(void *);
extern void iosUnitMatrix(void *);
extern void iosCopyMatrix(void *, void *);
extern void GetQuaternionFromMatrix(void *, void *);
extern int iosSetCameraMatrix();

static int func_000E7CA8(CamWork *w);
static void T_000E7CE8(void *obj);

char *create_camera_obj(void *sys, void *a1, void *a2, float f)
{
    Vec4 pos;
    Vec4 dir;
    Vec4 up;
    char layout[0x80];
    CameraObj *obj;

    memset(&pos, 0, 0x10);
    pos.f[3] = 1.0f;
    memset(&dir, 0, 0x10);
    dir.f[2] = 1.0f;
    memset(&up, 0, 0x10);
    up.f[1] = 1.0f;
    obj = _isysCreateObj(sys, 0x11, 0x260, func_000E7CA8((CamWork *)layout), T_000E7CE8, 0x10);
    isysInitISYSLetterObj(obj);
    InitLayoutObj(obj, layout);
    set_camera_position(obj, &pos);
    set_camera_direction(obj, &dir);
    set_camera_up_direction(obj, &up);
    obj->clipScreen = create_clip_screen(sys, a1, a2, f);
    obj->transformMatrixSet = create_transform_matrix_set(sys);
    update_camera_obj(obj);
    return obj;
}

/* Copies the camera into its layout class: position, orientation and the
 * world-view matrices. */
static void func_000E7930(CameraObj *cam)
{
    Vec4 m[4];
    char *lc;
    void *tm;
    Vec4 *pos;

    lc = get_camera_obj_layout_class(cam);
    tm = get_transform_matrix_set(cam);
    pos = get_camera_position(cam);
    (*(Vec4 **)(lc + 0x134))->q = pos->q;
    iosUnitMatrix(m);
    m[2].q = get_camera_direction(cam)->q;
    vu0_scale4(&m[1], get_camera_up_direction(cam), -1.0f);
    vu0_cross(&m[0], &m[1], &m[2]);
    vu0_normalize3(&m[0], &m[0]);
    vu0_cross(&m[1], &m[2], &m[0]);
    GetQuaternionFromMatrix(*(void **)(lc + 0x13C), m);
    (*(Vec4 **)(lc + 0x154))->q = (*(Vec4 **)(lc + 0x13C))->q;
    iosCopyMatrix(*(void **)(lc + 0x168), *(void **)(lc + 0x164));
    iosCopyMatrix(*(void **)(lc + 0x164), get_WV_matrix(tm));
    vu0_invert(*(void **)(lc + 0x158), *(void **)(lc + 0x164));
    iosCopyMatrix(*(void **)(lc + 0x15C), *(void **)(lc + 0x158));
    vu0_mulMatrix(*(void **)(lc + 0x16C), *(void **)(lc + 0x158), *(void **)(lc + 0x168));
}

void set_camera_obj_screen_size(CameraObj *camera, int width, int height)
{
    set_screen_size(*(void **)&camera->clipScreen, width, height);
}

LayoutObj *dynamic_cast_to_camera_obj(LayoutObj *p)
{
    if (p->type != 0x11) {
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        }
#else
        __asm__ __volatile__("break 0");
#endif
        return 0;
    }
    return p;
}

void update_camera_obj(CameraObj *cam)
{
    create_original_view_matrix(cam->viewMatrix, (char *)&cam->position, (char *)&cam->direction, (char *)&cam->up);
    update_clip_screen(cam->clipScreen);
    update_transform_matrix_set(cam->transformMatrixSet, cam, cam->clipScreen);
    func_000E7930(cam);
}

void set_camera_position(CameraObj *dst, Vec4 *src)
{
    dst->position.q = src->q;
}

void set_camera_direction(CameraObj *a0, Vec4 *a1)
{
    vu0_normalize3((char *)&a0->direction, a1);
}

void set_camera_up_direction(CameraObj *a0, Vec4 *a1)
{
    vu0_normalize3((char *)&a0->up, a1);
}

Vec4 *get_camera_position(CameraObj *cam)
{
    return &cam->position;
}

Vec4 *get_camera_direction(CameraObj *cam)
{
    return &cam->direction;
}

Vec4 *get_camera_up_direction(CameraObj *cam)
{
    return &cam->up;
}

char *get_camera_obj_layout_class(CameraObj *cam)
{
    return cam->layout;
}

void *get_clip_screen(CameraObj *cam)
{
    return *(void **)&cam->clipScreen;
}

void *get_transform_matrix_set(CameraObj *cam)
{
    return *(void **)&cam->transformMatrixSet;
}

int create_original_view_matrix(char *a, char *b, char *c, char *d)
{
#ifdef TARGET_PC
    ((void (*)(void *, void *, void *, void *))iosSetCameraMatrix)(a, b, c, d);
    return 0;
#else
    return iosSetCameraMatrix(a, b, c, d);
#endif
}

static int func_000E7CA8(CamWork *w)
{
    memset(w, 0, 0x7C);
    w->active = 1;
    w->id = -1;
    return GetLayoutObjWorkSize(w);
}

/* Delete callback of a camera object. */
static void T_000E7CE8(void *obj)
{
    CameraObj *cam = (CameraObj *)dynamic_cast_to_camera_obj(obj);

    if (cam) {
        isysFlushISYSLetterObj(cam);
        check_free_clip_screen(&cam->clipScreen);
        check_free_transform_matrix_set(&cam->transformMatrixSet);
    }
}
