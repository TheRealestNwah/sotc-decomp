/* Keyboard status: the work block holds KeyState buf[2][256] at 0xC04. The current state is buf[count2][i] and the previous one buf[!count2][i]. */
typedef struct {
    unsigned int on : 1;
    unsigned int press : 1;
    unsigned int release : 1;
    unsigned int repeat : 1;
    int pad[2];
} KeyState;

typedef struct {
    KeyState key0[256];
    int count0;
    KeyState buf[2][256];
    int count1;
    int count2;
} KbWork;

extern KbWork B_0014A6C0;

void kbGetStatus(KeyState *out, int *count)
{
    int i;

    *count = B_0014A6C0.count1;
    for (i = 0; i < 256; i++) {
        out[i].on = B_0014A6C0.buf[B_0014A6C0.count2][i].on;
        out[i].press = B_0014A6C0.buf[!B_0014A6C0.count2][i].on ? 0 : B_0014A6C0.buf[B_0014A6C0.count2][i].on;
        out[i].release = B_0014A6C0.buf[B_0014A6C0.count2][i].on ? 0 : B_0014A6C0.buf[!B_0014A6C0.count2][i].on;
    }
    B_0014A6C0.count2 ^= 1;
    for (i = 0; i < 256; i++) {
        B_0014A6C0.buf[B_0014A6C0.count2][i].on = B_0014A6C0.key0[i].on;
    }
    B_0014A6C0.count1 = B_0014A6C0.count0;
}
