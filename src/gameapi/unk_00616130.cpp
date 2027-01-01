// gameapi/unk_00616130.cpp: ported from lb1.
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
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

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
    u8 pad0[0x128 - 0x0];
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

struct Unk633ef0Type { // GIZMOPICKUPTYPE_s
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

i32 Missions_PickupsOff(MISSIONSYS_s *ms);
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 VehicleArea;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;
    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;
    NUVEC shaken_right;
    NUVEC shaken_up;
    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

extern GAMECAMERA_s *GameCam;
void PickupSetRotationX(f32 *matrix, i32 angle);
extern f32 AreaPickupScale;
void ResetShadowMapRendering(void);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void EnableShadowMapRendering(i32 enable);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);

struct Unk633ef0Level {
    u8 pad0[0xa9];
    u8 intensity; // 0xa9
};

// from lb1 gameapi/unk_006334f0.cpp
static void FUN_006161e0(Unk_WorldInfo5220Entry *pickup, WORLDINFO_s *world, i32 count) {
    i32 index;
    i32 model_index;
    Unk633ef0Type *type;
    f32 matrix[16];
    nuvec_s shadow_position;
    nuvec_s scale;
    f32 draw_distance;
    f32 maximum_distance_squared;
    f32 shadow_distance_squared;
    f32 dx;
    f32 dz;
    f32 distance_squared;
    f32 factor;
    if (pickup == NULL || Missions_PickupsOff((MISSIONSYS_s *)MissionSys)) {
        return;
    }
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    draw_distance = world->p5220->draw_distance;
    if (VehicleArea != 0 && draw_distance < 100.0) {
        draw_distance = 100.0f;
    }
    maximum_distance_squared = draw_distance * draw_distance;
    shadow_distance_squared = (f32)((draw_distance * 0.5) * (draw_distance * 0.5));
    for (index = 0; index < count; ++index, ++pickup) {
        if (!(pickup->state & 1)) {
            continue;
        }
        pickup->state &= ~0x10;
        if (!pickup->visible || pickup->collected || !(pickup->state & 0x20) ||
            ((i8)pickup->b24 >= 0 && world->p2ad8[(i8)pickup->b24] == 0)) {
            continue;
        }
        if ((pickup->state & 0x40) && GizmoPickupSys->type_c != -1) {
            type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_c];
        } else if ((pickup->state & 0x100) && GizmoPickupSys->type_e != -1) {
            type = &((Unk633ef0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_e];
        } else {
            type = &((Unk633ef0Type *)GizmoPickupSys->types)[pickup->type_index];
        }
        if (type->disabled != 0) {
            continue;
        }
        dx = pickup->position.x - *(f32 *)((u8 *)GameCam + 0x11c);
        dz = pickup->position.z - *(f32 *)((u8 *)GameCam + 0x124);
        distance_squared = dx * dx + dz * dz;
        if (distance_squared > maximum_distance_squared) {
            continue;
        }
        model_index = type->first_model_id + pickup->b16;
        if (world->lev_objs[model_index].active != 0) {
            if (type->flags & 1) {
                PickupSetRotationX(matrix, (i32)(NuSinApprox(pickup->s26 * 2) * 1820.0));
                NuMtxRotateYInline(matrix, pickup->s26);
                NuMtxTranslate((numtx_s *)matrix, &pickup->position);
            } else if (type->flags & 2) {
                NuMtxSetRotationYInline(matrix, pickup->s26);
                NuMtxTranslate((numtx_s *)matrix, &pickup->position);
            } else {
                NuMtxSetTranslation((numtx_s *)matrix, &pickup->position);
            }
            if (AreaPickupScale != 1.0f) {
                NuMtxPreScaleU((numtx_s *)matrix, AreaPickupScale);
            }
            if (pickup->b15 & 8) {
                ResetShadowMapRendering();
            }
            ((Unk633ef0Bits *)&pickup->state)->drawn = NuSpecialDrawAt(&world->lev_objs[model_index].special, (numtx_s *)matrix) != 0;
            if ((pickup->state & 0x10) && (type->overlay_model_id != -1 || type->overlay_model_id2 != -1)) {
                ResetShadowMapRendering();
                scale.x = scale.y = scale.z = AreaPickupScale;
                if (world->lev_objs[type->overlay_model_id].active != 0) {
                    NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
                    NuMtxRotateZInline(matrix, -(i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
                    NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
                    NuMtxTranslate((numtx_s *)matrix, &pickup->position);
                    NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id].special, (numtx_s *)matrix);
                }
                if (world->lev_objs[type->overlay_model_id2].active != 0) {
                    NuMtxSetScale((numtx_s *)matrix, (nuvec_s *)&scale);
                    NuMtxRotateZInline(matrix, (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
                    NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
                    NuMtxTranslate((numtx_s *)matrix, &pickup->position);
                    NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id2].special, (numtx_s *)matrix);
                }
                EnableShadowMapRendering(0);
            }
            if (pickup->b15 & 8) {
                EnableShadowMapRendering(0);
            }
        }
        if (VehicleArea == 0 && pickup->shadow_y != 2000000.0 && distance_squared < shadow_distance_squared) {
            shadow_position.x = pickup->position.x;
            shadow_position.y = pickup->shadow_y + 0.005f;
            shadow_position.z = pickup->position.z;
            factor = 1.0f - distance_squared / shadow_distance_squared;
            FUN_006f5710((nuvec_s *)&shadow_position, type->shadow_radius_x,
                         (i32)(factor * ((Unk633ef0Level *)world->current_level)->intensity), pickup->rot_x, 0, pickup->rot_z);
        }
    }
}

