// gameapi/unk_00619a40.cpp: ported from lb1.
// gameapi/unk_lb1x00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdlib.h>
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/addpart_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00938964 = 3.0f;
f32 g_unk00938968 = 3.0f;
f32 g_unk0093896c = 2.0f;
f32 g_unk00938970 = 0.1f;
f32 g_unk00938974 = 1.0f;
f32 g_unk00938978 = -6.0f;
i32 g_unk0093897c = 1;
i32 g_unk00938980 = 1;
i32 SuperCarry_PutDownDrop = 1;
f32 SUPERCARRY_JUMPSPEED = 1.4f;
f32 g_unk0093898c = 2.0f;
f32 g_unk00938990 = 2.5f;
f32 g_unk00938994[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk009389a4 = 0.25f;
i32 g_unk009389a8 = 5599;
u16 g_unk009389ac = 70;
u16 g_unk009389b0 = 10;

struct Slot00ad1c60 {
    u8 active;
    char pad1[0xf];
    void *ptr;
    char pad14[0xc];
};

extern Slot00ad1c60 g_unk00ad1c60[1];

extern f32 g_unk00a90c70;
extern "C" f32 NuFmod(f32 value, f32 divisor);

void FUN_006199a0(void) {
    f32 phase = NuFmod(g_unk00a90c70, 0.5f);
    for (i32 i = 0; i < 4; i++) {
        g_unk00938994[i] = NuSinApprox((i32)((phase + phase) * 65536.0)) * 0.5 + 1.5;
        phase += 0.125;
        if (phase >= 0.5f) {
            phase -= 0.5f;
        }
    }
}

Slot00ad1c60 *Unk_00619a40(void *p) {
    if (!p) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (g_unk00ad1c60[i].active && g_unk00ad1c60[i].ptr == p) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

Slot00ad1c60 *Unk_00619ac0() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1c60[i].active) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

struct Unk00ad1c60 {
    char active;
    char pad1[7];
    void *p[2];
    char pad2[16];
};

Unk00ad1c60 *SuperCarry_FindCoopCarryByObj(void *key) {
    if (!key) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (((Unk00ad1c60 *)g_unk00ad1c60)[i].active &&
            (((Unk00ad1c60 *)g_unk00ad1c60)[i].p[0] == key || ((Unk00ad1c60 *)g_unk00ad1c60)[i].p[1] == key)) {
            return &((Unk00ad1c60 *)g_unk00ad1c60)[i];
        }
    }
    return 0;
}
struct GameObject_s;

extern "C" i32 ObjLandReady(GameObject_s *obj);
extern i32 (*g_unk00ad1c80)(char *);

struct Unk00619af0Slot {
    u8 active;
    u8 b1;
    char pad2[2];
    f32 f4;
    void *p[2];
    i32 f10;
    char pad14[0xc];
};

#define g_slots ((Unk00619af0Slot *)g_unk00ad1c60)

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
extern f32 g_unklb1x009ca98c;
extern i32 g_unk00ad1c84;
extern u32 ClimbTypes[][7];

extern "C" void NewTerrPlatformsOff(void);

extern "C" i32 ShadowInfo(void);

extern "C" i32 EShadowInfo(void);

extern "C" f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position, f32 probe_height, i32 terrain_mask);
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;
extern i32 g_unk009369b4;

struct Unk619dc0Mtx {
    u32 w[16];
};

extern Unk619dc0Mtx g_unk0093b890;

char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask, void *only);

extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

void Plug_MakeDrawMtx(void *plug, void *matrix);

i32 Plug_Plug(void *p, i32 a, i32 b);

extern "C" void Hint_SetComplete(i32 id);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct GIZMOBLOWUP_s;

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 vis);

void GizmoBlowUp_AddEffects(char *a, char *b, i32 c, i32 d, i32 e);

static i32 FUN_00619dc0(f32 *from, char *inner, char *pos, u16 rot, char flag) {
    f32 dist;
    f32 a[3];
    f32 c[3];
    char *hit = Plug_FindNearest(*(void **)(((char *)WORLD) + 0x5280), (nuvec_s *)pos, &dist, 1, *(u16 *)(inner + 0xaa), 0);
    if (hit != 0 && dist < 0.5625f) {
        if (from != 0) {
            i32 i;
            a[0] = from[0];
            a[1] = from[1] + (f64)0.1f;
            a[2] = from[2];
            i = 0;
            if (g_unk009383b8 > 0) {
                do {
                    f32 t = (f32)i / (g_unk009383b8 - 1);
                    c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
                    c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
                    c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)c, 1, 0, 0);
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)a, 1, 0, 0);
                    i++;
                } while (i < g_unk009383b8);
            }
        }
        Plug_MakeDrawMtx(hit, inner);
        Plug_Plug(hit, 0, *(u16 *)(inner + 0xaa));
        *(i32 *)(hit + 0x28) = (inner - *(char **)(((char *)WORLD) + 0x51c0)) / 0x128;
        Hint_SetComplete(g_unk009369b4);
        GizmoBlowUp_AddEffects(hit + 0x10, inner, 0, 3, 0);
        GameAudio_PlaySfx(0x47, (nuvec_s *)(hit + 0x10), 0, 0);
        if (*(u8 *)(hit + 0x26) & 8) {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        } else {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 0);
        }
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x10010000;
        return 1;
    }
    if (flag == 0) {
        if (g_unk00938980 != 0) {
            NuMtxSetRotationY((numtx_s *)inner, rot);
            *(u16 *)(inner + 0xf6) = rot;
        } else {
            *(Unk619dc0Mtx *)inner = g_unk0093b890;
        }
        NuMtxTranslate((numtx_s *)inner, (nuvec_s *)pos);
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x800000;
        GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        *(u32 *)(inner + 0xa0) |= 0x10000;
    }
    return 0;
}

void KillPart(struct PART_s *part, i32 reason);
extern "C" i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b, i32 c);
void NuMemCpy(void *destination, const void *source, u32 count);
extern i32 g_unk00ad1c84;
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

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

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

// from lb1 gameapi/unk_00642690.cpp
// Per-frame hit handling of a thrown part: bounces it, or breaks it (and its
// blowup), then shakes the camera by the impact speed.
void FUN_0061a040(char *obj) {
    f32 speed = NuVecMag((nuvec_s *)(obj + 0x80));
    char *inner = *(char **)(obj + 0x228);
    GameAudio_PlaySfx(0x7f, (nuvec_s *)(obj + 0x30), 0, 0);
    if (*(f32 *)(obj + 0xb4) < 0.8f) {
        return;
    }
    if (*(u32 *)(obj + 0x148) & 0x8000) {
        KillPart((struct PART_s *)obj, 0);
        if (inner != 0) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
        }
    } else if (*(f32 *)(obj + 0xfc) >= 3.0f && *(f32 *)(obj + 0xb4) > 0.5f) {
        KillPart((struct PART_s *)obj, 0);
    } else if (inner != 0 && (*(u8 *)(inner + 0xa8) & 1)) {
        i32 info = -1;
        NewTerrPlatformsOff();
        if (GameShadow(0, (nuvec_s *)(obj + 0x30), 5.0f, -1) != 2000000.0) {
            info = ShadowInfo();
            EShadowInfo();
        }
        if (((*(u32 *)(obj + 0x148) & 0x10) || ((u32)info <= 0x1f && (((u32(*)[7])ClimbTypes)[info][0] & 0x40450)) ||
             (*(i8 *)(obj + 0x219) >= 0 && *(i8 *)(obj + 0x219) < 0x20 && (((u32(*)[7])ClimbTypes)[*(i8 *)(obj + 0x219)][0] & 0x40450))) &&
            *(f32 *)(obj + 0x22c) < 5.0f) {
            nuvec_s v;
            NuMemCpy(&v, obj + 0x80, 0xc);
            v.y = 0.0f;
            NuVecNorm(&v, &v);
            NuVecScale(&v, &v, (5.0 - *(f32 *)(obj + 0x22c)) * 0.1f);
            NuVecAdd((nuvec_s *)(obj + 0x80), &v, (nuvec_s *)(obj + 0x80));
            *(f32 *)(obj + 0x84) += 0.6f;
            *(f32 *)(obj + 0x22c) += 1.0f;
            return;
        }
        if (*(f32 *)(obj + 0x22c) == 5.0) {
            *(f32 *)(obj + 0x22c) += 1.0f;
        }
        if (*(f32 *)(obj + 0xb4) < 0.75f) {
            return;
        }
        f32 m[16];
        nuvec_s mn;
        nuvec_s mx;
        NuSpecialGetBounds(*(char **)(inner + 0xb0) + 0x30, &mn, &mx);
        NuMemCpy(m, obj, 0x40);
        f32 y = *(f32 *)(obj + 0xe0) + mn.y;
        m[13] -= y;
        NuMemCpy(inner, m, 0x40);
        NuMemCpy(obj, m, 0x40);
        KillPart((struct PART_s *)obj, 0);
        if (g_unk00ad1c84 != 0 || *(f32 *)(obj + 0x22c) > 5.0f) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
            GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)(obj + 0x30));
            GizmoBlowUp_AddEffects((char *)(obj + 0x30), (char *)inner, 1, 3, 0);
        }
    }
    if (speed >= 4.0f) {
        speed = 1.0f;
    } else {
        speed *= 0.25;
    }
    if (speed > 0.0f) {
        GameCam_Judder(0, speed * 0.3f, qrand() < 0x8000 ? 0 : 2, (nuvec_s *)(obj + 0x30));
    }
}
struct nuhspecial_s;
struct numtx_s;

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b, i32 c);

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
struct GIZMOBLOWUP_s;
struct GameObject_s;

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.

// from lb1 gameapi/unk_00619a40.cpp
static i32 FUN_00619af0(void *key) {
    i32 i;
    i32 which;
    for (i = 0; i < 1; i++) {
        if (g_slots[i].active) {
            if (g_slots[i].p[0] == key) {
                which = 0;
                goto found;
            }
            if (g_slots[i].p[1] == key) {
                which = 1;
                goto found;
            }
        }
    }
    return 0;
found:
    g_slots[i].p[which] = 0;
    g_slots[i].b1 = 0;
    if (g_slots[i].p[which == 0] == 0) {
        g_slots[i].active = 0;
        g_slots[i].f4 = 0.0f;
        g_slots[i].f10 = 0;
    }
    return 1;
}

