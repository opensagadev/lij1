// legogame/gizpanel.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/render/core/terrain.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct {
    u32 triggered[1];
    u32 enabled[1];
    u32 visible[1];
} PANEL_PROGRESS;

extern "C" i32 GizPanel_BeingUsed(PANEL_MOVEMENT *panel) {
    return panel->flags & PANEL_IN_USE;
}

i32 GizPanel_GetOutput(void *input, i32 output, i32 mode) {
    GIZMO *gizmo = (GIZMO *)input;
    PANEL_MOVEMENT *panel = (PANEL_MOVEMENT *)gizmo->object;
    if ((panel->flags & PANEL_ACTIVE) != 0 && (panel->flags & PANEL_VISIBLE) != 0) {
        return (panel->flags >> 1) & 1;
    }
    return 0;
}

char *GizPanel_GetOutputName(void *unused, i32 output_index) {
    return output_index == 0 ? (char *)"Finished" : NULL;
}

i32 GizPanel_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *GizPanels_AllocateProgressData(void *buffer, void *end) {
    return GizmoBufferAlloc((VARIPTR *)buffer, (VARIPTR *)end, 0xc);
}

void GizPanels_ClearProgress(void *owner, void *progress_ptr) {
    PANEL_PROGRESS *progress = (PANEL_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->triggered, 0, sizeof(progress->triggered));
    memset(progress->enabled, 0xff, sizeof(progress->enabled));
    memset(progress->visible, 0xff, sizeof(progress->visible));
}

void GizPanels_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
    PANEL_PROGRESS *progress = (PANEL_PROGRESS *)progress_ptr;
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    PANEL_SYSTEM *system;
    PANEL_MOVEMENT *record;
    i32 index;
    i32 word;
    u32 bit;
    if (progress == NULL) {
        return;
    }
    GizPanels_ClearProgress(NULL, progress);
    if (world == NULL || world->giz_panel_sys == NULL || world->giz_panel_sys->panels == NULL) {
        return;
    }
    for (index = 0; index < world->giz_panel_sys->count && index < 32; ++index) {
        system = world->giz_panel_sys;
        record = &system->panels[index];
        word = index / 32;
        bit = 1u << (index % 32);
        if (record->flags & PANEL_USED) {
            progress->triggered[word] |= bit;
        }
        if (!(record->flags & PANEL_VISIBLE)) {
            progress->visible[word] &= ~bit;
        }
        if (!(record->flags & PANEL_ACTIVE)) {
            progress->enabled[word] &= ~bit;
        }
    }
}

extern char *g_unklb1x0093e748;

void GizPanels_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->giz_panel_sys == NULL || world->giz_panel_sys->count == 0) {
        return;
    }
    if (g_unklb1x0093e748 != NULL) {
        AddLevelSfxFromName(g_unklb1x0093e748, sfx_ids, sfx_count, max_sfx);
    }
}

extern "C" void GizPanel_PlaySfx(char *name, NUVEC *position, i32 player_bits) {
    i16 sfx_id;
    if (name == NULL || position == NULL) {
        return;
    }
    sfx_id = (i16)GetSfxId(name);
    if (sfx_id == -1) {
        return;
    }
    if (player_bits != 0) {
        if ((player_bits & 1) != 0) {
            nusound_special_positions[1] = *position;
            PlaySfxById(sfx_id, &nusound_special_positions[1]);
            nusound_special_positions[1] = nusound_special_positions[0];
        }
        if ((player_bits & 2) != 0) {
            nusound_special_positions[2] = *position;
            PlaySfxById(sfx_id, &nusound_special_positions[2]);
            nusound_special_positions[2] = nusound_special_positions[0];
        }
    } else {
        PlaySfxById(sfx_id, position);
    }
}

void GizPanel_Reset(GIZPANEL_s *panel);

struct GameObject_s;

extern const f32 g_unk0091110c;

extern "C" nuvec_s ShadNorm;

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

void GizPanel_Reset(GIZPANEL_s *o_) {
    char *o = (char *)o_;
    nuvec_s *v64 = (nuvec_s *)(o + 0x64);
    nuvec_s t;
    nuvec_s p;
    f32 h;
    *(f32 *)(o + 0x68) = 0.0f;
    *(f32 *)(o + 0x64) = 0.0f;
    *(f32 *)(o + 0x6c) = 0.4f;
    NuVecRotateY(v64, v64, *(u16 *)(o + 0x5c) + 0x8000);
    NuVecAdd(v64, v64, (nuvec_s *)(o + 0x50));
    t = *(nuvec_s *)(o + 0x70);
    NuVecRotateY(&t, &t, *(u16 *)(o + 0x5c));
    t.x = ((nuvec_s *)(o + 0x50))->x + t.x;
    t.z = ((nuvec_s *)(o + 0x50))->z + t.z;
    p = t;
    p.y = ((nuvec_s *)(o + 0x50))->y;
    *(f32 *)(o + 0x68) = GameShadow(0, v64, 0.2f, -1);
    h = GameShadow(0, &p, 0.2f, -1);
    *(f32 *)(o + 0x74) = h;
    if (h != 2000000.0) {
        *(f32 *)(o + 0x74) = h + g_unk0091110c;
        FindAnglesZX(&ShadNorm, (u16 *)(o + 0x82), (u16 *)(o + 0x84));
    }
    *(u8 *)(o + 0x62) = (*(u8 *)(o + 0x62) & 0xfc) | 0xc;
    *(u16 *)(o + 0x80) = 0;
    *(f32 *)(o + 0x88) = 0.0f;
    *(f32 *)(o + 0x90) = 1.0f;
    NuMtxSetRotationY((numtx_s *)o, *(u16 *)(o + 0x5c));
    NuMtxTranslate((numtx_s *)o, (nuvec_s *)(o + 0x50));
}

void GizPanels_Reset(void *world_pointer, void *unused, void *progress_pointer) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    PANEL_SYSTEM *system;
    PANEL_MOVEMENT *panel;
    u32 *progress = (u32 *)progress_pointer;
    i32 index;
    if (world == NULL) {
        return;
    }
    system = world->giz_panel_sys;
    if (system == NULL || system->panels == NULL) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        panel = &system->panels[index];
        GizPanel_Reset(panel);
        if (progress != NULL && index < 32) {
            i32 word = index / 32;
            u32 bit = 1u << (index % 32);
            if (progress[word] & bit) {
                panel->flags |= PANEL_USED;
            }
            panel->visible = (progress[word + 2] & bit) != 0;
            panel->active = (progress[word + 1] & bit) != 0;
        }
    }
}

// from lb1 legogame/unk_0048eee0.cpp
void FUN_0048fc00(PANEL_MOVEMENT *panel, NUVEC *position) {
    if (position != NULL) {
        if (panel != NULL && panel->model_variant == 0) {
            GizPanel_GetAbsTargetPos(panel, position, 0);
            return;
        }
        *position = panel->floor_position;
    }
}
