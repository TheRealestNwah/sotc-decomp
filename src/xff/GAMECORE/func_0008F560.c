/* Parked: 20 differing words, same size (assigning ra = 0.0f before the b clamps and testing ra <= b in place of 0.0f <= b saves seven, from a permuter run; initialising v as { a, b } at its declaration saves two; was 59; reading v[1] through a pointer for the last call saves one). c/d/p/arg0 are pinned to $f28/$f27/$s0/$s1 for the callee-saved assignment.
   The pre-pow ratio is its own local (r0), and the interp call is split into two calls per sign of a (the Original sets $f12 in each branch).
   Remaining: the prologue schedule (the v[1]/v[0] stores from $f13/$f12, the hoisted 0.0f into $f1, f1/f2 numbering of rd/nd)
   and the final call's $f13 move, which comes after $f14/$f15 in the Original.
   Siblings func_0008F748 and func_0008F930 have identical bodies.
   Permuter (40 min, on the 65-diff version) found only semantics-changing variants. */
#ifdef NONMATCHING
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern void func_0008E918(int, float, float, float, float);
extern float powf(float, float);

void func_0008F560(int arg0, float a, float b, float c, float d)
{
    float v[2] = { a, b };
    register float *p __asm__("$16") = v;
    register float cc __asm__("$f28") = c;
    register float dd __asm__("$f27") = d;
    register int ar __asm__("$17") = arg0;
    float rc = cc * 0.0872664626f;
    float rd = dd * 0.0872664626f;
    float maxA = 1.2f, minA = -1.2f, maxB = 1.0f, minB = -1.0f;
    float rb, ra;
    float r0;
    float nc = -rc, nd = -rd;

    if (maxA < a) maxA = a;
    if (a < minA) minA = a;
    ra = 0.0f;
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
    v[1] = b;
    { float *nv2 = &v[1]; func_0008E918(ar, v[0], *nv2, cc, dd); }
}
#endif
