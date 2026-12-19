typedef struct {
    short *buf;
    float *out;
    int len;
    int pad;
    int pos;
} Dsp;

/* Looping stereo PCM has 256 left samples followed by 256 right samples.
 * The saved position is in the left block. Check the loop end against the
 * right channel before skipping over the next right block. */
static void func_0002E068(Dsp *s, int n, int l, int r, int lo, int hi)
{
    float *left = s->out;
    short *buf = s->buf;
    float *right = left + 256;
    int pos = s->pos;
    int k, c;

    for (k = 0; k < n; k += 512) {
        for (c = 0; c < 256; c++) {
            int rightPos, nextRight;

            *left++ = (float)(buf[pos] * l / 100);
            rightPos = pos + 256;
            *right++ = (float)(buf[rightPos] * r / 100);

            pos++;
            nextRight = pos + 256;
            if (nextRight >= hi) {
                nextRight = lo + 256;
                pos = lo;
            }
            if (pos & 256) {
                nextRight += 256;
                pos += 256;
            }
        }
        left += 256;
        right += 256;
    }
    s->pos = pos;
}
