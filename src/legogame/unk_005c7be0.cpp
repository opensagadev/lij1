// legogame/unk_005c7be0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i16 g_unk0093499c = -1;
i16 g_unk009349a0 = -1;
i16 g_unk009349a4 = -1;
i16 g_unk009349a8 = -1;
i16 g_unk009349ac = -1;
i16 g_unk009349b0 = -1;
i16 g_unk009349b4 = -1;
i16 g_unk009349b8 = -1;
i16 g_unk009349bc = -1;
i16 g_unk009349c0 = -1;
i16 g_unk009349c4 = -1;
i16 g_unk009349c8 = -1;
i16 g_unk009349cc = -1;
i16 g_unk009349d0 = -1;
i16 g_unk009349d4 = -1;
i16 g_unk009349d8 = -1;
i16 g_unk009349dc = -1;
i16 g_unk009349e0 = -1;
i16 g_unk00934a14 = -1;
i16 g_unk00934a18 = -1;
i16 g_unk00934a1c = -1;
i16 g_unk00934a20 = -1;
i16 g_unk00934a24 = -1;
i16 g_unk00934a28 = -1;
i16 g_unk00934a2c = -1;
i16 g_unk00934a30 = -1;
i16 g_unk00934a34 = -1;
i16 g_unk00934a38 = -1;
i16 g_unk00934a3c = -1;
i16 g_unk00934a40 = -1;
i16 g_unk00934a44 = -1;
i16 g_unk00934a48 = -1;
i16 g_unk00934a4c = -1;
i16 g_unk00934a50 = -1;
i16 g_unk00934a54 = -1;
i16 g_unk00934a58 = -1;
i16 g_unk00934a5c = -1;
i16 g_unk00934a60 = -1;
i16 g_unk00934a64 = -1;
i16 LEGOACT_SUPERCARRY_IDLE = -1;
i16 LEGOACT_SUPERCARRY_WALK = -1;
i16 LEGOACT_SUPERCARRY_THROW = -1;
i16 LEGOACT_SUPERCARRY_PUTDOWN = -1;
i16 LEGOACT_SUPERCARRY_BASH = -1;
i16 LEGOACT_SUPERCARRY_JUMP = -1;
i16 LEGOACT_SUPERCARRY_LAND = -1;
i16 g_unk00934a84 = -1;
i16 LEGOACT_SUPERCARRY_FALLLAND = -1;
i16 g_unk00934a90 = -1;
i16 g_unk00934a94 = -1;
i16 g_unk00934a98 = -1;
i16 g_unk00934a9c = -1;
i16 g_unk00934aa0 = -1;
i16 g_unk00934aa4 = 1;
i16 g_unk00934aa8 = -1;
i16 g_unk00934aac = -1;
i16 g_unk00934ab0 = -1;
i16 g_unk00934ab8 = -1;
i16 g_unk00934abc = -1;
i16 g_unk00934ac0 = -1;
i16 g_unk00934ac4 = -1;
i16 g_unk00934ac8 = -1;
i16 g_unk00934acc = -1;
i16 g_unk00934ad0 = -1;
i16 g_unk00934ad4 = -1;
i16 g_unk00934ad8 = -1;
i16 g_unk00934adc = -1;
i16 g_unk00934ae0 = -1;
i16 g_unk00934ae4 = -1;
i16 g_unk00934ae8 = -1;
i16 g_unk00934aec = -1;
i16 g_unk00934af0 = -1;
i16 g_unk00934af4 = -1;
i16 g_unk00934af8 = -1;
i16 g_unk00934afc = -1;
i16 g_unk00934b00 = -1;
i16 g_unk00934b04 = -1;
i16 g_unk00934b08 = -1;
i16 g_unk00934b0c = -1;
i16 g_unk00934b10 = -1;
i16 g_unk00934b14 = -1;
i16 g_unk00934b18 = -1;
i16 g_unk00934b1c = -1;
i16 g_unk00934b20 = -1;
i16 g_unk00934b24 = -1;
i16 g_unk00934b28 = -1;
i16 g_unk00934b2c = -1;
i16 g_unk00934b30 = -1;
i16 g_unk00934b34 = -1;
i16 g_unk00961a48 = -1;
i16 g_unk00934b3c = -1;
i16 g_unk00934b40 = -1;
i16 g_unk00934b44 = -1;
i16 g_unk00934b48 = -1;
i16 g_unk00934b4c = -1;
i16 g_unk00934b50 = -1;
i16 g_unk00934b54 = -1;
i16 g_unk00934b58 = -1;
i16 g_unk00934b5c = -1;
i16 g_unk00934b60 = -1;
i16 g_unk00934b64 = -1;
i16 g_unk00934b68 = -1;
i16 g_unk00934b6c = -1;
i16 g_unk00934b70 = -1;
i16 g_unk00934b74 = -1;
u16 g_unk00934b78 = 0xffff;
u16 g_unk00934b7c = 0xffff;
i16 g_unk00934b80 = -1;
i16 g_anim00934b84 = -1;
i16 g_unk00934b88 = -1;
i16 g_unk00934b8c = -1;
i16 g_unk00934b90 = -1;
i16 g_unk00934b94 = -1;
i16 g_unk00934b98 = -1;
i16 g_unk00934b9c = -1;
i16 g_unk00934ba0 = -1;
i16 g_unk00934ba4 = -1;
i16 g_unk00934ba8 = -1;
i16 g_unk00934bac = -1;
i16 g_unk00934bb0 = -1;
i16 g_unk00961ac8 = -1;
i16 g_unk00934bb8 = -1;
i16 g_unk00934bbc = -1;
i16 g_unk00934bc0 = -1;
i16 g_unk00934bc4 = -1;
i16 g_unk00934bc8 = -1;
i32 g_unk00934bcc = 1;

