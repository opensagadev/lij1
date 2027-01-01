// legogame/attracto.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/actions/character/suit.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/shards.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <stdio.h>
#include "legoapi/items/collect/batarang.h"
#include "nu2api/nucore/nuvuvec.h"

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct attracto_progress_recovered_s { // size 0x2c
    u8 counts[32];                             // 0x00
    u32 visible[1];                            // 0x20
    u32 active[1];                             // 0x24
    u32 filled[1];                             // 0x28
} ATTRACTO_PROGRESS;

f32 Unk_InlineUser_0040a300(f32 f) {
    return NuFabs(f);
}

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

f32 Unk_InlineUser_0040a320(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0040a3e0(i32 angle) {
    return NuCosApprox(angle);
}

extern "C" i32 Attractos_Load(WORLDINFO *world, void *unused) {
    ATTRACTO *attracto;
    i32 version;
    i32 index;
    char legacy_name[16];
    if (world->attracto_count == 0) {
        version = EdFileReadInt();
        world->attracto_count = EdFileReadInt();
        attracto = world->attractos;
        for (index = 0; index < world->attracto_count; ++index, ++attracto) {
            EdFileRead(attracto->name, 16);
            EdFileReadNuVec(&attracto->position);
            attracto->angle = EdFileReadShort();
            attracto->capacity = EdFileReadUnsignedChar();
            if (attracto->capacity < 1) {
                attracto->capacity = 1;
            } else if (attracto->capacity >= 255) {
                attracto->capacity = 255;
            }
            if (version == 2) {
                i32 length = EdFileReadChar();
                EdFileRead(legacy_name, length);
            }
        }
        return 1;
    }
    return 0;
}

// from lb1 batman/unk_004efef0.cpp
void Attractos_InitTerrain(WORLDINFO_s *world) {
    for (i32 i = 0; i < world->attracto_count; i++) {
        world->attractos[i].platform_id = NewPlatPickupInst(&world->attractos[i].transform, 4);
    }
}

// from lb1 legogame/unk_0040a860.cpp
void *Attractos_ReserveBufferSpace(void *context) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    world->attractos = NULL;
    world->attracto_count = 0;
    if (world->current_level->max_attractos > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 0x3) & ~0x3;
        world->attractos = (ATTRACTO *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += world->current_level->max_attractos * sizeof(ATTRACTO);
    }
    return world->attractos;
}

extern "C" void Attracto_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
        attracto->active = active != 0;
    }
}

// from lb1 legogame/unk_0040a860.cpp
void Attracto_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    ATTRACTO *attracto = (ATTRACTO *)gizmo->object;
    attracto->visible = visible != 0;
    if (attracto->visible && attracto->platform_id == -1) {
        FindPlatInst(NuSpecialGetInstanceix(&WORLD->level_objects[75].special));
        numtx_s matrix;
        NuMtxSetIdentity(&matrix);
        NuMtxSetRotationY(&matrix, 0);
        NuMtxRotateY(&matrix, attracto->angle);
        NuMtxTranslate(&matrix, &attracto->position);
        attracto->transform = matrix;
        attracto->platform_id = NewPlatPickupInst(&attracto->transform, 4);
    } else if (!attracto->visible && attracto->platform_id != -1) {
        DeletePlatinst(attracto->platform_id);
        attracto->platform_id = -1;
    }
}

static void AttractoInitRecord(ATTRACTO *attracto) {
    f32 height;
    attracto->active_position.y = 0.0f;
    attracto->active_position.x = 0.0f;
    attracto->active_position.z = 0.5f;
    NuVecRotateY(&attracto->active_position, &attracto->active_position, attracto->angle);
    NuVecAdd(&attracto->active_position, &attracto->active_position, &attracto->position);
    NewTerrPlatformsOff();
    height = GameShadow(NULL, &attracto->active_position, 5.0f, -1);
    attracto->active_position.y = height;
    if (height != 2000000.0f) {
        attracto->active_position.y = (f64)height + (f64)0.005f;
        FindAnglesZX(&ShadNorm, &attracto->ground_angle_z, &attracto->ground_angle_x);
    }
    attracto->active = 1;
    attracto->visible = 1;
    attracto->filled = 0;
    attracto->drawn = 0;
    NuMtxSetRotationY(&attracto->transform, attracto->angle);
    NuMtxTranslate(&attracto->transform, &attracto->position);
}

extern "C" void Attractos_Reset(WORLDINFO *world, void *unused, ATTRACTO_PROGRESS *progress) {
    ATTRACTO *attracto;
    i32 index;
    if (world == NULL || (attracto = world->attractos) == NULL) {
        return;
    }
    for (index = 0; index < world->attracto_count; ++index, ++attracto) {
        AttractoInitRecord(attracto);
        if (progress != NULL && index < 32) {
            attracto->collected_count = progress->counts[index];
            attracto->visible = (progress->visible[index / 32] & (1 << (index & 31))) != 0;
            attracto->active = (progress->active[index / 32] & (1 << (index & 31))) != 0;
            attracto->filled = (progress->filled[index / 32] & (1 << (index & 31))) != 0;
        }
    }
}

