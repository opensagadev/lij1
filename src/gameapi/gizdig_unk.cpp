// gameapi/gizdig_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

// FUNCTION: LEGOINDY 0x00480a60
static f32 NuSinApprox(i32 angle);

extern "C" void *memset(void *dst, int value, unsigned int size);

struct Unklb1x0063af50Obj {
    u8 pad0[0xb90];
    void *fb90;
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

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

i32 NuFParGetWord(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);

i32 GetSfxId(char *name);
// GLOBAL: LEGOINDY 0x009109d0
extern i32 GizDigSFX_load_version;
// GLOBAL: LEGOINDY 0x009bd2f8
extern GIZDIG_s *GizDigSFX_dig;

// FUNCTION: LEGOINDY 0x00480c80
void GizDigSFX_processsfx(NUFPAR *parser) {
    if (GizDigSFX_dig != 0 && NuFParGetWord(parser) && GizDigSFX_dig->sfx_process == -1) {
        GizDigSFX_dig->sfx_process = GetSfxId(parser->word_buf);
    }
}

// FUNCTION: LEGOINDY 0x00480ce0
void GizDigSFX_completesfx(NUFPAR *parser) {
}

// FUNCTION: LEGOINDY 0x00480cf0
void GizDigSFX_returnsfx(NUFPAR *parser) {
}

// The gizmo callbacks (Mac GizDigs_* / GizmoDig_*), named by their
// RegisterGizmo 0x63c750 slot.

#include "lb1/legogame/leveldata_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZDIGPROGRESS_s {
    u32 active[4];  // 0x00
    u32 visible[4]; // 0x10
    u32 a20[4];     // 0x20, flags bit 10
    u32 a30[4];     // 0x30, flags bit 12
    u32 a40[4];     // 0x40, flags bit 15
} GIZDIGPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void GameAnimSet_SetVisibility(GAMEANIMSET_s *parts, i32 visible);

i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *parts);

void GameAnimSet_EvaluateState(GAMEANIMSET_s *parts);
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

void GizDigUnk00480ea0(GIZDIG_s *dig);

// FUNCTION: LEGOINDY 0x00480e50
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

// FUNCTION: LEGOINDY 0x00480ea0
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

// FUNCTION: LEGOINDY 0x00480f50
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

// FUNCTION: LEGOINDY 0x00480f90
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

// FUNCTION: LEGOINDY 0x00481230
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

// FUNCTION: LEGOINDY 0x004812a0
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

// Not paired with a LIJ1 address: the functions here need it.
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
        sys->digs[i].anim_set =
            (GAMEANIMSET_s *)GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool, world->game_anim_sys);
    }
    world->giz_dig_sys = sys;
    return sys;
}

// FUNCTION: LEGOINDY 0x00481430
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

// FUNCTION: LEGOINDY 0x004814f0
void GizDig_SetVisibility(GIZDIG_s *dig, i32 visible) {
    if (dig != NULL) {
        GameAnimSet_SetVisibility(dig->anim_set, visible);
        dig->visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x00481540
void GizmoDig_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        GizDig_SetVisibility((GIZDIG_s *)gizmo->object, visible);
    }
}

// FUNCTION: LEGOINDY 0x00481590
nuvec_s *GizmoDig_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZDIG_s *)gizmo->object)->position;
    }
    return NULL;
}

void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);

// FUNCTION: LEGOINDY 0x004815b0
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

// FUNCTION: LEGOINDY 0x00481690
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

struct Unk0063b970Ctx {
    char pad0[0x47c0];
    struct Unklb1x0063b970Sys *sys;
};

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

struct Unklb1x0063b970Sys {
    Unk0063b970Elem2 *elems;
    char pad4[0xe - 4];
    u16 count;
};

struct Unklb1x0063b970Player {
    char pad0[0x1fc];
    u8 b1fc;
    char pad1fd[0x9bc - 0x1fd];
    void *p9bc;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

// Not paired with a LIJ1 address: the functions here need it.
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

struct DigDebrisEntry {
    i32 effect; // 0x00
    u8 pad4[0x14 - 4];
};

struct DigDebrisSys {
    u8 pad0[8];
    DigDebrisEntry *entries; // 0x08
};

// GLOBAL: LEGOINDY 0x009109c8
extern i32 dig_gizmotype_id;

struct HINT_s {
    i16 id; // 0x00
    u8 pad2[0x16 - 2];
    u8 b16; // 0x16
};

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
    char pad0[0x15b8];
    u16 id;
};

// FUNCTION: LEGOINDY 0x004823b0
i32 GizDigs_AngleTodig(nuvec_s *pos, GIZDIG_s *dig) {
    return NuAtan2D(dig->position.x - pos->x, dig->position.z - pos->z);
}

// FUNCTION: LEGOINDY 0x00482400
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

// FUNCTION: LEGOINDY 0x00482440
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

// FUNCTION: LEGOINDY 0x004824e0
i32 GizDigs_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->maxdig;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00482500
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

// FUNCTION: LEGOINDY 0x00482580
char *GizmoDig_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZDIG_s *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x004825a0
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

// FUNCTION: LEGOINDY 0x00482630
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

// FUNCTION: LEGOINDY 0x00482670
i32 GizmoDig_GetNumOutputs(GIZMO *gizmo) {
    return 3;
}

// FUNCTION: LEGOINDY 0x00482680
void *GizDigs_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(GIZDIGPROGRESS));
}

// FUNCTION: LEGOINDY 0x004826a0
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

// FUNCTION: LEGOINDY 0x00482700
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

i32 GizDigs_Load(void *world, void *sys);

void GizDigs_Reset(void *world, void *sys, void *progress);

void GizDigs_LateUpdate(void *world, void *sys, f32 dt);

void GizDigs_Draw(void *world, void *sys, f32 dt);
// GLOBAL: LEGOINDY 0x009109c8
i32 dig_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x004828d0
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

struct DigPlayerData {
    char pad0[0x72];
    i16 mode;
};

struct DigObjView {
    char pad0[0x1fc];
    u8 flags;
    char pad1[0x9bc - 0x1fd];
    DigPlayerData *player;
};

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
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

extern nuvec_s g_unk00910a00;

extern struct APIDEBRISSYS_s;

i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

extern struct partdebrissys_s;

void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);

// from lb1 gameapi/gizdig_unk.cpp
// FUNCTION: LEGOINDY 0x00482bb0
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

void Unk_InlineUser_00482bb0(Unklb1x_63c_a10Obj *o, i32 debris, i32 part) {
    FUN_00482bb0(o, debris, part);
}
