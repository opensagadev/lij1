// legogame/gizforce.cpp: ported from lb1.
#include <new>

#include "lb1/gameapi/addpart_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern f32 g_unk00910c2c;
struct GIZFLOW_s;

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys; // 0x00
};

extern "C" nuvec_s v000;
struct GAMEANIMSET_s;

extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);

extern "C" i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);

i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 force_gizmotype_id;
i32 force_gizmotype_id = -1;

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
struct Unklb1x00487280Player;
extern "C" Unklb1x00487280Player *Player[];

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

struct GameAnimObjectData {
    u16 flags;       // 0x00
    i16 platform_id; // 0x02
    u32 glow_flags;  // 0x04
};

struct GIZFORCE_s {
    char name[0x10];            // 0x00
    nuvec_s v10;                // 0x10
    nuvec_s position;           // 0x1c
    GAMEANIMSET_s *anim_set;    // 0x28
    u32 special2c[3];           // 0x2c, nuhspecial_s
    GameObject_s *using_object; // 0x38
    i32 reset_word;             // 0x3c
    struct GfGroup *group;      // 0x40
    f32 f44;                    // 0x44
    f32 f48;                    // 0x48
    f32 f4c;                    // 0x4c
    f32 f50;                    // 0x50
    f32 f54;                    // 0x54
    f32 animation_speed;        // 0x58
    f32 start_frame;            // 0x5c
    f32 end_frame;              // 0x60
    f32 f64;                    // 0x64
    f32 f68;                    // 0x68
    f32 f6c;                    // 0x6c
    f32 f70;                    // 0x70
    u32 flags74;                // 0x74
    u8 pad78[0x7c - 0x78];
    u8 b7c; // 0x7c
    u8 b7d; // 0x7d
    u8 b7e; // 0x7e
    u8 pad7f;
    i16 room_id;      // 0x80
    i16 sfx_process;  // 0x82
    i16 sfx_complete; // 0x84
    i16 sfx_return;   // 0x86
    i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
    u16 score;        // 0x8a
    u16 s8c;          // 0x8c
    u16 s8e;          // 0x8e
    nuvec_s v90;      // 0x90
    f32 f9c;          // 0x9c

    union {
        u32 flags; // 0xa0

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 flags_lo : 2;
            u32 bit4 : 1;
            u32 in_stack : 1;
            u32 bit6 : 1;
            u32 on_screen : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 flags_17 : 4;
            u32 being_used : 1; // bit 21
        };
    };
};
struct GfForce;

struct GfGroup {
    GfForce *forces[8]; // 0x00
    f32 height;         // 0x20
    u16 flags24;        // 0x24
    u8 count;           // 0x26
    u8 configured;      // 0x27
};

struct GIZFORCESYS_s {
    GIZFORCE_s *forces; // 0x00
    GIZFORCE_s **p4;    // 0x04
    GIZMO_s **p8;       // 0x08
    u16 max;            // 0x0c
    u16 count;          // 0x0e
    u16 count_visible;  // 0x10
    u16 count_hit_test; // 0x12
    void *pool;         // 0x14
    GfGroup groups[8];  // 0x18
};

char *NuSpecialGetName(nuhspecial_s *sp);

#include <string.h>

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/timer_unk.h"

typedef struct GIZFORCEPROGRESS_s {
    u32 a0[4];    // 0x00
    u32 a10[4];   // 0x10
    u32 a20[4];   // 0x20
    u32 a30[4];   // 0x30
    u32 a40[4];   // 0x40
    u32 a50[4];   // 0x50
    u32 a60[4];   // 0x60
    u8 a70[0x40]; // 0x70
} GIZFORCEPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void GameAnimSet_SetVisibility(void *parts, i32 visible);
struct GAMEANIMOBJPOOL_s;
union variptr_u;

extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);

extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

void GizmoFileReadGameAnimSet(GAMEANIMSET_s *set, void *world, void (*fn)(GAMEANIMOBJ_s *, u8), u8 version, char *type_name, char *name);

i32 GizmoBlowupGetNameTableId(char *name);

i32 GizmoFileReadName(char *name);

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(nufpar_s *parser, void *commands);
extern "C" void NuFParPopCom(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

struct Unk00484090Obj {
    u8 pad0[0xb74 - 0x0];
    void *fb90;
};

// from lb1 gameapi/gizdig_unk.cpp
void Unk_00484090(Unk00484090Obj *obj) {
    if (obj->fb90) {
        memset(obj->fb90, 0, 0x630);
    }
}

static GIZFORCE_s *GizForceSFX_force = 0;
static WORLDINFO_s *GizForceSFX_worldinfo = 0;

static GIZFORCE_s *FindForceForSfx(WORLDINFO_s *world, char *name) {
    GIZFORCESYS_s *system = world->giz_force_sys;
    GIZFORCE_s *force;
    i32 i;
    if (system != NULL) {
        force = system->forces;
        for (i = 0; i < system->count; ++i, ++force) {
            GAMEANIMOBJ_s *object;
            if (force->anim_set == NULL) {
                continue;
            }
            for (object = force->anim_set->objects; object != NULL; object = object->next) {
                char *special_name = NuSpecialGetName(&object->special);
                if (special_name != NULL && NuStrICmp(name, special_name) == 0) {
                    return force;
                }
            }
        }
    }
    return NULL;
}

static void GizForceSFX_forcename(NUFPAR *parser) {
    GizForceSFX_force = NULL;
    if (NuFParGetWord(parser) != 0) {
        GizForceSFX_force = FindForceForSfx(GizForceSFX_worldinfo, parser->word_buf);
    }
}

static void GizForceSFX_processsfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->sfx_process == -1) {
        GizForceSFX_force->sfx_process = (i16)GetSfxId(parser->word_buf);
    }
}

static void GizForceSFX_completesfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->sfx_complete == -1) {
        GizForceSFX_force->sfx_complete = (i16)GetSfxId(parser->word_buf);
    }
}

static void GizForceSFX_returnsfx(NUFPAR *parser) {
    if (GizForceSFX_force != NULL && NuFParGetWord(parser) != 0 && GizForceSFX_force->sfx_return == -1) {
        GizForceSFX_force->sfx_return = (i16)GetSfxId(parser->word_buf);
    }
}

static i32 GizForceSFX_load_version = 99999;
static NUFPCOMJMP GizForceSFX_ConfigKeywords[] = {{"forcename", GizForceSFX_forcename},
                                                  {"processsfx", GizForceSFX_processsfx},
                                                  {"completesfx", GizForceSFX_completesfx},
                                                  {"returnsfx", GizForceSFX_returnsfx},
                                                  {NULL, NULL}};

extern "C" void GizForceSFX_Configure(WORLDINFO_s *world, char *config) {
    NUFPAR *parser;
    i32 inside;
    if (GizForceSFX_load_version >= 16 || world == NULL || world->giz_force_sys == NULL || world->giz_force_sys->count == 0) {
        return;
    }
    GizForceSFX_force = NULL;
    GizForceSFX_worldinfo = world;
    parser = NuFParCreateMem("ForceSFX", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    NuFParPushCom(parser, GizForceSFX_ConfigKeywords);
    inside = 0;
    while (NuFParGetLine(parser) != 0) {
        while (NuFParGetWord(parser) != 0) {
            if (inside) {
                if (NuStrICmp(parser->word_buf, "forcesfx_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(parser);
                }
            } else if (NuStrICmp(parser->word_buf, "forcesfx_start") == 0) {
                inside = 1;
            }
        }
    }
    NuFParPopCom(parser);
    NuFParDestroy(parser);
}

// No Mac symbol; strncpy order (dst, src, size) is the one whose caller
// matches (src before dst loads the argument registers the other way round).
static char *GizForceUnk00484410(char *dst, char *src, i32 size) {
    i32 i = 0;
    char *ret = dst;
    if (dst == NULL || src == NULL) {
        return NULL;
    }
    do {
        if (i++ >= size - 1) {
            break;
        }
        char c = *src;
        *dst++ = c;
        src++;
        if (c == '_') {
            break;
        }
    } while (*src != 0);
    return ret;
}

static void GizForceUnk00484460(GIZFORCE_s *force) {
    char name[0x40];
    if (force == NULL) {
        return;
    }
    memset(force->special2c, 0, sizeof(force->special2c));
    if (!(force->flags74 & 0x40)) {
        return;
    }
    for (GAMEANIMOBJ_s *obj = force->anim_set->objects; obj != NULL; obj = obj->next) {
        char *special_name = NuSpecialGetName(&obj->special);
        if (special_name != NULL) {
            memset(name, 0, sizeof(name));
            if (GizForceUnk00484410(name, special_name, sizeof(name))) {
                NuStrCat(name, "b");
                if (NuSpecialFind((nugscn_s *)(*(void **)&obj->special), (nuhspecial_s *)force->special2c, name, 1)) {
                    return;
                }
            }
        }
    }
}

static void edgizforce_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u32 fallback[2];
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        data = (u16 *)fallback;
    }
    if (version > 8) {
        data[0] = EdFileReadShort();
    }
}

