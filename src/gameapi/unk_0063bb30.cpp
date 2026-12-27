// gameapi/unk_0063bb30.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's GizSpecial file (saga
// legoapi/gizmos/trigger/gizspecial.cpp, GizSpecial_GetMaxGizmos ..
// GizSpecial_RegisterGizmo 0x6631c0).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZSPECIAL_s {
    char name[0x20];    // 0x00
    void *anim_set;     // 0x20
    u8 is_reversed : 1; // 0x24
    u8 is_active : 1;   // 0x24 bit 1
    u8 pad25[3];
} GIZSPECIAL;

typedef struct GIZSPECIALSYS_s {
    GIZSPECIAL *specials; // 0x00
    i32 count;            // 0x04
    void *pool;           // 0x08
} GIZSPECIALSYS;

typedef struct GIZSPECIALPROGRESS_s {
    u32 active[8];   // 0x00
    u32 reversed[8]; // 0x20
} GIZSPECIALPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *anim_set);

i32 GameAnimSet_Play(GAMEANIMSET_s *anim_set, f32 speed, i32 a);

i32 GameAnimSet_Stop(GAMEANIMSET_s *anim_set);

void GameAnimSet_SetVisibility(GAMEANIMSET_s *anim_set, i32 visible);

// FUNCTION: LEGOINDY 0x0063bb30
i32 GizSpecial_GetMaxGizmos(void *special) {
    WORLDINFO_s *world = (WORLDINFO_s *)special;
    return world->current_level->max_gizspecials;
}

int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x0063bd20
char *GizSpecial_GetName(GIZSPECIAL *special) {
    return special->name;
}

// FUNCTION: LEGOINDY 0x0063bd90
char *GizSpecial_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL) {
        return GizSpecial_GetName((GIZSPECIAL *)gizmo->object);
    }
    return NULL;
}

int NuSpecialExistsFn(nuhspecial_s *sp);

void GameAnimSet_EvaluateState(GAMEANIMSET *set);

// FUNCTION: LEGOINDY 0x0063bda0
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

// FUNCTION: LEGOINDY 0x0063be20
char *GizSpecial_GetOutputName(GIZMO *gizmo, i32 output_index) {
    switch (output_index) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0063be40
i32 GizSpecial_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

// FUNCTION: LEGOINDY 0x0063be50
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

// FUNCTION: LEGOINDY 0x0063bea0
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

// FUNCTION: LEGOINDY 0x0063bf20
void GizSpecial_SetVisibility(GIZMO *gizmo, i32 visibility) {
    if (gizmo != NULL) {
        GIZSPECIAL *special = (GIZSPECIAL *)gizmo->object;
        if (special != NULL) {
            GameAnimSet_SetVisibility((GAMEANIMSET_s *)special->anim_set, visibility);
        }
    }
}

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x0063bf40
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

// FUNCTION: LEGOINDY 0x0063c0c0
void *GizSpecial_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZSPECIALPROGRESS));
}

// FUNCTION: LEGOINDY 0x0063c0e0
void GizSpecial_ClearProgress(void *world, void *progress_ptr) {
    GIZSPECIALPROGRESS *progress = (GIZSPECIALPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->reversed, 0, sizeof(progress->reversed));
    }
}
