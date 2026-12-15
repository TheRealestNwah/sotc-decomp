/* Parked: 6 differing words. Debug overlay for a layout/character object: prints status lines,
   then the control-mode and latest-motion names. The two name lines use the group's own
   DEBUG_get_cntrl_mode_name / DEBUG_get_latest_motion_name bodies as static inlines (default
   RO_00114F50), which gives the Original's branch shapes and shared lui. The format string is
   set before GetCharacterClass (lui in its delay slot) and pinned to $s1; empty asm after the
   first two kprintf lines. Remaining: the argument order (a0 against f13/add.s) of the two
   iosSetKPrintfLocateContext calls after those asm statements, at 0x98 and 0x1E0. */
#ifdef NONMATCHING
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern void iosSetKPrintfLocateContext(int, float, float);
extern void kprintfContext(int, const char *, ...);
extern double fptodp(float);
extern int GetCharacterClassCurAnimationTotalFrame(char *);
extern float GetCharacterClassCurAnimationCurFrame(char *);
extern const char *DebugGetAnimObjName(char *);
extern const char *DEBUG_get_cur_using_anb_file_name(int, const char *);
extern char RO_00114F50[];
extern char RO_00114FC0[];
extern char RO_00114FC8[];
extern char RO_00114FE0[];
extern char RO_00114FF0[];
extern char RO_00114FF8[];
extern char RO_00115000[];
extern char RO_00115010[];
extern char RO_00115020[];
extern char RO_00115030[];
extern char RO_00115040[];
extern char RO_00115060[];
extern char RO_00115068[];

static inline char *DEBUG_get_cntrl_mode_name(int actor, char *def)
{
    char *c = GetCharacterClass(actor);
    if (c != 0)
        return *(char **)(*(char **)(c + 0x750) + 8);
    return def;
}

static inline char *DEBUG_get_latest_motion_name(int actor, char *def)
{
    char *c = GetCharacterClass(actor);
    char **m;
    if (c == 0)
        goto no;
    m = *(char ***)(c + 0x578);
    if (m == 0)
        goto no;
    return *m;
no:
    return def;
}

float DEBUG_disp_object_info(int obj, int ctx, float x, float y, float dy)
{
    char *layout;
    char *chara;
    char *c2;
    char *s;
    char *t;
    float *pos;
    char *e;
    int n;
    int shown;
    int i;
    register char *fmt asm("$17");

    if (obj != 0 && (layout = GetLayoutClass(obj)) != 0) {
    fmt = RO_00114FC8;
    chara = GetCharacterClass(obj);
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    kprintfContext(ctx, RO_00114FC0, *(int *)(layout + 0x130));
    __asm__ volatile("");
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    pos = *(float **)(layout + 0x134);
    kprintfContext(ctx, fmt, fptodp(pos[0]), fptodp(pos[1]), fptodp(pos[2]));
    if (chara != 0) {
    iosSetKPrintfLocateContext(ctx, x, y);
    s = DEBUG_get_cntrl_mode_name(obj, RO_00114F50);
    y += dy;
    kprintfContext(ctx, RO_00114FE0, s);
    iosSetKPrintfLocateContext(ctx, x, y);
    s = DEBUG_get_latest_motion_name(obj, RO_00114F50);
    y += dy;
    kprintfContext(ctx, RO_00114FF0, s);
    shown = 0;
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    kprintfContext(ctx, RO_00114FF8, DEBUG_get_cur_using_anb_file_name(obj, RO_00115000));
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    kprintfContext(ctx, RO_00115010, (int)*(float *)(chara + 0x720));
    __asm__ volatile("");
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    kprintfContext(ctx, RO_00115020, GetCharacterClassCurAnimationTotalFrame(chara));
    iosSetKPrintfLocateContext(ctx, x, y);
    y += dy;
    kprintfContext(ctx, RO_00115030, fptodp(GetCharacterClassCurAnimationCurFrame(chara)));
    n = *(int *)(chara + 0x3FC);
    e = *(char **)(chara + 0x30C);
    x -= 100.0f;
    if (n > 0) {
        i = n;
        do {
            if (*(int *)(e + 0x44) != -2) {
                char **pp = (char **)(e + 4);
                if (shown == 0) {
                    iosSetKPrintfLocateContext(ctx, x, y);
                    y += dy;
                    kprintfContext(ctx, RO_00115040);
                }
                iosSetKPrintfLocateContext(ctx, x, y);
                shown++;
                kprintfContext(ctx, RO_00115060, DebugGetAnimObjName(*pp + 0x50));
                y += dy;
            }
            i--;
            e += 0x80;
        } while (i != 0);
    }
    if (shown == 0) {
        iosSetKPrintfLocateContext(ctx, x, y);
        kprintfContext(ctx, RO_00115068);
        y += dy;
    }
    }
    }
    return y;
}
#endif
