// gameapi/unk_005e27d0.cpp: ported from lb1.
// gameapi/unk_lb1x005fcc40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stdlib.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern f32 g_unk0093b7f0[8];

void Unk_InlineUser_005e02f0(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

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

// The rest of this TU is the Mac's ZipUp file (saga
// legoapi/props/objects/zipup.cpp, ZipUps_Load .. ZipUps_RegisterGizmo
// 0x5ff7f0); callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/area_unk.h"

typedef struct ZIPUP_s {
    char name[0x10];               // 0x00
    nuvec_s lower_position;        // 0x10
    nuvec_s hook_origin;           // 0x1c
    nuvec_s upper_position;        // 0x28
    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    nuvec_s hook_position;         // 0x38
    nuvec_s rider_start_offset;    // 0x44
    nuvec_s rider_target_position; // 0x50
    GameObject_s *occupant;        // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 pad66[0x68 - 0x66];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0x68 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0x68 bit 6
    u16 visible : 1; // 0x68 bit 7
    u16 in_use : 1;  // 0x68 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0x68 bit 10
    u8 pad6a[0x6c - 0x6a];
    f32 lower_ground_height; // 0x6c
    f32 upper_ground_height; // 0x70
    u16 lower_x_rotation;    // 0x74
    u16 upper_x_rotation;    // 0x76
    u16 lower_z_rotation;    // 0x78
    u16 upper_z_rotation;    // 0x7a
    i16 lower_sfx;           // 0x7c
    i16 upper_sfx;           // 0x7e
    u8 lower_b80;            // 0x80
    u8 upper_b81;            // 0x81
    u8 pad82[0x84 - 0x82];
    numtx_s lower_mtx; // 0x84
    numtx_s upper_mtx; // 0xc4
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

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 AvailableToPlayer(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f);

extern "C" i16 NewPlatPickupInst(numtx_s *mtx, i32 sfx);

extern "C" void DeletePlatinst(i32 handle);

extern "C" void NewTerrPlatformsOff(void);

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern f32 g_unklb1x009ca98c;
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern ZIPUPSTATE *ZipUp_State;
static char *ZipUp_OutputNames[2] = {"Active", "InUse"};

i32 ZipUp_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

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

static void ZipUp_ResetUnk005e08b0(ZIPUP *zipup) {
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
        ZipUp_ResetUnk005e08b0(zipup);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            zipup->visible = (progress->visible[word] & bit) != 0;
            zipup->active = (progress->active[word] & bit) != 0;
        }
    }
}

struct Unk5fd7a0Ent {
    u8 pad0[0x10 - 0x0];
    f32 pos[9];
    u8 pad34[0x68 - 0x34];
    u16 flags;
    u8 pad6a[0x6c - 0x6a];
    f32 lim[2];
    u8 pad74[0x104 - 0x74];
};

struct Unk5fd7a0World {
    u8 gap0[0x4764 - 0x0];
    Unk5fd7a0Ent *ents;
    i32 count;
};

struct Unk5fd7a0Mid {
    char pad0[0x24];

    struct {
        char pad0[0xf8];
        u32 flags;
    } *inner;
};

struct Unk5fd7a0Obj {
    char pad0[0x54];
    Unk5fd7a0Mid *mid;
};

