#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The camera offset control tables (up to ten): register, free, find the nearest control point, draw. */
#include "port.h"
#include "common.h"

typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    char pad0[0xC];
    int count;
    float *points;
} CtrlTable;

typedef struct { float x, y, z, w; } __attribute__((aligned(8))) V4f;

extern void *memset(void *, int, unsigned int);
extern int GAMEUTIL_is_diff_nearly_equal_zero3D(Vec4 *, Vec4 *, float);
extern void glDrawNull(V4f *, float *, int, float);
#ifdef TARGET_PC
#define glDrawNull(a, b, c, d) ((void (*)(float, void *, void *, int))glDrawNull)(d, a, b, c)
#endif
extern CtrlTable *B_0019FCF8[10];
extern float RO_00180F60;

void reset_camera_vs_ofst_cntrl_param_segment_array(void)
{
    memset(B_0019FCF8, 0, 0x28);
}

static inline float distSq(Vec4 *a, Vec4 *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        o0 = vu0_qmfc2(7);
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(a), "r"(b) : "memory");
#endif
    return r;
}

int get_nearest_camera_vs_ofst_cntrl_position(Vec4 *out, Vec4 *pos, int mode, Vec4 *ref)
{
    Vec4 r __attribute__((aligned(16)));
    register float best REGPIN("$f24") = RO_00180F60; /* pinned to match */
    int found = 0;
    int t;

    r.q = ref->q;
    for (t = 0; t < 10; t++) {
        CtrlTable *table = B_0019FCF8[t];
        if (table != 0) {
            int i;
            float *pts = table->points;
            for (i = 0; i < table->count; i++) {
                float *p = &pts[i * 3];
                Vec4 cand __attribute__((aligned(16)));
                float d;

                *(V4f *)&cand = (V4f){ p[0], p[1], p[2], 1.0f };
                d = distSq(pos, &cand);
                ASM_BARRIER(""); /* keeps the &cand argument ahead of the 0.001f load */
                if (mode == 1) {
                    if (GAMEUTIL_is_diff_nearly_equal_zero3D(&cand, &r, 0.001f) == mode) {
                        d -= 64.0f;
                        if (d < 0.0f)
                            d = 0.0f;
                    }
                }
                if (d < best) {
                    best = d;
                    found = 1;
                    out->q = cand.q;
                }
            }
        }
    }
    return found;
}

void disp_camera_vs_ofst_cntrl_position(int mtx, float alpha)
{
    float color[4];
    V4f pos;
    V4f t;
    CtrlTable *s;
    float (*p)[3];
    int i;
    int j;

    color[0] = 1.0f;
    color[1] = 0.5f;
    color[2] = 0.5f;
    color[3] = alpha;
    for (i = 0; i < 10; i++) {
        s = B_0019FCF8[i];
        if (s == 0)
            continue;
        p = (float (*)[3])s->points;
        for (j = 0; j < s->count; j++) {
            t.x = p[j][0];
            t.y = p[j][1];
            t.z = p[j][2];
            t.w = 1.0f;
            pos = t;
            glDrawNull(&pos, color, mtx, 2.0f);
        }
    }
}

void add_camera_vs_ofst_cntrl_param_segment(void *p)
{
    int i;
    for (i = 0; i < 10; i++) {
        if (B_0019FCF8[i] == 0) {
            B_0019FCF8[i] = p;
            return;
        }
    }
#ifdef TARGET_PC
    {
        __builtin_trap();
    }
#else
    __asm__ __volatile__("break 0");
#endif
}

void free_camera_vs_ofst_cntrl_param_segment(void *p)
{
    int i;
    for (i = 0; i < 10; i++) {
        if (B_0019FCF8[i] == p) {
            B_0019FCF8[i] = 0;
            return;
        }
    }
#ifdef TARGET_PC
    {
        __builtin_trap();
    }
#else
    __asm__ __volatile__("break 0");
#endif
}
