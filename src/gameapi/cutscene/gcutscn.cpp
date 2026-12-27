// gameapi/cutscene/gcutscn.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numath_types.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/gameapi/cutscene/cutscene_types.h"
#include <string.h>

#include <float.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\gameapi\\cutscene\\gcutscn.cpp"

#define CUT_SOURCE_FILE "c:\\projects\\indy_branch\\gameapi\\cutscene\\gcutscn.cpp"

struct CsLocType {
    u32 a;
    u32 flags;
    u32 c;
};

struct CsLocator {
    char pad[0x59];
    u8 type_index;
    char pad2[0x0a];
};

struct CsLocSys {
    CsLocator *locators;
    CsLocType *types;
    u8 count;
};

struct CsCamSys {
    char pad[0x20];
    void *focus_state_animation;
};

struct CsLoad {
    i32 version;
    char pad0[0xc];
    CsCamSys *camera_system;
    char pad1[0x8];
    CsLocSys *locator_system;
    char pad2[0x34];
    u16 *focus_indices;
};

struct CsVariptr {
    u32 addr;
};

// FUNCTION: LEGOINDY 0x0069ff10
static void FUN_0069ff10(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

// FUNCTION: LEGOINDY 0x0069ff70
static void NuMtxCopyInline(f32 *dst, f32 *src);

// FUNCTION: LEGOINDY 0x006a0070
void Unk_006a0070(void) {
}

#include "lb1/nu2api/numath/numtx_api.h"

struct ListNodeView {
    ListNodeView *next;
    ListNodeView *prev;
};

// GLOBAL: LEGOINDY 0x00ad8420
static ListNodeView *g_listA_ad8420 = 0;
// GLOBAL: LEGOINDY 0x00ad8484
static ListNodeView *g_listB_ad8484 = 0;
// GLOBAL: LEGOINDY 0x00ad8514
extern struct cut_locator_function_entry_s *CutSceneLocatorFunctions;
// GLOBAL: LEGOINDY 0x00ad8540
extern numtx_s g_unk00ad8540;

// FUNCTION: LEGOINDY 0x006a0090
void Unk_006a0090(i32 v) {
    g_listA_ad8420 = 0;
    g_listB_ad8484 = 0;
    CutSceneLocatorFunctions = (cut_locator_function_entry_s *)v;
    NuMtxSetIdentity(&g_unk00ad8540);
}
struct Unk006c9ca0Alloc;
// GLOBAL: LEGOINDY 0x00ad84d4
extern Unk006c9ca0Alloc *g_unk00ad84d4_6c9ca0;

// FUNCTION: LEGOINDY 0x006a00c0
void Unk_006a00c0(Unk006c9ca0Alloc *alloc) {
    g_unk00ad84d4_6c9ca0 = alloc;
}

// GLOBAL: LEGOINDY 0x00ad8470
extern i32 g_unk00ad8470;
// GLOBAL: LEGOINDY 0x00ad8454
extern i32 g_unk00ad8454;
// GLOBAL: LEGOINDY 0x00ad845c
extern i32 g_unk00ad845c;
// GLOBAL: LEGOINDY 0x00ad844c
extern i32 g_unk00ad844c;

// FUNCTION: LEGOINDY 0x006a00d0
void Unk_006a00d0(i32 a, i32 b, i32 c, i32 d) {
    g_unk00ad8470 = a;
    g_unk00ad8454 = b;
    g_unk00ad845c = c;
    g_unk00ad844c = d;
}

// GLOBAL: LEGOINDY 0x00ad8490
extern i32 g_unk00ad8490;

// FUNCTION: LEGOINDY 0x006a0100
i32 Unk_006a0100(void) {
    return g_unk00ad8490;
}

struct FlagNodeView {
    FlagNodeView *next;
    char pad0[0x84];
    u32 flags;
};

// GLOBAL: LEGOINDY 0x00ad8484
extern FlagNodeView *g_flagList_ad8484;

// FUNCTION: LEGOINDY 0x006a0110
i32 AnyNodeFlagged(void) {
    for (FlagNodeView *n = g_flagList_ad8484; n != 0; n = n->next) {
        u32 f = n->flags;
        if ((f & 2) && !(f & 4) && !(f & 0x1000) && (f & 0x400)) {
            return 1;
        }
    }
    return 0;
}

struct Unk006a0150Target {
    u8 pad0[9];
    i8 unk9;
};

struct Unk006c9110CutScene {
    u8 pad0[0x9c];
    Unk006a0150Target *target;
};

// FUNCTION: LEGOINDY 0x006a0150
void instNuGCutSceneResetCamLock(Unk006c9110CutScene *cs) {
    if (cs != NULL && cs->target != NULL && cs->target->unk9 >= 0) {
        g_unk00ad84a5 = 0;
    }
}

// FUNCTION: LEGOINDY 0x006a01f0
void ListMoveAllToFront(void) {
    while (g_listA_ad8420 != NULL) {
        ListNodeView *set = g_listA_ad8420;
        g_listA_ad8420 = set->next;
        set->next = g_listB_ad8484;
        if (g_listB_ad8484 != NULL) {
            g_listB_ad8484->prev = set;
        }
        set->prev = NULL;
        g_listB_ad8484 = set;
    }
}

// FUNCTION: LEGOINDY 0x006a0230
void Unk_006a0230(void) {
    g_listB_ad8484 = 0;
}

// FUNCTION: LEGOINDY 0x006a0240
void Unk_006a0240(f32 *src) {
    FUN_0069ff10((f32 *)&g_unk00ad8540, src);
}

// FUNCTION: LEGOINDY 0x006a0250
i32 instNuGCutSceneIsFinished(void *cutscene) {
    i32 flags = *(i32 *)((char *)cutscene + 0x88);
    i32 bit = (flags << 19) >> 31;
    return bit;
}

struct CsTimeScene {
    i32 version;
    u8 pad4[4];
    f32 duration;
    u8 padc[0x38 - 0xc];
    u8 flags;
    u8 pad39[7];
    u8 last_stream;
    u8 pad41;
    u16 total_stream_frames;
};

struct CsTimeInst {
    u8 pad0[0x58];
    CsTimeScene *scene;
    CsTimeScene *saved_scene;
    u8 pad60[0x90 - 0x60];
    f32 current_frame;
    u8 pad94[4];
    f32 rate;
    u8 pad9c[0xe0 - 0x9c];
    f32 accumulated_duration;
};

// FUNCTION: LEGOINDY 0x006a0270
f32 instNuGCutSceneTimeLeft(CsTimeInst *instance) {
    CsTimeScene *scene;
    f32 frames_left;
    f32 time_left = 0.0f;

    if (instance != NULL && instance->scene != NULL) {
        scene = instance->scene;
        if (scene->version >= 10) {
            frames_left = scene->total_stream_frames - instance->current_frame;
        } else {
            if (scene->version >= 2 && (scene->flags & 1) != 0 && scene->last_stream != 0) {
                return FLT_MAX;
            }
            frames_left = scene->duration - 1.0 - instance->current_frame;
        }
        if (frames_left > time_left) {
            if (instance->rate == 0.0f) {
                return FLT_MAX;
            }
            return NuFdiv(frames_left, instance->rate);
        }
    }
    return time_left;
}

// FUNCTION: LEGOINDY 0x006a0300
f32 instCutSceneTimeElapsed(CsTimeInst *instance) {
    if (instance == 0 || instance->scene == 0) {
        return 0.0f;
    }
    if (instance->rate == 0.0f) {
        return 0.0f;
    }
    return NuFdiv(instance->accumulated_duration + instance->current_frame - 1.0, instance->rate);
}

// FUNCTION: LEGOINDY 0x006a0360
f32 instNuGCutSceneTotalTime(CsTimeInst *instance) {
    if (instance == 0 || instance->scene == 0 || instance->scene->version < 10 || instance->rate == 0.0f) {
        return 0.0f;
    }
    return NuFdiv((f32)instance->saved_scene->total_stream_frames, instance->rate);
}

// GLOBAL: LEGOINDY 0x0097066c
extern i32 g_unk0097066c;
// GLOBAL: LEGOINDY 0x00970670
extern i32 g_unk00970670;

// FUNCTION: LEGOINDY 0x006a03b0
void FUN_006a03b0(i32 a, i32 b) {
    g_unk0097066c = a;
    g_unk00970670 = b;
}

struct Unk006c9390CutScene {
    u8 pad0[0x88];
    u32 flags0 : 2;
    u32 paused : 1;
};
struct instnugcutscene_s_6a0070;

// FUNCTION: LEGOINDY 0x006a03d0
void instNuGCutScenePause(instnugcutscene_s_6a0070 *cutscene_, i32 pause) {
    Unk006c9390CutScene *cutscene = (Unk006c9390CutScene *)cutscene_;
    cutscene->paused = pause;
}

struct Unk006a03f0Sub {
    u8 pad0[8];
    f32 f8;
};

struct Unk006c93b0Aux {
    u8 pad0[9];
    i8 b9;
};

struct Unk006c93b0CutScene {
    u8 pad0[0x58];
    Unk006a03f0Sub *sub;
    u8 pad1[0x88 - 0x5c];
    u32 flags88;
    u32 flags8c;
    f32 f90;
    f32 f94;
    u8 pad2[0x9c - 0x98];
    Unk006c93b0Aux *aux;
    u8 pad3[0xb0 - 0xa0];
    void *chained;      // 0xb0
    void *end_callback; // 0xb4
};

// FUNCTION: LEGOINDY 0x006a03f0
void instNuGCutSceneEndButNotSystems(Unk006c93b0CutScene *cs) {
    cs->f90 = cs->sub->f8;
    cs->f94 = cs->sub->f8;
    cs->flags8c &= ~0x40;
    cs->flags88 = (cs->flags88 & ~2) | 0x1000;
    if (cs->aux && cs->aux->b9 >= 0) {
        g_Unk00ad84a5 = 0;
    }
}

// FUNCTION: LEGOINDY 0x006a0440
void instNuGCutSceneResume(Unk006c93b0CutScene *cs) {
    cs->flags88 &= ~0x800;
}

// FUNCTION: LEGOINDY 0x006a0450
void instNuGCutSceneSuspend(Unk006c93b0CutScene *cs) {
    cs->flags88 |= 0x800;
}

struct Unk006c9420CutScene {
    u8 pad0[0x88];
    u32 flags0 : 13;
    u32 repeat_count : 5;
};

// FUNCTION: LEGOINDY 0x006a0460
void instNuGCutSceneSetRepeatCount(Unk006c9420CutScene *cs, i32 count) {
    if (count > 0x1f) {
        count = 0x1f;
    }
    cs->repeat_count = count;
}

// FUNCTION: LEGOINDY 0x006a0490
void FUN_006a0490(Unk006c93b0CutScene *cs, i32 on) {
    cs->flags8c = (cs->flags8c & ~0x40) | ((on & 1) << 6);
    cs->flags88 = (cs->flags88 & ~0x20) | ((on & 1) << 5);
}

// FUNCTION: LEGOINDY 0x006a04d0
void instNuGCutSceneSetChained(Unk006c93b0CutScene *cs, void *chained) {
    cs->chained = chained;
}

// FUNCTION: LEGOINDY 0x006a04e0
void instNuGCutSceneSetEndCallback(Unk006c93b0CutScene *cs, void *callback) {
    cs->end_callback = callback;
}

struct CsCamTarget {
    void *target;
    f32 start_frame;
    f32 duration;
    i8 target_index;
    u8 padd[3];
};

struct CsCamState {
    u8 flags;
    u8 event_index;
    u8 pad2[2];
};

struct CsCamInst {
    CsCamTarget *targets;
    CsCamState *states;
    u8 state_index;
    u8 camera_index;
    u8 next_target_index;
    u8 target_capacity;
    u8 target_count;
};

struct CsCamOwner {
    u8 pad0[0x9c];
    CsCamInst *camera_instance;
};

// FUNCTION: LEGOINDY 0x006a04f0
void instNuGCutSceneAllocCameraTargets(CsCamOwner *instance, i32 count, CsVariptr *buffer) {
    CsCamInst *camera = instance->camera_instance;
    if (camera != 0 && count != 0) {
        camera->target_capacity = count;
        buffer->addr = (buffer->addr + 15) & ~15;
        camera->targets = (CsCamTarget *)buffer->addr;
        buffer->addr += count * sizeof(CsCamTarget);
        memset(camera->targets, 0, count * sizeof(CsCamTarget));
    }
}

struct Unk006c9c40Bounds {
    f32 min[3];
    f32 max[3];
};

struct Unk006a0c80Model {
    u8 pad0[0x20];
    Unk006c9c40Bounds *bounds; // 0x20
};

struct Unk006c9c40CutScene {
    u8 pad0[0x58];
    Unk006a0c80Model *model; // 0x58
    u8 pad1[0x60 - 0x5c];
    f32 center[3]; // 0x60
};

struct CutLoc {
    u8 pad0[0x50];
    void *animation;
    u8 pad54[0x10];
};

struct CutLocSys_6a0070 {
    CutLoc *locators;
    u8 pad4[4];
    u8 count;
};

struct CutRigid {
    u8 pad0[0x4c];
    void *animation;
    void *state_animation;
    u8 pad54[8];
};

struct CutRigidSys {
    CutRigid *rigids;
    u16 count;
};

struct CutChar {
    numtx_s matrix;
    char *name;
    void *animation;
    void *face_animation;
    void *extra_animation;
    u8 pad50[0x14];
};

struct CutCharSys_6a0070 {
    CutChar *characters;
    u16 count;
};

struct CutTrig {
    u8 pad0[8];
    void *state_animation;
};

struct CutTrigSys {
    i32 count;
    CutTrig *events;
};

struct CutCam {
    u8 pad0[8];
    void *animation;
    void *state_animation;
    u8 pad10[0xc];
    void *focus_animation;
    void *focus_state_animation;
};

struct CUT_SCENE_LOAD_6a0070 {
    i32 version;
    u8 pad4[4];
    f32 duration;
    u8 padc[4];
    CutCam *camera_system;
    CutRigidSys *rigid_system;
    CutCharSys_6a0070 *character_system;
    CutLocSys_6a0070 *locator_system;
    u8 pad20[4];
    CutTrigSys *trigger_system;
};

#define NULL 0
#define CUT_LOAD_CAMERA_SYSTEM CutCam
#define CUT_LOAD_LOCATOR_SYSTEM CutLocSys_6a0070
#define CUT_LOAD_RIGID_SYSTEM CutRigidSys
#define CUT_LOAD_CHARACTER_SYSTEM CutCharSys_6a0070
#define CUT_LOAD_TRIGGER_SYSTEM CutTrigSys
#define CUT_LOAD_LOCATOR CutLoc
#define CUT_LOAD_RIGID CutRigid
#define CUT_LOAD_CHARACTER CutChar

struct SwLoc {
    u8 pad0[0x50];
    void *animation;
    u8 pad54[0x64 - 0x54];
};

struct SwLocSys {
    SwLoc *locators;
    void *types;
    u8 count;
};

struct SwRigid {
    u8 pad0[0x4c];
    void *animation;
    void *state_animation;
    void *locator;
    u8 pad58;
    u8 uses_locator;
    u8 locator_index;
    u8 pad5b;
};

struct SwRigidSys {
    SwRigid *rigids;
    u16 count;
};

struct SwChar {
    u8 pad0[0x44];
    void *animation;
    void *face_animation;
    void *extra_animation;
    u8 pad50[4];
    void *locator;
    u8 pad58[6];
    u8 locator_count;
    u8 pad5f;
    u8 locator_index;
    u8 pad61[3];
};

struct SwCharSys {
    SwChar *characters;
    u16 count;
};

struct SwTrig {
    u8 pad0[8];
    void *state_animation;
};

struct SwTrigSys {
    i32 count;
    SwTrig *events;
};

struct SwScene {
    u8 pad0[0x14];
    SwRigidSys *rigid_system;
    SwCharSys *character_system;
    SwLocSys *locator_system;
    u8 pad20[4];
    SwTrigSys *trigger_system;
    u8 pad28[4];
    u32 filename;
    u32 stream_buffer_0;
    u32 stream_buffer_1;
    u32 flags;
};

struct SwInstance {
    u8 pad0[0x58];
    SwScene *scene;
    SwScene *saved_scene;
    u8 pad60[0x88 - 0x60];
    i32 pad_bits : 28;
    i32 active_stream_buffer : 1;
    u8 pad8c[0xbc - 0x8c];
    SwScene *stream_buffers[2];
};

struct ActInst {
    ActInst *next;
    int pad4;
    char name[1];
};

// GLOBAL: LEGOINDY 0x00ad8484
extern ActInst *active_cutscene_instances;

void Unk_0069fd80(char *name);

// FUNCTION: LEGOINDY 0x006a0530
void Unk_006a0530(void) {
}

// FUNCTION: LEGOINDY 0x006a0540
ActInst *instNuGCutSceneFindActive(char *name) {
    ActInst *instance;
    for (instance = active_cutscene_instances; instance != NULL; instance = instance->next) {
        if (NuStrICmp(name, instance->name) == 0) {
            return instance;
        }
    }
    Unk_0069fd80(name);
    return NULL;
}

struct CsUserView {
    u32 pad0;
    i32 f4;
    i32 f8;
};

// FUNCTION: LEGOINDY 0x006a0580
i32 Unk_006a0580(CsUserView *a, CsUserView *b) {
    return a != NULL && b != NULL && a->f8 == b->f8 && a->f4 == b->f4;
}

struct Unk006a05b0Table {
    u8 pad0[4];
    u16 count; // 0x4
};

struct Unk006a05b0Scene {
    u8 pad0[0x14];
    Unk006a05b0Table *table; // 0x14
};

struct Unk006c9570Entry {
    u8 pad0[0x10];
};

struct Unk006a05b0Node {
    Unk006a05b0Node *next;
    u8 pad4[0x58 - 0x4];
    Unk006a05b0Scene *scene; // 0x58
    u8 pad5c[0xa0 - 0x5c];
    Unk006c9570Entry **entries; // 0xa0
};

// GLOBAL: LEGOINDY 0x00ad8484
extern Unk006a05b0Node *g_unk00ad8484;

// FUNCTION: LEGOINDY 0x006a05b0
Unk006a05b0Node *FUN_006a05b0(CsUserView *key) {
    for (Unk006a05b0Node *node = g_unk00ad8484; node != NULL; node = node->next) {
        if (node->scene != NULL && node->scene->table != NULL) {
            for (i32 i = 0; i < node->scene->table->count; i++) {
                CsUserView *entry = (CsUserView *)&(*node->entries)[i];
                if (Unk_006a0580(entry, key)) {
                    return node;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x006a0610
i32 instNuGCutSceneAddCamTgt(CsCamOwner *owner, void *target, f32 start_frame, f32 duration, i8 target_index) {
    CsCamInst *camera = owner->camera_instance;
    CsCamTarget *entry;
    if (camera == NULL || camera->target_count >= camera->target_capacity) {
        return 0;
    }
    entry = &camera->targets[camera->target_count++];
    entry->target = target;
    entry->start_frame = start_frame;
    entry->duration = duration;
    entry->target_index = target_index;
    return 1;
}

struct SwBounds {
    u8 pad0[0xc];
    f32 min[3];
    f32 max[3];
};

struct SwClipScene {
    u8 pad0[0x20];
    SwBounds *bounds;
};

struct SwClipInstance {
    u8 pad0[0x18];
    f32 matrix[16];
    SwClipScene *scene;
    u8 pad5c[4];
    f32 center[3];
    u8 pad6c[0x84 - 0x6c];
    f32 radius_squared;
    u32 flags;
};

f32 DistSqrToUnk6ee410(nuvec_s *a);

i32 NuCameraClipTestExtents(nuvec_s *b, nuvec_s *min, numtx_s *mtx, f32 r, i32 z);

// FUNCTION: LEGOINDY 0x006a0660
static void instNuGCutSceneClipTest(SwClipInstance *instance) {
    SwClipScene *scene = instance->scene;
    instance->flags |= 0x400;
    if (scene->bounds == NULL) {
        return;
    }
    if ((instance->flags & 0x200) != 0) {
        f32 distance = DistSqrToUnk6ee410((nuvec_s *)instance->center);
        if (distance > instance->radius_squared) {
            instance->flags &= ~0x400;
            return;
        }
    }
    if ((instance->flags & 0x100) != 0) {
        if ((instance->flags & 0x80) != 0) {
            if (NuCameraClipTestExtents((nuvec_s *)scene->bounds, (nuvec_s *)scene->bounds->min, (numtx_s *)instance->matrix, 0.0f, 0) ==
                0) {
                instance->flags &= ~0x400;
            }
        } else if (NuCameraClipTestExtents((nuvec_s *)scene->bounds, (nuvec_s *)scene->bounds->min, (numtx_s *)&numtx_identity.m00, 0.0f,
                                           0) == 0) {
            instance->flags &= ~0x400;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006a0660(SwClipInstance *a, SwClipInstance *b) {
    instNuGCutSceneClipTest(a);
    instNuGCutSceneClipTest(b);
}

// FUNCTION: LEGOINDY 0x006a06f0
void CutSceneSwapStreamAsset(SwInstance *instance) {
    SwScene *saved = instance->saved_scene;
    SwScene *scene = instance->stream_buffers[instance->active_stream_buffer & 1];
    SwLocSys *locators;
    SwLocSys *saved_locators;
    SwRigidSys *rigids;
    SwRigidSys *saved_rigids;
    SwCharSys *characters;
    SwCharSys *saved_characters;
    SwTrigSys *triggers;
    i32 i;
    instance->scene = scene;
    scene->filename = saved->filename;
    scene->stream_buffer_0 = saved->stream_buffer_0;
    scene->stream_buffer_1 = saved->stream_buffer_1;
    scene->flags = (scene->flags & ~2U) | (saved->flags & 2);
    saved_locators = saved->locator_system;
    locators = scene->locator_system;
    if (locators != NULL) {
        for (i32 locator = 0; locator < locators->count; ++locator) {
            void *animation = locators->locators[locator].animation;
            locators->locators[locator] = saved_locators->locators[locator];
            locators->locators[locator].animation = animation;
        }
        locators->types = saved_locators->types;
    }
    saved_rigids = saved->rigid_system;
    rigids = scene->rigid_system;
    if (rigids != NULL && rigids->rigids != NULL) {
        for (i = 0; i < rigids->count; ++i) {
            void *animation = rigids->rigids[i].animation;
            void *state_animation = rigids->rigids[i].state_animation;
            rigids->rigids[i] = saved_rigids->rigids[i];
            rigids->rigids[i].animation = animation;
            rigids->rigids[i].state_animation = state_animation;
            if (rigids->rigids[i].locator != NULL && rigids->rigids[i].uses_locator != 0 && rigids->rigids[i].locator_index != 0xff) {
                rigids->rigids[i].locator = &scene->locator_system->locators[rigids->rigids[i].locator_index];
            }
        }
    }
    saved_characters = saved->character_system;
    characters = scene->character_system;
    if (characters != NULL) {
        for (i = 0; i < characters->count; ++i) {
            void *animation = characters->characters[i].animation;
            void *face = characters->characters[i].face_animation;
            void *extra = characters->characters[i].extra_animation;
            void *locator = characters->characters[i].locator;
            characters->characters[i] = saved_characters->characters[i];
            characters->characters[i].animation = animation;
            characters->characters[i].face_animation = face;
            characters->characters[i].extra_animation = extra;
            if (locator != NULL && characters->characters[i].locator_count != 0 && characters->characters[i].locator_index != 0xff) {
                characters->characters[i].locator = &scene->locator_system->locators[characters->characters[i].locator_index];
            }
        }
    }
    triggers = scene->trigger_system;
    if (triggers != NULL) {
        SwTrig *from = saved->trigger_system->events;
        SwTrig *to = triggers->events;
        for (i = 0; i < triggers->count; ++i) {
            void *animation = to[i].state_animation;
            to[i] = from[i];
            to[i].state_animation = animation;
        }
    }
}

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a0920
void copyAnims(CUT_SCENE_LOAD_6a0070 *target, CUT_SCENE_LOAD_6a0070 *source) {
    i32 i;
    CUT_LOAD_CAMERA_SYSTEM *source_camera = source->camera_system;
    CUT_LOAD_CAMERA_SYSTEM *target_camera = target->camera_system;
    CUT_LOAD_LOCATOR_SYSTEM *source_locators;
    CUT_LOAD_LOCATOR_SYSTEM *target_locators;
    CUT_LOAD_RIGID_SYSTEM *source_rigids;
    CUT_LOAD_RIGID_SYSTEM *target_rigids;
    CUT_LOAD_CHARACTER_SYSTEM *source_characters;
    CUT_LOAD_CHARACTER_SYSTEM *target_characters;
    CUT_LOAD_TRIGGER_SYSTEM *source_triggers;
    CUT_LOAD_TRIGGER_SYSTEM *target_triggers;

    if ((target->version & 0xff) >= 5) {
        target_camera->focus_animation = source_camera->focus_animation;
        target_camera->focus_state_animation = source_camera->focus_state_animation;
    }
    if (source_camera->animation != NULL) {
        target_camera->animation = source_camera->animation;
    }
    target_camera->state_animation = source_camera->state_animation;
    source_locators = source->locator_system;
    if (source_locators != NULL) {
        target_locators = target->locator_system;
        if (source_locators->locators != NULL) {
            for (i = 0; i < source_locators->count; ++i) {
                CUT_LOAD_LOCATOR *from = &source_locators->locators[i];
                if (from->animation != NULL) {
                    target_locators->locators[i].animation = from->animation;
                }
            }
        }
    }
    source_rigids = source->rigid_system;
    if (source_rigids != NULL) {
        target_rigids = target->rigid_system;
        if (source_rigids->rigids != NULL) {
            for (i = 0; i < source_rigids->count; ++i) {
                CUT_LOAD_RIGID *from = &source_rigids->rigids[i];
                CUT_LOAD_RIGID *to = &target_rigids->rigids[i];
                if (from->animation != NULL) {
                    to->animation = from->animation;
                }
                to->state_animation = from->state_animation;
            }
        }
    }
    source_characters = source->character_system;
    if (source_characters != NULL) {
        target_characters = target->character_system;
        if (source_characters->characters != NULL) {
            for (i = 0; i < source_characters->count; ++i) {
                CUT_LOAD_CHARACTER *from = &source_characters->characters[i];
                CUT_LOAD_CHARACTER *to = &target_characters->characters[i];
                if (from->animation != NULL) {
                    to->animation = from->animation;
                }
                if (from->face_animation != NULL) {
                    to->face_animation = from->face_animation;
                }
                if (from->extra_animation != NULL) {
                    to->extra_animation = from->extra_animation;
                }
            }
        }
    }
    source_triggers = source->trigger_system;
    if (source_triggers != NULL) {
        target_triggers = target->trigger_system;
        if (source_triggers->events != NULL) {
            for (i = 0; i < source_triggers->count; ++i) {
                target_triggers->events[i].state_animation = source_triggers->events[i].state_animation;
            }
        }
    }
    target->duration = source->duration;
}

struct HoldScene {
    char pad0[8];
    f32 duration;
    char pad1[0x20];
    char *filename;
};

struct HoldInst {
    char pad0[0x58];
    HoldScene *scene;
    char pad1[0x34];
    f32 current_frame;
    void Hold();
};

void Unk_0069fd80(void);

void Unk_0069fd90(i32 arg);

struct Unk006a0ac0Scene {
    char pad0[0x2c];
    i32 v2c;
};

struct Unk006a0ac0Obj {
    char pad0[0x58];
    Unk006a0ac0Scene *scene;
    char pad5c[0x88 - 0x5c];
    u32 flags88;
    u32 flags8c;
    char pad90[0xbc - 0x90];
    i32 vbc;
    i32 vc0;
    char padc4[0xec - 0xc4];
    volatile i32 vec;
};

// FUNCTION: LEGOINDY 0x006a0a90
i32 Unk_006a0a90(void) {
    return 1;
}

// GLOBAL: LEGOINDY 0x00ad84c8
extern int g_cutSceneLoadingInstance_ad84c8;

// FUNCTION: LEGOINDY 0x006a0aa0
i32 instNuGCutScenePreload(i32 inst) {
    if (g_cutSceneLoadingInstance_ad84c8 != 0) {
        return 0;
    }
    g_cutSceneLoadingInstance_ad84c8 = inst;
    return 1;
}

// FUNCTION: LEGOINDY 0x006a0ac0
i32 instNuGCutSceneSwapBuffers(Unk006a0ac0Obj *o, i32 arg) {
    if ((o->flags8c & 0x80) != 0 && arg == 0) {
        Unk_0069fd90(o->scene->v2c);
        return 0;
    }
    if (o->vec != 0) {
        Unk_0069fd90(o->scene->v2c);
        return 0;
    }
    if ((o->flags88 & 0x10000000) != 0) {
        o->flags88 &= ~0x10000000;
        o->vec = o->vc0;
    } else {
        o->flags88 |= 0x10000000;
        o->vec = o->vbc;
    }
    Unk_0069fd90(o->scene->v2c);
    return 1;
}

// GLOBAL: LEGOINDY 0x00970674
extern i32 g_unk00970674;

// FUNCTION: LEGOINDY 0x006a0b50
void Unk_006a0b50(i32 v) {
    g_unk00970674 = v;
}

// FUNCTION: LEGOINDY 0x006a0b60
void HoldInst::Hold() {
    current_frame = scene->duration - 1.0f;
    Unk_0069fd80(scene->filename);
}

// FUNCTION: LEGOINDY 0x006a0b80
i32 instNuGCutSceneCharGetStartMtx(CsTimeInst *owner, char *name, numtx_s *out) {
    CutCharSys_6a0070 *system = ((CUT_SCENE_LOAD_6a0070 *)owner->scene)->character_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        CutChar *character = &system->characters[i];
        if (NuStrICmp(name, character->name) == 0) {
            *out = character->matrix;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a0c80
static void NuGCutSceneUpdateMtx(Unk006c9c40CutScene *cs, f32 *mtx) {
    if (cs->model->bounds != 0) {
        cs->center[0] = (f32)((cs->model->bounds->max[0] + cs->model->bounds->min[0]) * 0.5);
        cs->center[1] = (f32)((cs->model->bounds->max[1] + cs->model->bounds->min[1]) * 0.5);
        cs->center[2] = (f32)((cs->model->bounds->max[2] + cs->model->bounds->min[2]) * 0.5);
    } else {
        cs->center[0] = 0.0f;
        cs->center[1] = 0.0f;
        cs->center[2] = 0.0f;
    }
    if (mtx != 0) {
        NuVecMtxTransform((nuvec_s *)cs->center, (nuvec_s *)cs->center, (numtx_s *)mtx);
    }
}

// Keeps the register-convention static above alive until its real callers
// are matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006a0c80(Unk006c9c40CutScene *cs, f32 *mtx) {
    NuGCutSceneUpdateMtx(cs, mtx);
}

struct Unk006c9ca0Alloc {
    void *Alloc(i32 size, i32 flags, const char *file, i32 line);
};

struct Unk006a0ce0Out {
    u32 w0;
    u32 data;
    u32 w8;
    u32 wc;
};

// FUNCTION: LEGOINDY 0x006a0ce0
static Unk006a0ce0Out *Unk_006a0ce0(u32 *arena, i32 *count) {
    Unk006a0ce0Out *out = 0;
    if (count != 0 && *count != 0) {
        if (arena != 0) {
            out = (Unk006a0ce0Out *)((*arena + 0xf) & 0xfffffff0);
            *arena = (u32)(out + 1);
            memset(out, 0, sizeof(*out));
            *arena = (*arena + 0xf) & 0xfffffff0;
            out->data = *arena;
            *arena += *count * 4;
            memset((void *)out->data, 0, *count * 4);
        } else {
            out = (Unk006a0ce0Out *)g_unk00ad84d4_6c9ca0->Alloc(0x10, 1, CUT_SOURCE_FILE, 0xbb4);
            out->data = (u32)g_unk00ad84d4_6c9ca0->Alloc(*count * 4, 1, CUT_SOURCE_FILE, 0xbb5);
        }
    }
    return out;
}

struct CsCamStartSys {
    u32 count;
    u8 pad4[0x10 - 4];
    u8 starting_camera;
};

// FUNCTION: LEGOINDY 0x006a0d80
static void CutCameraSysStart(CsCamInst *state, CsCamStartSys *system) {
    u32 i;
    state->state_index = 0;
    state->camera_index = system->starting_camera;
    state->next_target_index = 0;
    for (i = 0; i < system->count; ++i) {
        CsCamState *camera_state = &state->states[i];
        camera_state->flags &= ~2;
        camera_state->event_index = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006a0d80(CsCamInst *a, CsCamStartSys *b, CsCamInst *c, CsCamStartSys *d) {
    CutCameraSysStart(a, b);
    CutCameraSysStart(c, d);
}

#undef CUT_LOAD_CAMERA_SYSTEM
#undef CUT_LOAD_LOCATOR_SYSTEM
#undef CUT_LOAD_RIGID_SYSTEM
#undef CUT_LOAD_CHARACTER_SYSTEM
#undef CUT_LOAD_TRIGGER_SYSTEM
#undef CUT_LOAD_LOCATOR
#undef CUT_LOAD_RIGID
#undef CUT_LOAD_CHARACTER

static void NuPrim2DAddCLR(u32 c);
// SYNTHETIC: LEGOINDY 0x0069fdc0 NuFdiv
// SYNTHETIC: LEGOINDY 0x0069fe00 NuSinApprox
// SYNTHETIC: LEGOINDY 0x0069ffd0 NuPrim2DAddCLR

static f32 NuFabs(f32 f);

static f32 NuSinApprox(i32 angle);
struct GCutscene;

typedef void (*GCutsceneCallback)(void *);

typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t, void *user);

// Case-insensitive string compare (lives in the nupad_gen.cpp range).
extern int NuStrICmp(const char *a, const char *b);
GCutsceneItemCallback g_cutsceneCallback_ad84e0;
GCutsceneCallback g_cutsceneCallback_ad84e8;
GCutsceneCallback g_cutsceneCallback_ad84ec;
GCutsceneCallback g_cutsceneCallback_ad84f0;
GCutsceneCallback g_cutsceneCallback_ad84f4;
GCutsceneCallback g_cutsceneCallback_ad84f8;
GCutsceneCallback g_cutsceneCallback_ad8504;
// GLOBAL: LEGOINDY 0x029f3c64
unsigned char g_unk_029f3c64;
// GLOBAL: LEGOINDY 0x029f3c65
unsigned char g_unk_029f3c65;

// Sequence header: items pointer, then a 16-bit count.
struct GCutsceneSeq {
    void *items;
    unsigned short count;
};

struct GCutsceneData {
    unsigned char pad[0x18];
    GCutsceneSeq *seq18;
};

struct GCutscene {
    unsigned char pad[0x18];
    int field_18;
    unsigned char pad2[0x58 - 0x1c];
    GCutsceneData *data;
};

// Named table entries, stride 0x34: name pointer first, a byte at +0xa.
struct Unk006a5750Item {
    const char *name;
    unsigned char pad[6];
    unsigned char value_a;
    unsigned char pad2[0x34 - 0xb];
};

struct Unk006a5750Table {
    unsigned char pad[8];
    int count;
    Unk006a5750Item *items;
};

// Per-item 4-byte state, flags in bytes 2 and 3.
struct Unk006ce710Entry {
    unsigned char pad[2];
    unsigned char flags2;
    unsigned char flags3;
};

struct Unk006a5750 {
    unsigned char pad[8];
    Unk006a5750Table *table;
    Unk006ce710Entry *entries;
};

// Element of the +0x64 array in FindTexAnimFromMtl, stride 0x20.
struct Unk006ca3c0Entry {
    unsigned char pad[0x10];
    int id;
    unsigned char pad2[0x20 - 0x14];
};

struct FindTexAnimFromMtl {
    unsigned char pad[0x60];
    int entryCount;
    Unk006ca3c0Entry *entries;
};

struct Unk006a13c0Item {
    unsigned char pad[0x9a];
    unsigned char type;
};

struct FindMtlInHGObj {
    unsigned char pad[0xc];
    Unk006a13c0Item **items;
    int itemCount;
};

#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nu3d/nuspecial.h"

typedef union DWA_CURVE_CELL { // size 0x4
    f32 constant;
    void *encoded;
} DWA_CURVE_CELL;

typedef union DWA_FRAME_HEADER {
    f32 duration;
    i32 magic;
} DWA_FRAME_HEADER;

typedef union DWA_NODE_COUNT {
    i16 legacy;
    u16 modern;
} DWA_NODE_COUNT;

typedef struct NUANIMDATA2 {   // size 0x14
    DWA_FRAME_HEADER header;   // 0x00
    DWA_NODE_COUNT node_count; // 0x04
    i16 curve_count;           // 0x06
    i16 chunk_count;           // 0x08
    u16 modern_frame_count;    // 0x0a
    DWA_CURVE_CELL *curves;    // 0x0c
    i8 *curve_types;           // 0x10
} NUANIMDATA2;

typedef struct NUANIMDATA2_SKELETAL { // size 0x18
    NUANIMDATA2 prefix;               // 0x00
    i8 *node_flags;                   // 0x14
} NUANIMDATA2_SKELETAL;

typedef struct ANI3_HEADER {  // size 0x3c
    i32 magic;                // 0x00
    u16 node_count;           // 0x04
    u16 key_count;            // 0x06
    u16 key_stride;           // 0x08
    u16 frame_count;          // 0x0a
    u16 curve_count;          // 0x0c
    u16 first_frame;          // 0x0e
    u8 end_frame;             // 0x10
    u8 constant_index;        // 0x11
    u8 fixed_up;              // 0x12
    u8 format_flags;          // 0x13
    u16 next_block;           // 0x14
    u16 declared_end_frame;   // 0x16
    u8 pad_18[4];             // 0x18
    f32 minimum;              // 0x1c
    f32 scale;                // 0x20
    ANI3_SCALEMIN *scale_min; // 0x24
    i16 *constants;           // 0x28
    u16 *curve_types;         // 0x2c
    u8 *keys;                 // 0x30
    u8 *node_flags;           // 0x34
    void *extra_data;         // 0x38
} ANI3_HEADER;

f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *, NUANIM_TIME2 *, u32);

void NuAnimData2CalcTime(NUANIMDATA2 *, f32, NUANIM_TIME2 *);
struct nugscn_s;

typedef struct nugscn_s NUGSCN;
struct NUHGOBJ_EVAL;

typedef struct NUHGOBJ_EVAL NUHGOBJ_EVAL;

typedef struct state_anim_s { // size 0xc
    u16 count;
    u16 unknown_0002;
    f32 *times;
    u8 *values;
} STATE_ANIM;

typedef struct cut_load_bounds_s { // size 0x18
    NUVEC min;
    NUVEC max;
} CUT_LOAD_BOUNDS;
struct nugscn_s;
struct cut_load_character_animation_s;
struct cut_load_locator_instance_system_s;
struct ANI3_HEADER;
struct CUT_LOOKAT_STATE;
struct NUHGOBJ_EVAL;
struct cut_load_locator_instance_s;
struct instnugcutscene_s;
struct numtl_s;
struct nuhspecial_s;

typedef struct CUT_LOCATOR_ANIMATION { // size 0x54
    NUMTX base_matrix;                 // 0x00
    NUVEC pivot;                       // 0x40
    f32 locator_scale;                 // 0x4c
    struct ANI3_HEADER *animation;     // 0x50
} CUT_LOCATOR_ANIMATION;

typedef struct CUT_CHARACTER_ANIMATION { // size 0x64
    NUMTX base_matrix;                   // 0x00
    u8 unknown_40[4];                    // 0x40
    struct ANI3_HEADER *animation;       // 0x44
    struct NUANIMDATA2 *face_animation;  // 0x48
    struct NUANIMDATA2 *extra_animation; // 0x4c
    u8 unknown_50[0x4];                  // 0x50
    void *locator;                       // 0x54
    f32 animation_rate;                  // 0x58
    u8 flags;                            // 0x5c
    u8 animation_index;                  // 0x5d
    u8 has_locator;                      // 0x5e
    u8 unknown_5f;                       // 0x5f
    u8 locator_index;                    // 0x60
    u8 blend_time;                       // 0x61
    u8 unknown_62;                       // 0x62
    i8 start_frame;                      // 0x63
} CUT_CHARACTER_ANIMATION;

typedef struct cut_scene_load_s CUT_SCENE_LOAD;

typedef struct cut_load_character_s CUT_LOAD_CHARACTER;

typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;

typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;
#ifdef __cplusplus
#endif

typedef struct CUT_RIGID_ANIMATION { // size 0x50
    NUMTX base_matrix;               // 0x00
    char *name;                      // 0x40
    struct nugscn_s *scene;          // 0x44
    void *special_object;            // 0x48
    struct ANI3_HEADER *animation;   // 0x4c
} CUT_RIGID_ANIMATION;

#ifdef __cplusplus
#endif

/* cut_load_character_s.flags */
#define CUT_CHARACTER_MODEL_ONLY                                                                                                           \
    0x2                               /* drawn from a loaded character model (CutSceneFindModel's model_only),                             \
                                         not a player */
#define CUT_CHARACTER_SHADOW 0x10     /* casts the blob shadow */
#define CUT_CHARACTER_REFLECTION 0x20 /* drawn reflected within CutReflectRange */

#ifdef __cplusplus
#endif

/* cut_load_locator_s.flags */
#define CUTLOC_PIVOT 0x4        /* the matrix is moved by the locator's pivot */
#define CUTLOC_VISIBLE 0x8      /* shown when its animation has no visibility curve */
#define CUTLOC_FINITE_SHOT 0x10 /* its debris effect fires once (AddScaledFiniteShotDebrisEffect) */
#define CUTLOC_PERSISTENT                                                                                                                  \
    0x20 /* its debris effect is one instance that follows the locator                                                                     \
            (AddDebrisEffect) */

typedef struct cut_load_locator_s {         // size 0x64
    NUMTX matrix;                           // 0x00
    NUVEC pivot;                            // 0x40
    f32 scale;                              // 0x4c
    struct NUANIMDATA2_SKELETAL *animation; // 0x50
    u32 unknown_54;                         // 0x54
    u8 flags;                               // 0x58
    u8 type_index;                          // 0x59
    u8 joint_index;                         // 0x5a
    u8 tracks_self;                         // 0x5b
    u8 unknown_5c[8];                       // 0x5c
} CUT_LOAD_LOCATOR;

/* cut_load_locator_type_s.flags: what drives the locators of the type, from
 * CutSceneLocatorFixUp and the locator update, which take the first bit set in
 * this order: DEBRIS, FUNCTION, VFX, SFX, LOOK_AT. */
#define CUTLOCATOR_DEBRIS 0x1   /* a debris effect by name (LookupDebrisEffectPage) */
#define CUTLOCATOR_FUNCTION 0x2 /* a locator function by name (CutFindLocatorFunction) */
#define CUTLOCATOR_SFX 0x4      /* a sound (NuCutSceneRequestSFX, NuCutSceneSFXUpdate) */
#define CUTLOCATOR_LOOK_AT 0x8  /* CutSceneLocatorLookAtUpdate */
#define CUTLOCATOR_VFX 0x10     /* a visual effect (LookupLocatorVfxFn) */

typedef struct cut_load_locator_type_s { // size 0xc
    char *name;                          // 0x0
    u8 flags;                            // 0x4
    u8 unknown_05;                       // 0x5
    u16 function_index;                  // 0x6
    u32 unknown_08;                      // 0x8
} CUT_LOAD_LOCATOR_TYPE;

typedef struct cut_load_locator_system_s { // size 0xc
    CUT_LOAD_LOCATOR *locators;            // 0x0
    CUT_LOAD_LOCATOR_TYPE *types;          // 0x4
    u8 count;                              // 0x8
    u8 type_count;                         // 0x9
    u8 unknown_0a[2];                      // 0xa
} CUT_LOAD_LOCATOR_SYSTEM;

typedef struct cut_load_rigid_s {           // size 0x5c
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct nugscn_s *scene;                 // 0x44
    void *special;                          // 0x48
    struct NUANIMDATA2_SKELETAL *animation; // 0x4c
    STATE_ANIM *state_animation;            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    u8 flags;         // 0x58
    u8 uses_locator;  // 0x59
    u8 locator_index; // 0x5a
    u8 unknown_5b;    // 0x5b
} CUT_LOAD_RIGID;

/* CUT_LOAD_RIGID.flags */
#define CUTRIGID_VISIBLE 0x1   /* the state animation's visibility when it is instanced and found */
#define CUTRIGID_INSTANCED 0x2 /* NuGCutRigidForceInstanced */
#define CUTRIGID_FOUND 0x4     /* the fix-up found its special in the scene */

typedef struct cut_load_rigid_system_s {
    CUT_LOAD_RIGID *rigids;
    u16 count;
    u16 unused;
} CUT_LOAD_RIGID_SYSTEM;

struct cut_load_character_s {               // size 0x64
    NUMTX matrix;                           // 0x00
    char *name;                             // 0x40
    struct NUANIMDATA2_SKELETAL *animation; // 0x44
    struct ANI3_HEADER *face_animation;     // 0x48
    struct NUANIMDATA2 *extra_animation;    // 0x4c
    void *model;                            // 0x50

    union { // size 0x4
        i32 index;
        CUT_LOAD_LOCATOR *pointer;
    } locator; // 0x54

    f32 animation_rate; // 0x58
    u8 flags;           // 0x5c
    u8 animation_index; // 0x5d
    u8 locator_count;   // 0x5e
    u8 unknown_5f;      // 0x5f
    u8 locator_index;   // 0x60
    u8 blend_time;      // 0x61
    u8 unknown_62;      // 0x62
    i8 start_frame;     // 0x63
};

/* A character's per-instance animation state; the draw blends from animation_a
 * to animation_b. */
struct cut_load_character_instance_s { // size 0x18
    void *model;                       // 0x00
    f32 blend_progress;                // 0x04
    u8 unknown_08[4];                  // 0x08
    f32 frame_a;                       // 0x0c
    f32 frame_b;                       // 0x10
    u8 flags;                          // 0x14
    u8 current_animation;              // 0x15
    u8 animation_a;                    // 0x16
    u8 animation_b;                    // 0x17
};

typedef struct cut_load_character_system_s {
    CUT_LOAD_CHARACTER *characters;
    u16 count;
} CUT_LOAD_CHARACTER_SYSTEM;

typedef struct cut_load_camera_s { // size 0x50
    NUMTX matrix;                  // 0x00
    u8 flags;                      // 0x40
    u8 unknown_41;                 // 0x41
    u8 animation_node;             // 0x42
    u8 focus_flags;                // 0x43
    f32 focal_length;              // 0x44
    f32 f_stop;                    // 0x48
    u8 unknown_4c[4];              // 0x4c
} CUT_LOAD_CAMERA;

typedef struct cut_load_camera_system_s { // size 0x24
    i32 count;                            // 0x00
    CUT_LOAD_CAMERA *cameras;             // 0x04
    void *animation;                      // 0x08
    STATE_ANIM *state_animation;          // 0x0c
    i8 starting_camera;                   // 0x10
    i8 target_camera_map[11];             // 0x11
    void *focus_animation;                // 0x1c
    STATE_ANIM *focus_state_animation;    // 0x20
} CUT_LOAD_CAMERA_SYSTEM;

typedef struct cut_load_trigger_event_s { // size 0xc
    i16 index;                            // 0x0
    u16 unknown_02;                       // 0x2
    char *name;                           // 0x4
    STATE_ANIM *state_animation;          // 0x8
} CUT_LOAD_TRIGGER_EVENT;

typedef struct cut_load_trigger_system_s {
    i32 count;
    CUT_LOAD_TRIGGER_EVENT *events;
} CUT_LOAD_TRIGGER_SYSTEM;

/* cut_scene_load_s.flags, from the cut scene loader and the stream code; 0x2
 * (kept over a reload) is not named yet. */
#define CUTSCENE_STREAMED 0x1       /* the animation streams through two stream buffers */
#define CUTSCENE_HAS_SFX 0x4        /* a locator type requested a sound */
#define CUTSCENE_STREAM_PENDING 0x8 /* a stream part not yet swapped in: its pointers are fixed up then */

struct cut_scene_load_s {                                        // size 0x5c
    i32 version;                                                 // 0x00
    i32 string_delta;                                            // 0x04
    f32 duration;                                                // 0x08
    char *strings;                                               // 0x0c
    CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
    CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
    CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
    CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
    CUT_LOAD_BOUNDS *bounds;                                     // 0x20
    CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
    i32 relocation_delta;                                        // 0x28
    char *filename;                                              // 0x2c
    void *stream_buffer_0;                                       // 0x30
    void *stream_buffer_1;                                       // 0x34
    u32 flags;                                                   // 0x38
    i32 stream_buffer_size;                                      // 0x3c
    u8 last_stream;                                              // 0x40
    u8 unknown_41;                                               // 0x41
    u16 total_stream_frames;                                     // 0x42
    struct nugscn_s *scene;                                      // 0x44
    void *extra_scene;                                           // 0x48
    u32 stream_buffer_offset;                                    // 0x4c
    struct cut_load_character_animation_s *character_animations; // 0x50
    u16 *focus_indices;                                          // 0x54
    i32 loaded_size;                                             // 0x58
};

typedef struct cut_load_camera_target_s { // size 0x10
    NUVEC *target;                        // 0x0
    f32 start_frame;                      // 0x4
    f32 duration;                         // 0x8
    i8 target_index;                      // 0xc
    u8 unknown_0d[3];                     // 0xd
} CUT_LOAD_CAMERA_TARGET;

typedef struct cut_load_camera_state_s { // size 0x4
    u8 flags;                            // 0x0
    u8 event_index;                      // 0x1
    u8 unknown_02[2];                    // 0x2
} CUT_LOAD_CAMERA_STATE;

typedef struct cut_load_camera_instance_s { // size 0x10
    CUT_LOAD_CAMERA_TARGET *targets;        // 0x0
    CUT_LOAD_CAMERA_STATE *states;          // 0x4
    u8 state_index;                         // 0x8
    i8 camera_index;                        // 0x9
    u8 next_target_index;                   // 0xa
    u8 target_capacity;                     // 0xb
    u8 target_count;                        // 0xc
    u8 focus_state_index;                   // 0xd
    i8 focus_index;                         // 0xe
    u8 unknown_0f;                          // 0xf
} CUT_LOAD_CAMERA_INSTANCE;

typedef struct cut_load_rigid_instance_s { // size 0x10
    nuhspecial_s special;                  // 0x0
    u8 state_index;                        // 0xc
    u8 visible;                            // 0xd
    u8 unknown_0e[2];                      // 0xe
} CUT_LOAD_RIGID_INSTANCE;

typedef struct cut_load_rigid_instance_system_s {
    CUT_LOAD_RIGID_INSTANCE *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEM;

typedef struct cut_load_character_instance_system_s {
    CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;

typedef struct cut_load_focus_target_s { // size 0x18
    u32 unknown_00[5];                   // 0x00
    CUT_LOAD_LOCATOR *self;              // 0x14
} CUT_LOAD_FOCUS_TARGET;

typedef struct cut_load_sound_state_s {
    u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;

typedef struct cut_load_locator_instance_s { // size 0x8
    f32 frame;                               // 0x0

    union { // size 0x4
        i32 index;
        CUT_LOAD_FOCUS_TARGET *focus;
        CUT_LOAD_SOUND_STATE *sound;
    } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;

typedef struct cut_load_locator_instance_system_s {
    CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;

typedef struct cut_load_trigger_entry_s { // size 0x34
    char *name;                           // 0x00
    u8 unknown_04[0x30];                  // 0x04
} CUT_LOAD_TRIGGER_ENTRY;

typedef struct cut_load_trigger_flag_s { // size 0x4
    u16 unknown_00;                      // 0x0
    u8 flags;                            // 0x2
    u8 unknown_03;                       // 0x3
} CUT_LOAD_TRIGGER_FLAG;

typedef struct cut_load_trigger_owner_s { // size 0x10
    u8 unknown_00[8];                     // 0x0
    i32 count;                            // 0x8

    union { // size 0x4
        CUT_LOAD_TRIGGER_ENTRY *entries;
        CUT_LOAD_TRIGGER_FLAG *trigger_states;
    }; // 0xc
} CUT_LOAD_TRIGGER_OWNER;

typedef struct cut_load_trigger_state_s { // size 0x4
    u8 state_index;                       // 0x0
    u8 unknown_01[3];                     // 0x1
} CUT_LOAD_TRIGGER_STATE;

typedef struct cut_load_trigger_instance_s {
    CUT_LOAD_TRIGGER_OWNER *owner;
    CUT_LOAD_TRIGGER_STATE *states;
} CUT_LOAD_TRIGGER_INSTANCE;

/* A locator function by name (CutFindLocatorFunction): reset when its scene
 * restarts, update every frame. */
struct cut_locator_function_entry_s { // size 0x14
    char *name;                       // 0x00
    u32 unknown_04;                   // 0x04
    void (*reset)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                  CUT_LOAD_LOCATOR *); // 0x08
    u32 unknown_0c;                    // 0x0c
    void (*update)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *,
                   i32); // 0x10
};

/* cut_script_node_s.type: the cut scene script command each node holds
 * (NuScriptLoadCommands keywords). */
#define CUTSCRIPT_START 0              /* STARTCUTSCENEINST */
#define CUTSCRIPT_PLAY 1               /* PLAYCUTSCENEINST forward|backward */
#define CUTSCRIPT_CHAIN 2              /* CHAINCUTSCENEINST */
#define CUTSCRIPT_REPEAT 3             /* REPEATCUTSCENEINST */
#define CUTSCRIPT_RESET 4              /* RESETCUTSCENEINST */
#define CUTSCRIPT_SET_TRIGGER_FLAG 5   /* SETTRIGGERFLAG */
#define CUTSCRIPT_RESET_TRIGGER 6      /* RESETTRIGGER */
#define CUTSCRIPT_SET_VISIBILITY 7     /* SETVISIBILITY */
#define CUTSCRIPT_IF_PARAM 8           /* IFPARAM ... ELSE ... ENDIF */
#define CUTSCRIPT_SET_PARAM 9          /* SETPARAM */
#define CUTSCRIPT_IF_TRIGGER_PULLED 10 /* IFTRIGGERPULLED, IFTRIGGERNOTPULLED (branches swapped) */
#define CUTSCRIPT_ENABLE_TRIGGER 11    /* ENABLETRIGGER */
#define CUTSCRIPT_PAUSE 12             /* PAUSECUTSCENEINST */
#define CUTSCRIPT_UNPAUSE 13           /* UNPAUSECUTSCENEINST */
#define CUTSCRIPT_APP_COMMAND 14       /* APPCOMMAND */

typedef struct CUT_LOOKAT_LOCATOR_INFO { // size 0x60
    u8 unknown_00[0x5b];                 // 0x00
    u8 character_id;                     // 0x5b
    u8 joint;                            // 0x5c
    u8 material;                         // 0x5d
    u8 secondary_material;               // 0x5e
    u8 tertiary_material;                // 0x5f
} CUT_LOOKAT_LOCATOR_INFO;

typedef struct CUT_LOOKAT_STATE {     // size 0x18
    NUHGOBJ_EVAL *hierarchy;          // 0x00
    f32 blend;                        // 0x04
    u16 character;                    // 0x08
    u16 material;                     // 0x0a
    u16 texture;                      // 0x0c
    u16 secondary_material;           // 0x0e
    u16 tertiary_material;            // 0x10
    u16 joint;                        // 0x12
    CUT_LOOKAT_LOCATOR_INFO *locator; // 0x14
} CUT_LOOKAT_STATE;

typedef struct cut_sound_voice_lifecycle_s { // size 0x88
    u8 unknown_00[0x80];                     // 0x00
    f32 first;                               // 0x80
    f32 second;                              // 0x84
} CUT_SOUND_VOICE_LIFECYCLE;

typedef struct cut_sound_owner_lifecycle_s { // size 0x10
    u8 unknown_00[0xc];                      // 0x0
    CUT_SOUND_VOICE_LIFECYCLE **voices;      // 0xc
} CUT_SOUND_OWNER_LIFECYCLE;

typedef struct cut_sound_handle_lifecycle_s { // size 0x14
    CUT_SOUND_OWNER_LIFECYCLE *owner;         // 0x00
    u8 unknown_04[4];                         // 0x04
    i16 active;                               // 0x08
    u16 third_voice;                          // 0x0a
    u8 unknown_0c[2];                         // 0x0c
    u16 first_voice;                          // 0x0e
    u16 second_voice;                         // 0x10
} CUT_SOUND_HANDLE_LIFECYCLE;

typedef struct cut_script_node_s CUT_SCRIPT_NODE;

typedef struct cut_script_s CUT_SCRIPT;

typedef struct cut_trigger_shape_s { // size 0x8
    i32 type;                        // 0x0
    void *data;                      // 0x4
} CUT_TRIGGER_SHAPE;

typedef struct cut_trigger_sphere_s {
    NUVEC centre;
    f32 radius;
} CUT_TRIGGER_SPHERE;

typedef struct cut_trigger_box_s { // size 0x58
    NUMTX matrix;                  // 0x00
    NUVEC min;                     // 0x40
    NUVEC max;                     // 0x4c
} CUT_TRIGGER_BOX;

typedef struct cut_trigger_cylinder_s { // size 0x14
    NUVEC base;                         // 0x00
    f32 height;                         // 0x0c
    f32 radius;                         // 0x10
} CUT_TRIGGER_CYLINDER;

typedef struct cut_trigger_entry_s { // size 0x34
    char *name;                      // 0x00
    i32 kind;                        // 0x04
    i16 threshold;                   // 0x08
    u8 initial_state;                // 0x0a
    u8 unknown_0b;                   // 0x0b
    u8 flags;                        // 0x0c
    u8 unknown_0d[3];                // 0x0d
    f32 radius;                      // 0x10
    NUVEC min;                       // 0x14
    NUVEC max;                       // 0x20
    i16 shape_count;                 // 0x2c
    i16 scene_instance;              // 0x2e
    CUT_TRIGGER_SHAPE *shapes;       // 0x30
} CUT_TRIGGER_ENTRY;

typedef struct cut_trigger_file_s {
    i32 version;
    i32 delta;
    i32 count;
    CUT_TRIGGER_ENTRY *entries;
} CUT_TRIGGER_FILE;

typedef struct cut_trigger_state_s { // size 0x4
    i16 count;                       // 0x0
    u8 state;                        // 0x2
    u8 pulled;                       // 0x3
} CUT_TRIGGER_STATE;

typedef struct cut_trigger_set_s CUT_TRIGGER_SET;

typedef struct cut_app_command_s { // size 0x8
    char *name;                    // 0x0
    void (*fn)(char *);            // 0x4
} CUT_APP_COMMAND;

struct cut_script_node_s { // size 0x18
    CUT_SCRIPT_NODE *next; // 0x00
    i32 type;              // 0x04

    union { // size 0x4
        char *name;
        i32 param;
        u8 bytes[4];
    } a; // 0x08

    union { // size 0x4
        char *name;
        i32 value;
        CUT_SCRIPT_NODE *block;
    } b; // 0x0c

    CUT_SCRIPT_NODE *c; // 0x10
    CUT_SCRIPT_NODE *d; // 0x14
};

struct cut_script_s {       // size 0xc
    CUT_SCRIPT *next;       // 0x0
    char *name;             // 0x4
    CUT_SCRIPT_NODE *nodes; // 0x8
};

struct cut_trigger_set_s {     // size 0x3c
    CUT_TRIGGER_SET *next;     // 0x00
    CUT_TRIGGER_SET *prev;     // 0x04
    CUT_TRIGGER_FILE *file;    // 0x08
    CUT_TRIGGER_STATE *states; // 0x0c
    NUGSCN *scene;             // 0x10
    CUT_SCRIPT *scripts;       // 0x14
    i8 params[32];             // 0x18
    u32 flags;                 // 0x38
};

typedef struct instnugcutscene_s {      // size 0xf8
    struct instnugcutscene_s *next;     // 0x00
    struct instnugcutscene_s *previous; // 0x04
    char name[16];                      // 0x08
    NUMTX matrix;                       // 0x18
    CUT_SCENE_LOAD *scene;              // 0x58
    CUT_SCENE_LOAD *saved_scene;        // 0x5c
    NUVEC center;                       // 0x60
    NUVEC bounds_min;                   // 0x6c
    NUVEC bounds_max;                   // 0x78
    f32 radius_squared;                 // 0x84

    union { // size 0x4
        u32 flags_88;

        struct {                          // size 0x4
            u32 flags_88_bits_0_1 : 2;    // 0x88:0
            u32 paused : 1;               // 0x88:2
            u32 flags_88_bits_3_12 : 10;  // 0x88:3
            i32 repeat_count : 5;         // 0x88:13
            u32 flags_88_bit_18 : 1;      // 0x88:18
            u32 synchro : 8;              // 0x88:19
            u32 flags_88_bit_27 : 1;      // 0x88:27
            i32 active_stream_buffer : 1; // 0x88:28
            u32 flags_88_bit_29 : 1;      // 0x88:29
        };
    }; // 0x88

    union { // size 0x4
        u32 flags_8c;

        struct {                        // size 0x4
            i32 skip_frames : 4;        // 0x8c:0
            u32 flags_8c_bits_4_12 : 9; // 0x8c:4
            i32 flags_8c_bit_13 : 1;    // 0x8c:13
            u32 flags_8c_bit_14 : 1;    // 0x8c:14
        };
    }; // 0x8c

    f32 current_frame;                                           // 0x90
    f32 render_frame;                                            // 0x94
    f32 rate;                                                    // 0x98
    CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
    struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
    CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
    struct instnugcutscene_s *chained_instance;                  // 0xb0
    void (*end_callback)(struct instnugcutscene_s *);            // 0xb4
    u32 unknown_b8;                                              // 0xb8

    union { // size 0x8

        struct {                   // size 0x8
            void *stream_buffer_0; // 0xbc
            void *stream_buffer_1; // 0xc0
        };

        void *stream_buffers[2];
    }; // 0xbc

    struct nugscn_s *scene_owner;                     // 0xc4
    CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xc8
    u8 unknown_cc[12];                                // 0xcc
    u16 skip_countdown;                               // 0xd8
    u8 unknown_da[5];                                 // 0xda
    u8 stream_index;                                  // 0xdf
    f32 accumulated_duration;                         // 0xe0
    f32 elapsed;                                      // 0xe4
    f32 alpha;                                        // 0xe8
    volatile VARIPTR pending_stream;                  // 0xec
    u32 allocation_size;                              // 0xf0
    struct instnugcutscene_s *queued_stream_instance; // 0xf4
} INSTNUGCUTSCENE;

/* A cut scene the defragmenter tracks (instNuGCutSceneAddCleanUpItem). */
typedef struct cut_cleanup_entry_s { // size 0x10
    void *handle;                    // 0x0
    CUT_SCENE_LOAD *scene;           // 0x4
    f32 accumulated_duration;        // 0x8
    u8 flags;                        // 0xc
    u8 unknown_0d[3];                // 0xd
} CUT_CLEANUP_ENTRY;

struct Unk006a16b0Row {
    unsigned char pad[4];
    unsigned char flags;
    unsigned char pad2[7];
};

struct Unk006a16b0Item {
    unsigned char pad[0x59];
    unsigned char rowIndex;
    unsigned char pad2[0x64 - 0x5a];
};

struct Unk006a16b0 {
    unsigned char (*items2)[0x64];
    Unk006a16b0Row *rows;
    unsigned char count;
};

struct Unk006ca670Entry {
    float value;
    int mark;
};

struct Unk006a16b0Out {
    Unk006ca670Entry *entries;
};

struct LkLocator {
    char pad0[0x5b];
    u8 character_id;
    u8 joint;
    u8 material;
    u8 secondary_material;
    u8 tertiary_material;
};

struct LkAnim {
    u8 character_id;
    char pad[0xf];
};

struct LkCharSys {
    char pad0[4];
    u16 count;
};

struct LkScene {
    char pad0[0x18];
    LkCharSys *character_system;
    char pad1c[0x50 - 0x1c];
    LkAnim *character_animations;
};

struct LkHier {
    char pad0[0xc];
    i32 *materials;
    char pad1[0x178 - 0x10];
    i32 joint_override_map_count;
    u8 *joint_override_map;
};

struct LkState {
    void *hierarchy;
    char pad4[4];
    u16 character;
    u16 material;
    u16 texture;
    u16 secondary_material;
    u16 tertiary_material;
    u16 joint;
    LkLocator *locator_slot_dummy;
};

struct LkInstance {
    char pad0[0x58];
    LkScene *scene;
};

extern LkHier *(*NuCutSceneGetHGObj)(LkInstance *, i32);

int FindUnk006a13c0Item(FindMtlInHGObj *o, int type);

int FindUnk006ca3c0Entry(FindTexAnimFromMtl *o, int id);
struct CutLocAnim;

struct CutLocEntry {
    char pad0[0x50];
    CutLocAnim *animation;
    char pad54[0x64 - 0x54];
};

struct CutLocType {
    char *name;
    char pad4[8];
};

struct CutLocSys {
    CutLocEntry *locators;
    CutLocType *types;
    u8 count;
    u8 type_count;
};

struct CutLocScene {
    char pad0[0xc];
    char *strings;
    char pad10[0xc];
    CutLocSys *locator_system;
};

extern CutLocAnim *FUN_007023a0(CutLocAnim *h, u32 base, i32 mode, u32 extra);

// FUNCTION: LEGOINDY 0x006a0db0
static void CutLocatorFixPtrs(CutLocScene *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutLocSys *system;
    i32 i;
    u32 old = (u32)scene->locator_system;
    if (old != 0) {
        system = (CutLocSys *)(old + string_delta);
        scene->locator_system = system;
        system->locators = system->locators ? (CutLocEntry *)((u32)system->locators + string_delta) : 0;
        if (system->locators != 0 && relocation_delta != 0) {
            for (i = 0; i < system->count; ++i) {
                CutLocEntry *locator = &system->locators[i];
                if (locator->animation != 0) {
                    locator->animation = FUN_007023a0(locator->animation, relocation_delta, mode, 0);
                }
            }
        }
        system->types = system->types ? (CutLocType *)((u32)system->types + string_delta) : 0;
        if (system->types != 0) {
            for (i = 0; i < system->type_count; ++i) {
                CutLocType *type = &system->types[i];
                if (type->name != 0) {
                    if (mode == 0) {
                        type->name = scene->strings + (u32)type->name - 1;
                    } else {
                        type->name = (char *)((u32)type->name + string_delta);
                    }
                }
            }
        }
    }
}

struct CutLocAni3View {
    char pad0[0x34];
    u8 *node_flags;
};

struct CutLocAni3Loc {
    char pad0[0x30];
    nuvec_s translation;
};

struct CutLocAni3Ref {
    char pad0[0x50];
    CutLocAni3View *animation;
};

struct CutAngVec3 {
    i32 x, y, z;
};

f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame, char *curve_mask);

void NuMtxSetRotateXYZUnk(numtx_s *m, CutAngVec3 *a);

// FUNCTION: LEGOINDY 0x006a0e80
f32 *PCCutLocatorAni3(CutLocAni3Ref *locator, numtx_s *matrix, f32 frame) {
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, 0);
    nuvec_s translation;
    nuvec_s rotation;
    if (locator->animation->node_flags[0] & 1) {
        CutAngVec3 angle;
        rotation.x = values[3];
        rotation.y = values[4];
        rotation.z = values[5];
        angle.x = (i32)(rotation.x * (f64)10430.378f);
        angle.y = (i32)(rotation.y * (f64)10430.378f);
        angle.z = (i32)(rotation.z * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    translation.x = values[0];
    translation.y = values[1];
    translation.z = values[2];
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, &((CutLocAni3Loc *)locator)->translation);
    return values;
}

struct CutLoadLocatorView {
    char pad0[0x50];

    struct {
        char pad0[0xc];
        u16 curve_count;
    } *animation;
};

// FUNCTION: LEGOINDY 0x006a0f80
f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix, NUANIM_TIME2 *time) {
    DWA_CURVE_CELL *curves;
    i8 *types;
    NUVEC translation;
    NUVEC rotation;
    if (locator->animation != NULL) {
        if ((locator->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
            return PCCutLocatorAni3((CutLocAni3Ref *)locator, matrix, frame);
        }
        curves = locator->animation->prefix.curves;
        types = locator->animation->prefix.curve_types;
        if (locator->animation->node_flags[0] & 1) {
            CutAngVec3 angle;
            rotation.x = types[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], time, (types)[3]);
            rotation.y = types[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], time, (types)[4]);
            rotation.z = types[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], time, (types)[5]);
            angle.x = (i32)(rotation.x * (f64)10430.378f);
            angle.y = (i32)(rotation.y * (f64)10430.378f);
            angle.z = (i32)(rotation.z * (f64)10430.378f);
            NuMtxSetRotateXYZUnk(matrix, &angle);
        } else {
            NuMtxSetIdentity(matrix);
        }
        translation.x = types[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], time, (types)[0]);
        translation.y = types[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], time, (types)[1]);
        translation.z = types[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], time, (types)[2]);
        NuMtxTranslate(matrix, &translation);
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        NuMtxTranslate(matrix, (NUVEC *)&locator->matrix.m30);
    } else {
        *matrix = locator->matrix;
    }
    return NULL;
}

f32 *NuAnimCurveExtractAllNodeCurves_3(void *anim, i32 node, f32 frame, char *curve_mask);
// GLOBAL: LEGOINDY 0x00970678
extern char CutLocatorSfxFilter[];
// GLOBAL: LEGOINDY 0x0097067c
extern char CutLocatorFilter[];
// GLOBAL: LEGOINDY 0x00970680
extern char CutLocatorScaleFilter[];

// FUNCTION: LEGOINDY 0x006a1160
i32 NuGCutLocatorIsVisble_3(CutLoadLocatorView *locator, f32 frame, f32 *scale, f32 *rate) {
    char *filter;
    f32 *values;
    i32 result;
    if (locator->animation->curve_count == 4) {
        filter = CutLocatorSfxFilter;
    } else if (locator->animation->curve_count == 8) {
        filter = CutLocatorFilter;
    } else {
        filter = CutLocatorScaleFilter;
    }
    values = NuAnimCurveExtractAllNodeCurves_3(locator->animation, 0, frame, filter);
    if (locator->animation->curve_count == 4) {
        // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
        return values[3] < 0.0f ? (i32)((f64)values[3] - 0.5) : (i32)((f64)values[3] + 0.5);
    }
    result = (i32)(values[7] < 0.0f ? (f64)values[7] - 0.5 : (f64)values[7] + 0.5);
    if (result != 0 && scale != 0) {
        *scale = values[6];
    }
    if (rate != 0) {
        if (locator->animation->curve_count <= 8) {
            *rate = 1.0f;
        } else {
            *rate = values[8];
        }
    }
    return result;
}

struct CutLocView2 {
    char pad0[0x4c];
    f32 f4c;
    char pad1[0x50 - 0x50 + 0];
};

struct CutLocAnimHdr {
    u32 magic;
    char pad0[2];
    u16 type;
    char pad1[4];
    f32 *values;
    char *flags;
};

struct CutLocView3 {
    char pad0[0x4c];
    f32 f4c;
    CutLocAnimHdr *anim;
    char pad1[4];
    u8 flags;
};

f32 NuAnimCurve2CalcValEx(f32 *v, i32 t, i32 mode);

// FUNCTION: LEGOINDY 0x006a1220
i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame, NUANIM_TIME2 *time, f32 *scale, f32 *rate) {
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 visible;
    f32 evaluated;
    if (locator->animation != NULL) {
        if ((((NUANIMDATA2 *)locator->animation)->header.magic & 0xffffff00) == 0x414e4900) {
            return NuGCutLocatorIsVisble_3((CutLoadLocatorView *)locator, frame, scale, rate);
        }
        if (rate != NULL) {
            *rate = 1.0f;
        }
        curves = ((NUANIMDATA2 *)locator->animation)->curves;
        types = ((NUANIMDATA2 *)locator->animation)->curve_types;
        if (((NUANIMDATA2 *)locator->animation)->curve_count == 4) {
            if (types[3] == 0) {
                evaluated = curves[3].constant;
            } else {
                evaluated = NuAnimCurve2CalcValEx(&curves[3], time, types[3]);
            }
            visible = (i32)evaluated;
        } else {
            if (types[7] == 0) {
                evaluated = curves[7].constant;
            } else {
                evaluated = NuAnimCurve2CalcValEx(&curves[7], time, types[7]);
            }
            visible = (i32)evaluated;
            if (visible != 0 && scale != NULL) {
                if (types[6] == 0) {
                    evaluated = curves[6].constant;
                } else {
                    evaluated = NuAnimCurve2CalcValEx(&curves[6], time, types[6]);
                }
                *scale = evaluated;
            }
        }
    } else {
        visible = locator->flags & CUTLOC_VISIBLE;
        if (visible != 0 && scale != NULL) {
            *scale = locator->scale;
        }
    }
    return visible;
}

// GLOBAL: LEGOINDY 0x00ad8514
CUT_LOCATOR_FUNCTION_ENTRY *CutSceneLocatorFunctions;

// FUNCTION: LEGOINDY 0x006a1370
static i32 CutFindLocatorFunction(char *name) {
    i32 i = 0;
    if (CutSceneLocatorFunctions != NULL) {
        for (; CutSceneLocatorFunctions[i].name != NULL; ++i) {
            if (NuStrICmp(name, CutSceneLocatorFunctions[i].name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006a1430
void instGetLookAtLocatorInfo(LkInstance *instance, LkState *state) {
    LkLocator *locator = *(LkLocator **)((char *)state + 0x14);
    LkScene *scene;
    LkAnim *animations;
    LkHier *hierarchy;
    i32 i;
    i32 character_id;
    i32 joint;
    if (locator == 0 || NuCutSceneGetHGObj == 0) {
        return;
    }
    character_id = locator->character_id;
    *(LkLocator **)((char *)state + 0x14) = 0;
    scene = instance->scene;
    animations = scene->character_animations;
    for (i = 0; i < scene->character_system->count; ++i) {
        if ((u8)animations[i].character_id == character_id) {
            state->character = (u16)(i + 1);
            break;
        }
    }
    if (state->character == 0) {
        return;
    }
    hierarchy = NuCutSceneGetHGObj(instance, state->character - 1);
    state->hierarchy = hierarchy;
    if (hierarchy == 0) {
        return;
    }
    joint = locator->joint;
    if (joint >= 0 && joint < hierarchy->joint_override_map_count) {
        state->joint = (u16)(hierarchy->joint_override_map[joint] + 1);
    }
    state->material = (u16)FindUnk006a13c0Item((FindMtlInHGObj *)hierarchy, locator->material);
    if (state->material != 0) {
        state->texture = (u16)FindUnk006ca3c0Entry((FindTexAnimFromMtl *)hierarchy, hierarchy->materials[state->material - 1]);
    }
    state->secondary_material = (u16)FindUnk006a13c0Item((FindMtlInHGObj *)hierarchy, locator->secondary_material);
    state->tertiary_material = (u16)FindUnk006a13c0Item((FindMtlInHGObj *)hierarchy, locator->tertiary_material);
}

struct Unk006cc7f0Alloc {
    void *Alloc(i32 size, i32 flags, const char *file, i32 line);
};

// GLOBAL: LEGOINDY 0x00ad84d4
extern Unk006cc7f0Alloc *g_Unk00ad84d4;

// FUNCTION: LEGOINDY 0x006a1530
static CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *FUN_006a1530(CUT_LOAD_LOCATOR_SYSTEM *system, VARIPTR *buffer) {
    CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0) {
        if (buffer != NULL) {
            buffer->addr = (buffer->addr + 15) & ~15;
            instance = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)buffer->void_ptr;
            buffer->addr += 4;
            instance->locators = NULL;
            buffer->addr = (buffer->addr + 15) & ~15;
            instance->locators = (CUT_LOAD_LOCATOR_INSTANCE *)buffer->void_ptr;
            buffer->addr += system->count * 8;
            memset(instance->locators, 0, system->count * 8);
        } else {
            instance = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)g_Unk00ad84d4->Alloc(4, 1, CUT_SOURCE_FILE, 0xf0c);
            instance->locators = (CUT_LOAD_LOCATOR_INSTANCE *)g_Unk00ad84d4->Alloc(system->count * 8, 1, CUT_SOURCE_FILE, 0xf0d);
        }
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_LOCATOR *locator = &system->locators[i];
            CUT_LOAD_LOCATOR_INSTANCE *target = &instance->locators[i];
            CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
            if (type->flags & CUTLOCATOR_DEBRIS) {
                if (locator->flags & CUTLOC_PERSISTENT) {
                    target->effect.index = -1;
                }
            } else if (type->flags & CUTLOCATOR_FUNCTION) {
            } else if (type->flags & CUTLOCATOR_VFX) {
                target->effect.index = -1;
            } else if (type->flags & CUTLOCATOR_LOOK_AT) {
                buffer->addr = (buffer->addr + 3) & ~3;
                target->effect.focus = (CUT_LOAD_FOCUS_TARGET *)buffer->void_ptr;
                buffer->addr += 24;
                memset(target->effect.focus, 0, sizeof(*target->effect.focus));
                if (locator->tracks_self != 0) {
                    target->effect.focus->self = locator;
                }
            } else if (type->flags & CUTLOCATOR_SFX) {
                buffer->addr = (buffer->addr + 15) & ~15;
                target->effect.sound = (CUT_LOAD_SOUND_STATE *)buffer->void_ptr;
                buffer->addr += 16;
                memset(target->effect.sound, 0, sizeof(*target->effect.sound));
            }
        }
    }
    return instance;
}

// FUNCTION: LEGOINDY 0x006a16b0
static void CutSceneLocatorSysStart(Unk006a16b0 *sys, Unk006a16b0Out *out) {
    Unk006a16b0Out *out_local = out;

    int temp3;
    unsigned char temp5;
    Unk006a16b0 *sys_local = sys;
    unsigned int i;
    i = 0;
    while (i < sys_local->count) {
        Unk006ca670Entry *e;
        Unk006ca670Entry *temp;

        temp = out_local->entries;
        e = &temp[i];
        e->value = 0.0f;
        temp5 = sys_local->items2[i][0x59];
        temp3 = sys_local->rows[temp5].flags & 0x10;
        if (temp3) {
            e->mark = -1;
        }
        i++;
    }
}

// FUNCTION: LEGOINDY 0x006a1700
void CutSceneLocatorSysReset(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_LOCATOR_SYSTEM *system = instance->scene->locator_system;
    CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *states = (CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *)instance->locator_instance;
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &states->locators[i];
        CUT_LOAD_LOCATOR *locator = &system->locators[i];
        CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_FUNCTION) != 0 && type->function_index != 0xffff &&
            CutSceneLocatorFunctions[type->function_index].reset != 0) {
            CutSceneLocatorFunctions[type->function_index].reset(instance, system, state, locator);
        }
        if ((type->flags & CUTLOCATOR_VFX) != 0 && type->function_index != 0xffff) {
            state->effect.index = -1;
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad8498
extern i32 CutSceneLookupAllDebrisPages;
extern i32 (*LookupLocatorVfxFn)(char *);
extern u16 (*NuCutSceneRequestSFX)(char *);

i32 LookupDebrisEffectPage(char *name, i32 page);

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

char *NuStrRChr(char *s, char c);

void Unk_0069fd80(char *name);

// FUNCTION: LEGOINDY 0x006a17b0
void CutSceneLocatorFixUp(CUT_SCENE_LOAD *scene, i32 page) {
    CUT_LOAD_LOCATOR_SYSTEM *system = scene->locator_system;
    u32 i;
    for (i = 0; i < system->type_count; ++i) {
        CUT_LOAD_LOCATOR_TYPE *type = &system->types[i];
        if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
            if (CutSceneLookupAllDebrisPages != 0) {
                type->function_index = (u16)LookupDebrisEffectPage(type->name, page);
            } else {
                type->function_index = (u16)LookupDebrisEffectPageOnly(type->name, page);
            }
        } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
            type->function_index = (u16)CutFindLocatorFunction(type->name);
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if (LookupLocatorVfxFn != NULL) {
                char *underscore = NuStrRChr(type->name, '_');
                if (underscore != NULL && underscore[1] >= '0' && underscore[1] <= '9') {
                    *underscore = 0;
                }
                type->function_index = (u16)LookupLocatorVfxFn(type->name);
            } else {
                type->function_index = 65535;
            }
        } else if ((type->flags & CUTLOCATOR_SFX) != 0 && NuCutSceneRequestSFX != NULL) {
            type->function_index = (u16)NuCutSceneRequestSFX(type->name);
            if (type->function_index != 65535) {
                scene->flags |= CUTSCENE_HAS_SFX;
            }
        }
        if (type->function_index == 65535) {
            Unk_0069fd80(type->name);
        }
    }
}

extern void (*ReleaseLocatorVfxFn)(i32);

void DebFreeInstantly(i32 *p);

// FUNCTION: LEGOINDY 0x006a18d0
static void CutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_LOCATOR_INSTANCE *state = &instance->locators[i];
        CUT_LOAD_LOCATOR *locator;
        CUT_LOAD_LOCATOR_TYPE *type;
        state->frame = 0.0f;
        locator = &system->locators[i];
        type = &system->types[locator->type_index];
        if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
            CUT_SOUND_HANDLE_LIFECYCLE *sound = (CUT_SOUND_HANDLE_LIFECYCLE *)state->effect.sound;
            CUT_SOUND_OWNER_LIFECYCLE *owner;
            if (sound->active != 0 && (owner = sound->owner) != NULL) {
                CUT_SOUND_VOICE_LIFECYCLE *voice;
                if (sound->first_voice != 0) {
                    voice = owner->voices[sound->first_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->second_voice != 0) {
                    voice = owner->voices[sound->second_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
                if (sound->third_voice != 0) {
                    voice = owner->voices[sound->third_voice - 1];
                    voice->first = 0.0f;
                    voice->second = 0.0f;
                }
            }
        } else if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
            if ((locator->flags & CUTLOC_PERSISTENT) != 0 && state->effect.index > -1) {
                DebFreeInstantly(&state->effect.index);
            }
        } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
            if (ReleaseLocatorVfxFn != NULL) {
                ReleaseLocatorVfxFn(state->effect.index);
            }
            state->effect.index = -1;
            state->frame = 0.0f;
        }
    }
}

// Keeps the static above alive; its callers sit in other files.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_KeepCutSceneEndLocatorsPC(CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *instance, CUT_LOAD_LOCATOR_SYSTEM *system) {
    CutSceneEndLocatorsPC(instance, system);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a19e0
void CalculateLocatorDirection(i32 direction, NUMTX *matrix, NUVEC *out) {
    switch (direction) {
        case 0:
        case 1:
            out->z = 0.0f;
            out->x = 0.0f;
            out->y = 1.0f;
            return;
        case 2:
            out->z = 0.0f;
            out->x = 0.0f;
            out->y = -1.0f;
            return;
        case 3:
            out->x = -1.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case 4:
            out->x = 1.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case 5:
            out->x = 0.0f;
            out->y = -1.0f;
            out->z = 0.0f;
            break;
        case 6:
            out->x = 0.0f;
            out->y = 1.0f;
            out->z = 0.0f;
            break;
        case 7:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 1.0f;
            break;
        case 8:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = -1.0f;
            break;
        default:
            return;
    }
    NuVecMtxRotate(out, out, matrix);
}

struct HgJointView {
    numtx_s bind_matrix;
    char pad40[0x10];
    u8 parent_index;
    char pad[0x60 - 0x51];
};

struct HgObjView {
    char pad0[0x16c];
    HgJointView *joints;
};

void NuMtxTransposeR(numtx_s *m, numtx_s *m0);

// FUNCTION: LEGOINDY 0x006a1b30
void CutGetJointOverrideMatrix(HgObjView *hierarchy, i32 index, NUMTX *matrix) {
    HgJointView *joint = &hierarchy->joints[index];
    *matrix = numtx_identity;
    for (;;) {
        if (joint->bind_matrix.m00 != 1.0f || joint->bind_matrix.m11 != 1.0f || joint->bind_matrix.m22 != 1.0f) {
            NuMtxMulVU0(matrix, &joint->bind_matrix, matrix);
        }
        if (joint->parent_index == 0xff) {
            break;
        }
        joint = &hierarchy->joints[joint->parent_index];
    }
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTransposeR(matrix, matrix);
}

void Unk_0069fd60(char *name);

typedef struct CutDebrisType { // only the fields used here
    u8 unknown_00[0x16];       // 0x00
    i16 frequency;             // 0x16
} CutDebrisType;

// GLOBAL: LEGOINDY 0x00a23728
extern CutDebrisType **debtab;
// GLOBAL: LEGOINDY 0x00931fe0
extern f32 debris_time_increment;
// GLOBAL: LEGOINDY 0x00ad8520
f32 CutSceneDebrisAxisSize = 0;
// GLOBAL: LEGOINDY 0x00ad8524
i32 CutSceneDebrisProcessMode = 0;

void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position, NUVEC *orientation, NUVEC *momentum, i32 count, f32 scale);

void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);

