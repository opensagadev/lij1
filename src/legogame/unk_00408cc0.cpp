// legogame/unk_00408cc0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/aisys_alloc.h"
#include "lb1/nu2api/nucore/numem.h"

struct Objlb1x004099f0 {
    u8 pad0[0x9bc];
    i32 f9bc;
    u8 pad9c0[0x9db - 0x9c0];
    u8 f9db;
};

struct AITriggerSetView00408cc0 { // size 0x254
    i32 owner;                    // 0x00
    u8 pad4[0x244 - 4];
    i8 trigger_indices[8]; // 0x244
    u8 pad24c[0x250 - 0x24c];
    u16 flags; // 0x250
    u8 pad252[0x254 - 0x252];
};

struct AITriggerSetSys00408cc0 { // size 0x4b04
    AITriggerSetView00408cc0 sets[32];
    i8 assigned_set[64];     // 0x4a80
    i8 assigned_trigger[64]; // 0x4ac0
    u8 pad4b00[4];
};

// FUNCTION: LEGOINDY 0x00408cc0
void FUN_00408cc0(char *p) {
    AITriggerSetSys00408cc0 *system = (AITriggerSetSys00408cc0 *)p;
    i32 index;
    if (system == 0) {
        return;
    }
    memset(system, 0, sizeof(*system));
    for (index = 0; index < 64; ++index) {
        system->assigned_set[index] = -1;
        system->assigned_trigger[index] = -1;
    }
    for (index = 0; index < 32; ++index) {
        memset(system->sets[index].trigger_indices, 0xff, sizeof(system->sets[index].trigger_indices));
    }
}

#include "lb1/nu2api/numath/nuvec_api.h"
struct AISYS_s;

struct Gizmolb1x004092e0 {
    void *object;
    u8 pad4[2];
    u8 type_id; // 0x6
};

struct PathInfolb1x004092e0 {
    void *path;
    void *connection;
};

struct Locatorlb1x004092e0 { // size 0x44
    u8 pad0[0x10];
    nuvec_s position;               // 0x10
    i32 angle;                      // 0x1c
    PathInfolb1x004092e0 path_info; // 0x20
    u8 pad28[0x44 - 0x28];
};

struct TriggerSetlb1x004092e0 {
    u32 f0;
    Gizmolb1x004092e0 *gizmos[8];    // 0x4
    Locatorlb1x004092e0 locators[8]; // 0x24
    u8 pad244[8];
    u8 trigger_count; // 0x24c
    u8 pad24d[3];
    u8 flags; // 0x250
};

struct Leverlb1x004092e0 {
    u8 pad0[0x40];
    nuvec_s floor_position; // 0x40
    u8 pad4c[0x68 - 0x4c];
    nuvec_s position; // 0x68
};

struct Obstacle004092e0 {
    u8 pad0[0x1c];
    nuvec_s secondary_position; // 0x1c
    u8 pad28[0xc5 - 0x28];
    u8 mode; // 0xc5
};

struct Spinnerlb1x004092e0 {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
};

struct Force004092e0 {
    u8 pad0[0x10];
    nuvec_s file_position; // 0x10
};

struct Grapple004092e0 {
    u8 pad0[0x24];
    nuvec_s ground_position; // 0x24
};

#define SET_LOCATOR (set->locators[set->trigger_count])
#define GET_PATH_POS AISysGetPathPos2(system, &SET_LOCATOR.position, (AIPATHINFO_s *)&SET_LOCATOR.path_info, &SET_LOCATOR.position, 0, 0xff)
#define ADD_TRIGGER                                                                                                                        \
    if (SET_LOCATOR.path_info.connection == 0)                                                                                             \
        return 0;                                                                                                                          \
    ++set->trigger_count;                                                                                                                  \
    return 1;
#define SHADOW_SNAP                                                                                                                        \
    f32 height = GameShadow(0, &SET_LOCATOR.position, g_unklb1x009ca98c, -1);                                                              \
    if (height != 2000000.0 && height > SET_LOCATOR.position.y)                                                                            \
        SET_LOCATOR.position.y = height;
#undef SET_LOCATOR
#undef GET_PATH_POS
#undef ADD_TRIGGER
#undef SHADOW_SNAP

struct LeverFlagslb1x004098e0 {
    u8 pad0[0x94];
    u16 flags; // 0x94
};

struct AnimSetlb1x004098e0 {
    u8 pad0[0x18];
    i32 state; // 0x18
};

struct ObstacleFlagslb1x004098e0 {
    u8 pad0[0x34];
    AnimSetlb1x004098e0 *anim_set; // 0x34
    u8 pad38[0xc8 - 0x38];
    u8 progress_flags; // 0xc8
};

struct SpinnerRoomlb1x004098e0 {
    u8 pad0[0x89];
    i8 room_index; // 0x89
};

struct ForceFlagslb1x004098e0 {
    u8 pad0[0x38];
    void *using_object; // 0x38
    i32 reset_word;     // 0x3c
    u8 pad40[0xa0 - 0x40];
    u8 runtime_flags; // 0xa0
};

