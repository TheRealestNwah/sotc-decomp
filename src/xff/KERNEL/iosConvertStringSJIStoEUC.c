extern int strlen(const char *s);

#ifdef NONMATCHING
/* Parked: 59 words differ. The prologue, the counters, the ASCII and
   half-width kana paths and the k[] stores after the loop match. In the
   kanji pair the Original keeps the signed bytes (lb) in registers, picks
   the lead and trail results with movz/movn and copies them in each arm of
   the trail < 0x9F branch; here the loads are lbu and the branch arms fold
   into the selects. */
int iosConvertStringSJIStoEUC(unsigned char *dst, char *src)
{
    int len = strlen(src);
    int i;
    unsigned char k[2];

    k[1] = 0;
    for (i = 0; i < len; dst++) {
        unsigned char c;

        k[0] = (signed char)*src++;
        c = k[0];
        i++;
        if (c < 0x80) {
            *dst = c;
        } else if ((unsigned char)(c + 0x5F) < 0x3F) {
            *dst++ = 0x8E;
            *dst = c;
        } else {
            int lo, a, b, h;

            k[1] = *src++;
            i++;
            h = c << 1;
            lo = (unsigned char)k[1] < 0x7F ? k[1] + 0x61 : k[1] + 0x60;
            k[0] = h;
            a = (unsigned char)k[0] < 0x3F ? h - 0x61 : h + 0x1F;
            b = (unsigned char)k[0] < 0x3F ? h - 0x60 : h + 0x20;
            if ((unsigned char)k[1] < 0x9F) {
                k[0] = a;
                k[1] = lo;
            } else {
                k[0] = b;
                k[1] += 2;
            }
            *dst++ = k[0];
            *dst = k[1];
        }
    }
    *dst = 0;
    return len >> 1;
}
#endif
