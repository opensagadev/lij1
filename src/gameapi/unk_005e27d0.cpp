// gameapi/unk_005e27d0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005fcc40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stdlib.h>

// FUNCTION: LEGOINDY 0x005e0240
static f32 NuSinApprox(i32 angle);
// GLOBAL: LEGOINDY 0x0093b7f0
extern f32 g_unk0093b7f0[8];

// FUNCTION: LEGOINDY 0x005e0330
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    m[0] = cosx;
    m[1] = sinx;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = -sinx;
    m[5] = cosx;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = g_unk0093b7f0[0];
    m[9] = g_unk0093b7f0[1];
    m[10] = g_unk0093b7f0[2];
    m[11] = g_unk0093b7f0[3];
    m[12] = g_unk0093b7f0[4];
    m[13] = g_unk0093b7f0[5];
    m[14] = g_unk0093b7f0[6];
    m[15] = g_unk0093b7f0[7];
}

// FUNCTION: LEGOINDY 0x005e03c0
static void NuMtxRotateXInline(f32 *m, i32 a);

// The rest of this TU is the Mac's ZipUp file (saga
// legoapi/props/objects/zipup.cpp, ZipUps_Load .. ZipUps_RegisterGizmo
// 0x5ff7f0); callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

typedef struct ZIPUPPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} ZIPUPPROGRESS;

typedef struct ZIPUPSTATE_s {
    u16 hook;            // 0x00
    u16 swirl_a;         // 0x02
    u16 swirl_b;         // 0x04
    u16 endpoint;        // 0x06
    u16 marker;          // 0x08
    u16 marker_alt;      // 0x0a
    nuvec_s hook_offset; // 0x0c
    f32 f18;             // 0x18
    f32 f1c;             // 0x1c
    f32 f20;             // 0x20
    f32 f24;             // 0x24
    f32 hook_z;          // 0x28
    f32 hook_y;          // 0x2c

    union {
        u32 flags; // 0x30

        struct {
            u32 flat_hook : 1; // 0x30 bit 0
        };
    };

    i16 sfx; // 0x34
} ZIPUPSTATE;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 AvailableToPlayer(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f);

i16 Unk0056a120(numtx_s *mtx, i32 sfx);

void Unk0056a560(i32 handle);

extern "C" void NewTerrPlatformsOff(void);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern f32 g_unklb1x009ca98c;
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern ZIPUPSTATE *ZipUp_State;
// GLOBAL: LEGOINDY 0x00935c88
static char *ZipUp_OutputNames[2] = {"Active", "InUse"};

i32 ZipUp_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

// Not paired with a LIJ1 address: the functions here need it.
void *ZipUps_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->zipups = NULL;
    world->zipup_count = 0;
    if (world->current_level->max_zipups > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->zipups = (ZIPUP *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_zipups * sizeof(ZIPUP);
    }
    return world->zipups;
}

