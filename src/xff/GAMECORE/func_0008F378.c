/* Clamps the (a, b) direction pair against the c/d limits and forwards it to func_0008E918. a and b have their addresses taken (p, pb), so gcc homes them on the stack from $f12/$f13 at entry and reloads a for the final call; ra = 0.0f comes first so the zero is built before the first clamp. The 0.0436332 literal is biased up a quarter ulp: gcc 2.96 rounds the exact one 1 ulp low. */
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern void func_0008E918(int, float, float, float, float);
extern float powf(float, float);

static void func_0008F378(int arg0, float a0, float b0, float c, float d)
{
    float * p = &a0;
    float *pb = &b0;
    float a = *p, b = *pb;
    float cc = c;
    float dd = d;
    int ar = arg0;
    float rc = cc * 0.043633230961859226f;
    float rd = dd * 0.043633230961859226f;
    float maxA = 1.0f, minA = -1.0f, maxB = 0.9f, minB = -0.9f;
    float rb, ra;
    float r0;
    float nc = -rc, nd = -rd;

    ra = 0.0f;
    if (maxA < a) maxA = a;
    if (a < minA) minA = a;
    if (maxB < b) maxB = b;
    if (b < minB) minB = b;
    if (ra <= b)
        r0 = GAMEUTIL_get_dist_ratio(b, rd, maxB);
    else
        r0 = 1.0f - GAMEUTIL_get_dist_ratio(b, minB, nd);
    rb = powf(r0, 1.5f);
    if (0.0f <= a)
        ra = 1.0f - GAMEUTIL_get_dist_ratio(a, rc, maxA);
    else
        ra = GAMEUTIL_get_dist_ratio(a, minA, nc);
    if (ra < rb) {
        if (0.0f <= a)
            *p = GAMEUTIL_get_interp_value(rc, a, rb - ra);
        else
            *p = GAMEUTIL_get_interp_value(nc, a, rb - ra);
    } else
        *p = a;
    *pb = b;
    func_0008E918(ar, a0, b0, cc, dd);
}
