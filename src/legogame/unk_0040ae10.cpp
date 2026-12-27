// legogame/unk_0040ae10.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

struct VUFNT;
extern VUFNT *InteractiveDisplayQFont3DZ;
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// The rest of this TU is the Mac's Attracto file (saga
// legoapi/gizmos/traps/attracto.cpp, Attractos_Load .. Attractos_RegisterGizmo
// 0x40bf60); callbacks named by their RegisterGizmo slot.

typedef struct ATTRACTO_s {
    numtx_s transform;       // 0x00
    char name[0x10];         // 0x40
    nuvec_s pos;             // 0x50
    u16 angle;               // 0x5c
    u8 capacity;             // 0x5e
    u8 collected_count;      // 0x5f
    i16 platform_id;         // 0x60
    i8 f62;                  // 0x62
    u8 active : 1;           // 0x63
    u8 visible : 1;          // 0x63 bit 1
    u8 filled : 1;           // 0x63 bit 2
    u8 drawn : 1;            // 0x63 bit 3
    nuvec_s active_position; // 0x64
    f32 scale;               // 0x70
    f32 timer;               // 0x74
    u16 ground_angle_z;      // 0x78
    u16 ground_angle_x;      // 0x7a
} ATTRACTO;

typedef struct ATTRACTOPROGRESS_s {
    u8 counts[32];  // 0x00
    u32 visible[1]; // 0x20, bit per attracto
    u32 active[1];  // 0x24
    u32 filled[1];  // 0x28
} ATTRACTOPROGRESS;

typedef struct GIZMOSYS_s GIZMOSYS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" u8 EdFileReadUnsignedChar(void);

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 Attractos_Load(void *context, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    if (world->attracto_count == 0) {
        i32 version = EdFileReadInt();
        world->attracto_count = EdFileReadInt();
        ATTRACTO *attracto = world->attractos;
        for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
            EdFileRead(attracto->name, 0x10);
            EdFileReadNuVec(&attracto->pos);
            attracto->angle = EdFileReadShort();
            attracto->capacity = EdFileReadUnsignedChar();
            if (attracto->capacity < 1) {
                attracto->capacity = 1;
            } else if (attracto->capacity >= 255) {
                attracto->capacity = 255;
            }
            if (version == 2) {
                char legacy_name[0x10];
                i32 length = EdFileReadChar();
                EdFileRead(legacy_name, length);
            }
        }
        return 1;
    }
    return 0;
}

extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);

void *Attractos_ReserveBufferSpace(void *context) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    world->attractos = NULL;
    world->attracto_count = 0;
    if (world->current_level->max_attractos > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->attractos = (ATTRACTO *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_attractos * sizeof(ATTRACTO);
    }
    return world->attractos;
}

void Attracto_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
        attracto->active = active != 0;
    }
}
struct nuhspecial_s;

i32 NuSpecialGetInstanceix(nuhspecial_s *special);

extern "C" i32 FindPlatInst(i32 instance);

extern "C" i32 DeletePlatinst(i32 index);

void Attracto_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
    attracto->visible = visible != 0;
    if (attracto->visible && attracto->platform_id == -1) {
        FindPlatInst(NuSpecialGetInstanceix(&WORLD->lev_objs[55].special));
        numtx_s matrix;
        NuMtxSetIdentity(&matrix);
        NuMtxSetRotationY(&matrix, 0);
        NuMtxRotateY(&matrix, attracto->angle);
        NuMtxTranslate(&matrix, &attracto->pos);
        attracto->transform = matrix;
        attracto->platform_id = NewPlatPickupInst(&attracto->transform, 4);
    } else if (!attracto->visible && attracto->platform_id != -1) {
        DeletePlatinst(attracto->platform_id);
        attracto->platform_id = -1;
    }
}

extern "C" void NewTerrPlatformsOff(void);
struct GameObject_s;

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern f32 g_unklb1x009ca98c;
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern SHARDSYS *ShardSys;

static void ResetAttractoUnklb1x0040acb0(ATTRACTO *attracto) {
    attracto->active_position.y = 0.0f;
    attracto->active_position.x = 0.0f;
    attracto->active_position.z = 0.5549f;
    NuVecRotateY(&attracto->active_position, &attracto->active_position, attracto->angle);
    NuVecAdd(&attracto->active_position, &attracto->active_position, &attracto->pos);
    NewTerrPlatformsOff();
    f32 ground = GameShadow(NULL, &attracto->active_position, g_unklb1x009ca98c, -1);
    attracto->active_position.y = ground;
    if (ground != 2000000.0) {
        attracto->active_position.y = ground + 0.005f;
        FindAnglesZX(&ShadNorm, &attracto->ground_angle_z, &attracto->ground_angle_x);
    }
    attracto->active = 1;
    attracto->visible = 1;
    attracto->filled = 0;
    attracto->drawn = 0;
    attracto->f62 = qrand() / (0xffff / ShardSys->count + 1);
    NuMtxSetRotationY(&attracto->transform, attracto->angle);
    NuMtxTranslate(&attracto->transform, &attracto->pos);
}

