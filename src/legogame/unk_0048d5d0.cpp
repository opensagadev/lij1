// legogame/unk_0048d5d0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZPANEL_s {
    u8 pad0[0x40];
    char name[0x10];  // 0x40
    nuvec_s position; // 0x50
    u16 y_rotation;   // 0x5c
    u8 pad5e[0x61 - 0x5e];
    u8 model_variant;       // 0x61
    u8 b62_0 : 1;           // 0x62
    u8 output : 1;          // 0x62 bit 1
    u8 b62_2 : 1;           // 0x62 bit 2
    u8 b62_3 : 1;           // 0x62 bit 3
    u8 b62_4 : 1;           // 0x62 bit 4
    u8 hide_base : 1;       // 0x62 bit 5
    u8 hide_target : 1;     // 0x62 bit 6
    u8 baddie : 1;          // 0x62 bit 7
    u8 alt_model : 1;       // 0x63
    u8 no_shadow_reset : 1; // 0x63 bit 1
    u8 legacy : 1;          // 0x63 bit 2
    u8 pad64[0x70 - 0x64];
    nuvec_s target_offset; // 0x70
    u16 arm_pitch;         // 0x7c
    u16 arm_roll;          // 0x7e
    u16 arm_x_rotation;    // 0x80
    u16 target_pitch;      // 0x82
    u16 target_roll;       // 0x84
    i16 platform_id;       // 0x86
    f32 activation_time;   // 0x88
    f32 target_scale;      // 0x8c
    f32 anim_time;         // 0x90
} GIZPANEL;

typedef struct GIZPANELSYS_s {
    i32 count;        // 0x00
    GIZPANEL *panels; // 0x04
} GIZPANELSYS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" i32 DeletePlatinst(i32 index);

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

extern "C" void PlatInstRotate(i32 id, i32 rotate);

// FUNCTION: LEGOINDY 0x0048d5d0
static void GizPanel_CreateTerrain(GIZPANEL *panel) {
    if (panel == NULL) {
        return;
    }
    if (panel->platform_id != -1) {
        DeletePlatinst(panel->platform_id);
    }
    if (panel->model_variant == 0) {
        panel->platform_id = NewPlatPickupInst(panel, 7);
    }
    PlatInstRotate(panel->platform_id, 1);
}

extern "C" i32 EdFileReadInt(void);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

struct Unklb1x0048f030World {
    char pad0[0x51e4];
    GIZPANELSYS *panels;
};

struct Unk0048d700Obj {
    char pad0[0x50];
    nuvec_s pos; // 0x50
};

// Not paired with a LIJ1 address: the functions here need it.
i32 GizPanels_Load(void *world_pointer, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
    GIZPANELSYS *system;
    i32 version;
    i32 index;
    i32 length;
    u8 value;
    if (world == NULL || world->gizpanel_sys == NULL) {
        return 0;
    }
    system = world->gizpanel_sys;
    if (world->gizpanel_sys->count == 0) {
        version = EdFileReadInt();
        system->count = EdFileReadInt();
        for (index = 0; index < system->count; ++index) {
            length = EdFileReadInt();
            EdFileRead(system->panels[index].name, length);
            EdFileReadNuVec(&system->panels[index].position);
            system->panels[index].y_rotation = EdFileReadUnsignedShort();
            value = (u8)EdFileReadChar();
            system->panels[index].model_variant = value;
            if (version >= 3) {
                value = (u8)EdFileReadChar();
                system->panels[index].hide_base = value & 1;
            }
            if (version >= 4) {
                EdFileReadNuVec(&system->panels[index].target_offset);
                system->panels[index].target_scale = EdFileReadFloat();
            } else {
                system->panels[index].target_offset.y = 0.0f;
                system->panels[index].target_offset.x = 0.0f;
                system->panels[index].target_offset.z = -0.4f;
                system->panels[index].target_scale = 1.0f;
            }
            if (version >= 5) {
                value = (u8)EdFileReadChar();
                system->panels[index].hide_target = value & 1;
            }
            if (version >= 6) {
                value = (u8)EdFileReadChar();
                system->panels[index].baddie = value & 1;
                value = (u8)EdFileReadChar();
                system->panels[index].alt_model = value & 1;
            }
            if (version >= 7) {
                value = (u8)EdFileReadChar();
                system->panels[index].no_shadow_reset = value & 1;
            }
            if (version >= 8) {
                value = (u8)EdFileReadChar();
                system->panels[index].legacy = value != 0;
            } else {
                system->panels[index].legacy = 0;
            }
        }
        return 1;
    }
    return 0;
}

