// gameapi/unk_005c4a60.cpp: ported from lb1.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include <string.h>
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x78 - 0x60];
    f32 f78;                   // 0x78
    u32 animation_flags;       // 0x7c
    i32 effect_flags;          // 0x80
    f32 f84;                   // 0x84
    f32 animation_start_frame; // 0x88
    f32 animation_end_frame;   // 0x8c
    f32 animation_base_frame;  // 0x90
    f32 f94;                   // 0x94
    f32 f98;                   // 0x98
    f32 f9c;                   // 0x9c
    u8 pada0[0xa4 - 0xa0];
    i16 particle_types[9];          // 0xa4
    u16 count;                      // 0xb6
    u8 anti_node_data[0xdc - 0xb8]; // 0xb8
    char name[0x20];                // 0xdc
    u8 bfc;                         // 0xfc
    u8 bfd;                         // 0xfd
    u8 bfe;                         // 0xfe
    i8 bff;                         // 0xff
    u8 b100;                        // 0x100
    u8 pad101[0x102 - 0x101];
    i16 sfx0; // 0x102
    i16 sfx1; // 0x104
    i8 b106;  // 0x106
    u8 pad107[0x10c - 0x107];
};

typedef struct NUINSTANIM_UNK_s {
    u8 pad0[0x40];
    f32 tfactor; // 0x40
    f32 tfirst;  // 0x44
    u8 pad48[0x4c - 0x48];
    f32 ltime;         // 0x4c
    u32 playing : 1;   // 0x50
    u32 bits1 : 2;     // 0x50 bits 1-2
    u32 repeating : 1; // 0x50 bit 3
    f32 fparam1;       // 0x54
    u8 pad58[0x5c - 0x58];
    u16 anim_ix; // 0x5c
} NUINSTANIM_UNK;

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 a, i32 b);

typedef struct UNK005d2350_s {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 blowup_sfx; // 0xec
} UNK005d2350;

UNK005d2350 *Unk005d2350(i32 id);

void Blowup_Reset(GIZMOBLOWUP_s *blowup);
struct nuvec_s;

#define CABLE_P4(p) (*(u8 **)((u8 *)(p)->cable157c + 4))
#define CABLE_FLAGS(c) ((*(u8 **)(*(u8 **)((c) + 0x54) + 0x24))[0x144])

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

typedef struct TRANSFORM_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
} TRANSFORM_TYPE_s;

TRANSFORM_TYPE_s *TransformTypes;
i32 NumTransformTypes;

void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count) {
    NumTransformTypes = 0;
    if (types != NULL && count >= 1 && count <= 3) {
        TransformTypes = types;
        for (; types->name != NULL; types++) {
            NumTransformTypes++;
            *types->id = NumTransformTypes;
        }
    }
}

void Blowup_Activate(GIZMO *gizmo, i32 enabled) {
    if (gizmo == NULL) {
        return;
    }
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)gizmo->object;
    if (!blowup->activated && enabled) {
        blowup->b122_0 = 0;
    }
    blowup->activated = enabled != 0;
    blowup->b122_5 = enabled != 0;
    NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&blowup->type->animated_special);
    if (anim != NULL) {
        if (!enabled) {
            anim->playing = 0;
            return;
        }
        if (blowup->anim_playing) {
            anim->playing = 1;
        }
    }
    if (enabled) {
        Blowup_Reset(blowup);
        if (blowup->type->sfx1 != -1) {
            GameAudio_PlaySfxById(blowup->type->sfx1, &blowup->mid_position, 0, 0);
        }
    }
}

i32 Blowup_ActivateRev(GIZMO *gizmo, i32 active, i32 flags) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 1;
    }
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)gizmo->object;
    if (flags & 1) {
        if (blowup->activated) {
            return active;
        }
        return active == 0;
    }
    Blowup_Activate(gizmo, active == 0);
    return 1;
}

typedef struct BLOWUPPROGRESS_s {
    u32 blown_up[16];  // 0x00
    u32 activated[16]; // 0x40
    u32 visible[16];   // 0x80
    u32 secondary[16]; // 0xc0
    u32 b122[16];      // 0x100
    u32 f140[16];      // 0x140
} BLOWUPPROGRESS;

i32 GizBlowup_InitSingleTerrain(GIZMOBLOWUP_s *blowup);
void GizBlowup_DeleteSingleTerrain(GIZMOBLOWUP_s *blowup);
extern "C" void GizBlowup_DeleteTerrain();
extern "C" void GizBlowup_InitTerrain();

