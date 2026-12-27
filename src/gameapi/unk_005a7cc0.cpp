// gameapi/unk_005a7cc0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SPINNERARM_s {
    numtx_s mtx;     // 0x00
    i16 platform_id; // 0x40
    u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
    u8 pad0[0x37];
    u8 flags37; // 0x37
};

typedef struct SPINNER_s {
    numtx_s mtx;           // 0x00
    char name[0x10];       // 0x40
    nuhspecial_s special;  // 0x50
    nuvec_s position;      // 0x5c
    void *parts;           // 0x68
    GAMEANIMOBJ *anim_obj; // 0x6c
    f32 f70;               // 0x70
    u8 pad74[0x78 - 0x74];
    f32 f78;     // 0x78
    u16 s7c;     // 0x7c
    u16 s7e;     // 0x7e
    u16 s80;     // 0x80
    u16 s82;     // 0x82
    u32 flags84; // 0x84
    u8 pad88;
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[2];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9;

    union {
        struct {
            u16 add_gizmo : 1; // 0xaa
            u16 paused : 1;    // 0xaa bit 1
            u16 baa_2 : 1;     // 0xaa bit 2
            u16 baa_3 : 2;     // 0xaa bits 3-4
            u16 baa_5 : 1;     // 0xaa bit 5
            u16 baa_6 : 1;     // 0xaa bit 6
            u16 baa_7 : 1;     // 0xaa bit 7
            u16 baa_8 : 1;     // 0xaa bit 8
            u16 baa_9 : 1;     // 0xaa bit 9
        };

        i16 flagsaa;  // 0xaa
        u16 uflagsaa; // 0xaa
    };

    i16 platform_id; // 0xac
    u8 padae[2];
    SPINNERARM arms[8];               // 0xb0
    f32 f2d0;                         // 0x2d0
    f32 f2d4;                         // 0x2d4
    f32 f2d8;                         // 0x2d8, spring-back speed
    i32 i2dc;                         // 0x2dc, frame the animation is driven to
    f32 output_frames[8];             // 0x2e0
    f32 f300;                         // 0x300
    struct SpinnerAntiNode *antinode; // 0x304
    nuhspecial_s special308;          // 0x308
} SPINNER;

typedef struct SPINNERPROGRESS_s {
    u8 data[0x100];
} SPINNERPROGRESS;

extern char Spinner_OutputNameBuf[];

char *NuIToA(i32 value, char *buffer, i32 radix);

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
struct GAMEANIMOBJPOOL_s;
union variptr_u;

GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);

GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);
extern nuhspecial_s thingsSceneBase;

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

struct Unk5a4460Obj {
    char pad0[0x50];
    nuhspecial_s special;
    char pad_after[0x78 - 0x50 - sizeof(nuhspecial_s)];
    f32 f78;
    u16 s7c;
    char pad7e[4];
    u16 s82;
    u32 f84;
    char pad88[3];
    u8 b8b;
    u16 s8c;
    char pad8e[6];
    f32 f94;
    f32 f98;
    f32 f9c;
    char pada0[8];
    u8 ba8;
    char pada9[0x2d8 - 0xa9];
    f32 f2d8;
};

typedef struct SPINNERANIM_s {
    u8 pad0[0x4c];
    f32 frame; // 0x4c
    u8 pad50[4];
    f32 rate; // 0x54
} SPINNERANIM;

int NuSpecialExistsFn(nuhspecial_s *sp);

// Not paired with a LIJ1 address: the functions here need it.
void *GizSpinner_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->spinners = NULL;
    world->spinner_count = 0;
    if (world->current_level->max_spinners != 0) {
        world->spinner_pool =
            GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, world->current_level->max_spinneranim_objs);
        world->spinners =
            (SPINNER *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_spinners * sizeof(SPINNER));
        for (i32 i = 0; i < world->current_level->max_spinners; i++) {
            world->spinners[i].parts =
                GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)world->spinner_pool, world->game_anim_sys);
        }
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
    }
    return world->spinners;
}