// from lb1 legogame/unk_0048d5d0.cpp
// FUNCTION: LEGOINDY 0x0048d700
static __declspec(noinline) void Unk_0048d700(Unk0048d700Obj *obj, nuvec_s *out) {
    *out = obj->pos;
}

void Unk_InlineUser_0048d700(nuvec_s *out, Unk0048d700Obj *obj) {
    Unk_0048d700(obj, out);
}

// FUNCTION: LEGOINDY 0x0048da10
void GizPanel_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    GIZPANEL *panel = (GIZPANEL *)gizmo->object;
    i32 was_visible = panel->b62_2;
    panel->b62_2 = visible != 0;
    if (panel->b62_2 && !was_visible) {
        GizPanel_CreateTerrain(panel);
    } else if (!panel->b62_2 && was_visible) {
        DeletePlatinst(panel->platform_id);
    }
}

// TCS layout, from saga-pc legoapi/gizmos/object/hatmachine.h
struct HATMACHINE {         // size 0xa0
    NUMTX matrix;           // 0x00
    char name[16];          // 0x40
    NUVEC position;         // 0x50
    u16 yaw;                // 0x5c
    u8 configured_hat;      // 0x5e
    u8 displayed_hat;       // 0x5f
    i8 animation_state;     // 0x60
    u8 model_letter;        // 0x61
    i8 model_special_index; // 0x62

    union { // size 0x1
        u8 flags;

        struct {                        // size 0x1
            u8 state_bit0 : 1;          // 0x63:0
            u8 state_bit1 : 1;          // 0x63:1
            u8 visible : 1;             // 0x63:2
            u8 enabled : 1;             // 0x63:3
            u8 reserved_state_bits : 4; // 0x63:4
        };
    }; // 0x63

    NUVEC player_position; // 0x64
    NUVEC target_offset;   // 0x70
    u16 terrain_pitch;     // 0x7c
    u16 terrain_roll;      // 0x7e
    i16 platform_id;       // 0x80
    u16 reserved_82;       // 0x82
    f32 hat_delay;         // 0x84
    f32 state_duration;    // 0x88
    f32 state_elapsed;     // 0x8c
    f32 scale;             // 0x90
    f32 animation_time;    // 0x94
    f32 idle_bounce_timer; // 0x98
    u8 reserved_9c[4];     // 0x9c
};

// from saga-pc legogame/hatmachine.cpp
// FUNCTION: LEGOINDY 0x0048da90
extern "C" void Hat_GetAbsTargetPos(HATMACHINE *machine, NUVEC *position) {
    if (machine != NULL && position != NULL) {
        NUVEC offset = machine->target_offset;
        NuVecRotateY(&offset, &offset, machine->yaw);
        offset.x += machine->position.x;
        offset.z += machine->position.z;
        *position = offset;
    }
}

struct SwObjFlags {
    char pad0[0x150];
    u8 flags;
};

struct SwObjInner {
    char pad0[0x24];
    SwObjFlags *f;
};

struct SwObj {
    char pad0[0x54];
    SwObjInner *inner;
};

struct SwOther {
    char pad0[0x61];
    u8 f61;
};

struct GizPanelModelInfo {
    i32 special_idx; // 0x00
    u8 pad4[0x2c - 4];
    char *use_sfx; // 0x2c
    char *sfx;     // 0x30
    u8 pad34[0x3c - 0x34];
};

struct GizPanelPlayerData {
    u8 pad0[0x22b];
    u8 b22b; // 0x22b
};

struct GizPanelPlayerChar {
    u8 pad0[0x24];
    GizPanelPlayerData *data; // 0x24
};

struct GizPanelPlayer {
    u8 pad0[0x54];
    GizPanelPlayerChar *character; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s coll_pos; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 f1dc; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 dead; // 0x257
};

