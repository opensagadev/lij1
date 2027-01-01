// legoapi/gizspinner.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* One saved entry per spinner; the gizmo progress block holds eight of them. */
typedef struct SpinnerProgressEntry { // size 0x8
    f32 position;                     // 0x0
    u16 rotation;                     // 0x4
    u8 saved : 1;                     // 0x6:0
    u8 visible : 1;                   // 0x6:1
    u8 active : 1;                    // 0x6:2
    u8 : 5;                           // 0x6:3
    u8 unused;                        // 0x7
} SpinnerProgressEntry;

/* Takes these absolute values through the float's bit pattern. */
static f32 SpinnerFabs(f32 value) {
    i32 bits = *(i32 *)&value & 0x7fffffff;
    f32 result = *(f32 *)&bits;
    return result;
}

static GAMEOBJECT *SpinnerOwner(GIZSPINNER_s *spinner) {
    if (LEGOCONTEXT_PUSHSPINNER == -1) {
        return NULL;
    }
    for (i32 index = 0; index < 8; ++index) {
        if (Player[index] != NULL && Player[index]->player.character_context == LEGOCONTEXT_PUSHSPINNER &&
            Player[index]->player.grapple == spinner) {
            return Player[index];
        }
    }
    return NULL;
}

static i32 GizSpinner_WithinOutput(GIZSPINNER_s *spinner) {
    NUINSTANIM *instance;
    if (spinner != NULL && spinner->anim_set != NULL && spinner->primary_anim_obj != NULL &&
        (instance = spinner->primary_anim_obj->instance_animation) != NULL) {
        f32 length = (f64)spinner->primary_anim_obj->end_frame - spinner->primary_anim_obj->start_frame + 1.0;
        f32 margin = length / 40.0;
        for (i32 output = 0; output < spinner->output_count - 1; ++output) {
            f32 point = spinner->animation_points[output + 1];
            if (instance->ltime < (f64)point + margin && instance->ltime > (f64)point - margin) {
                return output;
            }
        }
        if (instance->ltime < (f64)length + margin && instance->ltime > (f64)length - margin) {
            return spinner->output_count - 1;
        }
    }
    return -1;
}

static void SpinnerSeekOutput(GIZSPINNER_s *spinner, i32 output) {
    GAMEANIMOBJ *object;
    NUINSTANIM *instance;
    if (spinner == NULL || spinner->anim_set == NULL || (object = spinner->primary_anim_obj) == NULL ||
        (instance = object->instance_animation) == NULL || output == -1 || (spinner->state_flags & SPINNER_STATE_PUSHED) != 0) {
        return;
    }
    f32 rate = instance->fparam1;
    u32 flags = spinner->state_flags;
    i32 direction = ((flags & SPINNER_STATE_POSITIVE) != 0 && (flags & SPINNER_STATE_REVERSED) == 0) ||
                            ((flags & SPINNER_STATE_POSITIVE) == 0 && (flags & SPINNER_STATE_REVERSED) != 0)
                        ? 1
                        : -1;
    f32 length = (f64)object->end_frame - object->start_frame + 1.0;
    f32 target;
    if (spinner->output_count == 1) {
        target = 1.0f;
    } else {
        target = ((f64)spinner->animation_points[output + 1] - 1.0) / ((f64)length - 1.0);
    }
    f32 duration = SpinnerFabs(length / ((f64)spinner->animation_speed * rate * 60.0));
    f32 frequency = SpinnerFabs(60.0 * spinner->animation_speed * rate / length);
    f32 difference = SpinnerFabs((f64)target - spinner->progress);
    if (difference < 0.001f) {
        GameAnimSet_Stop(spinner->anim_set);
        GameAnimSet_JumpToAnimPos(spinner->anim_set, target);
        f32 rotation = (f64)duration * 30.0;
        rotation = rotation / length;
        rotation = rotation * (length / 100.0);
        spinner->rotation = (u16)((i32)(direction * ((f64)target * 100.0 * rotation * 65536.0 / 360.0)) + spinner->initial_rotation);
    } else if (spinner->progress > target) {
        GameAnimSet_Play(spinner->anim_set, -0.25f, 1);
        spinner->rotation -= (i32)(direction * ((f64)frequency * difference * 5461.0));
    } else if (target > spinner->progress) {
        GameAnimSet_Play(spinner->anim_set, 0.25f, 1);
        spinner->rotation += (i32)(direction * ((f64)frequency * difference * 5461.0));
    }
}

