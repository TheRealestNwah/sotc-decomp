/* Walks the parts of one SpriteMenu sub-record and fills each part from the save-slot block at base + 0x110 + idx * 152. Strings SP_FILE_NAME_child1/3/4/5 (rodata order: 3, 1, 4, 5); child3 shows slot+0x11C/0x13C or -1 (format 0), child1 the +0x30 value (format 2), child4 the +0x34 value + 1 clamped to 0..99 (format 0 below 2, else 2), and child5 a 1.0f/0.0f scale from +0x3C on parts without flag 0x40.
 * The Original keeps idx * 19 in $s6 and shifts it by 3 again for child3 instead of sharing idx * 152, with a pointer copy before the 0x13C load. No plain struct or inline-accessor form reproduced that (gcc shares idx * 152 every time), so the register pins and empty asm statements below steer it. */
extern int MakeStrHashValue(const char *);
extern void SpriteMenuSetNumPartsFormatByPartsParam(void *, char *, unsigned char);

static void func_00065C70(void *menu_, int *sub, char *base_, int idx)
{
    register void *menu asm("$19") = menu_;
    register char *base asm("$21") = base_;
    int n = sub[3];
    register char *parts asm("$4") = (char *)sub[1];
    register int poff asm("$3") = n * 0x44;
    register char *part asm("$20") = parts + poff;
    char *slot;
    int j = 0;
    register int off asm("$23");
    int k;

    if (((*(unsigned int *)(part + 8) >> 4) & 0x3FF) == 0)
        return;
    k = idx * 19;
    slot = (char *)(k * 8 + (unsigned)(base + 0x110));
    asm("" : "+r"(k)); /* stops k * 8 being shared with the loop */
    off = 0;
    do {
        char *e = *(char **)(part + 4) + off;
        int *o = *(int **)e;

        if (*(unsigned int *)((char *)o + 0x10) & 0x40) {
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child3")) {
                register int i asm("$4");
                register char *b asm("$3");
                register int val asm("$2");

                i = k * 8;
                b = (char *)(i + (unsigned)base);
                asm("" : : "r"(b), "r"(i));
                val = *(int *)(b + 0x11C) ^ 1;
                asm("" : "+r"(val) : "r"(i));
                if (val == 0) {
                    val = (int)b;
                    asm("" : "+r"(val));
                    val = *(int *)(val + 0x13C);
                } else
                    val = -1;
                o[3] = val;
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, 0);
            }
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child1")) {
                o[3] = *(int *)(slot + 0x30);
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, 2);
            }
            if (o[1] == MakeStrHashValue("SP_FILE_NAME_child4")) {
                int v = *(int *)(slot + 0x34) + 1;
                int c;

                if (v < 0)
                    v = 0;
                o[3] = v;
                c = v;
                if (c >= 100) {
                    o[3] = 99;
                    c = 99;
                }
                SpriteMenuSetNumPartsFormatByPartsParam(menu, e, c < 2 ? 0 : 2);
            }
        } else if (o[1] == MakeStrHashValue("SP_FILE_NAME_child5")) {
            *(float *)(e + 0x14) = *(int *)(slot + 0x3C) != 0 ? 1.0f : 0.0f;
        }
        j++;
        off += 0x1C;
    } while (j < (int)((*(unsigned int *)(part + 8) >> 4) & 0x3FF));
}