i32 NuSpecialGetInstanceix(nuhspecial_s *special);

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern "C" i32 FindPlatInst(i32 instance);

extern "C" i16 NewPlatPickupInst(numtx_s *m, i32 type);

extern "C" void PlatInstRotate(i32 id, i32 rotate);

extern "C" i32 NewPlatInst(numtx_s *m, i32 instance);
extern nuhspecial_s thingsSceneBase;
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
extern i32 LEGOTHINGSSCENE_TER_SPINARM;

int NuSpecialExistsFn(nuhspecial_s *sp);

// Not paired with a LIJ1 address: the functions here need it.
static void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

// Not paired with a LIJ1 address: the functions here need it.
void GizSpinner_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->spinners == NULL) {
        return;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        if (world->spinners[i].add_gizmo && NuStrLen(world->spinners[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->spinners[i]);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

// Not paired with a LIJ1 address: the functions here need it.
static char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output) {
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (output < 0 || output > spinner->num_outputs) {
        return NULL;
    }
    if (spinner->num_outputs >= 2) {
        f32 pct = (f32)output / (spinner->num_outputs - 1);
        pct *= 100.0f;
        NuIToA((i32)pct, Spinner_OutputNameBuf, 10);
        NuStrCat(Spinner_OutputNameBuf, "%% Complete");
        return Spinner_OutputNameBuf;
    }
    if (spinner->num_outputs != 0) {
        NuStrCpy(Spinner_OutputNameBuf, "100%% Complete");
        return Spinner_OutputNameBuf;
    }
    NuStrCpy(Spinner_OutputNameBuf, "");
    return Spinner_OutputNameBuf;
}

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_GetNumOutputs(GIZMO *gizmo) {
    return ((SPINNER *)gizmo->object)->num_outputs;
}

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
extern f32 FRAMETIME;

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_GetState(SPINNER *spinner) {
    if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts)) {
        return 0;
    }
    return (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
}

typedef struct SPINNERSAVE_s {
    f32 anim_pos;  // 0x00
    u16 s7e;       // 0x04
    u8 stored : 1; // 0x06
    u8 b6_1 : 1;
    u8 b6_2 : 1;
    u8 b6_3 : 5;
    u8 pad7;
} SPINNERSAVE;

f32 GameAnimSet_GetAnimPos(GAMEANIMOBJ_s *object);

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_WithinOutput(SPINNER *spinner) {
    GAMEANIMOBJ *obj;
    SPINNERANIM *anim;
    if (spinner == NULL || spinner->parts == NULL || (obj = spinner->anim_obj) == NULL ||
        (anim = (SPINNERANIM *)obj->instance_anim) == NULL) {
        return -1;
    }
    f32 hi = spinner->anim_obj->start_frame > spinner->anim_obj->end_frame ? obj->start_frame : obj->end_frame;
    f32 lo = spinner->anim_obj->start_frame < spinner->anim_obj->end_frame ? obj->start_frame : obj->end_frame;
    f32 range = hi - lo + 1.0f;
    f32 tolerance = range / 40.0f;
    i32 i;
    for (i = 0; i < spinner->num_outputs - 1; i++) {
        f32 frame = spinner->output_frames[i];
        if (anim->frame < frame + tolerance && anim->frame > frame - tolerance) {
            return i;
        }
    }
    if (anim->frame < range + tolerance && anim->frame > range - tolerance) {
        return spinner->num_outputs - 1;
    }
    return -1;
}

void GameAnimSet_JumpToAnimPos(GAMEANIMSET_s *set, f32 pos);

struct SpinnerAnimObj5a5c20 {
    char pad0[0x68];
    GAMEANIMSET_s *set;
    char pad6c[0x78 - 0x6c];
    f32 f78;

    i16 s7c;
    i16 s7e;
    i16 s80;
    char pad82[2];
    u32 flags;
    char pad88;
    u8 b89;
    char pad8a;
    u8 b8b;
    char pad8c[4];
    f32 f90;
};

// differs: the 0x7e copy loads with `mov ax`, orig `movzx eax`; the two later
// argument loads pick another register.
// Not paired with a LIJ1 address: the functions here need it.
void GizSpinner_StoreProgressData(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SPINNERSAVE *progress = (SPINNERSAVE *)progress_ptr;
    SPINNER *spinner;
    i32 index;
    if (progress == NULL) {
        return;
    }
    if (world->spinners == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if (world->spinners[index].flagsaa & 1) {
            spinner = &world->spinners[index];
            progress[index].stored = 1;
            progress[index].s7e = spinner->s7e;
            progress[index].b6_2 = (spinner->flagsaa & 2) == 0;
            progress[index].b6_1 = (spinner->flagsaa & 4) == 0;
            if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts)) {
                progress[index].anim_pos = 0.0f;
            }
            if (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) {
                progress[index].anim_pos = 1.0f;
            } else if (spinner->parts != NULL) {
                progress[index].anim_pos = GameAnimSet_GetAnimPos(spinner->anim_obj);
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

// Not paired with a LIJ1 address: the functions here need it.
static void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
    SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress, 0, sizeof(SPINNERPROGRESS));
    }
}