typedef struct TUBE_s {
    char name[0x10];  // 0x00
    u32 special[3];   // 0x10, nuhspecial_s
    nuvec_s position; // 0x1c
    f32 f28;          // 0x28
    f32 height;       // 0x2c
    f32 radius;       // 0x30
    f32 f34;          // 0x34
    f32 top;          // 0x38
    f32 radius_sq;    // 0x3c
    u8 active : 1;    // 0x40
    u8 visible : 1;   // 0x40 bit 1
    u8 b2 : 1;
    u8 reversed : 1; // 0x40 bit 3
    u8 b4 : 1;       // 0x40 bit 4
    u8 b5 : 1;       // 0x40 bit 5
    u8 pad41[0x44 - 0x41];
    u32 occupied_object_masks[2]; // 0x44
} TUBE;

typedef struct TUBEPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
} TUBEPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
static char *Tube_OutputName = "Active";

void *Tubes_ReserveBufferSpace(void *world_ptr);

void Tube_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->active = active != 0;
    }
}

i32 Tube_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->visible = visible != 0;
    }
}

void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr);

void Tubes_Draw(void *world, void *unused, f32 dt);

i32 Tubes_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_tubes;
    }
    return 0;
}

void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->tube_count; i++) {
        if (NuStrLen(world->tubes[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
        }
    }
}

char *Tube_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    TUBE *tube = (TUBE *)gizmo->object;
    if (tube->visible && tube->active) {
        return 1;
    }
    return 0;
}

char *Tube_GetOutputName(GIZMO *gizmo, i32 output) {
    return Tube_OutputName;
}

i32 Tube_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

void Tubes_ClearProgress(void *world, void *progress_ptr) {
    TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->visible[0] = 0xffffffff;
        progress->active[0] = 0xffffffff;
    }
}