extern "C" {
    i16 GizSpinnerGDeb_Fail[3] = {-1, -1, -1};
}

static void SpinnerResetEntry(GIZSPINNER_s *spinner, SpinnerProgressEntry *progress) {
    if (progress != NULL && progress->saved != 0) {
        spinner->rotation = progress->rotation;
        if (progress->position == 1.0f) {
            GameAnimSet_JumpToEnd(spinner->anim_set);
        } else {
            GameAnimSet_JumpToAnimPos(spinner->anim_set, progress->position);
        }
        if (progress->active != 0) {
            spinner->flags &= ~GIZSPINNER_FLAG_INACTIVE;
        } else {
            spinner->flags |= GIZSPINNER_FLAG_INACTIVE;
        }
        if (progress->visible != 0) {
            spinner->flags &= ~GIZSPINNER_FLAG_HIDDEN;
        } else {
            spinner->flags |= GIZSPINNER_FLAG_HIDDEN;
        }
    } else {
        spinner->rotation = spinner->initial_rotation;
        GameAnimSet_JumpToAnimPos(spinner->anim_set, 0.0f);
    }
    spinner->spin_timer = 0.0f;
    spinner->target_rotation = spinner->rotation;
    spinner->previous_rotation = spinner->rotation;
    spinner->room_index = -1;
    spinner->state = GameAnimSet_IsAnimationReset(spinner->anim_set) != 0 ? 0 : (spinner->anim_set->state == GAMEANIMSET_STATE_AT_END) + 1;
    spinner->state_flags =
        (spinner->state_flags & ~(SPINNER_STATE_NUDGE_POSITIVE | SPINNER_STATE_NUDGE_NEGATIVE)) | SPINNER_STATE_NO_JUDDER;
    NuMtxSetRotationY(&spinner->matrix, spinner->initial_rotation);
    NuMtxTranslate(&spinner->matrix, &spinner->position);
    NewTerrPlatformsOff();
    if (NuSpecialGetMtx(&spinner->special) != NULL) {
        spinner->ground_height = GameShadow(NULL, &NuSpecialGetMtx(&spinner->special)->translation, 5.0f, -1);
    } else {
        spinner->ground_height = LevelConfigFarDistance;
    }
    if ((f64)spinner->ground_height != GameObjectNearFloorNoFloorHeight && ShadowInfo() == 2) {
        spinner->state_flags |= SPINNER_STATE_SHADOW;
    }
}

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct nuspecial_s {
    u8 pad0[0x40 - 0x0];
    nuinstance_s *instance; // 0x40
    u8 pad44[0x50 - 0x44];
};

struct NUDISPLAYSPECIAL {
    u8 pad0[0xd0 - 0x0];
};