i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *parts);

i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);

extern "C" void NewTerrPlatformsOff(void);

extern "C" i32 ShadowInfo(void);

int NuSpecialExistsFn(nuhspecial_s *sp);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unklb1x009ca98c;

// Not paired with a LIJ1 address: the functions here need it.
static void GizSpinner_ResetUnklb1x005b4c50(SPINNER *spinner, SPINNERSAVE *save) {
    if (save != NULL && save->stored) {
        spinner->s7c = save->s7e;
        if (save->anim_pos == 1.0f) {
            GameAnimSet_JumpToEnd((GAMEANIMSET_s *)spinner->parts);
        } else {
            GameAnimSet_JumpToAnimPos((GAMEANIMSET_s *)spinner->parts, save->anim_pos);
        }
        if (save->b6_2) {
            spinner->flagsaa &= ~2;
        } else {
            spinner->flagsaa |= 2;
        }
        if (save->b6_1) {
            spinner->flagsaa &= ~4;
        } else {
            spinner->flagsaa |= 4;
        }
    } else {
        spinner->s7c = spinner->s82;
        GameAnimSet_JumpToAnimPos((GAMEANIMSET_s *)spinner->parts, 0.0f);
    }
    spinner->f90 = 0.0f;
    spinner->s7e = spinner->s7c;
    spinner->s80 = spinner->s7c;
    spinner->b89 = 0xff;
    spinner->b8a = GizSpinner_GetState(spinner);
    spinner->flags84 = (spinner->flags84 & ~0x300) | 0x10;
    NuMtxSetRotationY(&spinner->mtx, spinner->s82);
    NuMtxTranslate(&spinner->mtx, &spinner->position);
    NewTerrPlatformsOff();
    if (NuSpecialExistsFn(&spinner->special)) {
        spinner->fa0 = GameShadow(NULL, &spinner->position, g_unklb1x009ca98c, -1);
    } else {
        spinner->fa0 = 2000000.0f;
    }
    if (spinner->fa0 != 2000000.0f && ShadowInfo() == 2) {
        spinner->flags84 |= 0x800;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizSpinner_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (active) {
        if (spinner->paused) {
            spinner->f70 = 0.0f;
            spinner->s7c = spinner->s82;
            GameAnimSet_JumpToStart((GAMEANIMSET_s *)spinner->parts);
        }
        spinner->flagsaa &= ~0x22;
        spinner->flags84 &= ~0x20;
    } else {
        spinner->paused = 1;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
nuvec_s *GizSpinner_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &((SPINNER *)gizmo->object)->position;
}

extern "C" i32 DeletePlatinst(i32 index);

void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration);

void GameAntinode_UnregisterAntiNode(void *system, void *node);

// Not paired with a LIJ1 address: the functions here need it.
static void SpinnerSetVisibilityUnk005a61d0(SPINNER *spinner, i32 visible) {
    numtx_s matrix;
    if (visible != 0) {
        spinner->flagsaa &= ~4;
        if (spinner->platform_id == -1) {
            i32 instance = NuSpecialGetInstanceix(&spinner->special);
            FindPlatInst(instance);
            NuMtxSetIdentity(&matrix);
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, spinner->s7c);
            NuMtxTranslate(&matrix, &spinner->position);
            spinner->mtx = matrix;
            if (NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0) {
                if (LEGOTHINGSSCENE_TER_SPINBASE != -1) {
                    spinner->platform_id = NewPlatPickupInst(&spinner->mtx, LEGOTHINGSSCENE_TER_SPINBASE);
                } else {
                    spinner->platform_id = -1;
                }
                for (i32 arm = 0; arm < spinner->type; ++arm) {
                    if (LEGOTHINGSSCENE_TER_SPINARM != -1) {
                        spinner->arms[arm].platform_id = NewPlatPickupInst(&spinner->arms[arm].mtx, LEGOTHINGSSCENE_TER_SPINARM);
                    } else {
                        spinner->arms[arm].platform_id = -1;
                    }
                    PlatInstRotate(spinner->arms[arm].platform_id, 1);
                }
            } else {
                spinner->platform_id = (i16)NewPlatInst(&spinner->mtx, instance);
            }
        }
        if (spinner->antinode == NULL) {
            spinner->antinode = spinner->uflagsaa & 0x100
                                    ? (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.165f,
                                                                                       1.0f, 1.0f, spinner->s7c, 0, 0.0f)
                                    : (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.66f,
                                                                                       1.0f, 1.0f, spinner->s7c, 0, 0.0f);
            spinner->antinode->flags37 |= 8;
        }
    } else {
        spinner->flagsaa |= 4;
        DeletePlatinst(spinner->platform_id);
        spinner->platform_id = -1;
        for (i32 arm = 0; arm < spinner->type; ++arm) {
            if (spinner->arms[arm].platform_id != -1) {
                DeletePlatinst(spinner->arms[arm].platform_id);
                spinner->arms[arm].platform_id = -1;
            }
        }
        if (spinner->antinode != NULL) {
            GameAntinode_UnregisterAntiNode(WORLD->game_antinode_sys, spinner->antinode);
            spinner->antinode = NULL;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void GizSpinner_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        SpinnerSetVisibilityUnk005a61d0((SPINNER *)gizmo->object, visible);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
i32 GizSpinner_UsingSpecial(GIZMO **out, void *world_ptr, i32 max, char *name) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    i32 type_id = -1;
    i32 count = 0;
    nuhspecial_s special;
    if (out == NULL || world == NULL || world->spinners == NULL) {
        return 0;
    }
    NuSpecialFind(world->scn140, &special, name, 0);
    if (NuSpecialExistsFn(&special) == 0) {
        return 0;
    }
    SPINNER *spinner = world->spinners;
    for (i32 i = 0; i < world->current_level->max_spinners; i++, spinner++) {
        if (count >= max) {
            break;
        }
        if (world->spinners[i].add_gizmo) {
            i32 searching = 1;
            for (GAMEANIMOBJ *node = ((GAMEANIMSET_s *)spinner->parts)->objects; node != NULL && searching; node = node->next) {
                if (NuSpecialCompare(&special, &node->special) != 0) {
                    GIZMO *gizmo = GizmoFindByName(world->gizmoSys2b0c, type_id, name);
                    if (gizmo != NULL) {
                        type_id = gizmo->type_id;
                        out[count++] = gizmo;
                        searching = 0;
                    }
                }
            }
        }
    }
    return count;
}

// The bolt-type fields the spinners' bolt hit and auto-aim read.
struct BoltTypeKw_s {
    u8 pad0[0x58];
    u64 flags58; // 0x58
    u8 pad60[0x64 - 0x60];
    f32 near_distance_squared; // 0x64
    f32 mid_distance_squared;  // 0x68
    u16 near_angle;            // 0x6c
    u16 mid_angle;             // 0x6e
    u16 far_angle;             // 0x70
};

struct BOLT_s {
    BoltTypeKw_s *type;
    GameObject_s *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xa0 - 0x94];
    nuvec_s velocity; // 0xa0
    u8 padac[0x100 - 0xac];
    u16 platform_id; // 0x100
    u8 pad102[0x106 - 0x102];
    i8 b106; // 0x106
    u8 pad107[0x120 - 0x107];
    nuvec_s normal; // 0x120
};
struct nuvec_s;
// GLOBAL: LEGOINDY 0x009335f4
extern i32 spinner_gizmotype_id;

// Not paired with a LIJ1 address: the functions here need it.
i32 GizSpinner_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (spinner != NULL) {
        return GizSpinner_WithinOutput(spinner) == output;
    }
    return 0;
}