void AddDebrisEffect(i32 *key, i32 effect, f32 x, f32 y, f32 z);

void FUN_00573f80(i32 handle, f32 value);

void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);

void DebrisOrientationMtx(i32 handle, NUMTX *source);

void DebrisPosOrientationMtx(i32 handle, NUMTX *source);

void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material);

void DebFreeInstantly(i32 *handle);

i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale);

// FUNCTION: LEGOINDY 0x006a1bf0
static void CutSceneLocatorDebrisUpdate(CUT_LOAD_LOCATOR *locator, CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance,
                                        f32 frame, NUMTX *parent) {
    CUT_LOAD_LOCATOR_TYPE *types = system->types;
    u16 effect = types[locator->type_index].function_index;
    NUANIM_TIME2 time;
    f32 scale;
    f32 rate;
    NUMTX matrix;
    NUVEC *position;
    if (effect == 0xffff) {
        return;
    }
    if (debtab[effect] == NULL) {
        Unk_0069fd60(types[locator->type_index].name);
    }
    if (locator->animation != NULL) {
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
    }
    if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, &rate) != 0) {
        if (scale < 0.0f && (locator->flags & CUTLOC_FINITE_SHOT) == 0) {
            scale = (f32)debtab[effect]->frequency * (0.0f - scale);
        }
        if ((f64)scale > 0.10000000149011612) {
            if ((locator->flags & CUTLOC_FINITE_SHOT) != 0 && instance->effect.index != 0) {
                return;
            }
            NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
            if ((locator->flags & CUTLOC_PIVOT) != 0) {
                NuMtxPreTranslate(&matrix, &locator->pivot);
            }
            if (parent != NULL) {
                NuMtxMul(&matrix, &matrix, parent);
            }
            position = (NUVEC *)&matrix.m30;
            if ((locator->flags & CUTLOC_FINITE_SHOT) != 0) {
                i32 finite = -1;
                AddScaledFiniteShotDebrisEffect(&finite, effect, position, 0, 0, 1, rate);
                DebrisEmitterOrientationMtx(finite, &matrix);
                instance->effect.index = 1;
            } else if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
                if (instance->effect.index == -1) {
                    AddDebrisEffect(&instance->effect.index, effect, position->x, position->y, position->z);
                    FUN_00573f80(instance->effect.index, 0.0f);
                }
                if (instance->effect.index > -1) {
                    if (CutSceneDebrisProcessMode == 1) {
                        DebrisEmitterPos(instance->effect.index, position->x, position->y, position->z);
                    } else if (CutSceneDebrisProcessMode == 2) {
                        DebrisOrientationMtx(instance->effect.index, &matrix);
                    } else {
                        DebrisPosOrientationMtx(instance->effect.index, &matrix);
                    }
                }
                if (CutSceneDebrisAxisSize > 0.0f) {
                    NuRndrAxisArrowsMtx(&matrix, CutSceneDebrisAxisSize, 0);
                }
            } else {
                AddScaledVariableShotDebrisEffect2(effect, position, (i32)scale, debris_time_increment, &matrix, 0, rate);
            }
            return;
        }
    }
    if ((locator->flags & CUTLOC_PERSISTENT) != 0) {
        if (instance->effect.index > -1) {
            DebFreeInstantly(&instance->effect.index);
        }
    } else {
        instance->effect.index = 0;
    }
    instance->frame = 0.0f;
}

