/* Accessors for two-way linked lists. */
#include "manager/two_way_link.h"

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
