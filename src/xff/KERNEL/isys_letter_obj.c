/* KERNEL objects that can receive letters. */
#include "kernel/isys_letter_obj.h"

extern void *create_letter_post();
extern void check_free_letter_post(void **);
extern void open_letter_post(void *);
extern void discard_all_letter_in_post(void *);
extern void close_letter_post(void *);

void isysInitISYSLetterObj(LetterObj *object)
{
    object->post = create_letter_post();
}

void isysFlushISYSLetterObj(LetterObj *object)
{
    check_free_letter_post(&object->post);
}

static inline LetterObj *getLetterObj(LetterObj *o)
{
    switch (o->type) {
    case 6:
    case 9:
    case 11:
    case 13:
    case 22:
        return o;
    case 7:
    case 8:
    case 10:
    case 12:
    case 14 ... 21:
        break;
    }
    return 0;
}

LetterObj *isysGetLetterObj(LetterObj *object)
{
    return getLetterObj(object);
}

void isysLetterObjDiscardLetterAll(LetterObj *object)
{
    if (getLetterObj(object) != 0) {
        void *post = getLetterObj(object)->post;

        open_letter_post(post);
        discard_all_letter_in_post(post);
        close_letter_post(post);
    }
}