extern "C" i32 RotDiff(u16 current, u16 target);

// from lb1 gameapi/unk_00642690.cpp
u32 FUN_00619b80(char *obj, void *special, u16 target, f32 *out, f32 *out2, i16 *rot, f32 *size) {
    nuvec_s mn;
    nuvec_s mx;
    nuvec_s d;
    if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
        return 0;
    }
    NuSpecialGetBounds(special, &mn, &mx);
    i32 raw = RotDiff(*(u16 *)(obj + 0x5a), target);
    i32 diff = abs(raw);
    if (diff < 0x2000) {
        *rot = 0;
    } else if (diff > 0x6000) {
        *rot = (i16)0x8000;
    } else {
        u16 r = raw < 0 ? 0xc000 : 0x4000;
        *rot = r;
    }
    NuVecSub(&d, &mx, &mn);
    i16 s = *(i16 *)(obj + 0x9b6);
    if (s == 0x4000 || s == -0x4000) {
        if (d.x * (f64)0.8f > d.z) {
            *(i16 *)(obj + 0x9b6) = s + 0x4000;
        }
    } else if (d.z * (f64)0.8f > d.x) {
        *(i16 *)(obj + 0x9b6) = s + 0x4000;
    }
    if (*rot == 0) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = -mn.z;
        *size = NuFabs(mn.z) + NuFabs(mx.z);
    } else if (*rot == -0x8000) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = mx.z;
        *size = NuFabs(mn.z) + NuFabs(mx.z);
    } else if (*rot == -0x4000) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = mx.x;
        *size = NuFabs(mn.x) + NuFabs(mx.x);
    } else {
        *rot = 0x4000;
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = -mn.x;
        *size = NuFabs(mn.x) + NuFabs(mx.x);
    }
    out2[0] = out[0];
    out2[1] = (mx.y - mn.y) * 0.5 + out[1];
    out2[2] = out[2];
    return target;
}

i32 Unk_InlineUser_00619af0(void *key) {
    return FUN_00619af0(key);
}

i32 FUN_0061a3b0(char *obj) {
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
    NuSpecialGetBounds(special, &mn, &mx);
    PCByteCopy(m, obj, 0x40);
    f32 y = *(f32 *)(obj + 0xe0) + mn.y;
    m[13] -= y;
    NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
    return 0;
}

void FUN_0061a420(char *obj) {
    char *inner = *(char **)(obj + 0x228);
    i32 layer = -1;
    i32 info = 0;
    char *pos;
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unklb1x009ca98c, -1) != 2000000.0) {
        info = ShadowInfo();
        layer = EShadowInfo();
    }
    if ((*(u32 *)(obj + 0x148) & 0x10) || ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x1001)) || layer == 3 || layer == 6) {
        *(f32 *)(inner + 0xdc) = 5.0f;
        *(u32 *)(inner + 0xa0) |= 0x800000;
        FUN_00619dc0(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
        GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
        GizmoBlowUp_AddEffects(pos, inner, 1, 3, 0);
        GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
        return;
    }
    if (g_unk00ad1c84 == 0 && !(*(u8 *)(inner + 0xa8) & 4) && !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
        FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
        return;
    }
    FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad1c84 != 0) {
        GizmoBlowUp_AddEffects(pos, inner, 0, 0xf, 0);
    }
}

extern "C" f32 EShadY;
extern TERRSURFACE_s LayerTypes[17];
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, f32 g, i32 h);

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061a580(char *obj) {
    f32 shady = 2000000.0f;
    NewTerrPlatformsOff();
    nuvec_s *pos = (nuvec_s *)(obj + 0x30);
    f32 ground = GameShadow(0, pos, 5.0f, -1);
    if (ground != 2000000.0) {
        shady = EShadY;
        if (shady != 2000000.0) {
            i32 layer = EShadowInfo();
            u32 flags;
            if ((u32)layer <= 0x10 && !((flags = *(u32 *)(obj + 0x148)) & 0x8000) && *(f32 *)(obj + 0x34) < shady) {
                u32 ct = *(u32 *)&LayerTypes[layer].flags;
                if ((ct & 1) != 0 || layer == 1 || layer == 9) {
                    *(u32 *)(obj + 0x148) = flags | 0x8000;
                }
            }
        }
    }
    PushAway(pos, *(f32 *)(obj + 0xe0) * (f64)0.8f, 0, 0, 0, 0, 3.0f, 5);
    if (*(f32 *)(obj + 0xfc) >= 6.0f) {
        char *inner = *(char **)(obj + 0x228);
        if (ground != 2000000.0 && shady == 2000000.0) {
            *(f32 *)(obj + 0x34) = ground + *(f32 *)(obj + 0xe0);
        }
        KillPart((struct PART_s *)obj, 0);
        if (inner) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
        }
    }
}

struct Unk642e40Mtx {
    u32 w[16];
};

extern i32 LEGOCONTEXT_SUPERCARRY;
void QuatInterpolateRotationMatrix(numtx_s *result, numtx_s *first, numtx_s *second, f32 t);
i32 FUN_00642b70(void *key);
void NewRumble(nupad_s *pad, f32 strength, i32 a);

// from lb1 gameapi/unk_00642690.cpp
i32 SuperCarry_BlowUp(i32 key, i32 arg) {
    u32 sv[3];
    Unk642e40Mtx A;
    Unk642e40Mtx B;
    Unk642e40Mtx C;
    char *p;
    char *b;
    i32 i;
    i32 idx;
    f32 *fa = (f32 *)A.w;
    f32 *fb = (f32 *)B.w;
    f32 *fc = (f32 *)C.w;
    if (key == 0) {
        return 0;
    }
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
        b = ((char *)Obj) + i * 0x15b0;
        p = b + 0x9a8;
        if (!(*(i8 *)(p + 0x1d) == LEGOCONTEXT_SUPERCARRY && *(i32 *)p == key)) {
            continue;
        }
        idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x190);
        if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
            if (g_unk0093897c != 0) {
                if (g_unk00938980 != 0) {
                    NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9b6));
                } else {
                    A = (*(Unk642e40Mtx *)&numtx_identity);
                    A.w[0] = *(u32 *)(b + 0x94c);
                    A.w[1] = *(u32 *)(b + 0x950);
                    A.w[2] = *(u32 *)(b + 0x954);
                    A.w[4] = *(u32 *)(b + 0x958);
                    A.w[5] = *(u32 *)(b + 0x95c);
                    A.w[6] = *(u32 *)(b + 0x960);
                    A.w[8] = *(u32 *)(b + 0x964);
                    A.w[9] = *(u32 *)(b + 0x968);
                    A.w[10] = *(u32 *)(b + 0x96c);
                }
                NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
                NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + idx * 0x40 + 0xbb0));
            } else {
                A = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb80);
            }
            idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x191);
            if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
                sv[0] = A.w[12];
                sv[1] = A.w[13];
                sv[2] = A.w[14];
                if (g_unk0093897c == 0) {
                    C = A;
                    fc[12] = fc[13] = fc[14] = 0.0f;
                    B = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb80);
                    fb[12] = fb[13] = fb[14] = 0.0f;
                    QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C, (numtx_s *)&B, 0.5f);
                }
                fa[12] = (*(f32 *)(b + idx * 0x40 + 0xbb0) + *(f32 *)&sv[0]) * 0.5;
                fa[13] = (*(f32 *)(b + idx * 0x40 + 0xbb4) + *(f32 *)&sv[1]) * 0.5;
                fa[14] = (*(f32 *)(b + idx * 0x40 + 0xbb8) + *(f32 *)&sv[2]) * 0.5;
            }
        } else {
            if (g_unk00938980 != 0) {
                NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9b6));
            } else {
                A = (*(Unk642e40Mtx *)&numtx_identity);
                A.w[0] = *(u32 *)(b + 0x94c);
                A.w[1] = *(u32 *)(b + 0x950);
                A.w[2] = *(u32 *)(b + 0x954);
                A.w[4] = *(u32 *)(b + 0x958);
                A.w[5] = *(u32 *)(b + 0x95c);
                A.w[6] = *(u32 *)(b + 0x960);
                A.w[8] = *(u32 *)(b + 0x964);
                A.w[9] = *(u32 *)(b + 0x968);
                A.w[10] = *(u32 *)(b + 0x96c);
            }
            NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
            NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + 0x80));
        }
        FUN_00619af0(b);
        *(u32 *)(b + 0x1288) |= 0x1000000;
        *(u8 *)(b + 0x9c5) = 0xff;
        NewRumble((nupad_s *)(**(void ***)(b + 0x1114)), 0.6f, 0);
        GizmoBlowUp_AddEffects((char *)&A.w[12], (char *)(*(char **)(b + 0x9a8)), 0, arg, 0);
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061aa70(char *obj, void *m, nuvec_s *out) {
    nuvec_s v;
    nuvec_s mn;
    nuvec_s mx;
    nuvec_s d;
    NuVecRotateY(out, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
    NuSpecialGetBounds((char *)*(char **)(*(char **)(obj + 0x9a8) + 0xb0) + 0x30, &mn, &mx);
    NuVecSub(&d, &mx, &mn);
    i32 deg;
    if ((d.x + d.z) * (f64)0.1f > d.y) {
        deg = g_unk009389ac;
    } else {
        deg = g_unk009389b0;
    }
    NuVecScale(&d, &d, 0.5f);
    u16 s9ca = *(u16 *)(obj + 0x9b6);
    mn.x = -d.x;
    mn.y = -d.y;
    mn.z = -d.z;
    mx.x = d.x;
    mx.y = d.y;
    mx.z = d.z;
    if (s9ca == 0) {
        NuMtxSetRotationX((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
        NuVecMtxTransform(&v, &mx, (numtx_s *)m);
        NuVecSub(&v, &v, &mx);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246));
        NuVecAdd(out, out, &v);
    } else if (s9ca == 0x4000) {
        NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
        mn.y = mx.y;
        NuVecMtxTransform(&v, &mn, (numtx_s *)m);
        NuVecSub(&v, &v, &mn);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0xc000);
        NuVecAdd(out, out, &v);
    } else if (s9ca == 0x8000) {
        NuMtxSetRotationX((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
        mn.y = mx.y;
        NuVecMtxTransform(&v, &mn, (numtx_s *)m);
        NuVecSub(&v, &v, &mn);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x8000);
        NuVecAdd(out, out, &v);
    } else {
        NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
        NuVecMtxTransform(&v, &mx, (numtx_s *)m);
        NuVecSub(&v, &v, &mx);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x4000);
        NuVecAdd(out, out, &v);
    }
    NuMtxRotateY((numtx_s *)m, s9ca);
}

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061ace0(char *obj, f32 *out, f32 offset) {
    char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
    i32 a = *(signed char *)(p + 0x190);
    if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
        u32 *s = (u32 *)(obj + 0xbb0 + (a << 6));
        ((u32 *)out)[0] = s[0];
        ((u32 *)out)[1] = s[1];
        ((u32 *)out)[2] = s[2];
        i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x191);
        if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
            char *t = obj + (b << 6);
            out[0] = (*(f32 *)(t + 0xbb0) - out[0]) * 0.5 + out[0];
            out[1] = (*(f32 *)(t + 0xbb4) - out[1]) * 0.5 + out[1];
            out[2] = (*(f32 *)(t + 0xbb8) - out[2]) * 0.5 + out[2];
        }
    } else {
        ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
        ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
        ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    }
    if (offset != 0.0f) {
        out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
        out[2] = NuCosApprox(*(u16 *)(obj + 0x246)) * offset + out[2];
    }
}