void *FUN_007023a0(void *data, i32 delta, i32 external_delta, i32 flags);

STATE_ANIM *StateAnimFixPtrs(STATE_ANIM *state, i32 delta);
extern void (*UpdateLocatorVfxFn)(i32, NUMTX *);
extern i32 (*TriggerLocatorVfxFn)(i32, NUMTX *);
extern void (*ReleaseLocatorVfxFn)(i32);

// FUNCTION: LEGOINDY 0x006a1eb0
static void CutSceneLocatorVfxUpdate(CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR *locator, CUT_LOAD_LOCATOR_INSTANCE *instance,
                                     f32 frame, NUMTX *parent) {
    i32 effect = system->types[locator->type_index].function_index;
    NUANIM_TIME2 time;
    f32 scale = 0.0f;
    NUMTX matrix;
    __declspec(align(16)) NUMTX aligned_matrix;
    if (effect < 0 || TriggerLocatorVfxFn == NULL || ReleaseLocatorVfxFn == NULL) {
        return;
    }
    if (locator->animation != NULL) {
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
    }
    if (NuGCutLocatorIsVisble(locator, frame, &time, &scale, NULL) != 0 && (f64)scale > 0.10000000149011612) {
        NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
        if ((locator->flags & CUTLOC_PIVOT) != 0) {
            NuMtxPreTranslate(&matrix, &locator->pivot);
        }
        if (parent != NULL) {
            NuMtxMul(&matrix, &matrix, parent);
        }
        NuMtxCopyInline((f32 *)&aligned_matrix, (f32 *)&matrix);
        if (instance->effect.index >= 0 && UpdateLocatorVfxFn != NULL) {
            UpdateLocatorVfxFn(instance->effect.index, &aligned_matrix);
        } else {
            instance->effect.index = TriggerLocatorVfxFn(effect, &aligned_matrix);
        }
    } else {
        if (instance->effect.index >= 0) {
            ReleaseLocatorVfxFn(instance->effect.index);
        }
        instance->effect.index = -1;
    }
}

