/* Draws the 60 by 40 character screen, one dimmed character at a time, skipping spaces. A row longer than the screen is
 * scrolled left by D_0013A168, which is pulled back when no row reaches that far any more. */
struct Cell {
    int attr; /* Colour: r, g and b from the top byte down. */
    char c;
    char pad[3];
};

extern struct Cell D_0013ED90[][60];
extern int D_0013A168;
/* 0.8f in the Original's literal pool: the Loader splice doesn't take constants from C yet. */
extern const float D_00139D80;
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

    max = 60;
    for (row = 0; row < 40; row++) {
        for (len = 59; D_0013ED90[row][len].c == ' ' && len >= 0; len--)
            ;
        len++;
        if (len > max)
            max = len;
        if (len < 60)
            start = 0;
        else if (len - D_0013A168 - 60 < 0)
            start = len - 60;
        else
            start = D_0013A168;
        for (col = 0; col < 60; col++) {
            struct Cell *cells = &D_0013ED90[row][start];

            if (cells[col].c != ' ') {
                int attr = cells[col].attr;

                D_0013A150 = (attr >> 24) & 0xFF;
                D_0013A154 = (attr >> 16) & 0xFF;
                D_0013A158 = (attr >> 8) & 0xFF;
                D_0013A150 *= D_00139D80;
                D_0013A154 *= D_00139D80;
                D_0013A158 *= D_00139D80;
                PutFont(cells[col].c, col * 10 - 300, row * 10 - 200);
            }
        }
    }
    if (max - D_0013A168 - 60 < 0)
        D_0013A168 = max - 60;
}
