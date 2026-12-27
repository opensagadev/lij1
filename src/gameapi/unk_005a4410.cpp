// gameapi/unk_005a4410.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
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

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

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

extern void *g_unk00a90314;

// from lb1 gameapi/unk_005a4410.cpp
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name) {
    NuSpecialFind(world->scn140, special, name, 0);
    if (NuSpecialExistsFn(special) != 0) {
        return 1;
    }
    NuSpecialFind((nugscn_s *)g_unk00a90314, special, name, 0);
    return NuSpecialExistsFn(special) != 0;
}

void Unk_InlineUser_005a4410(WORLDINFO_s *world, nuhspecial_s *special, char *name, i32 *out);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern nuhspecial_s g_unk00aaafd8;

extern nuhspecial_s thingsSceneBase;

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 gameapi/unk_005a4410.cpp
static void FUN_005a4460(Unk5a4460Obj *o) {
    nuvec_s min;
    nuvec_s max;
    nuvec_s min2;
    nuvec_s max2;
    f32 a;
    f32 b;
    NuSpecialGetBounds(&o->special, &min, &max);
    if (NuSpecialCompare(&thingsSceneBase, &o->special) != 0) {
        NuSpecialGetBounds(&g_unk00aaafd8, &min2, &max2);
        NuVecAdd(&min, &min, &min2);
        NuVecAdd(&max, &max, &max2);
    }
    a = max.x - min.x;
    b = max.z - min.z;
    if (a > b) {
        o->f94 = a;
    } else {
        o->f94 = b;
    }
    o->f84 |= 8;
    o->f78 = 1.0f;
    o->b8b = 4;
    o->f2d8 = 1.0f;
    o->s8c = 0;
    o->s7c = o->s82;
    o->ba8 = 1;
    o->f9c = o->f94 * 0.5;
    o->f94 = o->f94 * 0.4f;
    o->f98 = 0.0f;
}

void Unk_InlineUser_005a4460(Unk5a4460Obj *o);

void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {
}

i32 GizSpinner_GetMaxGizmos(void *world_ptr);

char *GizSpinner_GetGizmoName(GIZMO *gizmo);

char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output);

i32 GizSpinner_GetNumOutputs(GIZMO *gizmo);

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
extern f32 FRAMETIME;

i32 RotDiff(u16 current, u16 target);

i32 GizSpinner_GetState(SPINNER *spinner);

typedef struct SPINNERSAVE_s {
    f32 anim_pos;  // 0x00
    u16 s7e;       // 0x04
    u8 stored : 1; // 0x06
    u8 b6_1 : 1;
    u8 b6_2 : 1;
    u8 b6_3 : 5;
    u8 pad7;
} SPINNERSAVE;

i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

i32 FUN_005a5a50(SPINNER *spinner, i32 context);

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

i32 GameAnimSet_GetVisibility(GAMEANIMSET_s *set);

i32 FUN_005a5c20(SpinnerAnimObj5a5c20 *p, i32 dir);

i32 GizSpinner_FillRingPoints(SPINNER_s *obj_, nuvec_s *out_, nuvec_s *out2_);

void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end);

void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
    SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress, 0, sizeof(SPINNERPROGRESS));
    }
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
struct BOLT_s;

struct SpinnerDebris {
    i32 effect;
    u8 pad4[0x14 - 4];
};

struct SpinnerDebrisSys {
    u8 pad0[8];
    SpinnerDebris *entries;
};