void Tubes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Tubes_ClearProgress(NULL, progress);
    if (world != NULL && world->tubes != NULL) {
        TUBE *tube = world->tubes;
        for (i32 i = 0; i < world->tube_count; i++, tube++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!tube->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!tube->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

nuvec_s *Tube_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((TUBE *)gizmo->object)->position;
}

struct Unk005e54c0A {
    char pad0[0x80];
    f32 f80;
    char pad84[4];
    f32 f88;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1dc - 0x18c];
    f32 f1dc;
};

struct Unk005e54c0B {
    char pad0[0x1c];
    f32 f1c;
    f32 f20;
    f32 f24;
    char pad28[0x2c - 0x28];
    f32 f2c;
    char pad30[4];
    f32 f34;
};

// from lb1 gameapi/unk_005e4dd0.cpp
i32 FUN_005c7d90(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force) {
    if (b == 0 || a == 0) {
        return 0;
    }
    if (force == 0) {
        if (a->f188 < b->f20) {
            return 0;
        }
        if (a->f17c > b->f34) {
            return 0;
        }
    }
    f32 dx = a->f80 - b->f1c;
    f32 dz = a->f88 - b->f24;
    f32 d2 = dx * dx + dz * dz;
    f32 r = a->f1dc + b->f2c;
    if (d2 > r * r) {
        return 0;
    }
    if (out != 0) {
        *out = d2;
    }
    return 1;
}

struct Unk5e5570P24 {
    char pad0[0x13c];
    u32 flags; // 0x13c
};

struct Unk5e5570P54 {
    char pad0[0x24];
    Unk5e5570P24 *p24; // 0x24
};

struct Unk5e5570Obj {
    char pad0[0x54];
    Unk5e5570P54 *p54; // 0x54
    char pad58[0x80 - 0x58];
    f32 x80;
    f32 y80;
    f32 z80;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1dc - 0x18c];
    f32 radius;
};

i32 FUN_005c7d90(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force);

// from lb1 gameapi/unk_005e4dd0.cpp
TUBE *FUN_005c7e40(WORLDINFO_s *world, Unk5e5570Obj *object, i32 ignore_height) {
    TUBE *tube = world->tubes;
    i32 index;

    if (tube != NULL) {
        for (index = 0; index < world->tube_count; ++index, ++tube) {
            if (tube->visible && tube->active && !tube->b2 && FUN_005c7d90(object, tube, NULL, ignore_height) != 0) {
                return tube;
            }
        }
    }
    return NULL;
}

struct BitsObj005c7ea0 {
    u8 pad0[0x44 - 0x0];
    u32 bits[1];
};

