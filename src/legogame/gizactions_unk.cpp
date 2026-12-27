// legogame/gizactions_unk.cpp: ported from lb1 (tools/mapping/port.py).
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
struct GIZFLOW_s;

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys; // 0x00
};

// GLOBAL: LEGOINDY 0x00aaaf9c
extern nuvec_s v000;
extern WORLDINFO_s *WORLD;

struct LEVELDATA_slb1x_483_510 {
    char pad0[0x62];
    i16 idx;
};
struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
    u8 pad0[0x20];
    GAMEANIMSET_s *anim_set; // 0x20
};

i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);

i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);

i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
// GLOBAL: LEGOINDY 0x00910b24
extern i32 force_gizmotype_id;

struct GIZFORCEV {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set;
    u8 pad2c[0xa0 - 0x2c];
    u32 runtime_flags;
};

void GizForce_PlayForwards(GIZFORCEV *force);

void GizForce_PlayBackwards(GIZFORCEV *force);

#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
struct Unklb1x00487280Player;
extern Unklb1x00487280Player *Player[];

struct Unklb1x_483_f20ItemTable {
    char pad0[4];
    i32 count;
};

struct GRABBERSYS_s {
    u8 pad0[0x692];
    u8 active;  // 0x692
    u8 visible; // 0x693
};

int NuSpecialExistsFn(nuhspecial_s *sp);

static f32 NuSinApprox(i32 angle);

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

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

// GLOBAL: LEGOINDY 0x00910b28
extern i32 GizForceSFX_load_version;
// GLOBAL: LEGOINDY 0x009bff48
extern GIZFORCE_s *GizForceSFX_force;

i32 NuFParGetWord(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);

#include <string.h>

struct Unklb1x_486_120View {
    char pad0[0xb8c];
    void *buf;
};

// FUNCTION: LEGOINDY 0x004841a0
void GizForceSFX_processsfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_process == -1) {
        GizForceSFX_force->sfx_process = GetSfxId(parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x00484200
void GizForceSFX_completesfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_complete == -1) {
        GizForceSFX_force->sfx_complete = GetSfxId(parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x00484260
void GizForceSFX_returnsfx(NUFPAR *parser) {
    if (GizForceSFX_force != 0 && NuFParGetWord(parser) && GizForceSFX_force->sfx_return == -1) {
        GizForceSFX_force->sfx_return = GetSfxId(parser->word_buf);
    }
}

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

#include "lb1/legogame/leveldata_unk.h"
#include <string.h>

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

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void GameAnimSet_SetVisibility(void *parts, i32 visible);
struct GAMEANIMOBJPOOL_s;
union variptr_u;

GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);

GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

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

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 a);

struct SOCK_s {
    u8 pad0[0x184];
};

struct SOCKSYS_s {
    SOCK_s *socks; // 0x00
    i32 count;     // 0x04
};

// No Mac symbol; strncpy order (dst, src, size) is the one whose caller
// matches (src before dst loads the argument registers the other way round).
// FUNCTION: LEGOINDY 0x00484410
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

// FUNCTION: LEGOINDY 0x00484460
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

// FUNCTION: LEGOINDY 0x00484540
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

// FUNCTION: LEGOINDY 0x00484580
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

// FUNCTION: LEGOINDY 0x00484960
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

// FUNCTION: LEGOINDY 0x004849d0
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

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x00484bd0
void GizForce_SetVisibility(GIZFORCE_s *force, i32 visible) {
    if (force != NULL) {
        GameAnimSet_SetVisibility(force->anim_set, visible);
        force->visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x00484c20
void GizmoForce_SetVisibility(GIZMO_s *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizForce_SetVisibility((GIZFORCE_s *)gizmo->object, visible);
    }
}

// FUNCTION: LEGOINDY 0x00484c70
nuvec_s *GizmoForce_GetPos(GIZMO_s *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZFORCE_s *)gizmo->object)->position;
    }
    return NULL;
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
    u8 pad0[0x15b8];
    u16 id; // 0x15b8
};

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unklb1x00487280World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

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

extern Unklb1x00487280Player *Player[];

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

// FUNCTION: LEGOINDY 0x00484c90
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

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