i32 GizForces_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    nuvec_s tmp;
    char sfx_name[64];
    char blowup_name[32];
    u8 version = EdFileReadChar();
    GizForceSFX_load_version = version;
    sys->count = EdFileReadShort();
    if (sys->count == 0) {
        return 1;
    }
    GIZFORCE_s *force = sys->forces;
    for (i32 i = 0; i < sys->count; i++, force++) {
        EdFileRead(force->name, 0x10);
        EdFileReadNuVec(&force->v10);
        if (version == 1) {
            EdFileReadNuVec(&tmp);
        }
        force->f44 = EdFileReadFloat();
        if (version >= 8) {
            force->f4c = EdFileReadFloat();
        }
        force->f54 = EdFileReadFloat();
        if (version == 1) {
            EdFileReadNuVec(&tmp);
            EdFileReadShort();
        }
        force->flags74 = EdFileReadInt();
        if (version <= 12) {
            force->flags74 |= 0x800;
        }
        force->b7c = EdFileReadChar();
        if (version >= 11) {
            force->b7d = EdFileReadChar();
            if (version == 11 && force->b7d) {
                force->b7d = 1 << (force->b7d - 1);
            }
        }
        force->b7e = EdFileReadChar();
        if (version == 1) {
            EdFileReadChar();
        }
        GizmoFileReadGameAnimSet(force->anim_set, world, edgizforce_ReadAnimSetData, version, "GizForce", force->name);
        force->start_frame = EdFileReadFloat();
        force->end_frame = EdFileReadFloat();
        if (version >= 6) {
            force->f64 = EdFileReadFloat();
        }
        if (version >= 7) {
            force->f70 = EdFileReadFloat();
        } else {
            force->f70 = 1.0f;
        }
        if (version >= 3) {
            force->f6c = EdFileReadFloat();
        }
        force->s88 = -1;
        if (version >= 4) {
            if (version >= 5) {
                i32 len = EdFileReadChar();
                if (len != 0) {
                    EdFileRead(blowup_name, len);
                    force->s88 = GizmoBlowupGetNameTableId(blowup_name);
                    if (force->s88 != -1) {
                        force->flags |= 0x400;
                    }
                }
            } else {
                force->s88 = EdFileReadShort();
            }
            force->score = EdFileReadShort();
            force->s8c = EdFileReadShort();
            force->s8e = EdFileReadShort();
            EdFileReadNuVec(&force->v90);
        }
        if (version >= 10) {
            force->f9c = EdFileReadFloat();
        } else if (world->area != NULL && (world->area->flags & 1)) {
            force->f9c = 12.0f;
        } else {
            force->f9c = 1.75f;
        }
        force->sfx_process = -1;
        force->sfx_complete = -1;
        force->sfx_return = -1;
        if (version >= 14) {
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_process = GetSfxId(sfx_name);
            }
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_complete = GetSfxId(sfx_name);
            }
            if (GizmoFileReadName(sfx_name)) {
                force->sfx_return = GetSfxId(sfx_name);
            }
        }
        if (version <= 14) {
            force->sfx_process = -1;
            force->sfx_complete = -1;
            force->sfx_return = -1;
        }
        if (force->flags74 & 0x40) {
            GizForceUnk00484460(force);
        }
    }
    return 1;
}

void GizForces_PostLoad(void *world, void *sys_ptr) {
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZFORCE_s *force = sys->forces;
    for (i32 i = 0; i < sys->count; i++, force++) {
        if (force->flags & 0x400) {
            force->s88 = GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, force->s88);
            force->flags &= ~0x400;
        }
    }
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void GizForces_AddLevelSfx(void *, void *data, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZFORCESYS_s *force_sys = static_cast<GIZFORCESYS_s *>(data);
    if (force_sys == NULL) {
        return;
    }
    GIZFORCE_s *force = force_sys->forces;
    for (i32 index = 0; index < force_sys->count; ++index, ++force) {
        if (force->sfx_process != -1) {
            AddLevelSfxFromId(force->sfx_process, sfx_ids, sfx_count, max_sfx);
        }
        if (force->sfx_complete != -1) {
            AddLevelSfxFromId(force->sfx_complete, sfx_ids, sfx_count, max_sfx);
        }
        if (force->sfx_return != -1) {
            AddLevelSfxFromId(force->sfx_return, sfx_ids, sfx_count, max_sfx);
        }
    }
}

// from lb1 legogame/gizactions_unk.cpp
void *GizForces_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZFORCESYS_s));
    sys->max = world->current_level->max_force;
    sys->forces = (GIZFORCE_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZFORCE_s));
    sys->p8 = (GIZMO_s **)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
    sys->p4 = (GIZFORCE_s **)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
    sys->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 8, (u16)world->current_level->max_force_objects);
    for (i32 i = 0; i < sys->max; i++) {
        sys->forces[i].anim_set =
            (GAMEANIMSET_s *)GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool, world->game_anim_sys);
    }
    world->giz_force_sys = sys;
    return sys;
}

void GizForce_SetVisibility(GIZFORCE_s *force, i32 visible) {
    if (force != NULL) {
        GameAnimSet_SetVisibility(force->anim_set, visible);
        force->visible = visible != 0;
    }
}

void GizmoForce_SetVisibility(GIZMO_s *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizForce_SetVisibility((GIZFORCE_s *)gizmo->object, visible);
    }
}

nuvec_s *GizmoForce_GetPos(GIZMO_s *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZFORCE_s *)gizmo->object)->position;
    }
    return NULL;
}

struct Unklb1x00487280Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0xb64 - 0x1fd];
    i32 b64;
    char padb68[4];
    f32 b6c;
    char padb70[0xb82 - 0xb70];
    u8 b82;
};

struct Unk00485020Node {
    Unk00485020Node *next;
    char special[4];
};

struct Unk00485020Inner {
    char pad0[0x24];
    Unk00485020Node *list;
};

struct Unk00485020Obj {
    char pad0[0x28];
    Unk00485020Inner *inner;
};

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);

void GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre, f32 *radius, i32 a, i32 frames, i32 b, i32 c);

static void FUN_00484c90(GIZFORCE_s *force, i32 frames) {
    force->position = force->v10;
    force->f68 = 1.0f;
    GameAnimSet_GetCentreAndRadius(force->anim_set, &force->position, &force->f68, 0, frames, 1, 1);
}

struct GizForceAnimData {
    u8 flags; // 0x00
    u8 pad1;
    i16 platform_id; // 0x02
};

extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

extern "C" i32 FindPlatInst(i32 instance);
struct NUGSCN_s;
struct nuvec_s;

extern "C" i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);

void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

static void ForceResetSingle(WORLDINFO_s *world, GIZFORCE_s *force) {
    force->flags = (force->flags & 0xffe2049f) | 3;
    force->animation_speed = 1.0f;
    force->f48 = 0.0f;
    force->f50 = 0.0f;
    force->reset_word = 0;
    if (force->anim_set == NULL) {
        return;
    }
    for (GAMEANIMOBJ_s *object = force->anim_set->objects; object != NULL; object = object->next) {
        GizForceAnimData *data = (GizForceAnimData *)object->object_data;
        data->platform_id = -1;
        if (world->terrain != NULL && (data->flags & 1) == 0 && NuSpecialExistsFn(&object->special) != 0) {
            data->platform_id = (i16)FindPlatInst(NuSpecialGetInstanceix(&object->special));
            if (data->platform_id != -1) {
                force->flags |= 0x100;
            }
        }
    }
    force->room_id = world->scn140 != NULL ? NuPortalWhichRoom((NUGSCN_s *)world->scn140, &force->v10) : -1;
    GameAnimSet_SetOffset(force->anim_set, &v000);
    FUN_00484c90(force, 2);
    GameAnimSet_EvaluateState(force->anim_set);
}

i32 Cheats_CheckFlags(u32 flags);

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unklb1x0093e24c;

// from lb1 legogame/gizactions_unk.cpp
static f32 ForceUpdateSpeed(GIZFORCE_s *force, GameObject_s *object) {
    f32 target = 1.0f;
    if (force != NULL) {
        target = 1.0f;
        if (object != NULL && (Cheats_CheckFlags(0x400000) != 0 || object->f1278 > 0.0f)) {
            target = 3.0f;
        }
    }
    return SeekValF(force->animation_speed, target, g_unk00910c2c);
}

