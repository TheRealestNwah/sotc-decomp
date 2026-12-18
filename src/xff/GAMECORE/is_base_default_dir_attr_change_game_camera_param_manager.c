#ifdef NONMATCHING
/* Parked: 22 words differ. An empty asm after the kind load (sweep) took it from 24. The empty asm on same stops gcc threading the constant into each branch; the switch scores better than the if chain (31) but compiles to range tests where the Original compares 0, 4, 5 and 6 one at a time. Remaining: the Original keeps the result in $v0 and same in $v1, loads the kinds in the other order, and tests same with a branch instead of sltiu. */
int is_base_default_dir_attr_change_game_camera_param_manager(int *p)
{
    int ret = 0;

    if (*p != 0) {
        char *a2 = (char *)p + 0x5C;
        int same;

        int *q = p + 4;

        if (q != 0) {
            char *a0 = (char *)p + 0x6B0;
            int kind = *(int *)(a0 + 0x8C);
            __asm__ volatile("");

            same = 0;
            if (kind == *(int *)(a2 + 0x8C)) {
                same = 0;
                if (*(int *)(a0 + 0xA8) == *(int *)(a2 + 0xA8)) {
                    same = 1;
                    if (kind != 1) {
                        int v = *(int *)(a0 + 0x90);

                        if (v == *(int *)(a2 + 0x90) && (unsigned int)(v - 0x64) < 3) {
                            switch (kind) {
                            case 0: case 4: case 5: case 6: break;
                            default: same = 0;
                            }
                        } else
                            same = 0;
                    }
                }
            }
        } else
            same = 0;
        __asm__("" : "+r"(same));
        ret = 1;
        if (same != 0)
            ret = 0;
    }
    return ret;
}
#else
int is_base_default_dir_attr_change_game_camera_param_manager(int *p);
#endif
