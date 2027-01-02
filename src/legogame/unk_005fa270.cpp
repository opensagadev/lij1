// legogame/unk_005fa270.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"

#include <string.h>
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 hub_new_level = -1;
extern "C" {
    i32 hub_from_superstory = -1;
    i32 g_unk00936ca0 = -1;
}
i32 hub_startoutsidebonusdoor_area = -1;
i32 hub_from_arcade = -1;

struct LEVELDATA_s *Unk_005fa490(void);

LEVELDATA_s *(*g_unk00936cac)(i32) = (LEVELDATA_s * (*)(i32)) Unk_005fa490;
extern i32 LevelHackDataSize;
extern f32 LevelHackSendTimer;
extern void *LevelHackData;
extern void *OldLevelHackData;

// from saga-pc legoapi/netplay.cpp
void *SetLevelHack(i32 size) {
    memset(OldLevelHackData, 0, 0x80);
    memset(LevelHackData, 0, 0x80);
    LevelHackSendTimer = 0.0f;
    LevelHackDataSize = size;
    return OldLevelHackData;
}

struct NetCharView {
    u8 pad0[0x9ba - 0x0];
    i16 v9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    char v9c5;
};

extern i32 g_unk00933cb8;

// from lb1 legogame/unk_004db8b0.cpp
i32 NetCharMatches(NetCharView *p, i32 v) {
    if (g_unk00933cb8 != -1 && p && p->v9c5 == g_unk00933cb8 && p->v9ba == v) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00933cb8;

// from lb1 legogame/unk_004db8b0.cpp
void Unk_005fa2f0(NetCharView *p, i32 v) {
    if (p) {
        p->v9c5 = g_unk00933cb8;
        p->v9ba = v;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
    return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
    return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
    *high = (value >> 16);
    *low = value;
}

extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
    *a = ((u32)value >> 26) & 0x3f;
    *b = value >> 16;
    *c = value >> 8;
    *d = value;
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
class NETMESSAGE {
  public:
    class MessageData { // size 0x4b4
      public:
        u8 bytes[0x4b0]; // 0x000
        u32 references;  // 0x4b0

        MessageData();
        ~MessageData();
        i32 IsReferenced() const;
    };
};

class ThisReturner {
  public:
    ThisReturner *GetSelf();
};

struct Unk_lb1x004dba80_s {
    u8 unk_00[0x12d0];
    i32 value; // 0x12d0
    i32 *Get();
};

// from saga-pc gamelib/util/gamelib_util_types.h
NETMESSAGE::MessageData::MessageData() {
    references = 0;
}

// The pool of the net messages: its destructor drops every message's references.
struct MessageDataPool {
    NETMESSAGE::MessageData items[4];

    MessageDataPool();
    void ReleaseAll();
    ~MessageDataPool();
};

MessageDataPool g_unk00acd560;

NETMESSAGE::MessageData::~MessageData() {
}

MessageDataPool::MessageDataPool() {
}

struct Unk_lb1x004dbb20_s {
    u8 unk_00[0x4b0];
    i32 value; // 0x4b0
    void Set();
};

void MessageDataPool::ReleaseAll() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}

MessageDataPool::~MessageDataPool() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}

// from lb1 gameapi/unk_006162c0.cpp
void Unk_005fa460(void) {
}

// Raw view: only the area index is evidenced.
struct HIAREADATA_s {
    u8 pad0[0x80 - 0x0];
    u8 index; // 0x80
};

// 0x4c bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
    char *area;                 // 0x00
    char *gizmo;                // 0x04
    char *special;              // 0x08
    char *gizmo2;               // 0x0c
    char *camera;               // 0x10
    char *spline;               // 0x14
    f32 f18;                    // 0x18
    f32 f1c;                    // 0x1c
    u8 b20;                     // 0x20
    u8 b21;                     // 0x21
    i16 h22;                    // 0x22
    char *special_on;           // 0x24
    char *special_off;          // 0x28
    HIAREADATA_s *areadata;     // 0x2c
    GIZMO_s *gizmo_ptr;         // 0x30
    nuhspecial_s *sp_dummy[3];  // 0x34, an nuhspecial_s
    GIZMO_s *gizmo2_ptr;        // 0x40
    GIZMO_s *camera_gizmo;      // 0x44
    nugspline_s *camera_spline; // 0x48
} HUBAREAINFO;

