#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pos;
    Vec4 rot;
    char pad20[0x28];
    float height;
    char pad4C[4];
    int type;
    float angle;
    float ratio;
} JudgeVolumeInfo;

void GetCenterPositionOfJudgeVolumeInfo(Vec4 *out, JudgeVolumeInfo *info)
{
    Vec4 m[4];
    Vec4 *mp;
    float h;

    switch (info->type) {
    case 0:
        mp = m;
        if (!(info->angle > 5.969026f) || info->ratio != 0.0f) {
            vu0_quatToRotation(mp, &info->rot);
            vu0_setTrans(mp, &info->pos);
            vu0_clear(out);
            h = info->height * 0.5f;
            out->f[2] = info->ratio * h + h;
            vu0_apply(out, m, out);
            break;
        }
    case 1:
        out->q = info->pos.q;
        break;
    }
}
