/* Parked: 27 of 192 words differ with -fno-strict-aliasing (133 without),
 * same length and frame. Sums the six vectors of every active sub-type camera
 * LWS animation slot into out. The Original keeps the constant 1 in a
 * register for every compare, the xor and the movn of the id. An opaque
 * `one` (empty asm) reproduces that, and the id is written as
 * `out->id = 0; out->id = v != one ? one : out->id;` after loading v (the
 * conditional move, with no dead store of 0). Remaining: register rotation.
 * The Original allocates the 1 last (fp, after out+0x10..0x70 in s2..s7);
 * ours takes s2 first. */
#ifdef NONMATCHING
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

static inline void fill(CameraLwsAnimeData *out, int *anim, char *base, int a, int b, int frame, const Vector *ref, int unk50, int one)
{
    V off;
    V t;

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
    {
        int v = *(int *)(anim[0x11] + 0x14);
        out->id = 0;
        out->id = v != one ? one : out->id;
    }
    func_000E74B8(out, anim, a, b);
    if (out->id == one)
        func_000E75F8(out, anim, ref);
    out->rot_speed = out->rot;
    func_000E7688(&out->pos_speed, &out->pos, base, (unsigned char *)out->frame, *(int *)(base + 0x3C), (Vector *)&off);
    func_000E7688(&out->target_speed, &out->target, base, (unsigned char *)out->unk50, *(int *)(base + 0x4C), (Vector *)&off);
}
static inline void addXYZ(Vector *out, const Vector *offset)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%0)\n"
        "lqc2 vf6, 0x0(%1)\n"
        "vadd.xyz vf5, vf5, vf6\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(offset) : "memory");
}

typedef struct { int id; char pad4[0xBC]; } Slot;
extern Slot B_0015DBD0[10];

static inline int isActive(Slot *e)
{
    return e->id != 0;
}

static inline int isSubType(void *a, int one)
{
    return ((*(unsigned int *)((char *)a + 0x10) >> 3) & 7) == one;
}


int get_blend_sub_camera_lws_animation(CameraLwsAnimeData *out, int a, int b, const Vector *ref)
{
    CameraLwsAnimeData d;
    int found;
    int i;
    int one;

    one = 1;
    __asm__("" : "+r"(one));
    initAnimeData(out);
    found = 0;
    for (i = 0; i < 10; i++) {
        Slot *e = &B_0015DBD0[i];
        char *base = (char *)e->id;
        if (isActive(e) == one && isSubType(base, one) == one) {
            initAnimeData(&d);
            fill(&d, (int *)e, base, a, b, 0, ref, 0, one);
            addXYZ(&out->rot, &d.rot);
            addXYZ(&out->rot_speed, &d.rot_speed);
            addXYZ(&out->pos, &d.pos);
            addXYZ(&out->pos_speed, &d.pos_speed);
            addXYZ(&out->target, &d.target);
            addXYZ(&out->target_speed, &d.target_speed);
            found = 1;
        }
    }
    return found;
}
#endif
