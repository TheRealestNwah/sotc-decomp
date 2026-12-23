/* The KERNEL font Source group (get_letter_type .. iosGetFontIDWithEUC). */

#include "port.h"
#include "kernel/iosfont.h"

extern int strlen(const char *s);
extern int B_000C2758[];
extern char D_00040D98[];
extern int B_000C27A8;
extern int B_000C27AC;
extern int B_000C27B0;

extern FontData B_000C27B8[];

static inline int sjis_to_jis(int code) {
    unsigned EE_LONG high = (code >> 8) & 0xFF;
    unsigned EE_LONG low = code & 0xFF;
    if (high - 0x81 < 0x1FULL) {
        high -= 0x81;
    } else if (high - 0xE0 < 0x10ULL) {
        high -= 0xC1;
    }
    high *= 2;
    if (low - 0x40 < 0x3FULL) {
        low -= 0x40;
    } else if (low - 0x80 < 0x1FULL) {
        low -= 0x41;
    } else if (low - 0x9F < 0x5EULL) {
        low -= 0x9F;
        high++;
    }
    return ((high + 1) << 8) + low + 0x2021;
}

static inline int font_id(int code) { return (code >> 8) * 0x5E + (code & 0xFF) - 0xC3F; }

static inline char *font_data(FontData *out, int idx, int id) {
    FontData *f = &B_000C27B8[id];
    char *r = *(char **)(f->d + 8) + idx * (*(int *)(f->d + 0x10) * *(int *)(f->d + 0x14));
    if (out != 0) {
        *out = *f;
    }
    return r;
}

int get_letter_type(unsigned int i) {
    if (i < 20) {
        return B_000C2758[i];
    }
    return 0;
}

/* EUC to Shift-JIS conversion of one character packed little-endian in an int
   (lead byte lowest); used by iosConvertStringEUCtoSJIS and the EUC font
   lookups. B_000C27A8 holds the bytes still to read, B_000C27AC the output,
   B_000C27B0 the last converted trail byte. */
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

/* The kanji pair reads each source byte through one shared int temp into signed char
   k[2] (the Original's lb and copy), keeps an unsigned char copy c of the lead byte, and
   adjusts the bytes with plain if/else in each arm of the trail < 0x9F branch; writing
   the trail test as >= 0x7F gives movn instead of movz. A block-local temp per byte
   would inherit k[1]'s $a0 preference and push c into $a2. */
int iosConvertStringSJIStoEUC(unsigned char *dst, char *src) {
    int len = strlen(src);
    int i;
    char k[2];
    int t;

    k[1] = 0;
    for (i = 0; i < len; dst++) {
        unsigned char c;

        t = *src++;
        k[0] = t;
        c = k[0];
        i++;
        if (c < 0x80) {
            *dst = c;
        } else if ((unsigned char)(c + 0x5F) < 0x3F) {
            *dst++ = 0x8E;
            *dst = c;
        } else {
            t = *src++;
            k[1] = t;
            i++;
            k[0] = c << 1;
            if ((unsigned char)k[1] < 0x9F) {
                if ((unsigned char)k[0] < 0x3F)
                    k[0] -= 0x61;
                else
                    k[0] += 0x1F;
                if ((unsigned char)k[1] >= 0x7F)
                    k[1] += 0x60;
                else
                    k[1] += 0x61;
            } else {
                if ((unsigned char)k[0] < 0x3F)
                    k[0] -= 0x60;
                else
                    k[0] += 0x20;
                k[1] += 2;
            }
            *dst++ = k[0];
            *dst = k[1];
        }
    }
    *dst = 0;
    return len >> 1;
}

int iosConvertStringEUCtoSJIS(unsigned char *dst, unsigned char *src) {
    int i = 0;
    int j = 0;
    int len = strlen((char *)src);

    for (; i < len; i++, j++) {
        unsigned char *s = src + i;

        if ((unsigned char)(*s + 0x5F) < 0x5E) {
            unsigned short c;

            i++;
            c = func_0001C238(s[0] | (s[1] << 8));
            dst[j + 1] = c;
            dst[j] = c >> 8;
            j++;
        } else {
            dst[j] = *s;
        }
    }
    dst[len] = 0;
    return len / 2;
}

int iosConvertStringEUCtoID(unsigned char *dst, unsigned char *src) {
    int i = 0;
    int len = strlen((char *)src);

    for (; i < len; i += 2) {
        *(short *)(dst + i) = font_id(sjis_to_jis(func_0001C238(*(unsigned short *)(src + i))));
    }
    dst[len] = 0;
    return len / 2;
}

int iosGetDataSizeOfFont(int i) { return ((int *)D_00040D98)[i]; }

char *iosGetFontDataWithID(FontData *out, int idx, int id) { return font_data(out, idx, id); }

char *iosGetFontDataWithJIS(FontData *out, int code, int font) { return font_data(out, font_id(code), font); }

char *iosGetFontDataWithSJIS(FontData *out, int code, int font) {
    return font_data(out, font_id(sjis_to_jis(code)), font);
}

char *iosGetFontDataWithEUC(FontData *out, int code, int font) {
    return font_data(out, font_id(sjis_to_jis(func_0001C238(code))), font);
}

int iosGetFontIDWithJIS(int arg0) { return font_id(arg0); }

int iosGetFontIDWithSJIS(int code) { return font_id(sjis_to_jis(code)); }

int iosGetFontIDWithEUC(int code) { return font_id(sjis_to_jis(func_0001C238(code))); }

int iosEntryLocaleFontNoLoad(int id, FontData *font)
{
    B_000C27B8[0] = *font;
    *(int *)(B_000C27B8[0].d + 8) = id;
    return id;
}

void iosGetFontInfo(FontData *info, int no)
{
    *info = B_000C27B8[no];
}

int iosGet2ByteCharCode(unsigned char *s)
{
    return (s[1] << 8) | s[0];
}
