typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; } U4;
typedef union { int i; float f; } UI;

typedef struct {
    U4 dir;
    float yaw;
    float pitch;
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

extern void *func_000ED2E8(void *);
extern void func_000ED110(void *, void *, void *, void *);
extern void func_000ED1F8(void *, void *, void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch_limit_clip(int, int, float, float, float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern int func_000E7C38(char *, char *, CamModeParam *, void *);

#define DEG 0.0174532924f

/* Camera mode setup: updates the mode work, turns the requested direction (0x80) into yaw and
   pitch, steps them by the mode's speeds (falling back to the camera's current direction at
   0xF20), and starts the mode with a parameter block filled from the mode table. The flag
   fields are unions so their stores keep their place among the float copies, as in the
   Original. */
static int func_000E8BF8(char *cam, char *g, void *arg)
{
    struct {
        float v[4];
        CamModeParam p;
        float tmp[4];
        U4 dir;
        float yaw;
        float pitch;
    } L;
    float *src;
    float *py;
    float *pp;
    char *w;
    float yawSpd;
    float pitchSpd;
    float pmin;
    float pmax;
    int ok;
    int mode;

    ok = 0;
    w = g + 0x10;
    src = *(float **)g;
    {
        void *t = func_000ED2E8(L.tmp);
        L.v[0] = src[4];
        L.v[1] = src[5];
        L.v[2] = src[6];
        L.v[3] = src[7];
        func_000ED110(w, L.v, t, L.tmp);
    }
    func_000ED1F8(w, L.v, cam);
    yawSpd = src[20];
    mode = *(int *)(w + 0x60);
    py = &L.yaw;
    pp = &L.pitch;
    pmin = src[32];
    pmax = src[33];
    pitchSpd = src[34];
    if (mode == 1 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, g + 0x80) == mode) {
        ok = 1;
        L.yaw = GAMEUTIL_increase_yaw(0, L.yaw, yawSpd * DEG);
        L.pitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, L.pitch, pitchSpd * DEG, pmin * DEG, pmax * DEG);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, L.yaw, L.pitch);
    }
    if (ok == 0 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam + 0xF20) == 1) {
        {
            register float y asm("$f12") = *py;
            register float z asm("$f13") = 0.0f;
            *py = GAMEUTIL_increase_yaw(0, y, z);
        }
        *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, 0.0f, pmin * DEG, pmax * DEG);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, *py, *pp);
    }
    L.p.dir.q = L.dir.q;
    L.p.yaw = L.yaw;
    L.p.pitch = L.pitch;
    L.p.on0.i = 1;
    L.p.on1.i = 1;
    L.p.dist = src[8];
    L.p.ang0[0] = src[9] * DEG;
    L.p.ang0[1] = src[10] * DEG;
    L.p.ang0[2] = src[11] * DEG;
    L.p.b[0] = src[12];
    L.p.b[1] = src[13];
    L.p.b[2] = src[14];
    L.p.b[3] = src[15];
    L.p.b[4] = src[16];
    L.p.b[5] = src[17];
    L.p.b[6] = src[18];
    L.p.b[7] = src[19];
    L.p.ang1[0] = src[21] * DEG;
    L.p.ang1[1] = src[22] * DEG;
    L.p.ang1[2] = src[23] * DEG;
    L.p.d[0] = src[24];
    L.p.d[1] = src[25];
    L.p.d[2] = src[26];
    L.p.d[3] = src[27];
    L.p.d[4] = src[28];
    L.p.d[5] = src[29];
    L.p.d[6] = src[30];
    L.p.d[7] = src[31];
    L.p.e = src[35];
    L.p.f = src[36];
    L.p.g.i = 0;
    L.p.h.i = 0;
    return func_000E7C38(cam, g + 0x90, &L.p, arg);
}
