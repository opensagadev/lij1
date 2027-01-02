// gameapi/gizdig_unk.cpp: ported from lb1.

#include <new>

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk009109c4 = 2.0f;
i32 GizDigSFX_load_version = 99999;

extern GAMECAMERA_s *GameCam;

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags; // 0x2
    u8 pad3[0xc - 0x3];
    void **animations;
    u8 pad10[0x6c - 0x10];
};

struct ANIMPACKET_s {
    u8 pad0[0x30 - 0x0];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 pad31[0x48 - 0x31];
};

extern "C" void *memset(void *dst, int value, unsigned int size);

struct Unklb1x0063af50Obj {
    u8 pad0[0xb90];
    void *fb90;
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

void GizDigSFX_digname(struct nufpar_s *);
void GizDigSFX_processsfx(struct nufpar_s *);
void GizDigSFX_completesfx(struct nufpar_s *);
void GizDigSFX_returnsfx(struct nufpar_s *);

NUFPCOMJMP GizDigSFX_ConfigKeywords[5] = {{"digname", GizDigSFX_digname},
                                          {"processsfx", GizDigSFX_processsfx},
                                          {"completesfx", GizDigSFX_completesfx},
                                          {"returnsfx", GizDigSFX_returnsfx},
                                          {0}};
f32 g_unk009109fc = 1.5f;
nuvec_s g_unk00910a00 = {0.1f, 0.0f, 0.2f};

struct GIZDIG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u8 pad1c[0x28 - 0x1c];
    nuvec_s v28;             // 0x28
    GAMEANIMSET_s *anim_set; // 0x34
    void *p38;               // 0x38
    void *p3c;               // 0x3c
    void *p40;               // 0x40
    f32 f44;                 // 0x44
    f32 f48;                 // 0x48
    f32 f4c;                 // 0x4c
    u8 pad50[0x58 - 0x50];
    u32 flags58; // 0x58
    u8 pad5c[0x70 - 0x5c];
    u16 u70; // 0x70
    u16 u72; // 0x72
    u16 u74; // 0x74
    u16 u76; // 0x76
    u8 pad78[0x7a - 0x78];
    i16 sfx_process; // 0x7a
    i16 s7c;         // 0x7c, resolved in PostLoad when flags bit 11 is set
    u16 score;       // 0x7e
    i16 s80;         // 0x80
    i16 s82;         // 0x82
    nuvec_s v84;     // 0x84
    f32 f90;         // 0x90
    u8 pad94[0x98 - 0x94];
    u8 b98; // 0x98
    u8 pad99[0x9c - 0x99];

    union {
        u32 flags; // 0x9c

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
        };
    };
};

struct GIZDIGSYS_s {
    GIZDIG_s *digs; // 0x00
    void *p4;       // 0x04
    void *p8;       // 0x08
    u16 max;        // 0x0c
    u16 count;      // 0x0e
    u16 u10;        // 0x10
    u16 u12;        // 0x12
    void *pool;     // 0x14
    void *p18;      // 0x18
};

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

extern "C" i32 GetSfxId(char *name);
extern GIZDIG_s *GizDigSFX_dig;

struct Unk486120View {
    u8 pad0[0xb78 - 0x0];
    void *buf;
};