// from lb1 gameapi/gizmoblowups_unk.cpp
void Blowups_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    BLOWUPPROGRESS *progress = (BLOWUPPROGRESS *)progress_ptr;
    if (world == NULL) {
        return;
    }
    GIZMOBLOWUP_s *blowup = world->gizmo_blowups;
    if (blowup != NULL) {
        for (i32 i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
            Blowup_Reset(blowup);
            if (progress != NULL && i < 512) {
                i32 word = i / 32;
                u32 bit = 1 << (i & 31);
                blowup->blown_up = (progress->blown_up[word] & bit) != 0;
                i32 was_visible = blowup->visible;
                blowup->visible = (progress->visible[word] & bit) != 0;
                if (!was_visible) {
                    if (blowup->visible) {
                        GizBlowup_InitSingleTerrain(blowup);
                    }
                } else if (!blowup->visible) {
                    GizBlowup_DeleteSingleTerrain(blowup);
                }
                blowup->activated = (progress->activated[word] & bit) != 0;
                blowup->secondary = (progress->secondary[word] & bit) != 0;
                blowup->b122_0 = (progress->b122[word] & bit) != 0;
                blowup->b122_5 = (progress->f140[word] & bit) != 0;
            }
            if (blowup->blown_up) {
                blowup->fc8 = 0.0f;
            }
        }
    }
    GizBlowup_DeleteTerrain();
    GizBlowup_InitTerrain();
}

void SetLevelLights(void *rtl_set, f32 scale);

struct Unk5d87d0Vec {
    i32 x;
    i32 y;
    i32 z;
};

struct PLAYERITEMTYPE_s {
    u8 pad0[0x30 - 0x0];
    u64 flags;
    u8 pad38[0xf4 - 0x38];
    Unk5d87d0Vec v0f4;
    u8 pad100[0x10c - 0x100];
};

PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);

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
#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
extern "C" f32 NuAnimEndFrameOld(void *anim);
extern nugscn_s *things_scene;
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);
i32 MatrixReflection(numtx_s *m, i32 axis, f32 a, f32 b, numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 a);
extern "C" void NuRndrEndReflectionRender(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
void GizmoBlowupGenDecalMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m, i32 alternate);
void GizmoBlowupGenShadowMatrix(GIZMOBLOWUP_s *blowup, numtx_s *m);
extern i32 g_unk0093620c;
extern f32 g_unk00938994[];
extern void (*g_unklb1x00ac9ffc)(i32, void *, void *, f32);
extern void (*g_unk00ac93a4)(GIZMOBLOWUP_s *blowup);