static void GizForce_PlayForwardsFn(GIZFORCE_s *force) {
    f32 speed;
    if (force != NULL) {
        GameAnimSet_SetRepeating(force->anim_set, 0);
        if (force->animation_speed < 0.0f) {
            speed = force->end_frame * force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        } else {
            speed = force->start_frame * force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        }
    }
}

static void GizForce_PlayBackwardsFn(GIZFORCE_s *force) {
    f32 speed;
    if (force != NULL) {
        GameAnimSet_SetRepeating(force->anim_set, 0);
        if (force->animation_speed < 0.0f) {
            speed = force->start_frame * -force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        } else {
            speed = force->end_frame * -force->animation_speed;
            GameAnimSet_Play(force->anim_set, speed, 0);
        }
    }
}

extern "C" void GizForce_PlayForwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayBackwardsFn(force);
        } else {
            GizForce_PlayForwardsFn(force);
        }
    }
}

// Saga's GizForce_PlayBackwards; named FUN_ for the same reason as 0x487050.
extern "C" void GizForce_PlayBackwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayForwardsFn(force);
        } else {
            GizForce_PlayBackwardsFn(force);
        }
    }
}

static f32 GizForce_GetHeight(Unk00485020Obj *o) {
    if (o != 0 && o->inner != 0) {
        f32 lo = 1e9f;
        f32 hi = -1e9f;
        for (Unk00485020Node *n = o->inner->list; n != 0; n = n->next) {
            nuvec_s mn;
            nuvec_s mx;
            NuSpecialGetBounds(n->special, &mn, &mx);
            if (mn.y < lo) {
                lo = mn.y;
            }
            if (mx.y > hi) {
                hi = mx.y;
            }
        }
        return hi - lo;
    }
    return 0.0f;
}

struct GfForce {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set; // 0x28
    u8 pad2c[0x40 - 0x2c];
    GfGroup *group; // 0x40
    u8 pad44[0xa0 - 0x44];
    u32 flags; // 0xa0
};

static void GizForce_AddToStack(GfForce *force) {
    if ((force->flags & 0x20) == 0 && force->group != 0 && force->group->count < 8) {
        if (force->group->count != 0) {
            GfForce *previous = force->group->forces[force->group->count - 1];
            force->group->height += GizForce_GetHeight((Unk00485020Obj *)previous);
        }
        force->group->forces[force->group->count] = force;
        ++force->group->count;
        force->flags |= 0x20;
    }
}

// from saga-pc legogame/gizforce.cpp; the slot_words view of the group
// aliases the forces array (slot 8 is combined_height).
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

static void ForceGroupPop(GfForce *force) {
    if ((force->flags & 0x20) != 0 && force->group != NULL && force->group->count != 0 &&
        force->group->forces[force->group->count - 1] == force) {
        /* Clears slot COUNT (not COUNT-1). */
        ((u32 *)force->group)[force->group->count] = 0;
        --force->group->count;
        if (force->group->count != 0) {
            GfForce *top = force->group->forces[force->group->count - 1];
            force->group->height -= GizForce_GetHeight((Unk00485020Obj *)top);
        }
        force->flags &= ~0x20;
        GameAnimSet_SetOffset(force->anim_set, &v000);
    }
}

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unk004851f0World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

struct Unk004851f0Player {
    u8 pad0[0x1fc - 0x0];
    u8 flags;
    u8 pad1fd[0xb4c - 0x1fd];
    i32 b64;
    u8 padb50[0xb54 - 0xb50];
    f32 b6c;
    u8 padb58[0xb6a - 0xb58];
    u8 b82;
    u8 padb6b[0xb6c - 0xb6b];
};

// from lb1 legogame/gizactions_unk.cpp
i32 FUN_004851f0() {
    i32 index;
    i32 found = 0;
    if (((Unk004851f0World *)WORLD)->cam == 0 || !(((Unk004851f0World *)WORLD)->cam->flags & 0x40)) {
        index = 0;
        while (!found && index < 2) {
            Unk004851f0Player *object = (Unk004851f0Player *)Player[index];
            if (object != 0 && (object->flags & 0x80) != 0 && object->b6c > 0.0f && object->b64 != 0 && object->b82 == 0) {
                found = 1;
            } else {
                ++index;
            }
        }
        if (found) {
            return 1;
        }
    }
    return 0;
}

void ResetShadowMapRendering(void);

void EnableShadowMapRendering(i32);

void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset, struct numtx_s *matrix);

extern "C" struct numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

int NuSpecialDrawAt(nuhspecial_s *sp, struct numtx_s *mtx);

i32 MatrixReflection(struct numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, struct numtx_s *result);

extern "C" void NuRndrStartReflectionRender(i32 value);

extern "C" void NuRndrEndReflectionRender(void);

extern "C" void GizForces_Draw(void *world_ptr, void *system_ptr, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *system = (GIZFORCESYS_s *)system_ptr;
    GIZFORCE_s *force;
    GAMEANIMOBJ_s *object;
    numtx_s *draw_matrix;
    numtx_s reflection;
    f32 reflection_height;
    i32 index;
    if (system == NULL) {
        return;
    }
    force = system->forces;
    for (index = 0; index < system->count; ++index, ++force) {
        if (!(force->flags & 2) || !(force->flags & 0x80) || (force->room_id >= 0 && world->p2ad8[force->room_id] == 0)) {
            continue;
        }
        ResetShadowMapRendering();
        if (force->flags74 & 4) {
            GameAnimSet_DrawReflection(force->anim_set, 2, force->f6c, NULL);
        }
        if (!(force->flags74 & 0x1000)) {
            EnableShadowMapRendering(0);
        }
        if (!(force->flags74 & 0x40) || !(force->flags & 0x800)) {
            continue;
        }
        object = force->anim_set->objects;
        if (object == NULL) {
            continue;
        }
        draw_matrix = NuSpecialGetDrawMtx(&object->special);
        NuSpecialDrawAt((nuhspecial_s *)force->special2c, draw_matrix);
        if (force->flags74 & 4) {
            reflection_height = force->f6c + draw_matrix->m31;
            if (MatrixReflection(draw_matrix, 2, reflection_height, WORLD->current_level->reflect_y, &reflection)) {
                NuRndrStartReflectionRender(0);
                NuSpecialDrawAt((nuhspecial_s *)force->special2c, &reflection);
                NuRndrEndReflectionRender();
            }
        }
    }
    ResetShadowMapRendering();
}

struct UnkIdData {
    u8 pad0[2];
    u16 id; // 0x02
};

struct UnkIdNode {
    UnkIdNode *next; // 0x00
    u8 pad4[0x24 - 4];
    UnkIdData *data; // 0x24
};

struct UnkIdOwner {
    u8 pad0[0x24];
    UnkIdNode *head; // 0x24
};

struct UnkIdObj {
    u8 pad0[0x28];
    UnkIdOwner *owner; // 0x28
    u8 pad2c[0xa0 - 0x2c];
    u32 flags; // 0xa0
};

struct UnkIdSrc {
    u8 gap0[0x1514 - 0x0];
    u16 id;
};

extern "C" i32 GizForce_StoodOnForce(UnkIdObj *obj, UnkIdSrc *src) {
    if ((obj->flags & 0x100) == 0 || (i16)src->id == -1) {
        return 0;
    }
    for (UnkIdNode *node = obj->owner->head; node != NULL; node = node->next) {
        if (node->data->id == src->id) {
            return 1;
        }
    }
    return 0;
}

extern "C" u16 GizForces_AngleToForce(nuvec_s *position, GIZFORCE_s *force) {
    return NuAtan2D(force->position.x - position->x, force->position.z - position->z);
}

i32 GizForce_AnimComplete(GIZFORCE_s *force) {
    GIZFORCE_s *o = force;
    if (o && o->anim_set) {
        GAMEANIMSET_s *p = o->anim_set;
        if (o->flags & 0x40) {
            if (p->state != 0) {
                return 0;
            }
        } else if (p->state != 2) {
            return 0;
        }
    }
    return 1;
}

i32 GizForce_Complete(GIZFORCE_s *force) {
    GIZFORCE_s *g = force;
    if (g->flags74 & 2) {
        return 0;
    }
    if (g->f4c > 0.0f && !(g->flags & 0x2000)) {
        return 0;
    }
    if ((g->flags74 & 0x40) && !(g->flags & 0x800)) {
        return 0;
    }
    if (g->anim_set == NULL) {
        return 1;
    }
    if (g->flags & 0x40) {
        if (g->anim_set->state != 0) {
            return 0;
        }
    } else if (g->anim_set->state != 2) {
        return 0;
    }
    return 1;
}

extern "C" i32 GizForce_GameObjUsingForce(GameObject_s *o_, GIZFORCE_s *p_) {
    GameObject_s *o = o_;
    GIZFORCE_s *p = p_;
    if (p != 0 && o != 0 && o->b9db == 8 && o->gizforce_target == p) {
        return 1;
    }
    return 0;
}

