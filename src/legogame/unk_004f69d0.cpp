// legogame/unk_004f69d0.cpp: ported from lb1.

#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp, .. Signals_RegisterGizmo 0x4f2170);
// callbacks named by their RegisterGizmo slot.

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
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "nu2api/nucore/nuvuvectype.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct SIGNAL_s {
    char name[0x10]; // 0x00

    union {
        struct {
            u8 pad10[0x40 - 0x10];
            nuvec_s v40; // 0x40
            u32 pad4c;
        };

        numtx_s mtx; // 0x10
    };

    nuvec_s position; // 0x50
    u32 special5c[3]; // 0x5c, nuhspecial_s
    i16 s68;          // 0x68
    u16 ang6a;        // 0x6a
    u16 ang6c;        // 0x6c
    u16 s6e, s70, s72;
    char b74; // 0x74
    char b75; // 0x75
    u8 pad76[0x77 - 0x76];
    u8 visible : 1;
    u8 active : 1;
    u8 b77_2 : 1;
    u8 has_platform : 1;
    u8 cnt : 2;
    u8 b77_6 : 1;
    f32 f78, f7c;    // 0x7c
    nuvec_s v80;     // 0x80
    char *item8c;    // 0x8c
    nuvec_s v90;     // 0x90
    nuvec_s v9c;     // 0x9c
    i16 platform_id; // 0xa8
    u16 saa;         // 0xaa
    u16 sac;         // 0xac
    i16 sae;         // 0xae

    union {
        struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4];

        struct {
            struct GIZMOBLOWUP_s *blowups_b0[4];
            u8 rtl[0x2ec];
            MINIANIMPACKET_s anim;
        };
    };
} SIGNAL;

typedef struct SIGNALPROGRESS_s {
    u8 suit_letters[0x20]; // 0x00
    u32 active_mask;       // 0x20
    u32 visible_mask;      // 0x24
} SIGNALPROGRESS;

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

struct PickupHolder_s {
    u8 pad0[0x5164 - 0x0];
    char *items;
    i32 count;
};

extern "C" i16 NewPlatPickupInst(void *object, i32 type);

void Unk_InlineUser_004f64c0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

extern "C" i32 EdFileRead(void *data, i32 size);
extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

int NuSpecialExistsFn(nuhspecial_s *special);

i32 Signals_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char name[0x100];
    i32 i;
    if (world->signal_count == 0) {
        i32 version = EdFileReadInt();
        world->signal_count = EdFileReadInt();
        for (i = 0; i < world->signal_count; i++) {
            EdFileRead(world->signals[i].name, 0x10);
            EdFileReadNuVec(&world->signals[i].position);
            world->signals[i].b74 = EdFileReadChar();
            if (version >= 2) {
                world->signals[i].b75 = EdFileReadChar();
                world->signals[i].s68 = EdFileReadShort();
            } else {
                world->signals[i].b75 = 'b';
                world->signals[i].s68 = 0;
            }
            if (version >= 4) {
                world->signals[i].saa = EdFileReadShort();
                EdFileReadNuVec(&world->signals[i].v9c);
                if (version < 6 && !(world->signals[i].saa & 1)) {
                    world->signals[i].saa |= 1;
                    world->signals[i].v9c = world->signals[i].position;
                }
            } else {
                world->signals[i].saa = 0;
                world->signals[i].v9c = world->signals[i].position;
            }
            if (version >= 5) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    EdFileRead(name, len);
                    NuSpecialFind(world->scn140, (nuhspecial_s *)world->signals[i].special5c, name, 0);
                    if (!NuSpecialExistsFn((nuhspecial_s *)world->signals[i].special5c)) {
                        memset(world->signals[i].special5c, 0, sizeof(world->signals[i].special5c));
                    }
                }
            }
            if (version >= 7) {
                i32 n = EdFileReadUnsignedChar();
                i32 k = 0;
                for (i32 j = 0; j < n; j++) {
                    i32 len = EdFileReadChar();
                    if (len != 0) {
                        EdFileRead(name, len);
                        name[len] = 0;
                        GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(world, name);
                        if (blowup != NULL) {
                            world->signals[i].blowups_b0[k] = blowup;
                            k++;
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

// from lb1 legogame/unk_004efef0.cpp
void Signals_InitTerrain(PickupHolder_s *w) {
    i32 i;
    for (i = 0; i < w->count; i++) {
        *(i16 *)(w->items + i * 0x3d0 + 0xa8) = NewPlatPickupInst(w->items + i * 0x3d0 + 0x10, 2);
    }
}

// from lb1 legogame/unk_004efef0.cpp
void *Signals_ReserveBufferSpace(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    world->signals = NULL;
    world->signal_count = 0;
    if (world->current_level->max_signals > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->signals = (SIGNAL *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_signals * sizeof(SIGNAL);
    }
    return world->signals;
}

void Signal_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((SIGNAL *)gizmo->object)->active = active != 0;
    }
}

i32 Signal_ActivateRev(GIZMO *gizmo, i32 active, i32 reverse) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    SIGNAL *signal = (SIGNAL *)gizmo->object;
    if ((reverse & 1) != 0) {
        return active == signal->active;
    }
    signal->active = active == 0;
    return 1;
}

extern "C" i32 DeletePlatinst(i32 index);

static void Signal_SetVisibility(SIGNAL *signal, i32 visible) {
    u8 was_visible = signal->visible;
    signal->visible = visible != 0;
    if (signal->visible && !was_visible) {
        signal->platform_id = NewPlatPickupInst((u8 *)signal + 0x10, 2);
        signal->has_platform = 1;
    } else if (!signal->visible && was_visible) {
        DeletePlatinst(signal->platform_id);
    }
}

void Signal_SetGizmoVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        Signal_SetVisibility((SIGNAL *)gizmo->object, visible);
    }
}

