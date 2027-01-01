// gameapi/gizflow_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <string.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameanim_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);
struct GIZMOSYS_s;

extern "C" i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys;
};

struct FLOWBOX_s {
    u8 pad0[3];
    u8 type;       // 0x3
    u8 runtime_id; // 0x4
    u8 pad5[0xa - 0x5];

    union {
        u16 state_flags; // 0xa

        struct {
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
            u16 unk0b : 1;             // 0x0a:11
            u16 output_only : 1;       // 0x0a:12
            u16 story_mode : 1;        // 0x0a:13
            u16 freeplay : 1;          // 0x0a:14
        };
    };

    union {
        void *data;                      // 0xc
        u8 *condition_data;              // 0xc
        struct FLOWBOXACTION_s *actions; // 0xc
    };
};

struct FLOWCONDITIONTYPE {
    i32 type;
    char *name;
    void (*load)(NUFPAR *parser);
};

static i8 load_t_randomTime;
static i32 load_r_noutputs;
static char load_gizmoname[32];
static i16 load_g_flags;
static i32 load_r_outputChance[8];
static char load_name[32];
static i32 load_numgizmos;
static i32 load_conditiontype;
static f32 load_t_time;
static i32 load_gizmotype;
static GIZFLOW_s *load_gizflow;
static FLOWBOX_s *load_flowbox;
extern FLOWCONDITIONTYPE ConditionTypes[];

struct FLOWREMAP {
    i16 parents[16];       // 0x00
    i16 children[32];      // 0x20
    u8 parent_outputs[16]; // 0x60
};

static FLOWREMAP *remap;
static i32 numRemaps;
static i32 load_nparents;
static i32 load_nchildren;

#define LOG_INFO_IF(...)

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef void (*GIZACTIONFN)(struct GIZFLOW *, struct FLOWBOX *, char **, i32);

// TCS layout, from saga-pc legoapi/gizmo/base/gizmo.h
typedef struct GIZACTIONDEF { // size 0x8
    const char *name;         // 0x0
    GIZACTIONFN action_fn;    // 0x4
} GIZACTIONDEF;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXACTION {       // size 0x10
    struct FLOWBOXACTION *next;      // 0x0
    char **parameters;               // 0x4
    i32 parameter_count;             // 0x8
    struct GIZACTIONDEF *definition; // 0xc
} FLOWBOXACTION;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
struct FLOWBOX {          // size 0x20
    u8 parent_count;      // 0x00
    u8 loop_parent_count; // 0x01
    u8 child_count;       // 0x02
    u8 type;              // 0x03

    union { // size 0x4
        i32 runtime_id;

        struct {                            // size 0x4
            u8 ai_trigger_group;            // 0x04
            u8 unknown_05_trigger_group[3]; // 0x05
        };
    }; // 0x04

    u8 last_process_frame; // 0x08
    u8 loop_checksum;      // 0x09

    union { // size 0x2
        u16 state_flags;

        struct {                       // size 0x2
            u16 enabled : 1;           // 0x0a:0
            u16 finished : 1;          // 0x0a:1
            u16 start_invisible : 1;   // 0x0a:2
            u16 end_invisible : 1;     // 0x0a:3
            u16 end_deactivated : 1;   // 0x0a:4
            u16 latched : 1;           // 0x0a:5
            u16 reverse : 1;           // 0x0a:6
            u16 reverse_invisible : 1; // 0x0a:7
            u16 triggered : 1;         // 0x0a:8
            u16 monitor_inputs : 1;    // 0x0a:9
            u16 output_state : 1;      // 0x0a:10
        };
    }; // 0x0a

    void *data;         // 0x0c
    FLOWBOX **parents;  // 0x10
    FLOWBOX **children; // 0x14
    u8 *output_indices; // 0x18
    char *name;         // 0x1c
};

// TCS layout, from saga-pc legoapi/gizmo/base/gizactions.h
typedef struct GIZFLOW {       // size 0x10
    void *gizmo_sys;           // 0x0
    i32 flowbox_count;         // 0x4
    struct FLOWBOX *flowboxes; // 0x8
    u8 frame;                  // 0xc
    u8 pointers_need_reset;    // 0xd
} GIZFLOW;

struct FLOWBOXGIZMO {
    void *gizmo;
    char *name;
};

struct FLOWBOXGIZMODATA {
    i32 gizmo_count;
    i32 capacity;
    FLOWBOXGIZMO **gizmos;
};

extern "C" void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
extern "C" i32 FreePlay;

typedef struct FLOWBOX_CALLBACKS {
    void (*reset)(struct GIZFLOW *, FLOWBOX *);
    i32 (*process)(struct GIZFLOW *, FLOWBOX *, u8);
    i32 (*check_output)(struct GIZFLOW *, FLOWBOX *, u8);
} FLOWBOX_CALLBACKS;

extern const FLOWBOX_CALLBACKS flowbox_callbacks[3];
extern GIZMOTYPES *gizmotypes;

void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 b);

// from saga-pc legoapi/gizflow.cpp
extern "C" void DynamicAddGizmoToFlow(GIZFLOW *system, GIZMO_s *gizmo) {
    FLOWBOX *box;
    i32 i;
    if (system == NULL || gizmo == NULL || gizmotypes == NULL || gizmo->type_id >= gizmotypes->count ||
        gizmotypes->types[gizmo->type_id].fns.get_gizmo_name_fn == NULL) {
        return;
    }
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)box->data;
        i32 j;
        if (data == NULL) {
            continue;
        }
        for (j = 0; j < data->gizmo_count; ++j) {
            if (data->gizmos[j]->gizmo != NULL) {
                continue;
            }
            if (NuStrICmp(data->gizmos[j]->name, gizmotypes->types[gizmo->type_id].fns.get_gizmo_name_fn(gizmo)) != 0) {
                continue;
            }
            data->gizmos[j]->gizmo = gizmo;
            if (!box->enabled) {
                if (flowbox_callbacks[box->type].reset != NULL) {
                    flowbox_callbacks[box->type].reset(system, box);
                }
                if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 && box->type == 0) {
                    GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
                }
            }
        }
    }
}

// from saga-pc legoapi/gizflow.cpp
void ResetGizmoFlowBox(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXGIZMODATA *data;
    i32 i;

    data = (FLOWBOXGIZMODATA *)box->data;
    if ((box->state_flags & 0x1000) != 0) {
        return;
    }
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivate((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 0, 1);
    }
}

extern "C" i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, struct GIZMO_s *gizmo, i32 a, i32 b);

// from saga-pc legoapi/gizflow.cpp
i32 CheckOutputGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
    FLOWBOXGIZMODATA *data;
    i32 result = 1;
    i32 i;

    data = (FLOWBOXGIZMODATA *)box->data;
    if (((box->state_flags & 0x4000) == 0 && FreePlay == 0) || ((box->state_flags & 0x2000) == 0 && FreePlay != 0)) {
        return 1;
    }
    for (i = 0; i < data->gizmo_count; ++i) {
        if (!GizmoGetOutput((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, output, (box->state_flags >> 12) & 1)) {
            result = 0;
        }
    }
    return result;
}

extern u8 g_unklb1x00967060;

static u8 gizflow_loop_checksum = 0;

extern "C" u8 GizFlow_NextLoopChecksum(void) {
    return ++gizflow_loop_checksum;
}

i32 LoopCountLoopingInputsEx(FLOWBOX *root, FLOWBOX *box, i32 count, u8 checksum) {
    if (box == root) {
        box->loop_checksum--;
        return count + 1;
    }
    for (i32 i = 0; i < box->child_count; i++) {
        FLOWBOX *child = box->children[i];
        if (child->loop_checksum != checksum) {
            child->loop_checksum = checksum;
            count = LoopCountLoopingInputsEx(root, box->children[i], count, checksum);
        }
    }
    return count;
}

// from lb1 gameapi/gizflow_unk.cpp
static i32 LoopCountLoopingInputs(FLOWBOX *loop, u8 checksum) {
    i32 count = 0;
    i32 i;
    for (i = 0; i < loop->child_count; ++i) {
        count = LoopCountLoopingInputsEx(loop, loop->children[i], count, checksum);
    }
    return count;
}

i32 Unk_InlineUser_006264d0(FLOWBOX *loop, u8 checksum) {
    return LoopCountLoopingInputs(loop, checksum);
}

