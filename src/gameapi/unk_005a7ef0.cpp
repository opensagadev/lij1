// gameapi/unk_005a7ef0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"

// The rest of this TU is the Mac's GizObstacle file (GizObstacles_Load 0x5b6d60
// .. GizObstacles_RegisterGizmo 0x5b9cd0); callbacks named by their
// RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/area_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 obstacle_gizmotype_id = -1;
}
f32 g_unk009336a8 = 0.01f;
char *g_unk009336ac[6] = {"Play Once", "Open/Close", "Looping", "Play Once Then Reset", "Open/Close(Instant Reverse)"};
char *g_unk009336c4[9] = {"AutoStart",   "Proximity", "ProximityGround",      "No Trigger",
                          "Techno Only", "In Box",    "In Box and on ground", "Push Only"};

void GizObstacleUpdate_AutoStart(struct gizobstacle_s *);
void GizObstacleUpdate_Proximity(struct GIZOBSTACLE_s *);
void GizObstacleUpdate_NoTrigger(struct GIZOBSTACLE_s *);
void Unk_005a9350(void);
void Unk_005a9360(void);

void (*GizObstacleUpdateFns[8])(GIZOBSTACLE *obstacle) = {(void (*)(GIZOBSTACLE *))GizObstacleUpdate_AutoStart,
                                                          GizObstacleUpdate_Proximity,
                                                          GizObstacleUpdate_Proximity,
                                                          GizObstacleUpdate_NoTrigger,
                                                          (void (*)(GIZOBSTACLE *))Unk_005a9350,
                                                          GizObstacleUpdate_Proximity,
                                                          GizObstacleUpdate_Proximity,
                                                          (void (*)(GIZOBSTACLE *))Unk_005a9360};

i32 GameAnimSet_Stop(GAMEANIMSET_s *parts);

extern "C" i16 EdFileReadShort(void);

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

f32 Unk_InlineUser_005a7e20(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_005a7ec0(i32 angle) {
    return NuCosApprox(angle);
}

void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u16 fallback;
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        fallback = 0;
        data = &fallback;
    }
    if (version > 7) {
        data[0] = EdFileReadShort();
    } else if (object->flags20 & 2) {
        data[0] |= 1;
    }
}

typedef struct GIZOBSTACLESYS_s {
    GIZOBSTACLE *obstacles; // 0x00
    GIZMO **p4;             // 0x04, active gizmos
    u16 count;              // 0x08
    u16 max;                // 0x0a
    u16 active_count;       // 0x0c
    u8 pade[0x10 - 0xe];
    void *pool; // 0x10
} GIZOBSTACLESYS;

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world, void (*read_data)(GAMEANIMOBJ *, u8), u8 version, char *prefix, char *suffix);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
extern void (*g_unk00ab06e0)();
extern void *g_unk00ab06e8;

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizObstacles_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    char blowup_name[32];
    char sfx_name[64];
    u8 version = EdFileReadChar();
    sys->count = EdFileReadShort();
    if (sys->count != 0) {
        GIZOBSTACLE *obs = sys->obstacles;
        for (i32 i = 0; i < sys->count; i++, obs++) {
            EdFileRead(obs->name, 0x10);
            EdFileReadNuVec(&obs->position);
            if (version > 1) {
                EdFileReadNuVec(&obs->position2);
            } else {
                obs->position2 = obs->position;
            }
            obs->f50 = EdFileReadFloat();
            obs->trigger_radius = EdFileReadFloat();
            if (version > 2) {
                EdFileReadNuVec(&obs->v84);
                obs->sb4 = EdFileReadShort();
            } else {
                obs->v84.x = 0.25f;
                obs->v84.y = 0.25f;
                obs->v84.z = 0.25f;
            }
            obs->flags90 = EdFileReadInt();
            if (version >= 12) {
                obs->i94 = EdFileReadInt();
            }
            if (version == 6) {
                EdFileReadShort();
                EdFileReadChar();
            }
            obs->bc4 = EdFileReadChar();
            obs->mode = EdFileReadChar();
            if (version >= 15) {
                obs->f74 = EdFileReadFloat();
                obs->f70 = EdFileReadFloat();
            }
            if (version >= 17) {
                obs->f78 = EdFileReadFloat();
            }
            if (version >= 18) {
                obs->f7c = EdFileReadFloat();
            } else {
                obs->f7c = 1.0f;
            }
            if (version >= 7) {
                obs->bc6 = EdFileReadChar();
            } else {
                obs->bc6 = 0xff;
            }
            GizmoFileReadGameAnimSet(obs->parts, (char *)world, Gizobstacle_ReadAnimSetData, version, "GizObstacle", obs->name);
            if (version >= 4) {
                obs->f60 = EdFileReadFloat();
            } else {
                obs->f60 = 1.0f;
            }
            if (version >= 5) {
                obs->f64 = EdFileReadFloat();
            } else {
                obs->f64 = obs->f60;
            }
            if (version >= 8) {
                obs->f68 = EdFileReadFloat();
            }
            obs->sb8 = -1;
            if (version >= 9) {
                if (version >= 10) {
                    i32 len = EdFileReadChar();
                    if (len != 0) {
                        EdFileRead(blowup_name, len);
                        obs->sb8 = GizmoBlowupGetNameTableId(blowup_name);
                        if (obs->sb8 != -1) {
                            obs->flags |= 0x1000;
                        }
                    }
                } else {
                    obs->sb8 = EdFileReadShort();
                }
                obs->sba = EdFileReadShort();
                (*(i16 *)((u8 *)(obs) + 0xb0)) = EdFileReadShort();
                (*(i16 *)((u8 *)(obs) + 0xb2)) = EdFileReadShort();
                EdFileReadNuVec((nuvec_s *)&obs->ia0);
            }
            if (version >= 11) {
                (*(f32 *)((u8 *)(obs) + 0xac)) = EdFileReadFloat();
            } else if (world->area != NULL && (world->area->flags & 1)) {
                (*(f32 *)((u8 *)(obs) + 0xac)) = 12.0f;
            } else {
                (*(f32 *)((u8 *)(obs) + 0xac)) = 1.75f;
            }
            obs->sfx[0] = -1;
            obs->sfx[1] = -1;
            if (version >= 13) {
                if (GizmoFileReadName(sfx_name)) {
                    obs->sfx[0] = GetSfxId(sfx_name);
                }
            } else if ((*(void (*(*))(void *world, GIZOBSTACLE *obstacle)) & g_unk00ab06e0) != NULL) {
                (*(void (*(*))(void *world, GIZOBSTACLE *obstacle)) & g_unk00ab06e0)(world, obs);
            }
            if (version >= 14) {
                if (GizmoFileReadName(sfx_name)) {
                    obs->sfx[1] = GetSfxId(sfx_name);
                }
            }
            if (version >= 16) {
                GizmoFileReadName(obs->name40);
                if (obs->name40 != NULL) {
                    obs->flags |= 0x200000;
                }
            }
            if (version >= 19) {
                (*(u32 *)((u8 *)(obs) + 0x98)) = EdFileReadInt();
                obs->i9c = EdFileReadInt();
            } else {
                (*(u32 *)((u8 *)(obs) + 0x98)) = obs->i9c = 1;
            }
        }
    }
    return 1;
}

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world, void (*read_data)(GAMEANIMOBJ *, u8), u8 version, char *prefix, char *suffix);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);
extern void (*g_unk00ab06e0)();
extern void *g_unk00ab06e8;