extern char *g_unklb1x0093e74c;

struct HatFindPanel {
    char pad0[0x40];
    char name[0x21]; // 0x40
    u8 f61;          // 0x61
    u8 flags;        // 0x62
    char pad63[5];
    f32 f68;
    char pad6c[0x8c - 0x6c];
    f32 f8c; // 0x8c
    char pad90[0x94 - 0x90];
};

struct HatFindSys {
    i32 count;
    HatFindPanel *panels;
};

struct HatFindWorld {
    char pad0[0x51e4];
    HatFindSys *sys;
};

struct GizPanelDrawInfo {
    i32 base;       // 0x00
    i32 i4;         // 0x04
    i32 lid;        // 0x08
    i32 handle;     // 0x0c
    i32 animated;   // 0x10
    i32 i14;        // 0x14
    i32 transition; // 0x18
    i32 state_on;   // 0x1c
    i32 state_off;  // 0x20
    i32 target;     // 0x24
    i32 arm;        // 0x28
    f32 arm_y;      // 0x2c
    f32 arm_z;      // 0x30
    u8 pad34[0x3c - 0x34];
};

// FUNCTION: LEGOINDY 0x0048eee0
i32 GizPanels_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_gizpanels;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizPanels_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL || world->gizpanel_sys == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
        if (NuStrLen(world->gizpanel_sys->panels[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->gizpanel_sys->panels[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x0048ef90
char *GizPanel_GetGizmoName(GIZMO *gizmo) {
    GIZPANEL *panel;
    if (gizmo != NULL && (panel = (GIZPANEL *)gizmo->object) != NULL) {
        return panel->name;
    }
    return NULL;
}

#define PANEL_IN_USE 0x1 /* a character works the panel */

// TCS layout, from saga-pc legoapi/gizmos/object/gizpanel.h
typedef struct panel_movement_s { // size 0x90
    NUMTX matrix;                 // 0x00
    char name[16];                // 0x40
    NUVEC position;               // 0x50
    u16 y_rotation;               // 0x5c
    u8 unknown_5e[3];             // 0x5e
    u8 model_variant;             // 0x61

    union { // size 0x1
        u8 flags;

        struct {                 // size 0x1
            u8 in_use : 1;       // 0x62:0
            u8 used : 1;         // 0x62:1
            u8 visible : 1;      // 0x62:2
            u8 active : 1;       // 0x62:3
            u8 arm_out : 1;      // 0x62:4
            u8 no_models : 1;    // 0x62:5
            u8 no_target : 1;    // 0x62:6
            u8 alt_animated : 1; // 0x62:7
        };
    }; // 0x62

    union { // size 0x1
        u8 draw_flags;

        struct {                      // size 0x1
            u8 alt_base : 1;          // 0x63:0
            u8 casts_shadow : 1;      // 0x63:1
            u8 no_voice_in_story : 1; // 0x63:2
            u8 : 5;                   // 0x63:3
        };
    }; // 0x63

    NUVEC floor_position; // 0x64
    NUVEC target_offset;  // 0x70
    u16 arm_pitch;        // 0x7c
    u16 arm_roll;         // 0x7e
    u16 arm_x_rotation;   // 0x80
    u16 target_pitch;     // 0x82
    u16 target_roll;      // 0x84
    i16 platform_id;      // 0x86
    f32 activation_time;  // 0x88
    f32 target_scale;     // 0x8c
} PANEL_MOVEMENT;

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOINDY 0x0048efb0
extern "C" i32 GizPanel_BeingUsed(PANEL_MOVEMENT *panel) {
    return panel->flags & PANEL_IN_USE;
}

// FUNCTION: LEGOINDY 0x0048efc0
i32 GizPanel_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    GIZPANEL *panel = (GIZPANEL *)gizmo->object;
    if (panel->b62_3 && panel->b62_2) {
        return panel->output;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0048eff0
char *GizPanel_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return output_index == 0 ? "Finished" : NULL;
}

// FUNCTION: LEGOINDY 0x0048f010
i32 GizPanel_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// FUNCTION: LEGOINDY 0x0048f020
void *GizPanels_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, 0xc);
}

// FUNCTION: LEGOINDY 0x0048f040
void GizPanels_ClearProgress(void *world, void *progress_ptr) {
    i32 *progress = (i32 *)progress_ptr;
    if (progress != NULL) {
        progress[0] = 0;
        progress[1] = -1;
        progress[2] = -1;
    }
}

void GizPanel_Update(void *world, void *unused, f32 dt);

void GizPanels_Draw(void *world, void *unused, f32 dt);

void *GizPanels_ReserveBufferSpace(void *world);
// GLOBAL: LEGOINDY 0x00911110
i32 panel_gizmotype_id = -1;

// Not paired with a LIJ1 address: the functions here need it.
void GizPanels_StoreProgress(void *world_ptr, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    u32 *progress = (u32 *)data;
    if (progress == NULL) {
        return;
    }
    progress[0] = 0;
    memset(&progress[1], 0xff, 8);
    if (world == NULL || world->gizpanel_sys == NULL || world->gizpanel_sys->panels == NULL) {
        return;
    }
    for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
        if (i >= 32) {
            break;
        }
        GIZPANEL *panel = &world->gizpanel_sys->panels[i];
        i32 word = i / 32;
        u32 bit = 1 << (i % 32);
        if (panel->output) {
            progress[word] |= bit;
        }
        if (!panel->b62_2) {
            progress[word + 2] &= ~bit;
        }
        if (!panel->b62_3) {
            progress[word + 1] &= ~bit;
        }
    }
}

extern char *g_unklb1x0093e748;

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx_count);