void ResetForLoopEx(GIZFLOW *flow, FLOWBOX *root, FLOWBOX *box, i32 checksum) {
    FLOWBOXGIZMODATA *data;
    i32 i;

    if (box == root || box->loop_checksum == checksum) {
        return;
    }
    box->loop_checksum = checksum;
    if (box->type == 0 && (box->state_flags & 0x1000) == 0 && box->data != NULL) {
        data = (FLOWBOXGIZMODATA *)box->data;
        for (i = 0; i < data->gizmo_count; ++i) {
            GizmoActivate((GIZMOSYS_s *)flow->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 0, 1);
        }
    }
    for (i = 0; i < box->child_count; ++i) {
        ResetForLoopEx(flow, root, box->children[i], checksum);
    }
}

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
typedef struct FLOWBOXCONDITION { // size 0x2
    u8 operation;                 // 0x0
    u8 threshold;                 // 0x1
} FLOWBOXCONDITION;

i32 ProcessConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 frame) {
    FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)box->data;
    i32 i;
    FLOWBOX **parents;
    u8 *outputs;
    i32 satisfied = 1;

    if (condition != NULL) {
        i32 count = 0;
        i32 required = 0;
        switch (condition->operation) {
            case 0:
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            satisfied = 0;
                            break;
                        }
                    }
                }
                break;
            case 1:
                required = 1;
                // fall through
            case 3:
            case 5:
                if (required == 0) {
                    required = condition->threshold;
                }
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            ++count;
                        }
                    }
                    if (condition->operation == 5) {
                        if (count != required) {
                            satisfied = 0;
                        }
                    } else if (count < required) {
                        satisfied = 0;
                    }
                } else if (required != 0) {
                    satisfied = 0;
                }
                break;
            case 2:
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            satisfied = 0;
                            break;
                        }
                    }
                }
                break;
            case 4:
                if (box->output_state) {
                    required = box->parent_count - box->loop_parent_count;
                } else {
                    required = box->parent_count;
                }
                if (required == 0 && !box->output_state) {
                    required = box->parent_count;
                }
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            ++count;
                        }
                    }
                    if (count < required) {
                        satisfied = 0;
                    }
                }
                break;
        }
    } else if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                satisfied = 0;
                break;
            }
        }
    }
    if (satisfied != 0) {
        return 1;
    }
    return 0;
}

i32 CheckOutputConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 output) {
    i32 result = 0;
    if (box->monitor_inputs) {
        u16 old = box->output_state;
        box->output_state = 1;
        result = flowbox_callbacks[box->type].process(flow, box, 0) != 0;
        box->output_state = old;
    } else if (box->finished) {
        result = 1;
    }
    if (output == 0) {
        return result;
    }
    if (output == 1) {
        return !result;
    }
    return 0;
}

#define FLOWBOX_REVERSE 0x40
#define FLOWBOX_REVERSE_INVISIBLE 0x80
#define FLOWBOX_ENABLED 1
#define FLOWBOX_END_INVISIBLE 8
#define FLOWBOX_END_DEACTIVATED 0x10

extern "C" void CheckIfParentsFinished(GIZFLOW *system, FLOWBOX *box) {
    i32 i;
    for (i = 0; i < box->parent_count; ++i) {
        FLOWBOX *parent = box->parents[i];
        u32 flags = parent->state_flags;
        i32 child_index;
        i32 finished;
        if ((flags & 0x20) == 0) {
            continue;
        }
        finished = 1;
        for (child_index = 0; child_index < parent->child_count; ++child_index) {
            u32 child_flags;
            if (!finished) {
                break;
            }
            child_flags = parent->children[child_index]->state_flags;
            if ((child_flags & (FLOWBOX_REVERSE | FLOWBOX_REVERSE_INVISIBLE)) == 0) {
                if ((child_flags & FLOWBOX_ENABLED) != 0 && parent->children[child_index] != box) {
                    finished = 0;
                }
            } else if ((child_flags & 2) == 0 || (child_flags & 0x100) != 0) {
                finished = 0;
            }
        }
        if (!finished) {
            continue;
        }
        if ((flags & FLOWBOX_END_INVISIBLE) != 0) {
            FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
            i32 j;
            for (j = 0; j < data->gizmo_count; ++j) {
                GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
            }
        } else if ((flags & FLOWBOX_END_DEACTIVATED) != 0) {
            FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
            i32 j;
            for (j = 0; j < data->gizmo_count; ++j) {
                GizmoActivate((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[j]->gizmo, 0, 1);
            }
        }
        flags = parent->state_flags;
        if ((flags & FLOWBOX_REVERSE) != 0) {
            parent->state_flags = flags & 0xfeff;
            CheckIfParentsFinished(system, parent);
        }
        parent->state_flags &= 0xffdf;
    }
}

void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 reverse, i32 visibility, i32 c);

// from saga-pc legoapi/gizflow.cpp
static void FlowBoxActivationFeedback(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXGIZMODATA *data;
    i32 i;
    if (box->parent_count != 0) {
        for (i = 0; i < box->parent_count; ++i) {
            FLOWBOX *parent = box->parents[i];
            if (!flowbox_callbacks[parent->type].check_output(system, parent, box->output_indices[i])) {
                goto parent_failed;
            }
        }
    }
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivateReverse((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 0, box->reverse_invisible, 1);
    }
    return;

parent_failed:
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivateReverse((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 1, box->reverse_invisible, 1);
    }
}

// from saga-pc legoapi/gizflow.cpp
void PerformActionFlowBox(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXACTION *action;
    if (box == NULL || box->type != 2) {
        return;
    }
    for (action = (FLOWBOXACTION *)box->data; action != NULL; action = action->next) {
        if (action->definition != NULL && action->definition->action_fn != NULL) {
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action before: definition=%p function=%p", action->definition,
                        (void *)action->definition->action_fn);
            action->definition->action_fn(system, box, action->parameters, action->parameter_count);
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action after: system=%p box=%p", system, box);
        }
    }
}

// from saga-pc legoapi/gizflow.cpp
i32 CheckOutputActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
    return box->finished;
}

// Checksum of the current loop-input walk; 0 is skipped on wrap.
extern u8 g_unklb1x00967060;

static __forceinline void MarkParentsReversed(FLOWBOX *box) {
    i32 i;
    box->state_flags |= 0x120;
    for (i = 0; i < box->parent_count; ++i) {
        if (box->parents[i]->type == 1) {
            box->parents[i]->state_flags |= 0x200;
        }
        if (box->parents[i]->type == 0 && box->parents[i]->reverse) {
            box->parents[i]->state_flags |= 0x100;
            box->parents[i]->state_flags |= 0x20;
        }
    }
}

// from saga-pc legoapi/gizflow.cpp
void ProcessFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
    FLOWBOXGIZMODATA *data;
    i32 i;

    if (box->triggered) {
        FlowBoxActivationFeedback(system, box);
    }
    if (!box->enabled || !flowbox_callbacks[box->type].process(system, box, frame)) {
        return;
    }
    u16 state_flags = box->state_flags;
    if ((state_flags & 0x400) != 0 && (state_flags & 0x800) != 0) {
        box->state_flags = state_flags & (u16)~0x400;
    }
    box->state_flags = (u16)((box->state_flags & (u16)~1) | 0x802);

    if (box->type == 0) {
        if (box->end_invisible || box->end_deactivated) {
            if (box->child_count == 0) {
                data = (FLOWBOXGIZMODATA *)box->data;
                if (box->end_invisible) {
                    for (i = 0; i < data->gizmo_count; ++i) {
                        GizmoSetVisibility(system->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
                    }
                } else if (box->end_deactivated) {
                    for (i = 0; i < data->gizmo_count; ++i) {
                        GizmoActivate((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 0, 1);
                    }
                }
                box->state_flags &= (u16)~0x20;
            } else {
                box->state_flags |= 0x20;
            }
        }
        if ((box->state_flags & 0xc0) != 0) {
            MarkParentsReversed(box);
        }
    }
    if (box->type != 0) {
        CheckIfParentsFinished(system, box);
    }
    if (box->type == 1) {
        FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)box->data;
        if (condition != NULL && condition->operation == 4) {
            for (i = 0; i < box->child_count; ++i) {
                ResetForLoopEx(system, box, box->children[i], GizFlow_NextLoopChecksum());
            }
        }
    }
    for (i = 0; i < box->child_count; ++i) {
        box->children[i]->state_flags |= 1;
    }
    for (i = 0; i < box->child_count; ++i) {
        if (box->children[i]->last_process_frame != frame || box->type == 1) {
            box->children[i]->last_process_frame = frame;
            ProcessFlowBox(system, box->children[i], frame);
        }
    }
}

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParInterpretWord(NUFPAR *parser);

extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands);

extern "C" void NuFParPopCom(NUFPAR *parser);
extern u8 cfgtab_collapse[];

// from saga-pc legoapi/gizflow.cpp
void GizFlowConfigCollapse(NUFPAR *parser) {
    load_nparents = 0;
    load_nchildren = 0;
    NuFParPushCom(parser, cfgtab_collapse);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    remap[numRemaps].parents[load_nparents] = -1 - numRemaps;
    remap[numRemaps].children[load_nchildren] = -1 - numRemaps;
    ++numRemaps;
}

void xParent_Col(NUFPAR *parser) {
    if (load_nparents < 16) {
        remap[numRemaps].parents[load_nparents] = NuFParGetInt(parser);
        remap[numRemaps].parent_outputs[load_nparents++] = NuFParGetInt(parser);
    }
}

void xChild_Col(NUFPAR *parser) {
    if (load_nchildren < 32) {
        remap[numRemaps].children[load_nchildren++] = NuFParGetInt(parser);
    }
}

static i32 load_parents[16];
static u8 load_parent_output_ix[16];
static i32 load_children[32];

static void remapParent(i32 id) {
    i32 slot = -1 - id;
    for (i32 i = 0; load_nparents < 16; ++i) {
        i16 parent = remap[slot].parents[i];
        if (parent == id) {
            break;
        }
        if (parent < 0) {
            remapParent(parent);
        } else {
            load_parents[load_nparents] = parent;
            load_parent_output_ix[load_nparents] = remap[slot].parent_outputs[i];
            ++load_nparents;
        }
    }
}

static void remapChildren(i32 id) {
    i32 slot = -1 - id;
    for (i32 i = 0; load_nchildren < 32; ++i) {
        i16 child = remap[slot].children[i];
        if (child == id) {
            break;
        }
        if (child < 0) {
            remapChildren(child);
        } else {
            load_children[load_nchildren++] = child;
        }
    }
}

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *end, i32 size);
static VARIPTR *load_buff;
static VARIPTR *load_endbuff;
static i32 load_nflowboxes = 0;
extern u8 cfgtab_flowbox[];

void xFlowBoxCount(nufpar_s *parser) {
    ++load_nflowboxes;
}

// from saga-pc legoapi/gizflow.cpp
void GizFlowConfigFlowBox(NUFPAR *parser) {
    i32 i;

    load_nparents = 0;
    load_nchildren = 0;
    load_numgizmos = 1;
    NuFParPushCom(parser, cfgtab_flowbox);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    if (load_gizflow != NULL && load_flowbox != NULL) {
        if (load_nparents != 0) {
            ((FLOWBOX *)load_flowbox)->parent_count = load_nparents;
            ((FLOWBOX *)load_flowbox)->parents = (FLOWBOX **)GizmoBufferAlloc(load_buff, load_endbuff, load_nparents * sizeof(FLOWBOX *));
            ((FLOWBOX *)load_flowbox)->output_indices = (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, load_nparents);
            for (i = 0; i < ((FLOWBOX *)load_flowbox)->parent_count; ++i) {
                ((FLOWBOX *)load_flowbox)->parents[i] = &((GIZFLOW *)load_gizflow)->flowboxes[load_parents[i]];
                ((FLOWBOX *)load_flowbox)->output_indices[i] = load_parent_output_ix[i];
            }
        }
        if (load_nchildren != 0) {
            ((FLOWBOX *)load_flowbox)->child_count = load_nchildren;
            ((FLOWBOX *)load_flowbox)->children = (FLOWBOX **)GizmoBufferAlloc(load_buff, load_endbuff, load_nchildren * sizeof(FLOWBOX *));
            for (i = 0; i < ((FLOWBOX *)load_flowbox)->child_count; ++i) {
                ((FLOWBOX *)load_flowbox)->children[i] = &((GIZFLOW *)load_gizflow)->flowboxes[load_children[i]];
            }
        }
        ((FLOWBOX *)load_flowbox)->name = (char *)GizmoBufferAlloc(load_buff, load_endbuff, strlen(load_name) + 1);
        NuStrCpy(((FLOWBOX *)load_flowbox)->name, load_name);
    }
    --load_nflowboxes;
    load_flowbox = (FLOWBOX_s *)((FLOWBOX *)load_flowbox + 1);
}

void xParent(NUFPAR *parser) {
    if (load_nparents < 16) {
        i32 parent = NuFParGetInt(parser);
        if (parent < 0) {
            NuFParGetInt(parser);
            remapParent(parent);
        } else {
            load_parents[load_nparents] = parent;
            load_parent_output_ix[load_nparents] = NuFParGetInt(parser);
            ++load_nparents;
        }
    }
}

void xChild(NUFPAR *parser) {
    if (load_nchildren < 32) {
        i32 child = NuFParGetInt(parser);
        if (child < 0) {
            remapChildren(child);
        } else {
            load_children[load_nchildren++] = child;
        }
    }
}

typedef struct GIZMO_s GIZMO;

GIZMO *createGizTimer(void *unused, f32 time, i32 random_time, char *name);

extern "C" GIZMO *createGizRandom(void *unused, i32 output_count, i32 *output_weights, char *name);

GIZMO_s *createGizSpecial(void *unused, char *name);

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

void Unk_00626210(void);

int NuStrNCat(char *dst, const char *src, int n);
extern "C" i32 gizspecial_gizmotype_id;
extern "C" i32 gizrandom_gizmotype_id;
extern i32 giztimer_gizmotype_id;
extern u8 cfgtab_Gizmo[];

// from saga-pc legoapi/gizflow.cpp
void xGizmo(NUFPAR *parser) {
    FLOWBOXGIZMODATA *data;
    i32 name_size;

    if (load_flowbox == NULL) {
        return;
    }
    data = (FLOWBOXGIZMODATA *)load_flowbox->data;
    load_flowbox->type = 0;
    load_gizmotype = -1;
    load_g_flags = 0;
    load_t_randomTime = 0;
    if (data == NULL) {
        load_flowbox->data = GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXGIZMODATA));
        data = (FLOWBOXGIZMODATA *)load_flowbox->data;
        data->capacity = load_numgizmos;
        data->gizmos = (FLOWBOXGIZMO **)GizmoBufferAlloc(load_buff, load_endbuff, load_numgizmos * sizeof(FLOWBOXGIZMO *));
        data->gizmo_count = 0;
    }
    NuStrCpy(load_gizmoname, "");
    NuFParPushCom(parser, cfgtab_Gizmo);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    if (load_gizmotype < 0 || NuStrLen(load_gizmoname) == 0) {
        return;
    }
    name_size = NuStrLen(load_gizmoname);
    name_size += NuStrLen(gizmotypes->types[load_gizmotype].prefix);
    data->gizmos[data->gizmo_count] = (FLOWBOXGIZMO *)GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXGIZMO));
    data->gizmos[data->gizmo_count]->name = (char *)GizmoBufferAlloc(load_buff, load_endbuff, name_size + 1);
    NuStrCpy(data->gizmos[data->gizmo_count]->name, load_gizmoname);
    if (load_gizmotype == giztimer_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizTimer(NULL, load_t_time, load_t_randomTime, load_gizmoname);
    } else if (load_gizmotype == gizrandom_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizRandom(NULL, load_r_noutputs, load_r_outputChance, load_gizmoname);
    } else if (load_gizmotype == gizspecial_gizmotype_id) {
        data->gizmos[data->gizmo_count]->gizmo = createGizSpecial(NULL, load_gizmoname);
        if (data->gizmos[data->gizmo_count]->gizmo != NULL) {
            NuStrCpy(data->gizmos[data->gizmo_count]->name, gizmotypes->types[load_gizmotype].prefix);
            NuStrNCat(data->gizmos[data->gizmo_count]->name, load_gizmoname, 32 - NuStrLen(gizmotypes->types[load_gizmotype].prefix));
        }
    } else {
        data->gizmos[data->gizmo_count]->gizmo = GizmoFindByName(load_gizflow->gizmo_sys, load_gizmotype, load_gizmoname);
        if (data->gizmos[data->gizmo_count]->gizmo == NULL) {
            // empty in the exe: a stripped "missing gizmo" report
            ((void (*)(char *, i32))Unk_00626210)(load_gizmoname, load_gizmotype);
        }
    }
    ++data->gizmo_count;
    load_flowbox->start_invisible = (load_g_flags & 1) != 0;
    load_flowbox->end_invisible = (load_g_flags & 2) != 0;
    load_flowbox->end_deactivated = (load_g_flags & 8) != 0;
    load_flowbox->reverse = (load_g_flags & 4) != 0;
    load_flowbox->reverse_invisible = (load_g_flags & 0x80) != 0;
    load_flowbox->output_only = (load_g_flags & 0x10) != 0;
    load_flowbox->story_mode = (load_g_flags & 0x40) == 0;
    load_flowbox->freeplay = (load_g_flags & 0x20) == 0;
}

