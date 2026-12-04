extern float D_0017B720;
extern int func_000ED3A0(char *, void *);
extern void func_000E97A0(char *, void *, void *);
extern char *get_camera_lws_animation_param(int);
extern void func_000E9900(char *, int, void *);
extern void func_000E9CC8(char *, void *, void *);
extern void func_000EA258(char *, void *, void *);
extern void CAM_copy_camera_base_data(void *, void *);

#define I(o) (*(int *)(a + (o)))
#define F(o) (*(float *)(a + (o)))
#define P(o) (*(float *)(prm + (o)))

/* Camera mode step: restarts the mode when asked, then either runs the LWS animation camera
   (0x90), advancing its time (0x100) and ending it once both lengths have passed, or the plain
   transition, advancing 0x104 and setting the next mode (0x8C) when it is over. */
static void func_000E9AA0(char *a, void *b, void *c, int force)
{
    char *prm;

    if (func_000ED3A0(a, c) == 1 || force == 1)
        func_000E97A0(a, b, c);
    I(0x98) = 0;
    if (I(0x90) != 0) {
        prm = get_camera_lws_animation_param(I(0x90));
        if (F(0x100) <= 0.0f && P(0x8C) <= 0.0f && P(0x90) <= 0.0f)
            I(0x98) = 1;
        func_000E9900(a, I(0x90), c);
        F(0x100) += D_0017B720;
        F(0x104) = -1.0f;
        if (I(0x8C) == 0 && P(0x8C) <= F(0x100) && P(0x90) <= F(0x100) && I(0x98) == 0)
            I(0x8C) = 1;
        func_000E9CC8(a, b, c);
    } else {
        if (I(0x94) != 0 || I(0xFC) != 0 || I(0xF8) != 0) {
            I(0x8C) = 3;
        } else if (I(0xD8) == 0) {
            __asm__ __volatile__("");
            I(0x8C) = 4;
        } else {
                if (F(0x104) < 0.0f) {
                    if (F(0xEC) <= 0.0f && F(0xF0) <= 0.0f)
                        I(0x98) = 1;
                    F(0x104) = 0.0f;
                    CAM_copy_camera_base_data(a + 0x140, a + 0x230);
                    I(0x8C) = 2;
                }
                F(0x104) += D_0017B720;
                if (F(0xEC) <= F(0x104) && F(0xF0) <= F(0x104) && I(0x98) == 0)
                    I(0x8C) = 4;
        }
    }
    func_000EA258(a, b, c);
    I(0x84) = 0;
}
