// gameapi/unk_00616130.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x006334f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"

// GizmoPickup gizmo callbacks (Mac GizmoPickups_* / GizmoPickup_*), named by
// their RegisterGizmo 0x636d40 slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZMOPICKUPPROGRESS_s {
    u32 collected[16]; // 0x00
    u32 enabled[16];   // 0x40
    u32 visible[16];   // 0x80
    u32 activated[16]; // 0xc0
} GIZMOPICKUPPROGRESS;

extern char *GizmoPickup_OutputName;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
struct GIZMOPICKUPSYS_s;

struct PickV2 {
    char pad0[0x7c];
    u32 flags;
};

struct PickV1 {
    char pad0[0x64];
    u32 flags;
};

struct PickV {
    char pad0[0x12c];
    PickV1 *a;
    PickV2 *b;
};
struct GameObject_s;
extern i32 ChallengeMode;

struct PickupValue00633910 {
    i16 icon;
    u16 score;
    char pad4[0x3c - 4];
};

struct MISSIONDATA_s;
struct MISSIONSYS_s;

MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

void PlaySfx(char *name, nuvec_s *position);

i32 qrand(void);

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0x8 - 0x4];
    u16 count; // 0x08
    u8 pada;
    i8 type_b; // 0x0b
    i8 type_c; // 0x0c
    i8 type_d; // 0x0d
    i8 type_e; // 0x0e
};

struct MISSIONSYS_s;

struct Unk633ef0Bits {
    u16 pad : 4;
    u16 drawn : 1;
    u16 rest : 11;
};

struct Unklb1x_633_ef0Type { // GIZMOPICKUPTYPE_s
    u8 pad0[0xe];
    u8 flags;           // 0x0e
    u8 disabled;        // 0x0f
    i16 first_model_id; // 0x10
    u8 pad12[2];
    f32 shadow_radius_x; // 0x14
    u8 pad18[0x2e - 0x18];
    i16 overlay_model_id;  // 0x2e
    i16 overlay_model_id2; // 0x30
    u8 pad32[0x3c - 0x32];
};

struct Unklb1x_633_ef0Level {
    u8 pad0[0xa9];
    u8 intensity; // 0xa9
};

static i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return (u16)world->current_level->max_pickups;
    }
    return 0;
}

void GizmoPickups_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->p5220->count; i++) {
        Unk_WorldInfo5220Entry *pickup = &world->p5220->list[i];
        if (pickup->b15 & 2) {
            AddGizmo(gizmo_sys, type_id, NULL, pickup);
        }
    }
}

char *GizmoPickup_GetGizmoName(GIZMO *gizmo);

extern "C" i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 a, i32 b);

extern "C" char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output);

extern "C" i32 GizmoPickup_GetNumOutputs(GIZMO *gizmo);

void SuperCounter_ActivateGizmoPickup(GIZMO *gizmo, Unk_WorldInfo5220Entry *pickup);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

extern "C" void GizmoPickup_Activate(GIZMO *gizmo, i32 active);

extern "C" void *GizmoPickups_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

extern "C" void GizmoPickups_ClearProgress(void *world, void *progress_ptr);

void GizmoPickups_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZMOPICKUPPROGRESS *progress = (GIZMOPICKUPPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->activated, 0, sizeof(progress->activated));
    if (world == NULL) {
        return;
    }
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    if (pickup != NULL) {
        for (i32 i = 0; i < world->p5220->count; i++, pickup++) {
            if (i >= 512) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!pickup->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!pickup->enabled) {
                progress->enabled[word] &= ~bit;
            }
            if (pickup->collected) {
                progress->collected[word] |= bit;
            }
            if (pickup->activated) {
                progress->activated[word] |= bit;
            }
        }
    }
}

void GizmoPickups_Draw(void *world, void *unused, f32 dt);

extern "C" void GizmoPickups_Update(void *world, void *unused, f32 dt);
extern AREADATA *ADataList;
extern i32 AREACOUNT;
extern LEVELDATA_s *LDataList;

static f32 GizmoPickupsAreaScaleUnklb1x006347e0(i32 area) {
    if (area >= 0 && area < AREACOUNT) {
        u32 flags = ADataList[area].flags;
        if (flags & 0x200) {
            return 6.0f;
        }
        if (flags & 1) {
            if (BonusArea != 0) {
                return 3.0f;
            }
            return 5.0f;
        }
    }
    return 1.0f;
}

