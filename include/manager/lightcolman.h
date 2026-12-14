#ifndef MANAGER_LIGHTCOLMAN_H
#define MANAGER_LIGHTCOLMAN_H

/* Light collection manager (LoopExecPreLightColMan .. SetGeoDispClassLightColMan). Its
   0xBD0-byte work area lives at B_00148CF0 and is copied to the scratchpad (0x70000000)
   for each frame; D_00136C00 points at whichever copy is current. */

typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct GlobalLight {
    unsigned char unknown[0x114];
    const char *name;
} GlobalLight;

typedef struct LightCollection {
    Vec4 position;
    float inner;
    float outer;
    int flags;
    unsigned char unknown01C[0x530 - 0x1C];
    int count;
    unsigned char unknown534[0x540 - 0x534];
    GlobalLight *selected;
} LightCollection;

extern char B_00148CF0[];
extern char *D_00136C00;

void LoopExecPreLightColMan(void);
void InitStageLightColMan(s128 *q, float *col, int type);
char *GetLightColMan(void);
void InitLightColMan(void);
void LoopExecAfterLightColMan(void);
void TaskExecLightColMan(void);
void SetCameraReverbFlag(Vec4 *position);
int SetGeoDispClassLightColMan(char *object);

#endif