struct nuvec_s;

void FUN_0061adf0(char *obj, f32 *out, f32 *add) {
    f32 v[3];
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    FUN_0061ace0(obj, out, 0.0f);
    if (g_unk00938980 != 0) {
        if (add != 0) {
            NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958), *(u16 *)(obj + 0x246));
            NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
        }
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
        NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
    }
}

struct Unk00ad1080 {
    u8 active;
    u8 busy;
    u8 pad2[2];
    f32 f4;
    GameObject_s *p[2];
    void *blowup;
    nuvec_s position;
};

extern i32 g_unk009369b0;
void FUN_0061aa70(char *obj, void *m, nuvec_s *out);
void FUN_0061ace0(char *obj, f32 *out, f32 offset);

struct ADDPART_s {
    u32 w[0x36];
};

extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
void FUN_0061a580(char *obj);
void FUN_0061a040(char *obj);
void FUN_0061a420(char *obj);
i32 FUN_0061a3b0(char *obj);
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);

// from lb1 gameapi/unk_00642690.cpp
// Throws a part (hat/shield style) from the object, placing it on the matrix
// of the object's first or second attach node and aiming it by mode.
void FUN_0061ae90(char *obj, i32 mode) {
    Unk642e40Mtx A;
    Unk642e40Mtx B;
    Unk642e40Mtx C;
    f32 *fa = (f32 *)A.w;
    f32 *fb = (f32 *)B.w;
    f32 *fc = (f32 *)C.w;
    nuvec_s offset;
    nuvec_s pos;
    nuvec_s vel;
    f32 h;
    f32 speed;
    i32 idx[2];
    Unk00ad1080 *e = (Unk00ad1080 *)SuperCarry_FindCoopCarryByObj((GameObject_s *)obj);
    if (e != 0 && *((u8 *)e + 1) != 0) {
        return;
    }
    if ((*(u8 *)(obj + 0x1fc) & 0x80) && mode == 0) {
        Hint_SetComplete(g_unk009369b0);
    }
    *(u32 *)(obj + 0x9cc) |= 0x40000000;
    idx[0] = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x190);
    if (mode == 2) {
        Unk642e40Mtx R;
        nuvec_s v;
        nuvec_s w;
        FUN_0061aa70(obj, &A, &v);
        FUN_0061ace0(obj, (f32 *)&w, 0.0f);
        NuVecAdd(&w, &w, &v);
        NuMtxSetRotationY((numtx_s *)&R, *(u16 *)(obj + 0x9b6) + *(u16 *)(obj + 0x246));
        A = R;
        fa[12] = w.x;
        fa[13] = w.y;
        fa[14] = w.z;
    } else {
        if (idx[0] != -1 && *(i32 *)(*(char **)(obj + 0x50) + idx[0] * 4 + 0x14) != 0) {
            if (g_unk0093897c != 0) {
                if (g_unk00938980 != 0) {
                    NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(obj + 0x9b6));
                } else {
                    A = (*(Unk642e40Mtx *)&numtx_identity);
                    *(nuvec_s *)&A.w[0] = *(nuvec_s *)(obj + 0x94c);
                    *(nuvec_s *)&A.w[4] = *(nuvec_s *)(obj + 0x958);
                    *(nuvec_s *)&A.w[8] = *(nuvec_s *)(obj + 0x964);
                }
                NuMtxRotateY((numtx_s *)&A, *(u16 *)(obj + 0x246));
                NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(obj + idx[0] * 0x40 + 0xbb0));
            } else {
                A = *(Unk642e40Mtx *)(obj + idx[0] * 0x40 + 0xb80);
            }
            idx[1] = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x191);
            if (idx[1] != -1 && *(i32 *)(*(char **)(obj + 0x50) + idx[1] * 4 + 0x14) != 0) {
                pos = *(nuvec_s *)&fa[12];
                if (g_unk0093897c == 0) {
                    C = A;
                    fc[12] = fc[13] = fc[14] = 0.0f;
                    B = *(Unk642e40Mtx *)(obj + idx[1] * 0x40 + 0xb80);
                    fb[12] = fb[13] = fb[14] = 0.0f;
                    QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C, (numtx_s *)&B, 0.5f);
                }
                fa[12] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbb0) + pos.x) * 0.5;
                fa[13] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbb4) + pos.y) * 0.5;
                fa[14] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbb8) + pos.z) * 0.5;
            }
        } else {
            if (g_unk00938980 != 0) {
                NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(obj + 0x9b6));
            } else {
                A = (*(Unk642e40Mtx *)&numtx_identity);
                *(nuvec_s *)&A.w[0] = *(nuvec_s *)(obj + 0x94c);
                *(nuvec_s *)&A.w[4] = *(nuvec_s *)(obj + 0x958);
                *(nuvec_s *)&A.w[8] = *(nuvec_s *)(obj + 0x964);
            }
            NuMtxRotateY((numtx_s *)&A, *(u16 *)(obj + 0x246));
            NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(obj + 0x80));
        }
        if (g_unk0093897c != 0) {
            if (g_unk00938980 != 0) {
                NuVecRotateY(&offset, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
                NuMtxTranslate((numtx_s *)&A, &offset);
            }
        } else {
            *(nuvec_s *)&B.w[0] = *(nuvec_s *)(obj + 0x94c);
            *(nuvec_s *)&B.w[4] = *(nuvec_s *)(obj + 0x958);
            *(nuvec_s *)&B.w[8] = *(nuvec_s *)(obj + 0x964);
            pos = *(nuvec_s *)&A.w[12];
            NuMtxMulR((numtx_s *)&A, (numtx_s *)&B, (numtx_s *)&A);
            *(nuvec_s *)&A.w[12] = pos;
        }
    }
    h = GameShadow(0, (nuvec_s *)&fa[12], 1.0f, -1);
    if (h != 2000000.0) {
        if (fa[13] < h) {
            fa[13] = h + (f64)0.1f;
        }
    }
    ADDPART_s part = (*(ADDPART_s *)&Default_ADDPART);
    part.w[0] = (u32)&A;
    if (mode == 0) {
        *(u32 *)(*(char **)(obj + 0x9a8) + 0xa0) |= 0x40000000;
        speed = g_unk00938964;
    } else if (mode == 1) {
        speed = g_unk0093896c;
    } else {
        speed = g_unk00938970;
    }
    vel.x = NuSinApprox(*(u16 *)(obj + 0x58)) * speed;
    vel.z = NuCosApprox(*(u16 *)(obj + 0x58)) * speed;
    if (mode == 3) {
        vel.y = g_unk00938974;
    } else {
        vel.y = g_unk00938968;
    }
    part.w[2] = (u32)&vel;
    {
        char *g = *(char **)(obj + 0x9a8);
        part.w[0x24 / 4] = *(i32 *)(g + 0xb0) + 0x30;
        *(f32 *)&part.w[0x18 / 4] = *(f32 *)(g + 0xb4);
        part.w[0x2c / 4] = 0x8011;
        *(f32 *)&part.w[0x14 / 4] = *(f32 *)&part.w[0x18 / 4];
        if (g_unk00ad1c84 != 0 || (*(u8 *)(g + 0xa8) & 4)) {
            part.w[0x2c / 4] = 0x8111;
        }
    }
    *(f32 *)&part.w[0x9c / 4] = FRAMETIME;
    *(f32 *)&part.w[0x1c / 4] = g_unk00938978;
    part.w[0xc / 4] = (u32)obj;
    *(f32 *)&part.w[0x20 / 4] = 0.5f;
    part.w[0x4c / 4] = (u32)&FUN_0061a580;
    part.w[0x3c / 4] = (u32)&FUN_0061a040;
    part.w[0x44 / 4] = (u32)&FUN_0061a420;
    part.w[0xa4 / 4] = (u32)(obj + 0x530);
    part.w[0x58 / 4] = (u32)&FUN_0061a3b0;
    PART_s *ps = AddPart((AddPartParams *)&part);
    if (ps != 0) {
        *(i32 *)((char *)ps + 0x228) = ObjHitObj_Flags((GameObject_s *)obj);
        *(u32 *)((char *)ps + 0x228) = *(u32 *)(obj + 0x9a8);
        *(u16 *)((char *)ps + 0x13e) = *(u16 *)(obj + 0x9b6) + *(u16 *)(obj + 0x5a);
    }
    GameAudio_PlaySfx(0x7a, (nuvec_s *)(obj + 0x80), 0, 0);
}

void Unk_InlineUser_0061ae90(char *obj, i32 mode) {
    FUN_0061ae90(obj, mode);
}
struct GameObject_s;