// Not paired with a LIJ1 address: the functions here need it.
static void ZipUp_ResetUnklb1x005fd4e0(ZIPUP *zipup) {
    NuVecRotateX(&zipup->hook_position, &ZipUp_State->hook_offset, zipup->hook_x_rotation);
    NuVecRotateY(&zipup->hook_position, &zipup->hook_position, zipup->hook_y_rotation);
    NuVecAdd(&zipup->hook_position, &zipup->hook_origin, &zipup->hook_position);
    if (zipup->config5 && ZipUp_State->sfx != -1) {
        zipup->lower_ground_height = zipup->lower_position.y;
        zipup->lower_z_rotation = 0;
        zipup->lower_x_rotation = 0;
        zipup->upper_ground_height = zipup->upper_position.y;
        zipup->upper_z_rotation = 0;
        zipup->upper_x_rotation = 0;
    } else {
        NewTerrPlatformsOff();
        zipup->lower_ground_height = GameShadow(NULL, &zipup->lower_position, g_unklb1x009ca98c, -1);
        if (zipup->lower_ground_height != 2000000.0) {
            zipup->lower_ground_height += 0.005f;
            FindAnglesZX(&ShadNorm, &zipup->lower_x_rotation, &zipup->lower_z_rotation);
        }
        NewTerrPlatformsOff();
        zipup->upper_ground_height = GameShadow(NULL, &zipup->upper_position, g_unklb1x009ca98c, -1);
        if (zipup->upper_ground_height != 2000000.0) {
            zipup->upper_ground_height += 0.005f;
            FindAnglesZX(&ShadNorm, &zipup->upper_x_rotation, &zipup->upper_z_rotation);
        }
    }
    zipup->facing_angle = NuAtan2D(zipup->upper_position.x - zipup->lower_position.x, zipup->upper_position.z - zipup->lower_position.z);
    zipup->in_use = 0;
    zipup->occupant = NULL;
    zipup->active = 1;
    zipup->visible = 1;
    NuMtxSetRotationY(&zipup->lower_mtx, zipup->facing_angle);
    NuMtxTranslate(&zipup->lower_mtx, &zipup->lower_position);
    NuMtxSetRotationY(&zipup->upper_mtx, zipup->facing_angle + 0x8000);
    NuMtxTranslate(&zipup->upper_mtx, &zipup->upper_position);
}

// Not paired with a LIJ1 address: the functions here need it.
void ZipUps_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
    if (world == NULL) {
        return;
    }
    ZIPUP *zipup = world->zipups;
    if (zipup == NULL) {
        return;
    }
    for (i32 i = 0; i < WORLD->zipup_count; i++, zipup++) {
        ZipUp_ResetUnklb1x005fd4e0(zipup);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            zipup->visible = (progress->visible[word] & bit) != 0;
            zipup->active = (progress->active[word] & bit) != 0;
        }
    }
}

struct Unklb1x_5fe_ad0Inner {
    char pad0[0x1ec];
    i8 idx1ec;
    char pad1ed[0x1f0 - 0x1ed];
    i8 idx1f0;
    char pad1f1[0x20a - 0x1f1];
    i8 idx20a;
};

struct Unklb1x_5fe_ad0Mid {
    char pad0[0x24];
    Unklb1x_5fe_ad0Inner *inner;
};

struct Unklb1x_5fe_ad0Tbl {
    char pad0[0x14];
    i32 flag[1];
};

struct Unklb1x_5fe_ad0Locator {
    char pad0[0x30];
    nuvec_s translation;
    f32 pad3c;
};

struct Unklb1x_5fe_ad0Obj {
    char pad0[0x50];
    Unklb1x_5fe_ad0Tbl *tbl;
    Unklb1x_5fe_ad0Mid *mid;
    char pad58[0x80 - 0x58];
    f32 x80, y84, z88;
    char pad8c[0xb0 - 0x8c];
    f32 yb0;
    char padb4[0x258 - 0xb4];
    u8 flag258;
    char pad259[0xb98 - 0x259];
    Unklb1x_5fe_ad0Locator locators[1];
};

struct Unk5fd7a0Ent {
    char pad0[0x24 * 4];
    f32 pos[9];
    char pad_b4[0xe8 - 0xb4];
    u16 flags;
    f32 lim[2];
    char pad_f4[0x104 - 0xf4];
};

struct Unklb1x_5fd_7a0Mid {
    char pad0[0x24];

    struct {
        char pad0[0x148];
        u32 flags;
    } *inner;
};

struct Unklb1x_5fd_7a0Obj {
    char pad0[0x54];
    Unklb1x_5fd_7a0Mid *mid;
};

struct Unklb1x_5fd_7a0World {
    char pad0[0x4798];
    Unk5fd7a0Ent *ents;
    i32 count;
};

// ZipUp_MoveCode's view of the player.
struct ZipUpMoveObj {
    u8 pad0[8];
    u8 anim_packet[0x50 - 8]; // 0x08
    Unk_GameObject50 *model;  // 0x50

    struct {
        u8 pad0[4];
        u32 model_flags; // 0x04
        u8 pad8[0x24 - 8];