f32 Unk_InlineUser_00480b20(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/gizactions_unk.cpp
void FUN_00480b70(GameObject_s *p_) {
    Unk486120View *p = (Unk486120View *)p_;
    if (p->buf != 0) {
        memset(p->buf, 0, 0x630);
    }
}

struct GfGroup;

struct GfForce {
    u8 pad0[0x28];
    struct GAMEANIMSET_s *anim_set; // 0x28
    u8 pad2c[0x40 - 0x2c];
    struct GfGroup *group; // 0x40
    u8 pad44[0xa0 - 0x44];
    u32 flags; // 0xa0
};

struct GfGroup {
    GfForce *forces[8]; // 0x00
    f32 height;         // 0x20
    u16 flags24;        // 0x24
    u8 count;           // 0x26
    u8 configured;      // 0x27
};

struct GIZFORCE_s {
    char name[0x10];                   // 0x00
    nuvec_s v10;                       // 0x10
    nuvec_s position;                  // 0x1c
    struct GAMEANIMSET_s *anim_set;    // 0x28
    u32 special2c[3];                  // 0x2c, nuhspecial_s
    struct GameObject_s *using_object; // 0x38
    i32 reset_word;                    // 0x3c
    struct GfGroup *group;             // 0x40
    f32 f44;                           // 0x44
    f32 f48;                           // 0x48
    f32 f4c;                           // 0x4c
    f32 f50;                           // 0x50
    f32 f54;                           // 0x54
    f32 animation_speed;               // 0x58
    f32 start_frame;                   // 0x5c
    f32 end_frame;                     // 0x60
    f32 f64;                           // 0x64
    f32 f68;                           // 0x68
    f32 f6c;                           // 0x6c
    f32 f70;                           // 0x70
    u32 flags74;                       // 0x74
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

struct giz_force_sys {
    struct GIZFORCE_s *forces; // 0x00
    GIZFORCE_s **p4;           // 0x04
    GIZMO_s **p8;              // 0x08
    u16 max;                   // 0x0c
    u16 count;                 // 0x0e
    u16 count_visible;         // 0x10
    u16 count_hit_test;        // 0x12
    void *pool;                // 0x14
    GfGroup groups[8];         // 0x18
};

struct GizForceNameEntry { // size 0xa0
    u8 pad0[0x34];
    struct GAMEANIMSET_s *anim_set34;
    u8 pad38[0xa0 - 0x38];
};

// from lb1 legogame/gizactions_unk.cpp
static GIZFORCE_s *GizForceFindByNameUnk00480ba0(WORLDINFO_s *world, char *name) {
    giz_force_sys *system = *(giz_force_sys **)((u8 *)world + 0x478c);
    if (system != 0) {
        GizForceNameEntry *force = (GizForceNameEntry *)system->forces;
        for (i32 i = 0; i < system->count; i++, force++) {
            if (force->anim_set34 != 0) {
                for (GAMEANIMOBJ_s *object = force->anim_set34->objects; object != 0; object = object->next) {
                    char *special_name = NuSpecialGetName(&object->special);
                    if (special_name != 0 && NuStrICmp(name, special_name) == 0) {
                        return (GIZFORCE_s *)force;
                    }
                }
            }
        }
    }
    return 0;
}

GIZFORCE_s *Unk_InlineUser_00480ba0(WORLDINFO_s *world, char *name) {
    return GizForceFindByNameUnk00480ba0(world, name);
}

GIZDIG_s *GizDigFindByNameUnk0063af70(WORLDINFO_s *world, char *name);
extern WORLDINFO_s *GizDigSFX_worldinfo;

extern WORLDINFO_s *g_unk009bd2fc;

// from lb1 gameapi/gizdig_unk.cpp
void GizDigSFX_digname(NUFPAR *parser) {
    GizDigSFX_dig = 0;
    if (NuFParGetWord(parser)) {
        GizDigSFX_dig = (GIZDIG_s *)GizForceFindByNameUnk00480ba0(g_unk009bd2fc, parser->word_buf);
    }
}

void GizDigSFX_processsfx(NUFPAR *parser) {
    if (GizDigSFX_dig != 0 && NuFParGetWord(parser) && GizDigSFX_dig->sfx_process == -1) {
        GizDigSFX_dig->sfx_process = GetSfxId(parser->word_buf);
    }
}

void GizDigSFX_completesfx(NUFPAR *parser) {
}

void GizDigSFX_returnsfx(NUFPAR *parser) {
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(nufpar_s *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
extern "C" void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/gizdig_unk.cpp
void GizDigSFX_Configure(WORLDINFO_s *world, char *config) {
    if (GizDigSFX_load_version >= 1 || world == 0 || world->giz_dig_sys == 0 || world->giz_dig_sys->count == 0) {
        return;
    }
    GizDigSFX_dig = 0;
    g_unk009bd2fc = world;
    NUFPAR *parser = NuFParCreateMem("digSFX", config, 0xffff);
    if (parser == 0) {
        return;
    }
    NuFParPushCom(parser, GizDigSFX_ConfigKeywords);
    i32 inside = 0;
    while (NuFParGetLine(parser)) {
        while (NuFParGetWord(parser)) {
            if (inside) {
                if (NuStrICmp(parser->word_buf, "digsfx_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(parser);
                }
            } else if (NuStrICmp(parser->word_buf, "digsfx_start") == 0) {
                inside = 1;
            }
        }
    }
    NuFParPopCom(parser);
    NuFParDestroy(parser);
}

// The gizmo callbacks (Mac GizDigs_* / GizmoDig_*), named by their
// RegisterGizmo 0x63c750 slot.

#include "lb1/legogame/leveldata_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/area_unk.h"

typedef struct GIZDIGPROGRESS_s {
    u32 active[4];  // 0x00
    u32 visible[4]; // 0x10
    u32 a20[4];     // 0x20, flags bit 10
    u32 a30[4];     // 0x30, flags bit 12
    u32 a40[4];     // 0x40, flags bit 15
} GIZDIGPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

extern "C" void GameAnimSet_SetVisibility(GAMEANIMSET_s *parts, i32 visible);

extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *parts);

void GameAnimSet_EvaluateState(GAMEANIMSET_s *parts);
struct GAMEANIMOBJPOOL_s;
union variptr_u;

extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);

extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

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

void GizDigUnk00480ea0(GIZDIG_s *dig);

static char *CopyUntilUnderscore(char *dst, const char *src, i32 max) {
    char *ret = dst;
    i32 i = 0;
    if (dst == 0 || src == 0) {
        return 0;
    }
    do {
        i32 prev = i;
        i++;
        if (prev >= max - 1) {
            break;
        }
        char c = *src;
        *dst = c;
        dst++;
        src++;
        if (c == '_') {
            break;
        }
    } while (*src != 0);
    return ret;
}

void GizDigUnk00480ea0(GIZDIG_s *dig) {
    char buf[0x40];
    if (dig != NULL && (*(u8 *)((char *)dig + 0x58) & 0x40)) {
        void **node = *(void ***)(*(char **)((char *)dig + 0x34) + 0x24);
        for (; node != NULL; node = (void **)*node) {
            char *name = NuSpecialGetName((nuhspecial_s *)(node + 1));
            if (name != NULL) {
                memset(buf, 0, 0x40);
                if (CopyUntilUnderscore(buf, name, 0x40) != NULL) {
                    NuStrCat(buf, "b");
                }
            }
        }
    }
}

static void edgizdig_ReadAnimSetData(GAMEANIMOBJ_s *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u32 fallback[0x33];
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        data = (u16 *)fallback;
    }
    data[0] = EdFileReadShort();
}

i32 GizDigs_Load(void *world_ptr, void *sys_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    char blowup_name[32];
    char sfx_name[64];
    i32 total = 0;
    u8 version = EdFileReadChar();
    GizDigSFX_load_version = version;
    sys->count = EdFileReadShort();
    if (sys->count != 0) {
        GIZDIG_s *dig = sys->digs;
        for (i32 i = 0; i < sys->count; i++, dig++) {
            EdFileRead(dig->name, 0x10);
            EdFileReadNuVec(&dig->position);
            if (version >= 17) {
                EdFileReadNuVec(&dig->v28);
            }
            dig->f44 = EdFileReadFloat();
            dig->flags58 = EdFileReadInt();
            GizmoFileReadGameAnimSet(dig->anim_set, world, edgizdig_ReadAnimSetData, version, "GizDig", dig->name);
            dig->f48 = EdFileReadFloat();
            dig->f4c = EdFileReadFloat();
            dig->s7c = -1;
            i32 len = EdFileReadChar();
            if (len != 0) {
                EdFileRead(blowup_name, len);
                dig->s7c = GizmoBlowupGetNameTableId(blowup_name);
                if (dig->s7c != -1) {
                    dig->flags |= 0x800;
                }
            }
            dig->score = EdFileReadShort();
            dig->s80 = EdFileReadShort();
            dig->s82 = EdFileReadShort();
            EdFileReadNuVec(&dig->v84);
            dig->f90 = EdFileReadFloat();
            dig->sfx_process = -1;
            if (GizmoFileReadName(sfx_name)) {
                dig->sfx_process = GetSfxId(sfx_name);
            }
            dig->u74 = EdFileReadShort();
            dig->u76 = EdFileReadShort();
            if (version >= 18) {
                dig->u72 = EdFileReadShort();
            }
            if (dig->flags58 & 0x40) {
                GizDigUnk00480ea0(dig);
            }
            dig->b98 = 0;
            dig->p38 = &((void **)sys->p18)[total];
            for (GAMEANIMOBJ_s *obj = dig->anim_set->objects; obj != NULL; obj = obj->next) {
                if (obj->animation != NULL && obj->instance_anim != NULL) {
                    ((void **)dig->p38)[dig->b98] = obj;
                    dig->b98++;
                    total++;
                }
            }
        }
    }
    return 1;
}

void GizDigs_PostLoad(void *world, void *sys_ptr) {
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
        if (dig->flags & 0x800) {
            dig->s7c = GizmoBlowupGetTypeFromNameTableId((WORLDINFO_s *)world, dig->s7c);
            dig->flags &= ~0x800;
        }
    }
}

void GizDigs_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
        if (dig->sfx_process != -1) {
            AddLevelSfxFromId(dig->sfx_process, sfx_ids, sfx_count, max_sfx);
        }
    }
}

void *GizDigs_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZDIGSYS_s));
    sys->max = world->current_level->maxdig;
    sys->digs = (GIZDIG_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZDIG_s));
    sys->p8 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
    sys->p4 = GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * 4);
    sys->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 0xcc, world->current_level->maxdig_objects);
    sys->p18 = GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x200);
    for (i32 i = 0; i < 128; i++) {
        sys->digs[i].anim_set = GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool, world->game_anim_sys);
    }
    world->giz_dig_sys = sys;
    return sys;
}

void GizmoDig_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
    if (active && !dig->active) {
        GameAnimSet_JumpToStart(dig->anim_set);
    }
    dig->active = active != 0;
    if (active) {
        dig->flags &= ~0x200a0;
        dig->u70 = 0;
        dig->u76 = 0;
        if (dig->flags58 & 8) {
            dig->flags &= ~0x400;
        }
        dig->flags &= ~0xf000;
        GameAnimSet_EvaluateState(dig->anim_set);
    }
}

void GizDig_SetVisibility(GIZDIG_s *dig, i32 visible) {
    if (dig != NULL) {
        GameAnimSet_SetVisibility(dig->anim_set, visible);
        dig->visible = visible != 0;
    }
}

void GizmoDig_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizDig_SetVisibility((GIZDIG_s *)gizmo->object, visible);
    }
}

nuvec_s *GizmoDig_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZDIG_s *)gizmo->object)->position;
    }
    return NULL;
}

extern "C" void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);

void FUN_004815b0(u8 *obj) {
    struct {
        f32 m[16];
    } mtx;

    *(u32 *)(obj + 0x40) = 0;
    *(u32 *)(obj + 0x9c) = (*(u32 *)(obj + 0x9c) & 0xfff4697f) | 3;
    *(f32 *)(obj + 0x6c) = NuSinApprox(0x6000);
    *(u16 *)(obj + 0x76) = 0;
    u8 *a = *(u8 **)(obj + 0x34);
    if (a != NULL) {
        u8 *n = *(u8 **)(a + 0x24);
        while (n != NULL) {
            memset(*(void **)(n + 0x24), 0, 0xcc);
            EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x18), (numtx_s *)&mtx, 1);
            EvalAnim((nuhspecial_s *)(n + 4), *(f32 *)(n + 0x1c), (numtx_s *)&mtx, 1);
            n = *(u8 **)n;
        }
    }
    *(u16 *)(obj + 0x70) = 0;
}

struct FUN_00481690_fl {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 p2 : 8;
    u32 b10 : 1;
    u32 p11 : 1;
    u32 b12 : 1;
    u32 p13 : 2;
    u32 b15 : 1;
    u32 p16 : 5;
    u32 b21 : 1;
};

struct FUN_00481690_hdr {
    u8 *objs;
    char pad4[0xa];
    u16 count;
};

