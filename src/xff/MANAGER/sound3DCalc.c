#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    char unknown00[8];
    unsigned int unknown08_0 : 18;
    unsigned int param : 10;
    unsigned int unknown08_28 : 4;
} SoundSource;

typedef struct {
    char unknown00[0x44];
    SoundSource *source;
} Sound3D;

typedef struct {
    float inner;
    float mid;
    float outer;
} SeParam;

typedef struct {
    char unknown00[8];
    int file;
} SeParamFile;

extern SeParamFile *EditWorkDefaultFile_seParam;
extern char *getEditWorkInitData(int);
extern void iosInverseMatrix(void *, void *);
extern void iosApplyRotMatrix(Vec4 *, void *, Vec4 *);
extern void iosGetStabXZVector(Vec4 *, Vec4 *);
extern void sndSepSetVol(Sound3D *, float);
extern void sndSepSetPan(Sound3D *, float);

void sound3DCalc(Sound3D *s, Vec4 *pos, Vec4 *cam, void *mtx)
{
    Vec4 d;
    Vec4 dir;
    float dist2;
    SeParam *p;
    float a, b, c, min, vol, pan;
    int idx = s->source->param;

    p = (SeParam *)(getEditWorkInitData(EditWorkDefaultFile_seParam->file) + idx * 12);
    if (cam == 0)
        return;
    vu0_sub3(&d, pos, cam);
    dist2 = vu0_lengthSq3(&d);
    iosInverseMatrix(mtx, mtx);
    iosApplyRotMatrix(&dir, mtx, &d);
    iosGetStabXZVector(&dir, &dir);
    a = p->inner * p->inner;
    b = p->mid * p->mid;
    c = p->outer * p->outer;
    min = (a < b) ? a : b;
    if (dist2 < min) {
        vol = 1.0f;
    } else if (dist2 < b || c == 0.0f) {
        vol = 1.0f / (dist2 / b + 1.0f);
    } else if (!(dist2 < c)) {
        vol = 0.0f;
    } else {
        vol = 0.0f;
        if (!(c <= b))
            vol = 1.0f / ((dist2 - b) / (c = c - b) + 1.0f) - 0.5f;
    }
    if (p->inner < 0.0f)
        vol = 1.0f - vol;
    pan = dir.f[0];
    sndSepSetVol(s, vol);
    sndSepSetPan(s, pan);
}
