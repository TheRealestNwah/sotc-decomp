typedef float FVEC[4] __attribute__((aligned(16)));

extern void *get_camera_obj(void *);
extern void *get_clip_screen(void *);
extern float get_view_angle(void *);
extern float get_aspect_ratio(void *);
extern float iosGetTanf(float);

static inline void vecSub(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(float *a, float *b)
{
    register float r __asm__("$2");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b) : "memory");
    return r;
}

/* Half extents of the view at the look-at point: the distance from the camera position (b+0xA0)
   to the point (a+0x10) along the view axis (b+0xC0), times tan(fov / 2), gives the height at
   0x44 and, scaled by the aspect ratio, the width at 0x40. */
static void func_000E2030(char *a, char *b, void *cam)
{
    FVEC d;
    void *clip;
    float fov;
    float aspect;
    float dist;
    float h;

    clip = get_clip_screen(get_camera_obj(cam));
    fov = get_view_angle(clip);
    aspect = get_aspect_ratio(clip);
    vecSub(d, (float *)(a + 0x10), (float *)(b + 0xA0));
    dist = vecDot((float *)(b + 0xC0), d);
    __asm__ volatile(""); /* moves the dot product to $f22 right away, as in the Original */
    h = iosGetTanf(fov * 0.5f * 0.0174532924f) * dist;
    *(float *)(a + 0x44) = h;
    *(float *)(a + 0x40) = aspect * h;
}