void GizDigs_Reset(void *unused, FUN_00481690_hdr *hdr, u32 *bits) {
    if (hdr == NULL) {
        return;
    }
    u8 *obj = hdr->objs;
    u8 *a = *(u8 **)(obj + 0x34);
    u8 *b = *(u8 **)(a + 0x24);
    if (b != NULL) {
        *(f32 *)(*(u8 **)(b + 0x24) + 0xc4) = 1.0f;
    }
    for (i32 i = 0; i < hdr->count; i++, obj += 0xa0) {
        FUN_004815b0(obj);
        if (bits != NULL && i < 128) {
            FUN_00481690_fl *f = (FUN_00481690_fl *)(obj + 0x9c);
            i32 w = i / 32;
            u32 m = 1 << (i & 31);
            f->b1 = (bits[w + 4] & m) != 0;
            f->b0 = (bits[w] & m) != 0;
            f->b10 = (bits[w + 8] & m) != 0;
            f->b12 = (bits[w + 12] & m) != 0;
            f->b15 = (bits[w + 16] & m) != 0;
            f->b21 = 0;
        }
    }
}

struct Unk0063b970Elem2 {
    char pad0[0x10];
    nuvec_s pos;
    char pad1c[0x6c - 0x1c];
    f32 f6c;
    u16 h70;
    u16 h72;
    char pad74[0x9c - 0x74];
    u32 flags;
};

struct Unk00481800Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x194 - 0x8c];
    f32 f194;
    char pad198[0x1a0 - 0x198];
    f32 f1a0;
    char pad1a4[0x1dc - 0x1a4];
    f32 f1dc;
};

struct Unklb1x00481800Sys {
    Unk0063b970Elem2 *elems;
    char pad4[0xe - 4];
    u16 count;
};

struct Unk0063b970Ctx {
    u8 pad0[0x478c - 0x0];
    struct Unklb1x00481800Sys *sys;
};

extern i32 g_unk00933c48;
extern GameObject_s *Player[8];

// from lb1 gameapi/gizdig_unk.cpp
static Unk0063b970Elem2 *GizDig_FindNearest(Unk00481800Obj *obj, Unk0063b970Ctx *ctx, i32 mode, i32 id) {
    if (ctx->sys == NULL || obj == NULL) {
        return NULL;
    }
    nuvec_s position = obj->pos;
    f32 lower_y = obj->f1a0;
    f32 upper_y = obj->f194;
    f32 nearest_distance = 1000000.0f;
    Unk0063b970Elem2 *nearest = NULL;
    Unk0063b970Elem2 *e = ctx->sys->elems;
    for (i32 i = 0; i < ctx->sys->count; i++, e++) {
        if (id != -1 && id != e->h72 && id != 2) {
            continue;
        }
        if (mode == 3) {
            if (!(e->flags & 2) || !(e->flags & 1) || e->h70 != 0) {
                continue;
            }
        } else if (mode != 2) {
            if (!(e->flags & 2) || !(e->flags & 1)) {
                continue;
            }
            if (mode == 1) {
                if (e->h70 != 0 || g_unk00933c48 == -1) {
                    continue;
                }
                i32 j;
                for (j = 0; j < 8; j++) {
                    if (((GameObject_s *)Player[j]) != NULL && ((GameObject_s *)Player[j])->b9db == g_unk00933c48 &&
                        ((GameObject_s *)Player[j])->techno == (TECHNO_s *)e) {
                        break;
                    }
                }
                if (j < 8) {
                    continue;
                }
            }
        }
        f32 height = e->f6c;
        if (upper_y < e->pos.y - height || lower_y > e->pos.y + height) {
            continue;
        }
        f32 radius = obj->f1dc + e->f6c;
        f32 distance = NuVecXZDistSqr(&e->pos, &position, NULL);
        radius = radius * radius;
        if (distance < radius && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = e;
        }
    }
    return nearest;
}

Unk0063b970Elem2 *Unk_InlineUser_00481800(Unk00481800Obj *obj, Unk0063b970Ctx *ctx, i32 mode, i32 id) {
    return GizDig_FindNearest(obj, ctx, mode, id);
}

struct Unklb1x0063b970Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x194 - 0x8c];
    f32 f194;
    char pad198[0x1a0 - 0x198];
    f32 f1a0;
    char pad1a4[0x1dc - 0x1a4];
    f32 f1dc;
};

struct Unk0063b970Elem {
    char pad0[0x10];
    nuvec_s pos;
    f32 f1c;
};

struct Unklb1x0063b970Player {
    char pad0[0x1fc];
    u8 b1fc;
    char pad1fd[0x9bc - 0x1fd];
    void *p9bc;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

void GizDigs_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->giz_dig_sys == NULL) {
        return;
    }
    GIZDIG_s *dig = world->giz_dig_sys->digs;
    for (i32 i = 0; i < world->giz_dig_sys->count; i++, dig++) {
        dig->flags &= ~0x200000;
    }
}

struct HINT_s {
    i16 id; // 0x00
    u8 pad2[0x16 - 2];
    u8 b16; // 0x16
};

struct Unk0063b970Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x194 - 0x8c];
    f32 f194;
    char pad198[0x1a0 - 0x198];
    f32 f1a0;
    char pad1a4[0x1dc - 0x1a4];
    f32 f1dc;
};

extern i32 g_unk00936990;
extern i32 g_unk00936994;

// from lb1 gameapi/gizdig_unk.cpp
i32 GizDig_UpdateHint(HINT_s *hint) {
    if (hint->b16 != 0) {
        return 0;
    }
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (world == NULL || ((Unk0063b970Ctx *)world)->sys == NULL || (world->area != NULL && (world->area->flags & 0x40))) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *p = (GameObject_s *)Player[i];
        if (p != NULL && (p->b1fc & 0x80) && (g_unk00933c48 == -1 || p->b9db != g_unk00933c48)) {
            GIZDIG_s *dig = (GIZDIG_s *)GizDig_FindNearest((Unk00481800Obj *)p, (Unk0063b970Ctx *)world, 3, 2);
            if (dig != NULL && dig->anim_set != NULL && dig->anim_set->object_count > 0) {
                if (g_unk00936990 != -1 && hint->id == g_unk00936990) {
                    if (dig->u72 == 0) {
                        return 1;
                    }
                } else if (g_unk00936994 != -1 && hint->id == g_unk00936994) {
                    if (dig->u72 == 1) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

extern i32 dig_gizmotype_id;
f32 GameAnimSet_GetStartFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetEndFrame(GAMEANIMSET_s *set);
i32 GameAnimSet_PlayToFrame(GAMEANIMSET_s *set, f32 target, f32 a, f32 b);
i32 ReleaseHearts(void);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups, nuvec_s *position, nuvec_s *direction, f32 unused, i32 player_id,
                f32 speed, f32 lifetime, GameObject_s *owner, i32 random_types, i32 panel);
extern GameObject_s *player;
// Particles per second, by particle set.
static f32 dig_long_rate = 25.0f;
static f32 dig_short_rate = 5.0f;
extern i32 g_unk00939928;
extern i32 g_unk00939930;
extern i32 g_unk00939934;
extern i32 g_unk00939938;
struct LEVELDATA_s;
extern LEVELDATA_s *g_unk009c38ec;
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre, f32 *radius, f32 *radius_xz, i32 frame_selection,
                                   i32 include_animated, i32 include_static);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 FRAMETIME;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);

struct DigDebrisEntry {
    i32 effect; // 0x00
    u8 pad4[0x14 - 4];
};

struct DigDebrisSys {
    u8 pad0[8];
    DigDebrisEntry *entries; // 0x08
};

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);

