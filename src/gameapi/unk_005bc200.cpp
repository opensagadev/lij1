// gameapi/unk_005bc200.cpp: ported from lb1.
// gameapi/unk_lb1x005c9ac0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Shard file (ShardSys_Init ..
// Shards_RegisterGizmo 0x5ca810, then Shard_Collect); callbacks named by
// their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/ai/aisys_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *Shard_OutputName = "Got";
f32 g_unk00934424 = 0.75f;
f32 g_unk00934428 = 0.08f;
f32 g_unk0093442c = 2.0f;
i16 g_unk00934430 = 3;

typedef struct SHARD_s {
    char name[0x10];         // 0x00
    nuvec_s position;        // 0x10
    nuvec_s draw_position;   // 0x1c
    nuvec_s screen_position; // 0x28
    i16 special;             // 0x34, index into ShardSys->list
    u16 rot36;               // 0x36
    u16 rot38;               // 0x38
    u16 rot3a;               // 0x3a
    u8 active : 1;           // 0x3c
    u8 visible : 1;          // 0x3c bit 1
    u8 spinning : 1;         // 0x3c bit 2
    u8 collected : 1;        // 0x3c bit 3
    u8 drawn : 1;            // 0x3c bit 4
    u8 touched : 1;          // 0x3c bit 5
    u8 tilt_x : 1;           // 0x3c bit 6, the spin goes into rot36 instead of rot38
    u8 pad3d[0x40 - 0x3d];
    f32 f40;                 // 0x40
    GameObject_s *collector; // 0x44
    nuvec_s velocity;        // 0x48
} SHARD;

typedef struct SHARDPROGRESS_s {
    u32 collected[4]; // 0x00
    u32 active[4];    // 0x10
    u32 visible[4];   // 0x20
} SHARDPROGRESS;

extern SHARDSYS *ShardSys;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

u64 Cheats_CheckFlags(u64 flags);

extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
extern "C" nuvec_s v010;

extern "C" i32 Shards_Load(void *world_ptr, void *unused);

void *Shards_ReserveBufferSpace(void *world_ptr);

static void Shard_Reset(SHARD *shard, WORLDINFO_s *world) {
    shard->active = 1;
    shard->visible = 1;
    shard->collected = 0;
    shard->drawn = 0;
    shard->special = qrand() / (0xffff / ShardSys->count + 1);
    for (i32 i = 0; i < ShardSys->count; i++) {
        if (world->lev_objs[ShardSys->list[shard->special]].active != 0) {
            break;
        }
        shard->special++;
        if (shard->special == ShardSys->count) {
            shard->special = 0;
        }
    }
    shard->rot3a = qrand();
    shard->f40 = 0.0f;
    shard->spinning = 0;
    shard->touched = 0;
    shard->draw_position = shard->position;
    shard->collector = NULL;
}

extern "C" void Shards_Reset(void *world_ptr, void *unused, void *progress_ptr);

extern "C" void Shard_Activate(GIZMO *gizmo, i32 active);

extern "C" void Shard_SetVisibility(GIZMO *gizmo, i32 visible);

extern "C" void Shards_UpdateBeforeCharacters(void *world_ptr, void *unused, f32 dt);

// The part of GameObject_s counted here.
typedef struct SHARDCOLLECTOR_s {
    u8 pad0[0x1508];
    u16 shards; // 0x1508
} SHARDCOLLECTOR;

typedef struct SHARDEFFECT_s {
    i32 effect; // 0x00, -1 none
    u8 pad4[0x14 - 4];
} SHARDEFFECT;

typedef struct SHARDEFFECTS_s {
    u8 pad0[8];
    SHARDEFFECT *list; // 0x08
} SHARDEFFECTS;

typedef void (*SHARDSUCKPOSFN)(GameObject_s *obj, nuvec_s *out);
extern "C" f32 FRAMETIME;
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;
extern i32 g_unklb1x009605b4;
extern i32 g_unklb1x00966654[];
extern "C" ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a90270;

void NuCameraTransformScreenClip(nuvec_s *screen, nuvec_s *world, i32 count, numtx_s *matrix);

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, nuvec_s *position, nuvec_s *emitter_momentum, nuvec_s *particle_momentum,
                                i32 count);

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// Where the collector sucks shards to (the Mac's Attracto_GetSuctionPos).
static inline void ShardGetSuckPos(GameObject_s *obj, nuvec_s *out) {
    if (((SHARDSUCKPOSFN *)ShardSys)[1] != NULL) {
        ((SHARDSUCKPOSFN *)ShardSys)[1](obj, out);
    } else {
        *out = obj->v80;
    }
}