// FUNCTION: LEGOINDY 0x006a2010
static void CutRigidFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_RIGID_SYSTEM *system;
    i32 i;
    if (scene->rigid_system != NULL) {
        system = (CUT_LOAD_RIGID_SYSTEM *)((u32)scene->rigid_system + string_delta);
        scene->rigid_system = system;
        system->rigids = system->rigids ? (CUT_LOAD_RIGID *)((u32)system->rigids + string_delta) : NULL;
        if (system->rigids != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_RIGID *rigid = &system->rigids[i];
                if (rigid->name != NULL) {
                    rigid->name = mode == 0 ? scene->strings + (u32)rigid->name - 1 : (char *)((u32)rigid->name + string_delta);
                }
                if (relocation_delta != 0) {
                    if (rigid->animation != NULL) {
                        rigid->animation = (NUANIMDATA2_SKELETAL *)FUN_007023a0(rigid->animation, relocation_delta, mode, 0);
                    }
                    rigid->state_animation = StateAnimFixPtrs(rigid->state_animation, relocation_delta);
                }
            }
        }
    }
}

struct RfHandle {
    void *scene;
    void *special;
    void *display_special;
};

struct RfRigid {
    char pad0[0x40];
    char *name;
    void *scene;
    void *special;
    char pad4c[8];
    i32 locator;
    u8 flags;
    u8 uses_locator;
    u8 locator_index;
    char pad5b;
};

struct RfSys {
    RfRigid *rigids;
    u16 count;
};

struct RfLocSys {
    char *locators;
};

struct RfScene {
    char pad0[0x14];
    RfSys *rigid_system;
    char pad18[4];
    RfLocSys *locator_system;
};

extern "C" int NuSpecialFind(void *scene, void *out, char *name, i32 flags);

void Unk_0069fd80(void);