        struct {
            u8 pad0[0xc4];
            f32 jump_duration; // 0xc4
            u8 padc8[0x144 - 0xc8];
            u32 flags144;
            u32 flags148;
        } *game_character; // 0x24
    } *character_data;     // 0x54

    u16 yaw58;        // 0x58
    u16 facing_angle; // 0x5a
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s previous_collision; // 0x8c
    u8 pad98[0xac - 0x98];
    f32 collision_radius; // 0xac
    u8 padb0[0xb4 - 0xb0];
    f32 scaled_height; // 0xb4
    u8 padb8[0x190 - 0xb8];
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1fc - 0x1a8];
    u32 b1fc_0 : 7;
    u32 player_active : 1; // 0x1fc bit 7
    u32 b1fc_8 : 24;
    u8 pad200[0x246 - 0x200];
    u16 movement_angle; // 0x246
    u8 pad248[0x24d - 0x248];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x94c - 0x24e];
    nuvec_s entry;   // 0x94c
    nuvec_s start;   // 0x958
    nuvec_s swing;   // 0x964
    nuvec_s landing; // 0x970
    u8 pad97c[0x98c - 0x97c];
    f32 context_timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    u8 pad99c[0x9a0 - 0x99c];
    f32 airborne_action_timer; // 0x9a0
    u8 pad9a4[0x9bc - 0x9a4];
    ZIPUP *zipup; // 0x9bc
    u8 pad9c0[0x9c8 - 0x9c0];
    i16 saved_pitch; // 0x9c8
    u8 pad9ca[0x9d0 - 0x9ca];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    u8 pad9da;
    i8 character_context; // 0x9db
    u8 pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    u8 pad9e0[0x9e4 - 0x9e0];
    u32 b9e4_0 : 5;
    u32 on_zipup : 1; // 0x9e4 bit 5
    u32 b9e4_6 : 1;   // 0x9e4 bit 6
    u32 b9e4_7 : 2;
    u32 b9e4_9 : 1; // 0x9e4 bit 9
    u32 b9e4_10 : 22;
    u8 pad9e8[0x112c - 0x9e8];
    Unk_GameObject112c *input; // 0x112c
    u8 pad1130[0x11c4 - 0x1130];
    f32 f11c4; // 0x11c4
    u8 pad1da0[0x123c - 0x11c8];
    f32 fall_animation_timer; // 0x123c
    u8 pad1240[0x131c - 0x1240];
    u8 jump_variant_state; // 0x131c
    u8 pad131d[0x1418 - 0x131d];
    u32 b1418_0 : 22;
    u32 b1418_22 : 1; // 0x1418 bit 22
    u32 b1418_23 : 9;
    u8 pad141c[0x1420 - 0x141c];
    u8 use_action; // 0x1420
    u8 pad1421[0x1440 - 0x1421];
    nuvec_s target_velocity; // 0x1440
    u8 pad144c[0x15b0 - 0x144c];
    i16 id; // 0x15b0
    u8 pad15b2[0x1642 - 0x15b2];
    i16 land_animation; // 0x1642
};

// Not paired with a LIJ1 address: the functions here need it.
void ZipUps_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    ZipUp_State->flags &= ~2;
    ZIPUP *zipup = world->zipups;
    if (zipup == NULL) {
        return;
    }
    if (AvailableToPlayer(0x100000, 0, 0, -1, 0, 0)) {
        ZipUp_State->flags |= 2;
    }
    for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
        if (zipup->occupant != NULL && zipup->occupant->b9db == -1) {
            zipup->occupant->flags9e4 &= ~0x20;
            zipup->in_use = 0;
            zipup->occupant->techno = NULL;
            zipup->occupant = NULL;
        }
    }
}

struct HINT_s {
    u8 pad00[0x16];
    u8 b16; // 0x16
};

void ZipUps_Draw(void *world, void *unused, f32 dt);

struct ZipDrawView {
    char pad0[0x90];
    nuvec_s pos[2];
    char pad1[0xec - 0xa8];
    f32 y[2];
    u16 rotx[2];
    u16 rotz[2];
};