nuvec_s *Signal_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((SIGNAL *)gizmo->object)->position;
    }
    return NULL;
}

struct Unk004f6b10View {
    u8 pad0[0x40 - 0x0];
    nuvec_s pos;
    u8 pad4c[0x50 - 0x4c];
    nuvec_s pos2;
};

// from lb1 legogame/unk_004efef0.cpp
void Unk_004f6b10(Unk004f6b10View *view, const nuvec_s *pos) {
    if (view != NULL && pos != NULL) {
        view->pos2 = *pos;
        view->pos = *pos;
    }
}

int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unk0081dfe4;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" nuvec_s ShadNorm;
extern "C" f32 ShadRoofY;
extern f32 g_unk00943e94;
extern char *Unk_FindItemByByte19(char key);
struct SuitRouteList;
extern SuitRouteList *g_itemTable;
extern i16 id_ROBIN;
extern i16 id_BATMAN;
void FUN_00613220(void *c, void *b, void *a);

struct SignalAnimView {
    char pad0[0xae];
    i16 char_index;
};

void Signal_ResetAnim(SignalAnimView *signal);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" GameObject_s *Player[8];

struct Unk4f0c80Sig {
    char pad0[0x50];
    f32 x, y, z;
    char pad1[0x76 - 0x5c];
    u8 b76;
};

void FUN_004f0c80(Unk4f0c80Sig *s);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;

struct SignalCharModelInner {
    char pad0[0x550];
    i32 f550;
};

struct SignalCharModel {
    char pad0[0xc];
    SignalCharModelInner *inner;
    char pad10[0x6c - 0x10];
};

struct SignalCharSys {
    char pad0[0x18];
    SignalCharModel *models;
    i16 *model_ids;
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model, MINIANIMPACKET_s *mini_packet, f32 frame_step, f32 movement_speed, f32 blend_step);

// The item list's first entry stands in for a letter it does not have.
struct SignalItem {
    u8 pad0[0x10];
    char type; // 0x10
    char key;  // 0x11
};

extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void ResetMiniAnimPacket(MINIANIMPACKET_s *mini_packet, i32 animation);

static void FUN_004f6b50(SIGNAL *signal) {
    if (NuSpecialExistsFn((nuhspecial_s *)signal->special5c) == 0) {
        NewTerrPlatformsOff();
        f32 y = GameShadow(NULL, &signal->position, g_unk0081dfe4, -1);
        if (y != 2000000.0) {
            signal->position.y = y;
            FindAnglesZX(&ShadNorm, &signal->ang6a, &signal->ang6c);
        }
    }
    signal->f78 = 0.85f;
    signal->f7c = 1.0f;
    NuVecRotateZ(&signal->v80, &v010, signal->ang6c);
    NuVecRotateX(&signal->v80, &signal->v80, signal->ang6a);
    NuVecScale(&signal->v90, &signal->v80, 0.6f);
    NuVecAdd(&signal->v90, &signal->v90, &signal->position);
    signal->item8c = Unk_FindItemByByte19(signal->b75);
    if (signal->item8c == NULL) {
        signal->item8c = *(char **)g_itemTable;
    }
    signal->b74 = ((SignalItem *)signal->item8c)->type;
    signal->b75 = ((SignalItem *)signal->item8c)->key;
    if (signal->b74 == 'r') {
        signal->s6e = 0x3d;
        signal->s70 = 0x3e;
        signal->s72 = 0x3f;
    } else {
        signal->s6e = 0x3a;
        signal->s70 = 0x3b;
        signal->s72 = 0x3c;
    }
    signal->visible = 1;
    signal->active = 1;
    signal->b77_2 = 0;
    if (signal->saa & 1) {
        signal->has_platform = 0;
    } else {
        signal->has_platform = 1;
    }
    NuMtxSetRotationY((numtx_s *)((u8 *)signal + 0x10), (u16)signal->s68);
    NuMtxRotateZ((numtx_s *)((u8 *)signal + 0x10), signal->ang6c);
    NuMtxRotateX((numtx_s *)((u8 *)signal + 0x10), signal->ang6a);
    NuMtxTranslate((numtx_s *)((u8 *)signal + 0x10), &signal->position);
    FUN_00613220(&signal->position, (u8 *)signal + 0xc0, *(void **)((u8 *)WorldInfo_CurrentlyActive() + 0x2ac4));
    ResetMiniAnimPacket((MINIANIMPACKET_s *)((u8 *)signal + 0x3ac), 1);
}

extern char *Unk_FindItemByByte19(char key);

struct Unk4f0970Sig {
    char pad0[0x77];
    u8 b0 : 1;
    u8 b1 : 1;
};