i32 FUN_0061b520(char *obj, i32 flag) {
    if (g_unk00ad1c80 != 0 && g_unk00ad1c80(obj) != 0 && (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
        if (flag == 0 || (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady((GameObject_s *)obj) != 0)) {
            return 1;
        }
    }
    return 0;
}

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x11f
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)
extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayGruntSfx(GameObject_s *object);

// from lb1 gameapi/unk_00642690.cpp
void SuperCarry_PickUpBlowUp(GameObject_s *obj) {
    *((u8 *)SUPERCARRY_OBJ(obj) + 0x11f) |= 1;
    SUPERCARRY_OBJ(obj)->flags |= 0x20000000;
    *(u32 *)((u8 *)obj + 0x9cc) &= ~0x40000000;
    SUPERCARRY_OBJ(obj)->flags &= ~0x800000;
    SUPERCARRY_OBJ(obj)->flags &= ~0x4000;
    PlatOnOff(SUPERCARRY_OBJ(obj)->platform, 0);
    NewBuzzFrames(obj->p112c->pad, 1, 0);
    GameAudio_PlaySfx(0x7b, &SUPERCARRY_OBJ(obj)->pos, 0, 0);
    PlayGruntSfx(obj);
}

extern i32 LEGOCONTEXT_SUPERCARRY;
extern "C" i32 PLAYERCOUNT;

struct Unk644650Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk644650Player {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x9a8 - 0x200];
    Unk644650Gizmo *gizmo;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 b9c5;
};

extern "C" GameObject_s *Player[8];

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061b610(struct CreditsObj_s *obj) {
    if (LEGOCONTEXT_SUPERCARRY != -1) {
        for (i32 i = 0; i < PLAYERCOUNT; i++) {
            Unk644650Player *p = (Unk644650Player *)Player[i];
            if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x1000) != 0 && p->b9c5 == LEGOCONTEXT_SUPERCARRY) {
                if (p->gizmo != 0) {
                    p->gizmo->f_a0 &= ~0x20000000;
                    p->gizmo->f_a0 &= ~0x40000000;
                    p->gizmo->f_a0 |= 0x800000;
                    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)p->gizmo, 1);
                }
                p->b9c5 = -1;
            }
        }
    }
}

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))
extern GameObject_s *player;
extern GameObject_s *player2;
i32 FUN_005f5350(GameObject_s *obj, struct Unk5f5350TgtA *a, struct Unk5f5350TgtB *b);
Unk00ad1080 *Unk_00642ac0(void *p);
extern Unk00ad1080 g_unk00ad1080[1];

static __inline Unk00ad1080 *SCSlot_Alloc() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1080[i].active) {
            return &g_unk00ad1080[i];
        }
    }
    return 0;
}

extern i32 g_unk00966720;
extern i32 g_unk009c48d4;
extern i16 g_unk0096197c;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i16 LEGOACT_SUPERCARRY_IDLE;

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type);

// from lb1 gameapi/unk_00642690.cpp
static char *FUN_0061baf0(GameObject_s *obj, char *w, char *p2) {
    struct {
        f32 best;
        char *found;
    } res;

    nuvec_s dv;
    nuvec_s rot;
    char *e;
    i32 i;
    res.best = 100000.0f;
    NuVecRotateY(&rot, (nuvec_s *)((f32 *)&v001), OF(obj, u16, 0x5a));
    e = OF(w, char *, 0x51c0);
    i = 0;
    res.found = 0;
    if (e == 0) {
        goto done;
    }
    i32 n = OF(w, i32, 0x51b8);
    if (i < n) {
        do {
            if (p2 != 0) {
                e = p2;
                i = n;
            }
            u32 fl = OF(e, u32, 0xa0);
            if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 && (fl & 0x8000) != 0 && (OF(e, u16, 0xa8) & 5) != 0 &&
                ((OF(e, u32, 0xa4) & 0x20) == 0 || g_unk009c48d4 != 0) &&
                (OF(e, i16, 0x10e) == -1 || OF(obj, i16, 0x1514) != OF(e, i16, 0x10e))) {
                void *character = OF(OF(obj, void *, 0x54), void *, 0x24);
                void *it;
                if (((OF(character, u32, 0xfc) & 0x800000) == 0 || (OF(e, u16, 0xa8) & 4) == 0) &&
                    ((OF(character, u32, 0xf8) & 0x80000000) == 0 || (OF(obj, u32, 0x137c) & 0x100000) != 0 ||
                     (it = PlayerItemType_FindFromIx(OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 || (OF(it, u64, 0x30) & 0x200000) == 0) &&
                    ((OF(e, u8, 0xa8) & 4) == 0 || (it = PlayerItemType_FindFromIx(OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
                     PlayerItems_DontPickUpItemType(obj, (PLAYERITEMTYPE_s *)it) == 0) &&
                    !(OF(e, f32, 0x68) > OF(obj, f32, 0x194))) {
                    f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58), (nuvec_s *)((char *)obj + 0x80), &dv);
                    if (d < res.best) {
                        f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
                        if (d < r * r) {
                            if (dv.x * rot.x + dv.z * rot.z > 0.0) {
                                res.best = d;
                                res.found = e;
                            } else if ((OF(e, u8, 0xa8) & 4) != 0) {
                                f32 t = d * 2.0f;
                                if (t < res.best) {
                                    res.best = t;
                                    res.found = e;
                                }
                            }
                        }
                    }
                }
            }
            n = OF(w, i32, 0x51b8);
            i++;
            e += 0x128;
        } while (i < n);
    }
    if (Player[0] != 0 && Player[1] != 0 && ((void *)obj == Player[0] || (void *)obj == (void *)Player[1])) {
        void *o = (void *)Player[OF(obj, i8, 0x24c) == 0];
        if (OF(o, i8, 0x9c5) == LEGOCONTEXT_SUPERCARRY) {
            e = OF(o, char *, 0x9a8);
            if ((OF(e, u8, 0xa8) & 2) != 0) {
                f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58), (nuvec_s *)((char *)obj + 0x80), &dv);
                if (d < res.best) {
                    f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
                    if (d < r * r && rot.z * dv.z + rot.x * dv.x > 0.0) {
                        res.found = e;
                    }
                }
            }
        }
    }
done:
    return res.found;
}

char *Unk_InlineUser_0061baf0(GameObject_s *obj, char *w, char *p2) {
    return FUN_0061baf0(obj, w, p2);
}

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 LEGOACT_SUPERCARRY_WALK;

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061be20(GameObject_s *obj, f32 speed, u16 target) {
    Unk00ad1080 *s = (Unk00ad1080 *)(SuperCarry_FindCoopCarryByObj((GameObject_s *)obj));
    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
    if (s != NULL) {
        if (s->busy == 0) {
            OF(obj, nuvec_s, 0x13a4).x = 0.0f;
            OF(obj, nuvec_s, 0x13a4).y = 0.0f;
            OF(obj, nuvec_s, 0x13a4).z = 0.0f;
        } else {
            i32 k = obj != s->p[0];
            f32 half;
            f32 dist;
            nuvec_s d;
            if (OF(obj, u8, 0x1fc) & 0x80) {
                dist = NuFabs(NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80), (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d));
                NuAtan2D(-d.x, -d.z);
                half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
                if (speed > 0.0f) {
                    if (dist > s->f4 + 0.12f) {
                        u16 angle = NuAtan2D(-d.x, -d.z);
                        OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(angle) * half;
                        OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(angle) * half;
                        return 0;
                    } else if (s->f4 + 0.1f > dist) {
                        u16 angle = NuAtan2D(d.x, d.z);
                        OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(angle) * half;
                        OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(angle) * half;
                        return 0;
                    } else {
                        OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(OF(obj, GAMEPAD_s *, 0x1114)->input_angle) * half;
                        OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(OF(obj, GAMEPAD_s *, 0x1114)->input_angle) * half;
                        return 0;
                    }
                } else {
                    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).y = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
                }
            } else {
                GameObject_s *other = (GameObject_s *)s->p[k == 0];
                dist = NuFabs(NuVecDist((nuvec_s *)((char *)obj + 0x80), (nuvec_s *)((char *)other + 0x80), &d));
                half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
                if (dist > s->f4 + 0.12f) {
                    u16 angle = NuAtan2D(-d.x, -d.z);
                    OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(angle) * half;
                    OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(angle) * half;
                    return 0;
                } else if (s->f4 + 0.1f > dist) {
                    u16 angle = NuAtan2D(d.x, d.z);
                    OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(angle) * half;
                    OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(angle) * half;
                    return 0;
                } else if (OF(other, GAMEPAD_s *, 0x1114)->input_magnitude == 0.0f) {
                    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).y = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
                }
            }
            return 0;
        }
    }
    if (speed > 0.0f) {
        f32 spd;
        u16 a;
        if (OF(obj, u8, 0x9c3) == 3 && OF(obj, i16, 0x9ba) != -1 && OF(OF(obj, void *, 0x50), void **, 0xc)[OF(obj, i16, 0x9ba)] != NULL) {
            spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50), OF(obj, i16, 0x9ba));
            if (spd <= 0.0f) {
                spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
            }
        } else if (OF(obj, u8, 0x9c3) == 3) {
            spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
        } else if (OF(obj, u8, 0x9c3) == 6) {
            if ((i16)LEGOACT_SUPERCARRY_WALK != 0 && OF(OF(obj, void *, 0x50), void **, 0xc)[(i16)LEGOACT_SUPERCARRY_WALK] != NULL) {
                spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50), (i16)LEGOACT_SUPERCARRY_WALK);
            } else {
                spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
            }
        } else {
            spd = 0.0f;
        }
        if ((OF(obj, u32, 0x9cc) & 0x800000) != 0 && OF(obj, void *, 0x994) != NULL) {
            a = target;
        } else {
            a = OF(obj, u16, 0x58);
        }
        if (spd > 0.0f) {
            OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(a) * spd;
            OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(a) * spd;
        }
    } else if (s != NULL && s->busy != 0 && !(OF(obj, u8, 0x1fc) & 0x80)) {
        void *other = s->p[obj == s->p[0]];
        if (OF(other, GAMEPAD_s *, 0x1114)->input_magnitude != 0.0f) {
            OF(obj, nuvec_s, 0x13a4) = OF(other, nuvec_s, 0x13a4);
        }
    }
    return 0;
}