void xGizmoType(NUFPAR *parser) {
    NuFParGetWord(parser);
    if (parser->word_buf != 0) {
        load_gizmotype = GizmoGetTypeIDByName(load_gizflow->gizmo_sys, parser->word_buf);
    }
}

void xGizmoName(NUFPAR *parser) {
    NuFParGetWord(parser);
    if (parser->word_buf != 0) {
        NuStrNCpy(load_gizmoname, parser->word_buf, 32);
    }
}

void xStartInvis(NUFPAR *parser) {
    load_g_flags |= 1;
}

void xEndDeact(NUFPAR *parser) {
    load_g_flags |= 8;
}

void xEndInvis(NUFPAR *parser) {
    load_g_flags |= 2;
}

void xReverse(NUFPAR *parser) {
    load_g_flags |= 4;
}

void xReverseInvis(NUFPAR *parser) {
    load_g_flags |= 0x80;
}

void xNotFreeplay(NUFPAR *parser) {
    load_g_flags |= 0x40;
}

void xNotStoryMode(NUFPAR *parser) {
    load_g_flags |= 0x20;
}

void xOutputOnly(NUFPAR *parser) {
    load_g_flags = 0x10;
}

void xGizTimer(NUFPAR *parser) {
    load_t_time = NuFParGetFloat(parser);
}

void xGizRandomTime(NUFPAR *parser) {
    load_t_randomTime = 1;
}

void xRand_NumOutputs(NUFPAR *parser) {
    load_r_noutputs = NuFParGetInt(parser);
}

void xRand_OutputChance(NUFPAR *parser) {
    i32 index = NuFParGetInt(parser);
    load_r_outputChance[index] = NuFParGetInt(parser);
}

void xName(NUFPAR *parser) {
    NuFParGetWord(parser);
    if (parser->word_buf != 0) {
        NuStrNCpy(load_name, parser->word_buf, 32);
    }
}

void xNumGizmos(NUFPAR *parser) {
    load_numgizmos = NuFParGetInt(parser);
}

void xAIAssistID(NUFPAR *parser) {
    load_flowbox->runtime_id = NuFParGetInt(parser);
}

static i8 load_conditionParam;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
void GizFlowConfigSumBox(NUFPAR *parser) {
    load_conditionParam = (i8)NuFParGetInt(parser);
}

extern u8 cfgtab_Condition[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/gizflow.cpp
extern "C" void GizFlow_LoadCondition(void) {
    FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
    if (condition != NULL) {
        condition->operation = load_conditiontype;
        condition->threshold = load_conditionParam;
    }
}

void xCondition(NUFPAR *parser) {
    if (load_flowbox == 0) {
        return;
    }
    load_flowbox->type = 1;
    load_conditiontype = -1;
    load_conditionParam = -1;
    NuStrCpy(load_gizmoname, "");
    NuFParPushCom(parser, cfgtab_Condition);
    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
    if (load_conditiontype >= 0) {
        u8 *condition = (u8 *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
        if (condition != 0) {
            condition[0] = load_conditiontype;
            condition[1] = load_conditionParam;
        }
        load_flowbox->condition_data = condition;
    }
}

void xConditionType(NUFPAR *parser) {
    i32 index = 0;
    NuFParGetWord(parser);
    for (FLOWCONDITIONTYPE *type = ConditionTypes; type->type != -1; type++, index++) {
        if (load_conditiontype != -1) {
            break;
        }
        if (NuStrICmp(type->name, parser->word_buf) == 0) {
            void (*load)(NUFPAR *) = type->load;
            load_conditiontype = index;
            if (load != 0) {
                load(parser);
            }
        }
    }
}

void xMonitorInputs(NUFPAR *parser) {
    load_flowbox->state_flags |= 0x200;
}
struct FLOWBOXACTION_s;

struct GIZACTIONDEFN_s {
    char *name; // 0x0
    u8 pad4[4];
    void (*load)(GIZFLOW_s *gizflow, FLOWBOX_s *flowbox, char **parameters,
                 i32 parameter_count); // 0x8
};

struct FLOWBOXACTION_s {
    FLOWBOXACTION_s *next;       // 0x0
    char **parameters;           // 0x4
    i32 parameter_count;         // 0x8
    GIZACTIONDEFN_s *definition; // 0xc
};

extern "C" {
    GIZACTIONDEFN_s *gizactiondefs;
}

static GIZACTIONDEFN_s *GizFlowFindActionDef(char *name) {
    GIZACTIONDEFN_s *definition = gizactiondefs;
    if (definition == NULL) {
        return NULL;
    }
    while (definition->name != NULL) {
        if (NuStrICmp(name, definition->name) == 0) {
            return definition;
        }
        ++definition;
    }
    return NULL;
}

// A copy of text in the level buffer, NULL for an empty string.
static char *GizFlowCopyString(char *text, VARIPTR *buffer, VARIPTR *end) {
    char *copy = NULL;
    if (text != NULL) {
        i32 length = NuStrLen(text);
        if (length != 0) {
            copy = (char *)GizmoBufferAlloc(buffer, end, length + 1);
            NuStrCpy(copy, text);
        }
    }
    return copy;
}

void xAction(NUFPAR *parser) {
    i32 i;
    FLOWBOXACTION_s *previous = NULL;
    char parameters[16][64];
    GIZACTIONDEFN_s *definition;
    FLOWBOXACTION_s *action;
    i32 count;

    if (load_flowbox == NULL) {
        return;
    }
    load_flowbox->type = 2;

    while (NuFParGetLine(parser)) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "}") == 0) {
            break;
        }
        definition = GizFlowFindActionDef(parser->word_buf);
        if (definition == NULL) {
            continue;
        }
        action = (FLOWBOXACTION_s *)GizmoBufferAlloc(load_buff, load_endbuff, sizeof(FLOWBOXACTION_s));
        if (action == NULL) {
            continue;
        }
        memset(action, 0, sizeof(*action));
        if (previous != NULL) {
            previous->next = action;
        } else {
            load_flowbox->actions = action;
        }
        previous = action;
        action->definition = definition;
        count = 0;
        while (NuFParGetWord(parser)) {
            if (NuStrCmp(parser->word_buf, "\\") == 0) {
                NuFParGetLine(parser);
            } else {
                NuStrCpy(parameters[count++], parser->word_buf);
            }
        }
        if (count != 0) {
            action->parameters = (char **)GizmoBufferAlloc(load_buff, load_endbuff, count * sizeof(char *));
            if (action->parameters != NULL) {
                action->parameter_count = count;
                for (i = 0; i < count; ++i) {
                    action->parameters[i] = GizFlowCopyString(parameters[i], load_buff, load_endbuff);
                }
            }
            if (definition->load != NULL) {
                definition->load(load_gizflow, load_flowbox, action->parameters, action->parameter_count);
            }
        }
    }
}

struct GIZVIEW {
    u8 pad0[6];
    u8 type_id;
};

void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);

void GizmoSetVisibility(struct GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible, i32 b);

void SetGizActionDefs(GIZACTIONDEFN_s *defs) {
    gizactiondefs = defs;
}

typedef void nufpcomfn(NUFPAR *parser);

extern "C" nufpcomfn *NuFParSetInterpreterErrorHandler(nufpcomfn *fn);

extern "C" i32 NuFileOpen(char *path, i32 mode);

extern "C" void NuFileClose(i32 file);

extern "C" NUFPAR *NuFParOpen(i32 file_handle);

extern "C" void NuFParClose(NUFPAR *parser);

void Unk_00626200(char *path);
extern u8 cfgtab_gitcount[];
extern u8 cfgtab_git[];

