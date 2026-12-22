/* The camera's default direction for the mode at prm+0x8C: 1 = away from the camera's place status, 2 = the front of a
 * focus node, 3 = from one node to another, and otherwise a direction of the object itself (0 = character front,
 * 4-6 = local axes, 7 = player sight, 8 = the reverse of the local Y axis, leaning towards Z when it is steep).
 * Returns 1 if out was set. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern int get_place_status_camera_place_status(void *);
extern int GetSkeletonFocusNode(int);
extern int GAMEUTIL_get_node_quaternion_posi_by_id_extend(Vec4 *, Vec4 *, void *, int, int, int);
extern void *GetCharacterClass(void *);
extern void GetCharacterClassControlFrontDirection(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionX(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionY(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionZ(Vec4 *, void *);
extern void nico_playerSightOnDirection(Vec4 *, void *);
extern void GAMEUTIL_get_local_quaternion(Vec4 *, void *);
extern void iosGetInverseVectorXYZ(Vec4 *, Vec4 *);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, Vec4 *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(Vec4 *, int, Vec4 *);
extern float GAMEUTIL_get_yaw_by_direction(Vec4 *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(Vec4 *, float, float);
extern void *func_000D6FF0(int, char *);
extern int func_000D6A98(Vec4 *, int, int, char *);

static inline void vscale(Vec4 *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vadd(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatAxisZ(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatAxisY(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

#define I(b, o) (*(int *)((char *)(b) + (o)))

#define PITCH_MAX 1.4835299f /* 85 degrees */

int get_base_default_direction(Vec4 *out, int *r1, void *u2, void *u3, int *r4, void *u5, void *u6, char *prm, char *cam)
{
    Vec4 q;
    Vec4 y;
    Vec4 z;
    Vec4 t;
    Vec4 u;
    float yaw;
    float pitch;
    int ret = 0;
    int mode = I(prm, 0x8C);
    int id = I(prm, 0x90);
    int id2 = I(prm, 0x9C);
    int skel = I(prm, 0x98);
    int skel2 = I(prm, 0xA4);

    if (r1)
        *r1 = 0;
    if (r4)
        *r4 = 0;
    if (mode == 1) {
        char *place = cam + 0x1440;

        if (get_place_status_camera_place_status(cam + 0x1270) == 2)
            place = cam + 0x13C0;
        if (I(place, 8) != 0) {
            vscale(out, place + 0x20, -1.0f);
            out->f[3] = 0.0f;
            ret = 1;
        }
    } else if (mode == 2) {
        void *obj = func_000D6FF0(id, cam);

        if (GAMEUTIL_get_node_quaternion_posi_by_id_extend(&q, &y, obj, GetSkeletonFocusNode(skel), 1, 1) == 1) {
            quatAxisZ(out, &q);
            ret = 1;
        }
    } else if (mode == 3) {
        if (func_000D6A98(&q, id, skel, cam) == 1 && func_000D6A98(&y, id2, skel2, cam) == 1) {
            vsub(out, &y, &q);
            if (GAMEUTIL_check_and_get_normalize_vector(out, 0, out) == 1)
                ret = 1;
        }
    } else {
        void *obj = func_000D6FF0(id, cam);

        if (obj != 0) {
            void *chr;
            float steep;
            float ratio;

            ret = 1;
            switch (mode) {
            case 0:
                chr = GetCharacterClass(obj);
                if (chr != 0)
                    GetCharacterClassControlFrontDirection(out, chr);
                else
                    ret = 0;
                break;
            case 4:
                GAMEUTIL_get_local_directionX(out, obj);
                break;
            case 5:
                GAMEUTIL_get_local_directionY(out, obj);
                break;
            case 6:
                GAMEUTIL_get_local_directionZ(out, obj);
                break;
            case 7:
                nico_playerSightOnDirection(out, obj);
                break;
            case 8:
                GAMEUTIL_get_local_quaternion(&q, obj);
                quatAxisY(&y, &q);
                iosGetInverseVectorXYZ(&y, &y);
                quatAxisZ(&z, &q);
                GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, &y);
                steep = pitch;
                if (steep < 0.0f)
                    steep = -steep;
                ratio = GAMEUTIL_get_dist_ratio(steep, 0.87266463f, 1.3962634f);
                if (ratio > 0.0f) {
                    vscale(&t, &y, (float)(1.0 - ratio));
                    vscale(&u, &z, ratio);
                    vadd(&t, &t, &u);
                    t.f[1] = 0.0f;
                    if (GAMEUTIL_check_and_get_normalize_vector(&t, 0, &t) == 1)
                        yaw = GAMEUTIL_get_yaw_by_direction(&t);
                    else
                        ret = 0;
                }
                if (pitch > PITCH_MAX)
                    pitch = PITCH_MAX;
                if (pitch < -PITCH_MAX)
                    pitch = -PITCH_MAX;
                GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, pitch);
                break;
            default:
                __asm__ __volatile__("break 0");
                break;
            }
        }
    }
    return ret;
}
