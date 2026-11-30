/* Parked: 2 diffs. Fills the camera target descriptor for CAM_doit_target_offset: default
   orientation and zeros, the target position from the controller's work, then the interest
   position from the boss (mode 4/5 or work type 1/2) or the versus-offset control (default).
   Needs -fno-strict-aliasing (config/ee_cflags.json): the Original reloads base+0x2ED0 after
   every float store. The named constants `two`/`one` reproduce the Original's s6/s0 constants.
   The 2 diffs: the Original stores zero to +0x10 before +0x14; gcc swaps them whatever the
   statement order, field types or init form (sweeps and a 20-minute permuter run found nothing). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

extern s128 ZeroPoint;
extern int GAMEUTIL_get_boss_interest_position(void *, int);
extern int act_local_vs_ofst_camera_place_status(void *, void *);
extern char *GetLayoutClass(int);
extern int get_nearest_camera_vs_ofst_cntrl_position(void *, void *, int, void *);

typedef struct {
    float a[4];
    int pad10;
    int i14;
    int kind;
    float b[4];
    int i2C;
    s128 pos;
} Target;

void func_000DDAC0(Target *out, char *cam, char *ctl, char *base)
{
    char *src = 0;
    char *s2;
    int mode;

    s2 = *(char **)ctl;
    mode = *(int *)(base + 0x1360);
    out->a[2] = -1.0f;
    out->a[0] = 1.0f;
    out->a[1] = 1.0f;
    out->a[3] = 1.0f;
    out->pad10 = 0;
    out->i14 = 0;
    out->kind = 0;
    *(int *)&out->b[0] = 0;
    *(int *)&out->b[1] = 0;
    *(int *)&out->b[2] = 0;
    *(int *)&out->b[3] = 0;
    out->i2C = 0;
    out->pos = ZeroPoint;
    out->a[0] = *(float *)(s2 + 0x1C);
    out->a[1] = *(float *)(s2 + 0x20);
    out->a[2] = *(float *)(s2 + 0x24);
    out->a[3] = *(float *)(s2 + 0x28);
    *(float *)&out->i14 = *(float *)(ctl + 0x30);
    if (mode == 4) {
        out->kind = 3;
        src = base + 0x2EE0;
        out->b[0] = *(float *)(*(char **)(base + 0x2ED0) + 0x94);
        out->b[1] = *(float *)(*(char **)(base + 0x2ED0) + 0x98);
        out->b[2] = *(float *)(*(char **)(base + 0x2ED0) + 0x9C);
        out->b[3] = *(float *)(*(char **)(base + 0x2ED0) + 0xA0);
    } else if (mode == 5) {
        out->kind = 4;
        src = base + 0x3000;
        goto boss2;
    } else {
        switch (*(int *)(s2 + 0x2C)) {
        case 1:
            out->kind = 3;
            out->b[0] = *(float *)(*(char **)(base + 0x2ED0) + 0x94);
            out->b[1] = *(float *)(*(char **)(base + 0x2ED0) + 0x98);
            out->b[2] = *(float *)(*(char **)(base + 0x2ED0) + 0x9C);
            out->b[3] = *(float *)(*(char **)(base + 0x2ED0) + 0xA0);
            out->i2C = GAMEUTIL_get_boss_interest_position(&out->pos, 1);
            break;
        case 2:
            out->kind = 4;
        boss2:
            out->b[0] = *(float *)(*(char **)(base + 0x2FF0) + 0x94);
            out->b[1] = *(float *)(*(char **)(base + 0x2FF0) + 0x98);
            out->b[2] = *(float *)(*(char **)(base + 0x2FF0) + 0x9C);
            out->b[3] = *(float *)(*(char **)(base + 0x2FF0) + 0xA0);
            break;
        default: {
            int two = 2, one = 1;
            int vs = *(int *)(cam + 0xB0) == two;
            int st = act_local_vs_ofst_camera_place_status(ctl + 0x1270, ctl);
            if (st == one
                && get_nearest_camera_vs_ofst_cntrl_position(cam + 0xC0, *(void **)(GetLayoutClass(*(int *)(ctl + 0x23C)) + 0x134), vs, cam + 0xC0) == st) {
                out->kind = two;
            } else {
                out->kind = 1;
            }
            out->b[0] = *(float *)(s2 + 0x34);
            out->b[1] = *(float *)(s2 + 0x38);
            out->b[2] = *(float *)(s2 + 0x3C);
            out->b[3] = *(float *)(s2 + 0x40);
        }
        }
    }
    if (src != 0) {
        out->i2C = *(int *)src;
        out->pos = *(s128 *)(src + 0x50);
    }
}
#endif