extern "C" i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_PostLoad(void *world, void *sys_ptr) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        if (obstacle->flags & 0x1000) {
            obstacle->sb8 = GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, obstacle->sb8);
            obstacle->flags &= ~0x1000;
        }
    }
}

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        if (obstacle->sfx[0] != -1) {
            AddLevelSfxFromId(obstacle->sfx[0], sfx_ids, sfx_count, max_sfx);
        }
        if (obstacle->sfx[1] != -1) {
            AddLevelSfxFromId(obstacle->sfx[1], sfx_ids, sfx_count, max_sfx);
        }
    }
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

// from lb1 gameapi/unk_005b6c50.cpp
void *GizObstacles_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZOBSTACLESYS));
    sys->max = world->current_level->max_obstacles;
    sys->obstacles = (GIZOBSTACLE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZOBSTACLE));
    sys->p4 = (GIZMO **)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZMO *));
    sys->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, (u16)world->current_level->max_obstacle_objects);
    for (i32 i = 0; i < sys->max; i++) {
        sys->obstacles[i].parts =
            GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool, world->game_anim_sys);
    }
    world->giz_obstacle_sys = sys;
    return sys;
}

void GameAnimSet_SetVisibility(GAMEANIMSET_s *parts, i32 visible);

// from lb1 gameapi/unk_005b6c50.cpp
static void GizObstacle_SetVisibilityUnk005a8470(GIZOBSTACLE *obstacle, i32 visible) {
    if (obstacle != NULL) {
        GameAnimSet_SetVisibility(obstacle->parts, visible);
        obstacle->visible = visible != 0;
    }
}

// from lb1 gameapi/unk_005b6c30.cpp
void GizmoObstacle_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizObstacle_SetVisibilityUnk005a8470((GIZOBSTACLE *)gizmo->object, visible);
    }
}

void Unk_InlineUser_005a8470(GIZOBSTACLE *obstacle, i32 visible) {
    GizObstacle_SetVisibilityUnk005a8470(obstacle, visible);
}

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

extern "C" i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

nuvec_s *GizmoObstacle_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZOBSTACLE *)gizmo->object)->position;
    }
    return NULL;
}

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);

// from lb1 gameapi/unk_005a7ef0.cpp
static void GizObstacle_Unk005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    obstacle->v28 = obstacle->position;
    obstacle->f6c = 1.0f;
    GameAnimSet_GetCentreAndRadius(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, mode, 1, 1);
}

extern i32 GizObstacle_TriggerCount;

typedef struct GIZOBSTACLEPROGRESS_s_5a8660 {
    u32 active[4];
    u32 visible[4];
    u32 a20[4];
    u32 a30[4];
    u32 a40[4];
    u32 a50[4];
    u32 a60[4];
    u32 a70[4];
    u32 a80[4];
    u32 a90[4];
} GIZOBSTACLEPROGRESS_s_5a8660;

struct OBSTACLEANIM_s {
    u8 pad0[0x4c];
    f32 frame; // 0x4c
};

typedef struct OBSTACLEANIMOBJ_s {
    struct OBSTACLEANIMOBJ_s *next; // 0x00
    nuhspecial_s special;           // 0x04
    struct OBSTACLEANIM_s *anim;    // 0x10
    u8 pad14[0x24 - 0x14];
    i16 *object_data; // 0x24
} OBSTACLEANIMOBJ;

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *position);
i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position, i32 a, i32 b, i32 c);
void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

// from lb1 gameapi/unk_005b6c50.cpp
static void GizObstacle_ResetUnk005a8540(GIZOBSTACLE *obstacle, WORLDINFO_s *world) {
    obstacle->control = 1.0f;
    obstacle->flags = (obstacle->flags & 0xffe01ff3) | 3;
    if (obstacle->parts == NULL) {
        return;
    }
    for (OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->objects; obj != NULL; obj = obj->next) {
        i16 *data = obj->object_data;
        data[1] = -1;
        if (world->terrain != NULL && !(data[0] & 1) && NuSpecialExistsFn(&obj->special)) {
            data[1] = FindPlatInst(NuSpecialGetInstanceix(&obj->special));
            if (data[1] != -1) {
                obstacle->flags |= 0x8000;
            }
        }
        if (data[0] & 2) {
            obstacle->flags |= 0x10000;
        }
    }
    obstacle->sb6 = world->scn140 != NULL ? NuPortalWhichRoom((nugscn_s *)world->scn140, &obstacle->position) : -1;
    if (obstacle->flags90 & 2) {
        GameAnimSet_GetAveragePos(obstacle->parts, &obstacle->position2, 0, 1, 1);
    }
    GameAnimSet_EvaluateState(obstacle->parts);
    obstacle->v28 = obstacle->position;
    obstacle->f6c = 1.0f;
    GameAnimSet_GetCentreAndRadius(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, 2, 1, 1);
}

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    GIZOBSTACLEPROGRESS_s_5a8660 *progress = (GIZOBSTACLEPROGRESS_s_5a8660 *)progress_ptr;
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        GizObstacle_ResetUnk005a8540(obstacle, world);
        if (progress != NULL && i < 0x80) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            obstacle->visible = (progress->visible[word] & bit) != 0;
            obstacle->active = (progress->active[word] & bit) != 0;
            obstacle->b11 = (progress->a20[word] & bit) != 0;
            obstacle->stay_open = (progress->a30[word] & bit) != 0;
            obstacle->stay_shut = (progress->a40[word] & bit) != 0;
            obstacle->b17 = (progress->a50[word] & bit) != 0;
            obstacle->b18 = (progress->a60[word] & bit) != 0;
            obstacle->b19 = (progress->a70[word] & bit) != 0;
            obstacle->b20 = (progress->a80[word] & bit) != 0;
        }
    }
    GizObstacle_TriggerCount = 0;
}

void Unk_InlineUser_005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    GizObstacle_Unk005a8500(obstacle, mode);
}

void GizObstacle_Stop(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL) {
        GameAnimSet_Stop(obstacle->parts);
    }
}

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle) {
    if (obstacle == NULL) {
        return;
    }
    GameAnimSet_SetRepeating(obstacle->parts, obstacle->bc4 == 2 && !obstacle->b20);
    if (obstacle->control < 0.0f) {
        GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f64, 0);
    } else {
        GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f60, 0);
        if (obstacle->bc4 != 4) {
            obstacle->f54 = obstacle->f50;
        }
    }
}

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle) {
    if (obstacle == NULL) {
        return;
    }
    GameAnimSet_SetRepeating(obstacle->parts, obstacle->bc4 == 2 && !obstacle->b20);
    if (obstacle->control < 0.0f) {
        GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f60, 0);
    } else {
        GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f64, 0);
    }
}

