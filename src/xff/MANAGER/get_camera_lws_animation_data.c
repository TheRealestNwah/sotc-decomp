/* Same Source group as camera_lws_transform.c and get_interest_type_camera_lws_animation_data.c (shared types, init helper, -fno-strict-aliasing). */
typedef int Quadword __attribute__((mode(TI)));
typedef struct { Quadword q; } Vector;
typedef Vector Vec4;
typedef struct {
    int id;
    int frame;
    int next;
    int pad0C;
    Vec4 rot;
    Vec4 rot_speed;
    Vec4 pos;
    Vec4 pos_speed;
    int unk50;
    int unk54;
    int pad58[2];
    Vec4 target;
    Vec4 target_speed;
    int unk80;
    int unk84;
    int unk88;
    float scale;
} CameraLwsAnimeData;
typedef struct { float x, y, z; int w; } __attribute__((aligned(8))) V;

extern Vector ZeroVector;
extern Vector ZeroPoint;
extern void func_000E74B8(CameraLwsAnimeData *out, int *anim, int a, int b);
extern void func_000E75F8(CameraLwsAnimeData *out, void *animation, const Vector *reference);
extern void func_000E7688(Vector *out, const Vector *input, void *parameter, unsigned char *object, int mode, const Vector *offset);

static inline V mkV(float x, float y, float z)
{
    V v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 0;
    return v;
}

static inline void initAnimeData(CameraLwsAnimeData *out)
{
    out->id = -1;
    out->frame = 0;
    out->next = -1;
    out->rot = ZeroVector;
    out->rot_speed = ZeroVector;
    out->pos = ZeroPoint;
    out->pos_speed = ZeroPoint;
    out->unk50 = 0;
    out->unk54 = -1;
    out->target = ZeroPoint;
    out->target_speed = ZeroPoint;
    out->scale = 1.0f;
    out->unk80 = 0;
    out->unk84 = 0;
    out->unk88 = 0;
}

int get_camera_lws_animation_data(CameraLwsAnimeData *out, int *anim, int a, int b, int frame, const Vector *ref, int unk50)
{
    char *base;
    V off;
    V t;
    int one;

    initAnimeData(out);
    base = (char *)anim[0];
    if (base != 0) {
        one = 1;
        {
            register float x asm("$f0") = *(float *)(base + 0xBC);
            t.x = x;
        }
        {
            register float y asm("$f1") = *(float *)(base + 0xC0);
            t.y = y;
        }
        {
            register float z asm("$f0") = *(float *)(base + 0xC4);
            t.z = z;
        }
        t.w = 0;
        off = t;
        out->frame = frame;
        out->unk50 = unk50;
        out->id = *(int *)(anim[0x11] + 0x14) != one;
        func_000E74B8(out, anim, a, b);
        if (out->id == one)
            func_000E75F8(out, anim, ref);
        out->rot_speed = out->rot;
        func_000E7688(&out->pos_speed, &out->pos, base, (unsigned char *)out->frame, *(int *)(base + 0x3C), (Vector *)&off);
        func_000E7688(&out->target_speed, &out->target, base, (unsigned char *)out->unk50, *(int *)(base + 0x4C), (Vector *)&off);
        return 1;
    }
    return 0;
}
