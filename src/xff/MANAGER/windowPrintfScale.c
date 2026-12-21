/* Window-relative scaled printf (varargs; template kPrintfScale): same as windowPrintf with a scale argument.
   The window flag (bit 2 of the 64-bit word at 0x1B8) is tested as (int)(flags >> 2) & 1:
   the shift pair is then one instruction to the scheduler, which gives the Original's order
   against the va_list spills. fmt is pinned to $s1, which also leaves x and y in $f21/$f22. */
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

    if (((int)(*(long *)(w + 0x1B8) >> 2) & 1) == 0)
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
