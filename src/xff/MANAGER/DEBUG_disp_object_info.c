/* Parked: ~102 diffs. Debug overlay for a layout/character object: prints status lines then the animation names. The position format is held in a variable across the fptodp calls, the default name string is shared by both name lines, and the loop counts down a copy of the animation count. Remaining: saved-register rotation in the prologue and the default string is materialised as a full address up front instead of %hi early and %lo late. */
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

float DEBUG_disp_object_info(int obj, int ctx, float x, float y, float dy)
{
    char *layout;
    char *chara;
    char *c2;
    char *p;
    char *s;
    float *pos;
    int shown;
    int n;
    int cnt;
    char *e;
    char **q;
    char *fmt;
    char *def;

    if (obj != 0) {
        layout = GetLayoutClass(obj);
        if (layout != 0) {
            chara = GetCharacterClass(obj);
            fmt = RO_00114FC8;
            iosSetKPrintfLocateContext(ctx, x, y);
            y += dy;
            kprintfContext(ctx, RO_00114FC0, *(int *)(layout + 0x130));
            iosSetKPrintfLocateContext(ctx, x, y);
            y += dy;
            pos = *(float **)(layout + 0x134);
            kprintfContext(ctx, fmt, fptodp(pos[0]), fptodp(pos[1]), fptodp(pos[2]));
            if (chara != 0) {
                def = RO_00114F50;
                iosSetKPrintfLocateContext(ctx, x, y);
                c2 = GetCharacterClass(obj);
                s = def;
                if (c2 != 0)
                    s = *(char **)(*(char **)(c2 + 0x750) + 8);
                y += dy;
                kprintfContext(ctx, RO_00114FE0, s);
                iosSetKPrintfLocateContext(ctx, x, y);
                c2 = GetCharacterClass(obj);
                s = def;
                if (c2 != 0) {
                    p = *(char **)(c2 + 0x578);
                    if (p != 0)
                        s = *(char **)p;
                }
                y += dy;
                kprintfContext(ctx, RO_00114FF0, s);
                shown = 0;
                iosSetKPrintfLocateContext(ctx, x, y);
                y += dy;
                kprintfContext(ctx, RO_00114FF8, DEBUG_get_cur_using_anb_file_name(obj, RO_00115000));
                iosSetKPrintfLocateContext(ctx, x, y);
                y += dy;
                kprintfContext(ctx, RO_00115010, (int)*(float *)(chara + 0x720));
                iosSetKPrintfLocateContext(ctx, x, y);
                y += dy;
                kprintfContext(ctx, RO_00115020, GetCharacterClassCurAnimationTotalFrame(chara));
                iosSetKPrintfLocateContext(ctx, x, y);
                y += dy;
                kprintfContext(ctx, RO_00115030, fptodp(GetCharacterClassCurAnimationCurFrame(chara)));
                cnt = *(int *)(chara + 0x3FC);
                e = *(char **)(chara + 0x30C);
                x -= 100.0f;
                if (cnt > 0) {
                    n = cnt;
                    do {
                        if (*(int *)(e + 0x44) != -2) {
                            q = (char **)(e + 4);
                            if (shown == 0) {
                                iosSetKPrintfLocateContext(ctx, x, y);
                                y += dy;
                                kprintfContext(ctx, RO_00115040);
                            }
                            iosSetKPrintfLocateContext(ctx, x, y);
                            y += dy;
                            shown++;
                            kprintfContext(ctx, RO_00115060, DebugGetAnimObjName(*q + 0x50));
                        }
                        n--;
                        e += 0x80;
                    } while (n != 0);
                }
                if (shown == 0) {
                    iosSetKPrintfLocateContext(ctx, x, y);
                    y += dy;
                    kprintfContext(ctx, RO_00115068);
                }
            }
        }
    }
    return y;
}
#endif
