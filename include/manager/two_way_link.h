#ifndef MANAGER_TWO_WAY_LINK_H
#define MANAGER_TWO_WAY_LINK_H

typedef struct TwoWayLink {
    struct TwoWayLink *prev;
    struct TwoWayLink *next;
    void *data;
} TwoWayLink;

TwoWayLink *GetTwoWayLinkNext(TwoWayLink *link);
void RelocateTwoWayLinkHeader(TwoWayLink *header);
void *GetTwoWayLinkData(TwoWayLink *link);

#endif /* MANAGER_TWO_WAY_LINK_H */
