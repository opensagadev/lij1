// gameapi/unk_005f70c0.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nuplane.h"

typedef struct DOORSPLINE_s {
    i16 length; // 0x00
    u16 pad2;
    u32 pad4;
    nuvec_s *pts; // 0x08
} DOORSPLINE_s;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    DOORSPLINE_s *spline;          // 0xa0
    nuvec_s point0;                // 0xa4
    nuvec_s point1;                // 0xb0
    nuvec_s opposite_midpoint;     // 0xbc
    nuvec_s point3;                // 0xc8
    nuvec_s pos;                   // 0xd4
    f32 radius;                    // 0xe0
    nuvec_s normal;                // 0xe4
    i16 level;                     // 0xf0
    i16 level_f2;                  // 0xf2
    i16 freeplay_level;            // 0xf4
    u8 teleport_in;                // 0xf6, 0 = "air"
    u8 teleport_out;               // 0xf7, 0 = "air"
    i8 next_sock;                  // 0xf8
    u8 flags;                      // 0xf9
    i8 vehicle;                    // 0xfa
    u8 active;                     // 0xfb
    DOORSPLINE_s *camera_spline;   // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

typedef struct WORLDINFO_s {
    u8 pad0[0x104 - 0x0];
    VARIPTR buf104; // 0x104
    u8 pad108[0x120 - 0x108];
    i32 level_idx; // 0x120
    i32 area_idx;  // 0x124
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad134[0x140 - 0x134];
    struct nugscn_s *scn140; // 0x140
    u8 pad144[0x2ac0 - 0x144];
    void *cutscene_sys; // 0x2ac0
    u8 pad2ac4[0x2ad8 - 0x2ac4];
    struct GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2bc4 - 0x2adc];
    struct AISYS_s *aisys; // 0x2bc4
    u8 pad2bc8[0x4774 - 0x2bc8];
    DOOR_s *doors;      // 0x4774
    i32 door_count;     // 0x4778
    DOOR_s *start_door; // 0x477c
} WORLDINFO_s;

#define DOOR_FLAG_USE_AS_START 0x8
DOOR_s *LastDoorPointer;
struct GameObject_s;
extern WORLDINFO_s *WORLD;
char DoorExitName[64];
i32 Door_Start;

extern PLAYERSTARTENTRY PlayerStart[8];

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/menu_unk.h"

extern "C" i32 StartDoorPositions(void);

// Partial view of a player/NPC object; only the fields this file touches.
struct GameObject_s {
    u8 pad0[0x58];
    i16 angle58; // 0x58
    i16 angle5a; // 0x5a
    nuvec_s pos; // 0x5c
    f32 vel_x;   // 0x68
    f32 vel_y;   // 0x6c
    f32 vel_z;   // 0x70
    u8 pad74[0x8c - 0x74];
    nuvec_s start_pos; // 0x8c
    u8 pad98[0xa8 - 0x98];
    f32 origin_scale; // 0xa8
    u8 padac[0x1f8 - 0xac];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    f32 move_x;   // 0x200
    f32 move_y;   // 0x204
    f32 move_z;   // 0x208
    u8 pad20c[0x246 - 0x20c];
    i16 angle246; // 0x246
    u8 pad248[5];
    u8 b24d; // 0x24d
    u8 pad24e[9];
    u8 b257; // 0x257
    u8 pad258[0x290 - 0x258];
    u8 packet[1]; // 0x290
    u8 pad291[0x3dc - 0x291];
    nuvec_s pos3dc; // 0x3dc
    u8 pad3e8[0x9c5 - 0x3e8];
    char character_context;
    u8 pad9c6[0x9db - 0x9c6];
    i8 context; // 0x9db
    u8 pad9dc[0x1298 - 0x9dc];
    u8 jump_variant_state;
    u8 pad1299[0x129e - 0x1299];
    u8 shield_state;
    u8 pad129f[0x131c - 0x129f];
    u8 b131c; // 0x131c
    u8 pad131d[5];
    u8 b1322; // 0x1322
    u8 pad1323[0x137c - 0x1323];
    u32 flags137c;
    u8 pad1380[0x1418 - 0x1380];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1488 - 0x141c];
    f32 bottom1488;
    f32 top148c;
    u8 pad1490[0x1524 - 0x1490];
    f32 bottom; // 0x1524
    f32 top;    // 0x1528
};

