/* The KERNEL letter Source group (create_letter .. get_letter_contents_data). */

#include "kernel/letter.h"

extern void *g_pLetterMem;
extern LetterType *get_letter_type(int);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
static void func_0001BB90(Letter *, int, int, LetterType *);

/* Matches only with -fno-strict-aliasing (config/ee_cflags.json). */
Letter *create_letter(void **out_data, void **out_data2, int type, int a3, int a4)
{
    LetterType *lt = get_letter_type(type);
    Letter *l;
    if (lt != 0) {
    l = iosMallocAlign(g_pLetterMem, lt->size + lt->extra + 0x30, 0x10);
    if (l != 0) {
    l->type = type;
    l->refs = 1;
    l->delay = 0;
    l->elapsed = 0;
    l->lt = lt;
    func_0001BB90(l, a3, a4, lt);
    l->data = (char *)l + 0x30;
    if (l->lt->init)
        l->lt->init(l->data);
    l->data2 = (char *)l->data + l->lt->size;
    if (l->lt->post)
        l->lt->post(l->data2);
    l->initialized = 0;
    *out_data = l->data;
    *out_data2 = l->data2;
    return l;
    }
    }
    return 0;
}

void init_letter(Letter *letter, int *arg1, int *arg2)
{
    *arg1 = 0;
    *arg2 = 0;
    letter->initialized = 1;
}

int is_hope_letter_type(Letter *letter, int type)
{
    return letter->type == type;
}

void *get_letter_contents_data(Letter *letter)
{
    return letter->data2;
}

/* Sets a letter's x14 to b if its type has a non-zero first word, otherwise to a. */
static void func_0001BB90(Letter *l, int a, int b, LetterType *lt)
{
    if (lt->x0 != 0) {
        a = b;
    }
    l->x14 = a;
}

void increment_letter_refcount(Letter *letter)
{
    letter->refs++;
}

/* Drops a reference, and frees the letter with the last one. */
int decrement_letter_refcount(Letter **letter)
{
    int freed = 0;

    if (*letter != 0) {
        (*letter)->refs--;
        if ((*letter)->refs == 0) {
            iosFree(*letter);
            freed = 1;
        }
        *letter = 0;
    }
    return freed;
}

int is_letter_reach_time(Letter *letter, float dt)
{
    float elapsed = letter->elapsed;
    int reached = 1;

    if (!(letter->delay <= elapsed)) {
        reached = 0;
        letter->elapsed = elapsed + dt;
    }
    return reached;
}

int is_init_letter_called(Letter *letter)
{
    return letter->initialized;
}

LetterType *get_reference_letter_type(Letter *letter)
{
    return letter->lt;
}

int get_letter_receiver_obj_group(Letter *letter)
{
    return letter->x14;
}

void *get_letter_receiver_data(Letter *letter)
{
    return letter->data;
}
