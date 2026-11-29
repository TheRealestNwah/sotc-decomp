#ifdef NONMATCHING
/* Parked: 5 diffs, same size. Runs the two camera sub-updates, then resets or updates the visible-angle manager at o+0x390 depending on mode. Pinning o to $20 gives the Original register allocation (o s4, a s1, b s3, c s2), and passing the manager arguments through locals pinned to $4-$7/$f12 shares their setup before the mode branch like the Original. Remaining: the doit tail's epilogue restores s0-s4 in order; the Original restores s4 first.*/
extern void func_000D70B8(char *cam, void *unused, int arg, float yaw, float pitch, float rate);
extern void func_000D7138(char *cam, void *a, void *c, int mode, float rate);
extern void doit_camera_target_visible_angle_manager(void *mgr, void *a, void *b, void *c, float rate);
extern void reset_camera_target_visible_angle_manager(void *mgr, void *a, void *b, void *c, float rate);

static void func_000D6F28(char *o_, void *a_, void *b_, void *c_, int mode, float yaw, float pitch, float rate)
{
    register char *o __asm__("$20") = o_;
    void *a = a_;
    void *b = b_;
    void *c = c_;
    func_000D70B8(o, b, mode, yaw, pitch, rate);
    func_000D7138(o, a, c, mode, rate);
    {
        register char *m __asm__("$4") = o + 0x390;
        register void *x __asm__("$5") = a;
        register void *y __asm__("$6") = b;
        register void *z __asm__("$7") = c;
        register float r __asm__("$f12") = rate;
        
        if (mode == 1) {
            reset_camera_target_visible_angle_manager(m, x, y, z, r);
            return;
        }
        doit_camera_target_visible_angle_manager(m, x, y, z, r);
    }
}
#endif