// from lb1 gameapi/unk_005b6c30.cpp
void GizObstacle_StopLooping(GIZOBSTACLE *obstacle, i32 looping) {
    if (obstacle == NULL) {
        return;
    }
    obstacle->b20 = looping;
    GameAnimSet_SetRepeating(obstacle->parts, looping == 0);
}

// from lb1 gameapi/unk_005b6c50.cpp
static i32 FUN_005a8990(GIZOBSTACLE *obstacle, nuvec_s *position) {
    nuvec_s local;
    if (obstacle->mode != 5 && obstacle->mode != 6) {
        return 1;
    }
    NuVecSub(&local, position, &obstacle->position2);
    NuVecRotateY(&local, &local, -(u16)obstacle->sb4);
    if (local.x > obstacle->v84.x) {
        return 0;
    }
    if (local.x < -obstacle->v84.x) {
        return 0;
    }
    if (local.y > obstacle->v84.y) {
        return 0;
    }
    if (local.y < 0.0f) {
        return 0;
    }
    if (local.z > obstacle->v84.z) {
        return 0;
    }
    if (local.z < -obstacle->v84.z) {
        return 0;
    }
    return 1;
}

struct OBSTACLETRIGGER_s {
    i32 type;     // 0x00
    nuvec_s *pos; // 0x04
};
typedef struct OBSTACLETRIGGER_s OBSTACLETRIGGER;
extern nuvec_s *GizObstacle_Triggers[16];
extern i32 (*g_unk00aab0b4)(GIZOBSTACLE *ob, char *o);
extern i32 g_unk00933c08;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