// Not paired with a LIJ1 address: the functions here need it.
void GizPanels_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->gizpanel_sys == NULL || world->gizpanel_sys->count == 0) {
        return;
    }
    if (g_unklb1x0093e748 != NULL) {
        AddLevelSfxFromName(g_unklb1x0093e748, sfx_ids, sfx_count, max_sfx);
    }
    if (g_unklb1x0093e74c != NULL) {
        AddLevelSfxFromName(g_unklb1x0093e74c, sfx_ids, sfx_count, max_sfx);
    }
}

void GizPanel_Reset(GIZPANEL_s *panel);

void PlaySfxById(i32 sfx_id, nuvec_s *position);
// GLOBAL: LEGOINDY 0x009e2f48
extern NUVEC nusound_special_positions[5];

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOINDY 0x0048f1a0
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

struct Objlb1x00490af0Inner {
    u8 pad0[0x62];
    u8 f62;
};

struct Objlb1x00490af0 {
    u8 pad0[0x9bc];
    Objlb1x00490af0Inner *f9bc;
    u8 pad9c0[0x9db - 0x9c0];
    u8 f9db;
};
struct nupad_s;
struct GameObject_s;

struct GizPanelMoveModel {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct GizPanelMoveFlags {
    u8 pad0[4];
    u8 flags; // 0x04
};

struct GizPanelMovePad {
    nupad_s *nupad;
};

struct GizPanelMoveObject {
    u8 pad0[0x50];
    GizPanelMoveModel *model; // 0x50
    GizPanelMoveFlags *f54;   // 0x54
    u8 pad58[0x5a - 0x58];
    u16 h5a; // 0x5a
    nuvec_s position;
    u8 pad68[0x80 - 0x68];
    nuvec_s coll_pos; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x24c - 0x200];
    u8 player_index; // 0x24c
    u8 pad24d[0x988 - 0x24d];
    f32 use_time;  // 0x988
    f32 anim_time; // 0x98c
    u8 pad990[0x9bc - 0x990];
    GIZPANEL *panel; // 0x9bc
    i32 f9c0;        // 0x9c0
    i32 f9c4;        // 0x9c4
    u8 pad9c8[0x9d0 - 0x9c8];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 f9d9; // 0x9d9
    u8 pad9da;
    signed char context; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    GizPanelMovePad *pad; // 0x112c
    u8 pad1130[0x11e4 - 0x1130];
    f32 f11e4; // 0x11e4
    u8 pad11e8[0x1240 - 0x11e8];
    f32 panel_delay; // 0x1240
    u8 pad1244[0x130c - 0x1244];
    u32 flags130c; // 0x130c
    u32 flags1310; // 0x1310
    u8 pad1314[0x15b0 - 0x1314];
    i16 character_id; // 0x15b0
};