// from lb1 gameapi/unk_005fcc40.cpp
Unk5fd7a0Ent *FUN_005e0b10(Unk5fd7a0World *world, void *pos, f32 radius, f32 *out_dist, i32 *out_slot, u8 *obj) {
    Unk5fd7a0Ent *e = world->ents;
    f32 best;
    i32 i;
    Unk5fd7a0Ent *result;
    if (e == NULL) {
        return NULL;
    }
    best = radius + 0.25;
    result = NULL;
    i = 0;
    best = best * best;
    if (world->count > 0) {
        do {
            if (obj != NULL) {
                u32 fl = e->flags;
                if (!(fl & 0x40) || !(fl & 0x80)) {
                    goto next;
                }
                if (fl & 0x20) {
                    if (!(((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x80000000)) {
                        goto next;
                    }
                    if (!(*(u32 *)(obj + 0x137c) & 0x100000)) {
                        goto run;
                    }
                    goto next;
                } else {
                    if (((Unk5fd7a0Obj *)obj)->mid->inner->flags & 0x80000000) {
                        if (!(*(u32 *)(obj + 0x137c) & 0x100000)) {
                            goto next;
                        }
                    }
                    if (!(fl & 2) && obj[0x24c] != 0xff) {
                        goto next;
                    }
                }
            }
        run: {
            i32 k;
            for (k = 0; k < 3; k++) {
                nuvec_s v;
                f32 d;
                if (obj != NULL) {
                    if (k == 1) {
                        continue;
                    }
                    if (k == 2 && !(e->flags & 8)) {
                        continue;
                    }
                    i32 other = k != 0;
                    if (e->lim[other] != 2000000.0) {
                        v.y = e->lim[other];
                    } else {
                        v.y = e->pos[k * 3 + 1];
                    }
                } else {
                    v.y = e->pos[k * 3 + 1];
                }
                v.x = e->pos[k * 3];
                v.z = e->pos[k * 3 + 2];
                d = NuVecDistSqr((nuvec_s *)pos, &v, 0);
                if (d < best) {
                    best = d;
                    result = e;
                    if (out_slot != NULL) {
                        *out_slot = k;
                    }
                }
            }
        }
        next:
            i++;
            e++;
        } while (i < world->count);
    }
    if (out_dist != NULL) {
        *out_dist = best;
    }
    return result;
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

struct Unklb1x_5fd_7a0Mid {
    char pad0[0x24];

    struct {
        char pad0[0xf8];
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
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x50 - 8]; // 0x08
    Unk_GameObject50 *model;  // 0x50

    struct {
        u8 pad0[4];
        u32 model_flags;
        u8 pad8[0x24 - 8];

        struct {
            u8 pad0[0xc4];
            f32 jump_duration;
            u8 padc8[0x144 - 0xc8];
            u32 flags144;
            u32 flags148;
        } *game_character;
    } *character_data;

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
    u32 player_active : 1;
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
    u8 pad97c[0x980 - 0x97c];
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration;      // 0x988
    f32 airborne_action_timer; // 0x98c
    u8 pad990[0x9a8 - 0x990];
    ZIPUP *zipup; // 0x9a8
    u8 pad9ac[0x9b4 - 0x9ac];
    i16 saved_pitch; // 0x9b4
    u8 pad9b6[0x9ba - 0x9b6];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state; // 0x9c8
    u8 pad9c9[0x9cc - 0x9c9];
    u32 b9e4_0 : 5;
    u32 on_zipup : 1;
    u32 b9e4_6 : 1;
    u32 b9e4_7 : 2;
    u32 b9e4_9 : 1;
    u32 b9e4_10 : 22;
    u8 pad9d0[0x1114 - 0x9d0];
    Unk_GameObject112c *input; // 0x1114
    u8 pad1118[0x1190 - 0x1118];
    f32 f1190; // 0x1190
    u8 pad1194[0x11fc - 0x1194];
    f32 fall_animation_timer; // 0x11fc
    u8 pad1200[0x1298 - 0x1200];
    u8 jump_variant_state; // 0x1298
    u8 pad1299[0x137c - 0x1299];
    u32 b1418_0 : 22;
    u32 b1418_22 : 1;
    u32 b1418_23 : 9;
    u8 pad1380[0x1384 - 0x1380];
    u8 use_action; // 0x1384
    u8 pad1385[0x13a4 - 0x1385];
    nuvec_s target_velocity; // 0x13a4
    u8 pad13b0[0x150c - 0x13b0];
    i16 id; // 0x150c
    u8 pad150e[0x15ae - 0x150e];
    i16 land_animation; // 0x15ae
};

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

extern GameObject_s *Player[8];
i32 ActivePlayerInRange(nuvec_s *position, float range_squared, float *distance_squared);

// from lb1 gameapi/unk_005fcc40.cpp
i32 ZipUps_UpdateHint(HINT_s *hint) {
    if (hint->b16) {
        return 0;
    }
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (world == NULL || world->zipups == NULL) {
        return 0;
    }
    if (world->area != NULL && (world->area->flags & 0x40)) {
        return 0;
    }
    ZIPUP *zipup = world->zipups;
    for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
        if (zipup->config5) {
            for (i32 j = 0; j < 8; j++) {
                if (Player[j] != NULL && (Player[j]->flags1fc & 0x80) && (Player[j]->p54->p24->flags144 & 0x80000000) &&
                    !(Player[j]->flags1418 & 0x100000)) {
                    if (NuVecDistSqr(&Player[j]->lower_position, &zipup->lower_position, 0) < 0.25f) {
                        return 1;
                    }
                    if (zipup->has_upper && NuVecDistSqr(&Player[j]->lower_position, &zipup->upper_position, 0) < 0.25f) {
                        return 1;
                    }
                }
            }
        } else if ((ZipUp_State->flags & 2) && zipup->active) {
            if (ActivePlayerInRange(&zipup->lower_position, 2.0f, NULL)) {
                return 1;
            }
        }
    }
    return 0;
}

struct ZipDrawView {
    u8 pad0[0x10 - 0x0];
    nuvec_s pos[2];
    u8 pad28[0x6c - 0x28];
    f32 y[2];
    u16 rotx[2];
    u16 rotz[2];
};

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// from lb1 gameapi/unk_005fcc40.cpp
static void ZipUp_DrawFloorTarget(ZipDrawView *z, i32 idx, WORLDINFO_s *world, u16 angle, f32 alpha, i32 slot) {
    numtx_s mtx;
    nuvec_s v;
    if (slot == -1) {
        return;
    }
    if (world->lev_objs[slot].active == 0) {
        return;
    }
    i32 b = idx != 0;
    NuMtxSetRotationY(&mtx, angle);
    NuMtxRotateZ(&mtx, z->rotz[b]);
    NuMtxRotateX(&mtx, z->rotx[b]);
    v.x = z->pos[idx].x;
    v.y = z->y[b];
    v.z = z->pos[idx].z;
    NuMtxTranslate(&mtx, &v);
    NuSpecialDrawAtAlpha(&world->lev_objs[slot].special, &mtx, alpha);
}

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

void ZipUp_DrawFloorTarget(ZipDrawView *z, i32 idx, WORLDINFO_s *world, u16 angle, f32 alpha, i32 slot);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// from lb1 gameapi/unk_005fcc40.cpp
void ZipUps_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    ZIPUP *zipup;
    u16 spin;
    f32 alpha;
    i32 i;
    numtx_s mtx;
    if (world == NULL) {
        return;
    }
    zipup = world->zipups;
    if (zipup == NULL) {
        return;
    }
    spin = (u16)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
    alpha = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 0.2f + 0.8f;
    for (i = 0; i < world->zipup_count; i++, zipup++) {
        ZIPUPSTATE *st;
        nuvec_s v;
        nuvec_s sum;
        if (!zipup->active || !zipup->visible) {
            continue;
        }
        st = ZipUp_State;
        if (zipup->config5) {
            if (zipup->config4 && st->hook != 0xffff && world->lev_objs[(i16)st->hook].active != 0) {
                if (!(st->flags & 1)) {
                    NuMtxSetRotationX(&mtx, zipup->hook_x_rotation);
                    NuMtxRotateY(&mtx, zipup->hook_y_rotation);
                    NuMtxTranslate(&mtx, &zipup->hook_origin);
                    NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special, &mtx);
                } else {
                    v.x = 0.0f;
                    v.y = st->hook_y;
                    v.z = st->hook_z;
                    NuVecRotateY(&v, &v, (u16)zipup->facing_angle);
                    NuVecAdd(&sum, &zipup->lower_position, &v);
                    NuMtxSetTranslation(&mtx, &sum);
                    NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special, &mtx);
                    if (zipup->has_upper && ((ZipUp_State)->flags & 1)) {
                        NuVecRotateY(&v, &v, 0x8000);
                        NuVecAdd(&sum, &zipup->upper_position, &v);
                        NuMtxSetTranslation(&mtx, &sum);
                        NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special, &mtx);
                    }
                }
            }
            st = ZipUp_State;
            if (st->sfx == -1) {
                ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 0, world, spin, alpha, (i16)st->swirl_b);
                if (zipup->has_upper) {
                    ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 2, world, spin, alpha, (i16)(ZipUp_State)->swirl_b);
                }
            }
            st = ZipUp_State;
            if ((i16)st->marker == -1 || world->lev_objs[(i16)st->marker].active == 0) {
                continue;
            }
            if (zipup->lower_b80 != 2) {
                mtx = zipup->lower_mtx;
                NuSpecialDrawAt(&world->lev_objs[(i16)st->marker].special, &mtx);
                if (zipup->lower_b80 == 0) {
                    st = ZipUp_State;
                    if (st->marker_alt != 0xffff && world->lev_objs[(i16)st->marker_alt].active != 0) {
                        NuSpecialDrawAt(&world->lev_objs[(i16)st->marker_alt].special, &mtx);
                    }
                }
            }
            st = ZipUp_State;
            if (st->flags & 8) {
                v.x = zipup->lower_mtx.m30;
                v.y = zipup->lower_mtx.m31 + (f64)0.005f;
                v.z = zipup->lower_mtx.m32;
                FloorTarget_Draw(world, &v, 0, 0, 1.0f, 1.0f, -1, -1);
            }
            if (!zipup->has_upper) {
                continue;
            }
            if (zipup->upper_b81 != 2) {
                mtx = zipup->upper_mtx;
                NuSpecialDrawAt(&world->lev_objs[(i16)(ZipUp_State)->marker].special, &mtx);
                if (zipup->upper_b81 == 0) {
                    st = ZipUp_State;
                    if (st->marker_alt != 0xffff && world->lev_objs[(i16)st->marker_alt].active != 0) {
                        NuSpecialDrawAt(&world->lev_objs[(i16)st->marker_alt].special, &mtx);
                    }
                }
            }
            st = ZipUp_State;
            if (st->flags & 8) {
                v.x = zipup->upper_mtx.m30;
                v.y = zipup->upper_mtx.m31 + (f64)0.005f;
                v.z = zipup->upper_mtx.m32;
                FloorTarget_Draw(world, &v, 0, 0, 1.0f, 1.0f, -1, -1);
            }
            continue;
        }
        if (zipup->config4 && st->hook != 0xffff && world->lev_objs[(i16)st->hook].active != 0) {
            EnableShadowMapRendering(0);
            NuMtxSetRotationX(&mtx, zipup->hook_x_rotation);
            NuMtxRotateY(&mtx, zipup->hook_y_rotation);
            NuMtxTranslate(&mtx, &zipup->hook_origin);
            NuSpecialDrawAt(&world->lev_objs[(i16)ZipUp_State->hook].special, &mtx);
            ResetShadowMapRendering();
        }
        st = ZipUp_State;
        if ((st->flags & 2) && zipup->config1 && st->endpoint != 0xffff && world->lev_objs[(i16)st->endpoint].active != 0) {
            NuMtxSetTranslation(&mtx, &zipup->lower_position);
            NuSpecialDrawAtAlpha(&world->lev_objs[(i16)(ZipUp_State)->endpoint].special, &mtx, 1.0f);
            if (zipup->has_upper) {
                NuMtxSetTranslation(&mtx, &zipup->upper_position);
                NuSpecialDrawAtAlpha(&world->lev_objs[(i16)(ZipUp_State)->endpoint].special, &mtx, 1.0f);
            }
            if (zipup->config2) {
                st = ZipUp_State;
                ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 0, world, spin, alpha, (i16)st->swirl_a);
                if (zipup->has_upper) {
                    ZipUp_DrawFloorTarget((ZipDrawView *)zipup, 2, world, spin, alpha, (i16)(ZipUp_State)->swirl_a);
                }
            }
        }
    }
}