// Not paired with a LIJ1 address: the functions here need it.
static void ZipUp_SetVisible(ZIPUP *zipup, i32 visible) {
    zipup->visible = visible != 0;
    if (zipup->visible) {
        if (ZipUp_State->sfx == -1) {
            return;
        }
        if (zipup->lower_sfx == -1 && zipup->lower_b100 != 2) {
            zipup->lower_sfx = Unk0056a120(&zipup->lower_mtx, ZipUp_State->sfx);
        }
        if (zipup->has_upper && zipup->upper_sfx == -1 && zipup->upper_b101 != 2) {
            zipup->upper_sfx = Unk0056a120(&zipup->upper_mtx, ZipUp_State->sfx);
        }
    } else {
        if (zipup->lower_sfx != -1) {
            Unk0056a560(zipup->lower_sfx);
            zipup->lower_sfx = -1;
        }
        if (zipup->upper_sfx != -1) {
            Unk0056a560(zipup->upper_sfx);
            zipup->upper_sfx = -1;
        }
    }
}

struct gameobject_s;
typedef struct zipup_s ZIPUP_5e0cc0;

enum ZIPUP_FLAGS {
    ZIPUP_FLAG_CONFIG_0 = 1,
    ZIPUP_FLAG_CONFIG_1 = 2,
    ZIPUP_FLAG_CONFIG_2 = 4,
    ZIPUP_FLAG_CONFIG_3 = 8,
    ZIPUP_FLAG_CONFIG_4 = 0x10,
    ZIPUP_FLAG_CONFIG_5 = 0x20,
    ZIPUP_FLAG_ACTIVE = 0x40,
    ZIPUP_FLAG_VISIBLE = 0x80,
    ZIPUP_FLAG_IN_USE = 0x100 /* runtime: a character rides it (attached by the zip-up start or the AI) */
};

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

// LIJ1 has the matrices elsewhere: the state starts 0x80 earlier.
typedef struct ZIPUP_5e0540 {
    u8 pad00[0x62];
    u16 direction; // 0x62
    u8 pad64[4];
    u16 flags; // 0x68, 0x40 = active
} ZIPUP_5e0540;

// FUNCTION: LEGOINDY 0x005e0540
i32 ZipUp_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo == NULL) {
        return 0;
    }
    ZIPUP_5e0540 *zipup = (ZIPUP_5e0540 *)gizmo->object;
    if (zipup == NULL) {
        return 0;
    }
    if (query & 1) {
        return value != zipup->direction;
    }
    if (value != 0) {
        zipup->direction = 1;
        zipup->flags &= ~0x40;
    } else {
        zipup->flags |= 0x40;
        zipup->direction = 0;
    }
    return 1;
}

// from saga-pc legogame/zipup.cpp
// FUNCTION: LEGOINDY 0x005e0cc0
static i32 ZipUpFree(ZIPUP_5e0cc0 *zipup) {
    if (zipup == NULL) {
        return 0;
    }
    if ((zipup->flags_word & ZIPUP_FLAG_CONFIG_0) == 0) {
        return 1;
    }
    if ((zipup->flags_word & ZIPUP_FLAG_IN_USE) != 0) {
        return 0;
    }
    return 1;
}

i32 Unk_InlineUser_005e0cc0(ZIPUP_5e0cc0 *zipup) {
    return ZipUpFree(zipup);
}

// FUNCTION: LEGOINDY 0x005e26c0
void ZipUp_Activate(GIZMO *gizmo, i32 active) {
    ZIPUP_5e0540 *zipup = (ZIPUP_5e0540 *)gizmo->object;
    if (active) {
        zipup->direction = 0;
        zipup->flags |= 0x40;
    } else {
        zipup->flags &= ~0x40;
    }
}

// FUNCTION: LEGOINDY 0x005e27b0
void ZipUp_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ZIPUP *zipup = (ZIPUP *)gizmo->object;
        if (zipup != NULL) {
            ZipUp_SetVisible(zipup, visible);
        }
    }
}