// from lb1 legogame/unk_004efef0.cpp
void Signals_Reset(PickupHolder_s *w, i32 unused, char *data) {
    char *s;
    i32 i;
    if (w == NULL) {
        return;
    }
    s = w->items;
    if (s == NULL) {
        return;
    }
    for (i = 0; i < w->count; i++, s += 0x3d0) {
        FUN_004f6b50((SIGNAL *)s);
        if (data != NULL && i < 32) {
            i32 idx = i / 32;
            u32 mask = 1 << (i & 0x1f);
            if (*(u8 *)(data + i) != 0) {
                *(char **)(s + 0x8c) = Unk_FindItemByByte19(*(u8 *)(data + i));
            }
            Signal_SetVisibility((SIGNAL *)s, (*(u32 *)(data + idx * 4 + 0x24) & mask) != 0);
            ((Unk4f0970Sig *)s)->b1 = (*(u32 *)(data + idx * 4 + 0x20) & mask) != 0;
        }
    }
}

struct APICHARSYS_s {
    u8 pad0[0x18];
    CHARACTERMODEL_s *models; // 0x18
    i16 *model_ids;           // 0x1c, by character
};

i32 qrand(void);
extern i16 id_BATMAN;
extern i16 ID_DEFAULTCHARACTER_B;

void Signals_LateUpdate(void *world_ptr, void *data, f32 delta_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SIGNAL *s = world->signals;
    for (i32 i = 0; i < world->signal_count; i++, s++) {
        s->f78 = qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f + (f64)0.8f;
        if (NuSpecialExistsFn((nuhspecial_s *)s->special5c) != 0) {
            nuvec_s *pos = NuSpecialGetDrawPos((nuhspecial_s *)s->special5c);
            if (pos != NULL) {
                s->position = *pos;
                *(nuvec_s *)&s->mtx.m30 = *pos;
            }
        }
        if (s->visible && s->active) {
            f32 target;
            if (s->b77_2) {
                i32 j;
                for (j = 0; j < 8; j++) {
                    GameObject_s *p = Player[j];
                    if (p != NULL && (p->flags1fc & 1) != 0 && (p->flags1fc & 0x1000) != 0 && p->type15b0 == *(i16 *)(s->item8c + 0x40) &&
                        NuVecDistSqr(&p->v80, &s->v90, NULL) < (f64)0.49000007f) {
                        nuvec_s off;
                        NuVecSub(&off, &p->v80, &s->position);
                        f32 along = NuVecDot(&off, &s->v80);
                        f32 dist = NuVecMag(&off);
                        f32 r = p->radius + (f64)0.3f;
                        f32 lat = dist * dist - along * along;
                        if (lat < r * r) {
                            break;
                        }
                    }
                }
                if (j == 8) {
                    s->b77_2 = 0;
                }
                target = 0.0f;
            } else {
                target = 1.0f;
            }
            s->f7c = SeekLinearF(s->f7c, target, FRAMETIME * 3.0);
            if (s->cnt > 0) {
                s->cnt = s->cnt - 1;
            }
            FUN_00613220(&s->position, s->rtl, world->rtl_set);
            if (s->b74 == 'b') {
                i16 model = apicharsys->model_ids[id_BATMAN];
                if (model != -1) {
                    UpdateMiniAnimPacket(&apicharsys->models[model], &s->anim, FRAMETIME * 30.0, 1.0f, FRAMETIME);
                }
            } else if (s->b74 == 'r') {
                i16 model = apicharsys->model_ids[ID_DEFAULTCHARACTER_B];
                if (model != -1) {
                    UpdateMiniAnimPacket(&apicharsys->models[model], &s->anim, FRAMETIME * 30.0, 1.0f, FRAMETIME);
                }
            }
        } else {
            s->f7c = 0.0f;
            s->b77_2 = 0;
        }
    }
}

SIGNAL *Signals_FindNearest(WORLDINFO_s *world, nuvec_s *position, GameObject_s *object, f32 *distance) {
    SIGNAL *s = world->signals;
    SIGNAL *nearest = NULL;
    f32 nearest_distance = 1.0e9f;
    for (i32 i = 0; i < world->signal_count; i++, s++) {
        f32 d;
        if (object != NULL) {
            if (!s->visible || !s->active || s->b77_2 || *(i16 *)(s->item8c + 0x40) != object->type15b0) {
                continue;
            }
            d = NuVecDistSqr(position, &s->v90, NULL);
        } else {
            d = NuVecDistSqr(position, &s->position, NULL);
        }
        if (d < nearest_distance) {
            nearest_distance = d;
            nearest = s;
        }
    }
    if (distance != NULL) {
        *distance = nearest_distance;
    }
    return nearest;
}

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
int NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);