void Unk_InlineUser_006161e0(Unk_WorldInfo5220Entry *pickup, WORLDINFO_s *world, i32 count) {
    FUN_006161e0(pickup, world, count);
}

static i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return (u16)world->current_level->max_pickups;
    }
    return 0;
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

void GizmoPickups_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);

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

struct ItemTable {
    char *items;
    i32 count;
};
struct SuitRouteRecord;

struct SuitRouteList {
    SuitRouteRecord *items;
    i32 count;
};

extern SuitRouteList *g_itemTable;
extern i32 CharIDFromName(char *name);

// from lb1 gameapi/unk_006410f0.cpp
void Unk_InitItemTable(char *items, i32 count) {
    if (items != 0 && count >= 1) {
        ((ItemTable *)g_itemTable)->items = items;
        ((ItemTable *)g_itemTable)->count = count;
        if (((ItemTable *)g_itemTable)->count > 0x20) {
            ((ItemTable *)g_itemTable)->count = 0x20;
        }
        for (i32 i = 0; i < ((ItemTable *)g_itemTable)->count; i++) {
            char *it = ((ItemTable *)g_itemTable)->items + i * 0x44;
            *(u8 *)(((ItemTable *)g_itemTable)->items + i * 0x44 + 0x42) = (u8)i;
            *(i16 *)(((ItemTable *)g_itemTable)->items + i * 0x44 + 0x40) =
                (i16)CharIDFromName(*(char **)(((ItemTable *)g_itemTable)->items + i * 0x44));
        }
    }
}

struct SuitRouteRecord;

extern SuitRouteList *g_itemTable;

// from lb1 gameapi/unk_006410f0.cpp
i32 Unk_FindItemIndex(char *item) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 count = t->count;
    i32 i = 0;
    char *p;
    if (count > 0) {
        p = t->items;
        do {
            if (p == item) {
                return i;
            }
            i++;
            p += 0x44;
        } while (i < count);
    }
    return -1;
}

// from lb1 gameapi/unk_006410f0.cpp
char *Unk_FindItemByByte19(char key) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 count = t->count;
    i32 i = 0;
    char *p;
    if (count > 0) {
        char *items = t->items;
        p = items + 0x11;
        do {
            if (*p == key) {
                return items + i * 0x44;
            }
            i++;
            p += 0x44;
        } while (i < count);
    }
    return 0;
}

// from lb1 gameapi/unk_006410f0.cpp
char *Unk_FindItemByIds(i32 id) {
    ItemTable *t = (ItemTable *)g_itemTable;
    i32 i;
    i32 count = t->count;
    char *items;
    char *p;
    i = 0;
    if (count > 0) {
        items = t->items;
        p = items + 0x40;
        do {
            if (*(i16 *)p == id) {
                return items + i * 0x44;
            }
            i++;
            p += 0x44;
        } while (i < count);
    }
    return 0;
}