// from lb1 gameapi/unk_005b6c30.cpp
static i32 FUN_005a8a50(GIZOBSTACLE *obstacle, GameObject_s *object) {
    if ((i8)obstacle->bc6 >= 0) {
        if ((object->b24d == 0 && !(object->flags1414 & 0x20000000)) || object->surface != (i8)obstacle->bc6) {
            return 0;
        }
    } else if (obstacle->flags90 & 0x10) {
        if (object->b24d == 0 && !(object->flags1414 & 0x20000000)) {
            return 0;
        }
        i16 platform_id = object->supporting_platform_id;
        if (platform_id >= 0 && obstacle->parts != NULL && (obstacle->flags & 0x8000)) {
            for (GAMEANIMOBJ_s *part = obstacle->parts->objects; part != NULL; part = part->next) {
                if (((i16 *)part->object_data)[1] == platform_id) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return 1;
}

struct GAMECHARACTERDATA_s {
    u8 pad0[0xcc];
    f32 weight; // 0xcc
};

extern "C" f32 NuFsqrt(f32 f);
extern i32 (*g_unk00aab0b8)(GIZOBSTACLE *ob, char *o);
void Hint_SetComplete(i32 id);
extern i32 g_unk009369f0;
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetEndFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetStartFrame(GAMEANIMSET_s *set);
i32 GameAnimSet_PlayToFrame(GAMEANIMSET_s *set, f32 frame, f32 a, f32 b);
extern f32 FRAMETIME;
struct CustomiserOwnerView;
i32 CustomiserEntryLoaded(CustomiserOwnerView *view);
i32 Customiser_GetSlotState_005f2af0(i32 slot);

// from lb1 gameapi/unk_005b6c30.cpp
void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle) {
    obstacle->flags &= ~0x400;
    GAMEANIMSET *parts;
    i32 state;
    u32 fl;
    u32 mask = 0;
    if (obstacle->parts->animated_count != 0 && obstacle->parts->state == 2 && obstacle->bc4 == 0) {
        return;
    }
    if (CustomiserEntryLoaded((CustomiserOwnerView *)WORLD) &&
        (Customiser_GetSlotState_005f2af0(0) == 2 || Customiser_GetSlotState_005f2af0(1) == 2)) {
        return;
    }
    f32 ratio;
    f32 acc = 0.0f;
    f32 rate;
    if (obstacle->f74 != 0.0f) {
        rate = obstacle->f74;
    } else if (obstacle->flags90 & 0x8000) {
        rate = 1.0f;
    } else {
        rate = 0.0f;
    }
    if (!(obstacle->flags & 0x80000) && !(obstacle->flags & 0x4000)) {
        f32 dist;
        void *winner = 0;
        GameObject_s *winObj = 0;
        f32 best = obstacle->trigger_radius * obstacle->trigger_radius;
        if (obstacle->mode == 1 || obstacle->mode == 2 || obstacle->mode == 5 || obstacle->mode == 6) {
            if ((obstacle->mode == 1 || obstacle->mode == 5) && *(i8 *)((char *)g_unk00933024 + 0x22c) != -1 && obstacle->bc6 == 0xff &&
                !(obstacle->flags90 & 0x4435)) {
                dist = NuVecDistSqr((nuvec_s *)((char *)g_unk00933024 + 0x11c), &obstacle->position2, 0);
                if (dist < best && FUN_005a8990(obstacle, (nuvec_s *)((char *)g_unk00933024 + 0x11c))) {
                    best = dist;
                    winner = (char *)g_unk00933024 + 0x11c;
                }
            }
            if (!(obstacle->flags90 & 1)) {
                for (i32 i = 0; i < GizObstacle_TriggerCount; i++) {
                    dist = NuVecDistSqr(&obstacle->position2, GizObstacle_Triggers[i], 0);
                    if (dist < best && FUN_005a8990(obstacle, GizObstacle_Triggers[i])) {
                        winner = GizObstacle_Triggers[i];
                        best = dist;
                    }
                }
            }
        }
        GameObject_s *o = Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            u32 b = o->flags1fc;
            if (!(b & 1) || !(b & 0x1000) || o->b257 != 0) {
                continue;
            }
            if (g_unk00933c08 != -1 && o->b9db == g_unk00933c08) {
                continue;
            }
            if (!((*(u8 *)&o->flags1580) & 1) || ((*(u8 *)&o->flags130c) & 0x20)) {
                continue;
            }
            u8 cl = (u8)o->b24c;
            if (cl != 0xff) {
                mask |= 1 << cl;
            }
            GameObject_s *want = obstacle->object3c;
            if (want && want != o) {
                continue;
            }
            u32 d = obstacle->flags90;
            if ((d & 4) && cl == 0xff) {
                continue;
            }
            if ((d & 0x20) && !(b & 0x80)) {
                continue;
            }
            if (*(u64 *)(((char *)CInfo) + (o->b9db << 4) + 8) & 0x8000) {
                continue;
            }
            if ((d & 0x400) && o->p1158 == 0) {
                continue;
            }
            if ((d & 0x4000) && !(((struct CHARACTERDATA *)o->p54)->b4 & 4)) {
                continue;
            }
            if ((d & 8) && !(((struct CHARACTERDATA *)o->p54)->model_flags & 0x2000)) {
                continue;
            }
            if (g_unk00aab0b4 && g_unk00aab0b4(obstacle, (char *)o)) {
                continue;
            }
            u8 bt = obstacle->mode;
            if ((bt == 2 || bt == 6) && o->b24d == 0 && !(o->flags1414 & 0x20000000) && o->b131c != 1) {
                char *node = obstacle->parts ? (char *)obstacle->parts->objects : 0;
                while (node) {
                    i16 idv = ((i16 *)*(char **)(node + 0x24))[1];
                    if (idv != -1 && o->supporting_platform_id == idv) {
                        break;
                    }
                    node = *(char **)node;
                }
                if (!node) {
                    continue;
                }
            }
            char *pos = (char *)o + 0x19c;
            dist = NuVecDistSqr(&obstacle->position2, (nuvec_s *)pos, 0);
            if (rate > 0.0f) {
                if (!(dist < obstacle->trigger_radius * obstacle->trigger_radius)) {
                    continue;
                }
                if (!FUN_005a8990(obstacle, (nuvec_s *)pos)) {
                    continue;
                }
                if (!FUN_005a8a50(obstacle, o)) {
                    continue;
                }
                if ((u8)o->b24c != 0xff) {
                    mask &= ~(1 << (u8)o->b24c);
                }
                f32 a = ((struct CHARACTERDATA *)o->p54)->game_character->weight;
                if (obstacle->flags90 & 0x8000) {
                    dist = NuFsqrt(dist);
                    f32 f = (obstacle->trigger_radius - dist) / obstacle->trigger_radius;
                    if (f < 0.0f) {
                        f = 0.0f;
                    } else if (f > 1.0f) {
                        f = 1.0f;
                    }
                    a *= f;
                }
                acc += a;
            } else {
                if (!(dist < obstacle->trigger_radius * obstacle->trigger_radius)) {
                    continue;
                }
                if (!FUN_005a8990(obstacle, (nuvec_s *)pos) || !FUN_005a8a50(obstacle, o)) {
                    continue;
                }
                if (g_unk00aab0b8 && g_unk00aab0b8(obstacle, (char *)o)) {
                    continue;
                }
                if (dist < best) {
                    best = dist;
                    winner = pos;
                    winObj = o;
                    if ((u8)o->b24c != 0xff) {
                        mask &= ~(1 << (u8)o->b24c);
                    }
                } else if ((obstacle->flags90 & 0x2000) && (u8)o->b24c != 0xff) {
                    mask &= ~(1 << (u8)o->b24c);
                }
            }
        }
        if (rate > 0.0f) {
            ratio = acc / rate;
            if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            if (ratio >= 1.0f) {
                Hint_SetComplete(g_unk009369f0);
            }
            if (obstacle->f70 > 1.0f && GameAnimSet_GetCurrentFrame(obstacle->parts) >= obstacle->f70 && ratio >= 1.0f) {
                if (obstacle->bc4 == 4) {
                    if (obstacle->parts->state == 2) {
                        obstacle->flags |= 0x80000;
                        obstacle->f54 = obstacle->f50;
                    } else {
                        ratio = GameAnimSet_GetEndFrame(obstacle->parts);
                    }
                } else {
                    obstacle->flags |= 0x80000;
                }
            } else {
                f32 mn;
                f32 mx;
                mn = GameAnimSet_GetStartFrame(obstacle->parts);
                mx = GameAnimSet_GetEndFrame(obstacle->parts);
                if (obstacle->f70 > 1.0f) {
                    if (obstacle->f70 > mn && obstacle->f70 < mx) {
                        mx = obstacle->f70;
                    } else if (obstacle->f70 < mn && obstacle->f70 > mx) {
                        mx = obstacle->f70;
                    }
                }
                ratio = mn + (mx - mn) * ratio;
            }
            if (!(obstacle->flags & 0x80000)) {
                GameAnimSet_PlayToFrame(obstacle->parts, ratio, obstacle->f60, obstacle->f64);
                return;
            }
        } else {
            if (obstacle->flags90 & 1) {
                if (winner == 0) {
                    obstacle->pusher = winObj;
                    obstacle->flags |= 0x400;
                }
            } else if (winner != 0 && !((obstacle->flags90 & 0x2000) && mask != 0)) {
                obstacle->pusher = winObj;
                obstacle->flags |= 0x400;
            }
        }
    }
    parts = obstacle->parts;
    state = parts->state;
    if (state == 2 && obstacle->bc4 == 0) {
        return;
    }
    fl = obstacle->flags;
    if (fl & 0x80000) {
        if (state == 2) {
            if (obstacle->f54 > 0.0f) {
                obstacle->f54 -= FRAMETIME;
            }
            if (obstacle->f54 <= 0.0f) {
                obstacle->flags = fl & ~0x80000;
                obstacle->f54 = 0.0f;
            }
            return;
        }
        if (state != 1 || parts->fc > 0.0f) {
            GizObstacle_PlayForwards(obstacle);
        }
        obstacle->f54 = obstacle->f50;
        return;
    }
    if (obstacle->bc4 == 4 || state == 0 || state == 2 || state == 4) {
        if (!(fl & 0x22400)) {
            if (obstacle->bc4 == 4 && state == 2 && obstacle->f54 == 0.0f && obstacle->f50 > 0.0f) {
                obstacle->f54 = obstacle->f50;
            }
            if (obstacle->f54 > 0.0f) {
                if (parts->state == 2) {
                    obstacle->f54 -= FRAMETIME;
                    if (obstacle->f54 <= 0.0f) {
                        obstacle->f54 = 0.0f;
                        GizObstacle_PlayBackwards(obstacle);
                    }
                }
            } else {
                GizObstacle_PlayBackwards(obstacle);
            }
        } else if (state != 1 || parts->fc > 0.0f) {
            GizObstacle_PlayForwards(obstacle);
        }
    }
}

i32 Unk_InlineUser_005a8990(GIZOBSTACLE *obstacle, nuvec_s *position) {
    return FUN_005a8990(obstacle, position);
}

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
    if ((obstacle->flags90 & 0x800) || obstacle->stay_open || obstacle->parts->state != 0) {
        obstacle->stay_shut = 1;
        GizObstacleUpdate_Proximity(obstacle);
    }
}

extern "C" void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);

void Unk_005a9350(void) {
}

void Unk_005a9360(void) {
}

void GizObstacle_ShakeUnk005a9370(void) {
    GameCam_NewShake(g_unk00933024, 1.0f, 1.0f, 1.0f);
}

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void AddShoveObject(nuhspecial_s *special, i16 platform_id);
extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
extern "C" i32 IsSfxLooping(i32 id);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET *set);