// from lb1 legogame/unk_004efef0.cpp
// Draws the two rotating marker specials (level objects 200 and 201) at pos.
// pos arrives in edi (register convention), scale and alpha on the stack.
static void FUN_004f7310(nuvec_s *pos, f32 scale, f32 alpha) {
    WORLDINFO_s *w = WorldInfo_CurrentlyActive();
    numtx_s mtx;
    numtx_s *m = (numtx_s *)&mtx;
    nuvec_s s;
    if (pos == NULL) {
        return;
    }
    s.x = s.y = s.z = scale;
    if (w->lev_objs[274].active != 0) {
        NuMtxSetScale(m, &s);
        NuMtxRotateZInline(&mtx.m00, -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
        NuMtxMulR(m, m, &GameCam->render_mtx);
        NuMtxTranslate(m, pos);
        NuSpecialDrawAtAlpha(&WORLD->lev_objs[274].special, m, alpha);
    }
    if (w->lev_objs[275].active != 0) {
        NuMtxSetScale(m, &s);
        NuMtxRotateZInline(&mtx.m00, (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
        NuMtxMulR(m, m, &GameCam->render_mtx);
        NuMtxTranslate(m, pos);
        NuSpecialDrawAtAlpha(&WORLD->lev_objs[275].special, m, alpha);
    }
}

struct SignalCharacter { // size 0x48
    u8 pad0[0x34];
    f32 bottom; // 0x34
    f32 top;    // 0x38
    u8 pad3c[0x48 - 0x3c];
};

struct SignalDrawSuit {
    u8 pad0[0xc];
    u32 flags; // 0x0c
    u8 pad10[0x2c - 0x10];
    u32 layer_mask; // 0x2c
};

extern "C" SignalCharacter *CDataList;
extern i16 id_GLIDE_PACK;
extern "C" i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *packet, numtx_s *mtx, numtx_s *a, numtx_s *b,
                                      numtx_s *locators, GameObject_s *object, u32 layers, void *d);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);

void FUN_004f7530(SIGNAL *signal) {
    ANIMPACKET_s anim = {0.0f};
    numtx_s mtx;
    nuvec_s position;
    f32 height;
    CHARACTERMODEL_s *model = NULL;
    CHARACTERMODEL_s *pack = NULL;
    if (signal->item8c == NULL) {
        return;
    }
    if (signal->b74 == 'b') {
        i16 id = apicharsys->model_ids[id_BATMAN];
        if (id != -1) {
            height = CDataList[id_BATMAN].top - CDataList[id_BATMAN].bottom;
            model = &apicharsys->models[id];
            if (((SignalDrawSuit *)signal->item8c)->flags & 2) {
                i16 pack_id = apicharsys->model_ids[id_GLIDE_PACK];
                if (pack_id != -1) {
                    pack = &apicharsys->models[pack_id];
                }
            }
        }
    } else if (signal->b74 == 'r') {
        i16 character = ID_DEFAULTCHARACTER_B;
        i16 id = apicharsys->model_ids[character];
        if (id != -1) {
            height = CDataList[character].top - CDataList[character].bottom;
            model = &apicharsys->models[id];
        }
    }
    if (model == NULL) {
        return;
    }
    position = signal->v90;
    position.y = position.y - height * 0.5;
    position.y += NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 10.0f) / 10.0 * 65536.0)) * (f64)0.05f;
    NuMtxSetRotationY(&mtx, (u16)(i32)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0));
    NuMtxTranslate(&mtx, &position);
    AnimPacket_MiniToFull(&signal->anim, &anim);
    GameDrawCharacterModel(model, &anim, &mtx, NULL, NULL, NULL, NULL, ((SignalDrawSuit *)signal->item8c)->layer_mask, NULL);
    if (pack != NULL) {
        GameDrawCharacterModel(pack, &anim, &mtx, NULL, NULL, NULL, NULL, 0xffffffff, NULL);
    }
}

void FUN_0063de30(void *a, f32 b);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void FUN_004f1330(nuvec_s *pos, f32 scale, f32 alpha);

struct Unk4f1a00Blowup {
    u8 pad0[0x40];
    nuvec_s pos;
    u8 pad4c[0xa0 - 0x4c];
    u32 flags;
};

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FUN_004f1550(SIGNAL *s, f32 scale);

void Unk_InlineUser_004f7310(nuvec_s *pos, f32 scale, f32 alpha) {
    FUN_004f7310(pos, scale, alpha);
}

void FUN_004f7530(SIGNAL *signal);
void FUN_00612e00(void *rtl, f32 level);