void ZipUps_Draw(void *world, void *unused, f32 dt);

static void ZipUp_SetVisible(ZIPUP *zipup, i32 visible) {
    zipup->visible = visible != 0;
    if (zipup->visible) {
        if (ZipUp_State->sfx == -1) {
            return;
        }
        if (zipup->lower_sfx == -1 && zipup->lower_b80 != 2) {
            zipup->lower_sfx = NewPlatPickupInst(&zipup->lower_mtx, ZipUp_State->sfx);
        }
        if (zipup->has_upper && zipup->upper_sfx == -1 && zipup->upper_b81 != 2) {
            zipup->upper_sfx = NewPlatPickupInst(&zipup->upper_mtx, ZipUp_State->sfx);
        }
    } else {
        if (zipup->lower_sfx != -1) {
            DeletePlatinst(zipup->lower_sfx);
            zipup->lower_sfx = -1;
        }
        if (zipup->upper_sfx != -1) {
            DeletePlatinst(zipup->upper_sfx);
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

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);

// from lb1 gameapi/unk_005fcc40.cpp
i32 ZipUps_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    i32 i = 0;
    if (world->zipup_count == 0) {
        i32 version = EdFileReadInt();
        world->zipup_count = EdFileReadInt();
        for (i = 0; i < world->zipup_count; i++) {
            EdFileRead(world->zipups[i].name, 0x10);
            EdFileReadNuVec(&world->zipups[i].lower_position);
            EdFileReadNuVec(&world->zipups[i].hook_origin);
            EdFileReadNuVec(&world->zipups[i].upper_position);
            world->zipups[i].hook_x_rotation = EdFileReadUnsignedShort();
            world->zipups[i].hook_y_rotation = EdFileReadUnsignedShort();
            world->zipups[i].config0 = EdFileReadUnsignedChar() != 0;
            world->zipups[i].config1 = EdFileReadUnsignedChar() != 0;
            world->zipups[i].has_upper = EdFileReadUnsignedChar() != 0;
            if (version >= 2) {
                world->zipups[i].config4 = EdFileReadUnsignedChar() != 0;
            } else {
                world->zipups[i].config4 = 1;
            }
            if (version >= 3) {
                world->zipups[i].config5 = EdFileReadUnsignedChar() != 0;
            } else {
                world->zipups[i].config5 = 0;
            }
            if (version >= 4) {
                world->zipups[i].config2 = EdFileReadUnsignedChar() != 0;
            } else {
                world->zipups[i].config2 = 1;
            }
            if (version >= 5) {
                world->zipups[i].b10 = EdFileReadUnsignedChar() != 0;
            } else {
                world->zipups[i].b10 = 0;
            }
            if (version >= 6) {
                world->zipups[i].lower_b80 = EdFileReadUnsignedChar();
                world->zipups[i].upper_b81 = EdFileReadUnsignedChar();
            } else {
                world->zipups[i].lower_b80 = 0;
                world->zipups[i].upper_b81 = 0;
            }
            world->zipups[i].lower_sfx = -1;
            world->zipups[i].upper_sfx = -1;
        }
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005fcc40.cpp
static void ZipUp_RestartSfx(ZIPUP *zipup) {
    if (zipup->lower_sfx != -1) {
        DeletePlatinst(zipup->lower_sfx);
        zipup->lower_sfx = -1;
    }
    if (zipup->upper_sfx != -1) {
        DeletePlatinst(zipup->upper_sfx);
        zipup->upper_sfx = -1;
    }
    if (zipup->config5 && ZipUp_State->sfx != -1) {
        if (zipup->lower_b80 != 2 && zipup->lower_sfx == -1) {
            zipup->lower_sfx = NewPlatPickupInst(&zipup->lower_mtx, ZipUp_State->sfx);
        }
        if (zipup->has_upper && zipup->upper_b81 != 2 && zipup->upper_sfx == -1) {
            zipup->upper_sfx = NewPlatPickupInst(&zipup->upper_mtx, ZipUp_State->sfx);
        }
    }
}

// from lb1 gameapi/unk_005fcc40.cpp
void ZipUps_InitTerrain(WORLDINFO_s *world) {
    for (i32 i = 0; i < world->zipup_count; i++) {
        ZipUp_RestartSfx(&world->zipups[i]);
    }
}

// from saga-pc legogame/zipup.cpp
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

struct Unk5fead0Tbl {
    char pad0[0x14];
    i32 flag[1];
};

struct Unk5fead0Inner {
    u8 gap0[0x180 - 0x0];
    i8 idx180;
    u8 pad181[0x184 - 0x181];
    i8 idx184;
    u8 pad185[0x192 - 0x185];
    i8 idx192;
};

struct Unk5fead0Mid {
    char pad0[0x24];
    Unk5fead0Inner *inner;
};

struct Unk5fead0Locator {
    char pad0[0x30];
    nuvec_s translation;
    f32 pad3c;
};

struct Unk5fead0Obj {
    char pad0[0x50];
    Unk5fead0Tbl *tbl;
    Unk5fead0Mid *mid;
    char pad58[0x80 - 0x58];
    f32 x80, y84, z88;
    char pad8c[0xb0 - 0x8c];
    f32 yb0;
    char padb4[0x258 - 0xb4];
    u8 flag258;
    char pad259[0xb80 - 0x259];
    Unk5fead0Locator locators[1];
};

// from lb1 gameapi/unk_005fcc40.cpp
static void FUN_005e1d50(Unk5fead0Obj *obj, nuvec_s *out) {
    i32 joint;

    Unk5fead0Inner *in = obj->mid->inner;
    if ((joint = in->idx192) != -1 && obj->tbl->flag[joint] != 0 && obj->flag258 != 0) {
        *out = obj->locators[joint].translation;
    } else if ((joint = in->idx184) != -1 && obj->tbl->flag[joint] != 0 && obj->flag258 != 0) {
        *out = obj->locators[joint].translation;
    } else if ((joint = in->idx180) != -1 && obj->tbl->flag[joint] != 0 && obj->flag258 != 0) {
        *out = obj->locators[joint].translation;
    } else {
        out->x = obj->x80;
        out->y = obj->y84 + obj->yb0;
        out->z = obj->z88;
    }
}

void Unk_InlineUser_005e1d50(Unk5fead0Obj *obj, nuvec_s *out) {
    FUN_005e1d50(obj, out);
}

i32 Unk_InlineUser_005e0cc0(ZIPUP_5e0cc0 *zipup) {
    return ZipUpFree(zipup);
}

void ZipUp_Activate(GIZMO *gizmo, i32 active) {
    ZIPUP_5e0540 *zipup = (ZIPUP_5e0540 *)gizmo->object;
    if (active) {
        zipup->direction = 0;
        zipup->flags |= 0x40;
    } else {
        zipup->flags &= ~0x40;
    }
}

void ZipUp_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ZIPUP *zipup = (ZIPUP *)gizmo->object;
        if (zipup != NULL) {
            ZipUp_SetVisible(zipup, visible);
        }
    }
}

i32 ZipUps_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_zipups;
    }
    return 0;
}

