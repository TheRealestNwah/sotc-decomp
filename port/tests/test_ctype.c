/* The port's newlib table against the host's C locale. */
#include <ctype.h>
#include <stdio.h>

extern const char _ctype_[];

int main(void)
{
    int bad = _ctype_[0] != 0;

    for (int c = 0; c < 256; c++) {
        int f = (unsigned char)_ctype_[c + 1];

        if (!!(f & 01) != !!isupper(c) || !!(f & 02) != !!islower(c) || !!(f & 04) != !!isdigit(c) ||
            !!(f & 010) != !!isspace(c) || !!(f & 020) != !!ispunct(c) || !!(f & 040) != !!iscntrl(c) ||
            !!(f & 0104) != !!isxdigit(c) || !!(f & 027) != !!isgraph(c)) {
            printf("character %d: %o\n", c, f);
            bad = 1;
        }
    }
    return bad;
}
