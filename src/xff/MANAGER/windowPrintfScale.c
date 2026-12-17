/* Parked: 4 diffs (was 53; fmt pinned to $s1 gives 10 -> 4). kColor takes its int argument last, and the board is restored before iosDlPopLayer(). Left: x and y land in $f22/$f21 swapped, and the va_list spills schedule differently. Earlier notes: Parked: 53 diffs, same length (177 words). Window-relative scaled printf (varargs; template kPrintfScale): fades by D_00139B68[D_00139BC0] unless window flag bit 2 is set, culls when the window-relative point is outside (-16, size) (w+0x26C/0x270), formats into a stack buffer with the font board temporarily cleared, pushes layer 0x1E, sets the window colour from w+0x1F0 (4 u32 bytes /255, alpha * 1/128 * fade, + packed) and calls kPrintfScale at the point minus half the size. The cull test uses px/py locals (the call recomputes the sums). Remaining diffs: the Original keeps x/y in $f21/$f22 (ours $f22/$f21), schedules the va_list spills between the flag shifts, and loads the packed colour word (w+0x200) right before kColor; declaration and statement orders did not change either. */
typedef char *va_list;
#define va_start(ap, last)     (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))

extern float D_00139B68[];
extern int D_00139BC0;
extern int *getFontBoard(void);
extern int vsprintf(char *, const char *, va_list);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int kColor(float, float, float, float, int);
extern void kPrintfScale(int, int, float, const char *, ...);

#ifdef NONMATCHING
void windowPrintfScale(char *w, const char *fmt_, float x, float y, float scale, ...)
{
    register const char *fmt asm("$17") = fmt_;
    char buf[0x100];
    va_list ap;
    float fade;
    float px, py;
    int *board;
    int saved;
    unsigned int *col;

    if (((int)((*(long *)(w + 0x1B8) << 30) >> 32) & 1) == 0)
        fade = D_00139B68[D_00139BC0];
    else
        fade = 1.0f;
    px = x + *(float *)(w + 0x198);
    py = y + *(float *)(w + 0x19C);
    if (px > -16.0f && py > -16.0f && px < *(float *)(w + 0x26C) && py < *(float *)(w + 0x270)) {
        board = getFontBoard();
        saved = *board;
        va_start(ap, scale);
        vsprintf(buf, fmt, ap);
        *board = 0;
        col = (unsigned int *)(w + 0x1F0);
        iosDlPushLayer(0x1E);
        kColor((float)col[0] / 255.0f, (float)col[1] / 255.0f, (float)col[2] / 255.0f,
               (float)col[3] * 0.0078125f * fade, col[4]);
        kPrintfScale((int)(x + *(float *)(w + 0x198) - *(float *)(w + 0x26C) * 0.5f), (int)(y + *(float *)(w + 0x19C) - *(float *)(w + 0x270) * 0.5f), scale, buf);
        *board = saved;
        iosDlPopLayer();
    }
}
#endif
