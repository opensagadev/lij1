// legogame/unk_004f84e0.cpp: ported from lb1. Its own file in the exe: it has its own copies of the trigonometry helpers and
// of the vector constants.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "legoapi/gizmos/traps/shards.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "nu2api/nucore/nuvuvectype.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" GameObject_s *Player[8];
extern f32 FRAMETIME;

i32 qrand(void);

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
extern CHARCONTEXTINFO_s *CInfo;
extern u32 g_unk00933130;

i32 Cheat_IsOn(CHEAT_s *cheat);

struct Unk004f37e0CInfo {
    char pad0[8];
    u64 flags;
};

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 flags);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void Hint_SetComplete(i32 id);
i32 ObjLandReady(GameObject_s *obj);

extern i32 g_unk00ac9394;
extern "C" GameObject_s *Player[8];
extern i32 g_unk00933c3c;

f32 Unk_InlineUser_004f84e0(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_004f85a0(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/unk_004f28c0.cpp
i32 FUN_004f9910(void) {
    if (g_unk00ac9394 == 0) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        char *obj = (char *)Player[i];
        if (obj != NULL && (*(u8 *)(obj + 0x1fc) & 0x80) && *(i32 *)(obj + 0x1140) == 0 &&
            (g_unk00933c3c == -1 || *(i8 *)(obj + 0x9c5) != g_unk00933c3c)) {
            if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xfc) & 0x2000) {
                return 1;
            }
            char *part = *(char **)(obj + 0x112c);
            if (part != NULL && (*(u8 *)(part + 0xc) & 8)) {
                return 1;
            }
        }
    }
    return 0;
}

extern i32 g_unk009c4aa0;

i32 Cheat_IsOn(CHEAT_s *cheat);

extern CHEAT_s g_unk009099e8[53];

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
u16 SeekRot(u16 current, u16 target, f32 rate);

// from lb1 legogame/unk_004f28c0.cpp
i32 FUN_004f99b0(char *obj) {
    if (g_unk009c4aa0 != 0) {
        char *pad = *(char **)(obj + 0x1114);
        if (*(f32 *)(pad + 0x28) > 0.0f) {
            *(u16 *)(obj + 0x5a) = GamePad_InputAngle((GameObject_s *)obj, (GAMEPAD_s *)pad);
        }
    }
    *(u16 *)(obj + 0x58) = TurnRot(*(u16 *)(obj + 0x58), *(u16 *)(obj + 0x5a), 0x8000, 0);
    *(u16 *)(obj + 0x246) = SeekRot(*(u16 *)(obj + 0x246), *(u16 *)(obj + 0x58), 10.0f);
    *(u16 *)(obj + 0x5a) = *(u16 *)(obj + 0x58);
    return 1;
}

struct nupad_s;

struct BATCREATURE_004f85f0 { // size 0x24
    nuvec_s position;         // 0x00
    nuvec_s direction;        // 0x0c
    f32 f18;
    f32 f1c;
    f32 f20;
};

// A GIZFLOCK, with the fields that the bat swarms set up.
struct BATFLOCK_004f85f0 {
    u8 pad0[0x40];
    BATCREATURE_004f85f0 *creatures; // 0x40
    u16 creature_count;              // 0x44
    u8 pad46[0x48 - 0x46];
    u32 flags;        // 0x48
    nuvec_s position; // 0x4c
    f32 f58;
    f32 f5c;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    f32 f74;
    u16 active_count; // 0x78
    u8 pad7a[0x7c - 0x7a];
    f32 f7c;
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8c;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9c;
    f32 fa0;
    f32 fa4;
    f32 fa8;
    f32 fac;
    void *points;    // 0xb0
    u16 point_count; // 0xb4
    u8 padb6[0xb8 - 0xb6];
    void *pb8;
    u8 padbc[0xd8 - 0xbc];
    f32 fd8;
    f32 fdc;
    f32 fe0;
    nuhspecial_s special; // 0xe4
    u8 padf0[0x16c - 0xf0];
    f32 f16c;
    u8 b170;
    u8 pad171[0x180 - 0x171];
    f32 f180;
    nuvec_s scale; // 0x184
    nuvec_s v190;
    u8 pad19c[0x1a8 - 0x19c];
    u16 b0 : 1; // 0x1a8
    u16 active : 1;
};

struct GizFlockAllocOwner;
struct nugscn_s;
extern f32 g_unk009c4a94[2];
extern BATFLOCK_004f85f0 *g_unk009c4aa4[2];
extern GameObject_s *g_unk009c4aac[2];
extern nuvec_s g_unk009334c8;
extern nugscn_s *things_scene;

char *FUN_006402e0(GizFlockAllocOwner *owner, u16 value);