// from lb1 gameapi/unk_005b6c30.cpp
void GizObstacles_Update(void *world_ptr, void *sys_ptr, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS_s *)sys_ptr;
    if (world == NULL || sys == NULL) {
        return;
    }
    GIZMOSYS_s *gizmo_sys = world->gizmoSys2b0c;
    if (gizmo_sys == NULL || gizmo_sys->sets == NULL) {
        return;
    }
    sys->active_count = 0;
    GIZMOSET *set = &gizmo_sys->sets[obstacle_gizmotype_id];
    GIZMO *gizmo = set->gizmos;
    for (i32 i = 0; i < set->count; i++, gizmo++) {
        GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
        GameObject_s *pusher = obstacle->pusher;
        obstacle->pusher = NULL;
        if (obstacle->flags & 0x200000) {
            obstacle->object3c = GetNamedGameObject(WORLD->aiSys2bf8, obstacle->name40);
            obstacle->flags &= ~0x200000;
        }
        if ((obstacle->flags90 & 0x40000) && !(obstacle->parts->flags & 4)) {
            GameAnimSet_EvaluateState(obstacle->parts);
        }
        if (!(obstacle->flags & 2) || !(obstacle->flags & 5) || obstacle->parts == NULL || (obstacle->flags & 0x40200)) {
            continue;
        }
        if (obstacle->mode == 7) {
            if (obstacle->flags & 8) {
                obstacle->pusher = pusher;
            } else if (obstacle->bc4 == 1) {
                obstacle->control = -1.0f;
            } else {
                obstacle->control = 0.0f;
            }
            if (obstacle->control != 0.0f) {
                GizObstacle_PlayForwards(obstacle);
            } else {
                GizObstacle_Stop(obstacle);
            }
        } else if (obstacle->techno_controlled && obstacle->control != 0.0f) {
            GizObstacle_PlayForwards(obstacle);
        } else if (obstacle->techno_controlled && obstacle->control == 0.0f) {
            GizObstacle_Stop(obstacle);
        } else if (GizObstacleUpdateFns[obstacle->mode] != NULL) {
            GizObstacleUpdateFns[obstacle->mode](obstacle);
        }
        if ((obstacle->parts->flags & 1) || (obstacle->parts->flags & 2) || (obstacle->parts->flags & 4)) {
            GizObstacle_Unk005a8500(obstacle, 2);
            if (obstacle->b16) {
                for (GAMEANIMOBJ_s *obj = obstacle->parts->objects; obj != NULL; obj = obj->next) {
                    i16 *data = (i16 *)obj->object_data;
                    if (data[0] & 2) {
                        AddShoveObject(&obj->special, data[1]);
                    }
                }
            }
            if (obstacle->control != 0.0f) {
                if (obstacle->sfx[1] != -1) {
                    if (obstacle->parts->state == 2 && !(obstacle->parts->flags & 2)) {
                        GameAudio_PlaySfxById(obstacle->sfx[1], &obstacle->v28, 0, 0);
                    } else if (obstacle->parts->state == 3 && IsSfxLooping(obstacle->sfx[1])) {
                        GameAudio_PlaySfxById(obstacle->sfx[1], &obstacle->v28, 0, 0);
                    }
                }
                if (obstacle->sfx[0] != -1) {
                    if (obstacle->parts->state == 0 && !(obstacle->parts->flags & 2)) {
                        GameAudio_PlaySfxById(obstacle->sfx[0], &obstacle->v28, 0, 0);
                    } else if (obstacle->parts->state == 1 && IsSfxLooping(obstacle->sfx[0])) {
                        GameAudio_PlaySfxById(obstacle->sfx[0], &obstacle->v28, 0, 0);
                    }
                }
            }
            if (obstacle->f78 > 0.0f) {
                if (obstacle->flags90 & 0x30000) {
                    if ((obstacle->flags90 & 0x10000) && obstacle->parts->state == 0 && !(obstacle->parts->flags & 2)) {
                        GizObstacle_ShakeUnk005a9370();
                    }
                    if ((obstacle->flags90 & 0x20000) && obstacle->parts->state == 2 && !(obstacle->parts->flags & 2)) {
                        GizObstacle_ShakeUnk005a9370();
                    }
                } else {
                    GizObstacle_ShakeUnk005a9370();
                }
            }
        }
        if (obstacle->parts->state == 2) {
            obstacle->flags &= ~0x20000;
        }
        if (obstacle->bc4 == 0 || obstacle->bc4 == 3 || (obstacle->flags90 & 0x80)) {
            if (((obstacle->parts->flags & 2) || obstacle->parts->animated_count == 0) && obstacle->parts->state == 2) {
                if (obstacle->sb8 != -1 || obstacle->sba != 0) {
                    if (obstacle->sb8 != -1) {
                        if (obstacle->flags90 & 0x200) {
                            for (GAMEANIMOBJ_s *obj = obstacle->parts != NULL ? obstacle->parts->objects : NULL; obj != NULL;
                                 obj = obj->next) {
                                nuvec_s *pos = NuSpecialGetDrawPos(&obj->special);
                                if (pos != NULL) {
                                    GizmoBlowUpTypeBlowUp(world, obstacle->sb8, pos);
                                }
                            }
                        } else {
                            GizmoBlowUpTypeBlowUp(world, obstacle->sb8, &obstacle->v28);
                        }
                        GameAnimSet_SetVisibility(obstacle->parts, 0);
                        obstacle->flags |= 0x40000;
                    }
                    if (obstacle->sba != 0 && (!(obstacle->flags & 0x800) || (obstacle->flags90 & 0x80))) {
                        nuvec_s position;
                        nuvec_s direction;
                        NuVecAdd(&position, &obstacle->v28, &(*(struct nuvec_s *)&obstacle->ia0));
                        NuVecRotateX(&direction, &v010, (u16)(*(i16 *)&obstacle->fb0));
                        NuVecRotateY(&direction, &direction, (u16)obstacle->sb6_b2);
                        AddPickups((u16)obstacle->sba, 0, 0, 0, &position, &direction, 2.0f, -1, obstacle->fb0_ac, 2000000.0f, NULL, 1, 0);
                        obstacle->flags |= 0x800;
                    }
                }
                if (obstacle->bc4 == 3) {
                    GameAnimSet_JumpToStart(obstacle->parts);
                    GizObstacle_Unk005a8500(obstacle, 2);
                    GameAnimSet_SetVisibility(obstacle->parts, 1);
                    obstacle->flags &= ~0x40000;
                }
            }
        }
        if (!(obstacle->flags & 0x40000) && (obstacle->flags90 & 0x1800)) {
            sys->p4[sys->active_count++] = gizmo;
        }
        obstacle->control = 1.0f;
        obstacle->flags &= ~0xc;
    }
    GizObstacle_TriggerCount = 0;
}

extern nuvec_s *GizObstacle_Triggers[16];

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_AddTrigger(nuvec_s *pos, i32 type) {
    if (pos != NULL && GizObstacle_TriggerCount < 16) {
        GizObstacle_Triggers[GizObstacle_TriggerCount] = pos;
        GizObstacle_TriggerCount++;
    }
}

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_SetTechnoControlled(GIZOBSTACLE *obstacle, f32 control) {
    obstacle->techno_controlled = 1;
    obstacle->control = control;
}

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher, f32 control) {
    if (obstacle->bc4 != 0 || obstacle->parts->state != 2 || (obstacle->flags90 & 0x100)) {
        obstacle->push_controlled = 1;
        obstacle->control = control;
        obstacle->pusher = pusher;
    }
}

i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *out, i32 a, i32 b, i32 c);