i32 GizSpinner_Load(void *world, void *unused);

void GizSpinners_Update(void *world, void *unused, f32 dt);

void GizSpinner_Draw(void *world, void *unused, f32 dt);

void GizSpinner_BoltHitPlat(void);

void GizSpinner_GetBestBoltTarget(void);
struct BOLT_s;

i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position, i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt, u32 g,
                          u8 *h);
extern f32 FRAMETIME;

struct SpinnerDebris {
    i32 effect;
    u8 pad4[0x14 - 4];
};

struct SpinnerDebrisSys {
    u8 pad0[8];
    SpinnerDebris *entries;
};

// Not paired with a LIJ1 address: the functions here need it.
void GizSpinner_ResetAll(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SPINNERSAVE *save = (SPINNERSAVE *)progress_ptr;
    if (world == NULL || world->spinners == NULL || save == NULL) {
        return;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        if (world->spinners[i].add_gizmo) {
            GizSpinner_ResetUnklb1x005b4c50(&world->spinners[i], &save[i]);
        }
    }
    GizSpinners_Update(world, NULL, FRAMETIME);
}

// FUNCTION: LEGOINDY 0x005a7cc0
i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position, i32 c, f32 d, nuvec_s *e, nuvec_s *f, BOLT_s *bolt, u32 g,
                          u8 *h) {
    return 0;
}

