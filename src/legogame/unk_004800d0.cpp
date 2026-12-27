// legogame/unk_004800d0.cpp: ported from lb1 (tools/mapping/port.py).

#include <math.h>
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include <stddef.h>
#include <string.h>

// The rest of this TU is the Mac's GizBombGen file (saga
// legoapi/gizmos/traps/gizbombgen.cpp, Gizbombgen_ReadAnimSetData ..
// GizBombGen_RegisterGizmo 0x485e90); callbacks named by their
// RegisterGizmo slot.

#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

typedef struct GIZBOMBGEN_s {
    char name[0x10];    // 0x00
    nuvec_s position;   // 0x10
    nuvec_s v1c;        // 0x1c, position at the last reset
    void *anim_set;     // 0x28
    i32 interval;       // 0x2c
    GameObject_s *bomb; // 0x30
    f32 f34;            // 0x34
    u8 pad38[0x3a - 0x38];
    u16 active : 1;  // 0x3a
    u16 visible : 1; // 0x3a bit 1
} GIZBOMBGEN;

typedef struct GIZBOMBGENSYS_s {
    GIZBOMBGEN *bomb_generators; // 0x00
    u16 count;                   // 0x04
    u16 capacity;                // 0x06
    void *anim_object_pool;      // 0x08
    i16 reset : 1;               // 0x0c
    i16 kill_bombs_on_reset : 1; // 0x0c bit 1
    void *progress;              // 0x10
} GIZBOMBGENSYS;

typedef struct GIZBOMBGENPROGRESS_s {
    u32 active_masks[3];  // 0x00
    u32 visible_masks[3]; // 0x0c
} GIZBOMBGENPROGRESS;

typedef struct GIZMOSYS_s GIZMOSYS;
extern i32 g_unk009b5604; // saga: come_from_an_editor

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
struct GAMEANIMSET_s;

void GameAnimSet_SetVisibility(struct GAMEANIMSET_s *set, i32 visible);

i32 GameAnimSet_ResetUnk005e3f70(struct GAMEANIMSET_s *set);

i32 GameAnimSet_Play(struct GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

void GameAnimSet_EvalAnim(struct GAMEANIMSET_s *set);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" i32 EdFileReadInt(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 type, u16 count);

GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *sys);

void GizmoFileReadGameAnimSet(void *anim_set, void *world, void (*read)(void *obj, u8 version), u8 version, char *type, char *name);