extern "C" void Attractos_Update(WORLDINFO *world, void *unused, f32 delta_time) {
    ATTRACTO *attracto;
    i32 index;
    i32 alpha;
    char text[32];
    if (world == NULL || world->attractos == NULL) {
        return;
    }
    alpha = (i32)(((f64)game_pulse * (f64)0.2f + (f64)0.6f) * 128.0);
    attracto = world->attractos;
    for (index = 0; index < world->attracto_count; ++index, ++attracto) {
        NUVEC position;
        GAME_MESSAGE *message;
        if (!attracto->visible || !attracto->active || attracto->filled) {
            continue;
        }
        sprintf(text, "%i/%i", attracto->collected_count, attracto->capacity);
        position.x = attracto->position.x;
        position.y = (f64)attracto->position.y + (f64)0.7f;
        position.z = attracto->position.z;
        message = AddGameMessage(text, &position, 2.3f, NULL, 0.0f, 255, 255, 255,
                                 GAMEMSG_WORLD_POSITION | GAMEMSG_FOLLOW | GAMEMSG_WORLD_SCALE | GAMEMSG_ONE_FRAME | GAMEMSG_KEEP, 0.0f);
        if (message != NULL) {
            message->alpha = (u8)alpha;
        }
    }
}

ATTRACTO *Attracto_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance) {
    ATTRACTO *attracto = world->attractos;
    ATTRACTO *nearest = NULL;
    f32 best = 1.0e9f;
    i32 index;
    for (index = 0; index < world->attracto_count; ++index, ++attracto) {
        f32 candidate;
        if (object != NULL) {
            if (!attracto->visible || !attracto->active || attracto->filled) {
                continue;
            }
            candidate = NuVecDistSqr(position, &attracto->active_position, NULL);
        } else {
            candidate = NuVecDistSqr(position, &attracto->position, NULL);
        }
        if (candidate < best) {
            best = candidate;
            nearest = attracto;
        }
    }
    if (distance != NULL) {
        *distance = best;
    }
    return nearest;
}

// from lb1 batman/unk_0040a860.cpp
void Attractos_Draw(WORLDINFO *world, void *unused, f32 delta_time) {
    GAMEOBJECT *nearest_player = NULL;
    f32 distance;
    if (!world->level_objects[75].active) {
        return;
    }
    ATTRACTO *attracto = world->attractos;
    if (attracto == NULL) {
        return;
    }
    u16 spin = (u16)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
    f32 pulse = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * (f64)0.2f + (f64)0.8f;
    for (i32 i = 0; i < world->attracto_count; i++, attracto++) {
        attracto->drawn = 0;
        if (!attracto->visible) {
            continue;
        }
        NUMTX matrix = attracto->transform;
        attracto->drawn = NuSpecialDrawAt(&world->level_objects[75].special, &matrix);
        if (attracto->filled || !attracto->active || !world->level_objects[95].active) {
            continue;
        }
        NuMtxSetRotationY(&matrix, spin);
        if (attracto->ground_angle_x != 0) {
            NuMtxRotateZ(&matrix, attracto->ground_angle_x);
        }
        if (attracto->ground_angle_z != 0) {
            NuMtxRotateX(&matrix, attracto->ground_angle_z);
        }
        NuMtxTranslate(&matrix, &attracto->active_position);
        if (FindNearestPlayerToVec(&attracto->position, &nearest_player, &distance, 0, 0)) {
            f32 alpha = pulse - NuCosApprox((i32)(MIN(distance / 6.0, 1.0) * 16384.0 + 49152.0));
            NuSpecialDrawAtAlpha(&world->level_objects[95].special, &matrix, alpha);
        }
    }
}

i32 Attractos_GetMaxGizmos(void *context) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    return world != NULL ? world->current_level->max_attractos : 0;
}

struct AttractoEntry_0040ae30 {
    char name[0x10]; // 0x00
    u8 pad10[0x74 - 0x10];
};

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);

// from lb1 gameapi/techno_unk.cpp
void Attractos_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->attracto_count; i++) {
        if (NuStrLen(world->attractos[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->attractos[i]);
        }
    }
}

// LIJ1 keeps the name and the position in front of the matrix.
typedef struct ATTRACTO_40aeb0 {
    char name[16]; // 0x00
    nuvec_s pos;   // 0x10
    u8 pad1c[0x62 - 0x1c];
    u8 active : 1;  // 0x62
    u8 visible : 1; // 0x62 bit 1
    u8 filled : 1;  // 0x62 bit 2
} ATTRACTO_40aeb0;

char *Attracto_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((ATTRACTO_40aeb0 *)gizmo->object)->name : NULL;
}

extern "C" i32 Attracto_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return gizmo->attracto->filled;
}

extern "C" char *Attracto_OutputName = "Filled";

char *Attracto_GetOutputName(GIZMO *gizmo, i32 output) {
    return Attracto_OutputName;
}

i32 Attracto_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

extern "C" void *Attractos_AllocateProgressData(VARIPTR *start, VARIPTR *end) {
    return GizmoBufferAlloc(start, end, sizeof(ATTRACTO_PROGRESS));
}

extern "C" void Attractos_ClearProgress(void *world, ATTRACTO_PROGRESS *progress) {
    if (progress != NULL) {
        memset(progress->counts, 0, sizeof(progress->counts));
        memset(progress->visible, 0xff, sizeof(progress->visible));
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->filled, 0, sizeof(progress->filled));
    }
}

extern "C" void Attractos_StoreProgress(WORLDINFO *world, void *unused, ATTRACTO_PROGRESS *progress) {
    ATTRACTO *attracto;
    i32 index;
    if (progress == NULL) {
        return;
    }
    Attractos_ClearProgress(NULL, progress);
    if (world != NULL && world->attractos != NULL) {
        attracto = world->attractos;
        for (index = 0; index < world->attracto_count && index < 32; ++index, ++attracto) {
            i32 word;
            u32 mask;
            progress->counts[index] = attracto->collected_count;
            word = index / 32;
            mask = 1 << (index & 31);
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

extern "C" NUVEC *Attracto_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &gizmo->attracto->position;
}

void Attracto_GetPos_Top(ATTRACTO *attracto, NUVEC *position) {
    if (attracto != NULL && position != NULL) {
        *position = attracto->position;
        position->y = position->y + 1.0;
    }
}
