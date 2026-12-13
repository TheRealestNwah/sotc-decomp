#include "manager/neck_turn.h"

extern void *DldSysUndefSymbol;
extern void GAMEUTIL_convert_from_lw_to_game_coord(void *);

typedef struct {
    int unk00;
    unsigned int quats;
    unsigned int offsets;
    unsigned int rotations;
    struct {
        int pad[2];
        unsigned int nodes;
    } *base;
    int index;
    unsigned int *ref;
} IkWork;

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;

    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

static inline void quatMul(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
}

void get_temp_parameter_motion_ik_base(IkTemp *out, IkInterest *ik)
{
    FVEC tmp;
    IkWork *work = (IkWork *)ik->unk00;
    char *params = resourceData(work->ref);
    register int idx asm("$5");
    unsigned int nodeOffset;
    float *pos;
    register float w asm("$f3");
    register unsigned int offsets asm("$3");

    if (*(int *)(params + 0x10) == 0) {
        idx = work->index;
        __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                             "vsubw.x vf5, vf0, vf0w\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "sqc2 vf11, 0x0(%1)\n"
                             : : "r"(idx * 16u + work->quats), "r"(tmp) : "memory");
        quatMul(out->q, (float *)(idx * 16u + work->rotations), tmp);
        /* Keep the index live through the node offset calculation. */
        nodeOffset = idx * 64u;
        __asm__("" : "+r"(nodeOffset) : "r"(idx));
        quatMul(out->q, out->q, (float *)(nodeOffset + work->base->nodes + 0x20));
        offsets = work->offsets;
    } else {
        register unsigned int base asm("$4");

        base = work->rotations;
        idx = work->index;
        nodeOffset = idx * 64u;
        __asm__("" : "+r"(nodeOffset) : "r"(idx));
        *(s128 *)out->q = *(s128 *)(idx * 16u + base);

        offsets = work->offsets;
    }

    /* Prepare the conversion argument and homogeneous coordinate before the copy. */
    pos = out->pos;
    w = 1.0f;
    __asm__("" : "+r"(pos), "+f"(w), "+r"(offsets));
    *(s128 *)out->ofs = *(s128 *)(nodeOffset + offsets + 0x30);
    out->pos[0] = *(float *)(params + 0x18);
    out->pos[1] = *(float *)(params + 0x1C);
    out->pos[2] = *(float *)(params + 0x20);
    out->pos[3] = w;
    out->axisZ[0] = *(float *)(params + 0x24);
    out->axisZ[1] = *(float *)(params + 0x28);
    out->axisZ[2] = *(float *)(params + 0x2C);
    out->axisZ[3] = 0;
    out->axisY[0] = *(float *)(params + 0x30);
    out->axisY[1] = *(float *)(params + 0x34);
    out->axisY[2] = *(float *)(params + 0x38);
    out->axisY[3] = 0;
    GAMEUTIL_convert_from_lw_to_game_coord(pos);
    GAMEUTIL_convert_from_lw_to_game_coord(out->axisZ);
    GAMEUTIL_convert_from_lw_to_game_coord(out->axisY);
    out->ratio_max = *(float *)(params + 0x60) * 0.017453293f;
    out->yaw_max = *(float *)(params + 0x64) * 0.017453293f;
    out->yaw_min = *(float *)(params + 0x68) * 0.017453293f;
    out->yaw_thr = *(float *)(params + 0x6C) * 0.017453293f;
    out->pitch_max = *(float *)(params + 0x70) * 0.017453293f;
    out->blend_max = *(float *)(params + 0x74) * 0.017453293f;
}
