#ifndef KERNEL_LETTER_POST_H
#define KERNEL_LETTER_POST_H

typedef struct Letter {
    void *data;
    struct Letter *next;
} Letter;

typedef struct {
    int count;
    Letter *head;
    int pad8;
    Letter *cur;
    Letter *next;
} Post;

Post *create_letter_post(void);
void check_free_letter_post(Post **arg0);
void discard_all_letter_in_post(Post *p);
int get_total_letter_in_post(Post *p);
void open_letter_post(Post *p);
void *get_next_letter_in_post(Post *p);
void close_letter_post(Post *p);

#endif /* KERNEL_LETTER_POST_H */
