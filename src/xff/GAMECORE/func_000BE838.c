extern float getPlayerMaxGripRatio(void);
extern float iosGetSinf(float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void *texSearchMopByName(char *);
extern void *texTransRequest(void *, int, int);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int, long);
extern float D_0017AFF0;
extern float D_0017AFFC;
extern float D_0017B000;
extern float D_0017B008[];
extern float B_0019CD10[];
extern float B_0019CD28[];
extern float B_0019CD40;
extern char RO_00180240[];
extern void func_000BCCF0(void *, void *, float);
extern void func_000BD348(void *);
extern void func_000BDA78(void *, void *);
extern void func_000BD7A0(void *);
extern void func_000BE108(float *, void *, void *);
extern void func_000BE550(float *, void *);

/* Grip gauge: updates the grip and stamina fade levels from the max grip ratio, pulses the
   gauge while stamina is low, and draws the gauge and the active roll-ups. */
static void func_000BE838(float dt)
{
    char buf[0x2C0];
    char buf2[0x2C0];
    float g;
    float t;
    float x;
    register float s asm("$f20"); /* the Original keeps the gauge scale in $f20 */
    float one;

    s = 1.0f;
    g = getPlayerMaxGripRatio();
    D_0017AFF0 = g;
    if (7.0f <= g) {
        D_0017AFFC = 0.0f;
    } else if (g <= s) {
        D_0017AFFC = s;
    } else {
        D_0017AFFC = -(g - s) / 6.0f + s;
    }
    t = D_0017B008[2] * D_0017AFF0;
    if (7.0f <= t) {
        D_0017B000 = 0.0f;
    } else if (t <= 1.0f) {
        D_0017B000 = 1.0f;
    } else {
        D_0017B000 = -(t - 1.0f) / 6.0f + 1.0f;
    }
    x = (0.5f - D_0017B008[2]) * 2.0f;
    if (x <= 0.0f) {
        s = 1.0f;
    } else {
        s = 1.0f;
        x = dt * 3.1415926f * 30.0f / ((1.0f - x) * 10.0f + x * 3.0f);
        B_0019CD40 += x;
        s += (iosGetSinf(B_0019CD40) + s) * 0.5f * 1.5f;
    }
    iosDlPushLayer(0x19);
    texTransRequest(texSearchMopByName(RO_00180240), 0, 0);
    gsRegBegin();
    gsReg(0x47, 0x31001);
    gsReg(0x42, (0x80L << 32) | 0x44);
    func_000BCCF0(buf, buf2, s);
    func_000BD348(buf);
    func_000BDA78(buf, buf2);
    func_000BD7A0(buf);
    gsRegEnd();
    if (0.0f < B_0019CD10[5] || 0.0f < B_0019CD28[5]) {
        gsRegBegin();
        gsReg(8, 0);
        if (0.0f < B_0019CD10[5]) {
            func_000BE108(B_0019CD10, buf, buf2);
        }
        if (0.0f < B_0019CD28[5]) {
            func_000BE550(B_0019CD28, buf);
        }
        gsRegEnd();
    }
    iosDlPopLayer();
}
