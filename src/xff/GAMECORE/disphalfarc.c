extern float ZeroPoint[];
extern void *memset(void *, int, unsigned int);
extern void iosGetSinCosf(float *, float);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glColor4fv(float *);
extern void glVertex3fv(float *);

/* Draw the outline and fill between zero and the signed angle. Keeping
   start in $f24 and constraining zero only on the clamp path lets the EE
   compiler compare angle before saving $s2 and $f24. */
void disphalfarc(void *color, float angle, float radius)
{
    float v[4] __attribute__((aligned(16)));
    float sc[4] __attribute__((aligned(16)));
    register float start asm("$f24");
    float end;
    float cur;

    {
        float z = 0.0f;
        start = angle;
        if (!(angle <= z)) {
            __asm__("" : "+f"(z) : "f"(start));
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
    {
        float zero = 0.0f;

        __asm__("" : "+f"(zero));
        if (angle < zero ? -3.1415927f < angle : angle < 3.1415927f) {
            glVertex3fv(ZeroPoint);
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        }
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