// from lb1 gameapi/unk_005b6c50.cpp
GIZOBSTACLE *GizObstacle_FindNearest(GIZOBSTACLESYS *sys, nuvec_s *position, GameObject_s *use_average, f32 *distance_out, i32 type) {
    nuvec_s average;
    if (sys != NULL) {
        f32 best = 1000000000.0f;
        GIZOBSTACLE *found = NULL;
        GIZOBSTACLE *obstacle = sys->obstacles;
        for (i32 i = 0; i < sys->count; i++, obstacle++) {
            if ((type == -1 || obstacle->mode == type) && obstacle->visible && obstacle->active && !obstacle->b18) {
                f32 distance;
                if (use_average != NULL && obstacle->parts != NULL) {
                    if (!GameAnimSet_GetAveragePos(obstacle->parts, &average, 2, 1, 0)) {
                        continue;
                    }
                    distance = NuVecDistSqr(position, &average, NULL);
                } else {
                    distance = NuVecDistSqr(position, &obstacle->position, NULL);
                }
                if (distance < best) {
                    best = distance;
                    found = obstacle;
                }
            }
        }
        if (distance_out != NULL) {
            *distance_out = best;
        }
        return found;
    }
    return NULL;
}

extern "C" void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset, numtx_s *unk);
extern void (*g_unk00aab0c0)(void *world, void *obstacle);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        if (obstacle->visible && (obstacle->sb6 < 0 || world->p2ad8[obstacle->sb6] != 0) && !obstacle->b18) {
            if (obstacle->flags90 & 0x40) {
                GameAnimSet_DrawReflection(obstacle->parts, 2, obstacle->f68, 0);
            }
            if (g_unk00aab0c0 != NULL) {
                g_unk00aab0c0(world, obstacle);
            }
        }
    }
}

i32 GizObstacles_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_obstacles;
    }
    return 0;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->obstacles[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->obstacles[i]);
        }
    }
}

char *GizmoObstacle_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZOBSTACLE *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizmoObstacle_GetOutput(GIZMO *gizmo, i32 output, i32 force) {
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    if (obstacle == NULL) {
        return 0;
    }
    if ((obstacle->visible && obstacle->active) || force) {
        switch (output) {
            case 0:
                if (obstacle->parts != NULL && obstacle->parts->state == 2) {
                    return 1;
                }
                break;
            case 1:
                if (obstacle->parts != NULL && obstacle->parts->state != 0) {
                    return 1;
                }
                break;
            case 2:
                if (obstacle->parts != NULL && (obstacle->flags & 0x400)) {
                    return 1;
                }
                break;
            case 3:
                if (obstacle->parts != NULL && obstacle->parts->state == 0) {
                    return 1;
                }
                break;
            case 4:
                if (obstacle->parts != NULL && obstacle->parts->state == 1) {
                    return 1;
                }
                break;
            case 5:
                if (obstacle->b18) {
                    return 1;
                }
            case 6: {
                OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->objects;
                if (obj != NULL && obj->anim != NULL && obj->anim->frame >= (f32)(*(u32 *)((u8 *)(obstacle) + 0x98)) &&
                    obj->anim->frame <= (f32)obstacle->i9c) {
                    return 1;
                }
            } break;
        }
    }
    return 0;
}

char *GizmoObstacle_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "Proximity";
        case 3:
            return "AtStart";
        case 4:
            return "PlayingForward";
        case 5:
            return "Destroyed";
        case 6:
            return "WithinActiveFrames";
    }
    return NULL;
}

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizmoObstacle_GetNumOutputs(GIZMO *gizmo) {
    return 7;
}

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// from lb1 legogame/unk_004916c0.cpp
void *GizTorpedo_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, 0x90);
}

typedef struct GIZOBSTACLEPROGRESS_s {
    u32 active[4];  // 0x00
    u32 visible[4]; // 0x10
    u32 a20[4];     // 0x20, flags bit 11
    u32 a30[4];     // 0x30, flags bit 13
    u32 a40[4];     // 0x40, flags bit 14
    u32 a50[4];     // 0x50, flags bit 17
    u32 a60[4];     // 0x60, flags bit 18
    u32 a70[4];     // 0x70, flags bit 19
    u32 a80[4];     // 0x80, flags bit 20
} GIZOBSTACLEPROGRESS;

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_ClearProgress(void *world, void *progress_ptr) {
    GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
        memset(progress->a20, 0, sizeof(progress->a20));
        memset(progress->a30, 0, sizeof(progress->a30));
        memset(progress->a40, 0, sizeof(progress->a40));
        memset(progress->a50, 0, sizeof(progress->a50));
        memset(progress->a60, 0, sizeof(progress->a60));
        memset(progress->a70, 0, sizeof(progress->a70));
        memset(progress->a80, 0, sizeof(progress->a80));
    }
}

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name) {
    if (sys != NULL && name != NULL) {
        GIZOBSTACLE *obstacle = sys->obstacles;
        for (i32 i = 0; i < sys->count; i++, obstacle++) {
            if (NuStrICmp(obstacle->name, name) == 0) {
                return obstacle;
            }
        }
    }
    return NULL;
}

extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET *set);

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_JumpToStart(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL && obstacle->parts != NULL) {
        GameAnimSet_JumpToStart(obstacle->parts);
    }
}

extern "C" i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *parts);

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_JumpToEnd(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL && obstacle->parts != NULL) {
        GameAnimSet_JumpToEnd(obstacle->parts);
    }
}

// from lb1 gameapi/unk_005b6c30.cpp
void GizObstacles_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS_s *)sys_ptr;
    GIZOBSTACLEPROGRESS *progress = (GIZOBSTACLEPROGRESS *)progress_ptr;
    GizObstacles_ClearProgress(world, progress);
    if (progress == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        if (i >= 128) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (!obstacle->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!obstacle->active) {
            progress->active[word] &= ~bit;
        }
        if (obstacle->flags & 0x800) {
            progress->a20[word] |= bit;
        }
        if (obstacle->flags & 0x2000) {
            progress->a30[word] |= bit;
        }
        if (obstacle->flags & 0x4000) {
            progress->a40[word] |= bit;
        }
        if (obstacle->flags & 0x20000) {
            progress->a50[word] |= bit;
        }
        if (obstacle->flags & 0x40000) {
            progress->a60[word] |= bit;
        }
        if (obstacle->flags & 0x80000) {
            progress->a70[word] |= bit;
        }
        if (obstacle->flags & 0x100000) {
            progress->a80[word] |= bit;
        }
    }
}

extern "C" GameObject_s *player;
extern GameObject_s *Player[8];
void NewBuzz(nupad_s *pad, f32 duration, i32 flags);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);
void GizObstacle_Unk005a8500(GIZOBSTACLE *obstacle, i32 mode);

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizObstacles_Hit(WORLDINFO_s *world, GIZOBSTACLE *obstacle, nuvec_s *position, i32 player, i32 unk) {
    if (!obstacle->visible || !obstacle->active || obstacle->b18) {
        return 0;
    }
    if (obstacle->flags90 & 0x800) {
        obstacle->b17 = 1;
        if (player != -1 && (Player[player]->b1fc & 0x80)) {
            NewBuzz((nupad_s *)Player[player]->p112c->pad, 0.1f, 0);
        }
        return 1;
    }
    if (obstacle->flags90 & 0x1000) {
        if (obstacle->sb8 != -1) {
            if (obstacle->flags90 & 0x200) {
                if (obstacle->parts != NULL) {
                    for (GAMEANIMOBJ_s *obj = obstacle->parts->objects; obj != NULL; obj = obj->next) {
                        nuvec_s *pos = NuSpecialGetDrawPos(&obj->special);
                        if (pos != NULL) {
                            GizmoBlowUpTypeBlowUp(world, obstacle->sb8, pos);
                        }
                    }
                }
            } else {
                GizmoBlowUpTypeBlowUp(world, obstacle->sb8, &obstacle->v28);
            }
        }
        GameAnimSet_JumpToEnd(obstacle->parts);
        GizObstacle_Unk005a8500(obstacle, 2);
        GameAnimSet_SetVisibility(obstacle->parts, 0);
        obstacle->b18 = 1;
        if (player != -1 && (Player[player]->b1fc & 0x80)) {
            NewBuzz((nupad_s *)Player[player]->p112c->pad, 0.1f, 0);
        }
        return 1;
    }
    return 0;
}