void Shards_UpdateAfterCharacters(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SHARD *shard = world->shards;
    f32 scale = Cheats_CheckFlags(0x80000000) ? 5.0f : 3.0f;
    i32 count = 0;
    i32 collect =
        Cheats_CheckFlags(0x100000000) && ((player != NULL && player->p1144 != NULL && (*((u8 *)player->p1144 + 0x14) & 0x80)) ||
                                           (player2 != NULL && player2->p1144 != NULL && (*((u8 *)player2->p1144 + 0x14) & 0x80)));
    SHARD *list[128];
    nuvec_s target;
    nuvec_s velocity;
    i32 handle;
    nuvec_s offset;
    for (i32 i = 0; i < world->shard_count; i++, shard++) {
        if (!shard->collected) {
            NuCameraTransformScreenClip(&shard->screen_position, &shard->draw_position, 1, NULL);
        }
        if (shard->spinning) {
            if (shard->collector == NULL) {
                shard->spinning = 0;
                shard->touched = 0;
                shard->collected = 0;
                shard->f40 = 0.0f;
                continue;
            }
            ShardGetSuckPos(shard->collector, &target);
            NuVecSub(&velocity, &target, &shard->draw_position);
            NuVecNorm(&velocity, &velocity);
            NuVecScale(&velocity, &velocity, scale);
            f32 time = shard->f40 + FRAMETIME;
            shard->f40 = time;
            f32 rate;
            if (time < 1.0f) {
                rate = 5.0f;
            } else if (time < 2.0f) {
                rate = (time - 1.0) * 5.0 + 5.0;
            } else {
                rate = 10.0f;
            }
            shard->velocity.x = SeekValF(shard->velocity.x, velocity.x, rate);
            shard->velocity.y = SeekValF(shard->velocity.y, velocity.y, rate);
            shard->velocity.z = SeekValF(shard->velocity.z, velocity.z, rate);
            shard->draw_position.x += shard->velocity.x * FRAMETIME;
            shard->draw_position.y += shard->velocity.y * FRAMETIME;
            shard->draw_position.z += shard->velocity.z * FRAMETIME;
            if (NuVecDistSqr(&shard->draw_position, &target, NULL) < 0.2f * 0.2f) {
                shard->spinning = 0;
                shard->collected = 1;
                ((SHARDCOLLECTOR *)shard->collector)->shards++;
                if (g_unklb1x009605b4 != -1 && shard->collector->b9db == g_unklb1x009605b4) {
                    shard->collector->f988 = 0.2f;
                }
                NewBuzzFrames(shard->collector->p112c->pad, 1, 0);
                GameAudio_PlaySfx(0xaf, &shard->collector->v80, 0, 0);
                i32 effect = g_unklb1x00966654[qrand() / (0xffff / 3 + 1)];
                if (effect != -1 && ((SHARDEFFECTS *)world->p138)->list[effect].effect != -1) {
                    handle = -1;
                    AddFiniteShotDebrisEffect2(&handle, ((SHARDEFFECTS *)world->p138)->list[effect].effect, &target, NULL,
                                               &shard->collector->velocity, 1);
                }
            }
        } else if (shard->touched) {
            NuVecRotateZ(&offset, &v010, shard->rot38);
            NuVecRotateZ(&offset, &offset, shard->rot36);
            NuVecScale(&offset, &offset, (f32)qrand() * (1.0f / 65535.0f) * 0.0333f);
            NuVecAdd(&shard->draw_position, &shard->position, &offset);
        } else {
            shard->draw_position = shard->position;
            if (collect && !shard->collected &&
                (shard->drawn ||
                 (shard->screen_position.z > 0.0f && shard->screen_position.x >= -1.0f && shard->screen_position.x <= 1.0f &&
                  shard->screen_position.y >= -1.0f && shard->screen_position.x < 1.0f))) { // sic: x again, not y
                list[count++] = shard;
            }
        }
    }
    if (collect && count > 0) {
        f32 per_second = count <= 1 ? 1.0f : count * 0.25;
        if (ParticlesPerSecond(per_second, FRAMETIME) > 0) {
            SHARD *picked = list[qrand() / (0xffff / count + 1)];
            ADDGAMEMSG message = AddGameMsg_Default;
            message.text = g_unk00a90270;
            message.b4f = 4;
            nuvec_s position;
            position.x = picked->position.x;
            position.y = picked->position.y + 0.05f;
            position.z = picked->position.z;
            message.position = &position;
            message.scale = 3.0f;
            message.flags = 0xc007;
            message.alpha = 0x80;
            message.duration = 0.2f;
            f32 colour = (f32)qrand() * (1.0f / 65535.0f);
            if (colour < 0.333f) {
                message.red = 0xff;
                message.green = 0x3f;
                message.blue = 0;
            } else if (colour < 0.667f) {
                message.red = 0;
                message.green = 0xff;
                message.blue = 0x3f;
            } else {
                message.red = 0xff;
                message.green = 0xff;
                message.blue = 0;
            }
            AddGameMsg(&message);
        }
    }
}

void Shards_Draw(void *world_ptr, void *unused, f32 delta_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SHARD *shard = world->shards;
    numtx_s matrix;
    i32 index;
    if (shard == NULL) {
        return;
    }
    for (index = 0; index < world->shard_count; ++index, ++shard) {
        shard->drawn = 0;
        if (shard->collected || !shard->visible) {
            continue;
        }
        if (shard->spinning) {
            u16 spin = (u16)(i32)((f64)shard->f40 * 98304.0 + (f64)(i32)shard->rot3a);
            u16 tumble;
            u16 angle_z;
            u16 angle_x;
            NuMtxSetRotationY(&matrix, spin);
            tumble = (u16)(i32)((f64)shard->f40 * 60620.0);
            angle_z = shard->rot38;
            if (!shard->tilt_x) {
                angle_z += tumble;
            }
            if (angle_z != 0) {
                NuMtxRotateZ(&matrix, angle_z);
            }
            angle_x = shard->rot36;
            if (shard->tilt_x) {
                angle_x += tumble;
            }
            if (angle_x != 0) {
                NuMtxRotateX(&matrix, angle_x);
            }
        } else {
            NuMtxSetRotationY(&matrix, shard->rot3a);
            if (shard->rot38 != 0) {
                NuMtxRotateZ(&matrix, shard->rot38);
            }
            if (shard->rot36 != 0) {
                NuMtxRotateX(&matrix, shard->rot36);
            }
        }
        NuMtxTranslate(&matrix, &shard->draw_position);
        if (world->lev_objs[ShardSys->list[shard->special]].active != 0) {
            shard->drawn = NuSpecialDrawAt(&world->lev_objs[ShardSys->list[shard->special]].special, &matrix);
        }
    }
}

i32 Shards_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_shards;
    }
    return 0;
}

void Shards_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->shard_count; i++) {
        if (NuStrLen(world->shards[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->shards[i]);
        }
    }
}

char *Shard_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SHARD *)gizmo->object)->name : NULL;
}

i32 Shard_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return ((SHARD *)gizmo->object)->collected;
}

char *Shard_GetOutputName(GIZMO *gizmo, i32 output) {
    return Shard_OutputName;
}

i32 Shard_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *Shards_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SHARDPROGRESS));
}

void Shards_ClearProgress(void *world, void *progress_ptr) {
    SHARDPROGRESS *progress = (SHARDPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->collected, 0, sizeof(progress->collected));
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
    }
}