// GLOBAL: LEGOINDY 0x009335f4
i32 spinner_gizmotype_id = -1;

// FUNCTION: LEGOINDY 0x005a7cd0
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    spinner_gizmotype_id = type_id;
    addtype.name = "Spinner";
    addtype.prefix = "";
    addtype.progress_size = sizeof(SPINNERPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizSpinner_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = GizSpinner_AddGizmos;
    addtype.fns.early_update_fn = GizSpinners_Update;
    addtype.fns.draw_fn = GizSpinner_Draw;
    addtype.fns.panel_draw_fn = GizSpinner_PanelDraw;
    addtype.fns.get_gizmo_name_fn = GizSpinner_GetGizmoName;
    addtype.fns.get_output_fn = GizSpinner_GetOutput;
    addtype.fns.get_output_name_fn = GizSpinner_GetOutputName;
    addtype.fns.get_num_outputs_fn = GizSpinner_GetNumOutputs;
    addtype.fns.activate_fn = GizSpinner_Activate;
    addtype.fns.set_visibility_fn = GizSpinner_SetVisibility;
    addtype.fns.get_pos_fn = GizSpinner_GetPos;
    addtype.fns.using_special_fn = (GIZMOUSINGSPECIALFN)GizSpinner_UsingSpecial;
    addtype.fns.bolt_hit_plat_fn = (GIZMOBOLTHITPLATFN)GizSpinner_BoltHitPlat;
    addtype.fns.get_best_bolt_target_fn = (void *)GizSpinner_GetBestBoltTarget;
    addtype.fns.bolt_hit_fn = (void *)GizSpinner_HasBoltHit;
    addtype.fns.allocate_progress_data_fn = GizSpinner_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizSpinner_ClearProgress;
    addtype.fns.store_progress_fn = GizSpinner_StoreProgressData;
    addtype.fns.reset_fn = GizSpinner_ResetAll;
    addtype.fns.reserve_buffer_space_fn = GizSpinner_ReserveBufferSpace;
    addtype.fns.load_fn = GizSpinner_Load;
    return &addtype;
}