extern "C" u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061c210(GameObject_s *obj, i32 target) {
    u8 mode = OF(obj, u8, 0x9c3);
    if (mode == 0) {
        OF(obj, u16, 0x246) = OF(obj, u16, 0x58) = SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 12.0f);
    } else if (mode == 5) {
        void *o = OF(obj, void *, 0x994);
        if (o != 0) {
            OF(obj, u16, 0x5a) = NuAtan2D(OF(o, f32, 0x80) - OF(obj, f32, 0x80), OF(o, f32, 0x88) - OF(obj, f32, 0x88));
        }
        OF(obj, u16, 0x246) = OF(obj, u16, 0x58) = SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 8.0f);
    } else {
        if (mode != 2 && mode != 3 && mode != 6) {
            return 1;
        }
        Unk00ad1080 *s = (Unk00ad1080 *)(SuperCarry_FindCoopCarryByObj((GameObject_s *)obj));
        if (s != 0) {
            if (s->busy == 0) {
                return 1;
            }
            u32 k = (obj != s->p[0]);
            nuvec_s d;
            NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80), (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d);
            i32 a = NuAtan2D(-d.x, -d.z);
            OF(obj, u16, 0x58) = (u16)a;
            if (OF(OF(obj, void *, 0x1114), f32, 0x28) > 0.0f) {
                OF(obj, u16, 0x58) = TurnRot(a, target, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            }
            OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
            OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
            return 0;
        }
        void *o;
        if ((OF(obj, u32, 0x9cc) & 0x800000) != 0 && (o = OF(obj, void *, 0x994)) != 0) {
            u16 a = NuAtan2D(OF(o, f32, 0x5c) - OF(obj, f32, 0x5c), OF(o, f32, 0x64) - OF(obj, f32, 0x64));
            OF(obj, u16, 0x58) = TurnRot(OF(obj, u16, 0x58), a, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
            OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
            return 1;
        } else {
            if (OF(OF(obj, void *, 0x1114), f32, 0x28) > 0.0f) {
                OF(obj, u16, 0x58) = TurnRot(OF(obj, u16, 0x58), target, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            }
        }
        OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
        OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
    }
    return 1;
}

// from lb1 gameapi/unk_00642690.cpp
i32 SuperCarry_Carrying(GameObject_s *object) {
    if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY) {
        if (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6) {
            return 1;
        }
    }
    return 0;
}

struct Unk645490Tech {
    u8 gap0[0xa0 - 0x0];
    u32 fa0;
    u8 pada4[0x11f - 0xa4];
    u8 b122;
    u8 pad120[0x121 - 0x120];
};

struct Unk645490Obj {
    u8 gap0[0x9a8 - 0x0];
    Unk645490Tech *tech;
    u8 pad9ac[0x9c5 - 0x9ac];
    char b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 f9cc;
};

// from lb1 gameapi/unk_00642690.cpp
void SuperCarry_Release(GameObject_s *object) {
    Unk645490Obj *o = (Unk645490Obj *)object;
    if (LEGOCONTEXT_SUPERCARRY != -1) {
        if (o->b9c5 == LEGOCONTEXT_SUPERCARRY) {
            Unk645490Tech *t = o->tech;
            if (t != 0 && (t->b122 & 1) && (t->fa0 & 0x50800000) == 0 && (o->f9cc & 0x40000000) == 0) {
                FUN_00619af0(o);
                FUN_0061ae90((char *)o, 1);
                o->b9c5 = (char)0xff;
            }
        }
    }
}

extern "C" ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a90270;

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

extern i32 g_unk00ad1c98;

i32 Unk_0061c540(void) {
    return g_unk00ad1c98 != 0;
}

struct GIZMOBLOWUPTYPE_s;

// from lb1 gameapi/unk_00642690.cpp
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object, GIZMOBLOWUPTYPE_s *type) {
    if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY && type != 0) {
        // 0x9bc holds the carried blowup while super-carrying.
        GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
        if (blowup != 0 && blowup->type == type && object->b9d9 != 4 && object->b9d9 != 1) {
            return blowup;
        }
    }
    return 0;
}

void *AddPulseGameMsg(void *position, f32 intensity) {
    ADDGAMEMSG msg;
    msg = AddGameMsg_Default;
    msg.scale = 2.5f;
    msg.text = g_unk00a90270;
    msg.position = (nuvec_s *)position;
    msg.flags = 0x87;
    msg.b4f = 4;
    msg.alpha =
        (u8)(i32)((f32)(u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0f)) * 48.0 +
                                 80.0) *
                  intensity);
    return AddGameMsg(&msg);
}

void FUN_0061aa70(char *obj, void *m, nuvec_s *out);
extern f32 g_unklb1x009ca98c;

struct Unk0061c8f0Techno {
    numtx_s mtx; // 0x00
    u8 pad40[0x58 - 0x40];
    nuvec_s v58; // 0x58
    u8 pad64[0xb0 - 0x64];
    char *type; // 0xb0, special lives at +0x30
};

extern i32 dco_locatorposonly;
void FUN_0061ace0(char *obj, f32 *out, f32 offset);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj, i32 object_id, nuhspecial_s *special, i32 locator, i32 second_locator,
                           numtx_s *joints, i32 reflect, u32 layers, numtx_s *rotation, nuvec_s *translation, f32 scale, f32 scale_y,
                           i32 flags, numtx_s *out);

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061c8f0(GameObject_s *obj) {
    if (!(((u8 *)&obj->flags130c)[3] & 1)) {
        if (LEGOCONTEXT_SUPERCARRY == -1 || obj->b9db != LEGOCONTEXT_SUPERCARRY) {
            return;
        }
        if (!((obj->b9d9 == 0 && (obj->flags9e4 & 0x40)) || (obj->b9d9 == 1 && !(obj->flags9e4 & 0x40)) || obj->b9d9 == 2 ||
              obj->b9d9 == 3 || obj->b9d9 == 6 || obj->b9d9 == 7 || (obj->b9d9 == 4 && !(obj->flags9e4 & 0x40)) ||
              (obj->b9d9 == 5 && !(obj->flags9e4 & 0x40)))) {
            return;
        }
    }
    Unk00ad1080 *slot = (Unk00ad1080 *)SuperCarry_FindCoopCarryByObj(obj);
    numtx_s mtx;
    nuvec_s off;
    nuvec_s v;
    if (g_unk00938980 != 0) {
        FUN_0061aa70((char *)obj, &mtx, &off);
        if (slot != 0) {
            nuvec_s pos;
            GameObject_s *other = slot->p[0] != obj ? slot->p[0] : slot->p[1];
            NuVecSub(&v, (nuvec_s *)((char *)obj + 0xbf0), (nuvec_s *)((char *)obj + 0xbb0));
            NuVecScale(&v, &v, 0.5f);
            NuVecAdd(&v, (nuvec_s *)((char *)obj + 0xbb0), &v);
            if (slot->busy == 0) {
                pos.y = v.y;
                f32 len = slot->f4 + (f64)0.1f;
                f32 c = NuSinApprox(obj->u246 + 0x4000);
                f32 s = NuSinApprox(obj->u246);
                pos.x = 0.0f * c + v.x + len * s;
                pos.z = len * c + v.z - 0.0f * s;
                pos.y = GameShadow(0, &pos, g_unklb1x009ca98c, 0);
                slot->position = pos;
            } else {
                NuVecSub(&pos, (nuvec_s *)((char *)other + 0xbf0), (nuvec_s *)((char *)other + 0xbb0));
                NuVecScale(&pos, &pos, 0.5f);
                NuVecAdd(&pos, (nuvec_s *)((char *)other + 0xbb0), &pos);
            }
            f32 ratio = (v.y - pos.y) / slot->f4;
            g_unk009389a8 = (i16)NuASin(ratio);
            off.y -= (v.y - pos.y) * 0.5;
            NuMtxRotateX(&mtx, g_unk009389a8);
            ((Unk0061c8f0Techno *)obj->techno)->v58 = pos;
            ((Unk0061c8f0Techno *)obj->techno)->v58.y = v.y;
            ((Unk0061c8f0Techno *)obj->techno)->mtx = mtx;
        }
    } else {
        mtx = numtx_identity;
        nuvec_s *r = (nuvec_s *)((char *)obj + 0x94c);
        *(nuvec_s *)&mtx.m00 = r[0];
        *(nuvec_s *)&mtx.m10 = r[1];
        *(nuvec_s *)&mtx.m20 = r[2];
    }
    if (g_unk0093897c != 0) {
        NuMtxRotateY(&mtx, obj->u246);
        if (obj->b9d9 != 0) {
            ((Unk0061c8f0Techno *)obj->techno)->mtx = mtx;
        }
        dco_locatorposonly = 1;
    }
    if (obj->b9d9 == 0 && obj->techno != 0 && (obj->flags9e4 & 0x40)) {
        numtx_s from;
        numtx_s to;
        nuvec_s pos;
        Unk0061c8f0Techno *techno = (Unk0061c8f0Techno *)obj->techno;
        pos = *(nuvec_s *)&techno->mtx.m30;
        NuMtxSetIdentity(&from);
        techno = (Unk0061c8f0Techno *)obj->techno;
        *(nuvec_s *)&from.m00 = *(nuvec_s *)&techno->mtx.m00;
        *(nuvec_s *)&from.m10 = *(nuvec_s *)&techno->mtx.m10;
        *(nuvec_s *)&from.m20 = *(nuvec_s *)&techno->mtx.m20;
        FUN_0061ace0((char *)obj, &v.x, 0.0f);
        NuVecAdd(&v, &v, &off);
        to = mtx;
        to.m30 = to.m31 = to.m32 = 0.0f;
        f32 t;
        if (*(f32 *)((char *)obj + 0x970) <= 0.0f) {
            t = 1.0f;
        } else {
            if (*(f32 *)((char *)obj + 0x970) > 0.25f) {
                f32 lo = *(f32 *)((char *)obj + 0x970) - 0.25;
                t = 1.0f - (obj->f98c - lo) / (*(f32 *)((char *)obj + 0x970) - lo);
            } else {
                t = 1.0f - obj->f98c / *(f32 *)((char *)obj + 0x970);
            }
            if (t > 1.0f) {
                t = 1.0f;
            }
        }
        QuatInterpolateRotationMatrix(&mtx, &from, &to, t);
        mtx.m30 = (v.x - pos.x) * t + pos.x;
        mtx.m31 = NuSinApprox((i32)(t * 32768.0)) * (f64)0.1f + ((v.y - pos.y) * t + pos.y);
        mtx.m32 = (v.z - pos.z) * t + pos.z;
        NuSpecialDrawAt((nuhspecial_s *)(((Unk0061c8f0Techno *)obj->techno)->type + 0x30), &mtx);
    } else if (slot != 0) {
        if ((slot->busy != 0 && slot->p[0] == obj) || slot->busy == 0) {
            char *data = *(char **)((char *)obj->p54 + 0x24);
            DrawObjectOnCharacter(WORLD, obj, -1, (nuhspecial_s *)(((Unk0061c8f0Techno *)obj->techno)->type + 0x30),
                                  *(signed char *)(data + 0x190), *(signed char *)(data + 0x191), (numtx_s *)obj->locator_mtx,
                                  *(u8 *)((char *)obj + 0x1520), obj->u1584, &mtx, &off, 1.0f, 1.0f, 0, 0);
        }
    } else {
        char *data = *(char **)((char *)obj->p54 + 0x24);
        DrawObjectOnCharacter(WORLD, obj, -1, (nuhspecial_s *)(((Unk0061c8f0Techno *)obj->techno)->type + 0x30),
                              *(signed char *)(data + 0x190), *(signed char *)(data + 0x191), (numtx_s *)obj->locator_mtx,
                              *(u8 *)((char *)obj + 0x1520), obj->u1584, &mtx, &off, 1.0f, 1.0f, 0, 0);
    }
    dco_locatorposonly = 0;
}