void Shards_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SHARDPROGRESS *progress = (SHARDPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Shards_ClearProgress(NULL, progress);
    if (world != NULL && world->shards != NULL) {
        SHARD *shard = world->shards;
        for (i32 i = 0; i < world->shard_count; i++, shard++) {
            if (i >= 128) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (shard->collected) {
                progress->collected[word] |= bit;
            }
            if (!shard->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!shard->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

static char *Shard_Name = "Shard";

ADDGIZMOTYPE *Shards_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = Shard_Name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(SHARDPROGRESS);
    addtype.fns.get_max_gizmos_fn = Shards_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Shards_AddGizmos;
    addtype.fns.early_update_fn = Shards_UpdateBeforeCharacters;
    addtype.fns.late_update_fn = Shards_UpdateAfterCharacters;
    addtype.fns.draw_fn = Shards_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Shard_GetGizmoName;
    addtype.fns.get_output_fn = Shard_GetOutput;
    addtype.fns.get_output_name_fn = Shard_GetOutputName;
    addtype.fns.get_num_outputs_fn = Shard_GetNumOutputs;
    addtype.fns.activate_fn = Shard_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = Shard_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Shards_AllocateProgressData;
    addtype.fns.clear_progress_fn = Shards_ClearProgress;
    addtype.fns.store_progress_fn = Shards_StoreProgress;
    addtype.fns.reset_fn = Shards_Reset;
    addtype.fns.reserve_buffer_space_fn = Shards_ReserveBufferSpace;
    addtype.fns.load_fn = Shards_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}

// from lb1 gameapi/unk_005c9ac0.cpp
void Shard_Collect(SHARD *shard, GameObject_s *obj) {
    shard->f40 = 0.0f;
    shard->spinning = 1;
    shard->collector = obj;
    NuVecRotateZ(&shard->velocity, &v010, shard->rot38);
    NuVecRotateZ(&shard->velocity, &shard->velocity, shard->rot36);
    NuVecScale(&shard->velocity, &shard->velocity, 3.0f);
    NewBuzzFrames(shard->collector->p112c->pad, 1, 0);
    shard->tilt_x = qrand() < 0x8000;
}

// from lb1 gameapi/unk_005c9ac0.cpp
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *obj) {
    SHARD *shard = world->shards;
    for (i32 i = 0; i < world->shard_count; i++, shard++) {
        if (!shard->collected && shard->spinning && shard->collector == obj) {
            shard->spinning = 0;
            shard->f40 = 0.0f;
            shard->collector = NULL;
        }
    }
}

typedef struct DETONATOR_s {
    nuvec_s pos;
    nuvec_s v0c;
    f32 screen_x;
    f32 screen_y;
    u32 pad20;
    GameObject_s *owner;
    u8 type; // 0x28
    u8 flags;
    u16 x_rotation;
    u16 y_rotation;
    u16 z_rotation;
    f32 timer;
    f32 f34;
    GameObject_s *character;
    void *node;
    u32 pad40[(0x5c - 0x3c) / 4];
} DETONATOR_s;

struct DetonatorBomb { // size 0x34
    f32 f00;
    f32 f04;
    u16 u08;
    u16 u0a;
    i16 light; // 0x0c
    u16 u0e;
    nuvec_s v10;
    u8 pad1c[0x1e - 0x1c];
    i16 u1e;
    i16 u20;
    char name[0x10];
    u8 pad32[0x34 - 0x32];
};

typedef struct DETONATORSYS_s {
    DETONATOR_s *detonators;
    DetonatorBomb bombs[2];
    u8 count;
    u8 bomb_count;
    u8 pad6e[0x70 - 0x6e];
    i16 param_c8;
    i16 param_ca;
    i16 param_cc;
    i16 param_ce;
} DETONATORSYS_s;

static DETONATORSYS_s *Detonator;

struct Unk5d6000Node {
    NUVEC pos; // 0x00
    f32 f0c;   // 0x0c
    f32 f10;   // 0x10
    f32 f14;   // 0x14
    u8 pad18[0x33 - 0x18];
    u8 c33;
    u8 c34;
    u8 c35;
    u8 c36;
};

struct Unk5d6000Spl {
    u32 pad0[2];
    NUVEC *pts; // 0x08
};

struct Unk5d6000Det {
    NUVEC pos;
    NUVEC pos2;
    NUVEC screen;
    GameObject_s *owner;
    u8 type;

    union {
        u8 flags;

        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
        };
    };

    u16 ax;
    u16 ay;
    u16 az;
    f32 timer;
    f32 f34;
    GameObject_s *character;
    Unk5d6000Node *node;
    Unk5d6000Spl *spline;
    i16 seg;
    u8 pad46[0x47 - 0x46];
    u8 f47;
    f32 f48;
    u32 pad4c;
    NUVEC target;
    f32 f5c;
};

struct DETWORLD_s {
    u8 gap0[0x138 - 0x0];
    void *debris;
    void *part_debris;
    u8 gap140[0x5210 - 0x140];
    void *antinode_sys;
};

static f32 NuSinApprox(i32 angle) {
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

f32 Unk_InlineUser_005bc600(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

u16 DetonatorSys_RegisterType(f32 time, u16 flags, f32 speed, u16 object, i16 light, u16 object2, nuvec_s *offset, i16 a, i16 b,
                              char *name) {
    if (Detonator != 0 && Detonator->bomb_count < 2) {
        Detonator->bombs[Detonator->bomb_count].f00 = time;
        Detonator->bombs[Detonator->bomb_count].u08 = flags;
        Detonator->bombs[Detonator->bomb_count].f04 = speed;
        Detonator->bombs[Detonator->bomb_count].u0a = object;
        Detonator->bombs[Detonator->bomb_count].light = light;
        Detonator->bombs[Detonator->bomb_count].u0e = object2;
        Detonator->bombs[Detonator->bomb_count].v10 = *offset;
        Detonator->bombs[Detonator->bomb_count].u1e = a;
        Detonator->bombs[Detonator->bomb_count].u20 = b;
        if (name != 0) {
            NuStrNCpy(Detonator->bombs[Detonator->bomb_count].name, name, 16);
        } else {
            NuStrCpy(Detonator->bombs[Detonator->bomb_count].name, "default");
        }
        Detonator->bomb_count++;
        return Detonator->bomb_count - 1;
    }
    return 0xffff;
}

void DetonatorSys_Init(i32 count, i32 a, i32 b, i32 c, i32 d, VARIPTR *buf, VARIPTR end) {
    if (count < 1) {
        return;
    }
    DETONATORSYS_s *sys = (DETONATORSYS_s *)((buf->addr + 3) & ~3);
    buf->addr = ((usize)(sys + 1) + 3) & ~3;
    sys->detonators = (DETONATOR_s *)buf->addr;
    sys->count = count;
    sys->param_c8 = a;
    sys->param_ca = b;
    sys->param_cc = c;
    sys->param_ce = d;
    Detonator = sys;
    buf->addr += count * sizeof(DETONATOR_s);
}

DETONATOR_s *DetonatorSys_GetList(i32 *count) {
    if (Detonator != 0) {
        if (count != 0) {
            *count = Detonator->count;
        }
        return Detonator->detonators;
    }
    if (count != 0) {
        *count = 0;
    }
    return 0;
}

f32 Unk_InlineUser_005bc6a0(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_005bc6b0(f32 *v) {
    NuVecZeroInline(v);
}

// from lb1 gameapi/unk_005d5590.cpp
i16 Detonators_GetBombLight(i16 bomb) {
    if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count) {
        return Detonator->bombs[bomb].light;
    }
    return -1;
}

// from lb1 gameapi/unk_005d5590.cpp
void Detonators_Reset() {
    if (Detonator != 0) {
        memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
    }
}

// from lb1 gameapi/unk_005d5590.cpp
DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range, GameObject_s *owner) {
    DETONATOR_s *best = 0;
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
                f32 dist = NuVecDistSqr(pos, &d->pos, 0);
                if (dist < best_dist) {
                    best_dist = dist;
                    best = d;
                }
            }
        }
    }
    return best;
}

