/* EUC to Shift-JIS conversion of one character packed little-endian in an int
   (lead byte lowest); used by iosConvertStringEUCtoSJIS and the EUC font
   lookups. B_000C27A8 holds the bytes still to read, B_000C27AC the output,
   B_000C27B0 the last converted trail byte. */
extern int B_000C27A8;
extern int B_000C27AC;
extern int B_000C27B0;

static inline void next_byte(int *p) {
    int t = B_000C27A8;

    B_000C27A8 = t >> 8;
    *p = t & 0xFF;
}

static inline int is_ascii(int c) { return c < 0x80; }

static int func_0001C238(int code) {
    unsigned char c;
    int c2;
    int i;

    B_000C27A8 = code >> 8;
    c = code & 0xFF;
    B_000C27AC = 0;
    for (i = 0; i < 2; i++) {
        if (is_ascii(c)) {
            B_000C27AC = (B_000C27AC << 8) | c;
        } else if ((unsigned int)(c - 0xA1) < 0x5E) {
            next_byte(&c2);
            if (c2 == 0) {
                B_000C27AC = (B_000C27AC << 8) | c;
                return B_000C27AC;
            }
            if ((unsigned int)(c2 - 0xA1) < 0x5E) {
                unsigned int h = c & 0x7F;
                unsigned char l = c2 & 0x7F;

                if ((unsigned char)(h & 1)) {
                    l += 0x1F;
                    h = (h >> 1) + 0x71;
                    if (l >= 0x7F)
                        l++;
                } else {
                    h = (h >> 1) + 0x70;
                    l += 0x7E;
                }
                if (h >= 0xA0)
                    h = (unsigned char)(h + 0x40);
                h = (unsigned char)h;
                B_000C27B0 = l;
                B_000C27AC = (((B_000C27AC << 8) | h) << 8) | l;
            } else {
                B_000C27AC = (((B_000C27AC << 8) | c) << 8) | c2;
            }
        } else if (c == 0x8E) {
            {
                int b;
                next_byte(&b);
                c = b;
            }
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
        } else if (c == 0x8F) {
            {
                int b;
                next_byte(&b);
                c = b;
            }
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
            {
                int b;
                next_byte(&b);
                c = b;
            }
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
        } else {
            B_000C27AC = (B_000C27AC << 8) | c;
        }
        {
            int b;
            next_byte(&b);
            c = b;
        }
        if (c == 0)
            return B_000C27AC;
    }
    return B_000C27AC;
}
