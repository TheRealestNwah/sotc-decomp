/* The body of loadCellRuns' addRun, seamless_stage.c.
 * Included inside its parent on the PS2 (a GCC nested function) and at file
 * scope on the port. */
    {
        Run *run = iosMallocAlign(rootPtn, 0x18, 4);
        int i;

        run->dir = dir;
        run->z = z;
        run->x = minX + x;
        run->y = minY + y;
        run->count = count;
        run->next = 0;
        cur = head;
        if (cur == 0)
            head = run;
        else {
            for (;;) {
                if (cur->next == 0) {
                    cur->next = run;
                    break;
                }
                cur = cur->next;
            }
        }
        switch (dir) {
        case 0:
            for (i = 0; i < count; i++)
                map[x + i][y] = -2;
            break;
        case 1:
            for (i = 0; i < count; i++)
                map[x][y + i] = -2;
            break;
        }
    }
