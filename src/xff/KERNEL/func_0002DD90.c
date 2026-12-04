typedef struct {
    short *out;
    float *buf;
    int pad8[2];
    int pos;
} Buffer;

extern void *memset(void *, int, unsigned int);

static void func_0002DD90(Buffer *b, int count)
{
    memset(b->buf, 0, count * 4);
}

/* Converts the float mix buffer to 16-bit samples at the output position,
 * clamped to the short range. */
static void func_0002DDB0(Buffer *b, int count)
{
    short *out = b->out + b->pos;
    float *in = b->buf;
    int i;

    for (i = 0; i < count; i++) {
        float f = *in++;

        if (f > 32767.0f)
            f = 32767.0f;
        if (f < -32768.0f)
            f = -32768.0f;
        *out++ = (int)f;
    }
}
