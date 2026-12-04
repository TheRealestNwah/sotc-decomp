typedef int s128 __attribute__((mode(TI)));
typedef float FVEC[4] __attribute__((aligned(16)));

typedef union { s128 q; float f[4]; } U4;
typedef union { int i; float f; } UI;

typedef struct {
    U4 dir;
    UI yaw;
    UI pitch;
    UI on0;
    UI on1;
    float dist;
    float ang0[3];
    float b[8];
    float ang1[3];
    float d[8];
    float e;
    float f;
    UI g;
    UI h;
} CamModeParam;

extern void func_000E8778(char *, char *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern int func_000E7C38(char *, char *, CamModeParam *, void *);

#define DEG 0.0174532924f

/* The block's yaw, pitch and flag fields are unions and the table pointer is read as an int, so
   the stores and the table load keep the Original's order. */
/* Camera mode setup: refreshes the mode work, then fills a parameter block from the current yaw
   and pitch (0xD0, 0xD4) and the mode's table (angles converted from degrees) and starts it. */
static int func_000E85E0(char *cam, char *g, void *arg)
{
    CamModeParam p;
    FVEC dir;
    float yaw;
    float pitch;
    float *src;
    int i;

    func_000E8778(g, cam);
    yaw = *(float *)(g + 0xD0);
    pitch = *(float *)(g + 0xD4);
    GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw, pitch);
    p.dir.q = *(s128 *)dir;
    p.yaw.f = yaw;
    p.pitch.f = pitch;
    p.on0.i = 1;
    p.on1.i = 1;
    src = (float *)*(int *)g;
    p.dist = src[7];
    p.ang0[0] = src[8] * DEG;
    p.ang0[1] = src[9] * DEG;
    p.ang0[2] = src[10] * DEG;
    p.b[0] = src[11];
    p.b[1] = src[12];
    p.b[2] = src[13];
    p.b[3] = src[14];
    p.b[4] = src[15];
    p.b[5] = src[16];
    p.b[6] = src[17];
    p.b[7] = src[18];
    p.ang1[0] = src[20] * DEG;
    p.ang1[1] = src[21] * DEG;
    p.ang1[2] = src[22] * DEG;
    p.d[0] = src[23];
    p.d[1] = src[24];
    p.d[2] = src[25];
    p.d[3] = src[26];
    p.d[4] = src[27];
    p.d[5] = src[28];
    p.d[6] = src[29];
    p.d[7] = src[30];
    p.e = src[34];
    p.f = src[35];
    p.g.i = 0;
    p.h.i = 0;
    return func_000E7C38(cam, g + 4, &p, arg);
}
