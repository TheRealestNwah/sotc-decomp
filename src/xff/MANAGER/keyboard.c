/* MANAGER USB keyboard (kbGetStatus .. kbInit): keeps the keys' state from the IOP's reports. */

typedef struct {
    unsigned int on : 1;
    unsigned int press : 1;
    unsigned int release : 1;
    unsigned int repeat : 1;
    unsigned int pad : 28;
    int x4;
    int x8;
} KeyState;

typedef struct {
    KeyState now[256];
    int modifiers;
    KeyState frame[2][256]; /* keys seen during a frame: one being filled, one being read */
    int frameModifiers;
    int filling;
} KeyboardWork;

extern KeyboardWork B_0014A6C0;
extern void usbdevAddCallbackFunc(void *, int);

/* Returns the keys of the last frame, with the ones that went down or up in it, and starts the next frame. */
void kbGetStatus(KeyState *out, int *modifiers)
{
    int i;

    *modifiers = B_0014A6C0.frameModifiers;
    for (i = 0; i < 256; i++) {
        out[i].on = B_0014A6C0.frame[B_0014A6C0.filling][i].on;
        out[i].press = B_0014A6C0.frame[!B_0014A6C0.filling][i].on ? 0 : B_0014A6C0.frame[B_0014A6C0.filling][i].on;
        out[i].release = B_0014A6C0.frame[B_0014A6C0.filling][i].on ? 0 : B_0014A6C0.frame[!B_0014A6C0.filling][i].on;
    }
    B_0014A6C0.filling ^= 1;
    for (i = 0; i < 256; i++) {
        B_0014A6C0.frame[B_0014A6C0.filling][i].on = B_0014A6C0.now[i].on;
    }
    B_0014A6C0.frameModifiers = B_0014A6C0.modifiers;
}

/* Callback for the IOP's key reports. */
static int func_000CCAE8(unsigned char *msg)
{
    int i;

    for (i = 0; i < 256; i++)
        B_0014A6C0.now[i].on = 0;
    for (i = 0; i < msg[1] - 2; i++)
        B_0014A6C0.now[msg[4 + i]].on = 1;
    B_0014A6C0.modifiers = msg[2] & 0xF;
    for (i = 0; i < 256; i++)
        B_0014A6C0.frame[B_0014A6C0.filling][i].on |= B_0014A6C0.now[i].on;
    B_0014A6C0.frameModifiers |= B_0014A6C0.modifiers;
    return 1;
}

static inline void clearKeys(KeyState *k)
{
    int i;

    for (i = 0; i < 256; i++) {
        k[i].repeat = 0;
        k[i].release = 0;
        k[i].press = 0;
        k[i].on = 0;
    }
}

void kbInit(void)
{
    B_0014A6C0.filling = 0;
    B_0014A6C0.frameModifiers = 0;
    B_0014A6C0.modifiers = 0;
    clearKeys(B_0014A6C0.frame[0]);
    clearKeys(B_0014A6C0.frame[1]);
    clearKeys(B_0014A6C0.now);
    usbdevAddCallbackFunc(func_000CCAE8, 1);
}