extern "C" struct LEVELDATA_s *HUB_LDATA;

// from lb1 gameapi/hubareainfo_unk.cpp
struct LEVELDATA_s *Unk_005fa490() {
    return HUB_LDATA;
}

extern HUBAREAINFO *g_unk00ace86c;

// from lb1 gameapi/hubareainfo_unk.cpp
void HubAreaInfo_Set(HUBAREAINFO *info) {
    g_unk00ace86c = info;
}

// from lb1 gameapi/hubareainfo_unk.cpp
HUBAREAINFO *HubAreaInfo_Get() {
    return g_unk00ace86c;
}

nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
AREADATA_s *Area_FindByName(char *name, i32 *index);
GIZMO_s *GizmoFindByName(struct GIZMOSYS_s *sys, i32 type, char *name);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

void FUN_005fa4c0(WORLDINFO_s *world) {
    HUBAREAINFO *list = g_unk00ace86c;
    if (list == NULL) {
        return;
    }
    HUBAREAINFO *info = list;
    while (info->area != NULL) {
        info->gizmo_ptr = info->gizmo != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, info->gizmo) : NULL;
        info->gizmo2_ptr = info->gizmo2 != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, info->gizmo2) : NULL;
        info->camera_gizmo = info->camera != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, info->camera) : NULL;
        info->camera_spline = info->spline != NULL ? NuSplineFind(world->scn140, info->spline) : NULL;
        if (info->camera_spline != NULL && *(i16 *)info->camera_spline < 2) {
            info->camera_spline = NULL;
        }
        info->areadata = (HIAREADATA_s *)Area_FindByName(info->area, NULL);
        if (info->special != NULL) {
            NuSpecialFind(world->scn140, (nuhspecial_s *)info->sp_dummy, info->special, 1);
        } else {
            memset(info->sp_dummy, 0, sizeof(info->sp_dummy));
        }
        info++;
    }
}

extern HUBAREAINFO *g_unk00acb6e4;
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
AREADATA_s *Area_FindByName(char *name, i32 *index);

extern HUBAREAINFO *g_unk00ace86c;

// from lb1 gameapi/hubareainfo_unk.cpp
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index) {
    HUBAREAINFO *info = g_unk00ace86c;
    if (info != NULL && info->area != NULL) {
        do {
            if (info->areadata != NULL && info->areadata->index == index) {
                return info;
            }
            info++;
        } while (info->area != NULL);
    }
    return NULL;
}

extern AREASAVE_s *Game_AreaSave;
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);

// from lb1 gameapi/hubareainfo_unk.cpp
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info) {
    if (((u8 *)Game_AreaSave)[info->areadata->index * 16 + 2]) {
        return 1;
    }
    if (info->gizmo2_ptr != NULL && GizmoGetOutput(world->gizmoSys2b0c, info->gizmo2_ptr, 0, 0)) {
        return 1;
    }
    return info->b21 == 1;
}

// Raw view of LEVELDATA_s: only the episode is evidenced.
struct HILEVELDATA_s {
    u8 pad00[0x1a];
    u8 episode; // 0x1a
    u8 pad1b[0x20 - 0x1b];
};

// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
    i16 episode;          // 0x00
    i16 h02;              // 0x02
    char *gizmo;          // 0x04
    char *special;        // 0x08
    char *special2;       // 0x0c
    char *spline;         // 0x10
    i32 b14;              // 0x14
    HILEVELDATA_s *level; // 0x18
    u8 pad1c[0x28 - 0x1c];
    GIZMO_s *gizmo_ptr;      // 0x28
    u32 sp[3];               // 0x2c, an nuhspecial_s
    nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;

extern HUBEPISODEINFO *g_unk00ace870;

// from lb1 gameapi/hubareainfo_unk.cpp
void HubEpisodeInfo_Set(HUBEPISODEINFO *info) {
    g_unk00ace870 = info;
}

extern HUBEPISODEINFO *g_unk00ace870;

// from lb1 gameapi/hubareainfo_unk.cpp
HUBEPISODEINFO *HubEpisodeInfo_Get() {
    return g_unk00ace870;
}

extern HUBEPISODEINFO *g_unk00acb6e8;

extern HUBEPISODEINFO *g_unk00acb6e8;
struct EDATA_s;
extern EDATA_s *EDataList;
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
