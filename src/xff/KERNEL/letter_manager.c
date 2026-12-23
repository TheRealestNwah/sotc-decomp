/* The KERNEL letter manager Source group (doit_letter_manager .. send_letter). */

#include "kernel/letter_manager.h"
#ifdef TARGET_PC
#include "port.h"
#endif

extern int B_000C2750;
extern void *g_pLetterMem;
extern unsigned char rootPtn[];
extern int create_letter_post();
extern void init_letter_type_store();
extern void decrement_letter_refcount(int *);
extern void push_back_letter_in_post(int, int);
extern void open_letter_post(int);
extern void *get_next_letter_in_post(int);
extern int get_reference_letter_type(void *);
extern int get_letter_receiver_obj_group(void *);
extern unsigned char *isysGetLetterObj(unsigned char *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void discard_all_letter_in_post(int);
extern void close_letter_post(int);
extern void *get_letter_receiver_data(void *);

static int func_0001BE30(unsigned char *, void *, int *);

void doit_letter_manager(void)
{
    void *letter;
    int *type;
    void **link;
    unsigned char *object;
    unsigned char *receiver;
    int result;

    open_letter_post(B_000C2750);
    while ((letter = get_next_letter_in_post(B_000C2750)) != 0) {
        type = (int *)get_reference_letter_type(letter);
        if (*type == 0) {
            receiver = isysGetLetterObj((unsigned char *)get_letter_receiver_obj_group(letter));
            if (receiver != 0) {
                func_0001BE30(receiver, letter, type);
            } else {
#ifdef TARGET_PC
                PORT_UNIMPLEMENTED(); /* an Original break */
#else
                __asm__("break 0");
#endif
            }
        } else {
            object = 0;
            for (link = isysGroupForFirst((void *)get_letter_receiver_obj_group(letter), 0);
                 link != 0; link = isysGroupForNext(link, 0)) {
                object = *link;
                receiver = isysGetLetterObj(object);
                if (receiver != 0) {
                    result = func_0001BE30(receiver, letter, type);
                    if (result == 1 && *type == result) {
                        break;
                    }
                    continue;
                }
#ifdef TARGET_PC
                PORT_UNIMPLEMENTED(); /* an Original break */
#else
                __asm__("break 0");
#endif
            }
            if (object != 0) {
                isysGroupForExit(object, 0);
            }
        }
    }
    discard_all_letter_in_post(B_000C2750);
    close_letter_post(B_000C2750);
}

void init_letter_manager(void)
{
    init_letter_type_store();
    g_pLetterMem = rootPtn;
    B_000C2750 = create_letter_post();
}

void send_letter(int *arg0)
{
    push_back_letter_in_post(B_000C2750, *arg0);
    decrement_letter_refcount(arg0);
    *arg0 = 0;
}

/* Delivers a letter to one receiver, unless its filter refuses it. */
static int func_0001BE30(unsigned char *obj, void *letter, int *type)
{
    Postman *p = (Postman *)obj;
    Receiver *r = (Receiver *)type;

    if (r->filter) {
        if (r->filter(p, get_letter_receiver_data(letter)) != 1)
            return 0;
    }
    push_back_letter_in_post(p->post, (int)letter);
    return 1;
}
