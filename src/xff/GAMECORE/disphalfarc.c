extern char ZeroPoint[];
extern void *memset(void *, int, unsigned int);
extern void iosGetSinCosf(float *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glColor4fv(void *);
extern void glVertex3fv(void *);

/* 4 diffs (was 153), same size (182 words). The zero constant goes through an empty asm so it is
   rebuilt (mtc1) for each test instead of living in a saved register; the clamp to zero refreshes it
   on the taken path, start and cur are copied behind asms so the tests read angle and start, and the
   arc step is 0.15707961f (0x3E20D97A). Remaining: the Original schedules the first c.le.s before
   the $s2/$f24 saves. */
#ifdef NONMATCHING
void disphalfarc(void *color, float angle, float radius)
{
    float v[4] __attribute__((aligned(16)));
    float sc[4] __attribute__((aligned(16)));
    float start;
    float end;
    float cur, step;

    {
        float z = 0.0f;
        __asm__("" : "+f"(z));
        start = angle;
        __asm__("" : "+f"(start));
        if (!(angle <= z)) {
            start = z;
            z = 0.0f;
            __asm__("" : "+f"(z));
        }
        if (z <= angle)
            end = angle;
        else
            end = z;
    }

    memset(v, 0, 16);
    v[3] = 1.0f;
    iosGetSinCosf(sc, angle);
    iosDlPushLayer(0x17);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glColor4f(0.5f, 0.5f, 0.5f, 1.0f);
    glBegin(1);
    if (angle < ({ float z_ = 0.0f; __asm__("" : "+f"(z_)); z_; }) ? -3.1415927f < angle : angle < 3.1415927f) {
        glVertex3fv(ZeroPoint);
        v[0] = sc[1] * radius;
        v[2] = sc[0] * radius;
        glVertex3fv(v);
    }
    cur = start;
    __asm__("" : "+f"(cur));
    glVertex3fv(ZeroPoint);
    v[0] = 0.0f;
    v[2] = radius;
    glVertex3fv(v);
    glEnd();
    glBegin(2);
    if (start < end) {
        do {
            iosGetSinCosf(sc, cur);
            cur += 0.15707961f;
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        } while (cur < end);
    }
    iosGetSinCosf(sc, end);
    cur = start;
    v[0] = sc[1] * radius;
    v[2] = sc[0] * radius;
    glVertex3fv(v);
    glEnd();
    glColor4fv(color);
    glBegin(6);
    glVertex3fv(ZeroPoint);
    if (cur < end) {
        do {
            iosGetSinCosf(sc, cur);
            cur += 0.15707961f;
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        } while (cur < end);
    }
    iosGetSinCosf(sc, end);
    v[0] = sc[1] * radius;
    v[2] = sc[0] * radius;
    glVertex3fv(v);
    glEnd();
    iosDlPopLayer();
}
#endif