struct AREADATA_s {
    u8 pad0[0x7c];
    u8 flags7c; // 0x7c
};
struct AISYS_s;

typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);
extern DOOR_s *Door_Last;

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object);

void Doors_SetLastDoor(DOOR_s *door) {
    if (door != NULL && door != LastDoorPointer) {
        NuStrCpy(DoorExitName, door->name);
        StartDoorPositions();
        LastDoorPointer = door;
        Door_Last = door;
    }
}

struct HIDOORLEVEL_s {
    u8 pad0[0x64 - 0x0];
    u32 flags; // 0x64
    u8 pad68[0xab - 0x68];
    i8 area_index; // 0xab
};

extern i32 g_unk00933c08;
struct HIDOORLEVEL_s;
extern LEVELDATA *NewLData;
extern i32 g_unk00933cc0;
extern i32 g_unk00933cc4;
extern GameObject_s *Player[8];
struct MISSIONDATA_s;
typedef struct MISSIONDATA_s MISSIONDATA;
struct MISSIONSYS_s;
typedef struct MISSIONSYS_s MISSIONSYS;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);

// from lb1 nu2api/numath/nuinline_scalar_unk.h
static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern "C" i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane);
extern DoorCheckCallback g_unklb1x00aca074;
void FUN_005f7430(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object, i32 mode);

// from lb1 nu2api/numath/nutrig_unk.h
static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

// from lb1 gameapi/doors_unk.cpp
void Doors_Check(WORLDINFO_s *world, GameObject_s *object) {
    DOOR_s *door;
    NUVEC previous;
    NUVEC current;
    NUVEC previous_offset;
    NUVEC current_offset;
    NUVEC intersection;
    NUVEC block_normal;
    f32 centre_height;
    f32 previous_distance;
    f32 current_distance;
    f32 ratio;
    i32 index;
    i32 direction;
    i32 two_players;
    if ((*(char *)&object->b257) != 0 || (g_unk00933c08 != -1 && object->character_context == g_unk00933c08) || NewLData != NULL ||
        (g_unk00933cc0 != -1 && object->character_context == g_unk00933cc0) ||
        (g_unk00933cc4 != -1 && object->character_context == g_unk00933cc4)) {
        return;
    }
    door = WORLD->doors;
    if (door == NULL || (object->flags1f8 & 0x40000) != 0) {
        return;
    }
    two_players = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 && Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
    centre_height = (object->bottom1488 + object->top148c) * object->origin_scale * 0.5;
    previous.x = object->start_pos.x;
    previous.y = object->start_pos.y + centre_height;
    previous.z = object->start_pos.z;
    current.x = object->pos.x;
    current.y = object->pos.y + centre_height;
    current.z = object->pos.z;
    for (index = 0; index < WORLD->door_count; ++index, ++door) {
        if ((door->flags & 4) != 0 || door->active != 0) {
            continue;
        }
        if (Mission_Active(NULL) != NULL && door->level != world->level_idx) {
            continue;
        }
        NuVecSub(&previous_offset, &previous, &door->pos);
        NuVecSub(&current_offset, &current, &door->pos);
        previous_distance = NuVecDot(&door->normal, &previous_offset);
        current_distance = NuVecDot(&door->normal, &current_offset);
        if (previous_distance < 0.0f && current_distance >= 0.0f) {
            direction = 1;
        } else if ((door->flags & 1) == 0 && previous_distance >= 0.0f && current_distance < 0.0f) {
            direction = 2;
        } else {
            continue;
        }
        previous_distance = NuFabs(previous_distance);
        current_distance = NuFabs(current_distance);
        ratio = previous_distance / (current_distance + previous_distance);
        intersection.x = previous.x + (current.x - previous.x) * ratio;
        intersection.y = previous.y + (current.y - previous.y) * ratio;
        intersection.z = previous.z + (current.z - previous.z) * ratio;
        if (NuPtInPoly(&intersection, &door->point0, &door->point1, &door->point3, &door->plane) == 0 &&
            NuPtInPoly(&intersection, &door->point1, &door->opposite_midpoint, &door->point3, &door->plane) == 0) {
            continue;
        }
        if ((object->flags1fc & 0x80) != 0 || ((door->flags & 0x20) != 0 && ((door->flags & 0x10) == 0 || two_players))) {
            i32 blocked = 0;
            if (g_unklb1x00aca074 != NULL) {
                blocked = g_unklb1x00aca074(world, door, object);
            }
            if (!blocked) {
                FUN_005f7430(world, door, object, 1);
                return;
            }
        }
        if (!(NuFabs(door->normal.y) < NuSinApprox(0x1555))) {
            return;
        }
        object->pos = object->start_pos;
        block_normal = door->normal;
        if (direction == 2) {
            NuVecRotateY(&block_normal, &block_normal, 0x8000);
        }
        (*(struct nuvec_s *)&object->move_x).x = (*(struct nuvec_s *)&object->move_x).x - block_normal.x * 10.0;
        (*(struct nuvec_s *)&object->move_x).z = (*(struct nuvec_s *)&object->move_x).z - block_normal.z * 10.0;
        return;
    }
}

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