void FUN_004f85f0(GizFlockAllocOwner *owner) {
    for (i32 i = 0; i < 2; i++) {
        g_unk009c4aa4[i] = (BATFLOCK_004f85f0 *)FUN_006402e0(owner, 25);
        if (g_unk009c4aa4[i] == NULL) {
            return;
        }
        g_unk009c4a94[i] = 0.0f;
        g_unk009c4aac[i] = NULL;
        g_unk009c4aa4[i]->b0 = 0;
        g_unk009c4aa4[i]->active = 0;
        g_unk009c4aa4[i]->b170 = 1;
        g_unk009c4aa4[i]->active_count = g_unk009c4aa4[i]->creature_count;
        g_unk009c4aa4[i]->flags = 0xa007;
        g_unk009c4aa4[i]->f58 = 0.8f;
        g_unk009c4aa4[i]->f64 = g_unk009c4aa4[i]->f58;
        g_unk009c4aa4[i]->f60 = g_unk009c4aa4[i]->f64;
        g_unk009c4aa4[i]->f5c = g_unk009c4aa4[i]->f60;
        g_unk009c4aa4[i]->f9c = 0.5f;
        g_unk009c4aa4[i]->fa0 = 0.0f;
        g_unk009c4aa4[i]->f68 = 0.0f;
        g_unk009c4aa4[i]->f6c = 0.5f;
        g_unk009c4aa4[i]->f70 = 0.0f;
        g_unk009c4aa4[i]->f74 = 0.5f;
        g_unk009c4aa4[i]->f7c = 0.001f;
        g_unk009c4aa4[i]->f80 = 0.1f;
        g_unk009c4aa4[i]->f84 = 0.25f;
        g_unk009c4aa4[i]->f88 = 0.125f;
        g_unk009c4aa4[i]->f8c = 0.1f;
        g_unk009c4aa4[i]->f90 = 0.1f;
        g_unk009c4aa4[i]->f94 = 0.5f;
        g_unk009c4aa4[i]->f98 = 0.1f;
        g_unk009c4aa4[i]->fa4 = 1.0f;
        g_unk009c4aa4[i]->fa8 = 1.0f;
        g_unk009c4aa4[i]->fac = 1.0f;
        g_unk009c4aa4[i]->point_count = 0;
        g_unk009c4aa4[i]->points = NULL;
        g_unk009c4aa4[i]->pb8 = NULL;
        g_unk009c4aa4[i]->fd8 = 0.000001f;
        g_unk009c4aa4[i]->fdc = 0.0f;
        g_unk009c4aa4[i]->fe0 = 1.0f;
        g_unk009c4aa4[i]->f180 = 1.0f;
        g_unk009c4aa4[i]->scale = g_unk009334c8;
        NuSpecialFind(things_scene, &g_unk009c4aa4[i]->special, "bat_low", 1);
        g_unk009c4aa4[i]->f16c = 1.0f;
    }
}

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern "C" nuvec_s v000;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

void FUN_004f88d0(GameObject_s *owner) {
    nuvec_s camera;
    nuvec_s center;
    nuvec_s delta;
    i32 count;
    i32 i;
    i32 j;

    if (owner == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (g_unk009c4aa4[i] == NULL || g_unk009c4aac[i] == owner) {
            return;
        }
        if (g_unk009c4aa4[i]->b0 == 0) {
            break;
        }
    }
    if (i == 2) {
        return;
    }
    camera = GameCam->position;
    camera.y += 0.1f;
    center = v000;
    count = 0;
    for (j = 0; j < HIGHGAMEOBJECT; j++) {
        if ((Obj[j].flags1fc & 0x1000) != 0 && Obj[j].b257 == 0 && Obj[j].b254 != 0 && Obj[j].b24c == -1 && (Obj[j].flags1f8 & 1) != 0) {
            NuVecSub(&delta, &Obj[j].v80, &camera);
            if (NewRayCastScaleYMask(&camera, &delta, 0.0f, 1.0f, 0, 0) == 0) {
                count++;
                NuVecAdd(&center, &center, &Obj[j].position);
            }
        }
    }
    if (count == 0) {
        return;
    }
    g_unk009c4aa4[i]->b0 = 1;
    g_unk009c4a94[i] = 0.0f;
    g_unk009c4aac[i] = owner;
    g_unk009c4aa4[i]->f90 = 0.1f;
    g_unk009c4aa4[i]->f94 = 0.5f;
    NuVecScale(&center, &center, 1.0f / count);
    g_unk009c4aa4[i]->position = center;
    g_unk009c4aa4[i]->position.y += g_unk009c4aa4[i]->f58;
    g_unk009c4aa4[i]->v190 = g_unk009c4aa4[i]->position;
    for (j = 0; j < g_unk009c4aa4[i]->creature_count; j++) {
        g_unk009c4aa4[i]->creatures[j].position = camera;
        delta.x = NuRandFloat() * 2.0 - 1.0;
        delta.y = NuRandFloat() * 2.0 - 1.0;
        delta.z = NuRandFloat() * 2.0 - 1.0;
        NuVecNorm(&g_unk009c4aa4[i]->creatures[j].direction, &delta);
        g_unk009c4aa4[i]->creatures[j].f1c = 0.0f;
        g_unk009c4aa4[i]->creatures[j].f20 = 0.0f;
    }
}

