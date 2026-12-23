/* Pad vibration: requests, scaled by the distance to the camera when asked, and the shock voice set file. */
#include "vu0.h"

typedef struct ShockPattern {
    unsigned char data[4];
} ShockPattern;

typedef struct ShockParam {
    char pad0[4];
    short port;
    unsigned short flags;
    float inner;
    float outer;
} ShockParam;

typedef struct Ptn Ptn;
typedef union {
    unsigned short *p;
    unsigned short h[2];
} ShockPointer;

typedef struct {
    ShockPointer base, a, b, c;
} ShockVoiceSet;

extern int **D_001396A0; /* whether vibration is on */
extern int D_001396A4;
extern int D_001396A8;
extern char iosDefaultPadData[];
extern int Shock_Request(void *pad, int port, ShockPattern pattern, int id, int flag);
extern void testGetCamPos(void *, void *);
extern Ptn rootPtn;
extern void *iosMallocAlign(Ptn *, int, int);
extern char *sheetFileGetDataAdrs(void *);
extern void sheetFileRead(void *, void *, int);
extern void Init_ShockVoiceSet(ShockVoiceSet *, unsigned short *);
extern int Shock_SetShockVoiceSet(unsigned int, int);

/* The pattern of every request: the second motor at 0xFF. */
static const ShockPattern defaultPattern = {{0, 0, 0xFF, 0x40}};

static inline float squareLength(float *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

int shockRequestCalcVol(ShockParam *param, float *pos)
{
    ShockPattern pattern = defaultPattern;
    void *pad = iosDefaultPadData + 0x58;
    int port = param->port;
    int result = 0;

    if (param->flags % 2 == 1) {
        float cam[4] __attribute__((aligned(16)));
        float mtx[16] __attribute__((aligned(16)));
        float diff[4] __attribute__((aligned(16)));
        float inner = param->inner * param->inner;
        float outer = param->outer * param->outer;
        float d;

        testGetCamPos(cam, mtx);
        vu0_sub3(diff, pos, cam);
        d = squareLength(diff);
        if (!(d < inner)) {
            if (!(d < outer)) {
                return 0;
            }
            pattern.data[2] = (int)((1.0f - (d - inner) / (outer - inner)) * 255.0f);
        }
    }
    if (D_001396A0 != 0) {
        if (*D_001396A0 != 0)
            result = Shock_Request(pad, port, pattern, D_001396A8++, 0);
    }
    return result;
}

void setVibrationEnableWorkAdrs(int **work)
{
    D_001396A0 = work;
}

int shockRequest(ShockParam *param)
{
    ShockPattern pattern = defaultPattern;
    void *pad = iosDefaultPadData + 0x58;
    int port = param->port;
    int result = 0;

    if (D_001396A0 != 0) {
        if (*D_001396A0 != 0)
            result = Shock_Request(pad, port, pattern, D_001396A4++, 0);
    }
    return result;
}

int svdLoadFile(void *file, int unused, int size)
{
    unsigned short *buffer = iosMallocAlign(&rootPtn, size, 16);
    ShockVoiceSet *voice = iosMallocAlign(&rootPtn, sizeof(ShockVoiceSet), 16);
    unsigned int bank = *(unsigned int *)((char *)file + 8);
    char *metadata = sheetFileGetDataAdrs(file);
    sheetFileRead(file, buffer, size);
    Init_ShockVoiceSet(voice, buffer);
    Shock_SetShockVoiceSet(bank, (int)voice);
    *(ShockVoiceSet **)(metadata + 0xC) = voice;
    return 0;
}
