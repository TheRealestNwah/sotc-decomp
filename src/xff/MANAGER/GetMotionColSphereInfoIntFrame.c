/* Reads a motion's collision sphere for one frame: position from the track (constant, float or packed
   16-bit keys by type) and radius as half the track's extra channel. The empty asm keeps the type 2
   branch's delay slot filled from its target, as in the Original. */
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
extern void func_00032B78(float *, unsigned char, void *, int);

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
            float *e;

            __asm__("");
            e = d + frame * 3;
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
    func_00032B78(tmp, id, t->extra, frame);
    }
    out[3] = tmp[1] * 0.5f;
    return 1;
    }
    return 0;
}