struct nuhspecial_s_5a6430 {
    nugscn_s *scene;
    nuspecial_s *special;
    NUDISPLAYSPECIAL *display_special;
};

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
    numtx_s mtx;                 // 0x00
    char name[0x10];             // 0x40
    nuhspecial_s_5a6430 special; // 0x50
    nuvec_s position;            // 0x5c
    void *parts;                 // 0x68
    GAMEANIMOBJ *anim_obj;       // 0x6c
    f32 f70;                     // 0x70
    u8 pad74[0x78 - 0x74];
    f32 f78;     // 0x78
    u16 s7c;     // 0x7c
    u16 s7e;     // 0x7e
    u16 s80;     // 0x80
    u16 s82;     // 0x82
    u32 flags84; // 0x84
    u8 pad88[0x89 - 0x88];
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[0x90 - 0x8e];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9[0xaa - 0xa9];

    union {
        struct {
            u16 add_gizmo : 1;
            u16 paused : 1;
            u16 baa_2 : 1;
            u16 baa_3 : 2;
            u16 baa_5 : 1;
            u16 baa_6 : 1;
            u16 baa_7 : 1;
            u16 baa_8 : 1;
            u16 baa_9 : 1;
        };

        i16 flagsaa;
        u16 uflagsaa;
    };

    i16 platform_id; // 0xac
    u8 padae[0xb0 - 0xae];
    SPINNERARM arms[8];               // 0xb0
    f32 f2d0;                         // 0x2d0
    f32 f2d4;                         // 0x2d4
    f32 f2d8;                         // 0x2d8, spring-back speed
    f32 output_frames[8];             // 0x2dc
    struct SpinnerAntiNode *antinode; // 0x2fc
    nuhspecial_s_5a6430 special308;   // 0x300
} SPINNER;

void GizSpinner_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (active) {
        spinner->flagsaa &= ~0x22;
        spinner->flags84 &= ~0x20;
    } else {
        spinner->paused = 1;
    }
}

typedef struct SPINNERPROGRESS_s {
    u8 data[0x100];
} SPINNERPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
    SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress, 0, sizeof(SPINNERPROGRESS));
    }
}

extern "C" NUVEC *GizSpinner_GetPos(GIZMO *gizmo_pointer) {
    GIZMO *gizmo = gizmo_pointer;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &gizmo->spinner->position;
}

extern nuhspecial_s thingsSceneBase;
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration);
void GameAntinode_UnregisterAntiNode(void *system, void *node);

// from lb1 gameapi/unk_005b2ce0.cpp
static void SpinnerSetVisibilityUnk005a61d0(SPINNER *spinner, i32 visible) {
    numtx_s matrix;
    if (visible != 0) {
        spinner->flagsaa &= ~4;
        if (spinner->platform_id == -1) {
            i32 instance = NuSpecialGetInstanceix((nuhspecial_s *)&spinner->special);
            FindPlatInst(instance);
            NuMtxSetIdentity(&matrix);
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, spinner->s7c);
            NuMtxTranslate(&matrix, &spinner->position);
            spinner->mtx = matrix;
            if (NuSpecialCompare((nuhspecial_s *)&spinner->special, &thingsSceneBase) != 0) {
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
            if (spinner->uflagsaa & 0x100) {
                spinner->antinode = (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.165f,
                                                                                     1.0f, 1.0f, spinner->s7c, 0, 0.0f);
            } else {
                spinner->antinode = (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.66f,
                                                                                     1.0f, 1.0f, spinner->s7c, 0, 0.0f);
            }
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

struct nuspecial_s;

struct NUDISPLAYSPECIAL;

struct nugscn_s;

struct SpinnerAntiNode;

typedef struct GIZMO_s_5a6430 {
    void *object;   // 0x00, the type's own record (TECHNO_s, GIZOBSTACLE_s, ...)
    i16 user_index; // 0x04
    u8 type_id;     // 0x06
    u8 pad7;
} GIZMO_5a6430;

void SpinnerSetVisibilityUnk005a61d0(SPINNER *spinner, i32 visible);

// from lb1 gameapi/unk_005a4410.cpp
void GizSpinner_SetVisibility(GIZMO_5a6430 *gizmo, i32 visible) {
    if (gizmo != NULL) {
        SpinnerSetVisibilityUnk005a61d0((SPINNER *)gizmo->object, visible);
    }
}

extern "C" void GizSpinner_GetSpinnerPos(GIZSPINNER_s *spinner, NUVEC *position) {
    if (position != NULL && spinner != NULL) {
        *position = spinner->position;
    }
}

extern "C" i32 GizSpinner_UsingSpecial(void *results_ptr, WORLDINFO *world_ptr, i32 capacity, char *name) {
    GIZMO **results = (GIZMO **)results_ptr;
    WORLDINFO *world = world_ptr;
    i32 count = 0;
    i32 type_id = -1;
    i32 index;
    nuhspecial_s special;
    GIZSPINNER_s *cached_spinner;
    if (results == NULL || world == NULL || world->spinners == NULL) {
        return 0;
    }
    NuSpecialFind(world->current_gscn, &special, name, 0);
    if (NuSpecialExistsFn(&special) == 0) {
        return 0;
    }
    cached_spinner = world->spinners;
    for (index = 0; index < world->current_level->max_spinners; ++index, ++cached_spinner) {
        GAMEANIMOBJ *object;
        i32 searching;
        if (count >= capacity) {
            break;
        }
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) == 0) {
            continue;
        }
        object = cached_spinner->anim_set->objects;
        searching = 1;
        for (; object != NULL && searching != 0; object = object->next) {
            if (NuSpecialCompare(&special, &object->special) != 0) {
                GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, type_id, name);
                if (gizmo != NULL) {
                    type_id = gizmo->type_id;
                    results[count++] = gizmo;
                    searching = 0;
                }
            }
        }
    }
    return count;
}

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

    union {
        u64 flags;

        struct {
            u8 pad60_64[0x4];
            f32 target_dist_near;
        };
    };

    i16 sfx_shoot;
    i16 sfx_hit;

    union {
        nuhspecial_s obj;

        struct {
            u8 pad6c_70[0x4];
            f32 target_dist_mid;
            u16 target_deg_near_74;
            u16 target_deg_mid;
        };
    };

    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