#include "lb1/gameapi/gizmoblowup_unk.h"

extern i32 g_unk009c4aa0;
extern i32 g_unk009c4a9c;
extern i32 g_unk009c48d4;
extern u32 g_unk00933130;
extern i32 g_unk009369bc;

extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

f32 g_unk0091a784 = 1.7f;

// from lb1 batman/unk_004f28c0.cpp
void FUN_004f8c60(WORLDINFO_s *world, GameObject_s *object) {
    GIZMOBLOWUP_s *blowups[0x100];
    GameObject_s *targets[0x40];
    nuvec_s direction;
    nuvec_s delta;
    nuvec_s minimum;
    nuvec_s maximum;
    i32 i;
    i32 count;
    GameObject_s *other;
    GIZMOBLOWUP_s *blowup;

    if (object->b9db == 0x54) {
        if (((i32 *)object->p50->p0c)[object->s9d0] != 0 && AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->s9d0, 1, 0) == NULL) {
            goto done;
        }
        GameAudio_PlaySfx(0x85, &object->v80, 0, 0);
        if (g_unk009c4aa0 != 0 && object->p112c->input_magnitude > 0.0f) {
            object->facing_angle = GamePad_InputAngle(object, (GAMEPAD_s *)object->p112c);
        }
        AddVariableShotDebrisEffect(((APIDEBRISSYS_s *)WORLD->p138)->entries[163].effect, (nuvec_s *)&object->locator_mtx[10].m[12], 8,
                                    0x4000, object->u246 + 0x4000);
        object->f98c += FRAMETIME;
        if (object->f998 < (f64)0.2f && (object->p112c->buttons_held & g_unk00933130) != 0) {
            object->f998 = 0.2f;
        }
        object->f998 -= FRAMETIME;
        if (object->f998 <= 0.0f) {
            object->b9db = -1;
            object->hit_cooldown[4] = 0.75f;
            goto done;
        }
        if (object->f988 > 0.0f && object->f98c > object->f988) {
            object->b9db = -1;
            object->hit_cooldown[4] = 1.0f;
            goto done;
        }
        if (!(object->f98c >= 0.5f)) {
            goto done;
        }
        NuVecRotateY(&direction, &v001, object->u246);
        if (Cheat_IsOn(&g_unk009099e8[47])) {
            minimum.x = object->v80.x - 1.1f;
            minimum.y = object->v80.y - 1.1f;
            minimum.z = object->v80.z - 1.1f;
            maximum.x = object->v80.x + 1.1f;
            maximum.y = object->v80.y + 1.1f;
            maximum.z = object->v80.z + 1.1f;
            count = 0;
            other = Obj;
            for (i = 0; i < HIGHGAMEOBJECT; i++, other++) {
                if (!(other->flags1fc & 1) || !(other->flags1fc & 0x1000)) {
                    continue;
                }
                if (other->b257 != 0 || (other->flags140c & 0x20000000) != 0 || other->b24c != -1 || other->p1158 != NULL ||
                    other->b24d == 0) {
                    continue;
                }
                if ((((Unk004f37e0CInfo *)CInfo)[other->b9db].flags & 0x432008000ULL) != 0) {
                    continue;
                }
                if (other->v80.x < minimum.x || other->v80.x > maximum.x || other->v80.z < minimum.z || other->v80.z > maximum.z ||
                    other->v80.y < minimum.y || other->v80.y > maximum.y) {
                    continue;
                }
                if (g_unk009c4a9c != 0 && Cheat_IsOn(&g_unk009099e8[49]) == 0) {
                    if (NuVecDistSqr(&other->v80, &object->v80, &delta) > 1.21f) {
                        continue;
                    }
                    NuVecNorm(&delta, &delta);
                    f32 dot = NuVecDot(&delta, &direction);
                    if (!(dot >= NuSinApprox(0x5a4f))) {
                        continue;
                    }
                }
                if (count < 0x40) {
                    targets[count++] = other;
                }
            }
            if (count > 0 && ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
                other = targets[qrand() / (0xffff / count + 1)];
                if (ObjHitObj(object, other, 0, 0x40000, 0, 1) != 0) {
                    i32 angle = NuAtan2D(object->position.x - other->position.x, object->position.z - other->position.z);
                    other->u246 = angle;
                    other->yaw58 = angle;
                    other->facing_angle = angle;
                }
            }
        }
        blowup = world->gizmo_blowups;
        if (blowup != NULL) {
            minimum.x = object->v80.x - g_unk0091a784;
            minimum.y = object->v80.y - g_unk0091a784;
            minimum.z = object->v80.z - g_unk0091a784;
            maximum.x = object->v80.x + g_unk0091a784;
            maximum.y = object->v80.y + g_unk0091a784;
            maximum.z = object->v80.z + g_unk0091a784;
            count = 0;
            for (i = 0; i < world->gizmo_blowup_count; i++, blowup++) {
                u32 flags = blowup->flags;
                if ((flags & 1) || !(flags & 0x800000) || !(flags & 0x4000)) {
                    continue;
                }
                if (!(blowup->draw_flags & 0x40) || ((blowup->draw_flags & 0x20) && g_unk009c48d4 == 0)) {
                    continue;
                }
                if (blowup->mid_position.x < minimum.x || blowup->mid_position.x > maximum.x || blowup->mid_position.z < minimum.z ||
                    blowup->mid_position.z > maximum.z || blowup->mid_position.y < minimum.y || blowup->mid_position.y > maximum.y) {
                    continue;
                }
                if (g_unk009c4a9c != 0 && Cheat_IsOn(&g_unk009099e8[49]) == 0) {
                    if (NuVecDistSqr(&blowup->mid_position, &object->v80, &delta) > g_unk0091a784 * g_unk0091a784) {
                        continue;
                    }
                    NuVecNorm(&delta, &delta);
                    f32 dot = NuVecDot(&delta, &direction);
                    if (!(dot >= NuSinApprox(0x5a4f))) {
                        continue;
                    }
                }
                if (count < 0x100) {
                    blowups[count++] = blowup;
                }
            }
            if (count > 0 && ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
                blowup = blowups[qrand() / (0xffff / count + 1)];
                GizmoBlowupBlowup(blowup, 1, 6, 1, 0, 1);
                NewBuzzFrames((nupad_s *)((GAMEPAD_s *)object->p112c)->bound_pad, 2, 0);
                if ((object->flags1fc & 0x80) != 0) {
                    Hint_SetComplete(g_unk009369bc);
                }
            }
        }
    } else if (object->b24d != 0 && ObjLandReady(object) != 0 && (object->p112c->buttons_pressed & g_unk00933130) != 0 &&
               object->hit_cooldown[4] <= 0.0f) {
        object->b9db = 0x54;
        object->s9d0 = 0x9c;
        object->f98c = 0.0f;
        object->f998 = 0.3f;
        if ((object->p54->p24->flags148 & 0x2000) != 0) {
            object->f988 = 4.8f;
        } else {
            object->f988 = 0.0f;
        }
        FUN_004f88d0(object);
    }