void Signals_Draw(void *world_ptr, void *data, f32 delta_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SIGNAL *s = world->signals;
    numtx_s mtx;
    for (i32 i = 0; i < world->signal_count; i++, s++) {
        FUN_00612e00(s->rtl, 1.0f);
        if ((NuSpecialExistsFn((nuhspecial_s *)s->special5c) && !NuSpecialGetVisibilityFn((nuhspecial_s *)s->special5c)) || !s->visible) {
            if (!s->has_platform) {
                if (s->blowups_b0[0] == NULL) {
                    FUN_004f7310(&s->v9c, 1.0f, 1.0f);
                } else {
                    s->has_platform = 1;
                    for (i32 j = 0; j < 4; j++) {
                        Unk4f1a00Blowup *blowup = (Unk4f1a00Blowup *)s->blowups_b0[j];
                        if (blowup == NULL) {
                            break;
                        }
                        if (blowup->flags & 0x4000) {
                            FUN_004f7310(&blowup->pos, 1.0f, 1.0f);
                            s->has_platform = 0;
                        }
                    }
                }
            }
        } else {
            mtx = s->mtx;
            if (world->lev_objs[57].active != 0) {
                NuSpecialDrawAt(&world->lev_objs[57].special, &mtx);
            }
            if (s->active) {
                if (world->lev_objs[(i16)s->s70].active != 0) {
                    NuSpecialDrawAt(&world->lev_objs[(i16)s->s70].special, &mtx);
                }
                if (world->lev_objs[(i16)s->s72].active != 0) {
                    f32 size = s->f78;
                    nuvec_s diff;
                    NuVecSub(&diff, &GameCam->position, &s->position);
                    f32 dot = NuVecDot(&diff, &s->v80);
                    f32 mag = NuVecMag(&diff);
                    f32 d = mag * mag - dot * dot;
                    if (d < 2.25f) {
                        f32 t;
                        if (d <= 0.5625f) {
                            t = 0.0f;
                        } else {
                            d = NuFsqrt(d);
                            t = (d - 0.75) / 0.75;
                        }
                        if (dot < 0.0f || dot > 2.0f) {
                            if (dot >= 0.0f) {
                                d = dot - 2.0;
                            } else {
                                d = -dot;
                            }
                            if (d < 0.75f) {
                                t += (1.0f - t) * (d / 0.75);
                            } else {
                                t = 1.0f;
                            }
                        }
                        size *= t;
                    }
                    size *= s->f7c;
                    if (size > 0.0f) {
                        NuSpecialDrawAtAlpha(&world->lev_objs[(i16)s->s72].special, &mtx, size);
                        if (s->cnt == 0) {
                            FUN_004f7530(s);
                        }
                    }
                }
            } else if (world->lev_objs[(i16)s->s6e].active != 0) {
                NuSpecialDrawAt(&world->lev_objs[(i16)s->s6e].special, &mtx);
            }
        }
    }
}

struct Unklb1x004f0650View {
    char pad0[0x30];
    nuvec_s pos; // 0x30
    char pad3c[0x50 - 0x3c];
    nuvec_s pos2; // 0x50
};

struct Unk4f0c80Cam {
    char pad0[0x11c];
    f32 x, y, z;
};

struct Unklb1x_4f0_c80Sig {
    char pad0[0x50];
    f32 x, y, z;
    char pad1[0x76 - 0x5c];
    u8 b76;
};
struct SignalAnimView;

struct Unklb1x_4f0_970Sig {
    char pad0[0x77];
    u8 b0 : 1;
    u8 b1 : 1;
};

struct Unklb1x_4f0_a70Item {
    char pad0[0x50];
    nuvec_s position;
    char pad5c[0x77 - 0x5c];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 4;
    u8 b6 : 1;
    char pad78[0x8c - 0x78];
    char *item;
    char pad90[0xae - 0x90];
    i16 id;
    char padb0[0x3d8 - 0xb0];
};

#define UNK_4F0A70_PLAYER(j) ((Unklb1x_4f0_a70Object *)Player[j])

struct Unklb1x_4f0_a70Object {
    char pad0[0x80];
    nuvec_s position;
    char pad8c[0x1fc - 0x8c];
    u32 flags;
    char pad200[0x257 - 0x200];
    u8 state257;
    char pad258[0x1144 - 0x258];
    char *item;
    char pad1148[0x15b0 - 0x1148];
    i16 id;
};

struct Unklb1x_4f1_1a0World {
    char pad0[0x51d4];
    char *signals;
    i32 signal_count;
};

struct Unklb1x_4f1_1a0Item {
    u8 pad0[0x48];
    u16 id48; // 0x48
    u16 id4a; // 0x4a
};

struct Unklb1x_4f1_1a0Object {
    u8 pad0[0x15b0];
    i16 character_id; // 0x15b0
};

struct Unk4f1550Anim {
    f32 first;
    u32 rest[0x44 / 4];
};

i32 Signals_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_signals;
    }
    return 0;
}

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/unk_005c9ac0.cpp
struct Signal004f7c60 { // size 0x3d0
    char name[0x3d0];   // 0x00
};

struct World004f7c60 {
    u8 pad0000[0x5164];
    Signal004f7c60 *signals; // 0x5164
    i32 signal_count;        // 0x5168
};

void Signals_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    World004f7c60 *world = (World004f7c60 *)world_ptr;
    for (i32 i = 0; i < world->signal_count; i++) {
        if (NuStrLen(world->signals[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->signals[i]);
        }
    }
}

struct SHARD_s;
struct SUIT_INITIALIZER_RECORD;
struct NUPORTAL;
struct TUBE;
struct techno_s;
struct level_script_process_s;
struct gizobstacle_s;
struct gizforce_s;
struct GIZTURRET_s;
struct GIZSPECIAL_s;
struct pushblock_s;
struct GIZSPINNER_s;
struct GIZBUILDIT;
struct GIZMOBLOWUP;
struct LEDGE_s;
struct zipup_s;
struct GIZMOPICKUP;
struct gizaimessage_s;

struct SIGNAL_s_4f7ce0 {   // size 0x94
    char name[16];         // 0x00
    NUMTX matrix;          // 0x10
    NUVEC position;        // 0x50
    u16 yaw;               // 0x5c
    u16 terrain_pitch;     // 0x5e
    u16 terrain_roll;      // 0x60
    i16 animation_0;       // 0x62
    i16 animation_1;       // 0x64
    i16 animation_2;       // 0x66
    char character_letter; // 0x68
    char suit_letter;      // 0x69

    union { // size 0x1
        u8 flags;