static f32 GizmoPickupsAreaGravityUnklb1x00634830(i32 area, i32 level) {
    if (area >= 0 && area < AREACOUNT) {
        u32 flags = ADataList[area].flags;
        if ((flags & 0x200) && !(LDataList[level].flags & 0x400000)) {
            return 0.0f;
        }
        if (flags & 1) {
            return -20.0f;
        }
    }
    return -6.0f;
}

// version is on the stack, area/dist in ecx/edx: version must be the first
// parameter (last, it lands in eax). Mac inlines it; order of the other two
// is unproven.
static void GizmoPickupsFixDrawDistanceUnklb1x00634880(i32 version, i32 area, f32 *dist) {
    if (version > 6) {
        return;
    }
    if (version <= 5 && *dist < 10.0f) {
        *dist = 10.0f;
    }
    if (area >= 0 && area < AREACOUNT && (ADataList[area].flags & 1) && *dist < 100.0) {
        *dist = 100.0f;
    }
}

extern "C" void *GizmoPickups_ReserveBufferSpace(void *world_ptr);

extern "C" void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible);

struct PICKUPLEVELLIST_s {
    char names[10][8]; // 0x00
    u8 count;          // 0x50
    u8 pad51[3];
};

extern f32 g_unklb1x009ca98c;
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern i32 SuperStory;
extern PICKUPLEVELLIST_s *g_unklb1x00aca8fc;
extern u8 *g_unklb1x00aca594;

extern "C" void NewTerrPlatformsOff(void);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
struct NUGSCN_s;
struct nuvec_s;

i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *pos);

void *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world, void **pickup);

i32 SuperCounter_AnyCollected(void *counter, WORLDINFO_s *world);

static inline i32 GizmoPickup_FindType(char code) {
    for (i32 i = 0; i < GizmoPickupSys->count; i++) {
        if (GizmoPickupSys->types[i].code == code) {
            return i;
        }
    }
    return 0;
}

static void GizmoPickup_Init(WORLDINFO_s *world, Unk_WorldInfo5220Entry *pickup) {
    pickup->type_index = GizmoPickup_FindType(pickup->type_code);
    NewTerrPlatformsOff();
    f32 y = GameShadow(NULL, &pickup->position, g_unklb1x009ca98c, -1);
    pickup->shadow_y = y;
    if (y != 2000000.0) {
        if (pickup->position.y <= y) {
            pickup->shadow_y = 2000000.0f;
        } else {
            FindAnglesZX(&ShadNorm, &pickup->rot_x, &pickup->rot_z);
        }
    }
    pickup->state = (pickup->state & ~0x18) | 7;
    if (GizmoPickupSys->types[pickup->type_index].variants > 0) {
        pickup->b16 = qrand() / (0xffff / GizmoPickupSys->types[pickup->type_index].variants + 1);
    } else {
        pickup->b16 = 0;
    }
    pickup->b24 = world->scn140 != NULL ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &pickup->position) : -1;
    pickup->s26 = qrand();
    pickup->f28 = 0.0f;
    pickup->state = (pickup->state & ~0x40) | 0x20;
}

// 2 instructions: type_index/type_d compare loads get edx/ecx swapped.
void GizmoPickups_Reset(void *world_ptr, void *unused, void *progress_ptr);

extern "C" nuvec_s *GizmoPickup_GetPos(GIZMO *gizmo);

extern "C" void GizmoPickups_PostLoad(void *a, void *b);
i32 gizmopickup_typeid = -1;

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" i32 GizmoPickups_Load(void *world_ptr, void *unused);

ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id) {
    static char *name = "GizmoPickup";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZMOPICKUPPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizmoPickups_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizmoPickups_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizmoPickups_Update;
    addtype.fns.draw_fn = GizmoPickups_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoPickup_GetGizmoName;
    addtype.fns.get_output_fn = GizmoPickup_GetOutput;
    addtype.fns.get_output_name_fn = GizmoPickup_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizmoPickup_GetNumOutputs;
    addtype.fns.activate_fn = GizmoPickup_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = GizmoPickup_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizmoPickup_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizmoPickups_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizmoPickups_ClearProgress;
    addtype.fns.store_progress_fn = GizmoPickups_StoreProgress;
    addtype.fns.reset_fn = GizmoPickups_Reset;
    addtype.fns.reserve_buffer_space_fn = GizmoPickups_ReserveBufferSpace;
    addtype.fns.load_fn = GizmoPickups_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizmoPickups_PostLoad;
    addtype.fns.add_level_sfx_fn = NULL;
    gizmopickup_typeid = type_id;
    return &addtype;
}
