// legogame/unk_004af430.cpp: ported from lb1.
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unk4a6580Coll {
    u8 *list;
    u16 pad4;
    u16 count;
};

struct Unk4a6580Coll;

struct LEVEL_PROGRESS_SCRIPT {
    char name[0x10];
    f32 params[4];
};

struct LEVEL_PROGRESS {
    u8 pad0[0x2828];
    LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
};

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

struct Unklb1x_4a8_340Level {
    char pad0[0x62];
    i16 index; // 0x62
    u32 f64;
    char pad68[0xab - 0x68];
    i8 area; // 0xab
    char padac[0x150 - 0xac];
};

struct Unklb1x_4a8_4c0Model;

struct Unklb1x_4a8_4c0Mp4 {
    u8 pad0[0x1a0];
    u8 f1a0;
};

struct Unklb1x_4a8_4c0Model {
    i16 id;
    u8 b2;
    u8 loaded;
    Unklb1x_4a8_4c0Mp4 *p4;
    i32 pad8;
    i32 *anims;
};

// Views of the portal fields of nugscn_s and its display list.
struct Unk4abd70Vec4 {
    f32 x, y, z, w;
};

struct Unk4aa1b0Bounds {
    Unk4abd70Vec4 center;
    Unk4abd70Vec4 extent;
};

struct Unk4aa1b0DisplayList {
    u8 pad0[0x74];
    u32 : 5;
    u32 material_layer_mask : 8;
    u32 : 1;
    u32 center_extent_bounds : 1; // 0x74 bit 14
};

struct Unk4abd70Gscn {
    u8 pad0[0xf4];
    i32 portal_instance_count; // 0xf4
    u8 padf8[0xfc - 0xf8];
    Unk4aa1b0Bounds *portal_boxes; // 0xfc
    u8 pad100[0x110 - 0x100];
    Unk4aa1b0DisplayList *display_list; // 0x110
};

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

#define WRLD ((char *)WORLD)

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

#define WRLD ((char *)WORLD)

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

i32 NuStrICmp(const char *a, const char *b);

const char *HubAreaNames[10] = {"MAINROOM", "EPISODE1", "EPISODE2", "EPISODE3", "EPISODE4",
                                "EPISODE5", "EPISODE6", "JUNKYARD", "BONUS",    "BOUNTY"};

typedef struct AISCRIPT AISCRIPT;

typedef struct AISYS AISYS;

void *Condition_InHubAreaInit(AISYS *system, char *name, AISCRIPT *script) {
    i32 index;
    if (name != NULL) {
        for (index = 0; index < 10; ++index) {
            if (NuStrICmp(name, HubAreaNames[index]) == 0) {
                return (void *)index;
            }
        }
    }
    return (void *)-1;
}

void UpdateDebrisRenderStackPriority(void);

void SortDebrisRenderStack(void);

extern "C" i32 editor_active;

void DebrisDraw(i32 unused, i32 pass);

void Unk_004af4a0(void) {
}

void Unk_004af4b0(void) {
}

// from lb1 legogame/unk_004af510.cpp
static void DrawSortedDebris(i32 paused) {
    UpdateDebrisRenderStackPriority();
    SortDebrisRenderStack();
    DebrisDraw(paused ^ editor_active, 1);
    DebrisDraw(paused ^ editor_active, 0);
}

void Unk_InlineUser_004af510(i32 paused) {
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
}
