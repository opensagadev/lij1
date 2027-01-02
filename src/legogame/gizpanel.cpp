// legogame/gizpanel.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/render/core/terrain.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const f32 g_unk0091110c;
f32 g_unk00909834 = 0.02f;
f32 g_unk00909838 = 0.1f;
f32 g_unk0090983c = 0.01f;
f32 g_unk00909840 = 0.1f;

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

struct GameObject_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;

struct PanelCharacterData {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
};
struct GIZPANEL_s;

struct GameObject_s {
    u8 pad0[0x8];
    u8 anim_time[0x48];             // 0x08
    struct CHARACTERMODEL_s *p50;   // 0x50
    struct PanelCharacterData *p54; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x24c - 0x200];
    i8 b24c; // 0x24c
    u8 pad24d[0x97c - 0x24d];
    f32 f97c;          // 0x97c
    f32 context_timer; // 0x980
    u8 pad984[0x9a8 - 0x984];
    GIZPANEL_s *gizpanel; // 0x9a8
    i32 i9ac;             // 0x9ac
    void *p9b0;           // 0x9b0
    u8 pad9b4[0x9ba - 0x9b4];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x1114 - 0x9c6];
    struct GAMEPAD_s *p1114; // 0x1114
    u8 pad1118[0x11b0 - 0x1118];
    f32 delayed_turn_timer; // 0x11b0
    u8 pad11b4[0x1200 - 0x11b4];
    f32 panel_delay; // 0x1200
    u8 pad1204[0x1288 - 0x1204];
    u32 flags130c; // 0x1288
    u32 flags1310; // 0x128c
    u8 pad1290[0x150c - 0x1290];
    i16 character_id; // 0x150c
};

extern f32 FRAMETIME;
struct CHARACTERANIM_s;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};
struct ANIMPACKET_s;
struct nupad_s;
void NewBuzz(nupad_s *pad, float duration, i32);

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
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
    char *use_sfx;  // 0x34
};

extern GizPanelDrawInfo g_unk00911114[1];
void PlaySfx(char *name, nuvec_s *position);
void NewRumble(nupad_s *pad, float strength, i32);
i32 qrand(void);
nuvec_s *FUN_0042ba10(GameObject_s *o);
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, nuvec_s *start, nuvec_s *delta, i32 colour,
                           f32 end_width, f32 length);
extern i32 g_unk0099576c;
i32 NetCharMatches(GameObject_s *p, i32 v);
typedef struct GIZPANEL_s GIZPANEL;
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

extern "C" PANEL_MOVEMENT *GizPanel_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared,
                                                i32 check_eligibility);

static u8 g_unk009c1f47;
static u8 g_unk009c1f48;
static u8 g_unk009c1f49;
void Hint_SetComplete(i32 id);