struct EXPLOSION;
struct APIDEBRISSYS_s;
struct partdebrissys_s;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength, GameObject_s *object, i32 effect, i32 flags);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
extern "C" i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
extern "C" void GameAntinode_UnregisterAntiNode(void *system, void *node);
extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
extern "C" void GameCam_NewShake(struct GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
extern "C" struct GAMECAMERA_s *GameCam;
extern void (*g_unk00ab08a0)(GameObject_s *object);

extern "C" WORLDINFO_s *WORLD;
extern u32 PickupFlickerFrame;

struct DetDrawFlags {
    u8 b0 : 1;
    u8 drawn : 1;
};

DETONATOR_s *Detonator_FindOldest(void) {
    DETONATOR_s *oldest = 0;
    if (Detonator != 0) {
        f32 oldest_time = -1.0f;
        DETONATOR_s *d = Detonator->detonators;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if ((d->flags & 1) && d->timer > oldest_time) {
                oldest_time = d->timer;
                oldest = d;
            }
        }
    }
    return oldest;
}

void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det) {
    nuvec_s *pos;
    i32 i;
    if (g_unk00ab08a0 != 0) {
        g_unk00ab08a0((GameObject_s *)det);
    }
    pos = &det->v0c;
    for (i = 0; i < 3; i++) {
        AddGameDebris((APIDEBRISSYS_s *)world->debris, (&Detonator->param_c8)[i], pos);
    }
    AddPartDebris((partdebrissys_s *)world->part_debris, Detonator->param_ce, pos);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
    GameAudio_PlaySfx(0x71, pos, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    AddExplosion(pos, 0.75f, 0.5f, 0, -1, 0x67);
    det->flags &= 0xfe;
    if (det->node != 0) {
        GameAntinode_UnregisterAntiNode(world->antinode_sys, det->node);
        det->node = 0;
    }
    if (det->character != 0) {
        if (det->character->flags1fc & 0x1000) {
            KillGameObject(det->character, 1, 1);
            det->character = 0;
        }
    }
}

struct DetAntiNode {
    NUVEC pos;  // 0x00
    f32 radius; // 0x0c
    u8 pad10[0x33 - 0x10];
    u8 c33;
    u8 c34;
    u8 c35;
    u8 c36;
};

struct SPLINEPOS_s {            // size 0x20
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

// DETONATOR_s with its character, antinode and spline
struct DetSpline {
    NUVEC pos;           // 0x00
    NUVEC pos2;          // 0x0c
    NUVEC screen;        // 0x18
    GameObject_s *owner; // 0x24
    u8 type;             // 0x28
    u8 flags;            // 0x29
    u16 x_rotation;
    u16 y_rotation;
    u16 z_rotation;
    f32 timer; // 0x30
    f32 f34;
    GameObject_s *character; // 0x38
    DetAntiNode *node;       // 0x3c
    SPLINEPOS_s spline;      // 0x40
};

void Unk005a22f0(nuvec_s *position, SPLINEPOS_s *out, nugspline_s *spline, i32 a, i16 b, i16 c);
extern "C" void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline, f32 distance, i32 looping);
extern "C" void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
extern "C" void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);
extern "C" void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
void GameAntinode_FindGridPosition(void *system, nuvec_s *node, f32 a, f32 b, u8 *c, u8 *d, u8 *e, u8 *f);
void *FUN_006389a0(WORLDINFO_s *world, nuvec_s *position, f32 *distance_out, nuvec_s *nearest_out, i32 type, void **entry_out);
extern i32 g_unklb1x00ad0fd4;
extern "C" i32 NuAtan2D(f32 x, f32 z);

static void FUN_005bcc80(DetSpline *det, nugspline_s *spline) {
    if (det->character != 0) {
        NUVEC dir;
        det->spline.spline = spline;
        Unk005a22f0(&det->character->v80, &det->spline, spline, 0, -1, -1);
        InitSplinePosition(&det->spline, det->spline.spline, det->spline.along, 0);
        det->character->flags1418 |= 0x4000;
        det->flags |= 4;
        NuVecSub(&dir, &det->spline.position, &det->character->v80);
        det->y_rotation = NuAtan2D(dir.x, dir.z);
    }
}

