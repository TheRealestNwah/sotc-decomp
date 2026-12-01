#ifdef NONMATCHING
/* 6 diffs with -fno-strict-aliasing (7 without), same length (127 words). Allocates a 0x290 block into lc+0x144 and a double-buffered model matrix area (2 x size, size = ((n << 2) + (n >> 6)) * 16 + 0x20), links the two 0x110-byte entries, calls modelSetMatrixTransTag for each, then modelInitDispModelClass and wires the shadow (p[4]) or clears it. The entry and shadow stores are char * so they alias the lc+0x144 reloads like the Original's, and both loops share one counter. Remaining: the Original bumps D_00136BE0 before loading lc+0x144 for the 0x262 store, and its if-branch reloads lc+0x144 at the join (b +5 vs our +6). */
extern char *GetScriptLayoutClass(void *);
extern void *dynamic_cast_to_camera_obj(void *);
extern char *get_camera_obj_layout_class(void *);
extern char *GetLightClass(void *);

static inline char *layoutClass(unsigned char *o)
{
    switch (o[8]) {
    case 0xA:
        return (char *)o + 0x20;
    case 0xB:
        return GetScriptLayoutClass(o) + 0x70;
    case 0x11:
        return get_camera_obj_layout_class(dynamic_cast_to_camera_obj(o));
    case 0x13:
        return GetLightClass(o);
    case 9:
    case 0xD:
    case 0x16:
        return (char *)o + 0x90;
    default:
        return 0;
    }
}

extern char *iosMallocAlign(void *, int, int);
extern char *GetCharacterClass(void *);
extern void modelSetMatrixTransTag(int, char *, int, int);
extern void modelInitDispModelClass(void *, char *, int *, int, int);
extern float GetShadowLength(int);
extern unsigned short D_00136BE0;

void func_000746A0(unsigned char *o, int *p)
{
    char *lc = layoutClass(o);
    void *mem = *(void **)o;
    char *buf;
    char *m;
    int s3;
    int size;
    int has;
    int i;
    int *sh;

    if (p[2] == 0) {
        *(char **)(lc + 0x144) = 0;
        return;
    }
    buf = iosMallocAlign(mem, 0x290, 0x10);
    *(char **)(lc + 0x144) = buf;
    has = GetCharacterClass(o) != 0;
    s3 = p[1];
    size = ((s3 << 2) + (s3 >> 6)) * 16 + 0x20;
    m = iosMallocAlign(mem, size * 2, 0x10);
    *(unsigned short *)(*(char **)(lc + 0x144) + 0x262) = D_00136BE0++;
    for (i = 0; i <= 1; i++) {
        *(char **)(*(char **)(lc + 0x144) + i * 0x110 + 0x110) = m;
        m += size;
    }
    for (i = 0; i <= 1; i++) {
        char *e = (char *)(i * 0x110 + (int)*(char **)(lc + 0x144)) + 0x110;

        *(char **)(e + 4) = *(char **)e + 0x10;
        modelSetMatrixTransTag(*(unsigned short *)(*(char **)(lc + 0x144) + 0x262), *(char **)(*(char **)(lc + 0x144) + i * 0x110 + 0x110), s3, has);
    }
    modelInitDispModelClass(mem, *(char **)(lc + 0x144), (int *)p[2], *(int *)(p[2] + 0x20), p[1]);
    sh = (int *)p[4];
    if (sh != 0) {
        *(char **)(*(char **)(lc + 0x144) + 0x280) = (char *)sh;
        *(float *)(*(char **)(lc + 0x144) + 0x288) = GetShadowLength(*(int *)(*(char **)(*(char **)(lc + 0x144) + 0x280) + 0x20));
    } else {
        *(char **)(*(char **)(lc + 0x144) + 0x280) = 0;
        *(char **)(*(char **)(lc + 0x144) + 0x288) = 0;
    }
    *(float *)(*(char **)(lc + 0x144) + 0x28C) = 1.0f;
}
#endif
