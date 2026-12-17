#ifdef NONMATCHING /* 7 diffs (with -fno-strict-aliasing; 47 before): pinning e to $a0 gives the Original's case 2 delay-slot fill and block layout, but e itself lands in $a0 where the Original computes it in $v0 (copies through another local or an asm, or a $v0 pin, fall back to 47). Earlier notes, at 47: every instruction matches but shifted by one word from the case 2 branch. The Original fills that beq delay slot with case 2's first sll (frame * 2) and leaves a nop after the default case's b; gcc 2.96 fills it from the fall-through here. The id word is loaded whole and narrowed by the callee's unsigned char parameter; the default case copies through its own pointer so it is not cross-jumped with case 0. */
typedef struct {
    union {
        unsigned int id;
        unsigned char b[4];
    } h;
    float *data;
    void *extra;
} Track;
typedef struct {
    short count;
    unsigned char pad2[0x2A];
    Track track;
} Motion;
extern void func_00032B40(float *, unsigned char, void *, int);

int GetMotionColSphereInfoIntFrame(float *out, Motion *m, int frame)
{
    float *d;
    float tmp[4];
    Track *t;

    if (m->count >= 4 && m->track.data != 0) {
    t = &m->track;
    {
        unsigned char type = t->h.b[2];
        unsigned int id;
        d = t->data;
        id = t->h.id;
        out[3] = 1.0f;
        if (type != 0) {
            if (type != 2) {
            register float *e asm("$4") = d + frame * 3;
            out[0] = e[0];
            out[1] = e[1];
            out[2] = e[2];
            } else {
            short *s = (short *)((int *)d)[6] + frame * 3;
            out[0] = s[0] * d[1] * (1.0f / 32767.0f) + d[0];
            out[1] = s[1] * d[3] * (1.0f / 32767.0f) + d[2];
            out[2] = s[2] * d[5] * (1.0f / 32767.0f) + d[4];
            }
        } else {
            out[0] = d[0];
            out[1] = d[1];
            out[2] = d[2];
        }
    func_00032B40(tmp, id, t->extra, frame);
    }
    out[3] = tmp[1] * 0.5f;
    return 1;
    }
    return 0;
}
#endif
