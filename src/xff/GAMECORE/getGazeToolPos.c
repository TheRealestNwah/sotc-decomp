#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

extern s128 B_001A5A50;
extern int DEBUG_is_locking_debug_camera(void);
extern int DebugGlobalMoveWith2ndController(float *out, float *in);
extern char padManagerData[];
extern char *iosgluGetCameraContext(void);

static void func_00107C60(void);
static void func_00107CA0(void);

void getGazeToolPos(s128 *out)
{
    *out = B_001A5A50;
}

static void func_00107C60(void)
{
    if (DEBUG_is_locking_debug_camera()) {
        DebugGlobalMoveWith2ndController((float *)&B_001A5A50, (float *)&B_001A5A50);
    }
}

static void func_00107CA0(void)
{
    char *cam;

    if (*(int *)(padManagerData + 8) & 0x20) {
        cam = iosgluGetCameraContext();
        vu0_scale3(&B_001A5A50, cam + 0x150, 15.0f);
        vu0_add3(&B_001A5A50, cam + 0x140, &B_001A5A50);
        ((float *)&B_001A5A50)[3] = 1.0f;
    }
}