extern "C" f32 FRAMETIME;

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void GameAnimSet_SetVisibility(GAMEANIMSET_s *set, i32 visibility);

struct GizForceThrower {
    u8 pad0[0x1180 - 0x0];
    GameObject_s *force_throw_target; // 0x1180
};

extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void PlaySfx(char *name, nuvec_s *position);
extern AddPartParams Default_ADDPART;
void Jump_CalcLaunchVel(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);
void PartCollide_3D(PART_s *part);
void PartKill_ForceThrow(PART_s *part, i32 reason);
PART_s *AddPart(AddPartParams *params);

extern "C" PART_s *GizForce_Throw(GameObject_s *object, GIZFORCE_s *force, f32 speed, f32 gravity, i32 unused) {
    nuhspecial_s *special = &force->anim_set->objects->special;
    numtx_s *matrix = NuSpecialGetMtx(special);
    if (object == NULL || ((GizForceThrower *)object)->force_throw_target == NULL) {
        return NULL;
    }
    nuvec_s velocity;
    Jump_CalcLaunchVel(&velocity, (nuvec_s *)&matrix->m30, &((GizForceThrower *)object)->force_throw_target->v80, &v000, speed, gravity);
    AddPartParams params = Default_ADDPART;
    params.start_radius = params.end_radius = 0.15f;
    params.gravity = gravity;
    params.time_step = FRAMETIME;
    params.matrix = matrix;
    params.velocity = &velocity;
    params.special = special;
    params.flags = 0xc39b;
    params.owner = object;
    params.hostility_group = object->b259;
    params.collision_fn = PartCollide_3D;
    params.kill_fn = PartKill_ForceThrow;
    PART_s *part = AddPart(&params);
    NewRumble(object->p112c->pad, 0.5f, 0);
    PlaySfx("JForcePush", &object->v80);
    GameAnimSet_SetVisibility(force->anim_set, 0);
    force->flags |= 0x10000;
    return part;
}

i32 GizForces_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_force;
    }
    return 0;
}

extern "C" void GizForces_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->forces[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->forces[i]);
        }
    }
}

char *GizmoForce_GetGizmoName(GIZMO_s *gizmo) {
    return gizmo != NULL ? ((GIZFORCE_s *)gizmo->object)->name : NULL;
}

i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 force_read) {
    GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
    if (((!(force->flags & 2) && force->s88 == -1) || !(force->flags & 1)) && force_read == 0) {
        return 0;
    }
    switch (output) {
        case 0:
            if (force->anim_set != NULL && force->anim_set->state == 2) {
                return 1;
            }
            break;
        case 1:
            if (force->anim_set != NULL && force->anim_set->state != 0) {
                return 1;
            }
            break;
        case 2:
            if (force->anim_set != NULL && force->anim_set->state == 0) {
                return 1;
            }
            break;
        case 3:
            if (force->group != NULL && (force->group->flags24 & 2)) {
                return 1;
            }
            break;
        case 4:
            if (force->group != NULL && (force->group->flags24 & 4)) {
                return 1;
            }
            break;
        case 5:
            if (force->flags & 0x10000) {
                return 1;
            }
            break;
        case 6:
            return GizForce_Complete(force);
        case 7:
            if (force->flags & 0x200000) {
                return 1;
            }
            break;
    }
    return 0;
}

char *GizmoForce_GetOutputName(GIZMO_s *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "AtStart";
        case 3:
            return "StackComplete";
        case 4:
            return "StackCompleteInOrder";
        case 5:
            return "Destroyed/Thrown";
        case 6:
            return "Complete";
        case 7:
            return "BeingUsed";
    }
    return NULL;
}

i32 GizmoForce_GetNumOutputs(GIZMO_s *gizmo) {
    return 8;
}

void *GizForces_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFORCEPROGRESS));
}

void GizForces_ClearProgress(void *world, void *progress_ptr) {
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->a0, 0xff, sizeof(progress->a0));
        memset(progress->a10, 0xff, sizeof(progress->a10));
        memset(progress->a20, 0, sizeof(progress->a20));
        memset(progress->a30, 0, sizeof(progress->a30));
        memset(progress->a40, 0, sizeof(progress->a40));
        memset(progress->a50, 0, sizeof(progress->a50));
        memset(progress->a60, 0, sizeof(progress->a60));
        memset(progress->a70, -1, sizeof(progress->a70));
    }
}

void GizForces_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    GIZFORCE_s *record;
    GfGroup *group;
    i32 index;
    i32 g;
    i32 slot;
    i32 word;
    u32 bit;
    GizForces_ClearProgress(world, progress);
    if (progress == NULL) {
        return;
    }
    record = sys->forces;
    for (index = 0; index < sys->count; ++index, ++record) {
        if (index >= 128) {
            break;
        }
        word = index / 32;
        bit = 1u << (index & 31);
        if (!record->visible) {
            progress->a10[word] &= ~bit;
        }
        if (!record->active) {
            progress->a0[word] &= ~bit;
        }
        if (record->bit9) {
            progress->a20[word] |= bit;
        }
        if (record->bit11) {
            progress->a30[word] |= bit;
        }
        if (record->bit14) {
            progress->a40[word] |= bit;
        }
        if (record->bit15) {
            progress->a50[word] |= bit;
        }
        if (record->bit16) {
            progress->a60[word] |= bit;
        }
    }
    for (g = 0; g < 8; ++g) {
        group = &sys->groups[g];
        for (slot = 0; slot < 8; ++slot) {
            if (slot < group->count) {
                progress->a70[g * 8 + slot] = (u8)((GIZFORCE_s *)group->forces[slot] - sys->forces);
            } else {
                progress->a70[g * 8 + slot] = 0xff;
            }
        }
    }
}

extern "C" i32 force_gizmotype_id;

struct Unklb1x_487_ca0Pad {
    nupad_s *pad;
};

struct Unklb1x_487_ca0Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0x1114 - 0x1fd];
    Unklb1x_487_ca0Pad *pads;
};

extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

static i32 GizUnk00485c10(GIZFORCE_s *force, WORLDINFO_s *world, i32 player_index) {
    u32 flags = force->flags;
    u32 config;
    GAMEANIMOBJ_s *animation;
    Unklb1x_487_ca0Player *player;
    nuvec_s *position;
    if ((flags & 2) == 0 || (flags & 1) == 0 || (flags & 0x10000) != 0) {
        return 0;
    }
    config = force->flags74;
    if ((config & 0x100) != 0) {
        force->flags = flags | 0x8000;
        if (player_index != -1) {
            player = (Unklb1x_487_ca0Player *)Player[player_index];
            if ((player->flags & 0x80) != 0) {
                NewBuzz(player->pads->pad, 0.1f, 0);
            }
        }
        return 1;
    } else if ((config & 0x200) != 0) {
        if (force->s88 != -1) {
            if ((config & 0x20) != 0) {
                if (force->anim_set != NULL) {
                    animation = force->anim_set->objects;
                    while (animation != NULL) {
                        position = NuSpecialGetDrawPos(&animation->special);
                        if (position != NULL) {
                            GizmoBlowUpTypeBlowUp(world, force->s88, position);
                        }
                        animation = animation->next;
                    }
                }
            } else {
                GizmoBlowUpTypeBlowUp(world, force->s88, &force->position);
            }
        }
        GameAnimSet_JumpToEnd(force->anim_set);
        FUN_00484c90(force, 2);
        GameAnimSet_SetVisibility(force->anim_set, 0);
        force->flags |= 0x10000;
        if (player_index != -1) {
            player = (Unklb1x_487_ca0Player *)Player[player_index];
            if ((player->flags & 0x80) != 0) {
                NewBuzz(player->pads->pad, 0.1f, 0);
            }
        }
        return 1;
    }
    return 0;
}

struct GizForceBoltOwner {
    u8 pad0[0x24c];
    i8 player_index; // 0x24c
};

struct GizForceBolt {
    u8 pad0[4];
    GizForceBoltOwner *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0x100 - 0xb8];
    u16 hit_platform; // 0x100
    u8 pad102[0x107 - 0x102];
    u8 type_id; // 0x107
};

struct GizForceHitSys {
    u8 pad0[8];
    GIZMO_s **gizmos; // 0x08
    u8 padc[0x12 - 0xc];
    u16 count; // 0x12
};

struct GizForceBoltSys {
    u8 pad0[0x8 - 0x0];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points, i32 a);
};

extern GizForceBoltSys *BoltSys;
struct BoltTypeKw_s;
struct BTWorld_s;
struct BOLT_s;

typedef nuvec_s NUVEC;

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt);

i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b);