// from lb1 gameapi/unk_005e4dd0.cpp
void BitsObj005c7ea0Set(BitsObj005c7ea0 *o, i32 idx) {
    o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

struct BitsObj005e57f0 {
    u8 pad0[0x44 - 0x0];
    u32 bits[1];
};

// from lb1 gameapi/unk_005e4dd0.cpp
i32 BitsObj005e57f0Test(BitsObj005e57f0 *o, i32 idx) {
    return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

struct CHARCONTEXTINFO_5c7f00 { // size 0x10
    void *p0;
    void *p4;
    u64 flags; // 0x08
};

extern CHARCONTEXTINFO_5c7f00 *CInfo;
extern i32 g_unk00933bf4;
extern i32 g_unk00933bf8;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void Player_ClearContext(GameObject_s *object, i32 a);

void FUN_005c7f00(GameObject_s *object, WORLDINFO_s *world) {
    if (g_unk00933bf8 != -1 && object->b9db == g_unk00933bf8 && object->techno != NULL) {
        if (FUN_005c7d90((Unk005e54c0A *)object, (Unk005e54c0B *)object->techno, NULL, 0) == 0) {
            object->techno = NULL;
        }
        return;
    }
    if (g_unk00933bf4 == -1) {
        return;
    }
    if (object->b9db == g_unk00933bf4) {
        if (object->techno == NULL || FUN_005c7d90((Unk005e54c0A *)object, (Unk005e54c0B *)object->techno, NULL, 0) == 0) {
            object->b9db = -1;
        }
        return;
    }
    if (CInfo[object->b9db].flags & 0x400000) {
        return;
    }
    TUBE *tube = world->tubes;
    if (tube == NULL) {
        return;
    }
    for (i32 i = 0; i < world->tube_count; i++, tube++) {
        if (tube->visible && tube->active && !tube->b2 &&
            (FUN_005c7d90((Unk005e54c0A *)object, (Unk005e54c0B *)tube, NULL, 0) != 0 || (object->i9ac == 5 && object->p9b0_9b0 != NULL))) {
            if (g_unk00933bf8 != -1 && object->b9db == g_unk00933bf8) {
                object->techno = (struct TECHNO_s *)tube;
            } else {
                Player_ClearContext(object, 0);
                object->techno = (struct TECHNO_s *)tube;
                object->b9db = g_unk00933bf4;
                object->b131c = 0;
                if ((object->flags1fc & 0x80) && tube->radius_sq == 0.0f) {
                    tube->radius_sq = 4.0f;
                    GameAudio_PlaySfx(6, &object->v80, 0, 0);
                }
            }
            return;
        }
    }
}

extern i32 g_unk00933bf4;
extern i32 g_unk00933bf8;

// from lb1 gameapi/unk_005e4da0.cpp
i32 FUN_005c81f0(GameObject_s *o) {
    if (g_unk00933bf4 != -1 && o->b9db == g_unk00933bf4) {
        return 1;
    }
    if (g_unk00933bf8 != -1 && o->b9db == g_unk00933bf8 && o->techno != 0) {
        return 1;
    }
    return 0;
}

int NuSpecialExistsFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct GAMECHARACTERDATA_s {
    u8 pad0[0xf8 - 0x0];
    u32 flags144;
    u8 padfc[0x1cc - 0xfc];
};

extern GAMECHARACTERDATA_s *GCDataList;
i32 FUN_005e5570(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force);
i32 NuAtan2D(f32 dx, f32 dy);

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern "C" f32 NuFsqrt(f32 f);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void BitsObj005e57f0Set(BitsObj005e57f0 *o, i32 idx);

typedef struct TUBE_s_5c8230 {
    char name[0x10];
    u32 special[3];
    nuvec_s position;
    f32 height;
    f32 radius;
    f32 f34;
    f32 top;
    f32 radius_sq;
    f32 f3c;
    u8 active : 1;
    u8 visible : 1;
    u8 b2 : 1;
    u8 reversed : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 pad41[0x44 - 0x41];
    u32 occupied_object_masks[2];
} TUBE_s_5c8230;

// from lb1 gameapi/unk_005e4dd0.cpp
static void Tubes_Update(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TUBE_s_5c8230 *tube;
    i32 i;
    i32 j;
    if (world == NULL || world->tubes == NULL) {
        return;
    }
    tube = (TUBE_s_5c8230 *)world->tubes;
    for (i = 0; i < world->tube_count; ++i, ++tube) {
        if (NuSpecialExistsFn((nuhspecial_s *)tube->special)) {
            tube->position = *NuSpecialGetDrawPos((nuhspecial_s *)tube->special);
        }
        if (tube->f3c > 0.0f) {
            tube->f3c -= dt;
        }
        if (tube->f3c < 0.0f) {
            tube->f3c = 0.0f;
        }
        if (tube->b2 && tube->active && tube->visible) {
            GameObject_s *object;
            GameAudio_PlaySfx(0x37, &tube->position, 0, 0);
            object = (GameObject_s *)Obj;
            for (j = 0; j < HIGHGAMEOBJECT; ++j, ++object) {
                f32 distance;
                f32 tx;
                f32 tz;
                f32 inverse;
                u16 angle;
                if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 || object->b257 != 0 ||
                    !(object->p54->model_flags & 0x10) || (GCDataList[object->type15b0].flags144 & 0x400)) {
                    continue;
                }
                nuvec_s *object_pos = &object->v80;
                if (FUN_005c7d90((Unk005e54c0A *)object, (Unk005e54c0B *)tube, &distance, 0) == 0) {
                    continue;
                }
                tx = tube->position.x - object_pos->x;
                tz = tube->position.z - object_pos->z;
                angle = (u16)NuAtan2D(tx, tz);
                object->v200.x = NuSinApprox(angle);
                object->v200.z = NuCosApprox(angle);
                object->context_target_position = &tube->position;
                if (BitsObj005e57f0Test((BitsObj005e57f0 *)tube, object->b259) != 0 || object->contact_count == 0 ||
                    !(distance < 0.1224999949336052)) {
                    continue;
                }
                f32 ny = NuFabs(object->contact_normal.y);
                if (ny < NuSinApprox(0x78e3)) {
                    inverse = 1.0f / NuFsqrt(distance);
                    tx *= inverse;
                    tz *= inverse;
                    if (tx * object->contact_normal.x + tz * object->contact_normal.z < -NuSinApprox(0x471c)) {
                        GameAudio_PlaySfx(0x37, object_pos, GameAudio_GetPlrSfxBits(object), 0);
                        BitsObj005e57f0Set((BitsObj005e57f0 *)tube, object->b259);
                    }
                }
            }
        }
        memset(tube->occupied_object_masks, 0, sizeof(tube->occupied_object_masks));
    }
}

void Unk_InlineUser_005c8230(void *world_ptr, void *unused, f32 dt) {
    Tubes_Update(world_ptr, unused, dt);
}

i32 Tubes_Load(void *world, void *unused);

static void Tubes_Update(void *world, void *unused, f32 dt);

inline NUVEC4 operator*(f32 s, const NUVEC4 &v) {
    NUVEC4 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}
struct GameObject_s;

ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
    static char *name = "Tube";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(TUBEPROGRESS);
    addtype.fns.get_max_gizmos_fn = Tubes_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Tubes_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Tubes_Update;
    addtype.fns.draw_fn = Tubes_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Tube_GetGizmoName;
    addtype.fns.get_output_fn = Tube_GetOutput;
    addtype.fns.get_output_name_fn = Tube_GetOutputName;
    addtype.fns.get_num_outputs_fn = Tube_GetNumOutputs;
    addtype.fns.activate_fn = Tube_Activate;
    addtype.fns.activate_rev_fn = Tube_ActivateRev;
    addtype.fns.set_visibility_fn = Tube_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Tube_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Tubes_AllocateProgressData;
    addtype.fns.clear_progress_fn = Tubes_ClearProgress;
    addtype.fns.store_progress_fn = Tubes_StoreProgress;
    addtype.fns.reset_fn = Tubes_Reset;
    addtype.fns.reserve_buffer_space_fn = Tubes_ReserveBufferSpace;
    addtype.fns.load_fn = Tubes_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}