// from lb1 gameapi/unk_005d5570.cpp
void FUN_005bcd10(WORLDINFO_s *world) {
    if (Detonator != 0) {
        NUVEC v;
        f32 dist;
        DetSpline *d = (DetSpline *)Detonator->detonators;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            if (d->flags & 1) {
                if (d->type > Detonator->bomb_count) {
                    continue;
                }
                d->timer = FRAMETIME + d->timer;
                NuCameraTransformScreenClip(&d->screen, &d->pos2, 1, 0);
                if (d->timer >= Detonator->bombs[d->type].f00 + (f64)0.7f) {
                    Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d);
                } else {
                    u16 flags = Detonator->bombs[d->type].u08;
                    if ((flags & 1) && d->character != 0) {
                        if (flags & 2) {
                            v.x = v.y = 0.0f;
                            v.z = Detonator->bombs[d->type].f04;
                            NuVecRotateY(&v, &v, d->y_rotation);
                            d->character->velocity.x = v.x;
                            d->character->velocity.z = v.z;
                            if (Detonator->bombs[d->type].u08 & 8) {
                                if (d->spline.spline == 0) {
                                    nugspline_s *hit = (nugspline_s *)FUN_006389a0(world, &d->pos2, &dist, &v, g_unklb1x00ad0fd4, 0);
                                    if (hit != 0 && dist < 0.2f * 0.2f) {
                                        NuVecSub(&v, &v, &d->character->v80);
                                        if (NuVecMagSqr(&v) > 0.05f * 0.05f && NuVecDot(&d->character->velocity, &v) > 0.0f) {
                                            FUN_005bcc80(d, hit);
                                        }
                                    }
                                }
                                if (d->spline.spline != 0) {
                                    if (d->flags & 4) {
                                        NuVecSub(&v, &d->spline.position, &d->character->v80);
                                        if (NuVecMagSqr(&v) < 0.05f * 0.05f) {
                                            d->flags &= 0xfb;
                                        } else {
                                            SeekVec(&d->character->v80, &d->character->v80, &d->spline.position, 3.0f);
                                            d->character->position = d->character->v80;
                                        }
                                    }
                                    if (!(d->flags & 4)) {
                                        MoveSplinePosition(&d->spline, FRAMETIME);
                                        d->character->position = d->spline.position;
                                        if (d->spline.finished) {
                                            d->spline.spline = 0;
                                            d->character->flags1418 &= ~0x4000;
                                        } else {
                                            NuVecSub(&v, &d->spline.spline->pts[d->spline.segment + 1],
                                                     &d->spline.spline->pts[d->spline.segment]);
                                            d->y_rotation = NuAtan2D(v.x, v.z);
                                        }
                                    }
                                    d->character->position.y -= d->character->collision_height;
                                    d->character->saved_position = d->character->position;
                                    NUVEC *velocity = &d->character->velocity;
                                    velocity->x = velocity->y = velocity->z = 0.0f;
                                    d->character->facing_angle = d->y_rotation;
                                    d->character->u246 = d->character->facing_angle;
                                }
                            }
                            if (d->spline.spline == 0 && d->character->contact_count != 0 && d->character->respawn_timer > 0.0f &&
                                NuVecDot(&d->character->contact_normal, &d->character->velocity) < 0.0f) {
                                FullReflect(&d->character->contact_normal, &d->character->velocity, &d->character->velocity);
                                d->y_rotation = NuAtan2D(d->character->velocity.x, d->character->velocity.z);
                                d->character->u246 = d->y_rotation;
                                d->character->facing_angle = d->y_rotation;
                            }
                            d->character->v13a4 = d->character->velocity;
                            d->pos = d->character->position;
                            d->pos2 = d->character->position;
                            d->pos2.y = d->pos2.y + (f64)0.0775f;
                        }
                        d->character->b9db = -1;
                        d->character->s9d0 = Detonator->bombs[d->type].u20;
                        d->character->animation_index = d->character->s9d0;
                    }
                    if (d->node != 0) {
                        if (d->timer >= Detonator->bombs[d->type].f00 ||
                            (d->owner != 0 && d->owner->b257 == 0 && *(f32 *)((u8 *)d->owner + 0x1230) >= 0.3f)) {
                            d->node->radius = g_unk00934424;
                        } else {
                            d->node->radius = g_unk00934428;
                        }
                        if (Detonator->bombs[d->type].u08 & 2) {
                            d->node->pos = d->pos2;
                            GameAntinode_FindGridPosition(world, &d->node->pos, d->node->radius, d->node->radius, &d->node->c33,
                                                          &d->node->c34, &d->node->c35, &d->node->c36);
                        }
                    }
                }
                if (d->timer > Detonator->bombs[d->type].f00 && d->f34 <= 0.0f) {
                    d->f34 = 2.7f;
                }
            }
            if (d->f34 > 0.0f) {
                d->f34 -= FRAMETIME;
                if (d->f34 < 0.0f) {
                    d->f34 = 0.0f;
                }
            }
        }
    }
}

