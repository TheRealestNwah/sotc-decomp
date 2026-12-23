/* The KERNEL letter post office Source group (create_letter_post .. close_letter_post). */

#include "kernel/letter_post.h"

extern void *g_pLetterMem;
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void decrement_letter_refcount(Letter *);
extern void increment_letter_refcount(int *);

static void func_0001BFE8(char *pa0);

Post *create_letter_post(void)
{
    Post *p = iosMallocAlign(g_pLetterMem, 0x14, 0x10);
    func_0001BFE8((char *)p);
    return p;
}

void check_free_letter_post(Post **arg0)
{
    Post *temp_v0;

    temp_v0 = *arg0;
    if (temp_v0 != 0) {
        discard_all_letter_in_post(temp_v0);
        iosFree(*arg0);
        *arg0 = 0;
    }
}

void discard_all_letter_in_post(Post *p)
{
    Letter *l = p->head;
    Letter *n;
    while (l != 0) {
        n = l->next;
        decrement_letter_refcount(l);
        iosFree(l);
        l = n;
    }
    p->count = 0;
    p->head = 0;
    p->tail = 0;
    p->cur = 0;
    p->next = 0;
}

int get_total_letter_in_post(Post *p)
{
    return p->count;
}

void open_letter_post(Post *p)
{
    p->cur = 0;
    p->next = p->head;
}

void *get_next_letter_in_post(Post *p)
{
    Letter *l = p->next;
    void *data;
    void *r;

    if (l != 0) {
        Letter *n;
        p->cur = l;
        /* Found by the permuter; the do/while fixes the load order. */
        do {
            data = l->data;
            n = l->next;
            r = data;
        } while (0);
        p->next = n;
    } else {
        r = 0;
    }
    return r;
}

void close_letter_post(Post *p)
{
    p->cur = 0;
    p->next = 0;
}

static void func_0001BFE8(char *pa0)
{
    *(int *)(pa0 + 0x0) = 0;
    *(int *)(pa0 + 0x4) = 0;
    *(int *)(pa0 + 0x8) = 0;
    *(int *)(pa0 + 0xC) = 0;
    *(int *)(pa0 + 0x10) = 0;
}

/* The post is {count, head, tail} and each link is {letter, next, prev}.
   Both are accessed as words: the count is reloaded after the link stores,
   which only happens when every store may alias it. */
void push_back_letter_in_post(int *post, int *letter)
{
    int *link = iosMallocAlign(g_pLetterMem, 0xC, 0x10);

    link[0] = (int)letter;
    link[1] = 0;
    increment_letter_refcount(letter);
    if (post[0] == 0) {
        link[2] = 0;
        /* Head before tail keeps the two tail stores from being merged
           into a shared exit. */
        post[1] = (int)link;
        post[2] = (int)link;
    } else {
        link[2] = post[2];
        ((int *)post[2])[1] = (int)link;
        post[2] = (int)link;
    }
    post[0]++;
}

void discard_selecting_letter_in_post(Post *post)
{
    Letter *cur = post->cur;

    if (cur == 0)
        return;
    if (post->count == 1) {
        decrement_letter_refcount(cur);
        iosFree(cur);
        post->count = 0;
        post->head = 0;
        post->tail = 0;
        post->cur = 0;
        post->next = 0;
    } else {
        if (cur == post->head) {
            post->head = cur->next;
            post->head->prev = 0;
        } else if (cur == post->tail) {
            post->tail = cur->prev;
            post->tail->next = 0;
        } else {
            cur->prev->next = cur->next;
            cur->next->prev = cur->prev;
        }
        cur = post->cur;
        decrement_letter_refcount(cur);
        iosFree(cur);
        post->cur = 0;
        post->count--;
    }
}
