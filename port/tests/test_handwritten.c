#include "check.h"

int clipVectorPlaneVolume(float *hit, float *normal, const float *start, const float *end, const float *corner,
                          const float *inner, const float *edge1, const float *edge2);

int main(void)
{
    /* The face is the triangle (0,0,0) (1,0,0) (0,1,0), its normal +z. */
    const float corner[4] = { 0, 0, 0, 1 }, e1[4] = { 0, 1, 0, 0 }, e2[4] = { 1, 0, 0, 0 };
    const float inner[4] = { 0, 0, -1, 1 };
    float start[4] = { 0.25f, 0.25f, 1, 1 }, end[4] = { 0.25f, 0.25f, -1, 1 }, hit[4], n[4];

    CHECK_EQ(clipVectorPlaneVolume(hit, n, start, end, corner, inner, e1, e2), 1);
    CHECK(hit[0] == 0.25f && hit[2] == 0.0f && hit[3] == 1.0f);
    CHECK(n[2] == 1.0f && n[3] == 0.0f);
    CHECK_EQ(clipVectorPlaneVolume(hit, n, end, start, corner, inner, e1, e2), 0); /* ends in front */

    start[2] = -0.5f; /* already behind the face, but in front of inner */
    CHECK_EQ(clipVectorPlaneVolume(hit, n, start, end, corner, inner, e1, e2), 2);
    CHECK(hit[2] == 0.0f);

    start[0] = end[0] = 0.9f; /* past the third side */
    CHECK_EQ(clipVectorPlaneVolume(hit, n, start, end, corner, inner, e1, e2), 0);
    return check_finish("test_handwritten");
}