struct CarryFlags1fc {
    u32 : 7;
    u32 active_player : 1;
    u32 : 24;
};

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 action2, f32 parameter);
extern i32 g_unk00ad1c9c;

struct CarryFlags9e4 {
    u32 : 6;
    u32 event_done : 1;
    u32 : 9;
    u32 fell : 1;
    u32 : 6;
    u32 has_boss_target : 1;
    u32 : 8;
};

GameObject_s *FindNearestBoss(nuvec_s *position, f32 range, GameObject_s *exclude);
struct Unk0062bf50;
i32 IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);

struct PLUGWORLD_s {
    u8 pad0[0x5280];
    struct Unk66e8b0List *plug_sys; // 0x5280
};
struct Unk66e8b0List;
struct Unk66e8b0Ent;
struct Unk66e8b0Ent *Plug_FindNearest(struct Unk66e8b0List *, nuvec_s *, f32 *, i32, u32, struct Unk66e8b0Ent *);

struct PLUG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 rotation_x;   // 0x1c
    u16 rotation_y;   // 0x1e
    u16 rotation_z;   // 0x20
    u16 mask;         // 0x22
    u16 s24;          // 0x24

    union {
        u8 flags; // 0x26

        struct {
            u8 active : 1;  // 0x26
            u8 visible : 1; // 0x26 bit 1
            u8 plugged : 1; // 0x26 bit 2
            u8 b3 : 1;      // 0x26 bit 3
        };
    }; // 0x26

    u8 pad27;         // 0x27
    i32 blowup_index; // 0x28
    u16 plugged_mask; // 0x2c
    u8 pad2e[0x3c - 0x2e];
    f32 pulse; // 0x3c
};

void FUN_00609ef0(GameObject_s *obj, i32 a, i32 b);
extern i32 g_unk00ad1c88;
extern "C" u32 GAMEPAD_ACTION;
extern "C" u32 GAMEPAD_SPECIAL;
extern i32 g_unk00ad1c90;
extern i32 g_unk00ad1c8c;
extern i16 LEGOACT_SUPERCARRY_BASH;
extern i32 g_unk009c4678;
extern "C" GameObject_s *ObjOpponent(GameObject_s *object, f32 range, f32 extra_radius, i32 allow_untargeted, i32 mode, i32 player_filter);
extern f32 PUNCHGAP;
extern i16 LEGOACT_SUPERCARRY_THROW;
i32 FUN_004e96a0(WORLDINFO_s *world, GameObject_s *obj);
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
extern i32 g_unk00ad1c94;
extern i16 LEGOACT_SUPERCARRY_JUMP;
extern "C" u32 GAMEPAD_JUMP;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void PlayJumpSfx(GameObject_s *object, i32 type);
extern i16 g_unk00934a84;
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent, f32 gap);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 a, i32 b);
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
extern i16 LEGOACT_SUPERCARRY_LAND;
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
struct Unklb1x0062bfc0Target;
struct Unklb1x0062bfc0Obj;
struct Unklb1x0062bfc0Target *FUN_00609700(struct Unklb1x0062bfc0Obj *o);
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);
extern i32 g_unk009369ac;
extern i32 g_unk009369e4;
#define HAS_ANIM(object, action) (((void **)(object)->p50->p0c)[action] != 0)