// Not paired with a LIJ1 address: the functions here need it.
static void Gizbombgen_ReadAnimSetData(void *obj_ptr, u8 version) {
    GAMEANIMOBJ *obj = (GAMEANIMOBJ *)obj_ptr;
    if (obj != NULL) {
        i16 dummy;
        i16 *data = (i16 *)obj->object_data;
        if (data == NULL) {
            data = &dummy;
        }
        if (version > 1) {
            *data = EdFileReadShort();
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizBombGens_Load(void *world_ptr, void *system_ptr) {
    u8 version = EdFileReadChar();
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
    system->count = EdFileReadShort();
    if (system->count != 0) {
        GIZBOMBGEN *generator = system->bomb_generators;
        for (i32 i = 0; i < system->count; i++, generator++) {
            EdFileRead(generator->name, sizeof(generator->name));
            EdFileReadNuVec(&generator->position);
            generator->interval = EdFileReadInt();
            if (version > 1) {
                generator->f34 = EdFileReadFloat();
            }
            generator->active = 1;
            generator->visible = 1;
            GizmoFileReadGameAnimSet(generator->anim_set, world_ptr, Gizbombgen_ReadAnimSetData, version, "BombGenerator", generator->name);
        }
    }
    return 1;
}

// Not paired with a LIJ1 address: the functions here need it.
void *GizBombGens_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZBOMBGENSYS));
    system->capacity = world->current_level->max_bombgens;
    system->bomb_generators = (GIZBOMBGEN *)GameBufferAlloc(&world->buf104, &world->bufEnd108, system->capacity * sizeof(GIZBOMBGEN));
    system->anim_object_pool =
        GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, world->current_level->max_bombgen_objects);
    for (i32 i = 0; i < system->capacity; i++) {
        system->bomb_generators[i].anim_set =
            GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)system->anim_object_pool, world->game_anim_sys);
    }
    world->giz_bombgen_sys = system;
    return system;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizmoBombGen_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        GIZBOMBGEN *bomb_generator = (GIZBOMBGEN *)gizmo->object;
        bomb_generator->active = active != 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizmoBombGen_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZBOMBGEN *bomb_generator = (GIZBOMBGEN *)gizmo->object;
        GameAnimSet_SetVisibility((GAMEANIMSET_s *)bomb_generator->anim_set, visible);
        bomb_generator->visible = visible != 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static nuvec_s *GizmoBombGen_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &((GIZBOMBGEN *)gizmo->object)->position;
}

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position, i32 frame_selection, i32 include_animated, i32 include_static);

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void Unk_BombGeneratorReset(GIZBOMBGEN *generator, GIZBOMBGENSYS *system) {
    generator->active = 1;
    generator->visible = 1;
    if (generator->anim_set != NULL) {
        GameAnimSet_EvaluateState((GAMEANIMSET_s *)generator->anim_set);
        generator->v1c = generator->position;
        GameAnimSet_GetAveragePos((GAMEANIMSET_s *)generator->anim_set, &generator->v1c, 0, 1, 1);
    }
    if (generator->bomb != NULL && system->kill_bombs_on_reset) {
        KillGameObject(generator->bomb, 4, 0);
    }
    generator->bomb = NULL;
}

// View of WORLDINFO_s reset words.
struct Unk4800d0World {
    u8 pad0[0x118];
    u32 reset_words[2]; // 0x118
};

// Not paired with a LIJ1 address: the functions here need it.
static void GizBombGens_SetResetFlag(void *world_ptr, void *system_ptr, void *progress_ptr) {
    Unk4800d0World *world = (Unk4800d0World *)world_ptr;
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
    system->reset = 1;
    if (g_unk009b5604 != 0) {
        system->kill_bombs_on_reset = 0;
    } else {
        system->kill_bombs_on_reset = world->reset_words[1];
    }
    system->progress = progress_ptr;
}

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
    u8 pad8[0x1d0 - 8];
    f32 max_length; // 0x1d0
};

// View of APICHARACTERSYS_s.
struct Unk485540CharSys {
    u8 pad0[0x1c];
    i16 *playermodelids; // 0x1c
};

extern Unk485540CharSys *apicharsys;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBLAND;
extern i16 id_DRAGBOMBSPACE;
extern GameObject_s *Player[8];
extern void *BombGenerator_PlayerBomb[2];
struct DynPathInfo;
struct DynGroup;
struct nugspline_s;
struct PLAYERITEMTYPE_s;

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position, i32 frame_selection, i32 include_animated, i32 include_static);

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);

GameObject_s *FUN_lb1x00448f80(i32 model, NUVEC *position, i32 angle, char *script_name, DynPathInfo *path_info, DynGroup *group,
                               i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                               struct PLAYERITEMTYPE_s *item);

CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags);
extern i32 netclient;
extern i32 PLAYERCOUNT;
struct CHEAT_s;
extern CHEAT_s g_unklb1x00936f60;
struct APIDEBRISSYS_s;