        struct {                   // size 0x1
            u8 visible : 1;        // 0x6a:0
            u8 active : 1;         // 0x6a:1
            u8 in_use : 1;         // 0x6a:2
            u8 reserved_flags : 5; // 0x6a:3
        };
    }; // 0x6a

    u8 pad_6b;                            // 0x6b
    f32 radius;                           // 0x6c
    f32 scale;                            // 0x70
    NUVEC normal;                         // 0x74
    struct SUIT_INITIALIZER_RECORD *suit; // 0x80
    NUVEC target_position;                // 0x84
    i16 platform_id;                      // 0x90
    u16 pad_92;                           // 0x92
};

/* The record of the gizmo's type, one member per type. */
typedef struct gizmo_s_4f7ce0 { // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s_4f7ce0 *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    i16 user_index; // 0x4
    u8 type_id;     // 0x6
    u8 unknown_07;  // 0x7
} GIZMO_4f7ce0;

// from saga-pc legogame/signal.cpp
extern "C" char *Signal_GetGizmoName(GIZMO_4f7ce0 *gizmo) {
    SIGNAL_s_4f7ce0 *signal = gizmo != NULL ? gizmo->signal : NULL;
    return signal != NULL ? signal->name : NULL;
}

i32 Signal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    SIGNAL *signal = (SIGNAL *)gizmo->object;
    if (signal->visible && signal->active) {
        return 1;
    }
    return 0;
}

char *Signal_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

i32 Signal_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *Signals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SIGNALPROGRESS));
}

void Signals_ClearProgress(void *world, void *progress_data) {
    SIGNALPROGRESS *progress = (SIGNALPROGRESS *)progress_data;
    if (progress != NULL) {
        memset(progress->suit_letters, 0, sizeof(progress->suit_letters));
        progress->active_mask = 0xffffffff;
        progress->visible_mask = 0xffffffff;
    }
}

struct SignalWorldView {
    u8 pad0[0x5164 - 0x0];
    char *signals;
    i32 signal_count;
};

struct Unk4f2070Progress {
    char state[0x20];
    i32 m20[1];
    i32 m24[1];
};

struct Unk4f2070Signal {
    u8 pad0[0x77 - 0x0];
    u8 f77;
    u8 pad78[0x8c - 0x78];
    char *p8c;
    u8 pad90[0x3d0 - 0x90];
};

// from lb1 legogame/unk_004efef0.cpp
void Signals_StoreProgress(void *world, void *unused, void *progress) {
    SignalWorldView *w = (SignalWorldView *)world;
    Unk4f2070Progress *p = (Unk4f2070Progress *)progress;
    if (p == NULL) {
        return;
    }
    memset(p->state, 0, sizeof(p->state));
    p->m20[0] = -1;
    p->m24[0] = -1;
    if (w == NULL || w->signals == NULL) {
        return;
    }
    Unk4f2070Signal *s = (Unk4f2070Signal *)w->signals;
    for (i32 i = 0; i < w->signal_count && i < 32; i++, s++) {
        i32 word = i / 32;
        i32 bit = 1 << (i & 0x1f);
        p->state[i] = ((Unk4f2070Signal *)w->signals)[i].p8c[0x11];
        if ((s->f77 & 1) == 0) {
            p->m24[word] &= ~bit;
        }
        if ((s->f77 & 2) == 0) {
            p->m20[word] &= ~bit;
        }
    }
}

struct SignalMoveModel {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct SignalPad {
    nupad_s *nupad;
};

struct SignalSuit {
    u8 pad0[0x3c - 0x0];
    u32 character_flags;
    u8 pad40[0x44 - 0x40];
};

void Unk005cf920(char *obj);

struct SignalSuitTable {
    SignalSuit *items;
    i32 count;
};

extern u32 g_itemMask;
void NewBuzz(nupad_s *pad, float duration, i32);
void NewRumble(nupad_s *pad, float strength, i32);
char *FUN_004f11a0(char *w, nuvec_s *position, char *object, f32 *distance, i32 flag);

struct PlayerCheckInfo {
    char pad0[0x48];
    u16 id_a;
    u16 id_b;
};

struct PlayerCheckB {
    char pad0[0x7c];
    f32 value;
    char pad1[0x8c - 0x80];
    PlayerCheckInfo *info;
};

i32 PlayerTargetCheck(GameObject_s *a, PlayerCheckB *b);
struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);

struct SignalContextInfo {
    u8 pad0[8];
    u64 flags; // 0x08
};

extern CHARCONTEXTINFO_s *CInfo;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

struct SignalObject_4f8010 {
    u8 gap0[0x50 - 0x0];
    SignalMoveModel *model;
    u8 gap54[0x80 - 0x54];
    nuvec_s position;
    u8 gap8c[0x1fc - 0x8c];
    u32 flags1fc;
    u8 gap200[0x246 - 0x200];
    u16 h246;
    u8 gap248[0x24d - 0x248];
    u8 f24d;
    u8 gap24e[0x48c - 0x24e];
    u32 capabilities;
    u8 gap490[0x980 - 0x490];
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x9a8 - 0x98c];
    SIGNAL *signal;
    u8 pad9ac[0x9b0 - 0x9ac];
    SIGNAL *f9b0;
    u8 pad9b4[0x9b6 - 0x9b4];
    u16 h9b6;
    u8 pad9b8[0x9ba - 0x9b8];
    i16 context_animation;
    u8 pad9bc[0x9c5 - 0x9bc];
    signed char context;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 context_flags;
    u8 pad9d0[0x1114 - 0x9d0];
    SignalPad *pad;
    u8 pad1118[0x112c - 0x1118];
    SignalSuit *suit;
    u8 gap1130[0x150c - 0x1130];
    i16 character_id;
    u8 pad150e[0x1514 - 0x150e];
    i16 platform_id;
    u8 pad1516[0x1518 - 0x1516];
};