// from saga-pc legoapi/gizflow.cpp
GIZFLOW *LoadGizFlow(void *world, void *gizmo_sys, char *path, VARIPTR *buffer, VARIPTR *end) {
    FLOWREMAP remaps[96];
    GIZFLOW *flow = NULL;

    numRemaps = 0;
    remap = remaps;
    load_buff = buffer;
    load_endbuff = end;
    load_nflowboxes = 0;
    NuFParSetInterpreterErrorHandler(NULL);
    i32 file = NuFileOpen(path, 0);
    if (file != 0) {
        NUFPAR *parser = NuFParOpen(file);
        if (parser != NULL) {
            NuFParPushCom(parser, cfgtab_gitcount);
            while (NuFParGetLine(parser)) {
                NuFParGetWord(parser);
                NuFParInterpretWord(parser);
            }
            NuFParClose(parser);
        }
        if (load_nflowboxes != 0) {
            NUFPAR *parser = NuFParOpen(file);
            if (parser != NULL) {
                flow = (GIZFLOW *)GizmoBufferAlloc(load_buff, load_endbuff, sizeof(GIZFLOW));
                if (flow != NULL) {
                    flow->flowbox_count = load_nflowboxes;
                    flow->gizmo_sys = gizmo_sys;
                    flow->flowboxes = (FLOWBOX *)GizmoBufferAlloc(load_buff, load_endbuff, load_nflowboxes * sizeof(FLOWBOX));
                    load_gizflow = (GIZFLOW_s *)flow;
                    load_flowbox = (FLOWBOX_s *)flow->flowboxes;
                    NuFParPushCom(parser, cfgtab_git);
                    while (NuFParGetLine(parser)) {
                        NuFParGetWord(parser);
                        NuFParInterpretWord(parser);
                    }
                }
                NuFParClose(parser);
                if (load_nflowboxes != 0) {
                    Unk_00626200(path);
                }
            }
        }
        NuFileClose(file);
    }
    load_buff = NULL;
    load_endbuff = NULL;
    load_gizflow = NULL;
    load_flowbox = NULL;
    if (flow != NULL) {
        flow->pointers_need_reset = 1;
    }
    return flow;
}

void ResetGizFlowPointers(GIZFLOW *system) {
    FLOWBOX *box;
    i32 i;
    if (system == NULL || system->flowbox_count == 0) {
        return;
    }
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        FLOWBOXGIZMODATA *data;
        i32 j;
        if (box->type != 0) {
            continue;
        }
        data = (FLOWBOXGIZMODATA *)box->data;
        for (j = 0; j < data->gizmo_count; ++j) {
            if (data->gizmos[j]->gizmo != NULL) {
                data->gizmos[j]->gizmo =
                    GizmoFindByName(system->gizmo_sys, ((GIZVIEW *)data->gizmos[j]->gizmo)->type_id, data->gizmos[j]->name);
            } else {
                void *found = GizmoFindByName(system->gizmo_sys, -1, data->gizmos[j]->name);
                data->gizmos[j]->gizmo = found;
                if (data->gizmos[j]->gizmo != NULL && !box->enabled) {
                    if (flowbox_callbacks[box->type].reset != NULL) {
                        flowbox_callbacks[box->type].reset(system, box);
                    }
                    if ((box->state_flags & 1) == 0 && (box->state_flags & 4) != 0 && box->type == 0) {
                        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
                    }
                }
            }
        }
    }
}

struct FLOWPROGRESS {
    i32 valid;            // 0x000
    u32 enabled[20];      // 0x004
    u32 triggered[20];    // 0x054
    u32 finished[20];     // 0x0a4
    u32 latched[20];      // 0x0f4
    u32 output_state[20]; // 0x144
};

// from saga-pc legoapi/gizflow.cpp
typedef struct GIZFLOWPROGRESS { // size 0x144
    i32 valid;                   // 0x000
    u32 active[16];              // 0x004
    u32 triggered[16];           // 0x044
    u32 completed[16];           // 0x084
    u32 latched[16];             // 0x0c4
    u32 output_state[16];        // 0x104
} GIZFLOWPROGRESS;

void GizFlowStoreProgress(GIZFLOW *system, GIZFLOWPROGRESS *progress) {
    FLOWBOX *box;
    i32 i;

    if (system == NULL || progress == NULL) {
        return;
    }

    memset(progress, 0, sizeof(*progress));
    progress->valid = 1;
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        i32 word = i / 32;
        u32 bit = 1u << (i & 31);
        if (box->enabled) {
            progress->active[word] |= bit;
        }
        if (box->triggered) {
            progress->triggered[word] |= bit;
        }
        if (box->finished) {
            progress->completed[word] |= bit;
        }
        if (box->latched) {
            progress->latched[word] |= bit;
        }
        if (box->output_state) {
            progress->output_state[word] |= bit;
        }
    }
}

extern "C" void SetGizFlowVisible(GIZFLOW *system) {
    FLOWBOX *box;
    FLOWBOXGIZMODATA *data;
    FLOWBOXGIZMO *ref;
    i32 i;
    i32 j;

    if (system == NULL) {
        return;
    }
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        if (box->type == 0 && box->data != NULL) {
            data = (FLOWBOXGIZMODATA *)box->data;
            for (j = 0; j < data->gizmo_count; ++j) {
                ref = data->gizmos[j];
                if (ref != NULL && ref->gizmo != NULL) {
                    GizmoSetVisibility(system->gizmo_sys, ref->gizmo, 1, 1);
                }
            }
        }
    }
}

extern u8 g_unk00967060;
#define MARKPARENTSREVERSED00653D40(box)                                                                                                   \
    {                                                                                                                                      \
        i32 p;                                                                                                                             \
        (box)->state_flags |= 0x120;                                                                                                       \
        for (p = 0; p < (box)->parent_count; ++p) {                                                                                        \
            if ((box)->parents[p]->type == 1) {                                                                                            \
                (box)->parents[p]->state_flags |= 0x200;                                                                                   \
            }                                                                                                                              \
            if ((box)->parents[p]->type == 0 && (box)->parents[p]->reverse) {                                                              \
                (box)->parents[p]->state_flags |= 0x100;                                                                                   \
                (box)->parents[p]->state_flags |= 0x20;                                                                                    \
            }                                                                                                                              \
        }                                                                                                                                  \
    }

void ResetGizFlow(GIZFLOW *system, FLOWPROGRESS *progress);

// from saga-pc legoapi/gizflow.cpp
void ProcessGizFlow(GIZFLOW *system, f32 delta_time) {
    FLOWBOX *box;
    i32 i;
    if (system == NULL) {
        return;
    }
    ++system->frame;
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        if (box->last_process_frame != system->frame && ((box->state_flags & FLOWBOX_ENABLED) != 0 || (box->state_flags & 0x100) != 0)) {
            ProcessFlowBox(system, box, system->frame);
        }
        box->last_process_frame = system->frame;
    }
}

// from saga-pc legoapi/gizflow.cpp
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name) {
    i32 i;
    if (system == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < system->flowbox_count; ++i) {
        if (NuStrICmp(system->flowboxes[i].name, name) == 0) {
            return &system->flowboxes[i];
        }
    }
    return NULL;
}

#define FLOWBOX_OUTPUT_ONLY 0x1000
#define FLOWBOX_STORY 0x4000
#define FLOWBOX_FREEPLAY 0x2000

i32 ProcessGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
    FLOWBOXGIZMODATA *data;
    u32 flags;
    i32 i;
    if (box->parent_count != 0) {
        FLOWBOX **parents = box->parents;
        u8 *outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            FLOWBOX *parent = *parents;
            if (!flowbox_callbacks[parent->type].check_output(system, parent, *outputs)) {
                return 0;
            }
        }
    }
    CheckIfParentsFinished(system, box);
    flags = box->state_flags;
    if ((flags & FLOWBOX_OUTPUT_ONLY) != 0 || ((flags & FLOWBOX_STORY) == 0 && FreePlay == 0) ||
        ((flags & FLOWBOX_FREEPLAY) == 0 && FreePlay != 0)) {
        return 1;
    }
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivate((GIZMOSYS_s *)system->gizmo_sys, (GIZMO_s *)data->gizmos[i]->gizmo, 1, 1);
    }
    return 1;
}

// from saga-pc legoapi/gizflow.cpp
i32 ProcessActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
    i32 i;
    if (box->parent_count != 0) {
        FLOWBOX **parents = box->parents;
        u8 *outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            FLOWBOX *parent = *parents;
            if (!flowbox_callbacks[parent->type].check_output(system, parent, *outputs)) {
                return 0;
            }
        }
    }
    PerformActionFlowBox(system, box);
    return 1;
}

// from lb1 gameapi/gizflow_unk.cpp
void Unk_00628480(void) {
}