// from lb1 gameapi/gizdig_unk.cpp
void GizDigs_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
    static i16 s_long_effects[16] = {167, 167, 167, 167, 167,           167,           168,           168,
                                     168, 168, 168, 168, g_unk00939930, g_unk00939934, g_unk00939938, g_unk00939928};
    static i16 s_short_effects[3] = {169, 169, 169};

    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    if (world == NULL || sys == NULL) {
        return;
    }
    GIZMOSYS_s *gizmo_sys = world->gizmoSys2b0c;
    if (gizmo_sys == NULL || gizmo_sys->sets == NULL) {
        return;
    }
    sys->u10 = 0;
    sys->u12 = 0;
    GIZMOSET *set = &gizmo_sys->sets[dig_gizmotype_id];
    GIZMO *gizmo = set->gizmos;
    for (i32 i = 0; i < set->count; i++, gizmo++) {
        GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
        if (!dig->visible || !dig->active || dig->anim_set == NULL || (dig->flags & 0x20) || (dig->flags & 0x20000)) {
            continue;
        }

        i32 handle;
        f32 ratio = (f32)dig->u76 / (f32)dig->u74;
        f32 start = GameAnimSet_GetStartFrame(dig->anim_set);
        f32 current = GameAnimSet_GetCurrentFrame(dig->anim_set);
        f32 end = GameAnimSet_GetEndFrame(dig->anim_set);
        f32 target;
        if (dig->f4c >= 1.0f && dig->f4c < end) {
            if (current >= dig->f4c) {
                dig->u76 = dig->u74;
                target = end;
            } else {
                target = (dig->f4c - start) * ratio + start;
            }
        } else {
            target = (end - start) * ratio + start;
        }
        GameAnimSet_PlayToFrame(dig->anim_set, target, dig->f48, 1.0f);

        if (dig->anim_set->state == 2 && !(dig->flags & 0x8000)) {
            if (dig->score != 0 && !(dig->flags & 0x400)) {
                i32 hearts = ReleaseHearts();
                nuvec_s position;
                NuVecAdd(&position, &dig->v28, &dig->v84);
                nuvec_s direction;
                NuVecRotateX(&direction, &v010, (u16)dig->s80);
                NuVecRotateY(&direction, &direction, (u16)dig->s82);
                AddPickups(dig->score, hearts, 0, 0, &position, &direction, 2.0f, -1, dig->f90, 2000000.0f, NULL, 1, 0);
                dig->flags |= 0x400;
            }
            dig->flags |= 0x8000;
        }

        if (dig->p38 == NULL || *(i32 *)dig->p38 == 0) {
            continue;
        }
        nuvec_s position = dig->v28;
        if (player == NULL) {
            continue;
        }
        nuvec_s player_position = *(nuvec_s *)((u8 *)player + 0x80);
        nuvec_s difference;
        NuVecSub(&difference, &position, &player_position);
        f32 distance = NuVecMag(&difference);

        if (!dig->active || dig->u70 != 0) {
            continue;
        }

        i16 *effects;
        i32 count;
        f32 rate;
        if (dig->u72 == 0) {
            rate = dig_long_rate;
            effects = s_long_effects;
            count = 16;
        } else if (dig->u72 == 1) {
            rate = dig_short_rate;
            effects = s_short_effects;
            count = 3;
        } else {
            continue;
        }

        nuvec_s centre;
        f32 radius;
        f32 radius_xz;
        if (!GameAnimSet_GetCentreAndRadius(dig->anim_set, &centre, &radius, &radius_xz, 2, 1, 0)) {
            continue;
        }

        if (ParticlesPerSecond(rate, FRAMETIME) > 0) {
            nuvec_s offset;
            offset.x = offset.y = 0.0f;
            offset.z = qrand() * (f64)(1.0f / 65535.0f) * radius_xz;
            NuVecRotateY(&offset, &offset, qrand());
            NuVecAdd(&offset, &offset, &centre);
            offset.y = GameShadow(NULL, &offset, 1.0f, 0x1f);
            if (offset.y != 2000000.0) {
                f32 height = NuFabs(offset.y - centre.y);
                if (height < radius || (WORLD->current_level == g_unk009c38ec && dig->u72 == 1)) {
                    if (effects == s_short_effects) {
                        handle = -1;
                        AddFiniteShotDebrisEffect(
                            &handle, ((DigDebrisSys *)world->p138)->entries[effects[qrand() / (0xffff / count + 1)]].effect, &offset, 1);
                    } else {
                        offset.y += (f64)0.05f;
                        AddVariableShotDebrisEffect(((DigDebrisSys *)world->p138)->entries[effects[qrand() / (0xffff / count + 1)]].effect,
                                                    &offset, 1, 0, 0);
                    }
                }
            }
        }

        if (effects == s_short_effects) {
            AddVariableShotDebrisEffectTimed1(((DigDebrisSys *)world->p138)->entries[170].effect, &centre, 0x1e, FRAMETIME, 0, 0, NULL);
        }
    }
}

extern "C" void ResetShadowMapRendering();
extern "C" void EnableShadowMapRendering(i32 enable);

// from lb1 gameapi/gizdig_unk.cpp
void GizDigs_Draw(void *world_ptr, void *data, f32 time) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)data;
    if (sys == NULL) {
        return;
    }
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
        if ((dig->flags & 2) && (dig->flags & 0x100) && (*(i16 *)&dig->pad78 < 0 || world->p2ad8[*(i16 *)&dig->pad78])) {
            ResetShadowMapRendering();
            if (!(dig->flags58 & 0x1000)) {
                EnableShadowMapRendering(0);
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
    u8 pad0[0x34 - 0x0];
    UnkIdOwner *owner;
    u8 pad38[0x9c - 0x38];
    u32 flags;
};

struct UnkIdSrc {
    u8 pad0[0x1514 - 0x0];
    u16 id;
};

// from lb1 legogame/gizactions_unk.cpp
i32 Unk_HasMatchingListId(UnkIdObj *obj, UnkIdSrc *src) {
    if ((obj->flags & 0x200) != 0) {
        u16 id = src->id;
        if ((i16)id != -1) {
            UnkIdNode *node = obj->owner->head;
            while (node != NULL) {
                if (node->data->id == id) {
                    return 1;
                }
                node = node->next;
            }
        }
    }
    return 0;
}

extern i32 dig_gizmotype_id;

struct Unk0063c2e0Data {
    char pad0[2];
    u16 id;
};

struct Unklb1x0063c2e0Node {
    Unklb1x0063c2e0Node *next;
    char pad4[0x20];
    Unk0063c2e0Data *data;
};

struct Unk0063c2e0Anim {
    char pad0[0x24];
    Unklb1x0063c2e0Node *head;
};

struct Unk0063c2e0A {
    char pad0[0x34];
    Unk0063c2e0Anim *anim;
    char pad38[0x9c - 0x38];
    u32 flags;
};

struct Unk0063c2e0B {
    u8 pad0[0x1514 - 0x0];
    u16 id;
};

i32 GizDigs_AngleTodig(nuvec_s *pos, GIZDIG_s *dig) {
    return NuAtan2D(dig->position.x - pos->x, dig->position.z - pos->z);
}

i32 GizDig_AnimComplete(GIZDIG_s *dig) {
    if (dig != NULL && dig->anim_set != NULL) {
        if (dig->flags & 0x80) {
            if (dig->anim_set->state != 0) {
                return 0;
            }
        } else if (dig->anim_set->state != 2) {
            return 0;
        }
    }
    return 1;
}

struct DigAnimView_s {
    u8 pad0[0x18];
    i32 state; // 0x18
};

struct DigUserView_s {
    u8 pad0[0x34];
    DigAnimView_s *anim_set; // 0x34
    u8 pad38[0x58 - 0x38];
    u32 flags58; // 0x58
    u8 pad5c[0x9c - 0x5c];
    u32 flags9c; // 0x9c
};

i32 GizDig_ObjAnimComplete(DigUserView_s *obj) {
    if (obj->flags58 & 2) {
        return 0;
    }
    if (obj->flags58 & 0x40) {
        if (!(obj->flags9c & 0x1000)) {
            return 0;
        }
    }
    if (obj->anim_set != NULL) {
        if (obj->flags9c & 0x80) {
            if (obj->anim_set->state != 0) {
                return 0;
            }
        } else if (obj->anim_set->state != 2) {
            return 0;
        }
    }
    return 1;
}

extern i32 g_unk00933c48;

// from lb1 gameapi/gizdig_unk.cpp
i32 GizDig_GameObjUsingdig(GameObject_s *obj, GIZDIG_s *dig) {
    if (dig != NULL && obj != NULL && obj->b9db == g_unk00933c48 && obj->dig == dig) {
        return 1;
    }
    return 0;
}

i32 GizDigs_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->maxdig;
    }
    return 0;
}

void GizDigs_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->digs[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->digs[i]);
        }
    }
}

char *GizmoDig_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZDIG_s *)gizmo->object)->name : NULL;
}

