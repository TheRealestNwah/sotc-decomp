#ifndef KERNEL_IOSFONT_H
#define KERNEL_IOSFONT_H

typedef struct {
    char d[32];
} FontData;

int get_letter_type(unsigned int i);
int iosConvertStringSJIStoEUC(unsigned char *dst, char *src);
int iosConvertStringEUCtoSJIS(unsigned char *dst, unsigned char *src);
int iosConvertStringEUCtoID(unsigned char *dst, unsigned char *src);
int iosGetDataSizeOfFont(int i);
char *iosGetFontDataWithID(FontData *out, int idx, int id);
char *iosGetFontDataWithJIS(FontData *out, int code, int font);
char *iosGetFontDataWithSJIS(FontData *out, int code, int font);
char *iosGetFontDataWithEUC(FontData *out, int code, int font);
int iosGetFontIDWithJIS(int arg0);
int iosGetFontIDWithSJIS(int code);
int iosGetFontIDWithEUC(int code);
int iosEntryLocaleFontNoLoad(int id, FontData *font);
void iosGetFontInfo(FontData *info, int no);
int iosGet2ByteCharCode(unsigned char *s);

#endif /* KERNEL_IOSFONT_H */
