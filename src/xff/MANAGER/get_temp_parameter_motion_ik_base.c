#include "port.h"
#include "vu0.h"
#include "motion_ik.h"

extern void *DldSysUndefSymbol;
extern void GAMEUTIL_convert_from_lw_to_game_coord(void *);

struct IkWork {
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
};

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

void get_temp_parameter_motion_ik_base(IkTemp *out, IkInterest *ik)
{
    FVEC tmp;
    IkWork *work = ik->work;
    char *params = resourceData(work->ref);
    register int idx REGPIN("$5");
    unsigned int nodeOffset;
    float *pos;
    register float w REGPIN("$f3");
    register unsigned int offsets REGPIN("$3");

    if (*(int *)(params + 0x10) == 0) {
        idx = work->index;
        vu0_quatConj(tmp, idx * 16u + work->quats);
        vu0_quatMul(out->q, (float *)(idx * 16u + work->rotations), tmp);
        /* Keep the index live through the node offset calculation. */
        nodeOffset = idx * 64u;
        ASM_BARRIER("" : "+r"(nodeOffset) : "r"(idx));
        vu0_quatMul(out->q, out->q, (float *)(nodeOffset + work->base->nodes + 0x20));
        offsets = work->offsets;
    } else {
        register unsigned int base REGPIN("$4");

        base = work->rotations;
        idx = work->index;
        nodeOffset = idx * 64u;
        ASM_BARRIER("" : "+r"(nodeOffset) : "r"(idx));
        *(s128 *)out->q = *(s128 *)(idx * 16u + base);

        offsets = work->offsets;
    }

    /* Prepare the conversion argument and homogeneous coordinate before the copy. */
    pos = out->pos;
    w = 1.0f;
    ASM_BARRIER("" : "+r"(pos), "+f"(w), "+r"(offsets));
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
