// legoapi/gizmessage.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void ResetGizAIMessageSys(GIZAIMESSAGESYS *sys) {
    i32 i;
    if (sys == NULL) {
        return;
    }
    memset(&sys->free_list, 0, sizeof(sys->free_list));
    memset(&sys->active_list, 0, sizeof(sys->active_list));
    memset(sys->messages, 0, (u32)sys->count * sizeof(GIZAIMESSAGE));
    for (i = 0; i < sys->count; ++i) {
        NuLinkedListAppend(&sys->free_list, &sys->messages[i].links);
    }
}

void ClearGizAIMessageSys(GIZAIMESSAGESYS *sys) {
    NULISTLNK *node;
    if (sys == NULL) {
        return;
    }
    for (node = NuLinkedListGetHead(&sys->active_list); node != NULL; node = NuLinkedListGetNext(&sys->active_list, node)) {
        ((GIZAIMESSAGE *)node)->value = 0.0f;
    }
}

static char gizaimessage_prefix[5] = "msg_";

GIZAIMESSAGE *CheckGizAIMessage(GIZAIMESSAGESYS *sys, const char *name, GIZAIMESSAGE *message) {
    char local[32];
    NULISTLNK *node = NULL;
    if (sys != NULL) {
        if (message != NULL) {
            node = &message->links;
        } else if (name != NULL) {
            if (NuStrIStr((char *)name, gizaimessage_prefix) != NULL) {
                sprintf(local, "%s", name);
            } else {
                if (NuStrLen(name) + NuStrLen(gizaimessage_prefix) + 1 >= (i32)sizeof(local)) {
                    return NULL;
                }
                sprintf(local, "%s%s", gizaimessage_prefix, name);
            }

            for (node = NuLinkedListGetHead(&sys->active_list); node != NULL; node = NuLinkedListGetNext(&sys->active_list, node)) {
                if (NuStrNICmp(local, ((GIZAIMESSAGE *)node)->name, sizeof(local)) == 0) {
                    break;
                }
            }

            if (node == NULL) {
                node = NuLinkedListGetHead(&sys->free_list);
                if (node != NULL) {
                    NuLinkedListRemove(&sys->free_list, node);
                    NuLinkedListAppend(&sys->active_list, node);
                    NuStrNCpy(((GIZAIMESSAGE *)node)->name, local, sizeof(local));
                }
            }
        }
    }
    return (GIZAIMESSAGE *)node;
}

GIZAIMESSAGE *QueryGizAIMessage(GIZAIMESSAGESYS *sys, GIZAIMESSAGE *message) {
    if (message == NULL) {
        return (GIZAIMESSAGE *)NuLinkedListGetHead(&sys->active_list);
    }
    return (GIZAIMESSAGE *)NuLinkedListGetNext(&sys->active_list, &message->links);
}

i32 GizAIMessage_GetMaxGizmos(void *unused0) {
    return 0x40;
}

GIZAIMESSAGESYS *gizaimessagesys = 0;
i32 gizaimessage_gizmotype_id = -1;

void GizAIMessage_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
    GIZAIMESSAGE *message;
    if (gizaimessagesys == NULL) {
        return;
    }
    message = (GIZAIMESSAGE *)NuLinkedListGetHead(&gizaimessagesys->active_list);
    while (message != NULL) {
        if (message->flags & 1) {
            AddGizmo(giz, gizaimessage_gizmotype_id, NULL, message);
            message->flags |= 2;
        }
        message = (GIZAIMESSAGE *)NuLinkedListGetNext(&gizaimessagesys->active_list, &message->links);
    }
}

char *GizAIMessage_GetName(GIZAIMESSAGE *message) {
    return message != NULL ? message->name : NULL;
}

char *GizAIMessage_GetGizmoName(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return GizAIMessage_GetName((GIZAIMESSAGE *)gizmo->object);
}

i32 GizAIMessage_GetOutput(GIZMO *gizmo, i32 output_index, i32 unused2) {
    struct gizaimessage_s *message;
    if ((gizmo == NULL) || (gizmo->object == NULL) || ((u32)output_index > 7)) {
        return 0;
    }

    message = (GIZAIMESSAGE *)gizmo->object;
    return message->value == (f32)message->output_values[output_index];
}

char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index) {
    struct gizaimessage_s *message;
    static char returnstr[4] = {0};

    if ((gizmo == NULL) || (gizmo->object == NULL) || ((u32)output_index > 7)) {
        return NULL;
    }

    message = (GIZAIMESSAGE *)gizmo->object;
    sprintf(returnstr, "%d", message->output_values[output_index]);
    return returnstr;
}

i32 GizAIMessage_GetNumOutputs(GIZMO *gizmo) {
    if ((gizmo == NULL) || (gizmo->object == NULL)) {
        return 0;
    }
    return gizmo->message->output_count;
}

GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end, i32 count) {
    GIZAIMESSAGESYS *sys = (GIZAIMESSAGESYS *)AISysBufferAlloc(buffer, buffer_end, sizeof(GIZAIMESSAGESYS));
    if (sys != NULL) {
        memset(sys, 0, sizeof(GIZAIMESSAGESYS));
        sys->messages = (GIZAIMESSAGE *)AISysBufferAlloc(buffer, buffer_end, (u32)count * sizeof(GIZAIMESSAGE));
        if (sys->messages != NULL) {
            sys->count = count;
            ResetGizAIMessageSys(sys);
        }
    }
    return sys;
}

void Unk_006261f0(void) {
}

void Unk_00626200(void) {
}

void Unk_00626210(void) {
}
