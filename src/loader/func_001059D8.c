/* Parked attempt: 42 words differ. The Original keeps the space constant in
   one register for the whole function ($t0, saved across PutFont), indexes
   the first test by row*60 and the line start by row*15*4, and counts rows
   in $fp; this draft hoists the constant per row and keeps the row in $t0.
   Trailing-space scan as an entry test plus a do/while on a char pointer
   gives the Original's loop shape and length. */
#ifdef NONMATCHING
struct Cell {
    int attr;
    char c;
    char pad[3];
};

extern struct Cell D_0013ED90[][60];
extern int D_0013A168;
extern float D_00139D80;
extern int D_0013A150;
extern int D_0013A154;
extern int D_0013A158;
extern void PutFont(int c, int x, int y);

void func_001059D8(void)
{
    int row;
    int len;
    int max;
    int start;
    int col;
    struct Cell *p;
    float k;

    max = 60;
    for (row = 0; row < 40; row++) {
        len = 59;
        if (((struct Cell *)D_0013ED90)[row * 60 + len].c == ' ') {
            char *q = &D_0013ED90[row][59].c;
            do {
                q -= 8;
                len--;
                if (*q != ' ')
                    break;
            } while (len >= 0);
        }
        len++;
        if (len > max) {
            max = len;
        }
        start = 0;
        if (len >= 60) {
            start = len - 60;
            if (len - 60 - D_0013A168 >= 0) {
                start = D_0013A168;
            }
        }
        k = D_00139D80;
        p = &D_0013ED90[row][start];
        for (col = 0; col < 60; col++, p++) {
            if (p->c != ' ') {
                int a = *(volatile int *)&p->attr;
                D_0013A154 = ((a >> 16) & 0xFF) * k;
                D_0013A150 = (int)((unsigned int)a >> 24) * k;
                D_0013A158 = ((a >> 8) & 0xFF) * k;
                PutFont(p->c, col * 10 - 300, row * 10 - 200);
            }
        }
    }
    if (max - D_0013A168 - 60 < 0) {
        D_0013A168 = max - 60;
    }
}
#endif