i32 Cheat_IsOn(CHEAT_s *cheat);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline i32 Unk_DragBombModel() {
    if (apicharsys->playermodelids[id_DRAGBOMBGROUND] != -1) {
        return id_DRAGBOMBGROUND;
    }
    if (apicharsys->playermodelids[id_DRAGBOMBAIR] != -1) {
        return id_DRAGBOMBAIR;
    }
    if (apicharsys->playermodelids[id_DRAGBOMBWATER] != -1) {
        return id_DRAGBOMBWATER;
    }
    if (apicharsys->playermodelids[id_DRAGBOMBLAND] != -1) {
        return id_DRAGBOMBLAND;
    }
    if (apicharsys->playermodelids[id_DRAGBOMBSPACE] != -1) {
        return id_DRAGBOMBSPACE;
    }
    return id_DRAGBOMBGROUND;
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x00485540(GIZBOMBGENSYS *system, GIZBOMBGENPROGRESS *progress) {
    GIZBOMBGEN *generator = system->bomb_generators;
    i32 index;
    i32 shared_bomb;
    for (index = 0; index < system->count; ++index, ++generator) {
        Unk_BombGeneratorReset(generator, system);
        if (progress != NULL && index < 96) {
            i32 word = index / 32;
            u32 mask = 1u << (index & 31);
            generator->visible = (progress->visible_masks[word] & mask) != 0;
            generator->active = (progress->active_masks[word] & mask) != 0;
        }
    }
    shared_bomb = BombGenerator_PlayerBomb[0] != NULL && BombGenerator_PlayerBomb[0] == BombGenerator_PlayerBomb[1];
    for (index = 0; index < 2; ++index) {
        GameObject_s *player;
        CABLE_s *cable;
        GameObject_s *bomb;
        player = Player[index];
        if (player == NULL || (player->b1fc & 0x80) == 0 || BombGenerator_PlayerBomb[index] == NULL || player->cable157c != NULL) {
            continue;
        }
        if (index != 0 && shared_bomb != 0 && Player[0]->cable157c != NULL && Player[0]->cable157c->target != NULL &&
            (Player[0]->cable157c->target->p54->p24->flags144 & 8)) {
            bomb = Player[0]->cable157c->target;
        } else {
            nuvec_s position;
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = -2.0f;
            NuVecRotateY(&position, &position, Player[index]->u246);
            NuVecAdd(&position, &position, &Player[index]->v80);
            i32 model = Unk_DragBombModel();
            if (model == id_DRAGBOMBSPACE) {
                bomb = FUN_lb1x00448f80(model, &position, 0, "dragbombbonus", NULL, NULL, 0, NULL, NULL, 0, 0, NULL);
            } else {
                bomb = FUN_lb1x00448f80(model, &position, 0, "dragbomb", NULL, NULL, 0, NULL, NULL, 0, 0, NULL);
            }
        }
        if (bomb != NULL) {
            Player[index]->cable157c = CreateCable(Player[index], bomb, 0, 0);
            cable = Player[index]->cable157c;
            if (cable != NULL) {
                cable->max_length = 1000000000.0f;
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void Unk_SetAnimSetVisibility(GAMEANIMSET_s *set, i32 visible) {
    GAMEANIMOBJ *obj;
    for (obj = set->objects; obj != NULL; obj = obj->next) {
        if (visible || !(*(i16 *)obj->object_data & 1)) {
            NuSpecialSetVisibility(&obj->special, visible);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline i32 Unk_PlayerNearBombGenerator(GIZBOMBGEN *generator) {
    f32 range = generator->f34 * generator->f34;
    for (i32 i = 0; i < PLAYERCOUNT; i++) {
        GameObject_s *player = Player[i];
        if (player != NULL && (player->flags1fc & 1) && (player->flags1fc & 0x1000) &&
            NuVecXZDistSqr(&generator->v1c, &player->v80, NULL) < range) {
            return 1;
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBombGens_Update(void *world_ptr, void *system_ptr, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
    if (system != NULL) {
        if (system->reset) {
            FUN_lb1x00485540(system, (GIZBOMBGENPROGRESS *)system->progress);
            system->reset = 0;
        }
        GIZBOMBGEN *generator = system->bomb_generators;
        for (i32 i = 0; i < system->count; i++, generator++) {
            if (!generator->visible || !generator->active || generator->anim_set == NULL) {
                continue;
            }
            if (generator->bomb != NULL) {
                Unk_SetAnimSetVisibility((GAMEANIMSET_s *)generator->anim_set, 0);
                if (generator->bomb->b257 != 0 || !(generator->bomb->flags1fc & 0x1000)) {
                    generator->bomb = NULL;
                    GameAnimSet_ResetUnk005e3f70((GAMEANIMSET_s *)generator->anim_set);
                    GameAnimSet_EvalAnim((GAMEANIMSET_s *)generator->anim_set);
                    GameAnimSet_SetVisibility((GAMEANIMSET_s *)generator->anim_set, 1);
                }
            } else {
                if (!(generator->f34 > 0.0f) || Unk_PlayerNearBombGenerator(generator)) {
                    GameAnimSet_Play((GAMEANIMSET_s *)generator->anim_set, 1.0f, 1);
                }
                if (((GAMEANIMSET_s *)generator->anim_set)->state == 2) {
                    nuvec_s position;
                    GameAnimSet_GetAveragePos((GAMEANIMSET_s *)generator->anim_set, &position, 2, 1, 1);
                    if (netclient == 0) {
                        i32 model = Unk_DragBombModel();
                        if (model == id_DRAGBOMBSPACE) {
                            generator->bomb = FUN_lb1x00448f80(model, &position, 0, "dragbombbonus", NULL, NULL, 1, NULL, NULL, 0, 0, NULL);
                        } else {
                            generator->bomb = FUN_lb1x00448f80(model, &position, 0, "dragbomb", NULL, NULL, 1, NULL, NULL, 0, 0, NULL);
                        }
                        if (Cheat_IsOn(&g_unklb1x00936f60)) {
                            AddGameDebris((APIDEBRISSYS_s *)world->p138, 0x40, &position);
                            AddGameDebris((APIDEBRISSYS_s *)world->p138, 0x41, &position);
                        }
                    }
                }
            }
        }
    }
    for (i32 i = 0; i < 2; i++) {
        BombGenerator_PlayerBomb[i] = NULL;
        GameObject_s *player = Player[i];
        if (player != NULL && player->cable157c != NULL && player->cable157c->target != NULL &&
            (player->cable157c->target->p54->p24->flags144 & 8)) {
            BombGenerator_PlayerBomb[i] = player->cable157c->target;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizBombGens_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_bombgens : 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizBombGens_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world, void *system_ptr) {
    GIZBOMBGENSYS *system = (GIZBOMBGENSYS *)system_ptr;
    if (system == NULL) {
        return;
    }
    for (i32 i = 0; i < system->count; i++) {
        if (NuStrLen(system->bomb_generators[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &system->bomb_generators[i]);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static char *GizmoBombGen_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZBOMBGEN *)gizmo->object)->name : NULL;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizmoBombGen_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return ((GIZBOMBGEN *)gizmo->object)->active;
}

// FUNCTION: LEGOINDY 0x00480750
char *GizmoBombGen_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// FUNCTION: LEGOINDY 0x00480760
i32 GizmoBombGen_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00480770
void *GizBombGens_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZBOMBGENPROGRESS));
}

// FUNCTION: LEGOINDY 0x00480790
void GizBombGens_ClearProgress(void *world, void *progress_ptr) {
    GIZBOMBGENPROGRESS *progress = (GIZBOMBGENPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active_masks, 0xff, sizeof(progress->active_masks));
        memset(progress->visible_masks, 0xff, sizeof(progress->visible_masks));
    }
}

void GizBombGens_StoreProgress(void *world, void *system_ptr, void *progress_ptr);

// GLOBAL: LEGOINDY 0x009108e4
i32 bombgen_gizmotype_id = -1;

struct gameobject_s;
struct gameanimset_s;

struct GIZBOMBGEN_s_4807c0 {             // size 0x2c
    char name[16];                       // 0x00
    NUVEC position;                      // 0x10
    struct gameanimset_s *anim_set;      // 0x1c
    i32 interval;                        // 0x20
    struct gameobject_s *generated_bomb; // 0x24
    i16 unknown_28;                      // 0x28

    union { // size 0x2
        u16 flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x2a:0
            u16 visible : 1;         // 0x2a:1
            u16 reserved_flags : 14; // 0x2a:2
        };
    }; // 0x2a
};

struct GIZBOMBGENSYS_s_4807c0 {                  // size 0x14
    struct GIZBOMBGEN_s_4807c0 *bomb_generators; // 0x00
    u16 count;                                   // 0x04
    u16 capacity;                                // 0x06
    void *anim_object_pool;                      // 0x08

    union { // size 0x2
        i16 flags;

        struct {                         // size 0x2
            i16 reset : 1;               // 0x0c:0
            i16 reset_saved : 1;         // 0x0c:1
            i16 reset_flags_unused : 14; // 0x0c:2
        };
    }; // 0x0c

    u16 unknown_0e; // 0x0e
    void *progress; // 0x10
};

// from saga-pc legogame/gizbombgen.cpp
// FUNCTION: LEGOINDY 0x004807c0
extern "C" GIZBOMBGEN_s_4807c0 *GizBombGen_FindByName(GIZBOMBGENSYS_s_4807c0 *system, char *name) {
    GIZBOMBGEN_s_4807c0 *generator = NULL;
    i32 index;
    if (system != NULL && name != NULL) {
        generator = system->bomb_generators;
        for (index = 0; index < system->count; ++index, ++generator) {
            if (NuStrICmp(generator->name, name) == 0) {
                return generator;
            }
        }
    }

    return generator;
}

typedef struct {    // size 0x18
    u32 enabled[3]; // 0x00
    u32 visible[3]; // 0x0c
} BOMB_PROGRESS;

typedef struct {       // size 0x2c
    u8 unused00[0x2a]; // 0x00
    u8 flags;          // 0x2a
    u8 unused2b;       // 0x2b
} BOMB_PROGRESS_RECORD;

typedef struct {                   // size 0x8
    BOMB_PROGRESS_RECORD *records; // 0x0
    u16 count;                     // 0x4
} BOMB_PROGRESS_SYSTEM;

// from saga-pc legogame/gizbombgen.cpp
// FUNCTION: LEGOINDY 0x00480820
void GizBombGens_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
    BOMB_PROGRESS *progress = (BOMB_PROGRESS *)progress_ptr;
    BOMB_PROGRESS_SYSTEM *system = (BOMB_PROGRESS_SYSTEM *)data;
    BOMB_PROGRESS_RECORD *record;
    i32 index;
    i32 word;
    u32 bit;
    if (progress == NULL) {
        return;
    }
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->visible, -1, sizeof(progress->visible));

    record = system->records;
    for (index = 0; index < system->count; ++index, ++record) {
        if (index >= 96) {
            break;
        }
        word = index / 32;
        bit = 1u << (index & 31);
        if (!(record->flags & 2)) {
            progress->visible[word] &= ~bit;
        }
        if (!(record->flags & 1)) {
            progress->enabled[word] &= ~bit;
        }
    }
}

// FUNCTION: LEGOINDY 0x004808c0
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id) {
    static char *name = "BombGenerator";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZBOMBGENPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizBombGens_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizBombGens_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizBombGens_Update;
    addtype.fns.draw_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoBombGen_GetGizmoName;
    addtype.fns.get_output_fn = GizmoBombGen_GetOutput;
    addtype.fns.get_output_name_fn = GizmoBombGen_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizmoBombGen_GetNumOutputs;
    addtype.fns.activate_fn = GizmoBombGen_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = GizmoBombGen_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizmoBombGen_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizBombGens_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizBombGens_ClearProgress;
    addtype.fns.store_progress_fn = GizBombGens_StoreProgress;
    addtype.fns.reset_fn = GizBombGens_SetResetFlag;
    addtype.fns.reserve_buffer_space_fn = GizBombGens_ReserveBufferSpace;
    addtype.fns.load_fn = GizBombGens_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    bombgen_gizmotype_id = type_id;
    return &addtype;
}
