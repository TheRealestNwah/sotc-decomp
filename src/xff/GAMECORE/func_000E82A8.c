#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } U4;
typedef union { int i; float f; } UI;

typedef struct {
    U4 dir;
    UI yaw;
    UI pitch;
    UI on0;
    UI on1;
    float dist;
    float ang0[3];
    float b[8];
    float ang1[3];
    float d[8];
    float e;
    float f;
    UI g;
    UI h;
} CamModeParam;

extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch_limit_clip(int, int, float, float, float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int CAM_is_visible_now_target_visibility(void *);
extern int CAM_is_return_cam_posi_target_visibility(void *);
extern int func_000E7C38(char *, char *, CamModeParam *, void *);

#define DEG 0.0174532924f
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))

/* Parked attempt, 8 diffs. Camera mode tick: steps the requested yaw/pitch by the mode speeds,
   starts the mode with a parameter block (flags from the 0x98 axis mode), keeps its result
   pair at 0xF38, and in state 2 ends the mode once the target is lost or the camera has
   reached the requested yaw/pitch. Left: the Original loads the direction (lq) before the
   yaw/pitch fields and keeps the 0x1C flag in $s5 (the same variable as the done flag), and
   reads the result pair in the other order. A -j4 permuter run of 30 minutes found nothing
   cleaner; a second run found loading the pitch (0xB4) before the yaw (0xB0) into the
   parameter block (10 to 9). */
static void func_000E82A8(char *cam, char *g, void *arg)
{
    CamModeParam p;
    float *src;
    float *py;
    float *pp;
    float yawSpd;
    float pmin;
    float pmax;
    float pf;
    float pitchSpd;
    int mode;
    int done;
    char *c;
    char *vis;
    register int one asm("$21");
    int two;
    int one2;
    float *dirp;

    one = 1;
    src = *(float **)g;
    if (I(g, 0x94) == one) {
        py = (float *)(g + 0xB0);
        pp = (float *)(g + 0xB4);
        dirp = (float *)(g + 0xA0);
        yawSpd = src[16];
        pmin = src[28];
        pmax = src[29];
        pitchSpd = src[30];
        if (GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam + 0xF20) == one) {
            *py = GAMEUTIL_increase_yaw(0, *py, yawSpd * DEG);
            *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, pitchSpd * DEG, pmin * DEG, pmax * DEG);
            GAMEUTIL_get_direction_by_yaw_pitch(dirp, *py, *pp);
        }
    }
    mode = I(g, 0x98);
    p.dir.q = *(s128 *)(g + 0xA0);
    pf = F(g, 0xB4);
    p.yaw.f = F(g, 0xB0);
    p.pitch.f = pf;
    one2 = 1;
    two = 2;
    one = mode != one2;
    p.on0.i = mode != two;
    p.on1.i = one;
    p.dist = src[4];
    p.ang0[0] = src[5] * DEG;
    p.ang0[1] = src[6] * DEG;
    p.ang0[2] = src[7] * DEG;
    p.b[0] = src[8];
    p.b[1] = src[9];
    p.b[2] = src[10];
    p.b[3] = src[11];
    p.b[4] = src[12];
    p.b[5] = src[13];
    p.b[6] = src[14];
    p.b[7] = src[15];
    p.ang1[0] = src[17] * DEG;
    p.ang1[1] = src[18] * DEG;
    p.ang1[2] = src[19] * DEG;
    p.d[0] = src[20];
    p.d[1] = src[21];
    p.d[2] = src[22];
    p.d[3] = src[23];
    p.d[4] = src[24];
    p.d[5] = src[25];
    p.d[6] = src[26];
    p.d[7] = src[27];
    p.e = src[31];
    p.f = src[32];
    p.g.i = 0;
    p.h.i = 0;
    func_000E7C38(cam, g + 4, &p, arg);
    __asm__ volatile("");
    I(cam, 0xF38) = p.g.i;
    I(cam, 0xF3C) = p.h.i;
    if (I(g, 0x94) == two) {
        one = 0;
        c = cam + 0xE0;
        if (I(cam, 0x1838) == one2) {
            one = 1;
        } else {
            vis = cam + 0x520;
            if (CAM_is_visible_now_target_visibility(vis) == 0) {
                one = 1;
            } else if (CAM_is_return_cam_posi_target_visibility(vis) == one2) {
                one = 1;
            } else {
                switch (I(g, 0x98)) {
                case 1:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(F(c, 0x30), F(g, 0xB0)) <= DEG)
                        one = 1;
                    break;
                case 2:
                    if (GAMEUTIL_get_difference_pitch_and_pitch(F(c, 0x34), F(g, 0xB4)) <= DEG)
                        one = 1;
                    break;
                case 3:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(F(c, 0x30), F(g, 0xB0)) <= DEG
                        && GAMEUTIL_get_difference_pitch_and_pitch(F(c, 0x34), F(g, 0xB4)) <= DEG)
                        one = 1;
                    break;
                default:
                    one = 1;
                    break;
                }
            }
        }
        if (one == 1)
            I(g, 0x94) = 0;
    }
}
#endif
