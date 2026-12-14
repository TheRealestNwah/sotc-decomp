/* EUC to Shift-JIS conversion of one character packed little-endian in an int
   (lead byte lowest); used by iosConvertStringEUCtoSJIS and the EUC font
   lookups. B_000C27A8 holds the bytes still to read, B_000C27AC the output,
   B_000C27B0 the last converted trail byte. */
extern int B_000C27A8;
extern int B_000C27AC;
extern int B_000C27B0;

#define NEXT(c) ((c) = B_000C27A8 & 0xFF, B_000C27A8 >>= 8)

#ifdef NONMATCHING
/* Parked: 20 words differ. Control flow, the EUC/SS2/SS3 tests and the
   kanji arithmetic match. Left: each byte fetch compiles to lbu where the
   Original loads the word and masks it with andi, plus one register in the
   kanji result. Every lbu-free fetch (an int temporary, an inline getter,
   int c or c2, a (unsigned char) cast) makes gcc hoist the 0x8E/0x8F
   constants out of the loop (105-111); a switch, a goto loop or a volatile
   asm does not stop that. */
static inline int is_ascii(int c)
{
    return c < 0x80;
}

int func_0001C238(int code)
{
    unsigned char c;
    unsigned char c2;
    int i;

    B_000C27A8 = code >> 8;
    c = code & 0xFF;
    B_000C27AC = 0;
    for (i = 0; i < 2; i++) {
        if (is_ascii(c)) {
            B_000C27AC = (B_000C27AC << 8) | c;
        } else if ((unsigned int)(c - 0xA1) < 0x5E) {
            NEXT(c2);
            if (c2 == 0) {
                B_000C27AC = (B_000C27AC << 8) | c;
                return B_000C27AC;
            }
            if ((unsigned int)(c2 - 0xA1) < 0x5E) {
                unsigned int h = c & 0x7F;

                c2 &= 0x7F;
                if ((unsigned char)(h & 1)) {
                    c2 += 0x1F;
                    h = (h >> 1) + 0x71;
                    if (c2 >= 0x7F)
                        c2++;
                } else {
                    h = (h >> 1) + 0x70;
                    c2 += 0x7E;
                }
                if (h >= 0xA0)
                    h = (unsigned char)(h + 0x40);
                B_000C27B0 = c2;
                B_000C27AC = (((B_000C27AC << 8) | (unsigned char)h) << 8) | c2;
            } else {
                B_000C27AC = (((B_000C27AC << 8) | c) << 8) | c2;
            }
        } else if (c == 0x8E) {
            NEXT(c);
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
        } else if (c == 0x8F) {
            NEXT(c);
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
            NEXT(c);
            if (c == 0)
                return B_000C27AC;
            B_000C27AC = (B_000C27AC << 8) | c;
        } else {
            B_000C27AC = (B_000C27AC << 8) | c;
        }
        NEXT(c);
        if (c == 0)
            return B_000C27AC;
    }
    return B_000C27AC;
}
#endif
