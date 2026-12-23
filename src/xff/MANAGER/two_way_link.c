/* Two-way linked lists. The header is a link itself: its next is the first entry. */
#include "manager/two_way_link.h"

void InitTwoWayLink(TwoWayLink *link, void *data)
{
    link->data = data;
    link->prev = 0;
    link->next = 0;
}

/* Puts an entry behind another one, or in front when that is the header. */
int AddTwoWayLinkNext(TwoWayLink *link, TwoWayLink *entry)
{
    TwoWayLink *next = link->next;

    entry->prev = link;
    entry->next = next;
    next = link->next;
    if (next != 0)
        next->prev = entry;
    link->next = entry;
    return 1;
}

int DeleteTwoWayLink(TwoWayLink *link)
{
    if (link->next != 0)
        link->next->prev = link->prev;
    if (link->prev != 0)
        link->prev->next = link->next;
    link->prev = 0;
    link->next = 0;
    return 1;
}

/* Unlinks every entry, calling function with the data of each. */
int DeleteAllTwoWayLink(TwoWayLink *header, void (*function)(void *))
{
    TwoWayLink *link = header->next;
    TwoWayLink *next;

    while (link != 0) {
        next = link->next;
        link->prev = 0;
        link->next = 0;
        if (function != 0)
            function(link->data);
        link = next;
    }
    header->next = 0;
    return 1;
}

int ScanAllTwoWayLink(TwoWayLink *header, void (*function)(void *, void *), void *arg)
{
    TwoWayLink *link;

    for (link = header->next; link != 0; link = link->next)
        function(link->data, arg);
    return 1;
}

TwoWayLink *GetTwoWayLinkNext(TwoWayLink *link)
{
    return link->next;
}

/* Points the first entry back at its header after the header has moved. */
void RelocateTwoWayLinkHeader(TwoWayLink *header)
{
    TwoWayLink *first = header->next;

    if (first != 0)
        first->prev = header;
}

void *GetTwoWayLinkData(TwoWayLink *link)
{
    return link->data;
}
