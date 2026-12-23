/* A camera's matrix set: the view, clip and screen matrices and their products. */
#include "manager/transform_matrix_set.h"

extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void *memset(void *, int, unsigned int);
extern void *get_view_matrix(void *);
extern void iosCopyMatrix(void *, void *);

static inline void mulMatrix(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

void *get_WV_matrix(TransformMatrixSet *set)
{
    return set->wv;
}

void *get_VC_matrix(TransformMatrixSet *set)
{
    return set->vc;
}

void *get_CS_matrix(TransformMatrixSet *set)
{
    return set->cs;
}

void *get_WVC_matrix(TransformMatrixSet *set)
{
    return set->wvc;
}

void *get_VCS_matrix(TransformMatrixSet *set)
{
    return set->vcs;
}

void *get_WVCS_matrix(TransformMatrixSet *set)
{
    return set->wvcs;
}

void *get_scissor_VC_matrix(TransformMatrixSet *set)
{
    return set->scissorVc;
}

void *get_scissor_WVC_matrix(TransformMatrixSet *set)
{
    return set->scissorWvc;
}

TransformMatrixSet *create_transform_matrix_set(void *heap)
{
    TransformMatrixSet *set = iosMallocAlign(heap, sizeof(TransformMatrixSet), 0x10);

    memset(set, 0, sizeof(TransformMatrixSet));
    return set;
}

void check_free_transform_matrix_set(TransformMatrixSet **pp)
{
    TransformMatrixSet *set = *pp;

    if (set != 0) {
        iosFree(set);
        *pp = 0;
    }
}

void update_transform_matrix_set(TransformMatrixSet *set, void *view, ClipScreen *screen)
{
    iosCopyMatrix(set->wv, get_view_matrix(view));
    iosCopyMatrix(set->vc, get_clip_matrix(screen));
    iosCopyMatrix(set->cs, get_screen_matrix(screen));
    mulMatrix(set->wvc, set->vc, set->wv);
    mulMatrix(set->vcs, set->cs, set->vc);
    mulMatrix(set->vcs128, get_screen_matrix128(screen), set->vc);
    mulMatrix(set->vcs256, get_screen_matrix256(screen), set->vc);
    mulMatrix(set->wvcs, set->cs, set->wvc);
    iosCopyMatrix(set->scissorVc, get_scissor_clip_matrix(screen, 0));
    mulMatrix(set->scissorWvc, set->scissorVc, set->wv);
}