i32 GizmoDig_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    GIZDIG_s *dig = (GIZDIG_s *)gizmo->object;
    if (((dig->visible || dig->s7c != -1) && dig->active) || b != 0) {
        switch (output) {
            case 0:
                if (dig->anim_set != NULL && dig->anim_set->state == 2) {
                    return 1;
                }
                break;
            case 1:
                if (dig->anim_set != NULL && dig->anim_set->state != 0) {
                    return 1;
                }
                break;
            case 2:
                if (dig->anim_set != NULL && dig->anim_set->state == 0) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

char *GizmoDig_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "AtStart";
    }
    return NULL;
}

i32 GizmoDig_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

void *GizDigs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZDIGPROGRESS));
}

void GizDigs_ClearProgress(void *world, void *progress_ptr) {
    GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress->active, 0xff, sizeof(progress->active));
        memset(progress->visible, 0xff, sizeof(progress->visible));
        memset(progress->a20, 0, sizeof(progress->a20));
        memset(progress->a30, 0, sizeof(progress->a30));
        memset(progress->a40, 0, sizeof(progress->a40));
    }
}

void GizDigs_StoreProgress(void *world, void *sys_ptr, void *progress_ptr) {
    GIZDIGSYS_s *sys = (GIZDIGSYS_s *)sys_ptr;
    GIZDIGPROGRESS *progress = (GIZDIGPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->visible, 0xff, sizeof(progress->visible));
    memset(progress->a20, 0, sizeof(progress->a20));
    memset(progress->a30, 0, sizeof(progress->a30));
    memset(progress->a40, 0, sizeof(progress->a40));
    GIZDIG_s *dig = sys->digs;
    for (i32 i = 0; i < sys->count; i++, dig++) {
        if (i >= 128) {
            break;
        }
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        if (!dig->visible) {
            progress->visible[word] &= ~bit;
        }
        if (!dig->active) {
            progress->active[word] &= ~bit;
        }
        if (dig->flags & 0x400) {
            progress->a20[word] |= bit;
        }
        if (dig->flags & 0x1000) {
            progress->a30[word] |= bit;
        }
        if (dig->flags & 0x8000) {
            progress->a40[word] |= bit;
        }
    }
}

struct Unk00482810Table {
    char *entries;
    u8 pad4[0xe - 0x4];
    u16 count;
    u8 pad10[0x12 - 0x10];
};

struct Unk00482810Obj {
    u8 pad0[0x478c - 0x0];
    Unk00482810Table *table;
};

// from lb1 gameapi/unk_005caa40.cpp
char *FUN_00482810(Unk00482810Obj *obj, const char *name) {
    Unk00482810Table *t = obj->table;
    if (t != NULL) {
        char *p = t->entries;
        i32 i;
        for (i = 0; i < t->count; i++) {
            if (!NuStrICmp(p, name)) {
                return p;
            }
            t = obj->table;
            p += 0xa0;
        }
    }
    return NULL;
}

// from lb1 gameapi/gizdig_unk.cpp
u32 GizDig_TotalScore(WORLDINFO_s *world) {
    u32 total = 0;
    GIZDIGSYS_s *sys = world->giz_dig_sys;
    if (sys != NULL) {
        GIZDIG_s *dig = sys->digs;
        if (dig != NULL) {
            for (i32 i = 0; i < sys->count; i++, dig++) {
                total += dig->score;
            }
        }
    }
    return total;
}

void GizDigs_Reset(void *world, void *sys, void *progress);

void GizDigs_LateUpdate(void *world, void *sys, f32 dt);

void GizDigs_Draw(void *world, void *sys, f32 dt);
i32 dig_gizmotype_id = -1;