extern "C" i32 FindPlatInst(i32 instance);
struct NUGSCN_s;
struct nuvec_s;

i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);

void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x00484cd0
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

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unklb1x0093e24c;

// Not paired with a LIJ1 address: the functions here need it.
static f32 ForceUpdateSpeed(GIZFORCE_s *force, GameObject_s *object) {
    f32 target = 1.0f;
    if (force != NULL) {
        target = 1.0f;
        if (object != NULL && (Cheats_CheckFlags(0x400000) != 0 || *(f32 *)((u8 *)object + 0x1278) > 0.0f)) {
            target = 3.0f;
        }
    }
    return SeekValF(force->animation_speed, target, g_unklb1x0093e24c);
}

// FUNCTION: LEGOINDY 0x00484eb0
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

// FUNCTION: LEGOINDY 0x00484f30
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

// FUNCTION: LEGOINDY 0x00484fc0
void GizForce_PlayForwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayBackwardsFn(force);
        } else {
            GizForce_PlayForwardsFn(force);
        }
    }
}

// Saga's GizForce_PlayBackwards; named FUN_ for the same reason as 0x487050.
// FUNCTION: LEGOINDY 0x00484ff0
void GizForce_PlayBackwards(GIZFORCE_s *force) {
    if (force != 0) {
        if (force->flags & 0x40) {
            GizForce_PlayForwardsFn(force);
        } else {
            GizForce_PlayBackwardsFn(force);
        }
    }
}

// FUNCTION: LEGOINDY 0x00485020
static f32 GizForce_GetHeight(Unk00485020Obj *o) {
    if (o != 0 && o->inner != 0) {
        f32 lo = 1e9f;
        f32 hi = -1e9f;
        for (Unk00485020Node *n = o->inner->list; n != 0; n = n->next) {
            nuvec_s mn, mx;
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

// FUNCTION: LEGOINDY 0x004850f0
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

// FUNCTION: LEGOINDY 0x00485150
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

void ResetShadowMapRendering(void);

void EnableShadowMapRendering(i32);

void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset, struct numtx_s *matrix);

struct numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

int NuSpecialDrawAt(nuhspecial_s *sp, struct numtx_s *mtx);

i32 MatrixReflection(struct numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, struct numtx_s *result);

extern "C" void NuRndrStartReflectionRender(i32 value);

extern "C" void NuRndrEndReflectionRender(void);

// Not paired with a LIJ1 address: the functions here need it.
void GizForces_Draw(void *world_ptr, void *system_ptr, f32 dt) {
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

// from saga legoapi/gizmos/traps/gizforce.cpp
// FUNCTION: LEGOINDY 0x00485490
u16 GizForces_AngleToForce(nuvec_s *position, GIZFORCE_s *force) {
    return NuAtan2D(force->position.x - position->x, force->position.z - position->z);
}

struct Unk4855a0View {
    char pad0[0x9db];
    char f9db;
    char pad9dc[0x1618 - 0x9dc];
    void *f1618;
};

// FUNCTION: LEGOINDY 0x004854e0
i32 GizForce_AnimComplete(char *o) {
    if (o && *(char **)(o + 0x28)) {
        char *p = *(char **)(o + 0x28);
        if (*(u8 *)(o + 0xa0) & 0x40) {
            if (*(i32 *)(p + 0x18) != 0) {
                return 0;
            }
        } else if (*(i32 *)(p + 0x18) != 2) {
            return 0;
        }
    }
    return 1;
}

struct Sub004875b0 {
    char pad0[0x18];
    i32 state;
};

struct Giz00485520 {
    char pad0[0x28];
    Sub004875b0 *sub;
    char pad1[0x4c - 0x2c];
    f32 f4c;
    char pad2[0x74 - 0x50];
    u32 f74;
    char pad3[0xa0 - 0x78];
    u32 fa0;
};

// FUNCTION: LEGOINDY 0x00485520
i32 GizForce_Complete(Giz00485520 *g) {
    if (g->f74 & 2) {
        return 0;
    }
    if (g->f4c > 0.0f && !(g->fa0 & 0x2000)) {
        return 0;
    }
    if ((g->f74 & 0x40) && !(g->fa0 & 0x800)) {
        return 0;
    }
    if (g->sub == NULL) {
        return 1;
    }
    if (g->fa0 & 0x40) {
        if (g->sub->state != 0) {
            return 0;
        }
    } else if (g->sub->state != 2) {
        return 0;
    }
    return 1;
}

extern f32 FRAMETIME;

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void PlaySfx(char *name, nuvec_s *position);

void GameAnimSet_SetVisibility(GAMEANIMSET_s *set, i32 visibility);

// FUNCTION: LEGOINDY 0x00485780
i32 GizForces_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_force;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x004857a0
void GizForces_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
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

// FUNCTION: LEGOINDY 0x00485820
char *GizmoForce_GetGizmoName(GIZMO_s *gizmo) {
    return gizmo != NULL ? ((GIZFORCE_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x00485840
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
            return GizForce_Complete((Giz00485520 *)force);
        case 7:
            if (force->flags & 0x200000) {
                return 1;
            }
            break;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00485960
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

// FUNCTION: LEGOINDY 0x004859e0
i32 GizmoForce_GetNumOutputs(GIZMO_s *gizmo) {
    return 8;
}

// FUNCTION: LEGOINDY 0x004859f0
void *GizForces_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFORCEPROGRESS));
}

// FUNCTION: LEGOINDY 0x00485a10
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

// FUNCTION: LEGOINDY 0x00485aa0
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

// GLOBAL: LEGOINDY 0x00910b24
i32 force_gizmotype_id = -1;

struct Unklb1x_487_ca0Pad {
    nupad_s *pad;
};

struct Unklb1x_487_ca0Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0x112c - 0x1fd];
    Unklb1x_487_ca0Pad *pads;
};

void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizUnklb1x00487ca0(GIZFORCE_s *force, WORLDINFO_s *world, i32 player_index) {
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
    u8 pad102;
    u8 type_id; // 0x103
};

struct GizForceHitSys {
    u8 pad0[8];
    GIZMO_s **gizmos; // 0x08
    u8 padc[0x12 - 0xc];
    u16 count; // 0x12
};

struct GizForceBoltSys {
    u8 pad0[0xc];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                           i32 a); // 0x0c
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

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct bolt_s;

void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *hit_flags);