typedef struct nupad_s {
    u8 pad0[0xa4 - 0x0];
} NUPAD;

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad4[0x5c - 0x4];
};

struct GameObject_s {
    u8 pad0[0x54 - 0x0];
    struct CHARACTERDATA *p54;
    u16 facing_angle;
    u8 pad5a[0x5c - 0x5a];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x178 - 0x74];
    nuvec_s collision_min;
    nuvec_s collision_max;
    u8 pad190[0x1dc - 0x190];
    f32 radius;
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    char b257;
    u8 pad258[0x9a8 - 0x258];
    struct TECHNO_s *techno;
    u8 pad9ac[0x9c5 - 0x9ac];
    char character_context;
    u8 pad9c6[0x1114 - 0x9c6];
    struct Unk_GameObject112c *p112c; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c_112c;
    u8 pad1130[0x1288 - 0x1130];
    u32 flags1288;
    u8 pad128c[0x15b0 - 0x128c];
};

struct bolt {
    struct BoltTypeKw_s *type;
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xa0 - 0x94];
    nuvec_s velocity;
    u8 gapac[0x100 - 0xac];
    u16 platform_id;
    u8 gap102[0x10a - 0x102];
    i8 b10a;
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal;
};

struct SpinnerAnimObj5b4870 {
    char pad0[0x68];
    GAMEANIMSET *set;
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

i32 FUN_005a5c20(SpinnerAnimObj5b4870 *p, i32 dir);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *flags);
void Bolt_PlayHitSfx(bolt_s *bolt);

// from lb1 gameapi/unk_005b2ce0.cpp
static void FUN_005a65d0(SPINNER *spinner, bolt *bolt, u8 *hit_flags) {
    GameObject_s *owner = bolt->owner;
    if (spinner == NULL || (spinner->flags84 & 8)) {
        return;
    }
    i32 state = FUN_005a5c20((SpinnerAnimObj5b4870 *)spinner, bolt->b10a);
    if ((state == 2 || state == 1) && hit_flags != NULL) {
        GameAudio_PlaySfx(0x32, &bolt->position, 0, 0);
        Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->velocity, &bolt->normal, hit_flags);
    }
    NewRumble(owner->p112c->pad, 0.5f, 0);
    Bolt_PlayHitSfx((bolt_s *)bolt);
}

void Unk_InlineUser_005a65d0(SPINNER *spinner, bolt *bolt, u8 *hit_flags) {
    FUN_005a65d0(spinner, bolt, hit_flags);
}

