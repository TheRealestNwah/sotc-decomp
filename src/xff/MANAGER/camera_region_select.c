/* Camera region selection and the debug display of the object-animation region group. */
/* The get_apply_camera_region call takes pos, region and arg directly, and an empty asm after the distanceSquare call keeps the Original order. */
typedef int s128 __attribute__((mode(TI)));
extern char *GetLayoutClass(int);
extern int is_clear_camera_region_condition(float *pos, void *region, void *arg, void *camera,
                                            int boss);
extern void *func_000E8F50(int type, unsigned long key);
extern void disp_camera_region(void *, float, int, int);
extern void *B_0015E350[];
extern int D_00139F4C;
extern int D_00139F50;

static inline float distanceSquare(float *a, float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xyz vf07, vf07, vf07\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
    return d;
}

void *get_apply_camera_region(int layoutId, int type, unsigned long key, void *arg, void *camera,
                              int boss)
{
    float pos[4] __attribute__((aligned(16)));
    int i;
    int bestPriority = 0;
    void *best;
    float bestDist = 3.4028235e38f;

    *(s128 *)pos = **(s128 **)(GetLayoutClass(layoutId) + 0x134);
    best = func_000E8F50(type, key);
    if (best)
        bestPriority = *(int *)(*(char **)((char *)best + 0x14) + 0x10);
    for (i = 0x31; i >= 0; i--) {
        char *region = B_0015E350[0x31 - i];
        char *entry;
        register char *layout __asm__("$3");
        register int priority __asm__("$4");
        float dist;
        if (!region)
            continue;
        layout = GetLayoutClass(*(int *)(region + 0x10));
        entry = *(char **)(region + 0x14);
        priority = *(int *)(entry + 0x10);
        if (priority < bestPriority)
            continue;
        {
            register char *l2 __asm__("$3") = layout;
            __asm__("lw %0, 0x134(%0)" : "+r"(l2));
            dist = distanceSquare(pos, (float *)l2);
            __asm__ volatile("");
        }
        if (region == arg) {
            dist -= 1.0f;
            if (dist < 0.0f)
                dist = 0.0f;
        }
        if (bestPriority < priority || dist < bestDist) {
            if (is_clear_camera_region_condition(pos, region, arg, camera, boss) == 1) {
                bestPriority = *(int *)(entry + 0x10);
                best = region;
                bestDist = dist;
            }
        }
    }
    return best;
}

void disp_object_animation_camera_region_group(int mode, int arg)
{
    int i;
    int j;
    int flag;
    float alpha;

    for (i = 0; i < 2; i++) {
        if (i != 0 && mode != 1)
            continue;
        flag = 1;
        alpha = 1.0f;
        if (i == 1) {
            alpha = 0.2f;
            flag = 0;
        }
        for (j = 0; j < 50; j++) {
            if (B_0015E350[j])
                disp_camera_region(B_0015E350[j], alpha, flag, arg);
        }
    }
}

int get_max_object_animation_camera_region(void)
{
    return 50;
}

int get_cur_total_object_animation_camera_region(void)
{
    int i;
    int n = 0;
    for (i = 0; i < 50; i++) {
        if (B_0015E350[i] != 0) {
            n++;
        }
    }
    return n;
}

int *get_col_attr_cam_region_select_flag(void)
{
    return &D_00139F4C;
}

int *get_col_attr_cam_region_select_index(void)
{
    return &D_00139F50;
}
