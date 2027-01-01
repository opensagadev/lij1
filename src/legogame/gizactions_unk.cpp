// legogame/gizactions_unk.cpp: ported from lb1.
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

extern "C" nuvec_s v000;
struct GAMEANIMSET_s;

extern "C" i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);

extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 force_gizmotype_id;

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

extern i32 GizForceSFX_load_version;

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

#include <string.h>

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

#include "lb1/legogame/leveldata_unk.h"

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

void GameAnimSet_SetVisibility(void *parts, i32 visible);

extern "C" i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" void GizmoFileReadGameAnimSet(GAMEANIMSET_s *set, void *world, void (*fn)(GAMEANIMOBJ_s *, u8), u8 version, char *type_name,
                                         char *name);

extern "C" i32 GizmoBlowupGetNameTableId(char *name);

i32 GizmoFileReadName(char *name);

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

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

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

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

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
extern f32 g_unk00910c2c;

struct ForceUser {
    u8 pad0[0x123c];
    f32 power_time; // 0x123c
};

static f32 ForceUpdateSpeed(GIZFORCE_s *force, GameObject_s *object) {
    f32 target = 1.0f;
    if (force != NULL) {
        target = 1.0f;
        if (object != NULL && (Cheats_CheckFlags(0x400000) != 0 || ((ForceUser *)object)->power_time > 0.0f)) {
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

extern "C" struct numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

i32 GizForce_AnimComplete(char *o);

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

i32 GizForce_Complete(Giz00485520 *g);

extern "C" f32 FRAMETIME;

void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void GameAnimSet_SetVisibility(GAMEANIMSET_s *set, i32 visibility);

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

extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

i32 GizUnk00485c10(GIZFORCE_s *force, WORLDINFO_s *world, i32 player_index) {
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
    u8 pad0[0x4 - 0x0];
    GizForceBoltOwner *owner; // 0x04
    u8 pad8[0x88 - 0x8];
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

i32 GizForces_BoltHit(WORLDINFO_s *world, GizForceHitSys *sys, GameObject_s *object, nuvec_s *points, i32 point_count, f32 radius,
                      nuvec_s *minimum, nuvec_s *maximum, GizForceBolt *bolt, i32 hit_type, u8 *hit_flags);

f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre, f32 *radius, f32 *radius_xz, i32 frame_selection,
                                   i32 include_animated, i32 include_static);

void Unk_InlineUser_00486920(void *world_ptr, void *sys_ptr, void *progress_ptr) {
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

void GizForces_Update(void *world_pointer, void *system_pointer, f32 unused_time) {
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