struct bolt_5a6660 {
    struct BoltTypeKw_s *type;
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xa0 - 0x94];
    nuvec_s velocity;
    u8 gapac[0x100 - 0xac];
    u16 platform_id;
    u8 gap102[0x10a - 0x102];
    i8 b10a;
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal;
};

void FUN_005b5230(SPINNER *spinner, bolt_5a6660 *bolt_5a6660, u8 *hit_flags);

// from lb1 gameapi/unk_005b2ce0.cpp
struct GIZSPINNER_s *GizSpinner_Find(WORLDINFO *world_, NUVEC *position_, i32 include_pushed) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_;
    nuvec_s *position = (nuvec_s *)position_;
    f32 best = 1.5625f;
    SPINNER *found = NULL;
    nuvec_s spinner_pos;
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26) && (include_pushed || !(spinner->flags84 & 8))) {
            spinner_pos = spinner->position;
            f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
            if (distance < best) {
                best = distance;
                found = spinner;
            }
        }
    }
    return (GIZSPINNER_s *)found;
}

// from lb1 gameapi/unk_005b2ce0.cpp
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world, f32 *distance_out) {
    f32 best = 1000000000.0f;
    SPINNER *found = NULL;
    nuvec_s spinner_pos;
    if (world->spinners == NULL) {
        return NULL;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26)) {
            spinner_pos = spinner->position;
            f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
            if (distance < best) {
                best = distance;
                found = spinner;
            }
        }
    }
    if (distance_out != NULL) {
        *distance_out = best;
    }
    return found;
}

extern "C" i32 GizSpinner_GetOutput(GIZMO *gizmo_pointer, i32 output_index, i32 unused) {
    GIZSPINNER_s *spinner = gizmo_pointer->spinner;
    if (spinner != NULL) {
        return GizSpinner_WithinOutput(spinner) == output_index;
    }
    return 0;
}

extern "C" void GizSpinners_Update(WORLDINFO *world_pointer, void *unused, f32 unused_time) {
    NUVEC position;
    WORLDINFO *world = world_pointer;
    if (world == NULL || world->spinners == NULL) {
        return;
    }
    for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
        GIZSPINNER_s *spinner = &world->spinners[index];
        if ((spinner->flags & GIZSPINNER_FLAG_VALID) == 0) {
            continue;
        }
        u16 step = spinner->type != 0 ? (u16)(0x10000 / spinner->type) : 0;
        NUMTX matrix;
        NuMtxSetRotationY(&matrix, 0);
        NuMtxRotateY(&matrix, spinner->initial_rotation + spinner->rotation);
        NuMtxTranslate(&matrix, &spinner->position);
        spinner->matrix = matrix;
        for (i32 arm = 0; arm < spinner->type; ++arm) {
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, spinner->initial_rotation + spinner->rotation);
            NuMtxRotateY(&matrix, arm * step);
            NuMtxTranslate(&matrix, &spinner->position);
            spinner->arms[arm].matrix = matrix;
        }
        if (GameAnimSet_GetVisibility(spinner->anim_set) == 0) {
            spinner->flags |= GIZSPINNER_FLAG_INVISIBLE;
        } else if ((spinner->flags & GIZSPINNER_FLAG_INVISIBLE) != 0) {
            spinner->flags &= ~GIZSPINNER_FLAG_INVISIBLE;
        }
        if ((spinner->flags & (GIZSPINNER_FLAG_INACTIVE | GIZSPINNER_FLAG_INVISIBLE)) != 0) {
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if ((spinner->flags & GIZSPINNER_FLAG_HIDDEN) == 0 && qrand() < 0x800) {
                position = spinner->position;
                position.y = (f64)position.y + (f64)0.3f;
                if (GizSpinnerGDeb_Fail[0] != -1) {
                    AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[GizSpinnerGDeb_Fail[0]].effect, &position, 2, 0, 0);
                }
                if (GizSpinnerGDeb_Fail[2] != -1) {
                    AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[GizSpinnerGDeb_Fail[2]].effect, &position, 2, 0, 0);
                }
            }
        }
        if ((spinner->flags & GIZSPINNER_FLAG_SHADOW_MODE_ONLY) != 0 && ShadowMode == 0) {
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if (SpinnerOwner(spinner) != NULL) {
                Player[index]->player.character_context = CHARACTER_CONTEXT_NONE;
                Player[index]->player.grapple = NULL;
            }
        }
        if (spinner->output_pause_time > 0.0f) {
            spinner->output_pause_time -= FRAMETIME;
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if (spinner->output_pause_time <= 0.0f) {
                spinner->output_pause_time = 0.0f;
                spinner->state_flags &= ~SPINNER_STATE_HALTED;
            }
        }
        GizSpinner_Update(spinner);
        i32 output = GizSpinner_WithinOutput(spinner);
        if ((spinner->flags & 0x40) == 0 && output != -1 && spinner->output_pause_duration > 0.0f) {
            spinner->output_pause_time = spinner->output_pause_duration;
            spinner->flags |= 0x40;
            GAMEOBJECT *owner = SpinnerOwner(spinner);
            if (owner != NULL) {
                NewRumble(owner->player.pad->bound_pad, 0.8f, 0);
            }
        }
        if (output != -1) {
            if (spinner->spin_timer == 0.0f &&
                (spinner->flags & (GIZSPINNER_FLAG_INACTIVE | GIZSPINNER_FLAG_SPRING_BACK | GIZSPINNER_FLAG_INVISIBLE)) == 0 &&
                (spinner->state_flags & SPINNER_STATE_PUSHABLE) != 0 &&
                ((spinner->state_flags & SPINNER_STATE_RELEASE_AT_END) == 0 || spinner->anim_set->state != GAMEANIMSET_STATE_AT_END)) {
                SpinnerSeekOutput(spinner, output);
            }
        } else {
            spinner->flags &= ~0x40u;
        }
    }
}

