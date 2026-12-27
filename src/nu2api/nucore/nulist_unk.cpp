// nu2api/nucore/nulist_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nulist.h"

#include <stddef.h>

extern "C" {
    // FUNCTION: LEGOINDY 0x006aafb0
    int NuListCheck(NULISTHDR *list) {
        int count = 0;
        for (NULISTLNK *node = list->head; node != NULL; node = node->next) {
            count++;
        }
        return count;
    }

    // FUNCTION: LEGOINDY 0x006aafd0
    void NuListAppend(NULISTHDR *list, NULISTLNK *node) {
        node->next = NULL;
        node->prev = list->tail;
        if (list->tail != NULL) {
            list->tail->next = node;
        }
        list->tail = node;
        if (list->head == NULL) {
            list->head = node;
        }
    }

    // FUNCTION: LEGOINDY 0x006ab000
    void NuListInsert(NULISTHDR *list, NULISTLNK *node) {
        node->next = list->head;
        node->prev = NULL;
        if (list->head != NULL) {
            list->head->prev = node;
        }
        if (list->tail == NULL) {
            list->tail = node;
        }
        list->head = node;
    }

    // FUNCTION: LEGOINDY 0x006ab030
    void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->next = position;
            node->prev = position->prev;
            if (position->prev != NULL) {
                position->prev->next = node;
            } else {
                list->head = node;
            }
            position->prev = node;
        } else {
            NuListInsert(list, node);
        }
    }

    // FUNCTION: LEGOINDY 0x006ab080
    void NuListInsertAfter(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->prev = position;
            node->next = position->next;
            if (position->next != NULL) {
                position->next->prev = node;
            } else {
                list->tail = node;
            }
            position->next = node;
        } else {
            NuListAppend(list, node);
        }
    }

    // FUNCTION: LEGOINDY 0x006ab0d0
    void NuListRemove(NULISTHDR *list, NULISTLNK *node) {
        if (node->next != NULL) {
            node->next->prev = node->prev;
        } else {
            list->tail = node->prev;
        }
        if (node->prev != NULL) {
            node->prev->next = node->next;
        } else {
            list->head = node->next;
        }
    }
}

// FUNCTION: LEGOINDY 0x006ab100
NULISTLNK *NuListGetHead(NULISTHDR *list) {
    return list->head;
}

// FUNCTION: LEGOINDY 0x006ab110
NULISTLNK *NuListGetTail(NULISTHDR *list) {
    return list->tail;
}

// FUNCTION: LEGOINDY 0x006ab120
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node) {
    if (node) {
        return node->next;
    }
    return list->head;
}

// FUNCTION: LEGOINDY 0x006ab130
extern "C" NULISTLNK *NuListGetPrev(NULISTHDR *list, NULISTLNK *node) {
    if (node) {
        return node->prev;
    }
    return list->tail;
}
