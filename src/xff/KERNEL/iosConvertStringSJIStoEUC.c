extern int strlen(const char *s);

/* The kanji pair reads each source byte through one shared int temp into signed char
   k[2] (the Original's lb and copy), keeps an unsigned char copy c of the lead byte, and
   adjusts the bytes with plain if/else in each arm of the trail < 0x9F branch; writing
   the trail test as >= 0x7F gives movn instead of movz. A block-local temp per byte
   would inherit k[1]'s $a0 preference and push c into $a2. */
int iosConvertStringSJIStoEUC(unsigned char *dst, char *src)
{
    int len = strlen(src);
    int i;
    char k[2];
    int t;

    k[1] = 0;
    for (i = 0; i < len; dst++) {
        unsigned char c;

        t = *src++; k[0] = t;
        c = k[0];
        i++;
        if (c < 0x80) {
            *dst = c;
        } else if ((unsigned char)(c + 0x5F) < 0x3F) {
            *dst++ = 0x8E;
            *dst = c;
        } else {
            t = *src++; k[1] = t;
            i++;
            k[0] = c << 1;
            if ((unsigned char)k[1] < 0x9F) {
                if ((unsigned char)k[0] < 0x3F) k[0] -= 0x61; else k[0] += 0x1F;
                if ((unsigned char)k[1] >= 0x7F) k[1] += 0x60; else k[1] += 0x61;
            } else {
                if ((unsigned char)k[0] < 0x3F) k[0] -= 0x60; else k[0] += 0x20;
                k[1] += 2;
            }
            *dst++ = k[0];
            *dst = k[1];
        }
    }
    *dst = 0;
    return len >> 1;
}