void ZipUps_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->zipup_count; i++) {
        if (NuStrLen(world->zipups[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->zipups[i]);
        }
    }
}

char *ZipUp_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((ZIPUP *)gizmo->object)->name : NULL;
}

void *ZipUps_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(ZIPUPPROGRESS));
}

void ZipUps_ClearProgress(void *world, void *progress_ptr) {
    ZIPUPPROGRESS *progress = (ZIPUPPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

char *ZipUp_GetOutputName(GIZMO *gizmo, i32 output) {
    if ((u32)output <= 1) {
        return ZipUp_OutputNames[output];
    }
    return NULL;
}

i32 ZipUp_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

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
i32 zipup_gizmotype_id = -1;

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

extern Unk5e2ae0Mtl *g_unk00acc324;
struct numtl_s;

extern "C" numtl_s *NuMtlCreate3D(i32 count);
struct numtl_s;

extern "C" void NuMtlUpdate(numtl_s *mtl);

extern "C" i32 NuTexRead(char *path, VARIPTR *buffer, void *tex);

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

extern f32 g_unk00935c84;
extern u32 g_unk00935d40;
extern f32 g_unk00acc3a4;

extern "C" i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material);

void FUN_005e2c10(nuvec_s *start, nuvec_s *end, f32 scale, void *mtl, f32 t, f32 g, f32 spacing, f32 width) {
    f32 m[16];
    nuvec_s d;
    u16 ax;
    u16 az;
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

struct Unk5ffa50Vtx {
    f32 pos[3];
    f32 nrm[3];
    u32 col;
    f32 u, v;
};

extern i32 g_unk0096055c;
void FUN_005fead0(Unk5fead0Obj *obj, nuvec_s *out);

struct Unk5ff920Mtl {
    char pad0[0x40];
    u32 flags40;
    char pad44[0x70 - 0x44];
    f32 f70;
    i16 s74;
};

extern Unk5ff920Mtl *g_unk00aca5b0;
extern i32 g_unk00960560;

// from lb1 gameapi/grabber_unk.cpp
void Unk_005e3250(void) {
}