struct GizForceBoltType {
    u8 pad0[0x58];
    unsigned __int64 flags; // 0x58
    u8 pad60[4];
    f32 near_dist2; // 0x64
    f32 mid_dist2;  // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
};

struct GizForceSetRef {
    u8 pad0[0x10];
    GizForceHitSys *sys; // 0x10
};

extern nuvec_s v001;

// Not paired with a LIJ1 address: the functions here need it.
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
                    GizUnklb1x00487ca0(force, world, bolt->owner != NULL ? bolt->owner->player_index : -1);
                    return 1;
                }
                animation = animation->next;
            }
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
GIZMO_s *GizForces_GetBestBoltTarget(GizForceSetRef *set, f32 *result_distance, nuvec_s *result_position, nuvec_s *result_velocity,
                                     GameObject_s *object_ptr, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                     i32 directional, i32 planar, i32 bolt_id) {
    GizForceBoltType *type = (GizForceBoltType *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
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
            if (distance < type->near_dist2 && directional) {
                angle = type->near_angle;
            } else if (type->mid_dist2 > distance) {
                angle = type->mid_angle;
            } else {
                angle = type->far_angle;
            }
            if (!(dot > NuSinApprox(angle + 0x4000))) {
                continue;
            }
            if (distance < nearest_distance) {
                if (object && gizmo == *(GIZMO_s **)((u8 *)object + 0x1150)) {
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

// Not paired with a LIJ1 address: the functions here need it.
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
                    nuvec_s *origin = object != NULL ? (nuvec_s *)((u8 *)object + 0x80) : &points[point];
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
            Player_HasDoubleBoltDamage_FromBolt((BOLT_s *)bolt);
        }
        BoltType_FindByID(bolt->type_id, (BTWorld_s *)world);
        if (GizUnklb1x00487ca0((GIZFORCE_s *)best, world, bolt->owner != NULL ? bolt->owner->player_index : -1)) {
            if (object != NULL) {
                NewRumble(**(nupad_s ***)((u8 *)object + 0x112c), 0.4f, 0);
                GameCam_HitJudder();
            }
        } else {
            nuvec_s normal;
            NuVecSub(&normal, &best->position, &bolt->position);
            NuVecNorm(&normal, &normal);
            GameAudio_PlaySfx(0x3c, &bolt->position, 0, 0);
            Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->direction, &normal, hit_flags);
        }
        if (BoltSys->stop_targeting != NULL) {
            BoltSys->stop_targeting(object, points, 1);
        }
        return 1;
    }
    return 0;
}