struct HeadAnimCfg {
    u32 pad0;
    u32 flags; // 0x04
    u32 pad8[7];
    u8 event[4]; // 0x24
};

struct HeadModel {
    u32 pad0[2];
    HeadAnimCfg **configs; // 0x08
    void **anims;          // 0x0c
};

struct HeadGameChar {
    u8 pad0[0x8c - 0x0];
    f32 head_yaw_limit;   // 0x8c
    f32 head_pitch_limit; // 0x90
    f32 head_turn_rate;   // 0x94
    f32 lean_max;         // 0x98
    f32 lean_min;         // 0x9c
    u32 pada0[20];
    u8 padf0[0xfc - 0xf0];
    u32 flags148; // 0xfc
    u8 pad100[0x196 - 0x100];
    i8 head_locator; // 0x196
    u8 pad197[0x1a2 - 0x197];
    i8 head_joint;    // 0x1a2
    i8 cloak_joint;   // 0x1a3
    i8 cloak_joint_2; // 0x1a4
};

struct HeadCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad8[7];
    HeadGameChar *gc; // 0x24
};

struct HeadJoint {
    f32 rx, ry, rz;
    u32 pad0c[6];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;
};

struct HeadObj {
    u32 pad0[2];
    f32 time_a; // 0x08
    f32 time_b; // 0x0c
    u32 pad10[10];
    u8 pflags;     // 0x38
    u8 blending;   // 0x39
    i16 blend_src; // 0x3a
    i16 blend_tgt; // 0x3c
    i16 anim;      // 0x3e
    u32 pad40[4];
    HeadModel *model;    // 0x50
    HeadCharData *cdata; // 0x54
    u32 pad58[0x260];
    u8 pad9d8[3];
    i8 context; // 0x9db
    u32 pad9dc[0x6f];
    numtx_s loc[32]; // 0xb98
    u32 pad1398[30];
    u32 flags1410; // 0x1410
    u32 pad1414[23];
    HeadJoint ovr[3]; // 0x1470
    nuvec_s *target;  // 0x150c
    nuvec_s pos;      // 0x1510
    f32 f151c;
    f32 f1520;
    u32 pad1524[27];
    i8 pad1590;
    i8 prio; // 0x1591
    u8 pad1592[0x15c5 - 0x1592];
    u8 count; // 0x15c5
};