// GLOBAL: LEGOINDY 0x0091110c
extern const f32 g_unk0091110c;
// GLOBAL: LEGOINDY 0x009f24b4
extern "C" nuvec_s ShadNorm;

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// FUNCTION: LEGOINDY 0x0048f950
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

// Not paired with a LIJ1 address: the functions here need it.
void GizPanels_Reset(void *world_ptr, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    u32 *progress = (u32 *)data;
    if (world == NULL) {
        return;
    }
    GIZPANELSYS *sys = world->gizpanel_sys;
    if (sys == NULL || sys->panels == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        GIZPANEL *panel = &sys->panels[i];
        GizPanel_Reset(panel);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i % 32);
            if (progress[word] & bit) {
                panel->output = 1;
            }
            panel->b62_2 = (progress[word + 2] & bit) != 0;
            panel->b62_3 = (progress[word + 1] & bit) != 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x0048fc50
void GizPanel_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GIZPANEL *panel = (GIZPANEL *)gizmo->object;
        panel->b62_3 = active != 0;
        if (active) {
            GizPanel_Reset(panel);
        }
    }
}

// FUNCTION: LEGOINDY 0x0048fc90
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    panel_gizmotype_id = type_id;
    addtype.name = "Panel";
    addtype.prefix = "";
    addtype.progress_size = 0xc;
    addtype.fns.get_max_gizmos_fn = GizPanels_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizPanels_AddGizmos;
    addtype.fns.late_update_fn = GizPanel_Update;
    addtype.fns.draw_fn = GizPanels_Draw;
    addtype.fns.get_gizmo_name_fn = GizPanel_GetGizmoName;
    addtype.fns.get_output_fn = GizPanel_GetOutput;
    addtype.fns.get_output_name_fn = GizPanel_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizPanel_GetNumOutputs;
    addtype.fns.activate_fn = GizPanel_Activate;
    addtype.fns.set_visibility_fn = GizPanel_SetVisibility;
    addtype.fns.allocate_progress_data_fn = GizPanels_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizPanels_ClearProgress;
    addtype.fns.store_progress_fn = GizPanels_StoreProgress;
    addtype.fns.reset_fn = GizPanels_Reset;
    addtype.fns.reserve_buffer_space_fn = GizPanels_ReserveBufferSpace;
    addtype.fns.load_fn = GizPanels_Load;
    addtype.fns.add_level_sfx_fn = GizPanels_AddLevelSfx;
    return &addtype;
}

typedef struct TORPEDO_MACHINE { // size 0x2c
    char name[16];               // 0x00
    NUVEC position;              // 0x10
    f32 activation_time;         // 0x1c
    u16 y_rotation;              // 0x20
    u8 unknown_22[9];            // 0x22

    union { // size 0x1
        u8 flags;

        struct {              // size 0x1
            u8 active : 1;    // 0x2b:0
            u8 visible : 1;   // 0x2b:1
            u8 alternate : 1; // 0x2b:2
            u8 : 5;           // 0x2b:3
        };
    }; // 0x2b
} TORPEDO_MACHINE;

// FUNCTION: LEGOINDY 0x004900e0
void GizTorp_SetVisibility(void *input, i32 visible) {
    GIZMO *gizmo = (GIZMO *)input;
    TORPEDO_MACHINE *machine;
    if (gizmo != NULL) {
        machine = (TORPEDO_MACHINE *)gizmo->object;
        machine->visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x00490110
void GizTorp_Activate(void *input, i32 active) {
    GIZMO *gizmo = (GIZMO *)input;
    TORPEDO_MACHINE *machine;
    if (gizmo != NULL) {
        machine = (TORPEDO_MACHINE *)gizmo->object;
        machine->active = active != 0;
    }
}

// from saga-pc legogame/giztorpedo.cpp
// FUNCTION: LEGOINDY 0x00490140
static void GizTorpReset(TORPEDO_MACHINE *torp) {
    torp->flags |= 3;
}

void Unk_InlineUser_00490140(TORPEDO_MACHINE *torp) {
    GizTorpReset(torp);
}