// FUNCTION: LEGOINDY 0x006a20d0
static void CutSceneRigidFixUp(RfScene *scene, void *gscene) {
    RfSys *system = scene->rigid_system;
    RfLocSys *locators = scene->locator_system;
    RfHandle handle;
    i32 i;
    if (gscene != 0) {
        for (i = 0; i < system->count; ++i) {
            RfRigid *rigid = &system->rigids[i];
            if (NuSpecialFind(gscene, &handle, rigid->name, 1) != 0) {
                rigid->flags |= 4;
                rigid->scene = handle.scene;
                if (handle.display_special != 0) {
                    rigid->special = handle.display_special;
                } else {
                    rigid->special = handle.special;
                }
            } else {
                Unk_0069fd80(rigid->name);
            }
            if (rigid->uses_locator != 0 && rigid->locator < 255) {
                rigid->locator_index = (u8)rigid->locator;
                rigid->locator = (i32)(locators->locators + rigid->locator * 0x64);
            } else {
                rigid->locator_index = 255;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a2190
static void CutSceneRigidFixUpExtra(void *gscene, CUT_SCENE_LOAD *scene) {
    CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
    nuhspecial_s handle;
    i32 i;
    if (gscene != 0) {
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_RIGID *rigid = &system->rigids[i];
            if ((rigid->flags & CUTRIGID_FOUND) == 0) {
                if (NuSpecialFind(gscene, &handle, rigid->name, 1) != 0) {
                    rigid->flags |= CUTRIGID_FOUND;
                    rigid->scene = handle.scene;
                    if (handle.display_special != NULL) {
                        rigid->special = handle.display_special;
                    } else {
                        rigid->special = handle.special;
                    }
                } else {
                    Unk_0069fd80(rigid->name);
                }
            }
        }
    }
}

struct CutSysView {
    char *items;
    unsigned short count;
};

struct CutObjView {
    char pad0[0x14];
    CutSysView *sys;
};

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_006a0070(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_0069fd80(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006a0070(void *p) {
    FUN_006a0070(p);
    FUN_0069fd80(p);
}

// FUNCTION: LEGOINDY 0x006a2220
static int FUN_006a2220(CutObjView *obj, int dir) {
    CutSysView *sys = obj->sys;
    int n = 0;
    for (int i = 0; i < sys->count; i++) {
        char *e = sys->items + i * 0x5c;
        if ((e[0x58] & 4) == 0) {
            int v = *(int *)(e + 0x40);
            if (dir >= 0) {
                FUN_006a0070(v);
            } else {
                FUN_0069fd80(v);
            }
            n++;
        }
    }
    return n;
}

// FUNCTION: LEGOINDY 0x006a2270
void NuGCutRigidForceInstanced(CUT_SCENE_LOAD *scene) {
    CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
    if (system != NULL) {
        for (i32 i = 0; i < system->count; i++) {
            CUT_LOAD_RIGID *rigid = &system->rigids[i];
            rigid->flags |= CUTRIGID_INSTANCED;
        }
    }
}

typedef struct cut_load_character_animation_s { // size 0x10
    u32 character_id;                           // 0x0
    void *animation;                            // 0x4
    u8 unknown_08[8];                           // 0x8
} CUT_LOAD_CHARACTER_ANIMATION;

struct CutRigAni3Ref {
    char pad0[0x30];
    nuvec_s translation;
    char pad1[0x10];
    CutLocAni3View *animation;
};

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_0069fd60(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_0069fd60(void *p) {
    FUN_0069fd60(p);
}

// FUNCTION: LEGOINDY 0x006a22a0
static CUT_LOAD_RIGID_INSTANCE_SYSTEM *FUN_006a22a0(CUT_SCENE_LOAD *scene, VARIPTR *buffer, nugscn_s *gscene, i32 forced) {
    CUT_LOAD_RIGID_SYSTEM *system = scene->rigid_system;
    CUT_LOAD_RIGID_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0) {
        if (buffer != NULL) {
            buffer->addr = (buffer->addr + 15) & ~15;
            instance = (CUT_LOAD_RIGID_INSTANCE_SYSTEM *)buffer->void_ptr;
            buffer->addr += 4;
            instance->rigids = NULL;
            buffer->addr = (buffer->addr + 15) & ~15;
            instance->rigids = (CUT_LOAD_RIGID_INSTANCE *)buffer->void_ptr;
            buffer->addr += system->count * 16;
            memset(instance->rigids, 0, system->count * 16);
        } else {
            instance = (CUT_LOAD_RIGID_INSTANCE_SYSTEM *)g_Unk00ad84d4->Alloc(4, 1, CUT_SOURCE_FILE, 0x12e3);
            instance->rigids = (CUT_LOAD_RIGID_INSTANCE *)g_Unk00ad84d4->Alloc(system->count * 16, 1, CUT_SOURCE_FILE, 0x12e4);
        }
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_RIGID *rigid = &system->rigids[i];
            CUT_LOAD_RIGID_INSTANCE *target = &instance->rigids[i];
            if (forced) {
                FUN_0069fd60();
            } else if (gscene != NULL && gscene != rigid->scene) {
                if (rigid->special != NULL) {
                    target->special.scene = gscene;
                    if (gscene->display_list != NULL) {
                        target->special.display_special =
                            &gscene->display_list->specials[(NUDISPLAYSPECIAL *)rigid->special - rigid->scene->display_list->specials];
                        target->special.special = NULL;
                    } else {
                        target->special.special = &gscene->specials[(nuspecial_s *)rigid->special - rigid->scene->specials];
                        target->special.display_special = NULL;
                    }
                    if (rigid->flags & CUTRIGID_INSTANCED) {
                        target->visible = rigid->flags & CUTRIGID_VISIBLE;
                    }
                } else {
                    FUN_0069fd80(rigid->name);
                }
            } else {
                nugscn_s *owner = rigid->scene;
                target->special.scene = owner;
                if (owner != NULL && owner->display_list != NULL) {
                    target->special.special = NULL;
                    target->special.display_special = (NUDISPLAYSPECIAL *)rigid->special;
                } else {
                    target->special.special = (nuspecial_s *)rigid->special;
                    target->special.display_special = NULL;
                }
            }
        }
    }
    return instance;
}

// FUNCTION: LEGOINDY 0x006a2470
void Unk_006a2470(void) {
}

// FUNCTION: LEGOINDY 0x006a2480
void PCCutRigidAni3(CutRigAni3Ref *rigid, f32 frame, numtx_s *matrix) {
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(rigid->animation, 0, frame, 0);
    u32 flags = rigid->animation->node_flags[0];
    nuvec_s translation;
    nuvec_s scale;
    nuvec_s rotation;
    if (flags & 1) {
        CutAngVec3 angle;
        rotation.x = values[3];
        rotation.y = values[4];
        rotation.z = values[5];
        angle.x = (i32)(rotation.x * (f64)10430.378f);
        angle.y = (i32)(rotation.y * (f64)10430.378f);
        angle.z = (i32)(rotation.z * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    if (flags & 8) {
        scale.x = values[6];
        scale.y = values[7];
        scale.z = values[8];
        NuMtxPreScale(matrix, &scale);
    }
    translation.x = values[0];
    translation.y = values[1];
    translation.z = values[2];
    NuMtxTranslate(matrix, &translation);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    NuMtxTranslate(matrix, &rigid->translation);
}

// FUNCTION: LEGOINDY 0x006a25b0
void NuGCutRigidCalcMtx(CUT_LOAD_RIGID *rigid, f32 frame, NUMTX *matrix) {
    NUANIM_TIME2 time;
    DWA_CURVE_CELL *curves;
    i8 *types;
    u8 flags;
    NUVEC translation;
    NUVEC scale;
    if (rigid->animation != NULL) {
        if ((rigid->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
            PCCutRigidAni3((CutRigAni3Ref *)rigid, frame, matrix);
            return;
        }
        types = rigid->animation->prefix.curve_types;
        curves = rigid->animation->prefix.curves;
        flags = rigid->animation->node_flags[0];
        NuAnimData2CalcTime(&rigid->animation->prefix, frame, &time);
        if (flags & 1) {
            f32 rx = types[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
            f32 ry = types[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
            f32 rz = types[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
            CutAngVec3 angle;
            angle.x = (i32)(rx * (f64)10430.378f);
            angle.y = (i32)(ry * (f64)10430.378f);
            angle.z = (i32)(rz * (f64)10430.378f);
            NuMtxSetRotateXYZUnk(matrix, &angle);
        } else {
            NuMtxSetIdentity(matrix);
        }
        if (flags & 8) {
            scale.x = types[6] == 0 ? curves[6].constant : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
            scale.y = types[7] == 0 ? curves[7].constant : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
            scale.z = types[8] == 0 ? curves[8].constant : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
            NuMtxPreScale(matrix, &scale);
        }
        translation.x = types[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
        translation.y = types[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
        translation.z = types[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
        NuMtxTranslate(matrix, &translation);
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        NuMtxTranslate(matrix, (NUVEC *)&rigid->matrix.m30);
    } else {
        *matrix = rigid->matrix;
    }
}

extern "C" void NuSpecialSetVisibility(void *special, i32 visible);

extern "C" void NuSpecialSetDrawMtx(void *special, void *mtx);

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void CutSceneRigidSysReset(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states, CUT_LOAD_RIGID_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_RIGID *rigid = &system->rigids[i];
        CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
        state->state_index = 0;
        if ((rigid->flags & CUTRIGID_FOUND) != 0) {
            if ((rigid->flags & CUTRIGID_INSTANCED) != 0) {
                state->visible = rigid->flags & CUTRIGID_VISIBLE;
            } else {
                if ((rigid->flags & CUTRIGID_VISIBLE) != 0) {
                    NuSpecialSetVisibility(&state->special, 1);
                } else {
                    NuSpecialSetVisibility(&state->special, 0);
                }
                NuSpecialSetDrawMtx(&state->special, &rigid->matrix);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a2830
i32 instNuGCutSceneHasInstancedRigids(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_RIGID_SYSTEM *system = instance->scene->rigid_system;
    i32 count = system->count;
    i32 i;
    for (i = 0; i < count; ++i) {
        if ((system->rigids[i].flags & CUTRIGID_FOUND) != 0 && (system->rigids[i].flags & CUTRIGID_INSTANCED) != 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a2880
static void FUN_006a2880(INSTNUGCUTSCENE *instance) {
    // The dead aligned local reproduces the original's and-esp,-16 frame.
    __declspec(align(16)) i32 pad;
    pad = 0;
    CutSceneRigidSysReset(instance->rigid_instance, instance->scene->rigid_system);
}

// FUNCTION: LEGOINDY 0x006a2920
static void CutSceneRigidSysStart(CUT_LOAD_RIGID_INSTANCE_SYSTEM *states, CUT_LOAD_RIGID_SYSTEM *system) {
    u32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_RIGID *rigid = &system->rigids[i];
        CUT_LOAD_RIGID_INSTANCE *state = &states->rigids[i];
        state->state_index = 0;
        if ((rigid->flags & CUTRIGID_FOUND) != 0 && (rigid->flags & CUTRIGID_INSTANCED) != 0) {
            state->visible = rigid->flags & CUTRIGID_VISIBLE;
        }
    }
}

// FUNCTION: LEGOINDY 0x006a2970
i32 instNuGCutGetNextRigidInfo(INSTNUGCUTSCENE *instance, f32 frame, i32 index, NUMTX *matrix, nuhspecial_s *special) {
    CUT_LOAD_RIGID_SYSTEM *system = instance->scene->rigid_system;
    CUT_LOAD_RIGID *rigid;
    CUT_LOAD_RIGID_INSTANCE *object;
    if (system == NULL) {
        return 0;
    }
    if (index >= system->count) {
        return 0;
    }
    rigid = &system->rigids[index];
    object = &instance->rigid_instance->rigids[index];
    if ((rigid->flags & (CUTRIGID_INSTANCED | CUTRIGID_FOUND)) != 0) {
        NuGCutRigidCalcMtx(rigid, frame, matrix);
        if ((instance->flags_88 & 0x80) != 0) {
            NuMtxMul(matrix, matrix, &instance->matrix);
        }
        *special = object->special;
    }
    return index + 1;
}

// FUNCTION: LEGOINDY 0x006a2a00
static void CutCharacterFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CUT_LOAD_CHARACTER_SYSTEM *system;
    i32 i;
    if (scene->character_system != NULL) {
        system = (CUT_LOAD_CHARACTER_SYSTEM *)((u32)scene->character_system + string_delta);
        scene->character_system = system;
        system->characters = system->characters ? (CUT_LOAD_CHARACTER *)((u32)system->characters + string_delta) : NULL;
        if (system->characters != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_CHARACTER *character = &system->characters[i];
                if (character->name != NULL) {
                    if (mode == 0) {
                        character->name = scene->strings + (u32)character->name - 1;
                    } else {
                        character->name = (char *)((u32)character->name + string_delta);
                    }
                }
                if (relocation_delta != 0) {
                    if (character->animation != NULL) {
                        character->animation = (NUANIMDATA2_SKELETAL *)FUN_007023a0(character->animation, relocation_delta, mode, 0);
                    }
                    if (character->face_animation != NULL) {
                        character->face_animation = (ANI3_HEADER *)FUN_007023a0(character->face_animation, relocation_delta, mode, 0);
                    }
                    if (character->extra_animation != NULL) {
                        character->extra_animation = (NUANIMDATA2 *)FUN_007023a0(character->extra_animation, relocation_delta, mode, 0);
                    }
                }
            }
        }
        if ((scene->version & 0xff) >= 4) {
            scene->character_animations =
                scene->character_animations ? (CUT_LOAD_CHARACTER_ANIMATION *)((u32)scene->character_animations + string_delta) : NULL;
            if (system->characters != NULL && scene->character_animations != NULL) {
                for (i = 0; i < system->count; ++i) {
                    if (scene->character_animations[i].animation != NULL) {
                        scene->character_animations[i].animation =
                            FUN_007023a0(scene->character_animations[i].animation, relocation_delta, mode, 0);
                    }
                }
            }
        }
    }
}

struct CutCamView {
    char pad0[9];
    signed char camera_index;
};

struct CutCharSys {
    char *characters;
    unsigned short count;
};

struct CutScnView {
    char pad0[0x18];
    CutCharSys *character_system;
};

struct CutCharInstSys {
    char *characters;
};

struct InstCutView {
    char pad0[0x58];
    CutScnView *scene;
    char pad1[0x88 - 0x5c];
    u32 flags_88;
    char pad2[0x9c - 0x8c];
    CutCamView *camera_instance;
    char pad3[0xa4 - 0xa0];
    CutCharInstSys *character_instance;
};

extern void (*NuCutSceneCharacterRelease)(void *, void *);

struct EndCharSource {
    char pad0[0x5c];
    u8 flags;
    char pad1[0x64 - 0x5d];
};

struct EndCharState {
    void *model;
    char pad[0x18 - 4];
};

struct EndCharSys {
    EndCharSource *characters;
    u16 count;
};

struct EndCharScene {
    char pad0[0x18];
    EndCharSys *character_system;
};

struct EndCharInstSys {
    EndCharState *characters;
};

struct EndCharInstance {
    char pad0[0x58];
    EndCharScene *scene;
    char pad1[0xa4 - 0x5c];
    EndCharInstSys *character_instance;
};

typedef void (*EndCharEvalFn)(void *, void *, void *, void *, f32);
// GLOBAL: LEGOINDY 0x009d0c04
extern int nu_current_thread_id;
extern GCutsceneItemCallback g_cutsceneCallback_ad84dc;

typedef void (*CutCharacterCreateFn)(CUT_LOAD_CHARACTER *, CUT_LOAD_CHARACTER_INSTANCE *, VARIPTR *);

// FUNCTION: LEGOINDY 0x006a2b60
void __fastcall Unk_006a2b60(void *cs) {
    if (g_cutsceneCallback_ad84ec != 0) {
        g_cutsceneCallback_ad84ec(cs);
    }
}

// FUNCTION: LEGOINDY 0x006a2b70
void __fastcall Unk_006a2b70(void *cs) {
    if (g_cutsceneCallback_ad84f0 != 0) {
        g_cutsceneCallback_ad84f0(cs);
    }
}

// FUNCTION: LEGOINDY 0x006a2b80
static CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *FUN_006a2b80(CUT_SCENE_LOAD *scene, VARIPTR *buffer) {
    CUT_LOAD_CHARACTER_SYSTEM *system = scene->character_system;
    CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *instance = NULL;
    i32 i;
    if (system != NULL && system->count != 0) {
        if (buffer != NULL) {
            buffer->addr = (buffer->addr + 15) & ~15;
            instance = (CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *)buffer->void_ptr;
            buffer->addr += 4;
            instance->characters = NULL;
            buffer->addr = (buffer->addr + 15) & ~15;
            instance->characters = (CUT_LOAD_CHARACTER_INSTANCE *)buffer->void_ptr;
            buffer->addr += system->count * 24;
            memset(instance->characters, 0, system->count * 24);
        } else {
            instance = (CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *)g_Unk00ad84d4->Alloc(4, 1, CUT_SOURCE_FILE, 0x1626);
            instance->characters = (CUT_LOAD_CHARACTER_INSTANCE *)g_Unk00ad84d4->Alloc(system->count * 24, 1, CUT_SOURCE_FILE, 0x1627);
        }
        for (i = 0; i < system->count; ++i) {
            CUT_LOAD_CHARACTER *character = &system->characters[i];
            CUT_LOAD_CHARACTER_INSTANCE *target = &instance->characters[i];
            target->animation_a = 255;
            target->current_animation = 255;
            if (character->flags & 2) {
                if (g_cutsceneCallback_ad84f8 != NULL) {
                    ((CutCharacterCreateFn)g_cutsceneCallback_ad84f8)(character, target, buffer);
                }
            } else {
                target->model = character->model;
            }
        }
    }
    return instance;
}

struct CutDestroyChar_s {
    char pad0[0x5c];
    u32 flags;
};

struct CutDestroySys_s {
    char *characters;
    u16 count;
};

struct CutDestroyScene_s {
    char pad0[0x18];
    CutDestroySys_s *character_system;
};

struct CutDestroyInst_s {
    char pad0[0x58];
    CutDestroyScene_s *scene;
    char pad5c[0xa4 - 0x5c];
    char **character_instance;
};

extern void (*NuCutSceneCharacterDestroyData)(void *character, void *state);

// from lb1 gameapi/cutscene/unk_006a7730.cpp
// FUNCTION: LEGOINDY 0x006a2ca0
static void CutSceneDestroyCharactersPC(CutDestroyInst_s *instance) {
    CutDestroySys_s *system = instance->scene->character_system;
    char **characters = instance->character_instance;
    i32 i;
    if (system != 0 && system->count != 0) {
        for (i = 0; i < system->count; ++i) {
            char *state = *characters + i * 0x18;
            CutDestroyChar_s *character = (CutDestroyChar_s *)(system->characters + i * 0x64);
            if ((character->flags & 2) != 0 && NuCutSceneCharacterDestroyData != 0) {
                NuCutSceneCharacterDestroyData(character, state);
            }
        }
    }
}

void Unk_InlineUser_006a2ca0(CutDestroyInst_s *instance) {
    CutSceneDestroyCharactersPC(instance);
}

// FUNCTION: LEGOINDY 0x006a2d10
static void GCutsceneFireItemCallback2(GCutscene *cs, float t, void *user) {
    GCutscene *c = cs;
    void *u = user;
    if (g_cutsceneCallback_ad84dc) {
        GCutsceneSeq *seq = c->data->seq18;
        for (int i = 0; i < seq->count; i++) {
            g_cutsceneCallback_ad84dc(i, c, t, u);
        }
    }
}

// FUNCTION: LEGOINDY 0x006a2db0
void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame) {
    EndCharInstance *instance = owner;
    EndCharScene *scene = instance->scene;
    EndCharSys *system = scene->character_system;
    EndCharInstSys *characters = instance->character_instance;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        EndCharSource *source = &system->characters[i];
        EndCharState *character = &characters->characters[i];
        if (character->model != 0) {
            if ((source->flags & 2) == 0 && (EndCharEvalFn)g_cutsceneCallback_ad84e8 != 0) {
                ((EndCharEvalFn)g_cutsceneCallback_ad84e8)(owner, scene, character, source, frame);
            }
            if (*(volatile int *)&nu_current_thread_id == 0 && NuCutSceneCharacterRelease != 0) {
                NuCutSceneCharacterRelease(character, source);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a2e60
static void CutSceneReleaseInstanceCharacters(InstCutView *instance) {
    CutCharSys *system = instance->scene->character_system;
    CutCharInstSys *states = instance->character_instance;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        char *state = &states->characters[i * 0x18];
        if (*(void **)state != 0 && NuCutSceneCharacterRelease != 0) {
            NuCutSceneCharacterRelease(state, &system->characters[i * 0x64]);
        }
    }
}

#include <string.h>

struct Ani3CurveView {
    char pad0[0x2c];
    i16 *curve_types;
};

// FUNCTION: LEGOINDY 0x006a2ec0
i32 PCCutAni3CurveInteger(Ani3CurveView *animation, f32 *values, i32 index) {
    if (animation->curve_types[index] != 10) {
        return (i32)(values[index] < 0.0f ? values[index] - 0.5 : values[index] + 0.5);
    }
    i32 raw;
    memcpy(&raw, &values[index], sizeof(raw));
    return raw;
}

void NuMtxPreScaleVU0(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOINDY 0x006a2f10
void PCCutCharacterAni3(CUT_CHARACTER_ANIMATION *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index,
                        f32 *animation_rate, f32 *blend_time, f32 *start_frame, i32 *layer_mask) {
    ANI3_HEADER *animation = character->animation;
    f32 *values = NuAnimCurveExtractAllNodeCurves_3(animation, 0, frame, NULL);
    u32 flags = animation->node_flags[0];
    NUVEC scale;
    CutAngVec3 angle;
    if (animation->curve_count > 6) {
        *visible = (i32)(values[6] < 0.0f ? values[6] - 0.5 : values[6] + 0.5);
    } else {
        *visible = character->flags & 1;
    }
    if (animation_index != NULL) {
        if (animation->curve_count > 7) {
            *(i32 *)animation_index = (i32)(values[7] < 0.0f ? values[7] - 0.5 : values[7] + 0.5);
        } else {
            *animation_index = character->animation_index;
        }
        if (start_frame != NULL) {
            if (*animation_index != 0 && *animation_index != 255) {
                if (animation->curve_count > 10) {
                    *start_frame = values[10];
                } else {
                    *start_frame = character->start_frame;
                }
            } else {
                *start_frame = 0.0f;
            }
        }
    } else if (start_frame != NULL) {
        *start_frame = 0.0f;
    }
    if (*visible == 0) {
        return;
    }
    if (layer_mask != NULL) {
        if (animation->curve_count > 11) {
            *layer_mask = PCCutAni3CurveInteger((Ani3CurveView *)animation, values, 11);
        } else {
            *layer_mask = -1;
        }
    }
    if (flags & 1) {
        angle.x = (i32)(values[3] * (f64)10430.378f);
        angle.y = (i32)(values[4] * (f64)10430.378f);
        angle.z = (i32)(values[5] * (f64)10430.378f);
        NuMtxSetRotateXYZUnk(matrix, &angle);
    } else {
        NuMtxSetIdentity(matrix);
    }
    scale = NuMtxGetScale(&character->base_matrix);
    NuMtxPreScaleVU0(matrix, &scale);
    NuMtxTranslate(matrix, (NUVEC *)values);
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    if (animation_rate != NULL) {
        if (animation->curve_count > 9) {
            *animation_rate = values[9];
        } else {
            *animation_rate = character->animation_rate;
        }
    }
    if (blend_time != NULL) {
        if (animation->curve_count > 8) {
            *blend_time = values[8];
        } else {
            *blend_time = character->blend_time;
        }
    }
}

// FUNCTION: LEGOINDY 0x006a3150
void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame, NUMTX *matrix, i32 *visible, u32 *animation_index, f32 *animation_rate,
                           f32 *blend_time, f32 *start_frame, i32 *layer_mask) {
    NUANIM_TIME2 time;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    nuvec_s scale;
    NUVEC translation;
    CutAngVec3 angle;
    if (character->animation != NULL) {
        if ((character->animation->prefix.header.magic & 0xffffff00) == 0x414e4900) {
            PCCutCharacterAni3((CUT_CHARACTER_ANIMATION *)character, frame, matrix, visible, animation_index, animation_rate, blend_time,
                               start_frame, layer_mask);
            return;
        }
        NuAnimData2CalcTime(&character->animation->prefix, frame, &time);
        curves = character->animation->prefix.curves;
        types = character->animation->prefix.curve_types;
        flags = character->animation->node_flags[0];
        if (character->animation->prefix.curve_count > 6) {
            f32 value = types[6] == 0 ? curves[6].constant : NuAnimCurve2CalcValEx(&curves[6], &time, (types)[6]);
            *visible = (i32)value;
        } else {
            *visible = character->flags & 1;
        }
        if (animation_index != NULL) {
            if (character->animation->prefix.curve_count > 7) {
                f32 value = types[7] == 0 ? curves[7].constant : NuAnimCurve2CalcValEx(&curves[7], &time, (types)[7]);
                if (value < 0.0f) {
                    *animation_index = 255;
                } else {
                    *animation_index = (i32)value;
                }
            } else {
                *animation_index = character->animation_index;
            }
            if (start_frame != NULL) {
                if (*animation_index == 0 || *animation_index == 255) {
                    *start_frame = 0.0f;
                } else if (character->animation->prefix.curve_count > 10) {
                    f32 value = types[10] == 0 ? curves[10].constant : NuAnimCurve2CalcValEx(&curves[10], &time, (types)[10]);
                    *start_frame = value;
                } else {
                    *start_frame = character->start_frame;
                }
            }
        } else if (start_frame != NULL) {
            *start_frame = 0.0f;
        }
        if (*visible == 0) {
            return;
        }
        if (layer_mask != NULL) {
            if (character->animation->prefix.curve_count > 11) {
                f32 value = types[11] == 0 ? curves[11].constant : NuAnimCurve2CalcValEx(&curves[11], &time, (types)[11]);
                *layer_mask = (i32)value;
            } else {
                *layer_mask = -1;
            }
        }
        if (flags & 1) {
            NUVEC rotation;
            rotation.x = types[3] == 0 ? curves[3].constant : NuAnimCurve2CalcValEx(&curves[3], &time, (types)[3]);
            rotation.y = types[4] == 0 ? curves[4].constant : NuAnimCurve2CalcValEx(&curves[4], &time, (types)[4]);
            rotation.z = types[5] == 0 ? curves[5].constant : NuAnimCurve2CalcValEx(&curves[5], &time, (types)[5]);
            angle.x = (i32)(rotation.x * (f64)10430.378f);
            angle.y = (i32)(rotation.y * (f64)10430.378f);
            angle.z = (i32)(rotation.z * (f64)10430.378f);
            NuMtxSetRotateXYZUnk(matrix, &angle);
        } else {
            NuMtxSetIdentity(matrix);
        }
        translation.x = types[0] == 0 ? curves[0].constant : NuAnimCurve2CalcValEx(&curves[0], &time, (types)[0]);
        translation.y = types[1] == 0 ? curves[1].constant : NuAnimCurve2CalcValEx(&curves[1], &time, (types)[1]);
        translation.z = types[2] == 0 ? curves[2].constant : NuAnimCurve2CalcValEx(&curves[2], &time, (types)[2]);
        NuMtxTranslate(matrix, &translation);
        matrix->m02 = -matrix->m02;
        matrix->m12 = -matrix->m12;
        matrix->m20 = -matrix->m20;
        matrix->m21 = -matrix->m21;
        matrix->m23 = -matrix->m23;
        matrix->m32 = -matrix->m32;
        scale = NuMtxGetScale(&character->matrix);
        NuMtxPreScale(matrix, &scale);
        if (animation_rate != NULL) {
            if (character->animation->prefix.curve_count > 9) {
                f32 value = types[9] == 0 ? curves[9].constant : NuAnimCurve2CalcValEx(&curves[9], &time, (types)[9]);
                *animation_rate = value;
            } else {
                *animation_rate = character->animation_rate;
            }
        }
        if (blend_time != NULL) {
            if (character->animation->prefix.curve_count > 8) {
                f32 value = types[8] == 0 ? curves[8].constant : NuAnimCurve2CalcValEx(&curves[8], &time, (types)[8]);
                *blend_time = value;
            } else {
                *blend_time = character->blend_time;
            }
        }
    } else {
        *visible = character->flags & 1;
        if (animation_index != NULL) {
            *animation_index = character->animation_index;
        }
        *matrix = character->matrix;
        if (animation_rate != NULL) {
            *animation_rate = character->animation_rate;
        }
        if (blend_time != NULL) {
            *blend_time = character->blend_time;
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad84d8
extern i32 g_unk00ad84d8;

// FUNCTION: LEGOINDY 0x006a3640
void Unk_006a3640(i32 value) {
    g_unk00ad84d8 = value;
}

// GLOBAL: LEGOINDY 0x00ad84dc
extern i32 g_unk00ad84dc;

// FUNCTION: LEGOINDY 0x006a3650
void Unk_006a3650(i32 value) {
    g_unk00ad84dc = value;
}

// FUNCTION: LEGOINDY 0x006a3660
void GCutsceneSetCallback_ad84e0(GCutsceneItemCallback fn) {
    g_cutsceneCallback_ad84e0 = fn;
}

// FUNCTION: LEGOINDY 0x006a3670
void GCutsceneSetCallback_ad84e8(GCutsceneCallback fn) {
    g_cutsceneCallback_ad84e8 = fn;
}

// GLOBAL: LEGOINDY 0x00ad84e4
extern i32 g_unk00ad84e4;

// FUNCTION: LEGOINDY 0x006a3680
void Unk_006a3680(i32 value) {
    g_unk00ad84e4 = value;
}

// FUNCTION: LEGOINDY 0x006a3690
void GCutsceneSetCallback_ad84ec(GCutsceneCallback fn) {
    g_cutsceneCallback_ad84ec = fn;
}

// FUNCTION: LEGOINDY 0x006a36a0
void GCutsceneSetCallback_ad84f0(GCutsceneCallback fn) {
    g_cutsceneCallback_ad84f0 = fn;
}

// FUNCTION: LEGOINDY 0x006a36b0
void GCutsceneSetCallback_ad84f4(GCutsceneCallback fn) {
    g_cutsceneCallback_ad84f4 = fn;
}

// FUNCTION: LEGOINDY 0x006a36c0
void GCutsceneSetCallback_ad84f8(GCutsceneCallback fn) {
    g_cutsceneCallback_ad84f8 = fn;
}

// GLOBAL: LEGOINDY 0x00ad84fc
extern i32 g_unk00ad84fc;

// FUNCTION: LEGOINDY 0x006a36d0
void Unk_006a36d0(i32 value) {
    g_unk00ad84fc = value;
}

// GLOBAL: LEGOINDY 0x00ad8500
extern i32 g_unk00ad8500;

// FUNCTION: LEGOINDY 0x006a36e0
void Unk_006a36e0(i32 value) {
    g_unk00ad8500 = value;
}

// GLOBAL: LEGOINDY 0x00ad8508
extern i32 g_unk00ad8508;

// FUNCTION: LEGOINDY 0x006a36f0
void Unk_006a36f0(i32 value) {
    g_unk00ad8508 = value;
}

extern void (*NuCutSceneSFXUpdate)(CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator,
                                   f32 frame, NUMTX *parent, i32 paused);

// FUNCTION: LEGOINDY 0x006a3700
void Unk_006a3700(void (*update)(CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *, i32)) {
    NuCutSceneSFXUpdate = update;
}

// GLOBAL: LEGOINDY 0x00ad8510
extern i32 g_unk00ad8510;

// FUNCTION: LEGOINDY 0x006a3710
void Unk_006a3710(i32 value) {
    g_unk00ad8510 = value;
}

// FUNCTION: LEGOINDY 0x006a3720
void GCutsceneSetCallback_ad8504(GCutsceneCallback fn) {
    g_cutsceneCallback_ad8504 = fn;
}

// FUNCTION: LEGOINDY 0x006a3730
static void CutTriggerFixPtrs(CUT_SCENE_LOAD *scene, i32 string_delta) {
    CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
    i32 i;
    if (system != NULL) {
        system = (CUT_LOAD_TRIGGER_SYSTEM *)((u32)system + string_delta);
        scene->trigger_system = system;
        system->events = system->events ? (CUT_LOAD_TRIGGER_EVENT *)((u32)system->events + string_delta) : NULL;
        if (system->events != NULL) {
            for (i = 0; i < system->count; ++i) {
                CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
                event->name = event->name ? (char *)((u32)event->name + string_delta) : NULL;
                event->state_animation = StateAnimFixPtrs(event->state_animation, string_delta);
            }
        }
    }
}

struct TfEvent {
    i16 index;
    i16 pad2;
    char *name;
    i32 pad8;
};

struct TfSys {
    i32 count;
    TfEvent *events;
};

struct TfScene {
    char pad0[0x24];
    TfSys *trigger_system;
};

struct TfEntry {
    char *name;
    char pad[0x30];
};

struct TfOwner {
    char pad0[8];
    i32 count;
    TfEntry *entries;
};

// FUNCTION: LEGOINDY 0x006a37a0
static void CutSceneTriggerFixUp(CUT_SCENE_LOAD *scene, CUT_LOAD_TRIGGER_OWNER *owner) {
    CUT_LOAD_TRIGGER_SYSTEM *system = scene->trigger_system;
    i32 i;
    i32 j;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
        for (j = 0; j < owner->count; ++j) {
            event->index = -1;
            if (NuStrICmp(event->name, owner->entries[j].name) == 0) {
                event->index = (i16)j;
                break;
            }
        }
        if (event->index == -1) {
            FUN_0069fd60(event->name);
        }
    }
}

struct TfOwnerStates {
    char pad0[0xc];
    char *trigger_states;
};

struct TfInst {
    TfOwnerStates *owner;
    u8 *states;
};

struct TfInstance {
    char pad0[0x58];
    TfScene *scene;
    char pad1[0xac - 0x5c];
    TfInst *trigger_instance;
};
struct TfAnim;

i32 StateAnimEvaluate(TfAnim *a, u8 *idx, u8 *value, f32 t);

struct Unk006cc7f0Cnt {
    char pad0[0x24];
    i32 *count;
};

struct Unk006a3830Out {
    i32 a;
    void *b;
};

// FUNCTION: LEGOINDY 0x006a3830
static Unk006a3830Out *Unk006a3830(Unk006cc7f0Cnt *self, u8 **arena, i32 a) {
    i32 n = *self->count;
    Unk006a3830Out *o;
    if (arena) {
        o = (Unk006a3830Out *)(((u32)*arena + 0xf) & 0xfffffff0);
        *arena = (u8 *)o + 8;
        memset(o, 0, sizeof(*o));
        o->a = a;
        o->b = *arena;
        *arena += n * 4;
        memset(o->b, 0, n * 4);
        return o;
    }
    o = (Unk006a3830Out *)g_Unk00ad84d4->Alloc(8, 1, ORIGINAL_FILE, 0x18e3);
    o->a = a;
    o->b = g_Unk00ad84d4->Alloc(n * 4, 1, ORIGINAL_FILE, 0x18e5);
    return o;
}

// FUNCTION: LEGOINDY 0x006a3940
static void CutTriggerSysStart(INSTNUGCUTSCENE *instance);

// FUNCTION: LEGOINDY 0x006a3970
static void CutSceneTriggerSysReset(TfInstance *instance) {
    TfInst *states = instance->trigger_instance;
    TfSys *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        TfEvent *event = &system->events[i];
        u8 value;
        u8 *state = &states->states[i * 4];
        *state = 0;
        if (StateAnimEvaluate(*(TfAnim **)((char *)event + 8), state, &value, 1.0f) != 0) {
            if (value != 0) {
                states->owner->trigger_states[event->index * 4 + 2] |= 1;
            } else {
                states->owner->trigger_states[event->index * 4 + 2] &= ~1;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a38c0
static void CutSceneTriggerSysUpdate(INSTNUGCUTSCENE *instance, f32 frame) {
    CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        CUT_LOAD_TRIGGER_EVENT *event = &system->events[i];
        u8 value;
        if (event->state_animation != NULL) {
            CUT_LOAD_TRIGGER_STATE *state = &states->states[i];
            if (StateAnimEvaluate((TfAnim *)event->state_animation, &state->state_index, &value, frame) != 0) {
                if (value != 0) {
                    states->owner->trigger_states[event->index].flags |= 1;
                } else {
                    states->owner->trigger_states[event->index].flags &= ~1;
                }
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_KeepCutSceneTriggerSysUpdate(INSTNUGCUTSCENE *instance, f32 frame) {
    CutSceneTriggerSysUpdate(instance, frame);
}

// Not paired with a LIJ1 address: the functions here need it.
static void CutTriggerSysStart(TfInstance *instance) {
    TfInst *states = instance->trigger_instance;
    TfSys *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        states->states[i * 4] = 0;
    }
}

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a39f0
void instNuGCutSceneCalculateAverageCentre(INSTNUGCUTSCENE *instance, NUMTX *matrix, NUVEC *out) {
    f32 count = 0.0f;
    i32 i;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (instance == NULL || instance->scene == NULL || instance->scene->rigid_system == NULL || instance->rigid_instance->rigids == NULL) {
        return;
    }
    for (i = 0; i < instance->scene->rigid_system->count; ++i) {
        if (NuSpecialExistsFn(&instance->rigid_instance->rigids[i].special) != 0) {
            NUVEC *position = NuSpecialGetPos(&instance->rigid_instance->rigids[i].special);
            out->x += position->x;
            out->y += position->y;
            out->z += position->z;
            count += 1.0;
        }
    }
    if (count > 0.0f) {
        count = 1.0f / count;
        out->x *= count;
        out->y *= count;
        out->z *= count;
    }
    if (matrix != NULL) {
        NuVecMtxTransform(&instance->center, &instance->center, matrix);
    }
}

// GLOBAL: LEGOINDY 0x00ad8450
extern CUT_CLEANUP_ENTRY *g_Defrag_ad8450;
// GLOBAL: LEGOINDY 0x00ad8458
extern void *g_Defrag_ad8458;
// GLOBAL: LEGOINDY 0x00ad8474
extern void *g_Defrag_ad8474;
// GLOBAL: LEGOINDY 0x00ad8478
extern void *g_Defrag_ad8478;
// GLOBAL: LEGOINDY 0x00ad847c
extern void *g_Defrag_ad847c;
extern INSTNUGCUTSCENE *(*g_Defrag_ad8480)(void *);
// GLOBAL: LEGOINDY 0x00ad8488
extern CUT_CLEANUP_ENTRY *g_Defrag_ad8488;
// GLOBAL: LEGOINDY 0x00ad8528
extern i32 g_Defrag_ad8528;
extern INSTNUGCUTSCENE *(*g_Defrag_ad8448)(void *, CUT_SCENE_LOAD *, VARIPTR *);
extern void (*g_Defrag_ad848c)(void *);

// FUNCTION: LEGOINDY 0x006a3b10
void instNuGCutSceneResetCleanUp(void *list_storage, void *cut_base, void *cut_end, void *inst_base, void *inst_end,
                                 INSTNUGCUTSCENE *(*get_inst)(void *), INSTNUGCUTSCENE *(*create_inst)(void *, CUT_SCENE_LOAD *, VARIPTR *),
                                 void (*inst_destroyed)(void *)) {
    g_Defrag_ad8488 = (CUT_CLEANUP_ENTRY *)(((u32)list_storage + 3) & ~3);
    g_Defrag_ad8450 = g_Defrag_ad8488;
    g_Defrag_ad8478 = cut_base;
    g_Defrag_ad8458 = cut_end;
    g_Defrag_ad847c = inst_base;
    g_Defrag_ad8474 = inst_end;
    g_Defrag_ad8480 = get_inst;
    g_Defrag_ad8448 = create_inst;
    g_Defrag_ad848c = inst_destroyed;
    g_Defrag_ad8528 = 0;
    if (list_storage == NULL || cut_base == NULL) {
        FUN_0069fd60();
    }
    if (get_inst == NULL || create_inst == NULL || inst_destroyed == NULL) {
        FUN_0069fd60();
    }
}

// FUNCTION: LEGOINDY 0x006a3ba0
void instNuGCutSceneAddCleanUpItem(void *handle, i32 enabled) {
    INSTNUGCUTSCENE *instance = g_Defrag_ad8480(handle);
    CUT_CLEANUP_ENTRY *entry;
    if ((instance->flags_88 & 2) != 0) {
        FUN_0069fd60();
    }
    entry = g_Defrag_ad8488++;
    entry->handle = handle;
    entry->scene = instance->scene;
    entry->accumulated_duration = instance->accumulated_duration;
    entry->flags = enabled ? 7 : 0;
    ++g_Defrag_ad8528;
}
struct PrimMtl;

void FUN_006cc500(u32 a, u32 b, PrimMtl *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

// FUNCTION: LEGOINDY 0x006a3c00
void DisplayCutSceneMemory(void) {
    CUT_CLEANUP_ENTRY *entry;
    CUT_CLEANUP_ENTRY *end;
    INSTNUGCUTSCENE *instance;
    CUT_SCENE_LOAD *scene;
    f32 scale;
    f32 start_x;
    f32 end_x;
    if (g_Defrag_ad8458 == NULL || g_Defrag_ad8528 == 0 || g_Defrag_ad8478 == NULL) {
        return;
    }
    NuPrimPushCoordSystemInline(0);
    FUN_006cc500(16, 5, NULL);
    if (g_Defrag_ad847c == NULL) {
        scale = 580.0 / (f32)((u32)g_Defrag_ad8458 - (u32)g_Defrag_ad8478);
        NuPrim2DAddCLR(0x40000080);
        NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
        NuPrim2DAddCLR(0x40000080);
        NuPrim2DAddXYZ(610.0f, 210.0f, 0.0f);
        end = g_Defrag_ad8450 + g_Defrag_ad8528;
        for (entry = g_Defrag_ad8450; entry < end; ++entry) {
            if ((entry->flags & 4) == 0) {
                continue;
            }
            instance = g_Defrag_ad8480(entry->handle);
            scene = instance->scene;
            start_x = ((u32)scene - (u32)g_Defrag_ad8478) * scale;
            end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad8478) * scale;
            NuPrim2DAddCLR(0x40008080);
            start_x = (f32)(start_x + 30.0);
            NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
            NuPrim2DAddCLR(0x40008080);
            end_x = (f32)(end_x + 30.0);
            NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
            start_x = ((u32)instance - (u32)g_Defrag_ad8478) * scale;
            end_x = ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad8478) * scale;
            NuPrim2DAddCLR(0x40800080);
            start_x = (f32)(start_x + 30.0);
            NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
            NuPrim2DAddCLR(0x40800080);
            end_x = (f32)(end_x + 30.0);
            NuPrim2DAddXYZ(end_x, 210.0f, 0.0f);
        }
    } else {
        scale = 580.0 / (f32)((u32)g_Defrag_ad8458 - (u32)g_Defrag_ad8478);
        NuPrim2DAddCLR(0x40000080);
        NuPrim2DAddXYZ(30.0f, 206.0f, 0.0f);
        NuPrim2DAddCLR(0x40000080);
        NuPrim2DAddXYZ(610.0f, 208.0f, 0.0f);
        end = g_Defrag_ad8450 + g_Defrag_ad8528;
        for (entry = g_Defrag_ad8450; entry < end; ++entry) {
            if ((entry->flags & 4) == 0) {
                continue;
            }
            instance = g_Defrag_ad8480(entry->handle);
            scene = instance->scene;
            start_x = ((u32)scene - (u32)g_Defrag_ad8478) * scale;
            end_x = ((u32)scene + scene->loaded_size - (u32)g_Defrag_ad8478) * scale;
            NuPrim2DAddCLR(0x40008080);
            start_x = (f32)(start_x + 30.0);
            NuPrim2DAddXYZ(start_x, 206.0f, 0.0f);
            NuPrim2DAddCLR(0x40008080);
            end_x = (f32)(end_x + 30.0);
            NuPrim2DAddXYZ(end_x, 208.0f, 0.0f);
        }
        scale = 580.0 / (f32)((u32)g_Defrag_ad8474 - (u32)g_Defrag_ad847c);
        NuPrim2DAddCLR(0x40000060);
        NuPrim2DAddXYZ(30.0f, 209.0f, 0.0f);
        NuPrim2DAddCLR(0x40000060);
        NuPrim2DAddXYZ(610.0f, 211.0f, 0.0f);
        for (entry = g_Defrag_ad8450; entry < end; ++entry) {
            if ((entry->flags & 4) == 0) {
                continue;
            }
            instance = g_Defrag_ad8480(entry->handle);
            start_x = ((u32)instance - (u32)g_Defrag_ad847c) * scale;
            end_x = ((u32)instance + instance->allocation_size - (u32)g_Defrag_ad847c) * scale;
            NuPrim2DAddCLR(0x40800080);
            start_x = (f32)(start_x + 30.0);
            NuPrim2DAddXYZ(start_x, 209.0f, 0.0f);
            NuPrim2DAddCLR(0x40800080);
            end_x = (f32)(end_x + 30.0);
            NuPrim2DAddXYZ(end_x, 211.0f, 0.0f);
        }
    }
    NuPrimFlushCount();
    NuPrimPopCoordSystemInline();
}

struct Unk006a4180Trigger {
    u8 pad0;
    u8 character; // 0x1
    u8 pad2[0x10 - 2];
};

struct Unk006a4180Node {
    u8 pad0[0x41];
    u8 b41; // 0x41
    u8 pad42[0x50 - 0x42];
    Unk006a4180Trigger *triggers; // 0x50
};

struct Unk006a4180Scene {
    u8 pad0[0x168];
    i32 count; // 0x168
    u8 pad16c[0x17c - 0x16c];
    u8 *remap; // 0x17c
};

// FUNCTION: LEGOINDY 0x006a4180
void FUN_006a4180(Unk006a4180Scene *scene, Unk006a4180Node *node, i32 index) {
    g_unk_029f3c64 = node->b41;
    if (g_unk_029f3c64 != 0) {
        g_unk_029f3c65 = 0;
        i32 character = node->triggers[index].character;
        if ((u32)character <= 0xfe) {
            i32 id = scene->remap[character];
            if (id >= 0 && id < scene->count) {
                g_unk_029f3c65 = (u8)id;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a41d0
void SetUnk029f3c64(unsigned char a, unsigned char b) {
    g_unk_029f3c64 = a;
    g_unk_029f3c65 = b;
}

struct Unk006a57c0Trigger {
    const char *name;
    unsigned char pad[0x34 - 4];
};

struct Unk006ce780Defs {
    unsigned char pad[8];
    int count;
    Unk006a57c0Trigger *triggers;
};

struct Unk006a57c0State {
    unsigned char b0, b1, b2, b3;
};

struct Unk006a57c0 {
    unsigned char pad[8];
    Unk006ce780Defs *defs;
    Unk006a57c0State *states;
};

// Not paired with a LIJ1 address: the functions here need it.
static f32 CutTriggerFabs(f32 f) {
    u32 b = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&b;
}

#include "lb1/nu2api/nufile/nufpar.h"

union CutVariPtr {
    u32 addr;
    char *char_ptr;
    void *void_ptr;
};

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

i32 NuFParGetInt(NUFPAR *parser);

int sprintf(char *, const char *, ...);

// FUNCTION: LEGOINDY 0x006a41f0
static CUT_SCRIPT_NODE *CutScriptNodeAlloc(i32 type, CutVariPtr *buffer, CUT_SCRIPT_NODE *prev, CUT_SCRIPT_NODE **head) {
    CUT_SCRIPT_NODE *node = NULL;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    switch (type) {
        case CUTSCRIPT_START:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_PLAY:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_CHAIN:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_REPEAT:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_RESET:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_SET_TRIGGER_FLAG:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_RESET_TRIGGER:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_SET_VISIBILITY:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_IF_PARAM:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x18;
            memset(node, 0, 0x18);
            break;
        case CUTSCRIPT_SET_PARAM:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
        case CUTSCRIPT_IF_TRIGGER_PULLED:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x14;
            memset(node, 0, 0x14);
            break;
        case CUTSCRIPT_ENABLE_TRIGGER:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_PAUSE:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_UNPAUSE:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0xc;
            memset(node, 0, 0xc);
            break;
        case CUTSCRIPT_APP_COMMAND:
            node = (CUT_SCRIPT_NODE *)buffer->void_ptr;
            buffer->addr += 0x10;
            memset(node, 0, 0x10);
            break;
    }
    node->type = type;
    if (prev != NULL) {
        prev->next = node;
    } else {
        *head = node;
    }
    return node;
}

// FUNCTION: LEGOINDY 0x006a42c0
CUT_SCRIPT_NODE *NuScriptLoadCommands(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT_NODE *head = NULL;
    CUT_SCRIPT_NODE *prev = NULL;
    CUT_SCRIPT_NODE *node;
    while (NuFParGetLine(fp) != 0) {
        NuFParGetWord(fp);
        if (NuStrICmp(fp->word_buf, "ENDSCRIPT") == 0) {
            break;
        }
        if (NuStrICmp(fp->word_buf, "STARTCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_START, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "PLAYCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_PLAY, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            if (NuStrICmp(fp->word_buf, "forward") == 0) {
                node->b.value = 1;
            } else if (NuStrICmp(fp->word_buf, "backward") == 0) {
                node->b.value = 0;
            } else {
                ((void (*)(void))Unk_0069fd80)();
            }
        } else if (NuStrICmp(fp->word_buf, "CHAINCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_CHAIN, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "REPEATCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_REPEAT, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->b.value = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "RESETCUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_RESET, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "PAUSECUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_PAUSE, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "UNPAUSECUTSCENEINST") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_UNPAUSE, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "SETTRIGGERFLAG") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_TRIGGER_FLAG, buffer, prev, &head);
            prev = node;
            node->a.bytes[0] = (u8)NuFParGetInt(fp);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
            NuFParGetWord(fp);
            node->a.bytes[1] = NuStrICmp(fp->word_buf, "ON") == 0;
        } else if (NuStrICmp(fp->word_buf, "RESETTRIGGER") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_RESET_TRIGGER, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "SETVISIBILITY") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_VISIBILITY, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
            NuFParGetWord(fp);
            node->a.bytes[0] = NuStrICmp(fp->word_buf, "ON") == 0;
        } else if (NuStrICmp(fp->word_buf, "IFPARAM") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_PARAM, buffer, prev, &head);
            prev = node;
            node->a.param = NuFParGetInt(fp);
            node->b.value = NuFParGetInt(fp);
            node->c = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->d = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "SETPARAM") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_SET_PARAM, buffer, prev, &head);
            prev = node;
            node->a.param = NuFParGetInt(fp);
            node->b.value = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "IFTRIGGERPULLED") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->b.block = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->c = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "IFTRIGGERNOTPULLED") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_IF_TRIGGER_PULLED, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            node->c = NuScriptLoadCommands(fp, buffer, unused);
            if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
                node->b.block = NuScriptLoadCommands(fp, buffer, unused);
            }
        } else if (NuStrICmp(fp->word_buf, "ENABLETRIGGER") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_ENABLE_TRIGGER, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
        } else if (NuStrICmp(fp->word_buf, "ELSE") == 0) {
            break;
        } else if (NuStrICmp(fp->word_buf, "ENDIF") == 0) {
            break;
        } else if (NuStrICmp(fp->word_buf, "APPCOMMAND") == 0) {
            node = CutScriptNodeAlloc(CUTSCRIPT_APP_COMMAND, buffer, prev, &head);
            prev = node;
            NuFParGetWord(fp);
            node->a.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->a.name, fp->word_buf);
            NuFParGetWord(fp);
            node->b.name = buffer->char_ptr;
            buffer->addr += strlen(fp->word_buf) + 1;
            sprintf(node->b.name, fp->word_buf);
        }
    }
    return head;
}

i32 NuFParGetWord(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x006a4cd0
static CUT_SCRIPT *CutScriptRead(NUFPAR *fp, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT *script;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    script = (CUT_SCRIPT *)buffer->void_ptr;
    buffer->addr += sizeof(CUT_SCRIPT);
    memset(script, 0, sizeof(CUT_SCRIPT));
    NuFParGetWord(fp);
    script->name = buffer->char_ptr;
    buffer->addr += strlen(fp->word_buf) + 1;
    sprintf(script->name, fp->word_buf);
    script->nodes = NuScriptLoadCommands(fp, buffer, unused);
    return script;
}

NUFPAR *NuFParCreate(char *filename);

void NuFParDestroy(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x006a4d40
CUT_SCRIPT *NuScriptSetLoadBuff(char *file, CutVariPtr *buffer, i32 unused) {
    CUT_SCRIPT *head = NULL;
    CUT_SCRIPT *prev = NULL;
    CUT_SCRIPT *script;
    NUFPAR *fp = NuFParCreate(file);
    if (fp != NULL) {
        NuFParGetWord(fp);
        while (NuFParGetLine(fp) != 0) {
            NuFParGetWord(fp);
            if (NuStrICmp(fp->word_buf, "SCRIPT") != 0) {
                continue;
            }
            script = CutScriptRead(fp, buffer, unused);
            if (script == NULL) {
                continue;
            }
            if (prev != NULL) {
                prev->next = script;
                prev = script;
            } else {
                head = script;
                prev = script;
            }
        }
        NuFParDestroy(fp);
        buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    }
    return head;
}
struct CsAppCommand;
// GLOBAL: LEGOINDY 0x00ad852c
extern CsAppCommand *g_unk00ad852c;

// FUNCTION: LEGOINDY 0x006a4de0
void Unk_006a4de0(CsAppCommand *commands) {
    g_unk00ad852c = commands;
}

// GLOBAL: LEGOINDY 0x00ad846c
static CUT_TRIGGER_SET *g_unk00ad846c = 0;

// FUNCTION: LEGOINDY 0x006a4df0
void Unk_006a4df0(void) {
    g_unk00ad846c = 0;
}

// GLOBAL: LEGOINDY 0x00ad8424
static CUT_TRIGGER_SET *g_unk00ad8424 = 0;

// FUNCTION: LEGOINDY 0x006a4e00
void Unk_006a4e00(void) {
    g_unk00ad846c = 0;
    g_unk00ad8424 = 0;
}

// Moves the pending trigger sets onto the active list.
// FUNCTION: LEGOINDY 0x006a4e10
void CutTriggerActivatePending(void) {
    while (g_unk00ad846c != NULL) {
        CUT_TRIGGER_SET *set = g_unk00ad846c;
        g_unk00ad846c = set->next;
        set->next = g_unk00ad8424;
        if (g_unk00ad8424 != NULL) {
            g_unk00ad8424->prev = set;
        }
        set->prev = NULL;
        g_unk00ad8424 = set;
    }
}

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a4e50
CUT_TRIGGER_SET *CutTriggerSetCreate(CUT_TRIGGER_FILE *file, NUGSCN *scene, CUT_SCRIPT *scripts, VARIPTR *buffer, VARIPTR *end,
                                     i32 pending) {
    CUT_TRIGGER_SET *set = NULL;
    CUT_TRIGGER_SET *list;
    i32 i;
    if (file != NULL && scene != NULL && scripts != NULL) {
        buffer->addr = (buffer->addr + 0xf) & ~0xfU;
        set = (CUT_TRIGGER_SET *)buffer->void_ptr;
        buffer->addr += sizeof(CUT_TRIGGER_SET);
        memset(set, 0, sizeof(CUT_TRIGGER_SET));
        if (pending != 0) {
            set->prev = NULL;
            list = g_unk00ad846c;
            set->next = list;
            if (list != NULL) {
                list->prev = set;
            }
            g_unk00ad846c = set;
        } else {
            set->prev = NULL;
            list = g_unk00ad8424;
            set->next = list;
            if (list != NULL) {
                list->prev = set;
            }
            g_unk00ad8424 = set;
        }
        set->scene = scene;
        set->file = file;
        set->scripts = scripts;
        set->states = (CUT_TRIGGER_STATE *)buffer->void_ptr;
        buffer->addr += file->count * sizeof(CUT_TRIGGER_STATE);
        memset(set->states, 0, file->count * sizeof(CUT_TRIGGER_STATE));
        for (i = 0; i < file->count; ++i) {
            set->states[i].state = file->entries[i].initial_state;
        }
    }
    return set;
}

// FUNCTION: LEGOINDY 0x006a4f30
void CutTriggerSetUnlink(CUT_TRIGGER_SET *set) {
    if (set->next != NULL) {
        set->next->prev = set->prev;
    }
    if (set->prev != NULL) {
        set->prev->next = set->next;
    } else {
        g_unk00ad8424 = set->next;
    }
}

// FUNCTION: LEGOINDY 0x006a4f60
void CutTriggerSetEnable(CUT_TRIGGER_SET *set) {
    set->flags &= ~1;
}

// FUNCTION: LEGOINDY 0x006a4f70
void CutTriggerSetDisable(CUT_TRIGGER_SET *set) {
    set->flags |= 1;
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a4f80
CUT_TRIGGER_FILE *CutTriggerFileLoad(char *path, VARIPTR *buffer, VARIPTR *end) {
    CUT_TRIGGER_FILE *file;
    CUT_TRIGGER_ENTRY *entry;
    CUT_TRIGGER_SHAPE *shape;
    i32 size;
    i32 i;
    i32 j;
    buffer->addr = (buffer->addr + 0xf) & ~0xfU;
    size = NuFileLoadBuffer(path, buffer->void_ptr, end->addr - buffer->addr);
    if (size == 0) {
        return NULL;
    }
    file = (CUT_TRIGGER_FILE *)buffer->void_ptr;
    buffer->addr += size;
    if (file->version != 1) {
        FUN_0069fd60(path, file->version);
    }
    file->delta = (i32)file - file->delta;
    file->entries = file->entries != NULL ? (CUT_TRIGGER_ENTRY *)((u32)file->entries + file->delta) : NULL;
    if (file->entries != NULL) {
        for (i = 0; i < file->count; ++i) {
            entry = &file->entries[i];
            entry->name = entry->name != NULL ? (char *)((u32)entry->name + file->delta) : NULL;
            entry->shapes = entry->shapes != NULL ? (CUT_TRIGGER_SHAPE *)((u32)entry->shapes + file->delta) : NULL;
            if (entry->shapes != NULL) {
                for (j = 0; j < entry->shape_count; ++j) {
                    shape = &entry->shapes[j];
                    shape->data = shape->data != NULL ? (void *)((u32)shape->data + file->delta) : NULL;
                }
            }
        }
    }
    return file;
}

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a5070
i32 CutTriggerEntryTestMtx(CUT_TRIGGER_ENTRY *entry, NUMTX *mtx, NUVEC *pos, f32 radius) {
    NUMTX inverse;
    NUVEC delta;
    NUVEC local_pos;
    NUVEC extent;
    NUVEC centre;
    NUVEC box_pos;
    NUVEC box_extent;
    NUVEC base;
    CUT_TRIGGER_SHAPE *shape;
    CUT_TRIGGER_SPHERE *sphere;
    CUT_TRIGGER_BOX *box;
    CUT_TRIGGER_CYLINDER *cylinder;
    f32 dist;
    i32 i;
    delta.x = pos->x - mtx->m30;
    delta.y = pos->y - mtx->m31;
    delta.z = pos->z - mtx->m32;
    if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > (entry->radius + radius) * (entry->radius + radius)) {
        return 0;
    }
    if ((entry->flags & 1) != 0) {
        NuMtxInvH(&inverse, mtx);
        NuVecMtxTransform(&local_pos, pos, &inverse);
        extent.x = extent.y = extent.z = radius;
        NuVecMtxTransform(&extent, &extent, &inverse);
        NuVecSub(&extent, &extent, &*(NUVEC *)&inverse.m30);
        extent.x = CutTriggerFabs(extent.x);
        extent.y = CutTriggerFabs(extent.y);
        extent.z = CutTriggerFabs(extent.z);
    }
    for (i = 0; i < entry->shape_count; ++i) {
        shape = &entry->shapes[i];
        switch (shape->type) {
            case 1:
                sphere = (CUT_TRIGGER_SPHERE *)shape->data;
                NuVecMtxTransform(&centre, &sphere->centre, mtx);
                dist = NuVecDistSqr(pos, &centre, &delta);
                if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
                    return 1;
                }
                break;
            case 2:
                box = (CUT_TRIGGER_BOX *)shape->data;
                NuVecMtxTransform(&box_pos, &local_pos, &box->matrix);
                NuVecMtxTransform(&box_extent, &extent, &box->matrix);
                NuVecSub(&box_extent, &box_extent, &*(NUVEC *)&box->matrix.m30);
                box_extent.x = CutTriggerFabs(box_extent.x);
                box_extent.y = CutTriggerFabs(box_extent.y);
                box_extent.z = CutTriggerFabs(box_extent.z);
                if (box_pos.x - box_extent.x > box->max.x || box_pos.x + box_extent.x < box->min.x ||
                    box_pos.y - box_extent.y > box->max.y || box_pos.y + box_extent.y < box->min.y ||
                    box_pos.z - box_extent.z > box->max.z || box_pos.z + box_extent.z < box->min.z) {
                    break;
                }
                return 1;
            case 3:
                cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
                NuVecMtxTransform(&base, &cylinder->base, mtx);
                if (pos->y < base.y - radius || pos->y > base.y + cylinder->height + radius) {
                    break;
                }
                dist = (pos->x - base.x) * (pos->x - base.x) + (pos->z - base.z) * (pos->z - base.z);
                if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a53c0
i32 CutTriggerEntryTest(CUT_TRIGGER_ENTRY *entry, NUVEC *pos_in, f32 radius) {
    NUVEC extent;
    CUT_TRIGGER_SPHERE *sphere;
    NUVEC box_extent;
    NUVEC delta;
    NUVEC *pos = pos_in;
    NUVEC local_pos;
    CUT_TRIGGER_SHAPE *shape;
    CUT_TRIGGER_BOX *box;
    CUT_TRIGGER_CYLINDER *cylinder;
    f32 dist;
    i32 i;
    if (pos->x - radius > entry->max.x) {
        return 0;
    }
    if (pos->x + radius < entry->min.x) {
        return 0;
    }
    if (pos->y - radius > entry->max.y) {
        return 0;
    }
    if (pos->y + radius < entry->min.y) {
        return 0;
    }
    if (pos->z - radius > entry->max.z) {
        return 0;
    }
    if (pos->z + radius < entry->min.z) {
        return 0;
    }
    extent.x = extent.y = extent.z = radius;
    for (i = 0; i < entry->shape_count; ++i) {
        shape = &entry->shapes[i];
        switch (shape->type) {
            case 1:
                sphere = (CUT_TRIGGER_SPHERE *)shape->data;
                dist = NuVecDistSqr(pos, &sphere->centre, &delta);
                if (dist < (sphere->radius + radius) * (sphere->radius + radius)) {
                    return 1;
                }
                break;
            case 2:
                box = (CUT_TRIGGER_BOX *)shape->data;
                NuVecMtxTransform(&local_pos, pos, &box->matrix);
                NuVecMtxTransform(&box_extent, &extent, &box->matrix);
                NuVecSub(&box_extent, &box_extent, (NUVEC *)&box->matrix.m30);
                box_extent.x = CutTriggerFabs(box_extent.x);
                box_extent.y = CutTriggerFabs(box_extent.y);
                box_extent.z = CutTriggerFabs(box_extent.z);
                if (local_pos.x - box_extent.x > box->max.x || local_pos.x + box_extent.x < box->min.x ||
                    local_pos.y - box_extent.y > box->max.y || local_pos.y + box_extent.y < box->min.y ||
                    local_pos.z - box_extent.z > box->max.z || local_pos.z + box_extent.z < box->min.z) {
                    break;
                }
                return 1;
            case 3:
                cylinder = (CUT_TRIGGER_CYLINDER *)shape->data;
                if (pos->y < cylinder->base.y - radius || pos->y > cylinder->height + cylinder->base.y + radius) {
                    break;
                }
                dist =
                    (pos->x - cylinder->base.x) * (pos->x - cylinder->base.x) + (pos->z - cylinder->base.z) * (pos->z - cylinder->base.z);
                if (dist < (cylinder->radius + radius) * (cylinder->radius + radius)) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// from saga-pc nu2api/cutscene_include.cpp
// FUNCTION: LEGOINDY 0x006a5660
i32 CutTriggerSetTest(CUT_TRIGGER_SET *set, char *name, NUVEC *pos, f32 radius, i32 include_hidden) {
    CUT_TRIGGER_FILE *file = set->file;
    NUGSCN *gscene;
    CUT_TRIGGER_ENTRY *entry;
    nuinstance_s *instance;
    i32 i;
    for (i = 0; i < file->count; ++i) {
        if (NuStrICmp(file->entries[i].name, name) == 0) {
            entry = &file->entries[i];
            gscene = set->scene;
            switch (entry->kind) {
                case 1:
                    if ((entry->flags & 8) != 0 && include_hidden == 0) {
                        break;
                    }
                    if (entry->scene_instance >= 0) {
                        instance = &gscene->instances[entry->scene_instance];
                        if ((instance->flags & 1) == 0) {
                            break;
                        }
                        if (instance->animation != NULL) {
                            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius) != 0) {
                                return 1;
                            }
                        } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius) != 0) {
                            return 1;
                        }
                    } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a5740
void Unk_006a5740(void) {
}

// FUNCTION: LEGOINDY 0x006a57c0
void CutTriggerEnable(Unk006a57c0 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            cs->states[i].b2 = 0xff;
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x006a5810
int CutTriggerIsPulled(Unk006a57c0 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            return cs->states[i].b3 & 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a5870
void CutTriggerPull(Unk006a57c0 *cs, const char *name) {
    Unk006ce780Defs *d = cs->defs;
    int i;
    for (i = 0; i < d->count; i++) {
        if (NuStrICmp(d->triggers[i].name, name) == 0) {
            cs->states[i].b3 |= 1;
            return;
        }
    }
}

struct CutSceneFixView {
    i32 version;
    i32 string_delta;
    char pad8[4];
    char *strings;
    void *camera_system;
    void *rigid_system;
    void *character_system;
    void *locator_system;
    char *bounds;
    void *trigger_system;
};
struct CutCamFixAnim;
struct CutCamFixState;

struct CutCamFixSys {
    char pad0[4];
    void *cameras;
    CutCamFixAnim *animation;
    CutCamFixState *state_animation;
    char pad10[0x1c - 0x10];
    CutCamFixAnim *focus_animation;
    CutCamFixState *focus_state_animation;
};

extern CutCamFixState *StateAnimFixPtrs(CutCamFixState *state, i32 delta);

// FUNCTION: LEGOINDY 0x006a0bf0
static void CutCameraFixPtrs(CutSceneFixView *scene, i32 string_delta, i32 relocation_delta, i32 mode) {
    CutCamFixSys *system;
    if (scene->camera_system != NULL) {
        system = (CutCamFixSys *)((u32)scene->camera_system + string_delta);
        scene->camera_system = system;
        system->cameras = system->cameras ? (void *)((u32)system->cameras + string_delta) : NULL;
        if (relocation_delta != 0) {
            if ((scene->version & 0xff) >= 5) {
                if (system->focus_animation != NULL) {
                    system->focus_animation = (CutCamFixAnim *)FUN_007023a0(system->focus_animation, relocation_delta, mode, 0);
                }
                system->focus_state_animation = StateAnimFixPtrs(system->focus_state_animation, relocation_delta);
            }
            if (system->animation != NULL) {
                system->animation = (CutCamFixAnim *)FUN_007023a0(system->animation, relocation_delta, mode, 0);
            }
            system->state_animation = StateAnimFixPtrs(system->state_animation, relocation_delta);
        }
    }
}

// FUNCTION: LEGOINDY 0x006a5940
static void NuGCutSceneFixPtrs(CutSceneFixView *scene, i32 relocation_delta, i32 mode) {
    scene->strings = scene->strings ? (char *)((u32)scene->strings + scene->string_delta) : 0;
    if (scene->camera_system != 0) {
        CutCameraFixPtrs(scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->locator_system != 0) {
        CutLocatorFixPtrs((CutLocScene *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->rigid_system != 0) {
        CutRigidFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->character_system != 0) {
        CutCharacterFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta, relocation_delta, mode);
    }
    if (scene->trigger_system != 0) {
        CutTriggerFixPtrs((CUT_SCENE_LOAD *)scene, scene->string_delta);
    }
    scene->bounds = scene->bounds ? (char *)((u32)scene->bounds + scene->string_delta) : 0;
}

extern "C" int NuFileExtConvert(char *dest, char *path, int size);

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

bool IsUnk00920825Set(void);

void NuStrSubstituteString(char *dst, char *src, char *search, char *replacement);

// FUNCTION: LEGOINDY 0x006a0170
void CutSceneRemapFocus(CUT_SCENE_LOAD *scene, VARIPTR *buffer) {
    CUT_LOAD_LOCATOR *locator;
    i32 i;
    if ((scene->version & 0xff) < 5 || scene->camera_system == NULL || scene->camera_system->focus_state_animation == NULL ||
        scene->locator_system == NULL) {
        return;
    }
    locator = scene->locator_system->locators;
    buffer->addr = (buffer->addr + 1) & ~1;
    scene->focus_indices = (u16 *)buffer->addr;
    for (i = 0; i < scene->locator_system->count; ++i, ++locator) {
        if ((scene->locator_system->types[locator->type_index].flags & 8) != 0) {
            u16 *index = (u16 *)buffer->addr;
            buffer->addr += 2;
            *index = (u16)i;
        }
    }
}

// GLOBAL: LEGOINDY 0x00970654
extern i32 g_unk00970654;

// FUNCTION: LEGOINDY 0x006a59e0
void *FUN_006a59e0(char *path, VARIPTR *buffer, VARIPTR *end, i32 no_stream_buffers) {
    char filename[1024];
    i32 capacity = end->addr - buffer->addr;
    i32 size;
    CUT_SCENE_LOAD *scene;
    u32 addr;

    NuFileExtConvert(filename, path, 1024);
    buffer->addr = (buffer->addr + 15) & ~15;
    size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
    // The original tests all of eax: this TU saw an int return.
    if (!((i32 (*)(void))IsUnk00920825Set)() && size == 0) {
        NuStrSubstituteString(filename, filename, "_lr", "");
        size = NuFileLoadBuffer(filename, buffer->void_ptr, capacity);
    }
    if (size == 0) {
        return NULL;
    }
    scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
    if (scene->version >= 10) {
        if ((scene->version & 0xff) <= 7) {
            *(f32 *)((u8 *)scene + 0x5c) = 0.0f;
        }
        scene->loaded_size = size;
        scene->string_delta = (i32)scene - scene->string_delta;
        scene->relocation_delta = (i32)scene - scene->relocation_delta;
        if ((scene->flags & 8) == 0) {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, scene->relocation_delta, 0);
            if ((scene->flags & 1) != 0 && no_stream_buffers == 0) {
                addr = scene->stream_buffer_offset + buffer->addr;
                scene->stream_buffer_0 = (void *)((addr + 15) & ~15);
                addr = ((addr + 15) & ~15) + scene->stream_buffer_size + 0x400;
                if (g_unk00970654 == 0) {
                    addr += 15;
                    scene->stream_buffer_1 = (void *)(addr & ~15);
                    addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                }
                buffer->addr = addr;
                i32 length = NuStrLen(path);
                char *name = (char *)buffer->void_ptr;
                buffer->addr += length + 4;
                NuStrCpy(name, path);
                scene->filename = name;
            } else {
                buffer->addr += size;
            }
        } else {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, 0, 0);
            buffer->addr += size;
        }
        CutSceneRemapFocus(scene, buffer);
        if (buffer->addr >= end->addr) {
            FUN_0069fd60(path, buffer->addr - end->addr);
        }
    } else {
        i32 relocation_delta;
        if (scene->version > 2) {
            FUN_0069fd60(path, scene->version);
        }
        scene->string_delta = (i32)scene - scene->string_delta;
        if (scene->version >= 2) {
            relocation_delta = scene->relocation_delta = (i32)scene - scene->relocation_delta;
        } else {
            relocation_delta = scene->string_delta;
        }
        if (scene->version >= 2 && (scene->flags & 8) != 0) {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, 0, 0);
            buffer->addr += size;
        } else {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, relocation_delta, 0);
            if (scene->version >= 2 && (scene->flags & 1) != 0 && no_stream_buffers == 0) {
                void *animation = NULL;
                if (scene->camera_system != NULL && scene->camera_system->animation != NULL) {
                    animation = scene->camera_system->animation;
                } else if (scene->rigid_system != NULL && scene->rigid_system->rigids->animation != NULL) {
                    animation = scene->rigid_system->rigids->animation;
                } else if (scene->character_system != NULL && scene->character_system->characters->animation != NULL) {
                    animation = scene->character_system->characters->animation;
                } else if (scene->character_system != NULL && scene->character_system->characters->face_animation != NULL) {
                    animation = scene->character_system->characters->face_animation;
                }
                if (scene->stream_buffer_offset != 0) {
                    animation = (void *)(buffer->addr + scene->stream_buffer_offset);
                }
                addr = (u32)animation + 15;
                scene->stream_buffer_0 = (void *)(addr & ~15);
                addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                if (g_unk00970654 == 0) {
                    addr += 15;
                    scene->stream_buffer_1 = (void *)(addr & ~15);
                    addr = (addr & ~15) + scene->stream_buffer_size + 0x400;
                }
                buffer->addr = addr;
                i32 length = NuStrLen(path);
                char *name = (char *)buffer->void_ptr;
                buffer->addr += length + 4;
                NuStrCpy(name, path);
                scene->filename = name;
            } else {
                buffer->addr += size;
            }
        }
        if (buffer->addr > end->addr) {
            FUN_0069fd60(path, buffer->addr - end->addr);
        }
    }
    return scene;
}

// FUNCTION: LEGOINDY 0x006a5c90
void *NuGCutSceneLoadAddr(char *path, CUT_SCENE_LOAD *scene, i32 loaded_size, VARIPTR *buffer, VARIPTR *end, i32 no_stream_buffers) {
    if (scene->version >= 10) {
        i32 string_delta = scene->string_delta;
        if (string_delta == 0) {
            FUN_0069fd60();
        }
        scene->loaded_size = loaded_size;
        scene->string_delta = (i32)scene - string_delta;
        scene->relocation_delta = (i32)scene - scene->relocation_delta;
        if ((scene->flags & CUTSCENE_STREAM_PENDING) == 0) {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, scene->relocation_delta, 0);
            if ((scene->flags & CUTSCENE_STREAMED) != 0 && no_stream_buffers == 0) {
                FUN_0069fd60();
            }
        } else {
            NuGCutSceneFixPtrs((CutSceneFixView *)scene, 0, 0);
        }
        CutSceneRemapFocus(scene, buffer);
        if (buffer->addr > end->addr) {
            FUN_0069fd60(path, buffer->addr - end->addr);
        }
        scene->string_delta = 0;
        return scene;
    }
    FUN_0069fd60();
    return NULL;
}

// Tail-calls the callback (jmp) with the argument written back to the slot.
// FUNCTION: LEGOINDY 0x006a5d30
void NuGCutSceneDestroy(GCutscene *cs) {
    if (cs->field_18 != 0 && g_cutsceneCallback_ad84f0 != 0) {
        g_cutsceneCallback_ad84f0(cs);
    }
}

// Returns 1-based index of the entry with the given id, 0 if none.
// FUNCTION: LEGOINDY 0x006a1400
int FindUnk006ca3c0Entry(FindTexAnimFromMtl *o, int id) {
    int i = 0;
    if (o->entryCount > 0) {
        Unk006ca3c0Entry *e = o->entries;
        do {
            i++;
            if (e->id == id) {
                return i;
            }
            e++;
        } while (i < o->entryCount);
    }
    return 0;
}

// Returns 1-based index of the item with the given type byte, 0 if none.
// FUNCTION: LEGOINDY 0x006a13c0
int FindUnk006a13c0Item(FindMtlInHGObj *o, int type) {
    int i = 0;
    if (o->itemCount > 0) {
        Unk006a13c0Item **p = o->items;
        do {
            i++;
            if ((*p)->type == type) {
                return i;
            }
            p++;
        } while (i < o->itemCount);
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a2d60
static void GCutsceneFireItemCallback(GCutscene *cs, float t, void *user) {
    if (g_cutsceneCallback_ad84e0) {
        GCutsceneSeq *seq = cs->data->seq18;
        for (int i = 0; i < seq->count; i++) {
            g_cutsceneCallback_ad84e0(i, cs, t, user);
        }
    }
}

// Sets or clears bit (bit - 1) of flags2 on the entry whose item is named key.
// FUNCTION: LEGOINDY 0x006a5750
void SetUnk006ce710Flag(Unk006a5750 *o, const char *key, int bit, int set) {
    Unk006a5750Table *t = o->table;
    for (int i = 0; i < t->count; i++) {
        if (NuStrICmp(t->items[i].name, key) == 0) {
            unsigned char m = (unsigned char)(1 << (bit - 1));
            if (set) {
                o->entries[i].flags2 |= m;
            } else {
                o->entries[i].flags2 &= ~m;
            }
            return;
        }
    }
}

// Returns a pointer to flags3 of the matched entry; falls off the end if none.
// FUNCTION: LEGOINDY 0x006a58d0
unsigned char *ResetUnk006ce710Entry(Unk006a5750 *o, const char *key) {
    if (o) {
        Unk006a5750Table *t = o->table;
        for (int i = 0; i < t->count; i++) {
            if (NuStrICmp(t->items[i].name, key) == 0) {
                o->entries[i].flags2 = t->items[i].value_a;
                unsigned char *p = &o->entries[i].flags3;
                *p &= ~1;
                return p;
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad84a5
extern unsigned char CutSceneCameraCTRL;

#pragma warning(suppress : 4100)

struct CutSceneView_ced80 {
    char pad0[0x14];
    void *rigid_system;
};

void CutSceneRigidFixUpExtra(void *scene, void *gscene);

struct CutFixView {
    i32 version;
    char pad4[0x10];
    void *rigid_system;
    void *character_system;
    void *locator_system;
    char pad20[4];
    TfSys *trigger_system;
    char pad28[0x1c];
    void *scene;
    void *extra_scene;
};

// (CutSceneRigidFixUp defined above)
void CutSceneLocatorFixUp(void *scene, i32 page);

// FUNCTION: LEGOINDY 0x006a5d50
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page) {
    CutFixView *scene = (CutFixView *)asset;
    if (scene != 0) {
        if (scene->version >= 2) {
            scene->scene = gscene;
            scene->extra_scene = extra_scene;
        }
        if (scene->rigid_system != 0) {
            CutSceneRigidFixUp((RfScene *)scene, gscene);
        }
        if (scene->character_system != 0) {
            if (g_cutsceneCallback_ad84ec != 0) {
                g_cutsceneCallback_ad84ec(scene);
            }
        }
        if (scene->locator_system != 0) {
            CutSceneLocatorFixUp(scene, page);
        }
        if (scene->trigger_system != 0 && extra_scene != NULL) {
            CutSceneTriggerFixUp((CUT_SCENE_LOAD *)scene, (CUT_LOAD_TRIGGER_OWNER *)extra_scene);
        }
    }
}

// FUNCTION: LEGOINDY 0x006a5dc0
void NuGCutSceneFixUpExtra(void *asset, NUGSCN *gscene) {
    CUT_SCENE_LOAD *scene = (CUT_SCENE_LOAD *)asset;
    if (scene != NULL && scene->rigid_system != NULL) {
        CutSceneRigidFixUpExtra(gscene, scene);
    }
}

// FUNCTION: LEGOINDY 0x006a5de0
i32 Unk_006a5de0(CutObjView *obj, i32 dir) {
    if (obj != NULL && obj->sys != NULL) {
        return FUN_006a2220(obj, dir);
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006a5e00
static void FUN_006a5e00(char *name, VARIPTR *buffer, INSTNUGCUTSCENE *instance, CUT_SCENE_LOAD *scene, nugscn_s *gscene,
                         CUT_LOAD_TRIGGER_OWNER *extra, VARIPTR *limit) {
    if (scene != NULL) {
        instance->scene = scene;
        instance->saved_scene = scene;
        if (name != NULL) {
            NuStrLen(name);
            NuStrNCpy(instance->name, name, 15);
        }
        if (scene->camera_system != NULL) {
            instance->camera_instance = (CUT_LOAD_CAMERA_INSTANCE *)Unk_006a0ce0((u32 *)buffer, (i32 *)scene->camera_system);
        }
        if (scene->rigid_system != NULL) {
            instance->rigid_instance = FUN_006a22a0(scene, buffer, gscene, instance->flags_8c_bit_13);
        }
        if (scene->character_system != NULL) {
            instance->character_instance = FUN_006a2b80(scene, buffer);
        }
        if (scene->locator_system != NULL) {
            instance->locator_instance = FUN_006a1530(scene->locator_system, buffer);
        }
        if (scene->trigger_system != NULL && extra != NULL) {
            instance->trigger_instance = (CUT_LOAD_TRIGGER_INSTANCE *)Unk006a3830((Unk006cc7f0Cnt *)scene, (u8 **)buffer, (i32)extra);
        }
        if (instance->scene->bounds != NULL) {
            instance->center.x = (f32)((instance->scene->bounds->min.x + instance->scene->bounds->max.x) * 0.5);
            instance->center.y = (f32)((instance->scene->bounds->min.y + instance->scene->bounds->max.y) * 0.5);
            instance->center.z = (f32)((instance->scene->bounds->min.z + instance->scene->bounds->max.z) * 0.5);
        } else {
            instance->center.z = instance->center.y = instance->center.x = 0.0f;
        }
        instance->rate = 1.0f;
        if (buffer != NULL && limit != NULL && buffer->addr > limit->addr) {
            FUN_0069fd60();
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad8420
extern INSTNUGCUTSCENE *g_unk00ad8420;
// GLOBAL: LEGOINDY 0x00ad8540
extern numtx_s g_unk00ad8540;

// FUNCTION: LEGOINDY 0x006a5f30
struct instnugcutscene_s *FUN_006a5f30(void *asset, i32 a, i32 b, char *name, VARIPTR *buffer, i32 c, i32 d) {
    CUT_SCENE_LOAD *scene = (CUT_SCENE_LOAD *)asset;
    INSTNUGCUTSCENE *instance = NULL;
    if (scene != NULL) {
        if (buffer != NULL) {
            buffer->addr = (buffer->addr + 15) & ~15;
            instance = (INSTNUGCUTSCENE *)buffer->void_ptr;
            buffer->addr += sizeof(INSTNUGCUTSCENE);
        } else {
            instance = (INSTNUGCUTSCENE *)g_Unk00ad84d4->Alloc(sizeof(INSTNUGCUTSCENE), 1, CUT_SOURCE_FILE, 0x3af);
            instance->flags_8c_bit_14 = 1;
        }
        if (instance == NULL) {
            NuMtxSetIdentity(&g_unk00ad8540);
            return NULL;
        }
        memset(instance, 0, sizeof(INSTNUGCUTSCENE));
        if (buffer == NULL) {
            instance->flags_8c_bit_14 = 1;
        }
        instance->scene_owner = (nugscn_s *)a;
        instance->alpha = 1.0f;
        instance->extra_scene_owner = (CUT_LOAD_TRIGGER_OWNER *)b;
        instance->flags_8c_bit_13 = d;
        instance->stream_index = 0;
        if (scene->version >= 2 && (scene->flags & 1)) {
            instance->stream_buffer_0 = scene->stream_buffer_0;
            instance->stream_buffer_1 = scene->stream_buffer_1;
            instance->pending_stream.void_ptr = scene->stream_buffer_1;
            instance->active_stream_buffer = 0;
            instance->stream_index = 0;
        }
        if (scene->version >= 2 && (scene->flags & 9)) {
            instance->flags_88_bit_29 = 1;
        } else {
            instance->flags_88_bit_29 = 0;
        }
        FUN_006a5e00(name, buffer, instance, scene, (nugscn_s *)a, (CUT_LOAD_TRIGGER_OWNER *)b, NULL);
        if (c != 0) {
            INSTNUGCUTSCENE *head = g_unk00ad8420;
            instance->next = head;
            if (head != NULL) {
                head->previous = instance;
            }
            g_unk00ad8420 = instance;
        } else {
            INSTNUGCUTSCENE *head = (INSTNUGCUTSCENE *)g_unk00ad8484;
            instance->next = head;
            if (head != NULL) {
                head->previous = instance;
            }
            g_unk00ad8484 = (Unk006a05b0Node *)instance;
        }
        if (buffer != NULL) {
            instance->allocation_size = buffer->addr - (u32)instance;
        }
    }
    NuMtxSetIdentity(&g_unk00ad8540);
    return instance;
}

// FUNCTION: LEGOINDY 0x006a60c0
void instNuGCutSceneStop(instnugcutscene_s *owner_) {
    InstCutView *owner = (InstCutView *)owner_;
    InstCutView *instance = owner;
    instance->flags_88 &= ~0x1006U;
    if (instance->character_instance != 0) {
        CutSceneReleaseInstanceCharacters(instance);
    }
    if (instance->camera_instance != 0 && instance->camera_instance->camera_index >= 0) {
        CutSceneCameraCTRL = 0;
    }
}

void instNuGCutSceneStart(INSTNUGCUTSCENE *);

struct Unk6a6100Hdr {
    char pad0[9];
    char f9;
};

struct Unk6a6100 {
    char pad0[0x58];
    i32 f58;
    i32 f5c;
    char pad1[0x88 - 0x60];
    u32 f88;
    u32 f8c;
    f32 f90;
    f32 f94;
    f32 f98;
    Unk6a6100Hdr *f9c;
    i32 fa0;
    i32 fa4;
    i32 fa8;
    i32 fac;
    i32 fb0;
    i32 fb4;
};

// FUNCTION: LEGOINDY 0x006a6100
void Unk_006a6100(Unk6a6100 *p) {
    if (p) {
        p->f88 &= 0xffffeff8;
        p->f8c &= 0xffffefbf;
        p->f90 = 1.0f;
        p->f94 = 1.0f;
        p->fb0 = 0;
        p->fb4 = 0;
        if (p->f98 < 0.0f) {
            p->f98 = -p->f98;
        }
        p->f58 = p->f5c;
        if (p->fa0) {
            FUN_006a2880((INSTNUGCUTSCENE *)p);
        }
        if (p->fa8) {
            CutSceneLocatorSysReset((INSTNUGCUTSCENE *)p);
        }
        if (p->fac) {
            CutSceneTriggerSysReset((TfInstance *)p);
        }
        if (p->fa4 && g_cutsceneCallback_ad84f4) {
            g_cutsceneCallback_ad84f4(p);
        }
        Unk6a6100Hdr *h = p->f9c;
        if (h && h->f9 >= 0) {
            g_Unk00ad84a5 = 0;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void CutCameraSysStart(CUT_LOAD_CAMERA_INSTANCE *state, CUT_LOAD_CAMERA_SYSTEM *system) {
    u32 i;
    state->state_index = 0;
    state->camera_index = system->starting_camera;
    state->next_target_index = 0;
    for (i = 0; i < (u32)system->count; ++i) {
        CUT_LOAD_CAMERA_STATE *camera_state = &state->states[i];
        camera_state->flags &= ~2;
        camera_state->event_index = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void CutTriggerSysStart(INSTNUGCUTSCENE *instance) {
    CUT_LOAD_TRIGGER_INSTANCE *states = instance->trigger_instance;
    CUT_LOAD_TRIGGER_SYSTEM *system = instance->scene->trigger_system;
    i32 i;
    for (i = 0; i < system->count; ++i) {
        states->states[i].state_index = 0;
    }
}

// FUNCTION: LEGOINDY 0x006a61d0
void instNuGCutSceneStart(INSTNUGCUTSCENE *instance) {
    instance->current_frame = 1.0f;
    instance->render_frame = 1.0f;
    instance->flags_8c &= ~0x1000;
    instance->flags_88 = (instance->flags_88 & ~0x1001U) | 2;
    if (instance->rate < 0.0f) {
        instance->rate = -instance->rate;
    }
    if (instance->camera_instance != NULL) {
        CutCameraSysStart(instance->camera_instance, instance->scene->camera_system);
    }
    if (instance->rigid_instance != NULL) {
        CutSceneRigidSysStart(instance->rigid_instance, instance->scene->rigid_system);
    }
    if (instance->locator_instance != NULL) {
        CutSceneLocatorSysStart((Unk006a16b0 *)instance->scene->locator_system, (Unk006a16b0Out *)instance->locator_instance);
    }
    if (instance->trigger_instance != NULL) {
        CutTriggerSysStart(instance);
    }
    if (instance->skip_countdown != 0 && instance->stream_index == 0) {
        instance->flags_88 |= 0x40000000;
        instance->flags_8c = (instance->flags_8c & ~5U) | 0xa;
    }
}

// FUNCTION: LEGOINDY 0x006a62e0
void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward) {
    if ((instance->flags_88 & 2) != 0) {
        if (forward != 0) {
            if (instance->rate < 0.0f) {
                instance->rate = -instance->rate;
            }
        } else if (instance->rate > 0.0f) {
            instance->rate = -instance->rate;
        }
    } else if ((instance->flags_88 & 0x1000) != 0) {
        if (forward == 0) {
            instance->flags_88 = (instance->flags_88 & ~0x1000) | 2;
            instance->current_frame = (f32)(instance->scene->duration - 1.0);
            if (instance->rate > 0.0f) {
                instance->rate = -instance->rate;
            }
        }
    } else if (forward != 0) {
        if (instance->rate < 0.0f) {
            instance->rate = -instance->rate;
        }
        instNuGCutSceneStart(instance);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuGCutSceneUpdateMtx(INSTNUGCUTSCENE *instance, NUMTX *matrix) {
    CUT_SCENE_LOAD *scene = instance->scene;
    if (scene->bounds != NULL) {
        instance->center.x = (f32)((scene->bounds->max.x + scene->bounds->min.x) * 0.5);
        instance->center.y = (f32)((scene->bounds->max.y + scene->bounds->min.y) * 0.5);
        instance->center.z = (f32)((scene->bounds->max.z + scene->bounds->min.z) * 0.5);
    } else {
        instance->center.x = 0.0f;
        instance->center.y = 0.0f;
        instance->center.z = 0.0f;
    }
    if (matrix != NULL) {
        NuVecMtxTransform(&instance->center, &instance->center, matrix);
    }
}

// FUNCTION: LEGOINDY 0x006a6390
void instNuGCutSceneSetTranslation(INSTNUGCUTSCENE *instance, nuvec_s *translation) {
    instance->flags_88 |= 0x80;
    NuMtxSetTranslation(&instance->matrix, translation);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

// FUNCTION: LEGOINDY 0x006a63c0
void instNuGCutSceneTranslate(INSTNUGCUTSCENE *instance, nuvec_s *translation) {
    if ((instance->flags_88 & 0x80) == 0) {
        instance->flags_88 |= 0x80;
        NuMtxSetIdentity(&instance->matrix);
    }
    NuMtxTranslate(&instance->matrix, translation);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

// FUNCTION: LEGOINDY 0x006a6410
void instNuGCutSceneSetMtx(INSTNUGCUTSCENE *instance, NUMTX *mtx) {
    instance->flags_88 |= 0x80;
    instance->matrix = *mtx;
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}

// FUNCTION: LEGOINDY 0x006a6440
void instNuGCutSceneRotateY(INSTNUGCUTSCENE *instance, i32 angle) {
    instance->flags_88 |= 0x80;
    NuMtxRotateY(&instance->matrix, angle);
    NuGCutSceneUpdateMtx(instance, &instance->matrix);
}
struct CsNode;

struct CsNode {
    CsNode *next;
    i32 type;

    union {
        char *name;
        i8 bytes[2];
        i32 param;
    } a;

    union {
        char *name;
        i32 value;
        CsNode *block;
    } b;

    CsNode *c;
    CsNode *d;
};

struct CsSet {
    char pad0[0x18];
    i8 params[32];
};

struct CsAppCommand {
    char *name;
    void (*fn)(char *);
};

struct CsInstance {
    char pad0[0x58];
    void *scene;
    char pad5c[0x88 - 0x5c];

    union {
        u32 flags_88;

        struct {
            u32 flags_88_low : 13;
            i32 repeat_count : 5;
        };
    };

    char pad8c[0xb0 - 0x8c];
    CsInstance *chained_instance;
};

struct CsSpecialInst {
    char pad0[0x44];
    u32 flags;
};

struct CsSpecial {
    char pad0[0x40];
    CsSpecialInst *instance;
};

struct CsHandle {
    void *scene;
    CsSpecial *special;
    void *display_special;
};

// GLOBAL: LEGOINDY 0x00ad852c
extern CsAppCommand *g_unk00ad852c;

void instNuGCutScenePlay(INSTNUGCUTSCENE *instance, i32 forward);
// GLOBAL: LEGOINDY 0x00970654
extern i32 g_Unk00970654;
// GLOBAL: LEGOINDY 0x00ad84c8
extern volatile INSTNUGCUTSCENE *g_Unk00ad84c8;
// GLOBAL: LEGOINDY 0x00ad851c
extern i32 g_unk00ad851c;

i32 instNuGCutSceneSwapBuffers(void *instance, i32 force);

char *NuStrStr(char *haystack, const char *needle);

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_0069fd90(...) {
}

void copyAnims(void *target, void *source);

void CutSceneSwapStreamAsset(void *instance);

// Queues the other stream buffer for loading; inlined in the original.
// Not paired with a LIJ1 address: the functions here need it.
static inline i32 instNuGCutSceneSwapBuffers(INSTNUGCUTSCENE *instance, i32 force) {
    if ((instance->flags_8c & 0x80) != 0 && force == 0) {
        Unk_0069fd90(instance->scene->filename);
        return 0;
    }
    if (instance->pending_stream.void_ptr != 0) {
        Unk_0069fd90(instance->scene->filename);
        return 0;
    }
    if ((instance->flags_88 & 0x10000000) != 0) {
        instance->flags_88 &= ~0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_1;
    } else {
        instance->flags_88 |= 0x10000000;
        instance->pending_stream.void_ptr = instance->stream_buffer_0;
    }
    Unk_0069fd90(instance->scene->filename);
    return 1;
}

// FUNCTION: LEGOINDY 0x006a6470
void instNuGCutSceneServiceLoad(void) {
    char path[256];
    char extension[8];
    char *dot;
    i32 tens;
    i32 units;
    VARIPTR buffer;
    VARIPTR buffer_end;
    INSTNUGCUTSCENE *instance;
    CUT_SCENE_LOAD *stream;

    if (g_Unk00ad84c8 == 0 || g_unk00ad851c != 0 || g_Unk00ad84c8->scene == 0) {
        return;
    }
    NuStrCpy(path, g_Unk00ad84c8->scene->filename);
    dot = NuStrStr(path, ".");
    NuStrCpy(extension, dot);
    tens = (g_Unk00ad84c8->stream_index + 1) / 10;
    units = (g_Unk00ad84c8->stream_index + 1) % 10;
    if (tens != 0) {
        *dot++ = (char)('0' + tens);
    }
    *dot++ = (char)('0' + units);
    NuStrCpy(dot, extension);
    instance = (INSTNUGCUTSCENE *)g_Unk00ad84c8;
    buffer = const_cast<VARIPTR &>(instance->pending_stream);
    instance->pending_stream.void_ptr = 0;
    if (buffer.void_ptr == 0) {
        return;
    }
    g_Unk00ad84c8->flags_8c = g_Unk00ad84c8->flags_8c | 0x80;
    buffer_end.addr = buffer.addr + g_Unk00ad84c8->scene->stream_buffer_size;
    FUN_0069fd80(path, buffer.void_ptr);
    Unk_0069fd90(path);
    FUN_006a59e0(path, &buffer, &buffer_end, 1);
    Unk_0069fd90(path);
    g_Unk00ad84c8->flags_88 = g_Unk00ad84c8->flags_88 | 0x8000000;
    if (g_Unk00ad84c8->stream_index == 0 && (g_Unk00ad84c8->scene->flags & 8) != 0) {
        instNuGCutSceneSwapBuffers((void *)g_Unk00ad84c8, 1);
        stream = (CUT_SCENE_LOAD *)g_Unk00ad84c8->scene->stream_buffer_1;
        if (g_unk00970654 < 2) {
            copyAnims(g_Unk00ad84c8->scene, stream);
        } else {
            g_Unk00ad84c8->flags_88 = g_Unk00ad84c8->flags_88 | 0x10000000;
            CutSceneSwapStreamAsset((INSTNUGCUTSCENE *)g_Unk00ad84c8);
        }
        g_Unk00ad84c8->scene->flags &= ~8;
        g_Unk00ad84c8->flags_88 = g_Unk00ad84c8->flags_88 & ~0x8000000;
        g_Unk00ad84c8->stream_index = 1;
    }
    g_Unk00ad84c8->flags_8c = g_Unk00ad84c8->flags_8c & ~0x80;
    g_Unk00ad84c8 = 0;
}

// FUNCTION: LEGOINDY 0x006a66f0
static void Unk_006a66f0(INSTNUGCUTSCENE *instance, f32 elapsed) {
    if (instance->stream_index == instance->saved_scene->last_stream) {
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    }
    instance->current_frame -= instance->rate * elapsed;
    if (g_Unk00ad84c8 != 0) {
        return;
    }
    if (instance->stream_index == instance->saved_scene->last_stream - 1) {
        instNuGCutSceneSwapBuffers(instance, 0);
        if (g_Unk00970654 < 2) {
            copyAnims(instance->scene, instance->stream_buffers[instance->active_stream_buffer & 1]);
        } else {
            CutSceneSwapStreamAsset(instance);
        }
        instance->stream_index = instance->scene->last_stream;
        instNuGCutSceneStart(instance);
        instance->current_frame = (f32)(instance->scene->duration - 1.0);
    } else {
        instance->stream_index = (u8)(instance->scene->last_stream - 1);
        if ((instance->flags_88 & 0x10000000) != 0) {
            instance->pending_stream.void_ptr = instance->stream_buffer_0;
        } else {
            instance->pending_stream.void_ptr = instance->stream_buffer_1;
        }
        g_Unk00ad84c8 = instance;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_KeepUnk_006a66f0(INSTNUGCUTSCENE *p, f32 dt) {
    Unk_006a66f0(p, dt);
}

namespace CutGlobal {
    extern "C" f32 NuFsign(f32 value);
}

void NuMtxToQuat(NUMTX *m, NUQUAT *out);

void NuQuatSlerp(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t);

void NuQuatToMtx(NUQUAT *quat, NUMTX *out);

int NuAnimNumNodes(void *animation);
struct Unk0072d640Anim;

void FUN_00703650(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);
// GLOBAL: LEGOINDY 0x00ad83e0
extern numtx_s g_unk00ad83e0;
// GLOBAL: LEGOINDY 0x00ad8460
extern nuvec_s g_unk00ad8460;
// GLOBAL: LEGOINDY 0x00ad84a4
extern u8 g_unk00ad84a4;
// GLOBAL: LEGOINDY 0x00ad84a5
extern u8 g_unk00ad84a5;
// GLOBAL: LEGOINDY 0x00ad84a6
extern u8 g_unk00ad84a6;
// GLOBAL: LEGOINDY 0x00ad84a8
extern i32 g_unk00ad84a8;
// GLOBAL: LEGOINDY 0x00ad84ac
extern f32 g_unk00ad84ac;
// GLOBAL: LEGOINDY 0x00ad84b0
extern f32 g_unk00ad84b0;
// GLOBAL: LEGOINDY 0x00ad84b8
extern f32 g_unk00ad84b8;
// GLOBAL: LEGOINDY 0x00ad84bc
extern i32 g_unk00ad84bc;

// FUNCTION: LEGOINDY 0x006a6860
void FUN_006a6860(INSTNUGCUTSCENE *instance, f32 frame) {
    CUT_LOAD_CAMERA_INSTANCE *state = instance->camera_instance;
    CUT_LOAD_CAMERA_SYSTEM *system = instance->scene->camera_system;
    CUT_LOAD_CAMERA *camera;
    u8 value;
    u8 focus_value;
    i32 index;

    g_unk00ad84ac = 0.0f;
    g_unk00ad84b0 = 0.0f;
    g_unk00ad84a6 = 0;
    g_unk00ad84b8 = 0.0f;
    if ((instance->scene->version & 0xff) >= 5 && system->focus_state_animation != NULL &&
        StateAnimEvaluate((TfAnim *)system->focus_state_animation, &state->focus_state_index, &focus_value, frame) != 0) {
        if (focus_value != 0xff) {
            state->focus_index = (i8)instance->scene->focus_indices[focus_value];
        } else {
            state->focus_index = -1;
        }
    }
    if (system->state_animation != NULL) {
        if (StateAnimEvaluate((TfAnim *)system->state_animation, &state->state_index, &value, frame) != 0) {
            state->camera_index = (i8)value;
            instance->flags_8c |= 0x1000;
            g_unk00ad84bc = 1;
        }
        if (state->state_index < system->state_animation->count) {
            f32 lead = (u8)system->target_camera_map[10];
            if (lead < 0.0f) {
                lead = 1.0f;
            }
            if (system->state_animation->times[state->state_index] - frame < lead &&
                system->state_animation->values[state->state_index] != state->camera_index) {
                f32 render_frame = system->state_animation->times[state->state_index] - lead;
                instance->render_frame = render_frame;
                if ((instance->flags_88 & 0x40000) != 0) {
                    instance->render_frame = instance->scene->duration - render_frame;
                }
                if (instance->render_frame < 1.0f) {
                    instance->render_frame = 1.0f;
                }
            }
        }
    }
    while (state->next_target_index < state->target_count && frame >= state->targets[state->next_target_index].start_frame) {
        CUT_LOAD_CAMERA_STATE *started = &state->states[system->target_camera_map[state->targets[state->next_target_index].target_index]];
        started->flags |= 2;
        started->event_index = state->next_target_index;
        ++state->next_target_index;
    }
    while (state->next_target_index > 0 && frame < state->targets[state->next_target_index - 1].start_frame) {
        --state->next_target_index;
        CUT_LOAD_CAMERA_STATE *rewound = &state->states[system->target_camera_map[state->targets[state->next_target_index].target_index]];
        rewound->flags |= 2;
        rewound->event_index = state->next_target_index;
    }
    if (state->camera_index >= 0) {
        g_unk00ad84a5 = 1;
        g_unk00ad84a8 = 2;
    } else {
        g_unk00ad84a5 = 0;
    }
    if (state->camera_index < 0) {
        return;
    }
    index = state->camera_index;
    if ((u32)index >= (u32)system->count) {
        FUN_0069fd60();
    }
    camera = &system->cameras[index];
    CUT_LOAD_CAMERA_STATE *camera_state = &state->states[index];
    g_unk00ad84ac = (f32)(camera->focal_length * (f64)1.3f);
    g_unk00ad84b8 = camera->f_stop;
    if ((camera->flags & 1) == 0 || camera->animation_node >= NuAnimNumNodes(system->animation)) {
        g_unk00ad83e0 = *(numtx_s *)&camera->matrix;
    } else {
        if ((instance->scene->version & 0xff) >= 5 && system->focus_animation != NULL &&
            (*(u32 *)system->focus_animation & 0xffffff00) == 0x414e4900) {
            f32 *values = NuAnimCurveExtractAllNodeCurves_3(system->focus_animation, camera->animation_node, instance->render_frame, NULL);
            g_unk00ad84b8 = values[2];
            g_unk00ad84ac = (f32)(values[0] * (f64)1.3f);
        }
        if ((*(u32 *)system->animation & 0xffffff00) == 0x414e4900) {
            FUN_00703650((Unk0072d640Anim *)system->animation, camera->animation_node, instance->render_frame, &g_unk00ad83e0);
        } else {
            FUN_0069fd60();
        }
    }
    if ((instance->flags_88 & 0x80) != 0) {
        NuMtxMul(&g_unk00ad83e0, &g_unk00ad83e0, (numtx_s *)&instance->matrix);
    }
    g_unk00ad84a4 = 1;
    if (system->focus_state_animation != NULL) {
        i32 focus_index = state->focus_index;
        if (focus_index >= 0 && instance->scene->locator_system != NULL) {
            CUT_LOAD_LOCATOR *locator = &instance->scene->locator_system->locators[focus_index];
            if (locator->animation != NULL) {
                NUMTX focus_matrix;
                NuGCutLocatorCalcMtx(locator, frame, &focus_matrix, NULL);
                if ((locator->flags & CUTLOC_PIVOT) != 0) {
                    NuMtxPreTranslate((numtx_s *)&focus_matrix, (nuvec_s *)&locator->pivot);
                }
                if ((instance->flags_88 & 0x80) != 0) {
                    NuMtxMul((numtx_s *)&focus_matrix, (numtx_s *)&focus_matrix, (numtx_s *)&instance->matrix);
                }
                NuMtxGetTranslation((numtx_s *)&focus_matrix, &g_unk00ad8460);
                g_unk00ad84a6 = 1;
            }
        }
    }
    if (!g_unk00ad84a6) {
        g_unk00ad84b8 = 0.0f;
    }
    if ((camera_state->flags & 2) == 0) {
        return;
    }
    CUT_LOAD_CAMERA_TARGET *target = &state->targets[camera_state->event_index];
    f32 duration = NuFabs(target->duration);
    i32 reverse = CutGlobal::NuFsign(target->duration) < 0.0f;
    if (reverse && frame >= target->start_frame + duration) {
        camera_state->flags &= ~2;
        return;
    }
    NUVEC translation = *(NUVEC *)&g_unk00ad83e0.m30;
    NUMTX look_at = *(NUMTX *)&g_unk00ad83e0;
    NuMtxLookAtZ((numtx_s *)&look_at, (nuvec_s *)target->target);
    f32 blend;
    if (duration > 0.01f) {
        blend = (frame - target->start_frame) / duration;
        if (blend > 1.0f) {
            reverse = 1;
        } else if (blend < 0.0f) {
            reverse = 0;
        }
    } else {
        blend = 1.0f;
    }
    if (reverse) {
        blend = 1.0f - blend;
    }
    NUQUAT target_rotation;
    NUQUAT camera_rotation;
    NUQUAT blended_rotation;
    NuMtxToQuat(&look_at, &target_rotation);
    NuMtxToQuat((NUMTX *)&g_unk00ad83e0, &camera_rotation);
    NuQuatSlerp(&blended_rotation, &camera_rotation, &target_rotation, blend);
    NuQuatToMtx(&blended_rotation, (NUMTX *)&g_unk00ad83e0);
    *(NUVEC *)&g_unk00ad83e0.m30 = translation;
}

struct CutNUMTL {
    char pad0[0x74];
    i16 texture_id; // 0x74
    char pad76[0xa];
    f32 delta_u; // 0x80
    f32 delta_v; // 0x84
};

typedef struct CutNUMTL NUMTL;

typedef struct nuhgobj_texture_anim_s { // size 0x20
    char *name;                         // 0x00
    u32 unknown_04;                     // 0x04
    i16 *frames;                        // 0x08
    i16 frame_count;                    // 0x0c
    i16 unknown_0e;                     // 0x0e
    NUMTL *material;                    // 0x10
    u8 unknown_14[12];                  // 0x14
} CUT_HGOBJ_TEXTURE_ANIM;

struct NUHGOBJ_EVAL {
    u8 unknown_0[0xc];                // 0x00
    NUMTL **materials;                // 0x0c
    u8 unknown_10[0x64 - 0x10];       // 0x10
    CUT_HGOBJ_TEXTURE_ANIM *textures; // 0x64
};

void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);

void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOINDY 0x006a6e30
static void CutSceneLocatorLookAtUpdate(CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent,
                                        INSTNUGCUTSCENE *owner) {
    CUT_LOOKAT_STATE *state;
    NUHGOBJ_EVAL *hierarchy;
    NUMTL *eye_material;
    CUT_LOAD_CHARACTER *character;
    CUT_LOAD_CHARACTER_INSTANCE *character_instance;
    NUMTL *material;
    NUMTX character_matrix;
    NUMTX joint_offset;
    NUMTX joint_world;
    NUMTX inverse;
    NUMTX matrices[256];
    NUVEC4 direction;
    NUVEC4 local_direction;
    f32 *values;
    NUVEC4 position;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 amount;
    f32 limit;
    f32 dx;
    f32 dy;
    i32 visible;
    i32 first;
    i32 second;
    i32 minimum_frame = 0;
    i32 selected_frame;
    u32 animation_index;
    f32 animation_rate;
    f32 blend;
    f32 start;
    i32 layers;
    if ((locator->animation->prefix.header.magic & 0xffffff00) != 0x414e4900) {
        return;
    }
    state = (CUT_LOOKAT_STATE *)instance->effect.index;
    instGetLookAtLocatorInfo((LkInstance *)owner, (LkState *)state);
    if (state->character == 0 || state->hierarchy == NULL) {
        return;
    }
    hierarchy = state->hierarchy;
    values = NuGCutLocatorCalcMtx(locator, frame, matrices, NULL);
    if ((locator->flags & CUTLOC_PIVOT) != 0) {
        NuMtxPreTranslate(matrices, &locator->pivot);
    }
    if (parent != NULL) {
        NuMtxMul(matrices, matrices, parent);
    }
    position.x = matrices[0].m30;
    position.y = matrices[0].m31;
    position.z = matrices[0].m32;
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    first = values[3] < 0.0f ? (i32)((f64)values[3] - 0.5) : (i32)((f64)values[3] + 0.5);
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds half away from zero.
    second = values[4] < 0.0f ? (i32)((f64)values[4] - 0.5) : (i32)((f64)values[4] + 0.5);
    if (state->secondary_material != 0) {
        if (first != 0) {
            character = &owner->scene->character_system->characters[state->character - 1];
            character_instance = &owner->character_instance->characters[state->character - 1];
            NuGCutCharAnimProcess(character, character_instance->frame_a, &character_matrix, &visible, &animation_index, &animation_rate,
                                  &blend, &start, &layers);
            if (visible == 0) {
                return;
            }
            NuHGobjEvalAnim2(hierarchy, character->face_animation, character_instance->frame_a, 0, NULL, matrices);
            CutGetJointOverrideMatrix((HgObjView *)hierarchy, state->joint - 1, &joint_offset);
            NuMtxMulVU0(&joint_world, &joint_offset, &matrices[state->joint - 1]);
            NuMtxMulVU0(&joint_world, &joint_world, &character_matrix);
            direction.x = joint_world.m30 - position.x;
            direction.y = joint_world.m31 - position.y;
            direction.z = joint_world.m32 - position.z;
            direction.w = 0.0f;
            NuMtxTranspose(&inverse, &joint_world);
            NuVec4MtxRotateVU0(&local_direction, &direction, &inverse);
            NuVecNorm((NUVEC *)&local_direction, (NUVEC *)&local_direction);
            if ((f64)local_direction.z > 0.10000000149011612) {
                x = local_direction.x * 0.5;
                y = local_direction.y * 0.5;
            } else {
                y = 0.0f;
                x = 0.0f;
            }
        }
        eye_material = hierarchy->materials[state->secondary_material - 1];
        if ((f64)x > 0.23999999463558197) {
            x = 0.24f;
        }
        if ((f64)x < -0.23999999463558197) {
            x = -0.24f;
        }
        do {
            union {
                f32 value;
                u32 bits;
            } storage;

            u32 bits;
            storage.value = x;
            bits = storage.bits;
            bits &= 0x7fffffff;
            storage.bits = bits;
            amount = storage.value;
        } while (0);
        selected_frame = (i32)(((f64)amount / -0.23999999463558197) * 8192.0);
        limit = (f32)(((f64)NuSinApprox(0x4000 - selected_frame) - 0.699999988079071) * 0.18000000715255737 / 0.30000001192092896);
        if (y > limit) {
            y = limit;
        }
        if (y < -limit) {
            y = -limit;
        }
        dx = (f32)(((f64)x - eye_material->delta_u) * 0.125);
        eye_material->delta_u += dx;
        dy = (f32)((-(f64)y - eye_material->delta_v) * 0.125);
        eye_material->delta_v += dy;
        if (eye_material->delta_v < -0.15f) {
            minimum_frame = 1;
        }
    }
    if (state->texture == 0) {
        return;
    }
    if (second != 0) {
        state->blend = owner->elapsed * 30.0 + state->blend;
        if (state->blend > 3.0f) {
            state->blend = 3.0f;
        }
    } else {
        state->blend = state->blend - owner->elapsed * 10.0;
        if (state->blend < 0.0f) {
            state->blend = 0.0f;
        }
    }
    // NOLINTNEXTLINE(bugprone-incorrect-roundings): rounds the blend to the
    // nearest frame.
    selected_frame = (i32)((f64)state->blend + 0.5);
    if (selected_frame < minimum_frame) {
        selected_frame = minimum_frame;
    }
    material = hierarchy->materials[state->material - 1];
    if (selected_frame < hierarchy->textures[state->texture - 1].frame_count) {
        material->texture_id = hierarchy->textures[state->texture - 1].frames[selected_frame];
        NuMtlUpdate((numtl_s *)material);
    }
}

// FUNCTION: LEGOINDY 0x006a7320
CUT_SCENE_LOAD *RelocateCutScene(CUT_SCENE_LOAD *source, VARIPTR *buffer) {
    CUT_SCENE_LOAD *scene;
    i32 delta;
    buffer->addr = (buffer->addr + 3) & ~3;
    scene = (CUT_SCENE_LOAD *)buffer->void_ptr;
    delta = (i32)scene - (i32)source;
    if (delta != 0) {
        source->string_delta = delta;
        source->relocation_delta = delta;
        NuMemCpy(scene, source, source->loaded_size);
        NuGCutSceneFixPtrs((CutSceneFixView *)scene, delta, 1);
    }
    buffer->addr += scene->loaded_size;
    return scene;
}

// FUNCTION: LEGOINDY 0x006a7370
void CutScriptExecute(CsNode *node, void *scene, CsSet *set) {
    CsInstance *instance;
    CsInstance *chain;
    CsHandle special;
    CsAppCommand *command;
    i32 count;
    i32 done;
    for (; node != NULL; node = node->next) {
        done = 0;
        switch (node->type) {
            case 0:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    instNuGCutSceneStart((INSTNUGCUTSCENE *)instance);
                    done = 1;
                }
                FUN_0069fd80(node->a.name);
                break;
            case 1:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    instNuGCutScenePlay((INSTNUGCUTSCENE *)instance, node->b.value);
                    done = 1;
                }
                if (node->b.value != 0) {
                    FUN_0069fd80(node->a.name);
                } else {
                    FUN_0069fd80(node->a.name);
                }
                break;
            case 2:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                chain = (CsInstance *)instNuGCutSceneFindActive(node->b.name);
                if (instance != NULL && chain != NULL) {
                    if (instance->scene == NULL) {
                        FUN_0069fd60();
                    }
                    instance->chained_instance = chain;
                    done = 1;
                }
                FUN_0069fd80(node->a.name, node->b.name);
                break;
            case 3:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    count = node->b.value;
                    if (count > 31) {
                        FUN_0069fd80(count);
                        count = 31;
                    }
                    instance->repeat_count = count;
                    done = 1;
                }
                FUN_0069fd80(node->a.name, node->b.value);
                break;
            case 4:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    Unk_006a6100((Unk6a6100 *)instance);
                    done = 1;
                }
                FUN_0069fd80(node->a.name);
                break;
            case 5:
                if (set != NULL) {
                    SetUnk006ce710Flag((Unk006a5750 *)set, node->b.name, (i8)node->a.bytes[0], (i8)node->a.bytes[1]);
                    done = 1;
                }
                if (node->a.bytes[1] != 0) {
                    FUN_0069fd80((char *)((i8)node->a.bytes[0]), node->b.name);
                } else {
                    FUN_0069fd80((char *)((i8)node->a.bytes[0]), node->b.name);
                }
                break;
            case 6:
                if (set != NULL) {
                    ResetUnk006ce710Entry((Unk006a5750 *)set, node->a.name);
                    done = 1;
                }
                FUN_0069fd80(node->a.name);
                break;
            case 7:
                if (scene != NULL && NuSpecialFind(scene, (RfHandle *)&special, node->b.name, 1) != 0) {
                    if (node->a.bytes[0] != 0) {
                        special.special->instance->flags |= 1;
                    } else {
                        special.special->instance->flags &= ~1;
                    }
                    done = 1;
                }
                FUN_0069fd80(node->b.name);
                break;
            case 8:
                if (node->a.param < 32 && set->params[node->a.param] == node->b.value) {
                    FUN_0069fd80((char *)(node->a.param), node->b.value);
                    CutScriptExecute(node->c, scene, set);
                } else {
                    FUN_0069fd80((char *)(node->a.param), node->b.value);
                    CutScriptExecute(node->d, scene, set);
                }
                break;
            case 9:
                if (node->a.param < 32) {
                    set->params[node->a.param] = (i8)node->b.value;
                    done = 1;
                }
                FUN_0069fd80((char *)(node->a.param), node->b.value);
                break;
            case 10:
                if (CutTriggerIsPulled((Unk006a57c0 *)set, node->a.name) != 0) {
                    FUN_0069fd80(node->a.name);
                    CutScriptExecute(node->b.block, scene, set);
                } else {
                    FUN_0069fd80(node->a.name);
                    CutScriptExecute(node->c, scene, set);
                }
                break;
            case 11:
                CutTriggerEnable((Unk006a57c0 *)set, node->a.name);
                FUN_0069fd80(node->a.name);
                continue;
            case 12:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    instance->flags_88 |= 4;
                    done = 1;
                }
                FUN_0069fd80(node->a.name);
                break;
            case 13:
                instance = (CsInstance *)instNuGCutSceneFindActive(node->a.name);
                if (instance != NULL) {
                    instance->flags_88 &= ~4;
                    done = 1;
                }
                FUN_0069fd80(node->a.name);
                break;
            case 14:
                command = g_unk00ad852c;
                FUN_0069fd80(command->name);
                for (; command != NULL && command->name != NULL; ++command) {
                    if (NuStrICmp(node->a.name, command->name) == 0) {
                        if (command->fn != NULL) {
                            command->fn(node->b.name);
                            done = 1;
                        }
                        break;
                    }
                }
                if (done) {
                    continue;
                }
                break;
        }
        if (done == 0) {
            FUN_0069fd80();
        }
    }
}

int NuStrNICmp(const char *a, const char *b, int n);

// FUNCTION: LEGOINDY 0x006a7730
i32 CutScriptRun(CUT_SCRIPT *scripts, char *name, NUGSCN *scene, CUT_TRIGGER_SET *set) {
    CsAppCommand *command = g_unk00ad852c;
    if (NuStrNICmp(name, "Fn", 2) == 0) {
        for (; command != NULL && command->name != NULL; command++) {
            if (NuStrICmp(name + 2, command->name) == 0) {
                Unk_0069fd80(name);
                if (command->fn != NULL) {
                    command->fn(0);
                }
                return 0;
            }
        }
        return 0;
    }
    for (CUT_SCRIPT *script = scripts; script != NULL; script = script->next) {
        if (NuStrICmp(script->name, name) == 0) {
            Unk_0069fd80(name);
            CutScriptExecute((CsNode *)script->nodes, scene, (CsSet *)set);
            return 0;
        }
    }
    Unk_0069fd80(name);
    return 0;
}

// FUNCTION: LEGOINDY 0x006a77f0
void CutTriggerFire(CUT_TRIGGER_SET *set, CUT_TRIGGER_ENTRY *entry, CUT_TRIGGER_STATE *state, i32 on) {
    char buf[32];
    if (on) {
        FUN_0069fd80(entry->name, entry->name);
        state->pulled |= 1;
        CutScriptRun(set->scripts, entry->name, set->scene, set);
    } else {
        sprintf(buf, "reset_%s", entry->name);
        FUN_0069fd80(entry->name, buf);
        state->pulled &= ~1;
        CutScriptRun(set->scripts, buf, set->scene, set);
    }
}

// FUNCTION: LEGOINDY 0x006a7890
void CutTriggerUpdate(NUVEC *pos, f32 radius, i32 include_hidden) {
    for (CUT_TRIGGER_SET *set = g_unk00ad8424; set != NULL; set = set->next) {
        CUT_TRIGGER_FILE *file = set->file;
        NUGSCN *gscene = set->scene;
        if (set->flags & 1) {
            continue;
        }
        for (i32 i = 0; i < file->count; i++) {
            CUT_TRIGGER_ENTRY *entry = &file->entries[i];
            CUT_TRIGGER_STATE *state = &set->states[i];
            i32 inside = 0;
            if (state->state == 0xff && (!(state->pulled & 1) || (entry->flags & 4))) {
                switch (entry->kind) {
                    case 0:
                        inside = 1;
                        break;
                    case 1:
                        if ((entry->flags & 8) && include_hidden == 0 && !(state->pulled & 1)) {
                            break;
                        }
                        if (entry->scene_instance >= 0) {
                            nuinstance_s *instance = &gscene->instances[entry->scene_instance];
                            if (!(instance->flags & 1)) {
                                break;
                            }
                            if (instance->animation != NULL) {
                                inside = CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius);
                            } else {
                                inside = CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius);
                            }
                        } else {
                            inside = CutTriggerEntryTest(entry, pos, radius);
                        }
                        break;
                }
            }
            if (inside) {
                if (!(state->pulled & 1)) {
                    CutTriggerFire(set, entry, state, 1);
                }
            } else if ((state->pulled & 1) && (entry->flags & 4)) {
                CutTriggerFire(set, entry, state, 0);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006a7a40
i32 CutTriggerHit(NUVEC *pos, f32 radius, i16 amount) {
    for (CUT_TRIGGER_SET *set = g_unk00ad8424; set != NULL; set = set->next) {
        CUT_TRIGGER_FILE *file = set->file;
        NUGSCN *gscene = set->scene;
        if (set->flags & 1) {
            continue;
        }
        for (i32 i = 0; i < file->count; i++) {
            CUT_TRIGGER_ENTRY *entry = &file->entries[i];
            CUT_TRIGGER_STATE *state = &set->states[i];
            if ((state->pulled & 1) || state->state != 0xff) {
                continue;
            }
            switch (entry->kind) {
                case 2:
                    if (entry->scene_instance >= 0) {
                        nuinstance_s *instance = &gscene->instances[entry->scene_instance];
                        if (!(instance->flags & 1)) {
                            break;
                        }
                        if (instance->animation != NULL) {
                            if (CutTriggerEntryTestMtx(entry, &instance->animation->mtx, pos, radius) != 0) {
                                state->count += amount;
                                if (state->count >= entry->threshold) {
                                    CutTriggerFire(set, entry, state, 1);
                                }
                                return 1;
                            }
                        } else if (CutTriggerEntryTestMtx(entry, &instance->mtx, pos, radius) != 0) {
                            state->count += amount;
                            if (state->count >= entry->threshold) {
                                CutTriggerFire(set, entry, state, 1);
                            }
                            return 1;
                        }
                    } else if (CutTriggerEntryTest(entry, pos, radius) != 0) {
                        state->count += amount;
                        if (state->count >= entry->threshold) {
                            CutTriggerFire(set, entry, state, 1);
                        }
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

// from saga-pc nu2api/cutscene_include.cpp (instNuGCutLocatorUpdate)
// FUNCTION: LEGOINDY 0x006a7be0
void FUN_006a7be0(INSTNUGCUTSCENE *owner, CUT_LOAD_LOCATOR_SYSTEM *system, CUT_LOAD_LOCATOR_INSTANCE *instance, CUT_LOAD_LOCATOR *locator,
                  f32 frame, NUMTX *parent, i32 paused) {
    CUT_LOAD_LOCATOR_TYPE *type = &system->types[locator->type_index];
    if ((type->flags & CUTLOCATOR_DEBRIS) != 0) {
        if (paused == 0) {
            CutSceneLocatorDebrisUpdate(locator, system, instance, frame, parent);
        }
    } else if ((type->flags & CUTLOCATOR_FUNCTION) != 0) {
        if (type->function_index != 0xffff) {
            if (CutSceneLocatorFunctions[type->function_index].update != NULL) {
                CutSceneLocatorFunctions[type->function_index].update(owner, system, instance, locator, frame, parent, paused);
            }
        }
    } else if ((type->flags & CUTLOCATOR_VFX) != 0) {
        if (paused == 0) {
            CutSceneLocatorVfxUpdate(system, locator, instance, frame, parent);
        }
    } else if ((type->flags & CUTLOCATOR_SFX) != 0) {
        if (NuCutSceneSFXUpdate != NULL && owner->rate != 0.0f) {
            NuCutSceneSFXUpdate(system, instance, locator, frame, parent, paused);
        }
    } else if ((type->flags & CUTLOCATOR_LOOK_AT) != 0) {
        if (paused == 0) {
            CutSceneLocatorLookAtUpdate(instance, locator, frame, parent, owner);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006a2d10(GCutscene *cs, float t, void *user) {
    GCutsceneFireItemCallback2(cs, t, user);
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006a2d60(GCutscene *cs, float t, void *user) {
    GCutsceneFireItemCallback(cs, t, user);
}
