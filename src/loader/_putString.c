/* Parked attempt: 125 words differ (full length). Control flow, the
   row/col locals kept across the bounds checks, the newlib-style toupper
   and the inlined ScrollDisplay follow the Original. gcc hoists the
   ctype table address out of the loop into $fp (one register more than
   the Original, which shifts every s-register); the Original indexes it
   in place (lui/addu/lbu %lo). Writing the scroll as a static inline
   ScrollDisplay() gets the gp-relative blank cell and s1/s6/s7 roles
   right but ends one word short. */
#ifdef NONMATCHING
struct Cell {
    int attr;
    char c;
    char pad[3];
};

extern struct Cell D_0013ED90[][60];
extern struct Cell D_0013A160;
extern int D_0013A16C;
extern int D_0013A170;
extern int D_0013A174;
extern int D_0013A178;
extern int D_0013A17C;
extern unsigned char D_00139321[256];
extern int LoaderSysPrintf(const char *fmt, ...);
extern unsigned int strlen(const char *s);

void _putString(int attr, char *s)
{
    unsigned int i;
    struct Cell *cell;
    char c;
    int x;
    int y;
    int row;
    int col;

    LoaderSysPrintf(s);
    for (i = 0; i < strlen(s); i++) {
        if (s[i] == '\t') {
            row = D_0013A170;
            col = D_0013A16C;
            cell = &D_0013ED90[row][col];
            col += 2;
            D_0013A16C = col;
            cell->c = ' ';
            cell->attr = -0x100;
        } else if (s[i] == '\n') {
            row = D_0013A170;
            col = D_0013A16C;
            cell = &D_0013ED90[row][col];
            row++;
            D_0013A170 = row;
            col = 0;
            D_0013A16C = 0;
            D_0013A174 = 0;
            cell->c = ' ';
            cell->attr = -0x100;
        } else {
            row = D_0013A170;
            col = D_0013A16C;
            cell = &D_0013ED90[row][col];
            cell->attr = attr;
            if (s[i] == '\'') {
                D_0013A178 = !D_0013A178;
            }
            c = s[i];
            if (c == '"') {
                D_0013A17C = !D_0013A17C;
            }
            {
                int t = s[i];
                if (D_0013A17C == 0) {
                    t = (D_00139321[t] & 2) ? t - 0x20 : t;
                }
                cell->c = t;
            }
            col++;
            D_0013A16C = col;
        }
        if (col >= 60) {
            col = 59;
            D_0013A16C = col;
        }
        if (row >= 40) {
            for (y = 1; y < 40; y++) {
                for (x = 0; x < 60; x++) {
                    D_0013ED90[y - 1][x] = D_0013ED90[y][x];
                }
            }
            for (x = 0; x < 60; x++) {
                D_0013ED90[39][x] = D_0013A160;
            }
            row = 39;
            D_0013A170 = row;
        }
    }
}
#endif