void Detonators_Draw() {
    if (Detonator != 0) {
        DETONATOR_s *d = Detonator->detonators;
        numtx_s mtx;
        for (i32 i = 0; i < Detonator->count; i++, d++) {
            d->flags &= 0xfd;
            if ((d->flags & 1) && d->type <= Detonator->bomb_count) {
                if ((i16)Detonator->bombs[d->type].u0a >= 0) {
                    NuMtxSetRotationY(&mtx, d->y_rotation);
                    NuMtxRotateZ(&mtx, d->z_rotation);
                    NuMtxRotateX(&mtx, d->x_rotation);
                    NuMtxTranslate(&mtx, &d->pos);
                    NuSpecialDrawAt(&WORLD->lev_objs[(i16)Detonator->bombs[d->type].u0a].special, &mtx);
                    NuMtxTranslate(&mtx, &Detonator->bombs[d->type].v10);
                }
                if (PickupFlickerFrame % 6 < 3 && (d->timer >= Detonator->bombs[d->type].f00 ||
                                                   (d->owner != 0 && d->owner->b257 == 0 && *(f32 *)((u8 *)d->owner + 0x1230) >= 0.3f))) {
                    u16 l = Detonator->bombs[d->type].light;
                    if (l != 0xffff) {
                        if (WORLD->lev_objs[(i16)l].active != 0) {
                            ((DetDrawFlags *)&d->flags)->drawn = NuSpecialDrawAt(&WORLD->lev_objs[(i16)l].special, &mtx);
                            GameAudio_PlaySfx(0x67, &d->pos, 0, 0);
                            if (d->owner != 0) {
                                *(u32 *)((u8 *)d->owner + 0x1288) |= 0x20000;
                            }
                        }
                    }
                } else {
                    u16 l = Detonator->bombs[d->type].u0e;
                    if (l != 0xffff) {
                        if (WORLD->lev_objs[(i16)l].active != 0) {
                            ((DetDrawFlags *)&d->flags)->drawn = NuSpecialDrawAt(&WORLD->lev_objs[(i16)l].special, &mtx);
                        }
                    }
                }
            }
        }
    }
}

struct CHARACTERMODEL_s;
extern i32 g_unk00933ce4;
extern i32 g_unk00933ce8;
extern u16 g_unk00934b78;
extern u16 g_unk00934b7c;
extern "C" i32 NuAtan2D(f32 x, f32 z);
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern "C" void PlaySfx(char *name, nuvec_s *position);
extern "C" i32 RotDiff(u16 current, u16 target);
i32 ObjLandReady(GameObject_s *obj);
extern CHARCONTEXTINFO *CInfo;
extern u32 g_unk00933130;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
struct DynGroup;
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, struct AIPATHINFO_s *path_info_, DynGroup *group,
                                 i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item);
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj);

struct DetObjFlags {
    u32 pad0 : 16;
    u32 held : 1;
};