struct Unk004f8470Target {
    char pad0[0x90];
    f32 x;
    f32 y;
    f32 z;
};

struct Unk004f8470 {
    u8 pad0[0x80 - 0x0];
    f32 px;
    f32 py;
    f32 pz;
    u8 pad8c[0x9a8 - 0x8c];
    Unk004f8470Target *target;
    u8 pad9ac[0x13a4 - 0x9ac];
    f32 vx;
    f32 vy;
    f32 vz;
};

// from lb1 legogame/unk_004efef0.cpp
i32 FUN_004f8470(Unk004f8470 *p) {
    Unk004f8470Target *t = p->target;
    p->vx = (t->x - p->px) * 5.0;
    p->vy = (t->y - p->py) * 5.0;
    p->vz = (t->z - p->pz) * 5.0;
    return 1;
}

#define U8(o, off) (*(u8 *)((o) + (off)))
#define U16(o, off) (*(u16 *)((o) + (off)))
#define PTR(o, off) (*(char **)((o) + (off)))
i32 RotDiff(u16 current, u16 target);
#define F32(o, off) (*(f32 *)((o) + (off)))
extern u32 g_unk00933130;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];

struct Unk004f37e0CInfo {
    char pad0[8];
    u64 flags;
};

extern i32 g_unk009cceb0;
extern f32 g_unk00944020;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 flags);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960e1c;
i32 ObjLandReady(GameObject_s *obj);
extern i16 g_unk00961b14;
extern u16 g_unk00961b10;

// The index of each cheat in the table at 0x936f10, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

void FUN_004f2da0(char *target);

struct Unk004f3110Slot {
    nuvec_s pos;   // 0x00
    nuvec_s hit;   // 0x0c
    char *obj;     // 0x18
    char *target;  // 0x1c
    f32 f20;       // 0x20
    f32 best_dist; // 0x24
    f32 f28;       // 0x28
    u16 state;     // 0x2c
    i16 index;     // 0x2e
};

extern Unk004f3110Slot g_unk009cce50[2];
i32 FUN_004f3110(u32 index);
void FUN_004f3370(u32 index);

extern i32 g_unk00ac9394;
extern "C" GameObject_s *Player[8];
extern i32 g_unk00933c3c;

static f32 NuSinApprox_004f84e0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_004f84e0(i32 angle) {
    return NuSinApprox_004f84e0(angle);
}

static f32 NuCosApprox_004f85a0(i32 angle) {
    return NuSinApprox_004f84e0(angle + 0x4000);
}

f32 Unk_InlineUser_004f85a0(i32 angle) {
    return NuCosApprox_004f85a0(angle);
}

static void VuVecSet_004f85c0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_004f85c0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004f85c0(v, x, y, z, w);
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

struct Unklb1x_4f2_070Signal {
    char pad0[0x77];
    u8 f77;
    char pad78[0x8c - 0x78];
    char *p8c;
    char pad90[0x3d8 - 0x90];
};

struct Unklb1x_4f2_070Progress {
    char state[0x20];
    i32 m20[1];
    i32 m24[1];
};

struct PlayerCheckA {
    char pad0[0x1fc];
    u32 flags;
    char pad1[0x1144 - 0x200];
    void *target;
    char pad2[0x15b0 - 0x1148];
    u16 id;
};

struct nupad_s;

struct SignalObject {
    u8 pad0[0x50];
    SignalMoveModel *model; // 0x50
    u8 pad54[0x80 - 0x54];
    nuvec_s position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 h246; // 0x246
    u8 pad248[0x24d - 0x248];
    u8 f24d; // 0x24d
    u8 pad24e[0x48c - 0x24e];
    u32 capabilities; // 0x48c
    u8 pad490[0x98c - 0x490];
    f32 context_timer; // 0x98c
    u8 pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    u8 gap99c[0x9b0 - 0x99c];
    SIGNAL *f9b0;
    u8 gap9b4[0x9b6 - 0x9b4];
    u16 h9b6;
    u8 pad9b8[0x9bc - 0x9b8];
    SIGNAL *signal; // 0x9bc
    u8 pad9c0[0x9c4 - 0x9c0];
    SIGNAL *f9c4; // 0x9c4
    u8 pad9c8[0x9ca - 0x9c8];
    u16 h9ca; // 0x9ca
    u8 pad9cc[0x9d0 - 0x9cc];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    signed char context; // 0x9db
    u8 pad9dc[0x9e4 - 0x9dc];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0x112c - 0x9e8];
    SignalPad *pad; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    SignalSuit *suit; // 0x1144
    u8 pad1148[0x15b0 - 0x1148];
    i16 character_id; // 0x15b0
    u8 pad15b2[0x15b8 - 0x15b2];
    i16 platform_id; // 0x15b8
};

struct Unklb1x004f2810Target {
    char pad0[0x90];
    f32 x;
    f32 y;
    f32 z;
};