void FUN_005f7d30(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

// from lb1 gameapi/unk_005d4570.cpp
void Text_ExpandAllButtonStrings(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

extern "C" i32 Text_ExpandButtonString(char *input, char *output);

struct nugspline_s;

i32 Door_GetMaxGizmos(void *door) {
    WORLDINFO_s *world = (WORLDINFO_s *)door;
    return world != NULL ? world->current_level->max_doors : 0;
}

i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name, char *result, i32 result_size);
extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/doors_unk.cpp
void Door_AddGizmos(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->doors != NULL) {
        for (i32 i = 0; i < world->door_count; i++) {
            GizmoGetUniqueName(world->gizmo_sys, "Door_", world->doors[i].name, &world->doors[i].name[0x40], 0x40);
            AddGizmo(gizmo_sys, type_id, NULL, &world->doors[i]);
        }
    }
}

char *Door_GetGizmoName(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return &door->name[0x40];
}

i32 Door_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    return door->active == 0;
}

i32 Door_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

char *Door_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

void Door_Activate(GIZMO *gizmo, i32 value) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    DOOR_s *door = (DOOR_s *)gizmo->object;
    door->active = value == 0;
}

i8 door_gizmotype_id = -1;

// from lb1 gameapi/doors_unk.cpp
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Door";
    addtype.prefix = "";
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = Door_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Door_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Door_GetGizmoName;
    addtype.fns.get_output_fn = Door_GetOutput;
    addtype.fns.get_output_name_fn = Door_GetOutputName;
    addtype.fns.get_num_outputs_fn = Door_GetNumOutputs;
    addtype.fns.activate_fn = Door_Activate;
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
    door_gizmotype_id = type_id;
    return &addtype;
}

// Partial view of a menu; only the fields this file touches.
struct MENU_s {
    u8 pad0[0xa];
    i16 selected_row; // 0x0a
    u8 pad0c[2];
    i16 first_row; // 0x0e
    u8 pad10[2];
    i16 last_row; // 0x12
    u8 pad14[0x64 - 0x14];
    i32 confirm; // 0x64
    i32 cancel;  // 0x68
    u8 pad6c[0x90 - 0x6c];
    f32 scale; // 0x90
    u8 pad94[4];
    f32 y; // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 row_step; // 0xa4
};

extern f32 g_unk00936110;
extern "C" f32 MENUDY;
extern "C" f32 dme_sy;
extern "C" LEVELDATA *LDataList;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