void Detonator_MoveCode(DETWORLD_s *world, GameObject_s *o) {
    f32 t;
    DETONATOR_s *det;
    f32 *frame;

    if (g_unk00933ce8 == -1) {
        return;
    }
    if (o->b9db != g_unk00933ce8 && o->b9db != g_unk00933ce4) {
        if ((o->flags1fc & 0x80) != 0 && (o->b24d != 0 || o->b131c == 1) &&
            (ObjLandReady(o) != 0 || ((CInfo[o->b9db].flags >> 13) & 1) != 0)) {
            if ((o->p112c->buttons_held & g_unk00933130) != 0) {
                if ((*(f32 *)((u8 *)o + 0x1230)) > 0.0f || !((DetObjFlags *)((u8 *)o + 0x1288))->held) {
                    if (!((DetObjFlags *)((u8 *)o + 0x1288))->held) {
                        det = Detonator_FindOldest();
                        if (det != 0 && det->timer < Detonator->bombs[det->type].f00) {
                            det->f34 = 2.7f;
                        }
                    }
                    ((DetObjFlags *)((u8 *)o + 0x1288))->held = 1;
                    t = (*(f32 *)((u8 *)o + 0x1230)) + FRAMETIME;
                    (*(f32 *)((u8 *)o + 0x1230)) = t;
                    if (t >= 0.3f && t >= 1.0f) {
                        det = Detonator_FindOldest();
                        if (det != 0) {
                            Detonator_Explode(world, det);
                            (*(f32 *)((u8 *)o + 0x1230)) = 0.7f;
                        } else {
                            ((DetObjFlags *)((u8 *)o + 0x1288))->held = 1;
                            (*(f32 *)((u8 *)o + 0x1230)) = 0.0f;
                        }
                    }
                }
            } else {
                if (((DetObjFlags *)((u8 *)o + 0x1288))->held) {
                    det = Detonator_FindOldest();
                    if (det != 0 && det->timer < Detonator->bombs[det->type].f00) {
                        det->f34 = 0.0f;
                    }
                }
                if ((*(f32 *)((u8 *)o + 0x1230)) > 0.0f && (*(f32 *)((u8 *)o + 0x1230)) < 0.3f) {
                    det = Detonator_FindNearest(&o->lower_position, o->radius + 0.0775f, o);
                    if (det != 0) {
                        o->b9d9 = 0;
                        o->b9db = g_unk00933ce8;
                        FastWeaponIn(o, 0);
                        o->s9d0 = g_unk00934b7c;
                        *(DETONATOR_s **)&o->techno = det;
                        i32 ang = NuAtan2D(det->pos.x - o->position.x, det->pos.z - o->position.z);
                        DETONATOR_s *p = *(DETONATOR_s **)&o->techno;
                        o->facing_angle = ang;
                        (*(nuvec_s *)((u8 *)o + 0x958)).x = p->pos.x - NuSinApprox((u16)ang) * (f64)0.1684f;
                        (*(nuvec_s *)((u8 *)o + 0x958)).z = p->pos.z - NuCosApprox((u16)ang) * (f64)0.1684f;
                        o->start_angle = RotDiff(ang, p->y_rotation);
                    } else {
                        if (Detonator_FindFreeSlot(o) != 0 && o->f21c != 2000000.0 && o->lower_position.y - o->f21c < 0.155f) {
                            (*(nuvec_s *)((u8 *)o + 0x958)).x = o->lower_position.x;
                            (*(nuvec_s *)((u8 *)o + 0x958)).y = o->f21c;
                            (*(nuvec_s *)((u8 *)o + 0x958)).z = o->lower_position.z;
                            if (Detonator_FindNearest(&(*(nuvec_s *)((u8 *)o + 0x958)), 0.155f, 0) == 0) {
                                o->b9d9 = 0;
                                o->b9db = g_unk00933ce4;
                                FastWeaponIn(o, 0);
                                o->s9d0 = g_unk00934b78;
                                o->saved_pitch = *(u16 *)((u8 *)o + 0x14fe);
                                o->start_angle = qrand();
                                o->saved_roll = *(u16 *)((u8 *)o + 0x1500);
                            } else {
                                GameAudio_PlaySfx(0x3b, 0, 0, 0);
                            }
                        } else {
                            GameAudio_PlaySfx(0x3b, 0, 0, 0);
                        }
                    }
                    if (o->b9db == g_unk00933ce4 || o->b9db == g_unk00933ce8) {
                        o->velocity.x = o->velocity.z = 0.0f;
                        if (AnimPlaying((ANIMPACKET_s *)((u8 *)o + 8), o->s9d0, 1, 1) != 0) {
                            ResetAnimPacket((ANIMPACKET_s *)((u8 *)o + 8), -1);
                        }
                        if (((i32 *)o->p50->p0c)[o->s9d0] != 0) {
                            o->f98c = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
                        } else {
                            o->f98c = 1.0f;
                        }
                    }
                }
                (*(f32 *)((u8 *)o + 0x1230)) = 0.0f;
                ((DetObjFlags *)((u8 *)o + 0x1288))->held = 0;
            }
            return;
        }
        ((DetObjFlags *)((u8 *)o + 0x1288))->held = 1;
        (*(f32 *)((u8 *)o + 0x1230)) = 0.0f;
        return;
    }

    ((DetObjFlags *)((u8 *)o + 0x1288))->held = 1;
    (*(f32 *)((u8 *)o + 0x1230)) = 0.0f;
    frame = 0;
    if (((i32 *)o->p50->p0c)[o->s9d0] != 0) {
        frame = (f32 *)AnimPlaying((ANIMPACKET_s *)((u8 *)o + 8), o->s9d0, 1, 0);
        if (frame == 0) {
            return;
        }
    }
    t = o->f98c - FRAMETIME;
    o->f98c = t;
    if (t <= 0.0f) {
        o->b9db = -1;
        if (o->b9d9 != 0) {
            return;
        }
    } else {
        if (o->b9d9 != 0) {
            return;
        }
        if (((i32 *)o->p50->p0c)[o->s9d0] != 0) {
            f32 marker = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, o->b9db != g_unk00933ce8 ? 2 : 0);
            if (frame == 0 || !(*frame > 0.0f)) {
                return;
            }
            if (!(*frame >= marker)) {
                return;
            }
        } else {
            if (!(t < 0.5f)) {
                return;
            }
        }
    }
    o->b9d9 = 1;
    if (o->b9db == g_unk00933ce8) {
        if ((*(DETONATOR_s **)&o->techno) != 0) {
            (*(DETONATOR_s **)&o->techno)->flags &= 0xfe;
            if ((*(DETONATOR_s **)&o->techno)->node != 0) {
                GameAntinode_UnregisterAntiNode(world->antinode_sys, (*(DETONATOR_s **)&o->techno)->node);
                (*(DETONATOR_s **)&o->techno)->node = 0;
            }
        }
        return;
    }
    det = Detonator_FindFreeSlot(o);
    if (det != 0) {
        det->type = *((u8 *)o->p54->p24 + 0x1ca);
        if (Detonator == 0 || det->type >= Detonator->bomb_count) {
            return;
        }
        if ((Detonator->bombs[det->type].u08 & 1) != 0 && APICharacterLoaded(Detonator->bombs[det->type].u1e) == 0) {
            return;
        }
        det->pos = (*(nuvec_s *)((u8 *)o + 0x958));
        det->owner = o;
        det->flags |= 1;
        det->x_rotation = o->saved_pitch;
        det->y_rotation = o->start_angle + o->u246;
        det->z_rotation = o->saved_roll;
        if ((Detonator->bombs[det->type].u08 & 1) != 0) {
            nuvec_s v;
            det->pos.y = o->f21c;
            det->y_rotation = o->u246;
            v.x = v.y = 0.0f;
            v.z = 0.25f;
            NuVecRotateY(&v, &v, det->y_rotation);
            NuVecAdd(&det->pos, &det->pos, &v);
            det->character = AddDynamicCreature(Detonator->bombs[det->type].u1e, &det->pos, det->y_rotation,
                                                Detonator->bombs[det->type].name, 0, 0, 1, 0, 0, 0, 0, 0);
            *(DETONATOR_s **)&det->character->techno = det;
            det->character->b9db = 0xff;
            det->character->animation_index = Detonator->bombs[det->type].u20;
            det->character->s9d0 = det->character->animation_index;
            det->character->f98c = AnimDuration(det->character->type15b0, det->character->s9d0, 0.0f, 0.0f, 1);
        }
        det->v0c.x = det->v0c.z = 0.0f;
        det->v0c.y = 0.0775f;
        NuVecRotateZ(&det->v0c, &det->v0c, det->z_rotation);
        NuVecRotateX(&det->v0c, &det->v0c, det->x_rotation);
        NuVecAdd(&det->v0c, &det->v0c, &det->pos);
        det->timer = 0.0f;
        det->node = GameAntinode_RegisterAntiNode(world->antinode_sys, &det->v0c, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f);
        if (det->character != 0) {
            *(i64 *)((u8 *)det->node + 0x28) = ~(i32)det->character->b259;
        }
        det->flags &= 0xfb;
        det->pad40[0] = 0;
        PlaySfx("imp_thermalDet_attach", &det->pos);
    } else {
        GameAudio_PlaySfx(0x3b, 0, 0, 0);
    }
}

struct Unk5d6d10Model {
    u8 pad0[0xc];
    void **anims; // 0x0c
};

struct Unk5d6d10Type {
    u8 pad0[0x24];

    struct {
        u8 pad0[0x236];
        i8 type; // 0x236
    } *p24;
};

struct Unk5d6d10Pad {
    u32 pad0;
    u32 held;    // 0x04
    u32 pressed; // 0x08
};