struct Unk00628680Obj {
    u8 gap0[0x5138 - 0x0];
    char *specials;
    i32 count;
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// from lb1 gameapi/faders_unk.cpp
void HideAllFaderSpecials(Unk00628680Obj *obj) {
    if (obj->specials != 0) {
        for (i32 i = 0; i < obj->count; i++) {
            NuSpecialSetVisibility(obj->specials + i * 0x24, 0);
        }
    }
}

extern f32 g_unk0093b7f0[8];

// from lb1 gameapi/grabber_unk.cpp
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    m[0] = cosx;
    m[1] = sinx;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = -sinx;
    m[5] = cosx;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = g_unk0093b7f0[0];
    m[9] = g_unk0093b7f0[1];
    m[10] = g_unk0093b7f0[2];
    m[11] = g_unk0093b7f0[3];
    m[12] = g_unk0093b7f0[4];
    m[13] = g_unk0093b7f0[5];
    m[14] = g_unk0093b7f0[6];
    m[15] = g_unk0093b7f0[7];
}

void Player_ClearContext(GameObject_s *object, i32 mode);
extern i32 g_unk00933cc8;
extern i16 g_unk00934b3c;
extern i16 g_unk009349c0;
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void Hint_SetComplete(i32 id);
extern i32 g_unk00936978;

// from lb1 gameapi/grabber_unk.cpp
static void Grabber_GrabVictim(GameObject_s *victim) {
    Player_ClearContext((GameObject_s *)victim, 0);
    victim->b9db = g_unk00933cc8;
    victim->s9d0 = g_unk00934b3c;
    if (((void **)victim->p50->p0c)[victim->s9d0] == 0) {
        victim->s9d0 = g_unk009349c0;
    }
    NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
    victim->f98c = 0.0f;
    victim->f998 = 0.75f;
    (*(nuvec_s *)((u8 *)(victim) + 0x94c)) = victim->v8c;
    victim->b9d9 = 0;
    Hint_SetComplete(g_unk00936978);
}

void Unk_InlineUser_006293e0(GameObject_s *victim) {
    Grabber_GrabVictim(victim);
}

struct GRVHierarchy {
    char pad0[0x19c];
    i32 shadow_groups;         // 0x19c
    u8 suppress_shadow_points; // 0x1a0
};

struct GRVModel {
    i16 id;                  // 0x0
    GRVHierarchy *hierarchy; // 0x4
    char pad8[0xc - 8];
    void **anims; // 0xc
    char pad10[0x14 - 0x10];
    void *poi; // 0x14
};

struct GRVAnimSet {
    char pad0[0xa];
    u8 playing : 1; // 0xa
    char padb[0x18 - 0xb];
    i32 state; // 0x18
};

struct GRVObstacle {
    u8 gap0[0x34 - 0x0];
    GRVAnimSet *anim_set;
    u8 gap38[0xc4 - 0x38];
    u32 : 1;
    u32 visible : 1;
};

struct GRVBlowupType {
    char pad0[0x30];
    nuhspecial_s animated_special; // 0x30
};

struct GRVBlowup {
    numtx_s matrix; // 0x0
    char pad40[0x58 - 0x40];
    nuvec_s mid_position; // 0x58
    char pad64[0xb0 - 0x64];
    GRVBlowupType *type; // 0xb0
};

struct GRV {
    numtx_s matrix;
    numtx_s grab_matrix;
    u8 pad80[0x540 - 0x80];
    numtx_s carried_matrix;
    f32 ix, iy, iz;
    f32 gx, gy, gz;
    f32 vx, vy, vz;
    f32 tx, ty, tz;
    GRVModel *model;

    union {
        char anim[0x5fc - 0x5b4];

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;
            i16 previous_animation;
            i16 requested_animation;
        };
    };

    nuhspecial_s special;
    nuhspecial_s shadow_special;
    GameObject_s *victim;
    GRVObstacle *act;
    GRVObstacle *dir[4];
    GRVBlowup *blowup;
    f32 scale;
    f32 speed;
    f32 radius;
    f32 stuck_timer;
    f32 floor_h;
    f32 carried_height_offset;
    f32 shadow_h;
    f32 animation_timer;
    f32 timer;
    i32 grab_effect;
    u16 shadow_z_angle; // 0x658
    u16 shadow_x_angle; // 0x65a
    u8 pad65c[0x660 - 0x65c];
    i16 plat;
    u8 pad662[0x66a - 0x662];
    u16 yaw;
    u16 target_yaw;
    u16 start_ang;
    u8 state;
    u8 move;
    u8 invert_x;
    u8 b673;

    union {
        u32 flags;

        struct {
            u32 : 1;
            u32 lifted : 1;
            u32 latched : 1;
            u32 held : 1;
            u32 rotate : 1;
            u32 : 1;
            u32 bit6 : 1;
            u32 : 1;
            u32 bit8 : 1;
            u32 driven : 1;
            u32 : 1;
            u32 magnet : 1;
            u32 bit12 : 1;
        } bits;
    };

    i16 sfx[7];
    u8 pad688[0x68a - 0x688];
};

#define GRABBERGRABPOS005FE000(g)                                                                                                          \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->poi != NULL ? (nuvec_s *)&(g)->grab_matrix.m30 : (nuvec_s *)&(g)->gx)
void PlaySfxById(i32 sfx_id, nuvec_s *position);
extern i16 g_unk009349c0;

extern i16 g_unk009349c0;

// from lb1 gameapi/grabber_unk.cpp
static void Grabber_SetVictimPos(GRV *g) {
    GameObject_s *victim;
    nuvec_s position;
    nuvec_s start;
    f32 fraction;

    victim = g->victim;
    if (victim == NULL) {
        return;
    }
    position = *GRABBERGRABPOS005FE000(g);
    if ((g->flags & 0x800) != 0) {
        fraction = victim->f98c / victim->f998;
        start = (*(nuvec_s *)((u8 *)(victim) + 0x94c));
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        g->victim->position.x = start.x + (position.x - start.x) * fraction;
        g->victim->position.y = start.y + (position.y - start.y) * fraction;
        g->victim->position.z = start.z + (position.z - start.z) * fraction;
        g->victim->position.x -= NuSinApprox(g->victim->u246) * g->victim->height * fraction;
        g->victim->position.z -= NuCosApprox(g->victim->u246) * g->victim->height * fraction;
        if (g->victim->b9d9 == 0 && fraction == 1.0f) {
            PlaySfxById(g->sfx[6], (nuvec_s *)&position);
            g->victim->b9d9 = 1;
        }
    } else if (victim->s9d0 == g_unk009349c0) {
        g->victim->position.x = position.x - NuSinApprox(victim->u246) * g->victim->height;
        g->victim->position.y = position.y;
        victim = g->victim;
        g->victim->position.z = position.z - NuCosApprox(victim->u246) * g->victim->height;
    } else {
        *(nuvec_s *)&victim->position.x = position;
    }
    g->victim->flags1410 &= ~0x8000000;
    g->victim->saved_position = *(nuvec_s *)&g->victim->position.x;
}

struct GRVObj {
    char pad0[0xd8];
    i8 b;
};

struct GRVLevelProg {
    char pad0[0x2810];
    f32 x;
    f32 y;
    f32 z;
    u8 b281c;
    u8 b281d;
};

struct GRVDebrisEffect {
    i32 id;
    char pad4[0x14 - 4];
};

struct GRVDebris {
    char pad0[8];
    GRVDebrisEffect *effects; // 0x8
};

struct GRVWorld {
    u8 gap0[0x12c - 0x0];
    GRVObj *obj;
    u8 gap130[0x134 - 0x130];
    GRVLevelProg *level_progress;
    GRVDebris *debris;
    u8 gap13c[0x2964 - 0x13c];
    void *terrain;
    u8 gap2968[0x2ad8 - 0x2968];
    GIZMOSYS_s *gizmo_sys;
    u8 pad2adc[0x47cc - 0x2adc];
    GRV *grabber;
};

extern i32 obstacle_gizmotype_id;

struct GRVGizmo {
    GRVObstacle *obstacle;
};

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
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void Grabber_SetVictimPos(GRV *g);

struct GrabberTerrainView {
    u8 gap0[0x640 - 0x0];
    f32 f640;
    u8 pad644[0x648 - 0x644];
    f32 f648;
    u8 pad64c[0x658 - 0x64c];
    u16 a658;
    u16 a65a;
    u8 pad65c[0x674 - 0x65c];
    u32 flags694;
};

i32 Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off);

struct GRVV3 {
    u32 a, b, c;
};

