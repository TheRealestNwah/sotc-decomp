/* Draws a debug ray: a red marker at a, a blue one at b, and either a green line a-b (mode 0)
   or yellow/black lines a-c-b with a cyan marker at c. */
typedef int s128 __attribute__((mode(TI)));
extern char UnitMatrix[];
extern void glDrawLineStrip(s128 *, int, void *, float *, int);
extern void glDrawNull(float, s128 *, float *, int);

void DEBUG_disp_ray(s128 *a, s128 *b, int mode, s128 *c, float alpha, int t0)
{
    s128 pts[2];
    float c0[4] = { 1.0f, 0.2f, 0.2f, alpha };
    float c1[4] = { 0.2f, 0.2f, 1.0f, alpha };
    if (mode != 0) {
        float c2[4] = { 1.0f, 1.0f, 0.2f, alpha };
        float z[4] = { 0.0f, 0.0f, 0.0f, alpha };
        float c3[4] = { 0.2f, 1.0f, 1.0f, alpha };
        pts[0] = *a;
        pts[1] = *c;
        glDrawLineStrip(pts, 2, UnitMatrix, c2, t0);
        pts[0] = *c;
        pts[1] = *b;
        glDrawLineStrip(pts, 2, UnitMatrix, z, t0);
        glDrawNull(1.0f, c, c3, t0);
    } else {
        float c4[4] = { 0.2f, 1.0f, 0.2f, alpha };
        pts[0] = *a;
        pts[1] = *b;
        glDrawLineStrip(pts, 2, UnitMatrix, c4, t0);
    }
    glDrawNull(1.0f, a, c0, t0);
    glDrawNull(1.0f, b, c1, t0);
}