void GameCam_HitJudder(void);

struct bolt_s;

void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *hit_flags);

struct GizForceBoltType {
    u8 pad0[0x60];
    u64 flags; // 0x60
};

struct GizForceSetRef {
    u8 pad0[0x10];
    GizForceHitSys *sys; // 0x10
};

extern "C" nuvec_s v001;

static i32 GizForces_BoltHitPlatAll(WORLDINFO_s *world, GizForceHitSys *sys, GizForceBolt *bolt, u8 *hit_flags) {
    if (sys != NULL) {
        i32 count = sys->count;
        for (i32 index = 0; index < count; ++index) {
            GIZFORCE_s *force = (GIZFORCE_s *)sys->gizmos[index]->object;
            if (!(force->flags & 2) || !(force->flags & 1) || !(force->flags & 0x100) || (force->flags & 0x10000)) {
                continue;
            }
            GAMEANIMOBJ_s *animation = force->anim_set->objects;
            while (animation != NULL) {
                if (((GameAnimObjectData *)animation->object_data)->platform_id == (i16)bolt->hit_platform) {
                    BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
                    GizUnk00485c10(force, world, bolt->owner != NULL ? bolt->owner->player_index : -1);
                    return 1;
                }
                animation = animation->next;
            }
        }
    }
    return 0;
}

i32 GizUnk00487ca0(GIZFORCE_s *force, WORLDINFO_s *world, i32 player_index);

// from lb1 legogame/gizactions_unk.cpp
GIZFORCE_s *GizForces_FindForce(WORLDINFO_s *world, char *name) {
    GIZMO_s *gizmo = GizmoFindByName(world->gizmoSys2b0c, force_gizmotype_id, name);
    if (gizmo != NULL) {
        return (GIZFORCE_s *)gizmo->object;
    }
    return NULL;
}

struct Unk5b9aaItem {
    u8 pad0[0x8a - 0x0];
    u16 v;
    u8 pad8c[0xa4 - 0x8c];
};

struct Unk5b9aaList {
    Unk5b9aaItem *items;
    u8 pad4[0xe - 0x4];
    u16 count;
    u8 pad10[0x12 - 0x10];
};

struct Unk5b9aaObj {
    u8 pad0[0x4788 - 0x0];
    Unk5b9aaList *list;
};

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizForce_TotalScore(Unk5b9aaObj *obj) {
    i32 total = 0;
    Unk5b9aaList *list = obj->list;
    if (list != 0) {
        Unk5b9aaItem *it = list->items;
        if (it != 0) {
            i32 n = list->count;
            if (n > 0) {
                do {
                    total += it->v;
                    it++;
                    n--;
                } while (n != 0);
            }
        }
    }
    return total;
}

extern f32 g_unk009c31e0;
extern u16 g_unk009c3214;
extern f32 g_unk009c3314;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;

GIZMO_s *GizForces_GetBestBoltTarget(GizForceSetRef *set, f32 *result_distance, nuvec_s *result_position, nuvec_s *result_velocity,
                                     GameObject_s *object_ptr, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                     i32 directional, i32 planar, i32 bolt_id) {
    GizForceBoltType *type = (GizForceBoltType *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
    f32 near_dist2 = g_unk009c31e0;
    u16 near_angle = g_unk009c3214;
    f32 mid_dist2 = g_unk009c3314;
    u16 mid_angle = g_unk009c30ec;
    u16 far_angle = g_unk009c30f0;
    GizForceHitSys *system;
    nuvec_s aim;
    nuvec_s min;
    nuvec_s max;
    f32 nearest_distance;
    GameObject_s *object;
    nuvec_s *best_position;
    nuvec_s *previous_position;
    GIZMO_s *best;
    GIZMO_s *previous;
    i32 i;
    if (set && set->sys && type) {
        nearest_distance = 1.0e9f;
        best = NULL;
        previous = NULL;
        previous_position = NULL;
        best_position = NULL;
        aim = *direction;
        min.x = position->x - radius;
        min.z = position->z - radius;
        max.x = position->x + radius;
        max.z = position->z + radius;
        if (directional && (type->flags & 0x20000)) {
            aim.y = 0.0f;
            NuVecNorm(&aim, &aim);
        }
        system = set->sys;
        object = object_ptr;
        for (i = 0; i < system->count; ++i) {
            GIZMO_s *gizmo = system->gizmos[i];
            GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
            nuvec_s *target;
            nuvec_s delta;
            f32 distance;
            f32 dot;
            u16 angle;
            if (!(force->flags & 2) || !(force->flags & 1) || (force->flags & 0x10000)) {
                continue;
            }
            target = &force->position;
            if (force->position.x < min.x || force->position.x > max.x || force->position.z < min.z || force->position.z > max.z) {
                continue;
            }
            distance = !planar ? NuVecDistSqr(target, position, &delta) : NuVecXZDistSqr(target, position, &delta);
            if (!(distance < range_squared)) {
                continue;
            }
            if (!directional) {
                NuVecRotateY(&aim, &v001, NuAtan2D(force->position.x - position->x, force->position.z - position->z));
            }
            if (type->flags & 0x20000) {
                delta.y = 0.0f;
            }
            NuVecNorm(&delta, &delta);
            dot = NuVecDot(&delta, &aim);
            if (distance < near_dist2 && directional) {
                angle = near_angle;
            } else if (mid_dist2 > distance) {
                angle = mid_angle;
            } else {
                angle = far_angle;
            }
            if (!(dot > NuSinApprox(angle + 0x4000))) {
                continue;
            }
            if (distance < nearest_distance) {
                if (object && gizmo == *(GIZMO_s **)((u8 *)object + 0x1138)) {
                    previous = gizmo;
                    previous_position = target;
                } else {
                    nearest_distance = distance;
                    best = gizmo;
                    best_position = target;
                }
            }
        }
        if (best) {
            *result_position = *best_position;
            *result_distance = nearest_distance;
            result_velocity->x = 0.0f;
            result_velocity->y = 0.0f;
            result_velocity->z = 0.0f;
            return best;
        }
        if (previous) {
            *result_position = *previous_position;
            *result_distance = 1.0e9f;
            result_velocity->x = 0.0f;
            result_velocity->y = 0.0f;
            result_velocity->z = 0.0f;
            return previous;
        }
    }
    return NULL;
}

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};

i32 Player_HasDoubleBoltDamage_FromBolt(GizForceBolt *bolt);

// from lb1 batman/gizactions_unk.cpp
i32 GizForces_BoltHit(WORLDINFO_s *world, GizForceHitSys *sys, GameObject_s *object, nuvec_s *points, i32 point_count, f32 radius,
                      nuvec_s *minimum, nuvec_s *maximum, GizForceBolt *bolt, i32 hit_type, u8 *hit_flags) {
    GIZFORCE_s *best = NULL;
    f32 best_distance = 1000000000.0f;
    if (sys != NULL) {
        for (i32 index = 0; index < sys->count; ++index) {
            GIZFORCE_s *force = (GIZFORCE_s *)sys->gizmos[index]->object;
            if (!(force->flags & 2) || !(force->flags & 1) || (force->flags & 0x10000)) {
                continue;
            }
            // The z bound is read through the gizmo, not `force`: it fixes the
            // operand order of the next addition.
            if (maximum->x < force->position.x - force->f68 || minimum->x > force->position.x + force->f68 ||
                maximum->z < ((GIZFORCE_s *)sys->gizmos[index]->object)->position.z - force->f68 ||
                minimum->z > force->position.z + force->f68 || maximum->y < force->position.y - force->f68 ||
                minimum->y > force->position.y + force->f68) {
                continue;
            }
            for (i32 point = point_count - 1; point >= 0; --point) {
                if (SphereSphereOverlap(&force->position, force->f68, &points[point], radius) != 0) {
                    nuvec_s *origin = object != NULL ? &object->v80 : &points[point];
                    f32 distance = NuVecDistSqr(origin, &force->position, NULL);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = force;
                    }
                    break;
                }
            }
        }
    }
    if (best != NULL) {
        if (hit_type != 2 && hit_type != 7 && bolt != NULL) {
            BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD);
            Player_HasDoubleBoltDamage_FromBolt(bolt);
        }
        BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
        if (GizUnk00485c10(best, world, bolt->owner != NULL ? bolt->owner->player_index : -1)) {
            if (object != NULL) {
                NewRumble((nupad_s *)((struct GAMEPAD_s *)object->p112c)->bound_pad, 0.4f, 0);
                GameCam_HitJudder();
            }
        } else {
            nuvec_s normal;
            NuVecSub(&normal, &best->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            GameAudio_PlaySfx(0x32, &bolt->position, 0, 0);
            Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
        }
        if (BoltSys->stop_targeting != NULL) {
            ((void (*)(GameObject_s *, nuvec_s *))BoltSys->stop_targeting)(object, points);
        }
        return 1;
    }
    return 0;
}