struct GRVLevelEnt {
    u8 pad0[0x2800 - 0x0];
    u32 flags;
    u8 pad2804[0x2e40 - 0x2804];
};

extern GRVLevelEnt *LevelProgressData;

struct GRVWorldPtr {
    char pad0[0x12c];
    GRVObj *obj;
};

extern "C" i32 FindPlatInst(i32 instance);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

struct GRV_62a1b0 {
    numtx_s matrix;
    numtx_s grab_matrix;
    u8 gap80[0x540 - 0x80];
    numtx_s carried_matrix;
    f32 ix, iy, iz;
    f32 gx, gy, gz;
    f32 vx, vy, vz;
    f32 tx, ty, tz;
    GRVModel *model;

    union {
        char anim[0x5fc - 0x5b4];

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;
            i16 previous_animation;
            i16 requested_animation;
        };
    };

    nuhspecial_s special;
    nuhspecial_s shadow_special;
    GameObject_s *victim;
    GRVObstacle *act;
    GRVObstacle *dir[4];
    GRVBlowup *blowup;
    f32 scale;
    f32 speed;
    f32 radius;
    f32 stuck_timer;
    f32 floor_h;
    f32 carried_height_offset;
    f32 shadow_h;
    f32 animation_timer;
    f32 timer;
    i32 grab_effect;
    u16 shadow_z_angle;
    u16 shadow_x_angle;
    u8 pad65c[0x65e - 0x65c];
    i16 plat;
    u8 pad660[0x668 - 0x660];
    u16 yaw;
    u16 target_yaw;
    u16 start_ang;
    u8 state;
    u8 move;
    u8 invert_x;
    u8 pad671[0x672 - 0x671];
    u8 b672;
    u8 b673;

    union {
        u32 flags;

        struct {
            u32 : 1;
            u32 lifted : 1;
            u32 latched : 1;
            u32 held : 1;
            u32 rotate : 1;
            u32 : 1;
            u32 bit6 : 1;
            u32 : 1;
            u32 bit8 : 1;
            u32 driven : 1;
            u32 : 1;
            u32 magnet : 1;
            u32 bit12 : 1;
        } bits;
    };

    i16 sfx[7];
    u8 pad686[0x688 - 0x686];
};

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Reset(GRVWorld *world) {
    GRV_62a1b0 *grabber;
    GIZMO_s *gizmo;

    grabber = (GRV_62a1b0 *)world->grabber;
    if (grabber == NULL) {
        return;
    }
    GRV_PAD(act, "pad_drop")
    GRV_PAD(dir[0], "pad_n")
    GRV_PAD(dir[1], "pad_s")
    GRV_PAD(dir[2], "pad_e")
    GRV_PAD(dir[3], "pad_w")
    grabber->gy = grabber->iy;
    if (world->level_progress != NULL && world->level_progress->y != 2000000.0f) {
        grabber->gx = world->level_progress->x;
        grabber->gz = world->level_progress->z;
    } else {
        grabber->gx = grabber->ix;
        grabber->gz = grabber->iz;
    }
    grabber->shadow_h = grabber->floor_h = 2000000.0f;
    ResetAnimPacket((ANIMPACKET_s *)&grabber->anim, -1);
    grabber->state = 0;
    if (grabber->victim != NULL) {
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->b9db = 0xff;
    }
    grabber->victim = NULL;
    grabber->blowup = NULL;
    Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabber->gx, 1);
    grabber->flags &= 0xfffffffa;
    grabber->timer = grabber->tx = grabber->ty = grabber->tz = 0.0f;
    grabber->target_yaw = 0;
    grabber->yaw = 0;

    *(GRVV3 *)&grabber->vx = *(GRVV3 *)&grabber->tx;
    if (LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b].flags & 2) {
        grabber->b672 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281c;
        grabber->b673 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281d;
    }
    if (world->terrain != NULL) {
        grabber->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(&grabber->special));
    }
}

struct GRDCarried {
    char pad0[0x14];
    u32 f14;
};

struct GRDVictim {
    u8 gap0[0x68 - 0x0];
    f32 vx, vy, vz;
    u8 gap74[0x9c3 - 0x74];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 b9c5;
};

struct GRDBlowupType {
    char pad0[0xb0];
    char *special;
};

struct GRD {
    u8 gap0[0x58c - 0x0];
    f32 gx, gy, gz;
    u8 gap598[0x5b0 - 0x598];
    GRDCarried *carried;
    u8 gap5b4[0x614 - 0x5b4];
    GRDVictim *victim;
    u8 pad618[0x62c - 0x618];
    GRDBlowupType *blowup;
    u8 pad630[0x674 - 0x630];
    u32 flags;
};

struct GRDMtx {
    f32 m0;
    f32 m1;
    f32 m2;
    f32 m3;
    f32 m4;
    f32 m5;
    f32 m6;
    f32 m7;
    f32 m8;
    f32 m9;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m14;
    f32 m15;
};

struct GRDAddPart {
    GRDMtx *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc;
    u32 pad10;
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    void *special;
    u32 pad28;
    u32 flags;
    u32 pad30;
    void *fn34;
    u32 pad38;
    void *fn3c;
    u32 pad40;
    void *fn44;
    u32 pad48;
    u32 pad4c;
    void *fn50;
    u32 pad_54;
    u32 pad_58;
    u32 pad_5c;
    u32 pad_60;
    u32 pad_64;
    u32 pad_68;
    u32 pad_6c;
    u32 pad_70;
    u32 pad_74;
    u32 pad_78;
    u32 pad_7c;
    u32 pad_80;
    u32 pad_84;
    u32 pad_88;
    u32 pad_8c;
    u32 pad_90;
    u32 pad_94;
    u32 pad_98;
    f32 time_step;
    u32 pad_a0;
    u32 pad_a4;
    u32 pad_a8;
    u32 pad_ac;
    u32 pad_b0;
    f32 fade_time;
    u32 pad_b8;
    u32 pad_bc;
    u32 pad_c0;
    u32 pad_c4;
    u32 pad_c8;
    u32 pad_cc;
    u32 pad_d0;
    u8 bd4;
    u8 padd5;
    u8 padd6;
    u8 padd7;
};

struct GRDPart {
    char pad0[0x220];
    void *blowup;
};

extern f32 FRAMETIME;
extern AddPartParams Default_ADDPART;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

struct Unk6014c0Blow {
    numtx_s mtx;
    char pad40[0x60];
    u32 flags;
    char pad04[0xb0 - 0xa4];
    char *pb0;
};

struct Unk6014c0Part {
    numtx_s mtx;
    char pad40[0xa4 - 0x40];
    f32 x, y, z;
    char pad0b0[0x21a - 0xb0];
    u8 flags21a;
    char pad21b[5];
    Unk6014c0Blow *blowup;
};

void PartStop_Grabber(Unk6014c0Part *part);
void PartKill_Grabber(PART_s *part_in, i32 unused);

struct Unk601750Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x80 - 0x3c];
    nuvec_s vel;
    char pad8c[0xe8 - 0x8c];
    f32 fe8;
    char padec[0x220 - 0xec];
    char *p220;
};

void PartMove_Grabber(Unk601750Obj *obj, f32 dt);
void PartImpact_Grabber(PART_s *part);
PART_s *AddPart(AddPartParams *params);

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Drop(GRD *grabber, nuvec_s *previous) {
    nuvec_s centre;
    GRDAddPart params;
    GRDMtx matrix;
    nuvec_s velocity;
    GRDPart *part;
    nuvec_s *pos;

    grabber->flags |= 2;
    if (grabber->victim != NULL) {
        if ((grabber->flags & 0x800) && grabber->victim->b9c3 != 0) {
            PlaySfx("imp_C3PO_magnet_drop", (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0)
                                                ? (nuvec_s *)((char *)grabber + 0x70)
                                                : (nuvec_s *)&grabber->gx);
        }
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->vx = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        if (grabber->flags & 0x800) {
            grabber->victim->vy = -1.0f;
        }
        grabber->victim->vz = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        grabber->victim->b9c5 = 0xff;
        grabber->victim = NULL;
    } else if (grabber->blowup != NULL) {
        params = (*(GRDAddPart *)&Default_ADDPART);
        matrix = *(GRDMtx *)((char *)grabber + 0x540);
        pos = (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0) ? (nuvec_s *)((char *)grabber + 0x70)
                                                                                               : (nuvec_s *)&grabber->gx;
        *(nuvec_s *)&matrix.m12 = *pos;
        matrix.m13 += *(f32 *)((char *)grabber + 0x644);
        params.matrix = &matrix;
        velocity.x = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        velocity.y = -0.1f;
        velocity.z = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        params.velocity = &velocity;
        NuSpecialGetRadius((nuhspecial_s *)(grabber->blowup->special + 0x30), &centre, &params.start_radius);
        params.end_radius = params.start_radius;
        params.gravity = -6.0f;
        params.special = grabber->blowup->special + 0x30;
        if (grabber->flags & 0x400) {
            params.bd4 |= 1;
        }
        if (grabber->flags & 0x40) {
            params.flags = 0x291;
            params.fade_time = 10.0f;
            params.fn50 = (void *)PartStop_Grabber;
        } else {
            params.flags = 0x311;
            if (grabber->flags & 0x100) {
                params.fade_time = 10.0f;
                params.fn50 = (void *)PartStop_Grabber;
            } else {
                params.fade_time = 3.0f;
                params.fn44 = (void *)PartKill_Grabber;
            }
        }
        if ((grabber->flags & 0x80)) {
            params.fn34 = (void *)PartMove_Grabber;
            params.fn3c = (void *)PartImpact_Grabber;
        }
        params.time_step = FRAMETIME;
        part = (GRDPart *)AddPart((AddPartParams *)&params);
        if (part != NULL) {
            part->blowup = grabber->blowup;
            if (grabber->flags & 0x40) {
                *(f32 *)((char *)part + 0xec) = 0.35f;
            }
        }
        grabber->blowup = NULL;
    }
}

