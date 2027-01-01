// legoapi/gizmessage.cpp: from saga-pc's file of that name.
#include <new>
#include <stdio.h>
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static void VuVecSet_00625ca0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00625ca0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00625ca0(v, x, y, z, w);
}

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

// from lb1 gameapi/unk_006632e0.cpp
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Message";
    addtype.prefix = gizaimessage_prefix;
    addtype.fns.options = 0;
    addtype.fns.get_max_gizmos_fn = GizAIMessage_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizAIMessage_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizAIMessage_GetGizmoName;
    addtype.fns.get_output_fn = GizAIMessage_GetOutput;
    addtype.fns.get_output_name_fn = GizAIMessage_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizAIMessage_GetNumOutputs;
    addtype.fns.activate_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = NULL;
    addtype.fns.clear_progress_fn = NULL;
    addtype.fns.store_progress_fn = NULL;
    addtype.fns.reset_fn = NULL;
    addtype.fns.reserve_buffer_space_fn = NULL;
    addtype.fns.load_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    gizaimessage_gizmotype_id = type_id;
    return &addtype;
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

struct GIZAIMESSAGE_s {
    NULISTLNK links;     // 0x00
    char name[0x20];     // 0x08
    f32 value;           // 0x28
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 field_0x35;
    u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};

struct GIZAIMESSAGESYS_s {
    i32 count;                // 0x00
    GIZAIMESSAGE_s *messages; // 0x04
    NULISTHDR free_list;      // 0x08
    NULISTHDR active_list;    // 0x10
};

// from lb1 gameapi/unk_006632e0.cpp
f32 GetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out) {
    GIZAIMESSAGE_s *msg = (GIZAIMESSAGE_s *)(CheckGizAIMessage((GIZAIMESSAGESYS *)sys, name, (GIZAIMESSAGE *)out));
    if (msg != 0) {
        return msg->value;
    }
    return 0.0f;
}

// from lb1 gameapi/unk_006632e0.cpp
void SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out) {
    GIZAIMESSAGE_s *msg = (GIZAIMESSAGE_s *)(CheckGizAIMessage((GIZAIMESSAGESYS *)sys, name, (GIZAIMESSAGE *)out));
    if (msg != 0) {
        msg->value = value;
    }
}

void Unk_006261f0(void) {
}

void Unk_00626200(void) {
}

void Unk_00626210(void) {
}