ADDGIZMOTYPE *GizDig_RegisterGizmo(i32 type_id) {
    static char *name = "GizDig";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(GIZDIGPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizDigs_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizDigs_AddGizmos;
    addtype.fns.early_update_fn = GizDigs_EarlyUpdate;
    addtype.fns.late_update_fn = GizDigs_LateUpdate;
    addtype.fns.draw_fn = GizDigs_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoDig_GetGizmoName;
    addtype.fns.get_output_fn = GizmoDig_GetOutput;
    addtype.fns.get_output_name_fn = GizmoDig_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizmoDig_GetNumOutputs;
    addtype.fns.activate_fn = GizmoDig_Activate;
    addtype.fns.set_visibility_fn = GizmoDig_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = GizmoDig_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizDigs_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizDigs_ClearProgress;
    addtype.fns.store_progress_fn = GizDigs_StoreProgress;
    addtype.fns.reset_fn = GizDigs_Reset;
    addtype.fns.reserve_buffer_space_fn = GizDigs_ReserveBufferSpace;
    addtype.fns.load_fn = GizDigs_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizDigs_PostLoad;
    addtype.fns.add_level_sfx_fn = GizDigs_AddLevelSfx;
    dig_gizmotype_id = type_id;
    return &addtype;
}

struct Unk63c870Tbl {
    char pad0[0xc];
    i32 *flags;
};

struct Unk63c870Obj {
    u8 gap0[0x50 - 0x0];
    Unk63c870Tbl *tbl;
    u8 pad54[0x9ba - 0x54];
    i16 sfx;
    u8 pad9bc[0x9be - 0x9bc];
};

extern i16 g_unk00934b58;
extern i16 g_unk00934b5c;
extern i16 g_unk00934b60;
extern i16 g_unk00934b64;

// from lb1 gameapi/gizdig_unk.cpp
static void FUN_00482a40(Unk63c870Obj *o) {
    i32 list[4];
    i32 n = 0;
    i32 g0 = g_unk00934b58;
    i32 *flags = o->tbl->flags;
    if (flags[g0] != 0) {
        list[n++] = g0;
    }
    if (flags[g_unk00934b5c] != 0) {
        list[n++] = g_unk00934b5c;
    }
    if (flags[g_unk00934b60] != 0) {
        list[n++] = g_unk00934b60;
    }
    if (flags[g_unk00934b64] != 0) {
        list[n++] = g_unk00934b64;
    }
    if (n != 0) {
        i32 r = qrand() / (0xffff / n + 1);
        if (list[r] == o->sfx) {
            r = (r + 1) % n;
        }
        o->sfx = (i16)list[r];
    } else {
        o->sfx = -1;
    }
}

void Unk_InlineUser_00482a40(Unk63c870Obj *o) {
    FUN_00482a40(o);
}

struct DigPlayerData {
    char pad0[0x72];
    i16 mode;
};

extern GameObject_s *player;

struct DigObjView {
    u8 pad0[0x1fc - 0x0];
    u8 flags;
    u8 pad1fd[0x9a8 - 0x1fd];
    DigPlayerData *player;
};

i32 Player_HasFastDig(GameObject_s *object);
i32 Player_HasFastMech(GameObject_s *object);
extern f32 g_unk009bd2f0;

// from lb1 gameapi/gizdig_unk.cpp
f32 GizDig_GetSpeed(DigObjView *obj) {
    if ((obj->flags & 0x80) && Player_HasFastDig((GameObject_s *)obj) && obj->player->mode == 0) {
        return 3.0f;
    }
    if ((obj->flags & 0x80) && Player_HasFastMech((GameObject_s *)obj) && obj->player->mode == 1) {
        return 3.0f;
    }
    return g_unk009bd2f0 + 1.0;
}

struct Unklb1x_63c_870Tbl {
    char pad0[0xc];
    i32 *flags;
};

struct Unklb1x_63c_870Ptr {
    char pad0[0x50];
    Unklb1x_63c_870Tbl *tbl;
};

struct Unklb1x_63c_870Obj {
    char pad0[0x50];
    Unklb1x_63c_870Tbl *tbl;
    char pad1[0x9d0 - 0x54];
    i16 sfx;
};

struct Unk482bb0World {
    char pad0[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
};

struct Unklb1x_63c_a10Pad {
    void *pad;   // 0x00
    u32 held;    // 0x04
    u32 pressed; // 0x08
};

struct Unklb1x_63c_a10Target {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1[0x70 - 0x1c];
    u16 w70;
    u16 mode; // 0x72
    u16 w74;
    u16 w76;
    char pad2[0x9c - 0x78];
    u32 d9c;
};

struct Unklb1x_63c_a10Model {
    char pad0[0xc];
    i32 *anims; // 0x0c
};

struct Unklb1x_63c_a10Info {
    char pad0[4];
    u32 flags; // 0x04
};

struct Unklb1x_63c_a10Obj {
    char pad0[8];
    u8 packet[0x40 - 8]; // 0x08
    char pad1[0x48 - 0x40];
    u8 f48; // 0x48
    char pad2[0x50 - 0x49];
    Unklb1x_63c_a10Model *model; // 0x50
    Unklb1x_63c_a10Info *info;   // 0x54
    char pad3[0x80 - 0x58];
    nuvec_s pos80; // 0x80
    char pad4[0x19c - 0x8c];
    nuvec_s pos19c; // 0x19c
    char pad5[0x1fc - 0x1a8];
    u8 f1fc; // 0x1fc
    char pad6[0x246 - 0x1fd];
    u16 angle; // 0x246
    char pad7[0x24d - 0x248];
    u8 b24d; // 0x24d
    char pad8[0x98c - 0x24e];
    f32 f98c; // 0x98c
    char pad9[0x9bc - 0x990];
    Unklb1x_63c_a10Target *target; // 0x9bc
    char pad10[0x9c4 - 0x9c0];
    i32 d9c4; // 0x9c4
    char pad11[0x9d0 - 0x9c8];
    i16 s9d0; // 0x9d0
    char pad12[0x9d9 - 0x9d2];
    u8 b9d9; // 0x9d9
    u8 b9da;
    i8 b9db; // 0x9db
    char pad13[0x9e4 - 0x9dc];
    u32 d9e4; // 0x9e4
    char pad14[0xb64 - 0x9e8];
    i32 db64; // 0xb64
    char pad15[0xb82 - 0xb68];
    u8 bb82; // 0xb82
    char pad16[0x112c - 0xb83];
    Unklb1x_63c_a10Pad *pad; // 0x112c
    char pad17[0x130c - 0x1130];
    u32 d130c; // 0x130c
    char pad18[0x1418 - 0x1310];
    u32 d1418; // 0x1418
    char pad19[0x15b0 - 0x141c];
    i16 s15b0; // 0x15b0
};
struct nuvec_s;
struct nuvec_s;

struct Unklb1x0063d1f0Pool {
    u8 pad0[8];
    GAMEANIMOBJ_s *objects; // 0x08
};

struct Unklb1x0063d1f0Sys {
    void *p0;                  // 0x00
    GIZDIG_s **visible;        // 0x04
    u8 pad8[0x10 - 8];         // 0x08
    u16 visible_count;         // 0x10
    u8 pad12[0x14 - 0x12];     // 0x12
    Unklb1x0063d1f0Pool *pool; // 0x14
};

struct Unklb1x0063d1f0Los {
    u32 clear_bits[0x30 / 4]; // 0x00
    u32 queried_at[1];        // 0x30
};

struct Unklb1x0063d1f0Object {
    u8 pad0[0x5a];
    u16 angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s position; // 0x80
    u8 pad8c[0xb90 - 0x8c];
    Unklb1x0063d1f0Los *los; // 0xb90
    u8 padb94[0x161c - 0xb94];
    GIZDIG_s *target;             // 0x161c
    GAMEANIMOBJ_s *target_object; // 0x1620
};

struct Unklb1x0063d1f0Target {
    GIZDIG_s *dig;       // 0x00
    GAMEANIMOBJ_s *anim; // 0x04
    f32 distance;        // 0x08
    i32 index;           // 0x0c
};
struct AREADATA_s;

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct APIDEBRISSYS_s;

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

struct partdebrissys_s;

void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

// from lb1 gameapi/gizdig_unk.cpp
static void FUN_00482bb0(Unklb1x_63c_a10Obj *o, i32 debris, i32 part) {
    nuvec_s v;
    NuVecRotateY(&v, &g_unk00910a00, o->angle);
    NuVecAdd(&v, &v, &o->pos19c);
    if (debris != -1) {
        AddGameDebris((APIDEBRISSYS_s *)(((Unk482bb0World *)WORLD)->debris), debris, &v);
    }
    if (part != -1) {
        AddPartDebris((partdebrissys_s *)(((Unk482bb0World *)WORLD)->part_debris), part, &v);
    }
}

struct FRAME_PAD;

struct GAMEPAD_s {
    struct FRAME_PAD *bound_pad; // 0x00
    u32 buttons_held;            // 0x04
    u32 buttons_pressed;         // 0x08
};

extern "C" u32 GAMEPAD_SPECIAL;

struct CHARACTERDATA {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
};

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void PlayGruntSfx(GameObject_s *object);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void GameCam_HitJudder(void);
void Hint_SetComplete(i32 id);
struct Unk0062bf50;
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_00609ef0(GameObject_s *obj, i32 item, i32 flag);
struct Unklb1x0062c390Target;
struct Unklb1x0062c390Obj;
Unklb1x0062c390Target *FUN_00609a50(Unklb1x0062c390Obj *o);
struct NetCharView;
i32 NetCharMatches(struct NetCharView *p, i32 v);
struct NetCharView;
i32 ObjLandReady(GameObject_s *obj);
struct NetCharView;
struct NetCharView;
extern i16 g_unk00934a38;

// from lb1 gameapi/gizdig_unk.cpp
void FUN_00482c50(GameObject_s *o_) {
    GameObject_s *o = o_;
    i32 anim_hit = 0;
    u32 held = ((struct GAMEPAD_s *)o->p112c)->buttons_held & GAMEPAD_SPECIAL;
    u32 pressed = ((struct GAMEPAD_s *)o->p112c)->buttons_pressed & GAMEPAD_SPECIAL;
    u32 b;
    if (g_unk00933c48 == -1 || (((struct CHARACTERDATA *)o->p54)->model_flags & 0x2010)) {
        return;
    }
    b = (o->flags1418 >> 0x11) & 1;
    o->flags1418 &= ~0x20000;
    if (o->b9db == g_unk00933c48) {
        GIZDIG_s *p;
        i32 mask;
        if (((struct GIZDIG_s *)o->techno)->u72 == 1) {
            GameAudio_PlaySfx(0x88, &o->v80, 0, 0);
            if (ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
                NewBuzzFrames((nupad_s *)((struct GAMEPAD_s *)o->p112c)->bound_pad, 1, 0);
            }
        } else if (((struct GIZDIG_s *)o->techno)->u72 == 0) {
            if (((struct CHARACTERMODEL_s *)o->p50)->animations[o->s9d0] != 0 &&
                AnimListFrame(((struct CHARACTERMODEL_s *)o->p50), o->s9d0, 1) > 0.0f &&
                AnimPlaying((ANIMPACKET_s *)&o->anim_packet, o->s9d0, 1, 0) != NULL) {
                anim_hit = 1;
                if (o->b48 & 1) {
                    GameAudio_PlaySfx(0x83, &o->lower_position, 0, 0);
                    NewBuzzFrames((nupad_s *)((struct GAMEPAD_s *)o->p112c)->bound_pad, 2, 0);
                    FUN_00482bb0((struct Unklb1x_63c_a10Obj *)o, 0xba, -1);
                }
                if (o->b48 & 2) {
                    GameAudio_PlaySfx(0x84, &o->lower_position, 0, 0);
                    PlayGruntSfx(o);
                    NewBuzzFrames((nupad_s *)((struct GAMEPAD_s *)o->p112c)->bound_pad, 1, 0);
                    FUN_00482bb0((struct Unklb1x_63c_a10Obj *)o, -1, 0x12);
                }
            }
        }
        f32 dur = GizDig_GetSpeed((struct DigObjView *)o);
        dur = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1) / dur;
        mask = 0;
        if (((struct GIZDIG_s *)o->techno)->u72 == 1) {
            mask = 0x20;
        } else if (((struct GIZDIG_s *)o->techno)->u72 == 0) {
            mask = 0x10;
        }
        if (mask != 0) {
            if (PlayerItems_GetAllCarriedItemFlags(o) & mask) {
                if (Unk_005d8120((u8 *)o, mask, 0, 1, 0) == NULL) {
                    o->b9db = -1;
                    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
                    return;
                }
                p = ((struct GIZDIG_s *)o->techno);
                if (p->u76 >= p->u74) {
                    GameCam_HitJudder();
                    GameCam_Blend(g_unk00933024, 1.0f, 0.0f, 1);
                    GameAudio_PlaySfx(0x43, &((struct GIZDIG_s *)o->techno)->position, 0, 0);
                    NewBuzzFrames((nupad_s *)((struct GAMEPAD_s *)o->p112c)->bound_pad, 2, 0);
                    o->b9db = -1;
                    ((struct GIZDIG_s *)o->techno)->u70 = 1;
                    if (o->b1fc & 0x80) {
                        if (((struct GIZDIG_s *)o->techno)->u72 == 1) {
                            Hint_SetComplete(g_unk00936994);
                        } else {
                            Hint_SetComplete(g_unk00936990);
                        }
                    }
                    return;
                }
                if (((struct GIZDIG_s *)o->techno) != NULL) {
                    if (!(o->b9d9 & 1)) {
                        o->f98c = dur;
                    }
                    o->b9d9 |= 1;
                    f32 t = o->f98c - FRAMETIME;
                    o->f98c = t;
                    if ((anim_hit && (o->b48 & 2)) || (!anim_hit && t < 0.0f)) {
                        p->u76 += 1;
                    }
                    if (o->f98c < 0.0f) {
                        o->b9d9 &= ~1;
                        if (!(o->b9d9 & 2) && !held) {
                            o->b9db = -1;
                            GameCam_Blend(g_unk00933024, 1.0f, 0.0f, 1);
                        } else {
                            o->f98c = dur;
                            o->b9d9 &= ~2;
                            if (((struct GIZDIG_s *)o->techno)->u72 == 1) {
                                FUN_00482a40((struct Unk63c870Obj *)o);
                            }
                        }
                        if (pressed && o->f98c < g_unk009109fc) {
                            o->b9d9 |= 2;
                        }
                    }
                    if (held) {
                        g_unk009bd2f0 -= 0.02f;
                        if (g_unk009bd2f0 < 0.0f) {
                            g_unk009bd2f0 = 0.0f;
                        }
                        g_unk009109c4 = 2.0f;
                    } else {
                        g_unk009109c4 -= 0.4f;
                        g_unk009bd2f0 = g_unk009109c4;
                        if (g_unk009bd2f0 < 0.0f) {
                            g_unk009bd2f0 = 0.0f;
                        }
                    }
                    if ((((struct GAMEPAD_s *)o->p112c)->buttons_pressed & GAMEPAD_SPECIAL) && o->f98c < g_unk009109fc) {
                        o->b9d9 |= 2;
                    }
                }
            } else {
                o->b9db = -1;
                GameCam_Blend(g_unk00933024, 1.0f, 0.0f, 1);
            }
        } else {
            o->b9db = -1;
            GameCam_Blend(g_unk00933024, 1.0f, 0.0f, 1);
        }
        return;
    }
    if (o->b24d == 0) {
        return;
    }
    {
        i32 has_a = 0;
        i32 has_b = 0;
        i32 sel;
        if (PlayerItems_GetAllCarriedItemFlags(o) & 0x10) {
            has_a = 1;
        }
        if (PlayerItems_GetAllCarriedItemFlags(o) & 0x20) {
            has_b = 1;
        }
        if (has_a) {
            sel = has_b ? 2 : 0;
        } else if (has_b) {
            sel = 1;
        } else {
            return;
        }
        if (((i32(*)(Unk0062bf50 *, i32))IsUnk0062bf50Clear)((Unk0062bf50 *)o, 0x1c)) {
            GIZDIG_s *r = (struct GIZDIG_s *)GizDig_FindNearest((struct Unk00481800Obj *)o, (struct Unk0063b970Ctx *)WORLD, 1, sel);
            if (r != NULL) {
                FUN_00609ef0(o, (i32)r, 0x1c);
            }
        }
        GIZDIG_s *tg = NULL;
        if (o->glow_object != 0 && o->glow_kind == 0x1c) {
            tg = (GIZDIG_s *)FUN_00609a50((Unklb1x0062c390Obj *)o);
        }
        if (NetCharMatches((struct NetCharView *)o, g_unk00933c48)) {
            f32 t = o->f98c - FRAMETIME;
            o->f98c = t;
            if (t <= 0.0f) {
                o->b9db = -1;
                o->p9b0_9b0 = 0;
            }
        }
        if (tg == NULL) {
            return;
        }
        if (tg->u76 >= tg->u74) {
            tg->u70 = 1;
        }
        o->flags1418 |= 0x20000;
        if (!b) {
            if (tg->u72 == 0) {
                Unk_005d8120((u8 *)o, 0x10, 0, 1, 0);
            } else if (tg->u72 == 1) {
                Unk_005d8120((u8 *)o, 0x20, 0, 1, 0);
            }
        }
        if (o->b1fc & 0x80) {
            if (ObjLandReady(o) == 0 && !NetCharMatches((struct NetCharView *)o, g_unk00933c48)) {
                return;
            }
            tg->flags |= 0x200000;
            if (!pressed) {
                if (!NetCharMatches((struct NetCharView *)o, g_unk00933c48)) {
                    return;
                }
                if (!held) {
                    return;
                }
            }
            if (tg->u72 == 0) {
                if (Unk_005d8120((u8 *)o, 0x10, 0, 1, 1) == NULL) {
                    return;
                }
            } else if (tg->u72 == 1) {
                if (Unk_005d8120((u8 *)o, 0x20, 0, 1, 1) == NULL) {
                    return;
                }
            }
            if (tg->u72 == 0) {
                o->b9db = (i8)g_unk00933c48;
                o->s9d0 = g_unk00934a38;
            } else if (tg->u72 == 1) {
                o->b9db = (i8)g_unk00933c48;
                FUN_00482a40((struct Unk63c870Obj *)o);
            } else {
                ((struct GIZDIG_s *)o->techno)->flags &= ~0x200000;
            }
            if (o->b9db == g_unk00933c48) {
                o->flags130c &= ~0x8000;
                o->flags9e4 &= ~0x40;
                o->techno = (struct TECHNO_s *)tg;
                o->b9da = 0;
                o->b9d9 = 0;
                GameCam_Blend(g_unk00933024, 1.0f, 0.0f, 1);
            }
        }
    }
}

#include "lb1/gameapi/timer_unk.h"
struct Unklb1x0063d1c0Sys;
struct Unklb1x0063d1c0Pool;

struct Unklb1x0063d1c0Sys {
    void *p0;           // 0x00
    GIZDIG_s **visible; // 0x04
    u8 pad8[0x10 - 0x8];
    u16 visible_count; // 0x10
    u8 pad12[0x14 - 0x12];
    Unklb1x0063d1c0Pool *pool; // 0x14
};
struct Unklb1x0063d1c0Object;
struct Unklb1x0063d1c0Los;

struct Unklb1x0063d1c0Object {
    u8 pad0[0x5a - 0x0];
    u16 angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s position; // 0x80
    u8 pad8c[0xb78 - 0x8c];
    Unklb1x0063d1c0Los *los; // 0xb78
    u8 padb7c[0x1574 - 0xb7c];
    GIZDIG_s *target;             // 0x1574
    GAMEANIMOBJ_s *target_object; // 0x1578
};

// from lb1 gameapi/gizdig_unk.cpp
static void FUN_0063d8e0(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up) {
    NuMtxLookAtD3D(mtx, eye, center, up);
}

struct Unklb1x0063d1c0Target;

struct Unklb1x0063d1c0Target {
    GIZDIG_s *dig;       // 0x00
    GAMEANIMOBJ_s *anim; // 0x04
    f32 distance;        // 0x08
    i32 index;           // 0x0c
};
struct Unklb1x0063c2b0A;
struct Unklb1x0063c2b0Anim;

struct Unklb1x0063c2b0A {
    u8 pad0[0x34 - 0x0];
    Unklb1x0063c2b0Anim *anim; // 0x34
    u8 pad38[0x9c - 0x38];
    u32 flags; // 0x9c
};
struct Unklb1x0063c2b0B;

struct Unklb1x0063c2b0B {
    u8 pad0[0x15b8 - 0x0];
    u16 id; // 0x15b8
};

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern Unklb1x0063d1c0Target g_unk009bd618[384];

struct Unklb1x0063d1c0Pool {
    u8 pad0[0x8 - 0x0];
    GAMEANIMOBJ_s *objects; // 0x08
};

struct Unklb1x0063d1c0Los {
    u32 clear_bits[0x30 / 4]; // 0x00
    u32 queried_at[1];        // 0x30
};

extern TIMER_s g_unk00a90ca8;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);