// from lb1 gameapi/gizmoblowups_unk.cpp
void GizmoBlowupBurstDraw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZMOBLOWUP_s *blowup;
    nuvec_s saved;
    nuvec_s scale;
    numtx_s m;
    numtx_s draw_m;
    i32 tint = -1;
    f32 maxdist2 = world->f525c * world->f525c;
    blowup = world->gizmo_blowups;
    SetLevelLights(world->rtl_set, 1.0f);
    for (i32 i = 0; i < world->gizmo_blowup_count;) {
        GIZMOBLOWUPTYPE_s *type = blowup->type;
        PLAYERITEMTYPE_s *info = PlayerItemType_FindFromIx(type->b106);
        GIZMOBLOWUP_s *decal = blowup;
        GIZMOBLOWUP_s *shadow = blowup;
        GIZMOBLOWUP_s *burst = blowup;
        for (i32 j = 0; j < type->count; j++, i++, blowup++) {
            if (blowup->draw_flags & 0x800000) {
                blowup->b15 = 1;
                NuCameraTransformScreenClip(&blowup->screen_pos, &blowup->position, 1, NULL);
                continue;
            }
            scale.x = scale.y = scale.z = blowup->scale;
            f32 dx = blowup->mid_position.x - GameCam->position.x;
            f32 dz = blowup->mid_position.z - GameCam->position.z;
            if (dx * dx + dz * dz > maxdist2 || !blowup->visible || blowup->b29) {
                continue;
            }
            i32 prev = tint;
            if (!blowup->activated) {
                tint = -1;
            } else if (blowup->b122_7) {
                tint = 1;
            } else {
                if (blowup->sa8 != 0 && (info == NULL || (info->flags & 0x800000000ULL))) {
                    tint = i & 3;
                    if (blowup->b15 && info != NULL && (info->flags & 0x1000000000ULL) && blowup->respawn_timer <= 1.0f &&
                        g_unk0093620c != -1 && world->lev_objs[g_unk0093620c].active) {
                        f32 sign = (i & 1) ? 1.0f : -1.0f;
                        NuMtxSetRotationZ(
                            &m, (i32)((((i & 3) << 14) - (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0f * 65536.0f)) * sign));
                        NuMtxMulR(&m, &m, &GameCam->render_mtx);
                        NuMtxTranslate(&m, &blowup->mid_position);
                        NuSpecialDrawAt(&world->lev_objs[g_unk0093620c].special, &m);
                    }
                } else {
                    tint = -1;
                }
            }
            if (tint != prev || blowup->b122_7) {
                SetLevelLights(world->rtl_set, tint != -1 ? g_unk00938994[tint] : 1.0f);
            }
            if (blowup->draw_flags & 0x20000) {
                ResetShadowMapRendering();
            } else {
                EnableShadowMapRendering(0);
            }
            NUINSTANIM_UNK *anim = (NUINSTANIM_UNK *)NuSpecialGetInstAnim(&type->animated_special);
            if (anim != NULL) {
                if (blowup->b19) {
                    f32 end_frame = NuAnimEndFrameOld(blowup->type->animated_special.scene->instance_animation_data[anim->anim_ix]);
                    f32 frame = blowup->type->animation_base_frame;
                    if (blowup->fd4 + frame > end_frame) {
                        frame = blowup->fd4 + frame - end_frame;
                        frame += anim->tfirst;
                    } else {
                        frame = blowup->fd4 + frame;
                    }
                    if (blowup->type->animation_flags & 0x2000) {
                        EvalAnim(&type->animated_special, frame, &m, 1);
                    } else if (blowup->b22) {
                        EvalAnim(&type->animated_special, frame, &m, 0);
                        NuMtxMulVU0(&m, &m, (numtx_s *)blowup);
                    } else {
                        EvalAnim(&type->animated_special, blowup->fc8, &m, 0);
                        saved = blowup->position;
                        blowup->position = v000;
                        NuMtxMulVU0(&m, (numtx_s *)blowup, &m);
                        blowup->position = saved;
                        NuMtxTranslate(&m, &blowup->position);
                    }
                    if (NuSpecialDrawAt(&type->animated_special, &m)) {
                        blowup->b15 = 1;
                    } else {
                        blowup->b15 = 0;
                    }
                    draw_m = m;
                    if (blowup->b15) {
                        NuCameraTransformScreenClip(&blowup->screen_pos, (nuvec_s *)&m.m30, 1, NULL);
                    }
                } else {
                    m = *(numtx_s *)blowup;
                    if (type->animated_special.scene != things_scene) {
                        EvalAnim(&type->animated_special, 0.0f, &m, 0);
                        saved = blowup->position;
                        blowup->position = v000;
                        NuMtxMulVU0(&m, (numtx_s *)blowup, &m);
                        blowup->position = saved;
                        NuMtxTranslate(&m, &blowup->position);
                    }
                    if (NuSpecialDrawAt(&type->animated_special, &m)) {
                        blowup->b15 = 1;
                    } else {
                        blowup->b15 = 0;
                    }
                    draw_m = m;
                    if (blowup->b15) {
                        NuCameraTransformScreenClip(&blowup->screen_pos, (nuvec_s *)&m.m30, 1, NULL);
                    }
                }
            } else {
                m = *(numtx_s *)blowup;
                NuMtxPreScale(&m, &scale);
                if (NuSpecialDrawAt(&type->animated_special, &m)) {
                    blowup->b15 = 1;
                } else {
                    blowup->b15 = 0;
                }
                draw_m = m;
                if (blowup->b15) {
                    NuCameraTransformScreenClip(&blowup->screen_pos, &blowup->position, 1, NULL);
                }
            }
            if (g_unklb1x00ac9ffc != NULL && blowup->b15 && blowup->type->b106 != -1) {
                PLAYERITEMTYPE_s *item = PlayerItemType_FindFromIx(blowup->type->b106);
                if (item != NULL) {
                    g_unklb1x00ac9ffc(0, &m, item, 1000000000.0f);
                }
            }
            ResetShadowMapRendering();
            if (blowup->activated && blowup->b15 && (blowup->draw_flags & 0x10) && g_unk00ac93a4 != NULL) {
                g_unk00ac93a4(blowup);
            }
            if (blowup->draw_flags & 0x40000000) {
                f32 y = draw_m.m31 + blowup->reflect_y;
                if (MatrixReflection(&draw_m, 2, y, blowup->reflect_y, &draw_m)) {
                    NuRndrStartReflectionRender(0);
                    NuSpecialDrawAt(&type->animated_special, &draw_m);
                    NuRndrEndReflectionRender();
                }
            }
        }
        if (NuSpecialExistsFn(&type->decal_special)) {
            for (i32 j = 0; j < type->count; j++, decal++) {
                if (!(decal->draw_flags & 0x400) && decal->blown_up) {
                    GizmoBlowupGenDecalMatrix(decal, &m, 0);
                    NuSpecialDrawAt(&type->decal_special, &m);
                }
            }
        }
        if (NuSpecialExistsFn(&type->shadow_special)) {
            for (i32 j = 0; j < type->count; j++, shadow++) {
                if (shadow->activated && !(shadow->draw_flags & 0x20000)) {
                    GizmoBlowupGenShadowMatrix(shadow, &m);
                    NuSpecialDrawAt(&type->decal_special, &m);
                }
            }
        }
        if (NuSpecialExistsFn(&type->burst_special)) {
            for (i32 j = 0; j < type->count; j++, burst++) {
                if (burst->blown_up) {
                    NuSpecialDrawAt(&type->burst_special, (numtx_s *)burst);
                }
            }
        }
    }
    if (tint != -1) {
        SetLevelLights(world->rtl_set, 1.0f);
    }
    ResetShadowMapRendering();
}