done:
    for (i = 0; i < 2; i++) {
        if (g_unk009c4aa4[i] != NULL && g_unk009c4aa4[i]->b0 != 0 && g_unk009c4aac[i] == object) {
            g_unk009c4a94[i] += FRAMETIME;
            if (g_unk009c4a94[i] > 5.0f) {
                if (g_unk009c4a94[i] > 6.5) {
                    g_unk009c4aa4[i]->b0 = 0;
                    g_unk009c4aac[i] = NULL;
                    return;
                }
                maximum = *(nuvec_s *)&GameCam->render_mtx.m20;
                NuVecNeg(&maximum, &maximum);
                maximum.y += 0.4f;
                NuVecAdd(&maximum, &maximum, &GameCam->position);
                g_unk009c4aa4[i]->position = maximum;
                g_unk009c4aa4[i]->v190 = g_unk009c4aa4[i]->position;
                g_unk009c4aa4[i]->f94 = 0.02f;
                g_unk009c4aa4[i]->f90 = 0.02f;
                return;
            }
            GameObject_s *nearest = NULL;
            f32 best_distance = 1000000000.0f;
            for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
                if ((Obj[j].flags1fc & 0x1000) != 0 && Obj[j].b257 == 0 && Obj[j].b254 != 0 && Obj[j].b24c == -1 &&
                    (Obj[j].flags1f8 & 1) != 0) {
                    f32 distance = NuVecDistSqr(&g_unk009c4aa4[i]->position, &Obj[j].v80, NULL);
                    if (distance < best_distance) {
                        if (distance < 0.25f) {
                            return;
                        }
                        best_distance = distance;
                        nearest = &Obj[j];
                    }
                }
            }
            if (nearest != NULL) {
                g_unk009c4aa4[i]->position = nearest->position;
                g_unk009c4aa4[i]->position.y += g_unk009c4aa4[i]->f58;
                g_unk009c4aa4[i]->v190 = g_unk009c4aa4[i]->position;
            }
            return;
        }
    }
}