// from lb1 gameapi/doors_unk.cpp
void MenuDrawGotoDoor(MENU_s *menu) {
    char text[0x80];
    i32 i;
    menu->scale = g_unk00936110;
    menu->row_step = (menu->last_row - menu->first_row) * MENUDY * menu->scale * 0.5;
    menu->y = -menu->selected_row * MENUDY * menu->scale;
    for (i = 0; i < WORLD->door_count; i++) {
        dme_sy = menu->scale;
        NuStrCpy(text, WORLD->doors[i].name);
        if ((u16)WORLD->doors[i].level != 0xffff && WORLD->doors[i].level != WORLD->level_idx) {
            NuStrCat(text, "~2 >>> ~0");
            NuStrCat(text, LDataList[WORLD->doors[i].level].name);
        }
        GameDrawMenuEntry((struct menu_s *)menu, text);
    }
}

typedef struct nugspline_s { // size 0xc
    i16 length;              // 0x0
    i16 pt_size;             // 0x2
    char *name;              // 0x4
    NUVEC *pts;              // 0x8
} NUGSPLINE;

struct HIDOORLEVEL_s;

extern GameObject_s *Player[8];
extern LEVELDATA *NewLData;
struct AIPACKET_s;
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj, struct AIPACKET_s *packet, i32 checks, i32 ground);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
int qrand(void);
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 FUN_005fd4f0(i32 *key);
extern i32 g_unk00accd5c;
struct CUTINFO_s;
struct cutsys_s;
void *NewCutScene(CUTINFO_s *info, struct cutsys_s *system, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern void *g_unk00ace90c;
extern "C" void NewGameMode(void);
i32 Door_DestinationLevel(DOOR_s *door);
extern i32 FreePlay;
extern "C" LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
extern i32 ChallengeMode;

struct PLAYERPROGRESS_s {
    i32 coins;          // 0x00
    u16 helmet;         // 0x04
    u8 active;          // 0x06
    u8 weapon_out;      // 0x07
    u8 hitpoints;       // 0x08
    u8 saved_hitpoints; // 0x09
    u8 jump_variant;    // 0x0a
    u8 padb;            // 0x0b
    f32 powerup_time;   // 0x0c
    i32 attract_count;  // 0x10
};
typedef struct PLAYERPROGRESS_s PLAYERPROGRESS;
extern PLAYERPROGRESS PlayerProgress[8];
extern i32 g_unk00acce00;
extern i32 Door_NextSock;
void Door_SetCutCam(DOOR_s *door);
extern u32 ResetBits;
void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door, HIDOORLEVEL_s **level);
extern i32 g_unk00accd60;
extern DoorCallback g_unk00acce14;