f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre, f32 *radius, f32 *radius_xz, i32 frame_selection,
                                   i32 include_animated, i32 include_static);

// FUNCTION: LEGOINDY 0x00486790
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

// FUNCTION: LEGOINDY 0x00486880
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

// FUNCTION: LEGOINDY 0x00486920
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

extern nuvec_s g_unk009334b0;

i32 qrand(void);

i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);

f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);

i32 IsSfxLooping(i32 id);

void AddShoveObject(nuhspecial_s *special, i16 platform_id);

i32 ReleaseHearts(void);

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

void FUN_00669ec0(nuvec_s *out, nuvec_s *v, numtx_s *m);

void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

// from saga-pc legogame/gizforce.cpp
// Not paired with a LIJ1 address: the functions here need it.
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
                       GameAnimSet_GetCurrentFrame(force->anim_set) > force->f64 && !GizForce_AnimComplete((char *)force);
        force->animation_speed = ForceUpdateSpeed(force, user);
        if (user == NULL && !still_rising && (force->flags & 0x8000) == 0) {
            force->f50 = 0.0f;
            if (GizForce_AnimComplete((char *)force)) {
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
                if ((force->flags74 & 0x40) != 0 && (force->flags & 0x800) == 0 && GizForce_AnimComplete((char *)force) &&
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
                if (GizForce_AnimComplete((char *)force)) {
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
                if (GizForce_Complete((Giz00485520 *)force) && user == NULL) {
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
                    NuVecRotateX(&direction, &g_unk009334b0, force->s8c);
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
        if ((force->flags & 0x8000) != 0 && GizForce_Complete((Giz00485520 *)force)) {
            force->flags &= ~0x8000;
        }
        if (!force->bit16 && (force->flags74 & 0x300) != 0) {
            system->p8[system->count_hit_test++] = gizmo;
        }
        if ((force->flags & 0x80) && !GizForce_Complete((Giz00485520 *)force)) {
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
                            AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[60].effect, &centre,
                                                              (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                        }
                    } else if ((force->flags & 0x20000) == 0) {
                        AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[59].effect, &centre,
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
                    AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[60].effect, &centre,
                                                      (i32)((f64)radius * 90.0), FRAMETIME, 0, 0, NULL);
                } else {
                    AddVariableShotDebrisEffectTimed1(((GizForceDebrisSys *)WORLD->p138)->entries[59].effect, &centre,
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

i32 GizForces_Load(void *world, void *sys);

void GizForces_AddLevelSfx(void *world, void *sys, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 b);

void GizForces_StoreProgress(void *world, void *sys, void *progress);

void GizForces_Reset(void *world, void *sys, void *progress);

struct Unklb1x_489_c60Target {
    GIZFORCE_s *force;        // 0x00
    GAMEANIMOBJ_s *animation; // 0x04
    f32 distance;             // 0x08
    i32 index;                // 0x0c
};

struct Unklb1x_489_c60Los {
    u32 clear_bits[12]; // 0x00
    u32 queried_at[1];  // 0x30
};

struct Unk489c60CharData {
    u8 pad0[4];
    u8 flags; // 0x04
};

struct Unklb1x_489_c60Object {
    u8 pad0[0x54];
    Unk489c60CharData *character_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0xb8c - 0x1fd];
    Unklb1x_489_c60Los *los; // 0xb8c
    u8 padb90[0x1618 - 0xb90];
    GIZFORCE_s *gizforce_target; // 0x1618
    u8 pad161c[0x1624 - 0x161c];
    GAMEANIMOBJ_s *gizforce_target_object; // 0x1624
};

struct Unklb1x_489_c60Pool {
    u8 pad0[8];
    GAMEANIMOBJ_s *objects; // 0x08
};

// FUNCTION: LEGOINDY 0x00488610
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