void Attractos_Reset(void *context, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
    if (world == NULL) {
        return;
    }
    ATTRACTO *attracto = world->attractos;
    if (attracto == NULL) {
        return;
    }
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
        ResetAttractoUnklb1x0040acb0(attracto);
        if (progress != NULL && i < 32) {
            attracto->collected_count = progress->counts[i];
            i32 word = i / 32;
            u32 mask = 1 << (i & 31);
            attracto->visible = (progress->visible[word] & mask) != 0;
            attracto->active = (progress->active[word] & mask) != 0;
            attracto->filled = (progress->filled[word] & mask) != 0;
        }
    }
}

extern f32 FRAMETIME;
extern i32 g_unk009c4170;

f32 SeekLinearF(f32 current, f32 target, f32 step);

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

void NuVecMtxTranslate(nuvec_s *out, nuvec_s *v, numtx_s *m);

void Attractos_Update(void *context, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    if (world == NULL) {
        return;
    }
    ATTRACTO *attracto = world->attractos;
    if (attracto == NULL) {
        return;
    }
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
        if (attracto->filled) {
            if (attracto->collected_count != 0) {
                if (attracto->timer < 0.1f) {
                    attracto->timer += FRAMETIME * 3.0f;
                } else {
                    f32 t = attracto->collected_count * 2.25f + GameTimer.time_elapsed;
                    nuvec_s pos;
                    pos.x = NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                            (1.0f - NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
                    pos.y = NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f + 0.38f;
                    pos.z = NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                            (1.0f - NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
                    NuVecMtxTranslate(&pos, &pos, &attracto->transform);
                    AddGameDebris((APIDEBRISSYS_s *)world->p138, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], &pos);
                    attracto->collected_count--;
                    attracto->timer = 0.0f;
                }
            }
        } else if (attracto->timer > 0.0f) {
            attracto->timer -= FRAMETIME;
        }
        f32 target;
        if (g_unk009c4170 != 0) {
            target = 1.0f;
        } else if (attracto->active && attracto->visible && !attracto->filled) {
            target = 1.0f;
        } else {
            target = 0.0f;
        }
        if (attracto->scale != target) {
            attracto->scale = SeekLinearF(attracto->scale, target, FRAMETIME * 4.0f);
        }
    }
}

extern f32 g_unklb1x00a96078;

i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *mtx);

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *pos, u16 angle_z, u16 angle_x, f32 scale, f32 alpha, i32 a, i32 b);

void Unk0069bb30(VUFNT *font, char *text, f32 a, f32 b, f32 c, f32 d, f32 e, i32 f, u32 colour, numtx_s *mtx, i32 g);