// from lb1 gameapi/doors_unk.cpp
void FUN_005f7430(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object, i32 mode) {
    HIDOORLEVEL_s *level;
    void *cutscene;
    i32 dest;
    i32 i;

    if (door->flags & 0x10) {
        if (Player[0] == NULL || !(Player[0]->flags1fc & 0x80) || Player[1] == NULL || !(Player[1]->flags1fc & 0x80)) {
            return;
        }
    }
    if ((*(HIDOORLEVEL_s **)&NewLData) != NULL) {
        return;
    }
    if ((u16)door->level != 0xffff) {
        if (object != NULL && door->level == world->level_idx && (door->flags & 0x20) &&
            ((struct nugspline_s *)door->spline)->length >= 6) {
            nuvec_s *pts = ((struct nugspline_s *)door->spline)->pts;
            object->pos = ((struct nugspline_s *)door->spline)->pts[4];
            (*(struct nuvec_s *)&object->vel_x).z = (*(struct nuvec_s *)&object->vel_x).x = 0.0f;
            if (door->teleport_out == 1) {
                (*(u16 *)&object->angle5a) = (*(u16 *)&object->angle58) = (*(u16 *)&object->angle246) =
                    NuAtan2D(pts[5].x - pts[4].x, pts[5].z - pts[4].z);
                Player_ClearContext(object, 1);
                Player_ResetContexts(object);
                SetObjOnSurface(object, 0);
            } else {
                (*(u16 *)&object->angle5a) = (*(u16 *)&object->angle58) = (*(u16 *)&object->angle246) = qrand();
                (*(struct nuvec_s *)&object->vel_x).y = 0.0f;
                (*(i8 *)&object->b24d) = 0;
            }
            return;
        }
        NuStrCpy(DoorExitName, door->name);
        cutscene = NULL;
        if (door->cutscene != NULL && FUN_005fd4f0((i32 *)door->cutscene) == 0) {
            cutscene = door->cutscene;
        } else {
            g_unk00accd5c = 0;
        }
        if (cutscene != NULL) {
            if (g_unk00accd5c != 0) {
                ((void *(*)(void *, void *, char *, i32))NewCutScene)(
                    cutscene, ((struct cutsys_s *)WorldInfo_CurrentlyActive()->cutscene_sys), NULL, 0);
            } else {
                g_unk00ace90c = cutscene;
                StartDoorPositions();
                NewGameMode();
            }
            goto done;
        }
        dest = Door_DestinationLevel(door);
        if (dest != world->level_idx) {
            (*(HIDOORLEVEL_s **)&NewLData) = (HIDOORLEVEL_s *)&LDataList[dest];
            if (FreePlay != 0 && ((*(HIDOORLEVEL_s **)&NewLData)->flags & 0x80)) {
                (*(HIDOORLEVEL_s **)&NewLData) = (HIDOORLEVEL_s *)Area_FindStatusLevel(WORLD->area, NULL);
                if ((*(HIDOORLEVEL_s **)&NewLData) != NULL) {
                    if (ChallengeMode != 0) {
                        ChallengeMode = 4;
                    }
                } else {
                    (*(HIDOORLEVEL_s **)&NewLData) = (HIDOORLEVEL_s *)&LDataList[dest];
                }
            }
        } else {
            StartDoorPositions();
            NewGameMode();
            for (i = 0; i < 8; i++) {
                if (Player[i] != NULL) {
                    PlayerProgress[i].jump_variant = Player[i]->jump_variant_state == 1;
                    PlayerProgress[i].saved_hitpoints = (*(char *)&Player[i]->b257) ? 4 : Player[i]->shield_state;
                }
            }
            g_unk00acce00 = 1;
        }
    done:
        Door_NextSock = door->next_sock;
        Door_SetCutCam(door);
    }
    ResetBits |= 8;
    level = (*(HIDOORLEVEL_s **)&NewLData);
    if (level != NULL && (void *)level != (void *)world->current_level) {
        if (world->area != NULL && ((*(u32 *)&world->area->flags7c) & 0x40) && !(level->flags & 0x1000000)) {
            Hub_ActivateDoorMenu(world, door, (HIDOORLEVEL_s **)&NewLData);
        } else if (level->area_index == world->area_idx) {
            g_unk00accd60 = 1;
        }
    }
    Door_Last = door;
    if (g_unk00acce14 != NULL) {
        g_unk00acce14(world, door);
    }
}

#define MINICAM_COMMAND_SPLINE 17

#define MINICAM_COMMAND_ROLL_RATE 15

#define MINICAM_COMMAND_YAW_RATE 14

#define MINICAM_COMMAND_PITCH_RATE 13

#define MINICAM_COMMAND_POSITION 16

#define MINICAM_COMMAND_ROLL 12

#define MINICAM_COMMAND_YAW 11

#define MINICAM_COMMAND_PITCH 10

#define MINICAM_COMMAND_DISTANCE 9

#define MINICAM_COMMAND_FOCUS 8

#define MINICAM_COMMAND_HOLD 5

#define MINICAM_COMMAND_BLEND 4

#define MINICAM_COMMAND_END_TIME 3

#define MINICAM_COMMAND_START 1 /* blend in */

#define MINICAM_COMMAND_EASING 7

#define MINICAM_COMMAND_MODE 6

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h

#define MINICAM_MODE_SPLINE 2

#define MINICAM_MODE_STATIC 1

#define MINICAM_MODE_FOLLOW 0

#include <string.h>