struct Unklb1x0063c2b0Data {
    u8 pad0[0x2 - 0x0];
    u16 id; // 0x02
};

// from lb1 gameapi/gizdig_unk.cpp
i32 FUN_004836a0(Unklb1x0063d1c0Sys *system, Unklb1x0063d1c0Object *object) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        FUN_0063d8e0(0, 0, 0, 0);
    }
    Unklb1x0063d1c0Target *best = NULL;
    Unklb1x0063d1c0Target *oldest = NULL;
    Unklb1x0063d1c0Target *record;
    f32 best_distance = 1000000000.0f;
    f32 oldest_time = 1000000000.0f;
    f32 distance;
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
    object->target = NULL;
    object->target_object = NULL;
    facing.x = NuSinApprox(object->angle);
    facing.z = NuCosApprox(object->angle);

    for (i = 0; i < system->visible_count; ++i) {
        GIZDIG_s *dig = system->visible[i];
        if (!dig->visible || !dig->active || dig->u70 != 0 || dig->anim_set == NULL || dig->p3c != NULL || dig->p40 != NULL) {
            continue;
        }
        if (GizDig_ObjAnimComplete((DigUserView_s *)dig)) {
            continue;
        }
        if (Unk_HasMatchingListId((UnkIdObj *)(Unklb1x0063c2b0A *)dig, (UnkIdSrc *)(Unklb1x0063c2b0B *)object)) {
            continue;
        }
        distance = NuVecDistSqr(&dig->v28, &object->position, &delta);
        if (distance > dig->f44 * dig->f44) {
            continue;
        }
        if (dig->flags58 & 0x400) {
            GAMEANIMOBJ_s *animation;
            for (animation = dig->anim_set->objects; animation != NULL; animation = animation->next) {
                if (animation->flags20 & 1) {
                    continue;
                }
                nuvec_s *draw_position = NuSpecialGetDrawPos(&animation->special);
                distance = NuVecDistSqr(draw_position, &object->position, &delta);
                if (delta.x * facing.x + delta.z * facing.z < 0.0) {
                    continue;
                }
                g_unk009bd618[count].distance = distance;
                g_unk009bd618[count].dig = dig;
                g_unk009bd618[count].anim = animation;
                g_unk009bd618[count].index = animation - system->pool->objects;
                ++count;
            }
        } else {
            if (delta.x * facing.x + delta.z * facing.z < 0.0) {
                continue;
            }
            g_unk009bd618[count].distance = distance;
            g_unk009bd618[count].dig = dig;
            g_unk009bd618[count].anim = NULL;
            if (dig->anim_set->objects != NULL) {
                g_unk009bd618[count].index = dig->anim_set->objects - system->pool->objects;
            } else {
                g_unk009bd618[count].index = -1;
            }
            ++count;
        }
    }

    if (object->los != NULL) {
        i32 i = 0;
        for (record = g_unk009bd618; i < count; ++i, ++record) {
            if ((f32)object->los->queried_at[record->index] < oldest_time) {
                oldest_time = (f32)object->los->queried_at[record->index];
                oldest = record;
            }
        }
        if (oldest != NULL) {
            object->los->queried_at[oldest->index] = (*(u32 *)&g_unk00a90ca8.update_count);
            if (oldest->dig->flags58 & 0x800) {
                object->los->clear_bits[oldest->index >> 5] &= ~(1u << (oldest->index & 31));
                if (oldest->anim != NULL) {
                    nuvec_s *draw_position = NuSpecialGetDrawPos(&oldest->anim->special);
                    NuVecSub(&direction, draw_position, &object->position);
                    if (NewRayCastScaleYMask(&object->position, &direction, 0.0f, 1.0f, 0, 0) != 0) {
                        if (TerrainPlatId() != -1 && (i16)((Unklb1x0063c2b0Data *)oldest->anim->object_data)->id == TerrainPlatId()) {
                            object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                        }
                    } else {
                        object->los->clear_bits[oldest->index >> 5] |= 1u << (oldest->index & 31);
                    }
                } else {
                    GAMEANIMOBJ_s *animation;
                    NuVecSub(&direction, &oldest->dig->position, &object->position);
                    if (NewRayCastScaleYMask(&object->position, &direction, 0.0f, 1.0f, 0, 0) != 0) {
                        if ((oldest->dig->flags & 0x200) && TerrainPlatId() != -1) {
                            for (animation = oldest->dig->anim_set->objects; animation != NULL; animation = animation->next) {
                                if ((i16)((Unklb1x0063c2b0Data *)animation->object_data)->id == TerrainPlatId()) {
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
    record = g_unk009bd618;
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
        object->target = best->dig;
        object->target_object = best->anim;
    }
    return 0;
}

struct Unk63ca10Model {
    char pad0[0xc];
    i32 *anims; // 0x0c
};

struct Unk63ca10Info {
    char pad0[4];
    u32 flags; // 0x04
};

struct Unk63ca10Target {
    u8 pad0[0x10 - 0x0];
    nuvec_s pos;
    u8 pad1c[0x70 - 0x1c];
    u16 w70;
    u16 mode;
    u16 w74;
    u16 w76;
    u8 pad78[0x9c - 0x78];
    u32 d9c;
};

struct Unk63ca10Pad {
    void *pad;   // 0x00
    u32 held;    // 0x04
    u32 pressed; // 0x08
};

struct Unk63ca10Obj {
    u8 gap0[0x8 - 0x0];
    u8 packet[0x40 - 8];
    u8 pad40[0x48 - 0x40];
    u8 f48;
    u8 pad49[0x50 - 0x49];
    Unk63ca10Model *model;
    Unk63ca10Info *info;
    u8 pad58[0x80 - 0x58];
    nuvec_s pos80;
    u8 pad8c[0x19c - 0x8c];
    nuvec_s pos19c;
    u8 pad1a8[0x1fc - 0x1a8];
    u8 f1fc;
    u8 pad1fd[0x246 - 0x1fd];
    u16 angle;
    u8 pad248[0x24d - 0x248];
    u8 b24d;
    u8 pad24e[0x980 - 0x24e];
    f32 f980;
    u8 pad984[0x9a8 - 0x984];
    Unk63ca10Target *target;
    u8 pad9ac[0x9b0 - 0x9ac];
    i32 d9b0;
    u8 pad9b4[0x9ba - 0x9b4];
    i16 s9ba;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 b9c3;
    u8 b9c4;
    i8 b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 d9cc;
    u8 pad9d0[0xb4c - 0x9d0];
    i32 db64;
    u8 padb50[0xb6a - 0xb50];
    u8 bb82;
    u8 padb6b[0x1114 - 0xb6b];
    Unk63ca10Pad *pad;
    u8 pad1118[0x1288 - 0x1118];
    u32 d1288;
    u8 pad128c[0x137c - 0x128c];
    u32 d137c;
    u8 pad1380[0x150c - 0x1380];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

extern u32 g_unk00933130;
extern i32 g_unk009604cc;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void FUN_0063c990(Unk63ca10Obj *o, i32 debris, i32 part);
extern i32 g_unk00966638;
void PlayGruntSfx(GameObject_s *object);
extern i32 g_unk009622f4;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void GameCam_HitJudder(void);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960df4;
extern i32 g_unk00960df0;
void FUN_0063c870(Unk63c870Obj *o);
extern f32 g_unk0096570c;
extern f32 g_unk00aced18;
extern f32 g_unk009656d4;
struct Unk0062bf50;
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_0062c880(char *obj, i32 item, i32 flag);
struct Unk0062c3c0Target;
struct Unk0062c3c0Obj;
Unk0062c3c0Target *FUN_0062c3c0(Unk0062c3c0Obj *o);
i32 NetCharMatches(struct NetCharView *p, i32 v);
i32 ObjLandReady(GameObject_s *obj);
extern i16 g_unk00961948;

void FUN_00482c50(GameObject_s *o_);

// from lb1 gameapi/unk_00639330.cpp
void Unk_00483f70(void) {
}

struct Unk00484090Obj {
    u8 pad0[0xb74 - 0x0];
    void *fb90;
};

void Unk_InlineUser_00482bb0(Unklb1x_63c_a10Obj *o, i32 debris, i32 part) {
    FUN_00482bb0(o, debris, part);
}
