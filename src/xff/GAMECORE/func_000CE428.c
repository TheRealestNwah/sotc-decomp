/* Parked draft: projects a world-space offset into the compass/sprite plane and draws one
   128x128-colour sprite there (create, colour, scale, blend, position, rotation, draw, delete).
   Parked: 7 diffs with -fno-strict-aliasing (was 44). spriteCreateObject takes data (obj+0x74)
   as its second argument, which is the Original's copy into $a1 before the test, and
   spriteDeleteObject takes only the sprite (the $a3 = -1 in its call's shadow is
   spriteDrawSprite's delay slot), and spriteDrawSprite takes its six floats before the two ints
   (the prototype most callers use), which fixes its $a3/$f15 order. scale is pinned to $f20, where the Original keeps it. The vector
   is built at sp+0x10 as (-x, y, -z, 1), copied to sp+0 as two doublewords and back with lq/sq,
   scaled in place, then copied to sp+0 once more, from where x and z are read; 0.857142857
   rounds to 0x3F5B6DB6. The rotation's 0.0f goes through an empty asm so it isn't shared with
   drawSprite's 0.0f (without it: 116). Remaining: argument-setup order only, at three calls:
   spriteSetColor (the Original moves $a0 last, into the delay slot), spriteSetPosition ($f13
   before $f12) and spriteDrawSprite ($a0 before $a2). Register pins on those arguments don't
   move them. Continues in func_000CE5E8 (spriteDeleteObject and
   epilogue). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern char rootPtn[];
extern void *spriteCreateObject(char *, int);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetScale(void *, float, float);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
extern void spriteDeleteObject(void *);

typedef struct { long lo; long hi; } Pair;

static void func_000CE428(float *v, char *obj)
{
    Vec4 t __attribute__((aligned(16)));
    Vec4 u __attribute__((aligned(16)));
    register float scale asm("$f20");
    register float f0 asm("$6");
    float f1;
    float f2;
    float x;
    float z;
    int tex;
    void *sprite;
    int data;

    u.f[0] = -v[0];
    u.f[1] = v[1];
    u.f[2] = -v[2];
    u.f[3] = 1.0f;
    *(Pair *)&t = *(Pair *)&u;
    u.q = t.q;
    f0 = u.f[2] / 600.0f;
    f1 = u.f[0] / 600.0f;
    f2 = u.f[1] * -0.067f;
    scale = *(float *)(obj + 0x18);
    tex = *(int *)(obj + 0x58) - 0x18;
    data = *(int *)(obj + 0x74);
    u.f[1] = f2;
    u.f[0] = ((f1 * *(float *)(obj + 0x40)) * 0.1f) * scale;
    u.f[2] = (-((f0 * *(float *)(obj + 0x40)) * 0.1f + f2) * scale) * 0.85714284f;
    t.q = u.q;
    x = t.f[0];
    z = t.f[2];
    if (data != 0) {
        sprite = spriteCreateObject(rootPtn, data);
        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, scale, scale);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetPosition(sprite, x, z);
        {
            float r0 = 0.0f;
            __asm__ volatile("");
            __asm__("" : "+f"(r0));
            spriteSetRotation(sprite, r0);
        }
        spriteDrawSprite(sprite, 0xFFFFFF,
                         *(float *)(obj + 0x48) + *(float *)(obj + 0x50),
                         *(float *)(obj + 0x4C) + *(float *)(obj + 0x54), 1.0f, 1.0f,
                         0.0f, *(float *)(obj + 0x14), tex, -1);
                         __asm__ volatile("");
        spriteDeleteObject(sprite);
    }
}
#endif
