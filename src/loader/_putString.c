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
extern char D_00139320[]; /* newlib _ctype_ */
extern int LoaderSysPrintf(const char *fmt, ...);
extern unsigned int strlen(const char *s);

/* the Original inlines its own copy of ScrollDisplay */
static inline void ScrollDisplayInline(void)
{
    int x;
    int y;

    for (y = 1; y < 40; y++) {
        for (x = 0; x < 60; x++) {
            D_0013ED90[y - 1][x] = D_0013ED90[y][x];
        }
    }
    for (x = 0; x < 60; x++) {
        D_0013ED90[39][x] = D_0013A160;
    }
}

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
            struct Cell *p;
            row = D_0013A170;
            p = &D_0013ED90[row][D_0013A16C];
            col = D_0013A16C + 2;
            D_0013A16C = col;
            p->attr = -0x100;
            p->c = ' ';
        } else if (s[i] == '\n') {
            struct Cell *p = &D_0013ED90[D_0013A170][D_0013A16C];
            row = D_0013A170 + 1;
            D_0013A170 = row;
            D_0013A16C = 0;
            col = 0;
            D_0013A174 = 0;
            p->attr = -0x100;
            p->c = ' ';
        } else {
            struct Cell *p;
            row = D_0013A170;
            col = D_0013A16C;
            p = &D_0013ED90[row][col];
            p->attr = attr;
            if (s[i] == '\'') {
                D_0013A178 = !D_0013A178;
            }
            if (s[i] == '"') {
                D_0013A17C = !D_0013A17C;
            }
            p->c = D_0013A17C ? s[i] : ({ int x = s[i]; ((D_00139320 + 1)[x] & 2) ? x - 0x20 : x; });
            col++;
            D_0013A16C = col;
        }
        if (col >= 60) {
            /* a pointer store keeps gcse store motion from sinking the stores above */
            int *q = &D_0013A16C;
            col = 59;
            *q = col;
        }
        if (row >= 40) {
            ScrollDisplayInline();
            row = 39;
            D_0013A170 = row;
        }
    }
}
