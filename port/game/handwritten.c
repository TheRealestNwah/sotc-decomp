/*
 * C versions of the Game modules' Handwritten asm that the port needs and
 * that isn't inline in the Game code (config/handwritten_asm.txt, ADR 0017).
 */

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void cross3(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

/* MANAGER: whether the move from `start` to `end` goes through the face spanned
 * by `edge1` and `edge2` from `corner`. 1: it crosses the face, at *hit. 2: it
 * started behind the face but in front of the one through `inner`, and *hit is
 * `start` pushed back onto the face. *normal is the face's plane. */
int clipVectorPlaneVolume(float *hit, float *normal, const float *start, const float *end, const float *corner,
                          const float *inner, const float *edge1, const float *edge2)
{
    float n[4], p[3], rel[3], across[3], side[3], endDist, startDist, den, u, v;
    int result, i;

    cross3(n, edge2, edge1);
    n[3] = -dot3(n, corner);
    endDist = dot3(n, end) + n[3];
    if (endDist >= 0.0f)
        return 0;
    startDist = dot3(n, start) + n[3];
    if (startDist >= 0.0f) {
        float d = endDist - startDist, t;

        if (__builtin_fabsf(d) < 0.0005f)
            return 0;
        t = endDist / d;
        for (i = 0; i < 3; i++)
            p[i] = start[i] * t + end[i] * (1.0f - t);
        result = 1;
    } else {
        float t;

        if (dot3(n, start) - dot3(n, inner) < 0.0f)
            return 0;
        t = startDist / dot3(n, n);
        for (i = 0; i < 3; i++)
            p[i] = start[i] - n[i] * t;
        result = 2;
    }

    for (i = 0; i < 3; i++)
        rel[i] = p[i] - corner[i];
    cross3(across, edge1, edge2);
    cross3(side, across, edge2);
    den = dot3(side, edge1);
    if (den == 0.0f) /* a face with no area: the VU0 divide never passes it */
        return 0;
    u = dot3(side, rel) / den;
    if (u < -0.00002f)
        return 0;
    cross3(side, across, edge1);
    den = dot3(side, edge2);
    if (den == 0.0f)
        return 0;
    v = dot3(side, rel) / den;
    if (v < -0.00002f || u + v > 1.00002f)
        return 0;

    for (i = 0; i < 3; i++)
        hit[i] = p[i];
    hit[3] = 1.0f;
    for (i = 0; i < 4; i++)
        normal[i] = n[i];
    return result;
}