void Attractos_Draw(void *context, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    LEVEL_OBJECT_RUNTIME_s *lev = world->lev_objs;
    if (lev[55].active == 0) {
        return;
    }
    ATTRACTO *attracto = world->attractos;
    if (attracto == NULL) {
        return;
    }
    f32 spin = NuFmod(GameTimer.time_elapsed, 5.0f);
    f32 phase = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
        attracto->drawn = 0;
        if (!attracto->visible) {
            continue;
        }
        numtx_s m = attracto->transform;
        attracto->drawn = NuSpecialDrawAt(&world->lev_objs[55].special, &m);
        if (!attracto->filled && attracto->active && attracto->scale > 0.0f) {
            FloorTarget_Draw(world, &attracto->active_position, attracto->ground_angle_z, attracto->ground_angle_x, attracto->scale, 1.0f,
                             -1, -1);
        }
        if (attracto->visible && attracto->active && !attracto->filled) {
            char text[16];
            i32 remaining = attracto->capacity - attracto->collected_count;
            if (remaining >= 10) {
                NuSPrintf(text, "%i", remaining);
            } else {
                NuSPrintf(text, "0%i", remaining);
            }
            numtx_s text_mtx = attracto->transform;
            NuMtxPreRotateY(&text_mtx, 0x8000);
            Unk0069bb30(InteractiveDisplayQFont3DZ, text, 0.0002f, 0.52f, -0.35f, 0.75f, 0.75f, 0,
                        ((u8)((g_unklb1x00a96078 * 0.2f + 0.6f) * 128.0f) << 24) | 0xffffff, &text_mtx, 0);
        }
        f32 t = GameTimer.time_elapsed;
        i32 shard = attracto->f62;
        for (i32 k = 0; k < attracto->collected_count; k++) {
            for (i32 j = 0; j < ShardSys->count; j++) {
                if (world->lev_objs[ShardSys->list[shard]].active != 0) {
                    break;
                }
                shard++;
                if (shard == ShardSys->count) {
                    shard = 0;
                }
            }
            if (world->lev_objs[ShardSys->list[shard]].active != 0) {
                nuvec_s pos;
                pos.x = NuSinApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                        (1.0f - NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
                pos.y = NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.25f + 0.38f;
                pos.z = NuCosApprox((u16)(NuFmod(t, 2.0f) * 0.5f * 65536.0f)) * 0.14f *
                        (1.0f - NuSinApprox((u16)(NuFmod(t, 5.0f) / 5.0f * 65536.0f)) * 0.75f);
                nuvec_s scale;
                scale.x = scale.y = scale.z = 0.7f;
                if (k == attracto->collected_count - 1 && attracto->timer > 0.0f) {
                    NuVecScale(&scale, &scale, 1.0f - (NuCosApprox((i32)(attracto->timer / 0.1f * 16384.0f + 32768.0f)) + 1.0f));
                }
                m = attracto->transform;
                NuMtxTranslate(&m, &pos);
                NuMtxPreScale(&m, &scale);
                NuMtxPreRotateZ(&m, (u16)(NuFmod(t, 3.0f) / 3.0f * 65536.0f));
                NuMtxPreRotateX(&m, (u16)(NuFmod(t, 4.0f) * 0.25f * 65536.0f));
                NuSpecialDrawAt(&world->lev_objs[ShardSys->list[shard]].special, &m);
            }
            t += 2.25f;
            shard++;
            if (shard == ShardSys->count) {
                shard = 0;
            }
        }
    }
}

i32 Attractos_GetMaxGizmos(void *context);

void Attractos_AddGizmos(GIZMOSYS *gizmo_sys, i32 type, void *context, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    for (i32 i = 0; i < world->attracto_count; i++) {
        if (NuStrLen(world->attractos[i].name) != 0) {
            AddGizmo(gizmo_sys, type, NULL, &world->attractos[i]);
        }
    }
}

char *Attracto_GetGizmoName(GIZMO *gizmo);

i32 Attracto_GetOutput(GIZMO *gizmo, i32 a, i32 b);

char *Attracto_GetOutputName(GIZMO *gizmo, i32 output);

i32 Attracto_GetNumOutputs(GIZMO *gizmo);

void *Attractos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

void Attractos_ClearProgress(void *world, void *data);

void Attractos_StoreProgress(void *context, void *unused, void *data) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    ATTRACTOPROGRESS *progress = (ATTRACTOPROGRESS *)data;
    if (progress == NULL) {
        return;
    }
    memset(progress->counts, 0, sizeof(progress->counts));
    memset(progress->visible, 0xff, 8);
    progress->filled[0] = 0;
    if (world != NULL && world->attractos != NULL) {
        ATTRACTO *attracto = world->attractos;
        for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
            if (i >= 32) {
                break;
            }
            progress->counts[i] = attracto->collected_count;
            i32 word = i / 32;
            u32 mask = 1 << (i & 31);
            if (!attracto->visible) {
                progress->visible[word] &= ~mask;
            }
            if (!attracto->active) {
                progress->active[word] &= ~mask;
            }
            if (attracto->filled) {
                progress->filled[word] |= mask;
            }
        }
    }
}

nuvec_s *Attracto_GetPos(GIZMO *gizmo);

ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id) {
    static char *name = "Attracto";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(ATTRACTOPROGRESS);
    addtype.fns.get_max_gizmos_fn = Attractos_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Attractos_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Attractos_Update;
    addtype.fns.draw_fn = Attractos_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Attracto_GetGizmoName;
    addtype.fns.get_output_fn = Attracto_GetOutput;
    addtype.fns.get_output_name_fn = Attracto_GetOutputName;
    addtype.fns.get_num_outputs_fn = Attracto_GetNumOutputs;
    addtype.fns.activate_fn = Attracto_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = Attracto_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Attracto_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Attractos_AllocateProgressData;
    addtype.fns.clear_progress_fn = Attractos_ClearProgress;
    addtype.fns.store_progress_fn = Attractos_StoreProgress;
    addtype.fns.reset_fn = Attractos_Reset;
    addtype.fns.reserve_buffer_space_fn = Attractos_ReserveBufferSpace;
    addtype.fns.load_fn = Attractos_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}
struct WORLDINFO_s;
