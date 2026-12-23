#ifndef MANAGER_TRANSFORM_MATRIX_SET_H
#define MANAGER_TRANSFORM_MATRIX_SET_H

#include "manager/clip_screen.h"

/* Matrices between world (W), view (V), clip (C) and screen (S) space. */
typedef struct {
    ClipMatrix wv;
    ClipMatrix vc;
    ClipMatrix cs;
    ClipMatrix wvc;
    ClipMatrix vcs;
    ClipMatrix vcs128;
    ClipMatrix vcs256;
    ClipMatrix wvcs;
    ClipMatrix scissorVc;
    ClipMatrix scissorWvc;
} TransformMatrixSet;

void *get_WV_matrix(TransformMatrixSet *set);
void *get_VC_matrix(TransformMatrixSet *set);
void *get_CS_matrix(TransformMatrixSet *set);
void *get_WVC_matrix(TransformMatrixSet *set);
void *get_VCS_matrix(TransformMatrixSet *set);
void *get_WVCS_matrix(TransformMatrixSet *set);
void *get_scissor_VC_matrix(TransformMatrixSet *set);
void *get_scissor_WVC_matrix(TransformMatrixSet *set);
TransformMatrixSet *create_transform_matrix_set(void *heap);
void check_free_transform_matrix_set(TransformMatrixSet **pp);
void update_transform_matrix_set(TransformMatrixSet *set, void *view, ClipScreen *screen);

#endif /* MANAGER_TRANSFORM_MATRIX_SET_H */
