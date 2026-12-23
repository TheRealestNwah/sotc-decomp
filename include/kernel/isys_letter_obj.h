#ifndef KERNEL_ISYS_LETTER_OBJ_H
#define KERNEL_ISYS_LETTER_OBJ_H

typedef struct {
    char x0[0x8];
    unsigned char type;
    char x9[0x13];
    void *post;
} LetterObj;

void isysInitISYSLetterObj(LetterObj *object);
void isysFlushISYSLetterObj(LetterObj *object);
LetterObj *isysGetLetterObj(LetterObj *object);
void isysLetterObjDiscardLetterAll(LetterObj *object);

#endif /* KERNEL_ISYS_LETTER_OBJ_H */