struct Unk5d6d10Obj {
    u8 gap0[0x8 - 0x0];
    u8 anim[0x50 - 0x8];
    Unk5d6d10Model *model;
    Unk5d6d10Type *p54;
    u8 gap58[0x68 - 0x58];
    f32 vx;
    u8 gap6c[0x70 - 0x6c];
    f32 vz;
    u8 gap74[0x19c - 0x74];
    NUVEC lower;
    u8 gap1a8[0x1dc - 0x1a8];
    f32 radius;
    u8 gap1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 gap200[0x21c - 0x200];
    f32 floor;
    u8 gap220[0x246 - 0x220];
    u16 facing;
    u8 gap248[0x24c - 0x248];
    u8 b24c;
    u8 ground;
    u8 gap24e[0x259 - 0x24e];
    u8 b259;
    u8 gap25a[0x958 - 0x25a];
    NUVEC launch;
    u8 gap964[0x980 - 0x964];
    f32 timer;
    u8 pad984[0x9a8 - 0x984];
    Unk5d6000Det *det;
    u8 pad9ac[0x9b8 - 0x9ac];
    u16 a9b8;
    i16 anim_id;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 ctx;
    u8 pad9c6[0x1114 - 0x9c6];
    Unk5d6d10Pad *pad;
    u8 pad1118[0x11a8 - 0x1118];
    f32 f11a8;
    u8 pad11ac[0x1230 - 0x11ac];
    f32 hold;
    u8 pad1234[0x1288 - 0x1234];
    u32 flags130c;
    u8 pad128c[0x1298 - 0x128c];
    u8 jump;
    u8 pad1299[0x1370 - 0x1299];
    u32 flags140c;
    u8 pad1374[0x1506 - 0x1374];
    u16 pitch;
    u16 roll;
    u8 pad150a[0x150c - 0x150a];
    i16 id;
    u8 pad150e[0x1510 - 0x150e];
};

extern i32 g_unk0096056c;
extern i32 g_unk00960568;
i32 ObjLandReady(GameObject_s *obj);
extern CHARCONTEXTINFO *CInfo;
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range);
extern u32 g_unk00933130;
extern f32 g_unk00ac6f4c;
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960dbc;

struct Unk005d6c10Data {
    u8 pad0[0xc];
    i32 *values;
};

struct Unk005d6c10Obj {
    u8 pad0[0x50];
    Unk005d6c10Data *data;
};

i32 FUN_005d6c10(Unk005d6c10Obj *obj);
extern f32 g_unk00960f94;

struct Unk5d6c40Target {
    f32 x;
    char pad4[4];
    f32 z;
    char pad0c[0x2c - 0xc];
    u16 angle;
};

void Unk_005d6c40(Unk5d6c40Target *t, char *obj);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern u16 g_unk00961a8c;
void GameAntinode_UnregisterAntiNode(void *system, void *node);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
struct DynGroup;
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, struct AIPATHINFO_s *path_info_, DynGroup *group,
                                 i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item);

struct Unk5d5f70P {
    char pad0[0x80];
    NUVEC pos;
    char pad8c[0x1dc - 0x8c];
    f32 f1dc;
};

struct Unk5d6ac0Obj {
    f32 x;
    f32 y;
    f32 z;
    char pad0c[0x2c - 0xc];
    u16 angle;
    char pad2e[6];
    Unk5d5f70P *p;
};

void Unk_005d6ac0(void *world, Unk5d6ac0Obj *obj);
extern i32 g_unk00960e68;
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration);
struct GravityLevel;
extern GravityLevel *g_unk009ca80c;

typedef struct Unk5d75d0Obj_s {
    i16 id; // 0x00
    u8 pad2[0x16 - 2];
    u8 off; // 0x16
} Unk5d75d0Obj;

typedef struct Unk5d75d0Elem_s {
    u8 pad0[0x58 - 0x0];
    f32 pos[3];
    u8 pad64[0xa0 - 0x64];
    u32 flags;
    u32 mask;
    u8 pada8[0x128 - 0xa8];
} Unk5d75d0Elem;

typedef struct Unk5d75d0World_s {
    u8 pad0[0x51b8 - 0x0];
    i32 count;
    u8 pad51bc[0x51c0 - 0x51bc];
    Unk5d75d0Elem *items;
} Unk5d75d0World;

extern i32 g_unk009369cc;
extern i32 g_unk009369d0;

typedef struct Unk5d75d0Char_s {
    u8 pad0[0x54 - 0x0];
    u32 *data;
    u8 pad58[0x80 - 0x58];
    f32 pos[3];
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc;
    u8 pad1fd[0x1140 - 0x1fd];
    i32 f1140;
} Unk5d75d0Char;

extern "C" GameObject_s *Player[8];

static i32 Unk_005bdcb0_Has(Unk5d75d0Char *p) {
    if (p->f1140 != 0 && (p->data[1] & 0x2000) != 0) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005d5590.cpp
i32 FUN_005bdcb0(Unk5d75d0Obj *o) {
    Unk5d75d0World *world = (Unk5d75d0World *)WorldInfo_CurrentlyActive();
    if (o->off != 0 || o->id == -1) {
        return 0;
    }
    Unk5d75d0Elem *items = world->items;
    if (items == 0) {
        return 0;
    }
    u32 mask;
    if (o->id == g_unk009369cc) {
        mask = 2;
    } else if (o->id == g_unk009369d0) {
        mask = 0x202;
    } else {
        return 0;
    }
    i32 i;
    for (i = 0; i < 2; i++) {
        Unk5d75d0Char *p = (Unk5d75d0Char *)Player[i];
        if (p != 0 && (p->flags1fc & 0x80) != 0) {
            i32 has = Unk_005bdcb0_Has(p);
            if (o->id == g_unk009369cc) {
                if (has == 0) {
                    break;
                }
            } else if (o->id == g_unk009369d0) {
                if (has != 0) {
                    break;
                }
            }
        }
    }
    if (i != 2) {
        for (i32 j = 0; j < world->count; j++) {
            Unk5d75d0Elem *e = &items[j];
            if ((e->mask & mask) == mask && (e->flags & 1) == 0 && (e->flags & 0x4000) != 0 && (e->flags & 0x800000) != 0 &&
                (e->flags & 0x8000) != 0) {
                for (i32 k = 0; k < 2; k++) {
                    Unk5d75d0Char *p = (Unk5d75d0Char *)Player[k];
                    if (p != 0 && (p->flags1fc & 0x80) != 0 && NuVecDistSqr((nuvec_s *)p->pos, (nuvec_s *)e->pos, 0) < 4.0f) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