// from lb1 gameapi/unk_00642660.cpp
void FUN_0061cf40(WORLDINFO_s *world, GameObject_s *object) {
    nuvec_s offset;
    nuvec_s position;
    if (LEGOCONTEXT_SUPERCARRY == -1) {
        return;
    }
    if (object->b9db == LEGOCONTEXT_SUPERCARRY) {
        f32 *frame = 0;
        if (((CarryFlags1fc *)&object->b1fc)->active_player) {
            GameObjectSetCanUse(object, 0, 8, 0, 0.5f);
        } else if (object->use_action != 8) {
            SuperCarry_Release(object);
            return;
        }
        if (g_unk00ad1c9c != 0 && (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6)) {
            if (!((CarryFlags9e4 *)&object->flags9e4)->has_boss_target) {
                object->force_target = FindNearestBoss(&object->position, g_unk0093898c, object);
                if (object->force_target != 0) {
                    ((CarryFlags9e4 *)&object->flags9e4)->has_boss_target = 1;
                }
            } else {
                object->force_target = FindNearestBoss(&object->position, g_unk00938990, object);
                if (object->force_target == 0) {
                    ((CarryFlags9e4 *)&object->flags9e4)->has_boss_target = 0;
                }
            }
        }
        if (HAS_ANIM(object, object->s9d0)) {
            frame = AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->s9d0, 1, 0);
            if (frame == 0) {
                return;
            }
        }
        switch (object->b9d9) {
            case 0: {
                i32 event = 0;
                if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
                    object->facing_angle = NuAtan2D(blowup->mid_position.x - object->v80.x, blowup->mid_position.z - object->v80.z);
                    if (frame != 0) {
                        f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
                        if (marker >= 1.0f && *frame >= marker) {
                            event = 1;
                        }
                    }
                }
                object->f98c -= FRAMETIME;
                if (object->f98c <= 0.0f) {
                    object->b9d9 = 2;
                    object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
                    if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                        event = 1;
                    }
                }
                if (event) {
                    object->flags9e4 |= 0x40;
                    SuperCarry_PickUpBlowUp(object);
                    object->attach_offset.x = object->f98c;
                }
                return;
            }
            case 1: {
                i32 event = 0;
                if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    if (frame != 0) {
                        f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
                        if (marker >= 1.0f && *frame >= marker) {
                            event = 1;
                        }
                    } else if (SuperCarry_PutDownDrop != 0) {
                        event = 1;
                    }
                }
                object->f98c -= FRAMETIME;
                if (object->f98c <= 0.0f) {
                    FUN_00619af0(object);
                    object->b9db = -1;
                    if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                        event = 1;
                    }
                }
                if (event) {
                    object->flags9e4 |= 0x40;
                    NewBuzzFrames(object->p112c->pad, 1, 0);
                    FUN_0061ace0((char *)object, &position.x, 0.1f);
                    if (SuperCarry_PutDownDrop != 0) {
                        if (!FUN_00619dc0(&position.x, (char *)object->techno, (char *)object + 0x970,
                                          object->start_angle + (*(u16 *)&object->facing_angle), 1)) {
                            FUN_0061ae90((char *)object, 3);
                        }
                    } else {
                        FUN_00619dc0(&position.x, (char *)object->techno, (char *)object + 0x970,
                                     object->start_angle + (*(u16 *)&object->facing_angle), 0);
                    }
                }
                return;
            }
            case 2:
            case 3: {
                i32 throw_object = 0;
                i32 put_down = 0;
                object->f98c = object->f98c + FRAMETIME;
                if (object->b24d != 0) {
                    if (IsUnk0062bf50Clear((struct Unk0062bf50 *)object, 0xd)) {
                        f32 dist;
                        PLUG_s *plug = (struct PLUG_s *)Plug_FindNearest(((struct PLUGWORLD_s *)WORLD)->plug_sys, &object->v80, &dist, 1,
                                                                         *(u16 *)((char *)object->techno + 0xaa), 0);
                        if (plug != 0 && dist < 0.5625f) {
                            FUN_00609ef0(object, (i32)plug, 0xd);
                        }
                    }
                    if (g_unk00ad1c88 != 0) {
                        if (object->p112c->buttons_pressed & GAMEPAD_ACTION) {
                            throw_object = 1;
                        } else if (object->p112c->buttons_pressed & GAMEPAD_SPECIAL) {
                            put_down = 1;
                        }
                    } else if (object->p112c->buttons_pressed & GAMEPAD_SPECIAL) {
                        if (g_unk00ad1c90 != 0 || g_unk00ad1c8c != 0) {
                            if (object->p112c->input_magnitude > 0.0f) {
                                throw_object = 1;
                            } else {
                                put_down = 1;
                                if (g_unk00ad1c84 != 0) {
                                    throw_object = 1;
                                }
                            }
                        } else {
                            put_down = 1;
                        }
                    }
                    if (throw_object || put_down) {
                        if ((throw_object || g_unk00ad1c88 == 0) && g_unk00ad1c90 != 0 && LEGOACT_SUPERCARRY_BASH != -1 &&
                            HAS_ANIM(object, LEGOACT_SUPERCARRY_BASH)) {
                            g_unk009c4678 = 1;
                            GIZMOBLOWUP_s *target = (GIZMOBLOWUP_s *)ObjOpponent(object, 1.0f, PUNCHGAP, 1, 0, 1);
                            object->force_target = (GameObject_s *)target;
                            if (target == 0) {
                                g_unk009c4678 = 1;
                                object->force_target = ObjOpponent(object, 1.0f, PUNCHGAP, 1, 0, 2);
                            }
                            if (object->force_target != 0) {
                                object->b9d9 = 5;
                                object->s9d0 = LEGOACT_SUPERCARRY_BASH;
                                object->flags9e4 &= ~0x40;
                                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                                if (object->f98c <= 0.0f) {
                                    object->f98c = 0.5f;
                                }
                                return;
                            }
                        }
                        if (throw_object && g_unk00ad1c8c != 0) {
                            if ((struct Unklb1x00ad0080 *)SuperCarry_FindCoopCarryByObj(object)) {
                                return;
                            }
                            if (LEGOACT_SUPERCARRY_THROW != -1 && HAS_ANIM(object, LEGOACT_SUPERCARRY_THROW)) {
                                object->b9d9 = 4;
                                object->s9d0 = LEGOACT_SUPERCARRY_THROW;
                                object->flags9e4 &= ~0x40;
                                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                                if (object->f98c <= 0.0f) {
                                    object->f98c = 0.5f;
                                }
                            } else {
                                FUN_00619af0(object);
                                object->b9db = -1;
                                object->flags130c |= 0x1000000;
                                NewRumble(object->p112c->pad, 0.6f, 0);
                            }
                            return;
                        }
                        if (put_down && g_unk00ad1c84 == 0 && object->f21c != 2000000.0f &&
                            object->lower_position.y - object->f21c < 0.1f && FUN_004e96a0(world, object) == 0) {
                            if (LEGOACT_SUPERCARRY_PUTDOWN != -1 && HAS_ANIM(object, LEGOACT_SUPERCARRY_PUTDOWN)) {
                                f32 duration;
                                object->b9d9 = 1;
                                object->s9d0 = LEGOACT_SUPERCARRY_PUTDOWN;
                                object->flags9e4 &= ~0x40;
                                duration = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                                object->f98c = duration;
                                if (duration <= 0.0f) {
                                    object->f98c = 0.5f;
                                }
                                object->attach_offset.x = object->lower_position.x;
                                object->attach_offset.y = object->f21c;
                                object->attach_offset.z = object->lower_position.z;
                                NuVecRotateY(&offset, &object->external_force, object->u246);
                                object->attach_offset.x += offset.x;
                                object->attach_offset.z += offset.z;
                            } else {
                                FUN_00619af0(object);
                                FUN_0061ace0((char *)object, &position.x, 0.1f);
                                if (SuperCarry_PutDownDrop != 0) {
                                    if (!FUN_00619dc0(&position.x, (char *)object->techno, (char *)object + 0x970,
                                                      object->start_angle + (*(u16 *)&object->facing_angle), 1)) {
                                        FUN_0061ae90((char *)object, 3);
                                    }
                                } else {
                                    FUN_00619dc0(&position.x, (char *)object->techno, (char *)object + 0x970,
                                                 object->start_angle + (*(u16 *)&object->facing_angle), 0);
                                }
                                object->b9db = -1;
                            }
                            return;
                        }
                    }
                }
                if (g_unk00ad1c94 != 0 && LEGOACT_SUPERCARRY_JUMP != -1 && (object->p54->p24->flags144 & 0x8) == 0 &&
                    (object->p112c->buttons_pressed & GAMEPAD_JUMP) != 0 && object->b24d != 0) {
                    object->b9d9 = 6;
                    object->s9d0 = HAS_ANIM(object, LEGOACT_SUPERCARRY_JUMP) ? LEGOACT_SUPERCARRY_JUMP : LEGOACT_SUPERCARRY_WALK;
                    object->f98c = 0.0f;
                    object->velocity.y = SUPERCARRY_JUMPSPEED;
                    if (HAS_ANIM(object, object->s9d0)) {
                        object->f998 = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 0);
                    } else {
                        object->f998 = (-object->velocity.y / object->p54->p24->air_gravity) * 2.0f;
                    }
                    object->flags9e4 &= ~0x10000;
                    object->f998 += 0.1f;
                    object->b24d = 0;
                    object->terrain_contact_mask = 0;
                    object->jump_start_height = object->collision_min.y;
                    ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                    PlayJumpSfx(object, 0);
                    return;
                }
                if (object->p112c->input_magnitude > 0.0f) {
                    object->b9d9 = 3;
                    object->s9d0 = LEGOACT_SUPERCARRY_WALK;
                } else {
                    object->b9d9 = 2;
                    object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
                }
                if (object->nearby_floor_distance > 0.2f && g_unk00934a84 != -1 && HAS_ANIM(object, g_unk00934a84)) {
                    object->s9d0 = g_unk00934a84;
                }
                return;
            }
            case 4: {
                i32 event;
                if (object->f98c <= 0.0f && ((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    object->b9db = -1;
                    return;
                }
                event = 0;
                if (frame != 0 && !((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
                    if (marker >= 1.0f && *frame >= marker) {
                        event = 1;
                    }
                }
                object->f98c -= FRAMETIME;
                if (object->f98c <= 0.0f) {
                    if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                        event = 1;
                    } else {
                        object->b9db = -1;
                    }
                }
                if (!event) {
                    return;
                }
                object->flags9e4 |= 0x40;
                object->flags130c |= 0x1000000;
                NewRumble(object->p112c->pad, 0.6f, 0);
                return;
            }
            case 5: {
                i32 event;
                if (object->f98c <= 0.0f && ((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    object->b9db = -1;
                    return;
                }
                event = 0;
                if (frame != 0 && !((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
                    if (marker >= 1.0f && *frame >= marker) {
                        event = 1;
                    }
                }
                object->f98c -= FRAMETIME;
                if (object->f98c <= 0.0f) {
                    if (!((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                        event = 1;
                    } else {
                        object->b9db = -1;
                    }
                }
                if (!event) {
                    return;
                }
                object->flags9e4 |= 0x40;
                if (ObjOpponentStillThere(object, object->force_target, PUNCHGAP)) {
                    ObjHitObj(object, object->force_target, 1, 0x2000, 0, 1);
                } else if (object->b9db != -1 && object->f98c > 0.0f) {
                    object->flags9e4 &= ~0x40;
                }
                if (((CarryFlags9e4 *)&object->flags9e4)->event_done) {
                    GIZMOBLOWUP_s *blowup;
                    i32 effect;
                    FUN_0061adf0((char *)object, &position.x, 0);
                    blowup = (GIZMOBLOWUP_s *)object->techno;
                    effect = 3;
                    if (blowup->fbc > 0.0f) {
                        effect = 0xb;
                    }
                    GizmoBlowUp_AddEffects((char *)&position, (char *)blowup, 0, effect, (i32)0);
                    NewRumble(object->p112c->pad, 0.6f, 0);
                    NewBuzzFrames(object->p112c->pad, 2, 0);
                }
                return;
            }
            case 6: {
                object->f98c += FRAMETIME;
                if (object->f98c >= object->f998) {
                    object->flags9e4 |= 0x10000;
                }
                if (object->f98c >= 0.1f) {
                    if (object->b24d != 0) {
                        i32 fell = ((CarryFlags9e4 *)&object->flags9e4)->fell;
                        if (fell || object->p112c->input_magnitude == 0.0f) {
                            object->b9d9 = 7;
                            if (fell && LEGOACT_SUPERCARRY_FALLLAND != -1 && HAS_ANIM(object, LEGOACT_SUPERCARRY_FALLLAND)) {
                                object->s9d0 = LEGOACT_SUPERCARRY_FALLLAND;
                            } else {
                                object->s9d0 = LEGOACT_SUPERCARRY_LAND;
                            }
                            if (object->s9d0 != -1 && HAS_ANIM(object, object->s9d0)) {
                                object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                                if (object->f98c <= 0.0f) {
                                    object->f98c = 0.5f;
                                }
                                ResetAnimPacket((ANIMPACKET_s *)object->anim_packet, -1);
                                object->velocity.x = object->velocity.z = 0.0f;
                                NewBuzzFrames(object->p112c->pad, object->s9d0 == LEGOACT_SUPERCARRY_FALLLAND ? 2 : 1, 0);
                                PlayLandSfx(object, 0, 0);
                                return;
                            }
                        }
                        if (object->p112c->input_magnitude > 0.0f) {
                            object->b9d9 = 3;
                            object->s9d0 = LEGOACT_SUPERCARRY_WALK;
                        } else {
                            object->b9d9 = 2;
                            object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
                        }
                    } else if (((CarryFlags9e4 *)&object->flags9e4)->fell && object->f98c >= object->f998 + 0.1f && g_unk00934a84 != -1 &&
                               HAS_ANIM(object, g_unk00934a84)) {
                        object->s9d0 = g_unk00934a84;
                    }
                }
                return;
            }
            case 7:
                object->f98c -= FRAMETIME;
                if (object->f98c <= 0.0f || (!((CarryFlags9e4 *)&object->flags9e4)->fell && object->p112c->input_magnitude > 0.0f)) {
                    if (object->p112c->input_magnitude > 0.0f) {
                        object->b9d9 = 3;
                        object->s9d0 = LEGOACT_SUPERCARRY_WALK;
                    } else {
                        object->b9d9 = 2;
                        object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
                    }
                }
                return;
        }
    } else {
        GIZMOBLOWUP_s *target;
        GIZMOBLOWUP_s *blowup;
        if (((i32(*)(GameObject_s *))g_unk00ad1c80) == 0 || ((i32(*)(GameObject_s *))g_unk00ad1c80)(object) == 0) {
            return;
        }
        if ((object->b1fc & 0x80) == 0) {
            return;
        }
        if (object->b24d == 0 || ObjLandReady(object) == 0) {
            return;
        }
        if ((struct Unklb1x00ad0080 *)SuperCarry_FindCoopCarryByObj(object)) {
            FUN_00619af0(object);
        }
        if (IsUnk0062bf50Clear((struct Unk0062bf50 *)object, 0xa)) {
            blowup = (GIZMOBLOWUP_s *)FUN_0061baf0(object, (char *)world, (char *)0);
            if (blowup != 0) {
                FUN_00609ef0(object, (i32)(char *)blowup, 0xa);
            }
        }
        target = (GIZMOBLOWUP_s *)FUN_00609700((struct Unklb1x0062bfc0Obj *)object);
        if (target == 0) {
            return;
        }
        blowup = (GIZMOBLOWUP_s *)FUN_0061baf0(object, (char *)world, (char *)target);
        if (blowup == 0) {
            return;
        }
        if ((object->p112c->buttons_held & GAMEPAD_SPECIAL) != 0) {
            SuperCarry_Start(object, blowup, 0);
            if ((object->b1fc & 0x80) != 0 && (blowup->sa8 & 1) != 0) {
                Hint_SetComplete(g_unk009369ac);
                if ((object->p54->model_flags & 0x40000000) != 0) {
                    Hint_SetComplete(g_unk009369e4);
                }
            }
        } else if ((object->b1fc & 0x80) != 0 && (blowup->sa8 & 1) != 0) {
            g_unk00ad1c98 = 1;
        }
    }
}

struct Unk645660Item {
    char pad0[0xb0];
    char *type; // special lives at +0x30
};

struct Unk645660Obj {
    u8 gap0[0x80 - 0x0];
    nuvec_s pos;
    u8 gap8c[0x1fc - 0x8c];
    u32 flags1fc;
    u8 gap200[0x9a8 - 0x200];
    Unk645660Item *item;
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 angle;
    u8 pad9b8[0x9c3 - 0x9b8];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    char b9c5;
};

void FUN_00643e20(char *obj, f32 *out, f32 *add);
extern u32 g_unk00ad10c0;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern u32 g_unk00935634;

struct Unk646ee0Obj {
    u8 pad0[0x16];
    u8 b16;
};

extern GIZMOBLOWUPTYPE_s *g_unk00ac939c;

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061def0(Unk646ee0Obj *obj) {
    if (obj->b16 == 0) {
        i32 context = LEGOCONTEXT_SUPERCARRY;
        if (context != -1) {
            GIZMOBLOWUPTYPE_s *type = g_unk00ac939c;
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *o = (GameObject_s *)Player[i];
                if (o != NULL && (o->b1fc & 0x80) && o->b9db == context && SuperCarry_CarryingType(o, type) == NULL) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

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

extern u32 g_unk00ad1ca0;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern u32 g_unk00935634;

// from lb1 gameapi/unk_00642660.cpp
void FUN_0061c6b0(GameObject_s *obj, i32 unused) {
    GIZMOBLOWUP_s *item = ((GIZMOBLOWUP_s *)obj->techno);
    nuvec_s out;
    nuvec_s add;
    nuvec_s diff;
    nuvec_s mx;
    nuvec_s mn;
    nuvec_s pt;
    if (LEGOCONTEXT_SUPERCARRY == -1) {
        return;
    }
    if (obj->b9db != LEGOCONTEXT_SUPERCARRY) {
        return;
    }
    if (item == 0) {
        return;
    }
    if (obj->b9d9 == 0) {
        return;
    }
    nuvec_s *pos = &obj->v80;
    FUN_0061adf0((char *)obj, &out.x, &add.x);
    NuSpecialGetBounds(&item->type->animated_special, &mn, &mx);
    pt.y = mn.y;
    if (obj->start_angle != 0 && obj->start_angle != 0x8000) {
        f32 t;
        NuVecRotateY(&mn, &mn, 0x4000);
        NuVecRotateY(&mx, &mx, 0x4000);
        t = mn.z;
        mn.z = mx.z;
        mx.z = t;
    }
    g_unk00ad1ca0 = g_unk00ad1ca0 + 1;
    switch (g_unk00ad1ca0 % 3) {
        case 0:
            pt.x = mn.x;
            pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
            break;
        case 1:
            pt.x = mx.x;
            pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
            break;
        case 2:
            pt.x = (mx.x - mn.x) * 0.5 + mn.x;
            pt.z = mx.z * (f64)1.2f;
            break;
    }
    NuVecRotateY(&pt, &pt, -obj->start_angle);
    NuVecMtxTransform(&pt, &pt, (numtx_s *)item);
    NuVecAdd(&pt, &pt, &add);
    PushAway(&add, 0.1f, 0, 0, 0, (i32)obj, 10.0f, 5);
    if (obj->flags1fc & 0x80) {
        NuVecSub(&diff, &pt, pos);
        NuVecMag(&diff);
        if (NewRayCastScaleYMask(&obj->v80, &diff, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
            NuVecAdd(&diff, pos, &diff);
            PushAway(&diff, 10.0f, 0, 0, (i32)obj, 0, 10.0f, 1);
        }
    }
}

struct CHARLAYER_s;
struct CHARACTERANIM_s;
extern GameObject_s *player;
extern GameObject_s *player2;
struct Unk5f5320TgtA;
struct Unk5f5320TgtB;
i32 FUN_005d9390(GameObject_s *obj, struct Unk5f5320TgtA *a, struct Unk5f5320TgtB *b);
static __inline Unk00ad1080 *SCSlot_Alloc();
extern i16 g_unk00934a64;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i16 LEGOACT_SUPERCARRY_IDLE;

#include "lb1/legogame/worldinfo_unk.h"
extern "C" i32 NuStrICmp(char *a, char *b);
extern struct LEVELDATA_s *g_unk009c38b8;

typedef struct BLOWUPPLUG_s {
    u8 gap0[0x28 - 0x0];
    i32 blowup_ix; // 0x28
    u8 gap2c[0x40 - 0x2c];
} BLOWUPPLUG;

struct PLUGSYS_s {
    BLOWUPPLUG *plugs; // 0x00
    i32 count;         // 0x04
};

// from lb1 gameapi/unk_00642660.cpp
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate) {
    f32 f = 0.0f;
    Unk00ad1080 *s = 0;
    i32 idx = -1;
    i32 angle;
    if ((obj->p54->p24->flags148 & 0x800000) && (blowup->sa8 & 4)) {
        return;
    }
    obj->flags9e4 &= 0xbfffffff;
    GameObject_s *other = player;
    if (other == obj) {
        other = player2;
    }
    if (!(blowup->sa8 & 2) && other && other->b9db == LEGOCONTEXT_SUPERCARRY && (GIZMOBLOWUP_s *)other->techno == blowup) {
        return;
    }
    if (FUN_005d9390(obj, (Unk5f5320TgtA *)blowup, 0)) {
        return;
    }
    if (blowup->sa8 & 2) {
        s = (Unk00ad1080 *)Unk_00619a40(blowup);
        if (s) {
            if (s->p[0]) {
                if (s->p[1]) {
                    return;
                }
            }
            idx = (s->p[0] == 0);
        } else {
            s = (Unk00ad1080 *)SCSlot_Alloc();
            if (s == 0) {
                return;
            }
            s->active = 1;
            s->p[0] = obj;
            s->blowup = (void *)blowup;
        }
    }
    if (idx != -1) {
        angle = s->p[idx]->start_angle;
    } else {
        angle = (u16)NuAtan2D(((numtx_s *)blowup)->m20, ((numtx_s *)blowup)->m22);
    }
    if (g_unk00938980) {
        u16 r = FUN_00619b80((char *)obj, &blowup->type->animated_special, angle, &obj->external_force.x, &obj->v958.x,
                             (i16 *)&obj->start_angle, &f);
        if (idx == -1) {
            (*(u16 *)&obj->facing_angle) = r - obj->start_angle;
        } else {
            (*(u16 *)&obj->facing_angle) = -(*(u16 *)&s->p[idx]->facing_angle);
            obj->start_angle = -s->p[idx]->start_angle;
        }
    } else {
        NuMtxRotateY((numtx_s *)blowup, 0x8000 - (*(u16 *)&obj->facing_angle));
        obj->external_force = *(nuvec_s *)&((numtx_s *)blowup)->m00;
        obj->v958 = *(nuvec_s *)&((numtx_s *)blowup)->m10;
        obj->v964 = *(nuvec_s *)&((numtx_s *)blowup)->m20;
    }
    if (s) {
        if (idx != -1) {
            s->p[idx == 0] = obj;
            s->busy = 1;
        } else {
            s->f4 = f;
        }
    }
    obj->b9db = (u8)LEGOCONTEXT_SUPERCARRY;
    obj->flags9e4 &= 0xff7fffbf;
    obj->force_target = 0;
    obj->b9df = 0;
    obj->techno = (struct TECHNO_s *)blowup;
    blowup->flags &= 0xefffffff;
    if (WORLD->current_level == g_unk009c38b8 && NuStrICmp(blowup->name, "woodenbucket7") == 0 && WORLD != NULL &&
        WORLD->plug_sys != NULL) {
        BLOWUPPLUG *plug = WORLD->plug_sys->plugs;
        if (plug != NULL) {
            i32 i;
            for (i = 0; i < WORLD->plug_sys->count; i++, plug++) {
                if (plug->blowup_ix != -1 && plug->blowup_ix < WORLD->gizmo_blowup_count &&
                    blowup == &WORLD->gizmo_blowups[plug->blowup_ix]) {
                    plug->blowup_ix = -1;
                    break;
                }
            }
        }
    }
    f32 *pos = &((GIZMOBLOWUP_s *)obj->techno)->mid_position.x;
    if (immediate == 0 && g_unk00934a64 != -1 && ((CHARACTERMODEL_s *)obj->p50)->model_data_b[g_unk00934a64] != 0) {
        obj->b9d9 = 0;
        obj->s9d0 = g_unk00934a64;
        f32 d = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
        obj->f98c = d;
        if (d <= 0.0f) {
            obj->f98c = 0.5f;
        }
        (*(u16 *)&obj->facing_angle) = NuAtan2D(pos[0] - obj->v80.x, pos[2] - obj->v80.z);
    } else {
        obj->b9d9 = 2;
        obj->s9d0 = LEGOACT_SUPERCARRY_IDLE;
        obj->f98c = 0.0f;
        if (immediate == 0) {
            if (!(blowup->sa8 & 2) || idx != -1) {
                SuperCarry_PickUpBlowUp(obj);
            }
        }
    }
    if (obj->p54->p24->flags13c & 0x100) {
        obj->f988 = obj->p54->p24->turn_rate;
    } else {
        obj->f988 = 0.5f;
    }
}