// FUNCTION: LEGOINDY 0x005e27d0
i32 ZipUps_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_zipups;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void ZipUps_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->zipup_count; i++) {
        if (NuStrLen(world->zipups[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->zipups[i]);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
char *ZipUp_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((ZIPUP *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005e2870
void *ZipUps_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(ZIPUPPROGRESS));
}

// FUNCTION: LEGOINDY 0x005e2890
void ZipUps_ClearProgress(void *world, void *progress_ptr) {
    ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void ZipUps_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    ZipUps_ClearProgress(NULL, progress);
    if (world != NULL && world->zipups != NULL) {
        ZIPUP *zipup = world->zipups;
        for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!zipup->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!zipup->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x005e2940
char *ZipUp_GetOutputName(GIZMO *gizmo, i32 output) {
    if ((u32)output <= 1) {
        return ZipUp_OutputNames[output];
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x005e2960
i32 ZipUp_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 ZipUp_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    if (gizmo != NULL) {
        ZIPUP *zipup = (ZIPUP *)gizmo->object;
        switch (output) {
            case 0:
                if (zipup->active) {
                    return 1;
                }
                break;
            case 1:
                if (zipup->in_use) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

i32 ZipUps_Load(void *world, void *unused);
// GLOBAL: LEGOINDY 0x00935c80
i32 zipup_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x005e29b0
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id) {
    static char *name = "ZipUp";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(ZIPUPPROGRESS);
    addtype.fns.get_max_gizmos_fn = ZipUps_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = ZipUps_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = ZipUps_Update;
    addtype.fns.draw_fn = ZipUps_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = ZipUp_GetGizmoName;
    addtype.fns.get_output_fn = ZipUp_GetOutput;
    addtype.fns.get_output_name_fn = ZipUp_GetOutputName;
    addtype.fns.get_num_outputs_fn = ZipUp_GetNumOutputs;
    addtype.fns.activate_fn = ZipUp_Activate;
    addtype.fns.activate_rev_fn = ZipUp_ActivateRev;
    addtype.fns.set_visibility_fn = ZipUp_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = ZipUps_AllocateProgressData;
    addtype.fns.clear_progress_fn = ZipUps_ClearProgress;
    addtype.fns.store_progress_fn = ZipUps_StoreProgress;
    addtype.fns.reset_fn = ZipUps_Reset;
    addtype.fns.reserve_buffer_space_fn = ZipUps_ReserveBufferSpace;
    addtype.fns.load_fn = ZipUps_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    zipup_gizmotype_id = type_id;
    return &addtype;
}

struct Unk5e2ae0Mtl {
    char pad0[0x40];
    u32 flags40;
    char pad44[0x70 - 0x44];
    f32 f70;
    i16 s74;
};

// GLOBAL: LEGOINDY 0x00acc324
extern Unk5e2ae0Mtl *g_unk00acc324;
struct numtl_s;

numtl_s *NuMtlCreate3D(i32 count);
struct numtl_s;

void NuMtlUpdate(numtl_s *mtl);

i32 NuTexRead(char *path, VARIPTR *buffer, void *tex);

// FUNCTION: LEGOINDY 0x005e2ae0
void FUN_005e2ae0(char *name, VARIPTR *buffer, void **tex) {
    char path[0x40] = "stuff\\";
    g_unk00acc324 = 0;
    if (name != 0) {
        NuStrCat(path, name);
        buffer->addr = (buffer->addr + 0xf) & ~0xf;
        i32 id = NuTexRead(path, buffer, *tex);
        if (id == 0) {
            g_unk00acc324 = 0;
            return;
        }
        g_unk00acc324 = (Unk5e2ae0Mtl *)NuMtlCreate3D(1);
        g_unk00acc324->flags40 &= 0xfffffcff;
        g_unk00acc324->flags40 &= 0xfffff3ff;
        g_unk00acc324->f70 = 1.0f;
        g_unk00acc324->flags40 &= 0xffff3fff;
        g_unk00acc324->flags40 &= 0xfffffff0;
        g_unk00acc324->flags40 = (g_unk00acc324->flags40 & 0xffffffdf) | 0x10;
        g_unk00acc324->flags40 &= 0xfffcffff;
        g_unk00acc324->s74 = (i16)id;
        NuMtlUpdate((numtl_s *)g_unk00acc324);
    }
}

struct Unk5e2c10Vtx {
    f32 pos[3];
    f32 nrm[3];
    u32 col;
    f32 u, v;
};

// GLOBAL: LEGOINDY 0x00935c84
extern f32 g_unk00935c84;
// GLOBAL: LEGOINDY 0x00935d40
extern u32 g_unk00935d40;
// GLOBAL: LEGOINDY 0x00acc3a4
extern f32 g_unk00acc3a4;

i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material);

// FUNCTION: LEGOINDY 0x005e2c10
void FUN_005e2c10(nuvec_s *start, nuvec_s *end, f32 scale, void *mtl, f32 t, f32 g, f32 spacing, f32 width) {
    f32 m[16];
    nuvec_s d;
    u16 ax, az;
    Unk5e2c10Vtx vtx[10];

    g_unk00acc3a4 = g_unk00935c84 * 4.0;
    g_unk00935d40 = 0xff505050;
    if (mtl == 0) {
        mtl = g_unk00acc324;
    }
    if (start == 0 || end == 0) {
        return;
    }
    scale = 0.0 > (1.0f < scale ? 1.0f : scale) ? 0.0f : (1.0f < scale ? 1.0f : scale);
    d.x = end->x - start->x;
    d.y = end->y - start->y;
    d.z = end->z - start->z;
    f32 len = NuVecMag(&d) * scale;
    f32 h = len / g_unk00acc3a4;
    f32 nk = -g_unk00935c84;
    u32 col = g_unk00935d40;

    // Square tube: four faces, corner normals on the diagonals, v = 0..4.
#define UNK5FFA50_VTX(I, PX, PY, PZ, NX, NZ, TU, TV)                                                                                       \
    vtx[I].pos[0] = PX;                                                                                                                    \
    vtx[I].pos[1] = PY;                                                                                                                    \
    vtx[I].pos[2] = PZ;                                                                                                                    \
    vtx[I].nrm[0] = NX;                                                                                                                    \
    vtx[I].nrm[1] = 0.0f;                                                                                                                  \
    vtx[I].nrm[2] = NZ;                                                                                                                    \
    vtx[I].u = TU;                                                                                                                         \
    vtx[I].v = TV;                                                                                                                         \
    vtx[I].col = col;
#define K g_unk00935c84
#define N 0.7071068f
    UNK5FFA50_VTX(0, nk, 0.0f, K, -N, N, 0.0f, 0.0f)
    UNK5FFA50_VTX(1, nk, len, K, -N, N, h, 0.0f)
    UNK5FFA50_VTX(2, K, 0.0f, K, N, N, 0.0f, 1.0f)
    UNK5FFA50_VTX(3, K, len, K, N, N, h, 1.0f)
    UNK5FFA50_VTX(4, K, 0.0f, nk, N, -N, 0.0f, 2.0f)
    UNK5FFA50_VTX(5, K, len, nk, N, -N, h, 2.0f)
    UNK5FFA50_VTX(6, nk, 0.0f, nk, -N, -N, 0.0f, 3.0f)
    UNK5FFA50_VTX(7, nk, len, nk, -N, -N, h, 3.0f)
    UNK5FFA50_VTX(8, nk, 0.0f, K, -N, N, 0.0f, 4.0f)
    UNK5FFA50_VTX(9, nk, len, K, -N, N, h, 4.0f)
#undef N
#undef K
#undef UNK5FFA50_VTX
    FindAnglesZX(&d, &ax, &az);
    NuMtxSetRotationZInline(m, az);
    NuMtxRotateXInline(m, ax);
    NuMtxTranslate((numtx_s *)m, start);
    NuRndrTriStrip3dClip(vtx, 10, m, mtl);
}