// from lb1 batman/unk_0048eee0.cpp
extern "C" void GizPanel_MoveCode(WORLDINFO_s *world, struct gameobject_s *game_object_, i32 use) {
    struct GameObject_s *game_object = (struct GameObject_s *)game_object_;
    GameObject_s *object = game_object;
    if (object->panel_delay > 0.0f) {
        object->panel_delay -= FRAMETIME;
    }
    g_unk009c1f47 = 0;
    g_unk009c1f48 = 0;
    g_unk009c1f49 = 0;
    if (object->character_context == 0xb && object->gizpanel != 0) {
        if (object->p50->animations[object->context_animation] != 0 &&
            AnimPlaying((struct animpacket_s *)(ANIMPACKET_s *)&object->anim_time, object->context_animation, 1, 0) == 0) {
            f32 time = object->context_timer - FRAMETIME;
            object->context_timer = time;
            if (time <= 0.0f) {
                if (object->gizpanel != 0) {
                    NewBuzz((nupad_s *)object->p1114->bound_pad, 0.1f, 0);
                    if (g_unk00911114[object->gizpanel->model_variant].use_sfx != 0) {
                        PlaySfx(g_unk00911114[object->gizpanel->model_variant].use_sfx, &object->gizpanel->position);
                    }
                } else {
                    NewRumble((nupad_s *)object->p1114->bound_pad, 0.5f, 0);
                }
            } else {
                if (object->p54->model_flags & 0x20) {
                    SetProtocolDroidInterfaceAction((struct gameobject_s *)object);
                }
                return;
            }
        } else {
            i32 first = 0;
            if ((object->flags130c & 0x1000) == 0) {
                first = 1;
            }
            f32 use_time = object->f97c;
            use_time += FRAMETIME;
            object->f97c = use_time;
            if (use_time > 1.0f) {
                object->f97c = 1.0f;
            }
            if (first) {
                object->flags130c |= 0x1000;
                if (g_unk00911114[object->gizpanel->model_variant].use_sfx != 0) {
                    PlaySfx(g_unk00911114[object->gizpanel->model_variant].use_sfx, &object->gizpanel->position);
                }
            }
            if (object->gizpanel->model_variant == 0) {
                qrand();
                static nuvec_s offset = v000;
                nuvec_s target = object->gizpanel->position;
                nuvec_s origin = *FUN_0042ba10(object);
                nuvec_s delta;
                f32 length = NuVecDist(&target, &origin, &delta);
                NuLgtLaser(g_unk0099576c, g_unk00909834, g_unk00909838, g_unk0090983c, &origin, &delta, 0xfff0f0f0, g_unk00909840, length);
            }
            object->context_timer -= FRAMETIME;
            if (!(object->context_timer <= 0.0f)) {
                return;
            }
        }
        object->character_context = -1;
        object->gizpanel->b62_0 = 0;
        object->gizpanel->output = 1;
        object->gizpanel = 0;
        return;
    }
    if (object->character_context != -1 && object->character_context != 1 && object->character_context != 2 &&
        !NetCharMatches(object, 0xb)) {
        return;
    }
    f32 distance;
    GIZPANEL *panel = (GIZPANEL *)GizPanel_FindNearest(WORLD, &object->position, (GAMEOBJECT *)object, &distance, 1);
    if (panel != 0) {
        f32 range = (object->radius + 0.25) * (*(f32 *)&panel->target_roll);
        f32 range_sqr = range * range;
        if (distance < range_sqr) {
            if (use == 0 && (object->i9ac != 1 || object->p9b0 == 0)) {
                return;
            }
            object->movement_facing_angle = panel->y_rotation;
            object->f97c = 0.0f;
            object->flags130c &= ~0x1000;
            object->delayed_turn_timer = 0.0f;
            object->character_context = 0xb;
            object->gizpanel = panel;
            object->context_phase = 0;
            FastWeaponIn(game_object, 0);
            object->flags1310 |= 0x800;
            if (object->gizpanel->model_variant == 0) {
                if (object->p50->animations[0x187] != 0) {
                    object->context_animation = 0x187;
                }
            } else {
                object->context_animation = 0x18;
                Hint_SetComplete(0x25f);
            }
            object->context_timer = AnimDuration(object->character_id, object->context_animation, 0.0f, 0.0f, 1);
            if (object->context_timer <= 0.0f) {
                object->context_timer = 2.0f;
            }
            object->panel_delay = 0.0f;
        }
    } else if (use != 0 && (object->flags1fc & 0x80) != 0 && (object->p54->model_flags & 0x20) != 0 && object->panel_delay <= 0.0f) {
        GizPanel_PlaySfx("TC14_VLN", &object->collision_position, 1 << object->b24c);
        object->panel_delay = 0.5f;
    }
}

struct GizPanelArea {
    u8 pad00[0x7c];
    u32 flags; // 0x7c
};

extern "C" PANEL_MOVEMENT *GizPanel_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared,
                                                i32 check_eligibility);

i32 FUN_0048f8e0(void) {
    i32 index;
    f32 distance;
    if (WORLD->area == NULL || !(((GizPanelArea *)WORLD->area)->flags & 0x40)) {
        for (index = 0; index < 8; ++index) {
            if (Player[index] != NULL) {
                GizPanel_FindNearest(WORLD, &Player[index]->position, Player[index], &distance, 0);
            }
        }
    }
    return 0;
}

void GizPanel_Reset(GIZPANEL_s *panel);

struct GameObject_s;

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
