// gameapi/grabber_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include <stddef.h>

#define GRV_PAD(slot, name)                                                                                                                \
    gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);                                                                \
    if (gizmo != NULL) {                                                                                                                   \
        grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                                                                                     \
        if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {                                                                    \
            grabber->slot = NULL;                                                                                                          \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        grabber->slot = NULL;                                                                                                              \
    }

// FUNCTION: LEGOINDY 0x005e3260
void Unk_005e3260(char *unused) {
}