i32 GizForces_BoltHit(WORLDINFO_s *world, GizForceHitSys *sys, GameObject_s *object, nuvec_s *points, i32 point_count, f32 radius,
                      nuvec_s *minimum, nuvec_s *maximum, GizForceBolt *bolt, i32 hit_type, u8 *hit_flags);

f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre, f32 *radius, f32 *radius_xz, i32 frame_selection,
                                   i32 include_animated, i32 include_static);

static void GizmoForce_Activate(GIZMO_s *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
    if (active != 0 && !(force->flags & 1)) {
        GameAnimSet_JumpToStart(force->anim_set);
    }
    force->active = active != 0;
    if (active != 0) {
        force->f48 = 0.0f;
        force->f50 = 0.0f;
        force->flags &= 0xfffeffaf;
        if (force->flags74 & 8) {
            force->flags &= ~0x200;
        }
        force->flags &= 0xffff87ff;
        GameAnimSet_EvaluateState(force->anim_set);
        force->position = force->v10;
        force->f68 = 1.0f;
        GameAnimSet_GetCentreAndRadius(force->anim_set, &force->position, &force->f68, NULL, 2, 1, 1);
    }
}

static i32 GizmoForce_ActivateRev(GIZMO_s *gizmo, i32 reverse, i32 mode) {
    if (gizmo == NULL) {
        return 0;
    }
    GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
    if (force == NULL) {
        return 0;
    }
    if (mode & 1) {
        return reverse != ((force->flags >> 4) & 1);
    }
    if (reverse != 0) {
        GizForce_PlayBackwards(force);
        force->flags = (force->flags & ~1) | 0x10;
    } else {
        GizForce_PlayForwards(force);
        force->flags = (force->flags & ~0x10) | 1;
    }
    return 1;
}

void GizForces_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZFORCESYS_s *sys = (GIZFORCESYS_s *)sys_ptr;
    GIZFORCEPROGRESS *progress = (GIZFORCEPROGRESS *)progress_ptr;
    memset(sys->groups, 0, sizeof(sys->groups));
    GIZFORCE_s *force = sys->forces;
    i32 index;
    nuvec_s offset;
    for (index = 0; index < sys->count; ++index, ++force) {
        ForceResetSingle(world, force);
        if (progress != NULL && index < 128) {
            i32 word = index / 32;
            u32 bit = 1 << (index & 31);
            force->visible = (progress->a10[word] & bit) != 0;
            force->active = (progress->a0[word] & bit) != 0;
            force->bit9 = (progress->a20[word] & bit) != 0;
            force->bit11 = (progress->a30[word] & bit) != 0;
            force->bit14 = (progress->a40[word] & bit) != 0;
            force->bit15 = (progress->a50[word] & bit) != 0;
            force->bit16 = (progress->a60[word] & bit) != 0;
        }
        if ((i8)force->b7c >= 0 && (i8)force->b7c < 8) {
            force->group = &sys->groups[(i8)force->b7c];
            ++force->group->configured;
        } else {
            force->group = NULL;
        }
    }
    if (progress != NULL) {
        for (i32 group_index = 0; group_index < 8; ++group_index) {
            for (i32 member = 0; member < 8; ++member) {
                u8 force_index = progress->a70[group_index * 8 + member];
                if (force_index >= sys->count) {
                    continue;
                }
                force = sys->forces + force_index;
                GizForce_AddToStack((GfForce *)force);
                if (force->flags & 0x20) {
                    offset.x = 0.0f;
                    offset.y = GameAnimSet_GetCompletionRatio(force->anim_set) * force->group->height;
                    offset.z = 0.0f;
                    GameAnimSet_SetOffset(force->anim_set, &offset);
                    FUN_00484c90(force, 2);
                }
            }
        }
    }
}

struct GizForceDebrisSys {
    u8 pad0[8];

    struct {
        i32 effect; // 0x00
        u8 pad4[0x14 - 4];
    } *entries; // 0x08
};

extern "C" nuvec_s v010;

extern "C" i32 qrand(void);

extern "C" i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);

f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);

extern "C" i32 IsSfxLooping(i32 id);

void AddShoveObject(nuhspecial_s *special, i16 platform_id);

i32 ReleaseHearts(void);

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

void FUN_00669ec0(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  numtx_s *particle_orientation);