i32 Blowup_GetMaxGizmos(void *world_ptr);
void Blowup_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused);
void GizmoBlowupEarlyUpdate(void *world_ptr, void *unused, f32 dt);
void GizmoBlowupLateUpdate(void *world_ptr, void *unused, f32 dt);
void GizmoBlowupBurstDraw(void *world_ptr, void *unused, f32 dt);
char *Blowup_GetGizmoName(GIZMO *gizmo);
char *Blowup_GetOutputName(GIZMO *gizmo, i32 output_index);
i32 Blowup_GetVisibility(GIZMO *gizmo);
nuvec_s *GizmoBlowup_GetPos(GIZMO *gizmo);
void *Blowup_AllocateProgressData(variptr_u *buffer, variptr_u *buffer_end);
void Blowup_ClearProgress(void *world, void *progress_ptr);
void Blowup_StoreProgress(void *world_ptr, void *unused, void *progress_ptr);
void *gizmoblowup_reservebuffers(void *world_ptr);
i32 gizmoblowup_Load(void *world_ptr, void *unused);
void gizmoblowup_PreLoad(void *world_ptr);
void GizmoBlowups_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void Blowups_Reset(void *world_ptr, void *unused, void *progress_ptr);
i32 Blowup_GetOutput(GIZMO *gizmo, i32 a, i32 b);
i32 Blowup_GetNumOutputs(GIZMO *gizmo);
void GizmoBlowup_GizmoSetVisibility(GIZMO *gizmo, i32 visible);
extern "C" i32 blowup_gizmotype_id;

// from lb1 gameapi/gizmoblowups_unk.cpp
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id) {
    static char *name = "blowup";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(BLOWUPPROGRESS);
    addtype.fns.get_max_gizmos_fn = Blowup_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Blowup_AddGizmos;
    addtype.fns.early_update_fn = GizmoBlowupEarlyUpdate;
    addtype.fns.late_update_fn = GizmoBlowupLateUpdate;
    addtype.fns.draw_fn = GizmoBlowupBurstDraw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Blowup_GetGizmoName;
    addtype.fns.get_output_fn = Blowup_GetOutput;
    addtype.fns.get_output_name_fn = Blowup_GetOutputName;
    addtype.fns.get_num_outputs_fn = Blowup_GetNumOutputs;
    addtype.fns.activate_fn = Blowup_Activate;
    addtype.fns.activate_rev_fn = Blowup_ActivateRev;
    addtype.fns.set_visibility_fn = GizmoBlowup_GizmoSetVisibility;
    addtype.fns.get_visibility_fn = Blowup_GetVisibility;
    addtype.fns.get_pos_fn = GizmoBlowup_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Blowup_AllocateProgressData;
    addtype.fns.clear_progress_fn = Blowup_ClearProgress;
    addtype.fns.store_progress_fn = Blowup_StoreProgress;
    addtype.fns.reset_fn = Blowups_Reset;
    addtype.fns.reserve_buffer_space_fn = gizmoblowup_reservebuffers;
    addtype.fns.load_fn = gizmoblowup_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = GizmoBlowups_AddLevelSfx;
    blowup_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 gameapi/unk_005dfcf0.cpp
void Unk_005c5780(void) {
}

#define CAM_F(o) (*(f32 *)((u8 *)GameCam + (o)))