struct GRVPad {
    char pad0[4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    f32 input_x;         // 0x2c
    f32 input_z;         // 0x30
};

struct GRVPickup {
    char pad0[0x18];
    u16 flags; // 0x18
};

struct GRVAntinode {
    nuvec_s position; // 0x0
    f32 radius;       // 0xc
    f32 min_y;        // 0x10
    char pad14[0x50 - 0x14];
    i64 object_mask; // 0x50
};

struct Unk601a40Sub2 {
    u8 gap0[0xfc - 0x0];
    u32 flags148;
};

struct Unk601a40Sub {
    char pad0[0x24];
    struct Unk601a40Sub2 *sub24;
};

struct Unk601a40Obj {
    u8 gap0[0x54 - 0x0];
    Unk601a40Sub *sub54;
    u8 gap58[0x1fc - 0x58];
    u32 flags1fc;
    u8 gap200[0xbf0 - 0x200];
    f32 xc08, yc08, zc08;
    u8 padbfc[0x15b0 - 0xbfc];
};

Unk601a40Obj *Grabber_FindControllerObj(void);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
#define GRABBERSWITCHON0062a770(obstacle) ((obstacle) != NULL ? (obstacle)->visible && (obstacle)->anim_set->state == 2 : 0)
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Cheat_PowerUpActive(i32 index);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *special);
extern i16 g_unk00961a5c;
struct GRVPickup *GizmoPickup_InBox(struct Pk635180Area *area, i32 player, f32 *centre, f32 *half);

struct GRVPickupType {
    char pad0[0x28];
    void (*collect)(GRVWorld *world, GRVPickup *pickup, i32 a, GameObject_s *object, i32 b); // 0x28
    char pad2c[0x3c - 0x2c];
};

struct GRVPickupSys {
    GRVPickupType *types; // 0x0
    char pad4[0xb - 4];
    i8 type;           // 0xb
    i8 alternate_type; // 0xc
};
struct GIZMOPICKUPSYS_s *GetGizmoPickupSys(void);
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                    i32 animation, i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
i32 IsGrabbable(GameObject_s *object);
char *FUN_005de890(WORLDINFO_s *world, nuvec_s *position, f32 range, i32 require);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
extern i16 g_unk00961a50;
extern u32 g_unk0095f72c;
extern u32 g_unk00933130;
i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
extern i32 g_unk00962db4;
extern i32 g_unk00962db8;
extern i16 g_unk00961a58;
extern i16 g_unk00961a54;
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

void Grabber_Update(GRVWorld *world);

struct GRVLights {
    f32 data[0x2ec / 4];
};

#define GRABBERGRABPOS005FE000(g)                                                                                                          \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->poi != NULL ? (nuvec_s *)&(g)->grab_matrix.m30 : (nuvec_s *)&(g)->gx)
void rtlResetEx(char *o, i32 flag);
void rtlApplySetScale(void *a, struct RtlSrchView *p, void *c, i32 d, void *e, f32 f, i32 g);
void FUN_005825b0(char *obj);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

Unk601a40Obj *Grabber_FindControllerObj(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane, numtx_s *result);
extern i32 MakeLayerList;

struct GRVGCData {
    i32 make_layer_list; // 0x0
    u8 pad4[0x1cc - 4];
};
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 FUN_00591690(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

struct GRVCData {
    u8 pad0[0x48];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern f32 FRAMETIME;
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

void FUN_005825b0(char *obj);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 FUN_00591690(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Draw(WORLDINFO_s *world) {
    GRV *g = (GRV *)world->grabber_sys;
    nuvec_s *grab_position = 0;
    numtx_s matrix;
    numtx_s reflection;
    nuvec_s position;
    GRVLights lights;
    numtx_s joints[256];

    if (g == 0 || g->b673 == 0) {
        return;
    }
    if (g->model != 0) {
        grab_position = GRABBERGRABPOS005FE000(g);
        rtlResetEx((char *)&lights, 1);
        ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(WORLD->rtl_set, &lights, grab_position, 0, -1, 1.0f, 0);
        FUN_005825b0((char *)&lights);
    } else if (!NuSpecialGetVisibilityFn(&g->special)) {
        return;
    }
    matrix = *NuSpecialGetDrawMtx(&g->special);
    if (g->floor_h != 2000000.0f) {
        if ((g->flags & 0x20) && (g->model == 0 || g->model->hierarchy->shadow_groups == 0)) {
            Unk601a40Obj *grabbed;
            if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
                position.x = grabbed->xc08;
                position.y = g->floor_h + 0.005f;
                position.z = grabbed->zc08;
            } else {
                position.x = g->gx;
                position.y = g->floor_h + 0.005f;
                position.z = g->gz;
            }
            if (NuSpecialExistsFn(&g->shadow_special)) {
                NuMtxSetRotationZInline(&reflection.m00, g->shadow_x_angle);
                NuMtxRotateXInline(&reflection.m00, g->shadow_z_angle);
                NuMtxTranslate(&reflection, &position);
                NuSpecialDrawAt(&g->shadow_special, &reflection);
            } else {
                FUN_006f5710((nuvec_s *)&position.x, g->radius, 0x80, g->shadow_z_angle, 0, g->shadow_x_angle);
            }
        }
        if (g->shadow_h != 2000000.0f) {
            MatrixReflectionVU0_AXISY(&matrix, g->shadow_h, WORLD->current_level->reflect_y, &reflection);
        }
    }
    if (g->model != 0) {
        g->flags &= ~1;
        MakeLayerList = ((GRVGCData *)GCDataList)[g->model->id].make_layer_list;
        if (g->flags & 0x20) {
            g->model->hierarchy->suppress_shadow_points = 0;
            EnableShadowMapRendering(0);
        } else {
            g->model->hierarchy->suppress_shadow_points = 1;
            ResetShadowMapRendering();
        }
        Unk601a40Obj *grabbed;
        if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
            matrix.m30 = grabbed->xc08;
            matrix.m31 = grabbed->yc08;
            matrix.m32 = grabbed->zc08;
        }
        if (FUN_00591690(g->model, &((GRVCData *)CDataList)[g->model->id], g->anim, &matrix, 0, g->shadow_h != 2000000.0f ? &reflection : 0,
                         0, &g->grab_matrix, 0, 0xffff, 0, 0, Paused, FRAMETIME, joints, 0, WORLD->p138)) {
            g->flags |= 1;
        }
        if (g->flags & 0x20) {
            ResetShadowMapRendering();
        }
        g->model->hierarchy->suppress_shadow_points = 0;
    } else if (g->shadow_h != 2000000.0f) {
        NuSpecialDrawAt(&g->special, &reflection);
    }
    if (g->blowup != 0 && grab_position != 0) {
        matrix = g->carried_matrix;
        *(nuvec_s *)&matrix.m30 = *grab_position;
        matrix.m31 += g->carried_height_offset;
        NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special, &matrix);
        if (g->shadow_h != 2000000.0f && MatrixReflection(&matrix, 2, g->shadow_h, WORLD->current_level->reflect_y, &reflection)) {
            NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special, &reflection);
        }
    }
}
