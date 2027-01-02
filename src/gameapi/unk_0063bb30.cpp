// gameapi/unk_0063bb30.cpp: ported from lb1.
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizSpecial file (saga
// legoapi/gizmos/trigger/gizspecial.cpp, GizSpecial_GetMaxGizmos ..
// GizSpecial_RegisterGizmo 0x6631c0).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    char gizSpec_prefix[8] = "qaz_";
    i32 gizspecial_gizmotype_id = -1;
}

typedef struct GIZSPECIAL_s {
    char name[0x20];    // 0x00
    void *anim_set;     // 0x20
    u8 is_reversed : 1; // 0x24
    u8 is_active : 1;   // 0x24 bit 1
    u8 pad25[3];
} GIZSPECIAL;

extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *anim_set);

extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *anim_set, f32 speed, i32 a);

i32 GameAnimSet_Stop(GAMEANIMSET_s *anim_set);

extern "C" void GameAnimSet_SetVisibility(GAMEANIMSET_s *anim_set, i32 visible);

i32 GizSpecial_GetMaxGizmos(void *special) {
    WORLDINFO_s *world = (WORLDINFO_s *)special;
    return world->current_level->max_gizspecials;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

typedef struct GIZSPECIALSYS_s {
    GIZSPECIAL *specials; // 0x00
    i32 count;            // 0x04
    void *pool;           // 0x08
} GIZSPECIALSYS;

// from lb1 gameapi/unk_00662a10.cpp
void GizSpecial_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        for (i32 i = 0; i < world->giz_special_sys->count; i++) {
            if (NuStrLen(world->giz_special_sys->specials[i].name) != 0) {
                AddGizmo(gizmo_sys, type_id, NULL, &world->giz_special_sys->specials[i]);
            }
        }
    }
}

extern "C" WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
i32 NuStrNCat(char *dst, const char *src, i32 n);
extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);
GAMEANIMOBJ *GameAnimSet_AddObject(GAMEANIMSET *set, nuhspecial_s *sp, f32 start, f32 end, i32 append, i32 update_range);

// from lb1 gameapi/unk_00662a10.cpp
GIZMO_s *createGizSpecial(void *unused, char *name) {
    WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
    nuhspecial_s special;
    char gizmo_name[0x20];
    if (world != NULL && name != NULL) {
        NuSpecialFind(world->scn140, &special, name, 0);
        NuStrCpy(gizmo_name, gizSpec_prefix);
        NuStrNCat(gizmo_name, name, 0x20 - NuStrLen(gizSpec_prefix));
        if (NuSpecialExistsFn(&special)) {
            GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, gizspecial_gizmotype_id, gizmo_name);
            if (gizmo != NULL) {
                return gizmo;
            }
            if (world->giz_special_sys->count < world->current_level->max_gizspecials) {
                GIZSPECIAL *entry = &world->giz_special_sys->specials[world->giz_special_sys->count];
                GameAnimSet_AddObject((GAMEANIMSET_s *)entry->anim_set, &special, 1.0f, 1e9f, 0, 1);
                world->giz_special_sys->count++;
                NuStrCpy(entry->name, gizSpec_prefix);
                NuStrNCat(entry->name, name, 0x20 - NuStrLen(gizSpec_prefix));
                return AddGizmo(world->gizmoSys2b0c, gizspecial_gizmotype_id, NULL, entry);
            }
        }
    }
    return NULL;
}

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

char *GizSpecial_GetName(GIZSPECIAL *special) {
    return special->name;
}

// from lb1 gameapi/unk_00662a10.cpp
GIZSPECIAL *GizSpecial_FindByName(char *name, WORLDINFO_s *world) {
    i32 index;
    for (index = 0; index < world->giz_special_sys->count; ++index) {
        if (NuStrICmp(GizSpecial_GetName(&world->giz_special_sys->specials[index]), name) == 0) {
            return &world->giz_special_sys->specials[index];
        }
    }
    return NULL;
}

char *GizSpecial_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL) {
        return GizSpecial_GetName((GIZSPECIAL *)gizmo->object);
    }
    return NULL;
}

void GameAnimSet_EvaluateState(GAMEANIMSET *set);

i32 GizSpecial_GetOutput(GIZMO *gizmo, i32 output, i32 query) {
    if (gizmo != NULL) {
        GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
        if (special != NULL) {
            GAMEANIMSET *set = (GAMEANIMSET *)special->anim_set;
            if (set->object_count && NuSpecialExistsFn(&set->objects->special) && (special->is_active || query != 0)) {
                if (!(((GAMEANIMSET *)special->anim_set)->flags_low & 4)) {
                    GameAnimSet_EvaluateState((GAMEANIMSET *)special->anim_set);
                }
                switch (output) {
                    case 0:
                        return ((GAMEANIMSET *)special->anim_set)->state == 2;
                    case 1:
                        return ((GAMEANIMSET *)special->anim_set)->state != 0;
                }
            }
        }
    }
    return 0;
}

char *GizSpecial_GetOutputName(GIZMO *gizmo, i32 output_index) {
    switch (output_index) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
    }
    return NULL;
}

i32 GizSpecial_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

void GizSpecial_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
    if (special == NULL) {
        return;
    }
    if (active != 0) {
        GameAnimSet_JumpToStart((GAMEANIMSET_s *)special->anim_set);
        GameAnimSet_Play((GAMEANIMSET_s *)special->anim_set, 1.0f, 1);
        special->is_active = 1;
        return;
    }
    GameAnimSet_Stop((GAMEANIMSET_s *)special->anim_set);
    special->is_active = 0;
}

i32 GizSpecial_ActivateRev(GIZMO *gizmo, i32 reversed, i32 test_only) {
    if (gizmo == NULL) {
        return 0;
    }
    GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
    if (special == NULL) {
        return 0;
    }
    if ((test_only & 1) != 0) {
        return special->is_reversed != reversed;
    }
    if (reversed != 0) {
        GameAnimSet_Play((GAMEANIMSET_s *)special->anim_set, -1.0f, 1);
        special->is_reversed = 1;
        return 1;
    }
    GameAnimSet_Play((GAMEANIMSET_s *)special->anim_set, 1.0f, 1);
    special->is_reversed = 0;
    return 1;
}

void GizSpecial_SetVisibility(GIZMO *gizmo, i32 visibility) {
    if (gizmo != NULL) {
        GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
        if (special != NULL) {
            GameAnimSet_SetVisibility((GAMEANIMSET_s *)special->anim_set, visibility);
        }
    }
}

extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

nuvec_s *GizSpecial_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL) {
        GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
        if (special != NULL && ((GAMEANIMSET *)special->anim_set)->object_count &&
            NuSpecialExistsFn(&((GAMEANIMSET *)special->anim_set)->objects->special)) {
            return NuSpecialGetPos(&((GAMEANIMSET *)special->anim_set)->objects->special);
        }
        return NULL;
    }
    return NULL;
}
