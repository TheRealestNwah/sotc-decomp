/* The KERNEL table of letter types. */
#include "kernel/letter_type.h"

extern LetterType *B_000C2758[];

void constructor_letter_type(LetterType *type)
{
    type->x0 = 2;
    type->size = 0;
    type->init = 0;
    type->filter = 0;
    type->extra = 0;
    type->post = 0;
}

int entry_new_letter_type(LetterType *type)
{
    int i;
    for (i = 0; i < NB_LETTER_TYPES; i++) {
        if (B_000C2758[i] == 0) {
            B_000C2758[i] = type;
            return i;
        }
    }
    return -1;
}

void init_letter_type_store(void)
{
    int i;
    for (i = NB_LETTER_TYPES - 1; i >= 0; i--)
        B_000C2758[i] = 0;
}