// from saga-pc legogame/gizforce.cpp
static void GizForces_Update(void *world_pointer, void *system_pointer, f32 unused_time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
    GIZFORCESYS_s *system = (GIZFORCESYS_s *)system_pointer;
    nuvec_s offset;
    nuvec_s particle_offset;
    nuvec_s direction;
    nuvec_s position;
    nuvec_s centre;
    f32 radius;
    u16 angle;
    GIZMOSET *set;
    GIZMO_s *gizmo;
    i32 index;
    i32 group_index;
    if (world == NULL || system == NULL) {
        return;
    }
    GIZMOSYS_s *gizmo_sys = world->gizmoSys2b0c;
    if (gizmo_sys == NULL || gizmo_sys->sets == NULL) {
        return;
    }
    for (group_index = 0; group_index < 8; ++group_index) {
        system->groups[group_index].flags24 &= ~0x1;
    }
    system->count_visible = 0;
    system->count_hit_test = 0;
    set = &gizmo_sys->sets[force_gizmotype_id];
    gizmo = set->gizmos;
    for (index = 0; index < set->count; ++index, ++gizmo) {
        GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
        GameObject_s *user;
        i32 was_moving;
        i32 still_rising;
        i32 playing_forwards;
        i32 updating_animation;
        i32 started_shaking;
        GAMEANIMOBJ_s *object;
        GfGroup *group;
        if (force->using_object != NULL && force->group != NULL && !force->in_stack && (force->group->flags24 & 0x1) != 0 &&
            force->using_object->b9db == 8) {
            force->using_object->b9db = -1;
            force->using_object->gizforce_target = NULL;
            force->using_object = NULL;
        }
        user = force->using_object;
        force->using_object = NULL;
        started_shaking = 0;
        playing_forwards = 0;
        updating_animation = 0;
        force->being_used = user != NULL;
        was_moving = force->anim_set->stopped;
        force->flags &= ~0x80;
        if ((force->flags & 0x1000) != 0 && force->f50 == 0.0f) {
            offset.x = 0.0f;
            if (!force->in_stack) {
                offset.y = 0.0f;
            } else {
                offset.y = GameAnimSet_GetCompletionRatio(force->anim_set) * force->group->height;
            }
            offset.z = 0.0f;
            GameAnimSet_SetOffset(force->anim_set, &offset);
            force->flags &= ~0x1000;
        }
        if ((force->flags & 0x2) == 0 || (force->flags & 0x1) == 0 || force->anim_set == NULL || (force->flags & 0x10) != 0 ||
            (force->flags & 0x10000) != 0) {
            continue;
        }
        if (NuCameraClipTestSphere(&force->position, force->f68, &numtx_identity) == 0) {
            system->p4[system->count_visible++] = force;
            force->flags |= 0x80;
        }
        still_rising = user == NULL && force->f64 > 1.0f && (force->flags74 & 2) == 0 && force->group == NULL &&
                       GameAnimSet_GetCurrentFrame(force->anim_set) > force->f64 && !GizForce_AnimComplete(force);
        force->animation_speed = ForceUpdateSpeed(force, user);
        if (user == NULL && !still_rising && (force->flags & 0x8000) == 0) {
            force->f50 = 0.0f;
            if (GizForce_AnimComplete(force)) {
                if (!force->in_stack && ((force->flags74 & 2) != 0 || force->f48 > 0.0f)) {
                    f32 remaining = (f64)force->f48 - FRAMETIME;
                    force->f48 = remaining;
                    if (remaining <= 0.0f) {
                        force->f48 = 0.0f;
                    }
                    if (force->f48 == 0.0f) {
                        if ((force->flags74 & 0x40) != 0 && (force->flags & 0x800) != 0) {
                            GameAnimSet_SetVisibility(force->anim_set, 1);
                            force->flags &= ~0x800;
                        }
                        GizForce_PlayBackwards(force);
                        force->flags &= ~0x2000;
                    }
                }
            } else {
                GizForce_PlayBackwards(force);
            }
        } else {
            force->flags &= ~0x4000;
            playing_forwards = 1;
            GizForce_PlayForwards(force);
            if ((force->flags & 0x40) != 0) {
                force->f48 = 0.0f;
                force->f50 = 0.0f;
            } else {
                force->f48 = force->f44;
                if (force->f4c > 0.0f && (force->flags & 0x2000) == 0 && force->anim_set->state == 2) {
                    if (force->f50 == 0.0f) {
                        started_shaking = 1;
                    }
                    force->f50 += FRAMETIME;
                    if (force->f50 >= force->f4c) {
                        force->flags |= 0x2000;
                        force->f50 = 0.0f;
                    }
                } else {
                    force->f50 = 0.0f;
                }
                if ((force->flags74 & 0x40) != 0 && (force->flags & 0x800) == 0 && GizForce_AnimComplete(force) &&
                    (force->f4c == 0.0f || (force->flags & 0x2000) != 0)) {
                    GameAnimSet_SetVisibility(force->anim_set, 0);
                    force->flags |= 0x800;
                }
            }
        }
        if (force->f50 > 0.0f) {
            offset.x = (f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.05f - (f64)0.025f;
            offset.y = force->in_stack ? GameAnimSet_GetCompletionRatio(force->anim_set) * force->group->height : 0.0f;
            offset.y = (f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.05f - (f64)0.025f + offset.y;
            offset.z = (f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.05f - (f64)0.025f;
            GameAnimSet_SetOffset(force->anim_set, &offset);
            force->flags |= 0x1000;
            if (force->sfx_process != -1) {
                if (started_shaking || IsSfxLooping(force->sfx_process)) {
                    GameAudio_PlaySfxById(force->sfx_process, &force->position, 0, 0);
                }
            } else {
                PlaySfx("LegShakeL", &force->position);
            }
        }
        if (force->anim_set->playing || was_moving || force->anim_set->in_active_list) {
            updating_animation = 1;
            if (force->group != NULL) {
                if (!force->in_stack) {
                    GizForce_AddToStack((GfForce *)force);
                }
                if (force->in_stack) {
                    force->group->flags24 |= 0x1;
                    offset.x = 0.0f;
                    offset.y = GameAnimSet_GetCompletionRatio(force->anim_set) * force->group->height;
                    offset.z = 0.0f;
                    GameAnimSet_SetOffset(force->anim_set, &offset);
                }
            }
            FUN_00484c90(force, 2);
            if (was_moving) {
                if (GizForce_AnimComplete(force)) {
                    if (force->sfx_complete != -1) {
                        GameAudio_PlaySfxById(force->sfx_complete, &force->position, 0, 0);
                    }
                } else if (force->anim_set->state != 4 && force->sfx_return != -1) {
                    GameAudio_PlaySfxById(force->sfx_return, &force->position, 0, 0);
                }
            } else if ((force->anim_set->playing || force->anim_set->in_active_list) && force->f50 == 0.0f && playing_forwards) {
                if (force->sfx_process != -1) {
                    if (force->anim_set->state == 0 || IsSfxLooping(force->sfx_process)) {
                        GameAudio_PlaySfxById(force->sfx_process, &force->position, 0, 0);
                    }
                } else {
                    PlaySfx("LegoForm", &force->position);
                }
            }
            if ((force->flags74 & 0x2000) == 0) {
                for (object = force->anim_set->objects; object != NULL; object = object->next) {
                    GameAnimObjectData *data = (GameAnimObjectData *)object->object_data;
                    if ((data->flags & 2) == 0 && data->platform_id != -1) {
                        AddShoveObject(&object->special, data->platform_id);
                    }
                }
            }
        }
        if (force->anim_set->state == 2) {
            if (force->in_stack) {
                if (GizForce_Complete(force) && user == NULL) {
                    force->flags |= 0x40;
                }
            } else if (!(force->f4c > 0.0f && (force->flags & 0x2000) == 0) &&
                       !((force->flags74 & 0x40) != 0 && (force->flags & 0x800) == 0) &&
                       (force->anim_set->animated_count != 0 || force->f4c > 0.0f || (force->flags74 & 0x40) != 0) &&
                       (force->flags & 0x4000) == 0) {
                if (force->s88 != -1) {
                    if ((force->flags74 & 0x20) != 0) {
                        if (force->anim_set != NULL) {
                            for (object = force->anim_set->objects; object != NULL; object = object->next) {
                                nuvec_s *position = NuSpecialGetDrawPos(&object->special);
                                if (position != NULL) {
                                    GizmoBlowUpTypeBlowUp(world, force->s88, position);
                                }
                            }
                        }
                    } else {
                        GizmoBlowUpTypeBlowUp(world, force->s88, &force->position);
                    }
                    GameAnimSet_SetVisibility(force->anim_set, 0);
                    force->flags |= 0x10000;
                }
                if (force->score != 0 && (force->flags & 0x200) == 0) {
                    i32 hearts = ReleaseHearts();
                    NuVecAdd(&position, &force->position, &force->v90);
                    NuVecRotateX(&direction, &v010, force->s8c);
                    NuVecRotateY(&direction, &direction, force->s8e);
                    AddPickups(force->score, hearts, 0, 0, &position, &direction, 2.0f, -1, force->f9c, 2000000.0f, NULL, 1, 0);
                    force->flags |= 0x200;
                }
                force->flags |= 0x4000;
            }
        } else if (!updating_animation && force->anim_set->state == 0 && force->in_stack) {
            ForceGroupPop((GfForce *)force);
            force->flags &= ~0x40;
        }
        group = force->group;
        if (group != NULL) {
            if (force->anim_set->state == 2) {
                if (was_moving && group->configured == group->count) {
                    group->flags24 |= 0x2;
                    force->group->flags24 |= 0x4;
                    group = force->group;
                    for (group_index = 0; group_index < force->group->configured; ++group_index) {
                        const i8 mask = (i8)((GIZFORCE_s *)force->group->forces[group_index])->b7d;
                        if (mask != 0 && (mask & (1 << group_index)) == 0) {
                            group->flags24 &= ~0x4;
                            break;
                        }
                    }
                }
            } else {
                group->flags24 &= ~0x2;
                force->group->flags24 &= ~0x4;
            }
        }
        if ((force->flags & 0x8000) != 0 && GizForce_Complete(force)) {
            force->flags &= ~0x8000;
        }
        if (!force->bit16 && (force->flags74 & 0x300) != 0) {
            system->p8[system->count_hit_test++] = gizmo;
        }
        if ((force->flags & 0x80) && !GizForce_Complete(force)) {
            if ((force->flags74 & 0x400) != 0) {
                for (object = force->anim_set->objects; object != NULL; object = object->next) {
                    GameAnimObjectData *data = (GameAnimObjectData *)object->object_data;
                    if ((data->glow_flags & 0x1) != 0 || !NuSpecialExistsFn(&object->special)) {
                        continue;
                    }
                    radius = 0.0f;
                    NuSpecialGetRadius(&object->special, &centre, &radius);
                    radius = (f64)force->f70 * (f64)1.2f * radius;
                    numtx_s *mtx = NuSpecialGetDrawMtx(&object->special);
                    FUN_00669ec0(&centre, &centre, mtx);
                    particle_offset.x = 0.0f;
                    if (radius == 0.0f) {
                        particle_offset.y = 0.0f;
                    } else {
                        particle_offset.y = (f64)qrand() / (65535.0 / ((f64)radius * 0.5) + 1.0);
                    }
                    particle_offset.z = 0.0f;
                    NuVecRotateZ(&particle_offset, &particle_offset, qrand());
                    angle = qrand();
                    NuVecRotateY(&particle_offset, &particle_offset, angle);
                    NuVecAdd(&centre, &centre, &particle_offset);
                    if ((force->flags74 & 0x10) != 0) {
                        if ((force->flags & 0x20000) == 0) {
                            AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[113].effect, &centre,
                                                              (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                        }
                    } else if ((force->flags & 0x20000) == 0) {
                        AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[112].effect, &centre,
                                                          (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                    }
                }
            } else if ((force->flags & 0x20000) == 0) {
                radius = 0.0f;
                GameAnimSet_GetCentreAndRadius(force->anim_set, &centre, &radius, NULL, 2, 1, 1);
                radius = (f64)force->f70 * (f64)1.2f * radius;
                particle_offset.x = 0.0f;
                if (radius == 0.0f) {
                    particle_offset.y = 0.0f;
                } else {
                    particle_offset.y = (f64)qrand() / (65535.0 / ((f64)radius * 0.5) + 1.0);
                }
                particle_offset.z = 0.0f;
                NuVecRotateZ(&particle_offset, &particle_offset, qrand());
                angle = qrand();
                NuVecRotateY(&particle_offset, &particle_offset, angle);
                NuVecAdd(&centre, &centre, &particle_offset);
                if ((force->flags74 & 0x10) != 0) {
                    AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[113].effect, &centre,
                                                      (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                } else {
                    AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[112].effect, &centre,
                                                      (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                }
            }
        }
        force->flags &= ~0x20000;
        if ((force->flags74 & 0x400) != 0) {
            for (object = force->anim_set->objects; object != NULL; object = object->next) {
                ((GameAnimObjectData *)object->object_data)->glow_flags &= ~0x1;
            }
        }
    }
}

struct Unk489c60CharData {
    u8 pad0[4];
    u8 flags; // 0x04
};

struct Unk489c60Los {
    u32 clear_bits[12]; // 0x00
    u32 queried_at[1];  // 0x30
};

struct Unk489c60Object {
    u8 gap0[0x54 - 0x0];
    Unk489c60CharData *character_data;
    u8 gap58[0x5a - 0x58];
    u16 facing_angle;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s collision_position;
    u8 gap8c[0x1fc - 0x8c];
    u8 flags1fc;
    u8 gap1fd[0xb74 - 0x1fd];
    Unk489c60Los *los;
    u8 padb78[0x1570 - 0xb78];
    GIZFORCE_s *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    GAMEANIMOBJ_s *gizforce_target_object;
};

struct Unk489c60Target {
    GIZFORCE_s *force;        // 0x00
    GAMEANIMOBJ_s *animation; // 0x04
    f32 distance;             // 0x08
    i32 index;                // 0x0c
};

i32 SuperWeirdo(GameObject_s *object);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x9099e8, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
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
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

extern Unk489c60Target g_unk009c01d0[461];

struct Unk489c60Pool {
    u8 pad0[8];
    GAMEANIMOBJ_s *objects; // 0x08
};
extern struct TIMER_s g_unk00a90ca8;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 y_scale, i32 terrain_mask, i32 flags);
extern "C" i32 TerrainPlatId(void);

// from lb1 legogame/gizactions_unk.cpp
i32 FUN_00487c50(GIZFORCESYS_s *system, GameObject_s *game_object) {
    Unk489c60Object *object = (Unk489c60Object *)game_object;
    Unk489c60Target *best = NULL;
    Unk489c60Target *oldest = NULL;
    Unk489c60Target *record;
    f32 best_distance = 1000000000.0f;
    f32 oldest_time = 1000000000.0f;
    f32 distance;
    i32 super_force;
    i32 count = 0;
    i32 i;
    nuvec_s delta;
    nuvec_s direction;
    nuvec_s facing;

    if (system == NULL) {
        return 0;
    }
    if (object == NULL) {
        return 0;
    }
    super_force = SuperWeirdo(game_object) || ((object->flags1fc & 0x80) && Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE]));
    object->gizforce_target = NULL;
    object->gizforce_target_object = NULL;
    facing.x = NuSinApprox(object->facing_angle);
    facing.z = NuCosApprox(object->facing_angle);
    for (i = 0; i < system->count_visible; ++i) {
        GIZFORCE_s *force = system->p4[i];
        GIZFORCE_s *last;
        GAMEANIMOBJ_s *animation;
        nuvec_s *draw_position;
        if (force->using_object != NULL || force->reset_word != 0) {
            continue;
        }
        if ((force->flags74 & 0x10) && !(object->character_data->flags & 4) && !super_force) {
            continue;
        }
        if (force->group != NULL) {
            if (force->group->count != 0 && force != (GIZFORCE_s *)force->group->forces[force->group->count - 1]) {
                if (force->group->flags24 & 1) {
                    continue;
                }
                if (force->anim_set->state == 2) {
                    continue;
                }
                last = (GIZFORCE_s *)force->group->forces[force->group->count - 1];
                if (last != NULL && (last->anim_set->playing != 0 || last->anim_set->stopped != 0 || last->anim_set->in_active_list != 0 ||
                                     last->using_object != NULL)) {
                    continue;
                }
            }
        } else if (GizForce_Complete(force)) {
            continue;
        }
        if (GizForce_StoodOnForce((UnkIdObj *)force, (UnkIdSrc *)object)) {
            continue;
        }
        distance = NuVecDistSqr(&force->position, &object->collision_position, &delta);
        if (distance > force->f54 * force->f54) {
            continue;
        }
        if (force->flags74 & 0x400) {
            for (animation = force->anim_set->objects; animation != NULL; animation = animation->next) {
                if (animation->flags20 & 1) {
                    continue;
                }
                draw_position = NuSpecialGetDrawPos(&animation->special);
                distance = NuVecDistSqr(draw_position, &object->collision_position, &delta);
                if (delta.x * facing.x + delta.z * facing.z < 0.0) {
                    continue;
                }
                g_unk009c01d0[count].distance = distance;
                g_unk009c01d0[count].force = force;
                g_unk009c01d0[count].animation = animation;
                g_unk009c01d0[count].index = animation - ((Unk489c60Pool *)system->pool)->objects;
                ++count;
            }
        } else {
            if (delta.x * facing.x + delta.z * facing.z < 0.0) {
                continue;
            }
            g_unk009c01d0[count].distance = distance;
            g_unk009c01d0[count].force = force;
            g_unk009c01d0[count].animation = NULL;
            if (force->anim_set->objects != NULL) {
                g_unk009c01d0[count].index = force->anim_set->objects - ((Unk489c60Pool *)system->pool)->objects;
            } else {
                g_unk009c01d0[count].index = -1;
            }
            ++count;
        }
    }
    if (object->los != NULL) {
        record = g_unk009c01d0;
        for (i = 0; i < count; ++i, ++record) {
            f32 time = (f32)object->los->queried_at[record->index];
            if (time < oldest_time) {
                oldest_time = time;
                oldest = record;
            }
        }
        if (oldest != NULL) {
            object->los->queried_at[oldest->index] = g_unk00a90ca8.update_count;
            if (oldest->force->flags74 & 0x800) {
                object->los->clear_bits[oldest->index >> 5] &= ~(1u << (oldest->index & 31));
                if (oldest->animation != NULL) {
                    nuvec_s *draw_position = NuSpecialGetDrawPos(&oldest->animation->special);
                    NuVecSub(&direction, draw_position, &object->collision_position);
                    if (NewRayCastScaleYMask(&object->collision_position, &direction, 0.0f, 1.0f, 0, 0) != 0) {
                        if (TerrainPlatId() != -1 &&
                            ((GameAnimObjectData *)oldest->animation->object_data)->platform_id == TerrainPlatId()) {
                            object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                        }
                    } else {
                        object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                    }
                } else {
                    GAMEANIMOBJ_s *animation;
                    NuVecSub(&direction, &oldest->force->position, &object->collision_position);
                    if (NewRayCastScaleYMask(&object->collision_position, &direction, 0.0f, 1.0f, 0, 0) != 0) {
                        if ((oldest->force->flags & 0x100) && TerrainPlatId() != -1) {
                            for (animation = oldest->force->anim_set->objects; animation != NULL; animation = animation->next) {
                                if (((GameAnimObjectData *)animation->object_data)->platform_id == TerrainPlatId()) {
                                    object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                                    break;
                                }
                            }
                        }
                    } else {
                        object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                    }
                }
            } else {
                object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
            }
        }
    }
    record = g_unk009c01d0;
    for (i = 0; i < count; ++i, ++record) {
        if (object->los != NULL && record->index != -1 && !(object->los->clear_bits[record->index >> 5] & (1u << (record->index & 31)))) {
            continue;
        }
        if (record->distance < best_distance) {
            best_distance = record->distance;
            best = record;
        }
    }

    if (best != NULL) {
        object->gizforce_target = best->force;
        object->gizforce_target_object = best->animation;
    }
    return 0;
}

ADDGIZMOTYPE *GizForce_RegisterGizmo(i32 type_id) {
    static char *name = "GizForce";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZFORCEPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizForces_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizForces_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = GizForces_Update;
    addtype.fns.draw_fn = GizForces_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoForce_GetGizmoName;
    addtype.fns.get_output_fn = GizmoForce_GetOutput;
    addtype.fns.get_output_name_fn = GizmoForce_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizmoForce_GetNumOutputs;
    addtype.fns.activate_fn = GizmoForce_Activate;
    addtype.fns.activate_rev_fn = GizmoForce_ActivateRev;
    addtype.fns.set_visibility_fn = GizmoForce_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizmoForce_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizForces_BoltHitPlatAll;
    addtype.fns.get_best_bolt_target_fn = (void *)GizForces_GetBestBoltTarget;
    addtype.fns.bolt_hit_fn = (void *)GizForces_BoltHit;
    addtype.fns.allocate_progress_data_fn = GizForces_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizForces_ClearProgress;
    addtype.fns.store_progress_fn = GizForces_StoreProgress;
    addtype.fns.reset_fn = GizForces_Reset;
    addtype.fns.reserve_buffer_space_fn = GizForces_ReserveBufferSpace;
    addtype.fns.load_fn = GizForces_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizForces_PostLoad;
    addtype.fns.add_level_sfx_fn = GizForces_AddLevelSfx;
    force_gizmotype_id = type_id;
    return &addtype;
}