struct Unklb1x004f2810 {
    char pad0[0x80];
    f32 px;
    f32 py;
    f32 pz;
    char pad1[0x9bc - 0x8c];
    Unklb1x004f2810Target *target;
    char pad2[0x1440 - 0x9c0];
    f32 vx;
    f32 vy;
    f32 vz;
};

void *Signals_ReserveBufferSpace(void *world_ptr);

i32 Signals_Load(void *world_ptr, void *unused);

void Signals_LateUpdate(void *world_ptr, void *data, f32 delta_time);

void Signals_Draw(void *world_ptr, void *data, f32 delta_time);

ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id) {
    static char *name = "Signal";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(SIGNALPROGRESS);
    addtype.fns.get_max_gizmos_fn = Signals_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Signals_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Signals_LateUpdate;
    addtype.fns.draw_fn = Signals_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = (GIZMOGETGIZMONAMEFN)Signal_GetGizmoName;
    addtype.fns.get_output_fn = Signal_GetOutput;
    addtype.fns.get_output_name_fn = Signal_GetOutputName;
    addtype.fns.get_num_outputs_fn = Signal_GetNumOutputs;
    addtype.fns.activate_fn = Signal_Activate;
    addtype.fns.activate_rev_fn = Signal_ActivateRev;
    addtype.fns.set_visibility_fn = Signal_SetGizmoVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Signal_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Signals_AllocateProgressData;
    addtype.fns.clear_progress_fn = Signals_ClearProgress;
    addtype.fns.store_progress_fn = Signals_StoreProgress;
    addtype.fns.reset_fn = (GIZMOPROGRESSFN)Signals_Reset;
    addtype.fns.reserve_buffer_space_fn = Signals_ReserveBufferSpace;
    addtype.fns.load_fn = Signals_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}

void FUN_005b60f0(void *object);

void Signal_MoveCode(WORLDINFO_s *world, SignalObject_4f8010 *object) {
    f32 distance;
    if (object->context == 0x4c) {
        f32 *animation_time = NULL;
        if (object->model->animations[object->context_animation] == NULL ||
            (animation_time = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8), object->context_animation, 1, 0)) != NULL) {
            i32 exchange = 0;
            object->signal->cnt = 2;
            f32 elapsed = object->context_timer + FRAMETIME;
            object->context_timer = elapsed;
            if (elapsed >= object->context_duration) {
                object->context = -1;
                if ((object->context_flags & 0x40) == 0) {
                    exchange = 1;
                }
                FUN_005b60f0(object);
            } else if ((object->context_flags & 0x40) == 0 && animation_time != NULL) {
                f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->model, object->context_animation, 0);
                if (frame >= 1.0f && *animation_time >= frame) {
                    exchange = 1;
                }
            }
            if (exchange != 0) {
                object->signal->b77_2 = 1;
                object->context_flags |= 0x40;
                object->capabilities &= ~object->suit->character_flags;
                SIGNAL *signal = object->signal;
                SignalSuit *old_suit = object->suit;
                object->suit = (SignalSuit *)signal->item8c;
                signal->item8c = (char *)old_suit;
                object->capabilities |= object->suit->character_flags;
                for (i32 i = 0; i < ((SignalSuitTable *)g_itemTable)->count; i++) {
                    if (object->suit == &((SignalSuitTable *)g_itemTable)->items[i]) {
                        g_itemMask |= 1 << i;
                        break;
                    }
                }
                ResetMiniAnimPacket(&object->signal->anim, 1);
                NewBuzz(object->pad->nupad, 0.1f, 0);
                NewRumble(object->pad->nupad, 0.6f, 0);
            }
            if ((object->context_flags & 0x40) == 0) {
                NewRumble(object->pad->nupad, qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
            }
        }
    }
    if (object->flags1fc & 0x80) {
        SIGNAL *signal = Signals_FindNearest(world, &object->position, (GameObject_s *)object, &distance);
        if (signal != NULL && distance < (f64)0.49000007f) {
            if (object->suit == (SignalSuit *)signal->item8c) {
                signal->f7c = distance / (f64)0.49000007f;
                return;
            }
            if (!NetCharMatches((NetCharView *)object, 0x4c) || object->f9b0 != signal) {
                if (!(distance < 0.0625f) || object->f24d != 0 || object->context == 0x4c || object->context == 0x1f ||
                    object->context == 0x2b || object->context == 0x4b ||
                    (((SignalContextInfo *)CInfo)[object->context].flags & 0x800) != 0) {
                    return;
                }
            }
            object->context_timer = 0.0f;
            object->context = 0x4c;
            object->signal = signal;
            object->context_animation = 0x96;
            object->context_duration = AnimDuration(object->character_id, 0x96, 0.0f, 0.0f, 1);
            if (object->context_duration <= 0.0f) {
                object->context_duration = 1.0f;
            }
            object->context_flags &= ~0x40;
            object->h9b6 = object->h246;
            GameAudio_PlaySfx(0x68, &object->position, 0, 0);
        }
    }
}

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
static f32 g_unk0091a784 = 1.7f;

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
                    if (!(dot >= NuSinApprox_004f84e0(0x5a4f))) {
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
                    if (!(dot >= NuSinApprox_004f84e0(0x5a4f))) {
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