void PlayFootStepSfx(GameObject_s *object);

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 legogame/unk_005c7be0.cpp
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_005c86b0(f32 *v, f32 a) {
    NuVec4Set(v, a, a, a, a);
}

void AddFootSteps(HeadObj *object) {
    HeadAnimCfg *config;
    i32 valid_interval;
    i32 crossed;
    f32 frame;
    f32 previous;
    f32 current;
    i32 index;
    if (object->blending != 0) {
        return;
    }
    index = object->anim;
    if (index == -1 || object->model->anims[index] == NULL) {
        return;
    }
    config = object->model->configs[index];
    if ((config->flags & 0x100) == 0) {
        return;
    }
    previous = object->time_b;
    current = object->time_a;
    if (current == previous) {
        return;
    }
    crossed = 0;
    valid_interval = 0;
    if ((object->pflags & 2) != 0) {
        if (previous > current) {
            valid_interval = 1;
        }
    } else if (previous < current) {
        valid_interval = 1;
    }
    if ((config->flags & 0x800) != 0) {
        frame = (f32)config->event[0];
        if (frame >= 1.0f && valid_interval) {
            if (frame <= current) {
                if (previous > current) {
                    crossed = 1;
                } else if (frame > previous) {
                    crossed = 1;
                }
            } else if (previous > current) {
                if (frame > previous) {
                    crossed = 1;
                }
            }
        }
    }
    if ((config->flags & 0x800) != 0) {
        frame = (f32)config->event[1];
        if (frame >= 1.0f && valid_interval) {
            if (frame <= current) {
                if (previous > current) {
                    crossed = 1;
                } else if (frame > previous) {
                    crossed = 1;
                }
            } else if (previous > current) {
                if (frame > previous) {
                    crossed = 1;
                }
            }
        }
    }
    frame = (f32)config->event[2];
    if (frame >= 1.0f && valid_interval) {
        if (frame <= current) {
            if (previous > current) {
                crossed = 1;
            } else if (frame > previous) {
                crossed = 1;
            }
        } else if (previous > current) {
            if (frame > previous) {
                crossed = 1;
            }
        }
    }
    frame = (f32)config->event[3];
    if (frame >= 1.0f && valid_interval) {
        if (frame <= current) {
            if (previous > current) {
                crossed = 1;
            } else if (frame > previous) {
                crossed = 1;
            }
        } else if (previous > current) {
            if (frame > previous) {
                crossed = 1;
            }
        }
    }
    if (crossed) {
        PlayFootStepSfx((GameObject_s *)object);
    }
}
