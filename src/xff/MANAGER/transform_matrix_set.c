/* A camera's matrix set: the view, clip and screen matrices and their products. */
#include "vu0.h"
#include "manager/transform_matrix_set.h"

extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void *memset(void *, int, unsigned int);
extern void *get_view_matrix(void *);
extern void iosCopyMatrix(void *, void *);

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
    vu0_mulMatrix(set->wvc, set->vc, set->wv);
    vu0_mulMatrix(set->vcs, set->cs, set->vc);
    vu0_mulMatrix(set->vcs128, get_screen_matrix128(screen), set->vc);
    vu0_mulMatrix(set->vcs256, get_screen_matrix256(screen), set->vc);
    vu0_mulMatrix(set->wvcs, set->cs, set->wvc);
    iosCopyMatrix(set->scissorVc, get_scissor_clip_matrix(screen, 0));
    vu0_mulMatrix(set->scissorWvc, set->scissorVc, set->wv);
}