typedef struct bolt {
    u8 gap0[0x4 - 0x0];
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xac - 0x94];
    nuvec_s direction;
    u8 gapb8[0x100 - 0xb8];
    i16 plat_id;
    u8 gap102[0x107 - 0x102];
    u8 type_id;
} bolt;

typedef struct OBSTACLEGIZMOSET_s {
    u32 pad0;
    GIZMO **gizmos; // 0x04
    u32 pad8;
    u16 count; // 0x0c
} OBSTACLEGIZMOSET;
struct BoltTypeKw_s;

typedef struct bolt_s {
    struct BoltTypeKw_s *type; // 0x0
    struct BoltObj_s *owner;   // 0x4
    u8 pad8[0x88 - 0x8];
    NUVEC position; // 0x88
    u8 pad94[0xac - 0x94];
    NUVEC direction;
    u8 padb8[0x106 - 0xb8];
    u8 active;  // 0x106
    u8 type_id; // 0x107
    u8 pad108[0x140 - 0x108];
} BOLT;

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;

    union {
        void (*fn[5])(struct bolt_s *);

        struct {
            u8 pad44_48[0x4];
            u16 target_deg_near;
        };
    };

    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern "C" GameObject_s *player;
i32 GizObstacles_Hit(void *world, GIZOBSTACLE *obstacle, nuvec_s *position, i32 player, i32 unk);

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizObstacles_BoltHitPlat(void *world, void *set_ptr, bolt *bolt, u8 *unk) {
    OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
    GIZOBSTACLE *obstacle;
    if (set != NULL) {
        for (i32 i = 0; i < set->count; i++) {
            obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
            if (obstacle->visible && obstacle->active && obstacle->b15 && !obstacle->b18) {
                OBSTACLEANIMOBJ *obj = (OBSTACLEANIMOBJ *)obstacle->parts->objects;
                if (obj != NULL) {
                    for (; obj != NULL; obj = obj->next) {
                        if (obj->object_data[1] == bolt->plat_id) {
                            goto found;
                        }
                    }
                }
            }
        }
    }
    return 0;
found:
    BoltTypeKw_s *type = BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
    GizObstacles_Hit(world, obstacle, &bolt->position, bolt->owner != NULL ? bolt->owner->b24c : -1, type->damage);
    return 1;
}

extern f32 g_unk009c31e0;
extern u16 g_unk009c3214;
extern f32 g_unk009c3314;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;
extern "C" i32 NuAtan2D(f32 dx, f32 dy);

// from lb1 gameapi/unk_005b6c30.cpp
GIZMO *GizObstacles_GetBestBoltTarget(void *set_ptr, f32 *output_distance, nuvec_s *output_position, nuvec_s *output_velocity,
                                      GameObject_s *object, nuvec_s *origin, nuvec_s *direction, f32 radius, f32 range_squared,
                                      i32 directional, i32 planar, i32 bolt_id) {
    GIZOBSTACLESYS *set = (GIZOBSTACLESYS_s *)set_ptr;
    BoltTypeKw_s *type = BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    f32 near_distance_squared = g_unk009c31e0;
    f32 middle_distance_squared = g_unk009c3314;
    u16 near_angle = g_unk009c3214;
    u16 middle_angle = g_unk009c30ec;
    u16 far_angle = g_unk009c30f0;
    if (set != NULL && set->pool != NULL && type != NULL) {
        f32 best_distance = 1000000000.0f;
        GIZMO *best = NULL;
        GIZMO *previous = NULL;
        nuvec_s *previous_position = NULL;
        nuvec_s *best_position = NULL;
        nuvec_s aim = *direction;
        nuvec_s minimum;
        nuvec_s maximum;
        minimum.x = origin->x - radius;
        minimum.z = origin->z - radius;
        maximum.x = origin->x + radius;
        maximum.z = origin->z + radius;
        if (directional != 0 && (type->flags & 0x20000) != 0) {
            aim.y = 0.0f;
            NuVecNorm(&aim, &aim);
        }
        OBSTACLEGIZMOSET *system = (OBSTACLEGIZMOSET *)set->pool;
        for (i32 index = 0; index < system->count; ++index) {
            GIZMO *gizmo = system->gizmos[index];
            GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
            nuvec_s *target;
            nuvec_s delta;
            f32 distance;
            f32 dot;
            u16 angle;
            if (!obstacle->visible || !obstacle->active || obstacle->b18) {
                continue;
            }
            target = &obstacle->v28;
            if (obstacle->v28.x < minimum.x || obstacle->v28.x > maximum.x || obstacle->v28.z < minimum.z || obstacle->v28.z > maximum.z) {
                continue;
            }
            distance = planar == 0 ? NuVecDistSqr(target, origin, &delta) : NuVecXZDistSqr(target, origin, &delta);
            if (!(distance < range_squared)) {
                continue;
            }
            if (directional == 0) {
                NuVecRotateY(&aim, &v001, NuAtan2D(obstacle->v28.x - origin->x, obstacle->v28.z - origin->z));
            }
            if ((type->flags & 0x20000) != 0) {
                delta.y = 0.0f;
            }
            NuVecNorm(&delta, &delta);
            dot = NuVecDot(&delta, &aim);
            if (distance < near_distance_squared && directional != 0) {
                angle = near_angle;
            } else if (distance < middle_distance_squared) {
                angle = middle_angle;
            } else {
                angle = far_angle;
            }
            if (!(dot > NuCosApprox(angle))) {
                continue;
            }
            if (distance < best_distance) {
                if (object != NULL && (GameObject_s *)gizmo == object->target1150) {
                    previous = gizmo;
                    previous_position = target;
                } else {
                    best_distance = distance;
                    best = gizmo;
                    best_position = target;
                }
            }
        }
        if (best != NULL) {
            *output_position = *best_position;
            *output_distance = best_distance;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return best;
        }
        if (previous != NULL) {
            *output_position = *previous_position;
            *output_distance = 1000000000.0f;
            output_velocity->x = 0.0f;
            output_velocity->y = 0.0f;
            output_velocity->z = 0.0f;
            return previous;
        }
    }
    return NULL;
}

typedef struct BOLT_5aa4f0 {
    u8 gap0[0x4 - 0x0];
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xac - 0x94];
    nuvec_s direction;
    u8 gapb8[0x100 - 0xb8];
    i16 plat_id;
    u8 gap102[0x107 - 0x102];
    u8 type_id;
} BOLT_5aa4f0;