extern "C" f32 GizSpinner_GetNearestTargetPoint(GIZSPINNER_s *spinner, NUVEC *origin, NUVEC *position, NUVEC *direction,
                                                i32 check_direction) {
    NUVEC positions[8];
    NUVEC directions[8];
    f32 nearest_distance = 1000000000.0f;
    NUVEC *nearest_position = NULL;
    NUVEC *nearest_direction = NULL;
    i32 in_front = 0;
    i32 count = GizSpinner_GetTargetPoints(spinner, positions, directions);
    if (count == 0 || origin == NULL) {
        return -1.0f;
    }
    for (i32 i = 0; i < count; ++i) {
        f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
        if (check_direction != 0) {
            u16 angle = spinner->angle_offset - (0x10000 / spinner->type) * i - spinner->rotation - spinner->initial_rotation + 0x4000;
            NUVEC offset;
            in_front = 0;
            NuVecSub(&offset, origin, &spinner->position);
            NuVecRotateY(&offset, &offset, angle);
            if (offset.z >= 0.0f) {
                in_front = 1;
            }
        }
        if (distance < nearest_distance) {
            if (check_direction != 0) {
                if (in_front != 0) {
                    nearest_distance = distance;
                    nearest_position = &positions[i];
                    nearest_direction = &directions[i];
                }
            } else {
                nearest_distance = distance;
                nearest_position = &positions[i];
                nearest_direction = &directions[i];
            }
        }
    }
    if (nearest_position == NULL) {
        return -1.0f;
    }
    *position = *nearest_position;
    *direction = *nearest_direction;
    return nearest_distance;
}

extern "C" void GizSpinner_ResetAll(WORLDINFO *world, void *unused, SpinnerProgressEntry *progress) {
    i32 index;
    if (world == NULL || world->spinners == NULL || progress == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) != 0) {
            SpinnerResetEntry(&world->spinners[index], &progress[index]);
        }
    }
    GizSpinners_Update(world, NULL, FRAMETIME);
}