struct Objectlb1x00409a20 { // size 0x1648
    u8 pad0[0x1fc];
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 dead; // 0x257
    u8 pad258[0x3c0 - 0x258];
    u64 route_mask; // 0x3c0
    u8 pad3c8[0x3dc - 0x3c8];
    nuvec_s terrain_origin; // 0x3dc
    u8 pad3e8[0x48c - 0x3e8];
    u32 capabilities; // 0x48c
    u8 pad490[0x9bc - 0x490];
    void *grapple; // 0x9bc
    u8 pad9c0[0x9db - 0x9c0];
    i8 character_context; // 0x9db
    u8 pad9dc[0x1408 - 0x9dc];
    u32 ignore_trigger_sets; // 0x1408
    u32 flags_140c;          // 0x140c
    u32 flags_1410;          // 0x1410
    u32 flags_1414;          // 0x1414
    u8 pad1418[0x1628 - 0x1418];
    struct TriggerSetlb1x00409a20 *active_trigger_set; // 0x1628
    u8 pad162c[0x1648 - 0x162c];
};

struct Obstacle00409a20 {
    u8 pad0[0x34];
    AnimSetlb1x004098e0 *anim_set;         // 0x34
    Objectlb1x00409a20 *triggering_object; // 0x38
    u8 pad3c[0xc8 - 0x3c];
    u32 progress_flags; // 0xc8
};

struct Spinnerlb1x00409a20 {
    u8 pad0[0x70];
    f32 progress; // 0x70
    u8 pad74[0x84 - 0x74];
    u8 state_flags; // 0x84
    u8 pad85[0x89 - 0x85];
    i8 room_index; // 0x89
    u8 pad8a[0xaa - 0x8a];
    u16 b0 : 1; // 0xaa
    u16 b1 : 1;
    u16 b2 : 1;
};

struct Technolb1x00409a20 {
    u8 pad0[0x70];
    Objectlb1x00409a20 *user; // 0x70
};

struct Gizmolb1x00409a20 {
    union {
        void *object;
        Obstacle00409a20 *obstacle;
        Spinnerlb1x00409a20 *spinner;
        Technolb1x00409a20 *techno;
    };

    u8 pad4[2];
    u8 type_id; // 0x6
};

struct Route00409a20 { // size 0x28
    u8 pad0[0x18];
    u64 character_mask; // 0x18
    u8 pad20[8];
};

struct Pathlb1x00409a20 {
    u8 pad0[0x14];
    u8 route_count; // 0x14
    u8 pad15[0x88 - 0x15];
    Route00409a20 *routes; // 0x88
};

struct Connectionlb1x00409a20 {
    u8 pad0[0x14];
    u16 route_mask; // 0x14
};

struct Locatorlb1x00409a20 { // size 0x44
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    i32 angle;        // 0x1c

    struct {
        Pathlb1x00409a20 *path;             // 0x20
        Connectionlb1x00409a20 *connection; // 0x24
    } path_info;

    u8 pad28[0x44 - 0x28];
};

struct FlowBoxlb1x00409a20 {
    u8 pad0[0xa];
    u8 b0 : 1; // 0xa
    u8 finished : 1;
};

struct TriggerSetlb1x00409a20 { // size 0x254
    FlowBoxlb1x00409a20 *flowbox;
    Gizmolb1x00409a20 *gizmos[8];    // 0x4
    Locatorlb1x00409a20 locators[8]; // 0x24
    i8 trigger_indices[8];           // 0x244
    u8 trigger_count;                // 0x24c
    u8 pad24d;
    u16 occupied;   // 0x24e
    u16 flags_word; // 0x250
    u8 pad252[2];
};

struct TriggerSetSyslb1x00409a20 { // size 0x4b04
    TriggerSetlb1x00409a20 sets[32];
    i8 assigned_set[64];     // 0x4a80
    i8 assigned_trigger[64]; // 0x4ac0
    u8 pad4b00[4];
};

extern "C" void FUN_lb1x004016d1(void *p);

struct FlowBoxData0040a6b0 {
    i32 gizmo_count;
    u8 pad4[4];
    Gizmolb1x004092e0 ***gizmos; // 0x8, each points to a {gizmo, ...} record
};

struct FlowBoxlb1x0040a6b0 { // size 0x20
    u8 pad0[3];
    u8 type;             // 0x3
    u8 ai_trigger_group; // 0x4
    u8 pad5[7];
    FlowBoxData0040a6b0 *data; // 0xc
    u8 pad10[0x10];
};

struct GizFlowlb1x0040a6b0 {
    u8 pad0[4];
    i32 flowbox_count;              // 0x4
    FlowBoxlb1x0040a6b0 *flowboxes; // 0x8
};

struct World0040a6b0 {
    u8 pad0[0x2b10];
    GizFlowlb1x0040a6b0 *giz_flow; // 0x2b10
    u8 pad2b14[0x2bf8 - 0x2b14];
    AISYS_s *ai_sys; // 0x2bf8
};

// from lb1 legogame/unk_00408cc0.cpp
// FUNCTION: LEGOINDY 0x00408d30
static AITriggerSetView00408cc0 *FUN_00408d30(AITriggerSetSys00408cc0 *system, i32 index, i32 owner) {
    if (system != 0 && (u32)index <= 31) {
        AITriggerSetView00408cc0 *set = &system->sets[index];
        if (!(set->flags & 1)) {
            set->flags |= 1;
            set->owner = owner;
        }
        return set;
    }
    return 0;
}

i32 Unk_InlineUser_00408d30(AITriggerSetSys00408cc0 *system, i32 *index, i32 *owner) {
    return FUN_00408d30(system, index[0], owner[0])->owner + FUN_00408d30(system, index[1], owner[1])->owner;
}

// FUNCTION: LEGOINDY 0x0040a2c0
void *FUN_0040a2c0(void *a, void *b) {
    void *p = AISysBufferAlloc((VARIPTR *)a, (VARIPTR *)b, 0x4b04);
    FUN_lb1x004016d1(p);
    return p;
}