extern LEVELDATA_s *g_unk009ca8c4;
i32 SphereSphereOverlap(nuvec_s *a, f32 radius_a, nuvec_s *b, f32 radius_b);
u32 Cheats_CheckFlags(u32 flags);
void NewRumble(nupad_s *pad, float strength, i32);
void GameCam_HitJudder(void);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *processed);

struct GizForceBoltSys {
    u8 gap0[0x8 - 0x0];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points);
};

extern GizForceBoltSys *BoltSys;

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizObstacles_BoltHit(void *world, void *set_ptr, GameObject_s *attacker, nuvec_s *points, i32 point_count, f32 radius, nuvec_s *minimum,
                         nuvec_s *maximum, BOLT_5aa4f0 *bolt, i32 hit_type, u8 *hit_flags) {
    OBSTACLEGIZMOSET *set = (OBSTACLEGIZMOSET *)set_ptr;
    GIZOBSTACLE *nearest = NULL;
    f32 nearest_distance = 1e9f;
    if (set != NULL) {
        for (i32 i = 0; i < set->count; i++) {
            GIZOBSTACLE *obstacle = (GIZOBSTACLE *)set->gizmos[i]->object;
            if (!obstacle->visible || !obstacle->active || obstacle->b18) {
                continue;
            }
            nuvec_s *centre = &obstacle->v28;
            f32 z = obstacle->v28.z;
            if (maximum->x < obstacle->v28.x - obstacle->f6c || minimum->x > centre->x + obstacle->f6c ||
                maximum->z < obstacle->v28.z - obstacle->f6c || minimum->z > z + obstacle->f6c ||
                maximum->y < obstacle->v28.y - obstacle->f6c || minimum->y > obstacle->v28.y + obstacle->f6c) {
                continue;
            }
            for (i32 j = point_count - 1; j >= 0; j--) {
                if (!SphereSphereOverlap(&obstacle->v28, obstacle->f6c, &points[j], radius)) {
                    continue;
                }
                f32 distance = NuVecDistSqr(attacker ? &attacker->v80 : &points[j], &obstacle->v28, 0);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = obstacle;
                }
                break;
            }
        }
        if (nearest != NULL) {
            if (hit_type != 2 && hit_type != 7 && bolt != NULL) {
                BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD);
                Cheats_CheckFlags(2);
            }
            BoltTypeKw_s *type = BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
            if (GizObstacles_Hit(world, nearest, &bolt->position, bolt->owner != NULL ? bolt->owner->b24c : -1, type->damage)) {
                if (attacker != NULL) {
                    NewRumble(attacker->p112c->pad, 0.4f, 0);
                    GameCam_HitJudder();
                }
            } else {
                nuvec_s normal;
                NuVecSub(&normal, &nearest->v28, &bolt->position);
                NuVecNorm(&normal, &normal);
                Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
            }
            if (BoltSys->stop_targeting != NULL) {
                BoltSys->stop_targeting(attacker, points);
            }
            return 1;
        }
    }
    return 0;
}

extern "C" GameObject_s *player;
extern GameObject_s *Player[8];
void NewBuzz(nupad_s *pad, f32 duration, i32 flags);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index, nuvec_s *pos);
void GizObstacle_Unk005b7350(GIZOBSTACLE *obstacle, i32 mode);
void GameAnimSet_SetVisibility(GAMEANIMSET_s *parts, i32 visible);

extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

// from lb1 gameapi/unk_005b6c50.cpp
i32 FUN_005aa840(void) {
    WORLDINFO_s *world = WORLD;
    if (world->giz_obstacle_sys) {
        GIZOBSTACLESYS **sys = &world->giz_obstacle_sys;
        GIZOBSTACLE *ob = (*sys)->obstacles;
        for (i32 i = 0; i < WORLD->giz_obstacle_sys->count; i++, ob++) {
            if ((ob->flags & 2) && (ob->flags & 1) && !(ob->flags & 0x40000) && ob->f74 > 1.0f) {
                if ((player != NULL && NuVecDistSqr(&player->position, &ob->position, NULL) < 2.25f) ||
                    (player2 != NULL && NuVecDistSqr(&player2->position, &ob->position, NULL) < 2.25f)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

i32 FUN_005aa920(void *world_ptr) {
    u32 total = 0;
    GIZOBSTACLESYS_s *sys = ((WORLDINFO_s *)world_ptr)->giz_obstacle_sys;
    if (sys != NULL) {
        GIZOBSTACLE *obstacle = sys->obstacles;
        if (obstacle != NULL) {
            for (i32 i = 0; i < sys->count; i++, obstacle++) {
                total += (u16)obstacle->sba;
            }
        }
    }
    return total;
}

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

// from lb1 gameapi/unk_005b6c50.cpp
void GizmoObstacle_Activate(GIZMO *gizmo, i32 activate) {
    if (gizmo == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    if (activate) {
        if (!(obstacle->flags & 1)) {
            GameAnimSet_JumpToStart(obstacle->parts);
        }
    } else if (obstacle->flags & 1) {
        obstacle->flags |= 0x100000;
        GameAnimSet_SetRepeating(obstacle->parts, 0);
        obstacle->flags &= ~0x100000;
    }
    obstacle->flags &= ~0x400;
    obstacle->active = activate != 0;
    if (activate) {
        obstacle->flags &= ~0x40200;
        GameAnimSet_EvaluateState(obstacle->parts);
    }
}

extern "C" void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle);

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizmoObstacle_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo == NULL) {
        return 0;
    }
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    if (obstacle == NULL) {
        return 0;
    }
    if ((obstacle->flags & 0x200) && (obstacle->parts->state == 2 || obstacle->parts->state == 1)) {
        obstacle->flags = (obstacle->flags & ~0x200) | 1;
    }
    if (obstacle->flags & 0x2000) {
        obstacle->flags = (obstacle->flags & ~0x200) | 1;
    }
    if (query & 1) {
        if (value == ((obstacle->flags >> 9) & 1) && (!(query & 4) || ((obstacle->flags >> 1) & 1) != value)) {
            return 0;
        }
        if (value == 1 && (obstacle->flags & 0x2000)) {
            return 0;
        }
        return 1;
    }
    if (value) {
        obstacle->flags |= 0x100000;
        GameAnimSet_SetRepeating(obstacle->parts, 0);
        GizObstacle_PlayBackwards(obstacle);
        obstacle->flags = (obstacle->flags & ~0x100001) | 0x200;
        return 1;
    }
    obstacle->flags = (obstacle->flags & ~0x200) | 1;
    return 1;
}

extern i16 g_unk00934a2c;

i32 FUN_005aa7a0(void) {
    f32 distance = 0.0f;
    if (g_unk00934a2c == -1) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && (Player[i]->b1fc & 0x80) && ((void **)Player[i]->p50->p0c)[g_unk00934a2c] != NULL &&
            GizObstacle_FindNearest(WORLD->giz_obstacle_sys, &Player[i]->v80, NULL, &distance, 7) != NULL && distance < 2.25f) {
            return 1;
        }
    }
    return 0;
}
