// legogame/hub_unk.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/numtl.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

#include "lb1/gameapi/timer_unk.h"
f32 g_unk00914290 = 0.25f;
f32 g_unk009142a4 = 0.1f;
f32 g_unk009142a8 = 1.5f;
f32 g_unk009142ac = -2.0f;
f32 g_unk009142b0 = 0.8f;
f32 g_unk009142b4 = 1.2f;
f32 g_unk009142b8 = 0.25f;
f32 g_unk009142bc = 1.25f;
f32 g_unk009142c0 = 0.5f;
i32 g_unk009142c4 = 1;
f32 g_unk009142c8 = 0.5f;
i32 g_unk009142cc = 1;

i32 FUN_004a0b20(void *, void *, GameObject_s *);
i32 FUN_004a1d30(void *, void *, struct GameObject_s *);
i32 FUN_004a2990(void *, void *, struct GameObject_s *);
i32 FUN_004a10c0(void *, struct Packet00411d90 *, struct GameObject_s *);
i32 FUN_004a1240(void *, struct AIPACKET_s *, struct GameObject_s *);
i32 FUN_004a1790(void *, void *, struct GameObject_s *);
i32 FUN_004a1930(void *, void *, GameObject_s *);
i32 FUN_004a1b80(void *, void *, GameObject_s *);
i32 FUN_004a2e10(void *, void *, struct GameObject_s *);
i32 FUN_004a27b0(struct AISYS_s *, struct Packet00411d90 *, struct Object00412f80 *);
i32 FUN_004a2f40(void *, struct Packet00411d90 *, struct Object00412f80 *);

i32 (*g_unk009142d0[11])(void *, void *, GameObject_s *) = {FUN_004a0b20,
                                                            FUN_004a1d30,
                                                            FUN_004a2990,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a10c0,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a1240,
                                                            FUN_004a1790,
                                                            FUN_004a1930,
                                                            FUN_004a1b80,
                                                            FUN_004a2e10,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a27b0,
                                                            (i32(*)(void *, void *, GameObject_s *))FUN_004a2f40};
f32 g_unk009142fc = 30.0f;
f32 HubEpisodeTitleY = -0.595f;
f32 HubEpisodeTitleSize = 0.5f;
f32 HubEpisodeSubtitleY = -0.745f;
f32 HubEpisodeSubtitleSize = 0.6f;
u8 HubEpisodeRed = 255;
u8 HubEpisodeGreen = 191;
nuvec_s g_unk0091140c = {-26.713f, 0.7f, -48.777f};
f32 g_unk00911418 = 1.0f;
f32 g_unk0091141c = 1.0f;
f32 HubTrueJediLabelOffset = 0.235f;
f32 HubTrueJediLabelScale = 0.45f;
f32 HubTrueJediLabelWidth = 0.4f;
u8 HubTrueJediLabelRed = 255;
u8 HubTrueJediLabelGreen = 255;
u8 HubTrueJediLabelBlue = 255;
i32 HubTrueJediTypeAlpha = 96;
f32 HubSelectMenuY = 0.125f;
f32 HubBonusMenuY = 0.125f;
nuvec_s g_unk00911444 = {-27.0f, 0.1f, -22.125f};
f32 HubMiniKitViewerBaseY = 0.143f;
f32 HubMiniKitViewerStep = 2.0f;
f32 HubMiniKitViewerReflectY = 0.09f;
f32 HubFreePlayFinalSize = 0.35f;
f32 g_unk00911460 = 0.35f;
f32 HubFreePlayBigSize = 0.35f;
f32 HubFreePlayNameY = 0.125f;
f32 g_unk0091146c = 0.16f;
f32 g_unk00911470 = 1.0f;
f32 g_unk00911474 = -0.05f;
nuvec_s g_unk00911478 = {-8.755f, -0.875f, 15.27f};
i32 HubArcadePointGoals[5] = {5, 10, 25, 50};

extern i32 g_unk0099561c;
extern i32 g_unk00915eb0;

struct PathNode00411d90 { // 0x5c
    char pad0[4];
    nuvec_s position;
    f32 radius;
    f32 radius_squared;
    f32 min_height;
    char pad1c[0x2a - 0x1c];
    u8 has_special;
    u8 runtime_flags;
    char pad2c[0x40 - 0x2c];
    char special_handle[0x5c - 0x40];
};

struct Path00411d90 {
    char pad0[0x18];
    u8 updated_node_bits[0x38 - 0x18];
    u8 inside_node_bits[0x7c - 0x38];
    PathNode00411d90 *nodes;
};

struct Connection00411d90 {
    u32 traversal_flags[4];
    u8 node_indices[4];
    char pad14[0x1c - 0x14];
    f32 horizontal_distance;
};

struct Packet00411d90 {
    char pad0[0x104];
    nuvec_s movement_destination;
    f32 movement_stopping_distance;
    char pad114[0x120 - 0x114];
    f32 mover_height;
    i16 inside_path_node;
    char pad126[0x139 - 0x126];
    u8 path_connection_state;
    char pad13a[0x158 - 0x13a];
    Path00411d90 *path;
    Connection00411d90 *connection;
    u8 direction;
    char pad161[0x166 - 0x161];
    u8 path_flags;
    char pad167;
    f32 path_distance;
    char pad16c[0x1ec - 0x16c];
    nuvec_s *movement_look_target;
    u32 flags;
    char pad1f4[0x1fc - 0x1f4];
    u32 capabilities;
};

struct Owner00412f80 {
    u8 pad0[0x418 - 0x0];
    char *node;
    u8 pad41c[0x958 - 0x41c];
    nuvec_s launch_origin;
    u8 pad964[0x9c5 - 0x964];
    u8 context;
};

struct Object00412f80 {
    Owner00412f80 *owner;
    char pad4[0x25e - 4];
    u16 flags; // 0x25e
};

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
struct UnkAIResetView;
struct TeleportNodeView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
extern "C" void ClearSpecialMove(UnkAIResetView *o);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern u32 g_unk00933128;

extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;

struct HubBandArea {
    struct UnkAIArea *areas[8];          // 0x00
    struct AIPATH_s *paths[8];           // 0x20
    struct AILOCATOR_s *locators[8][4];  // 0x40
    i16 area;                            // 0xc0
    i16 wc2;                             // 0xc2
    i16 table_count;                     // 0xc4
    i16 counter_count;                   // 0xc6
    i32 ic8;                             // 0xc8
    i32 icc;                             // 0xcc
    i32 id0;                             // 0xd0
    struct GIZAIMESSAGE_s *area_message; // 0xd4
    struct GIZAIMESSAGE_s *serving;      // 0xd8
    struct AILOCATOR_s *counters[2][4];  // 0xdc
    struct AILOCATOR_s *tables[8];       // 0xfc
    struct AILOCATOR_s *serve_player;    // 0x11c
};

extern HubBandArea g_unk009c2f20;
extern i32 techno_gizmotype_id;
struct GIZOBSTACLE_s;
struct GIZOBSTACLESYS_s;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *system, char *name);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type, char *name);

struct HubCollectionView {
    void *list;
    u16 pad4;
    u16 count;
};

extern HubCollectionView CharacterCollection;
extern HubCollectionView VehicleCollection;
extern HubCollectionView MiniKitCollection;

enum HubSwitchMode {};

struct Unk004e6920 {
    Unk004e6920();
};

struct Vec4FromVec3 {
    f32 x, y, z, w;
    Vec4FromVec3 *Set(f32 *v);
};

struct Vec4Rot_lb1x_492_b00 {
    f32 x, y, z, w;
    Vec4Rot_lb1x_492_b00 *Rot(const Vec4Rot_lb1x_492_b00 *o);
};

struct Byte5Setter {
    char pad0[5];
    char v;
    void Set(char c);
};

struct Vec4Copy_522500 {
    float x, y, z, w;
    Vec4Copy_522500 *Assign(const Vec4Copy_522500 *o);
};

struct Vec3Add_5f2910 {
    float x, y, z;
    Vec3Add_5f2910 *Add(const Vec3Add_5f2910 *o);
};
struct nuvec_s;
struct numtx_s;

struct Unk_lb1x00492bd0_s {
    Unk_lb1x00492bd0_s *Get();
};

struct Unk_lb1x00492be0_s {
    void Set(i32 a);
};

struct Unk_lb1x00492c80_s {
    i32 value; // 0x0
    void Set(i32 v);
};

struct Unk_lb1x00492c90_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

static i32 g_unk009c2134;

struct Unklb1x00492d90 {
    char pad0[0x38];
    f32 angle;
    char pad1[4];
    f32 one;
    void SetFromSin(f32 s);
};

struct Unk_lb1x00492d70_s {
    u8 unk_00[0x38];
    f32 value; // 0x38
    void Set(f32 v);
};

struct Unk_lb1x00492d80_s {
    u8 unk_00[0x40];
    f32 value; // 0x40
    void Set(f32 v);
};

inline void Unklb1x00492d90::SetFromSin(f32 s) {
    i16 a = 0x4000 - NuASin(s);
    angle = (f32)a * 0.0054931640625;
    one = 1.0f;
}

struct __declspec(align(16)) Vec3Tmp_lb1x_492_cb0 {
    f32 x, y, z, w;
};

struct Unklb1x00492cb0 {
    char pad0[0x10];
    f32 x, y, z, w;
    void SetPos(const f32 *v);
};

inline void Unklb1x00492cb0::SetPos(const f32 *v) {
    Vec3Tmp_lb1x_492_cb0 t;
    t.x = v[0];
    t.y = v[1];
    t.z = v[2];
    x = t.x;
    y = t.y;
    z = t.z;
    w = 1.0f;
}

struct Unklb1x00492d00 {
    char pad0[0x20];
    f32 x, y, z, w;
    void SetPos(const f32 *v);
};

inline void Unklb1x00492d00::SetPos(const f32 *v) {
    Vec3Tmp_lb1x_492_cb0 t;
    t.x = v[0];
    t.y = v[1];
    t.z = v[2];
    x = t.x;
    y = t.y;
    z = t.z;
    w = 1.0f;
}

struct Unk_lb1x00492d50_s {
    u8 unk_00[0x30];
    f32 a; // 0x30
    f32 b; // 0x34
    void Set(f32 x, f32 y);
};

struct Unk_lb1x00492de0_s {
    u8 unk_00[0x48];
    nuvec_s value; // 0x48
    void Set(const nuvec_s *v);
};

i32 Customiser_GetSlotState_005f2af0(i32 i);

struct Unk_lb1x00492e00_s {
    u8 unk_00[0x8];
    f32 value; // 0x8
    void Set(f32 v);
};

#include "lb1/gameapi/fade_unk.h"

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);
    void SetFade(f32 value);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

void FadeSystem::SetFade(f32 value) {
    fade = value;
}

extern "C" FadeSystem FadeSys;

struct Unk_00491980_s {
    Unk_00491980_s *Get();
};

Unk_00491980_s *Unk_00491980_s::Get() {
    return this;
}

i32 Unk_00491990(i32 i) {
    return Customiser_GetSlotState_005f2af0(i) == 2;
}

i32 Hub_AnyCustomiserSlotState2() {
    return Customiser_GetSlotState_005f2af0(0) == 2 || Customiser_GetSlotState_005f2af0(1) == 2;
}

struct Unk_00491a70_s {
    u8 unk_00[0x6d4];
    f32 f6d4; // 0x6d4
    f32 f6d8; // 0x6d8
    void SetF6d4(f32 v);
    void SetF6d8(f32 v);
};

void Unk_00491a70_s::SetF6d4(f32 v) {
    f6d4 = NuFabs(v) > 0.1f ? v : 0.0f;
}

void Unk_00491a70_s::SetF6d8(f32 v) {
    f6d8 = NuFabs(v) > 0.1f ? v : 0.0f;
}

extern i32 g_unk0099561c;
extern i32 g_unk00915eb0;
extern i32 StartupGameFlag0;

i32 FUN_00491a10(void) {
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0 && StartupGameFlag0 != 0) {
        return 1;
    }
    return 0;
}

extern i32 g_unk0099561c;
extern i32 g_unk00915eb0;

i32 FUN_004919e0(void) {
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0) {
        return 1;
    }
    return 0;
}

struct Unk_00491b10_s {
    u8 unk_00[0x30];
    i32 mode; // 0x30, 1 = interactive, 2 = playback
    i32 IsInteractiveMode() const;
    i32 IsPlaybackMode() const;
};

i32 Unk_00491b10_s::IsInteractiveMode() const {
    return mode == 1;
}

i32 Unk_00491b10_s::IsPlaybackMode() const {
    return mode == 2;
}

struct Unk_00491b60_s {
    u8 unk_00[0x390];
    i32 state; // 0x390
    i32 IsState1();
    i32 IsState2();
    i32 IsState3();
    i32 IsState4();
    i32 IsState1Or2();
    i32 IsState3Or4();
};

// from lb1 legogame/unk_00679840.cpp
i32 Unk_00491b60_s::IsState1() {
    return state == 2;
}

struct Unk_lb1x00492f80_s {
    u8 unk_00[0x954];
    i32 value; // 0x954
    i32 Get();
};

bool Hub_HasUnk009c2134() {
    return g_unk009c2134 != 0;
}

struct HubAreaEntry {
    i32 active;
    u8 pad4[0x40 - 0x4];
    i32 *key;
    u8 pad44[0x4c - 0x44];
};
typedef struct HUBAREAINFO_s HUBAREAINFO;

typedef struct HUBAREAINFO_s {     // size 0x4c
    char *area;                    // 0x00
    char *gizmo;                   // 0x04
    char *special;                 // 0x08
    char *gizmo2;                  // 0x0c
    char *camera;                  // 0x10
    char *spline;                  // 0x14
    f32 f18;                       // 0x18
    f32 f1c;                       // 0x1c
    u8 b20;                        // 0x20
    u8 b21;                        // 0x21
    i16 h22;                       // 0x22
    char *special_on;              // 0x24
    char *special_off;             // 0x28
    struct HIAREADATA_s *areadata; // 0x2c
    GIZMO_s *gizmo_ptr;            // 0x30
    u32 sp[3];                     // 0x34, an nuhspecial_s
    GIZMO_s *gizmo2_ptr;           // 0x40
    GIZMO_s *camera_gizmo;         // 0x44
    nugspline_s *camera_spline;    // 0x48
} HUBAREAINFO;

typedef struct HUBEPISODEINFO_s { // size 0x3c
    i16 episode;                  // 0x00
    u16 output;                   // 0x02, of the gizmo
    char *gizmo;                  // 0x04
    char *special;                // 0x08
    char *special2;               // 0x0c
    char *spline;                 // 0x10
    u8 open;                      // 0x14
    struct HILEVELDATA_s *level;  // 0x18
    GIZMO_s *gizmo_ptr;           // 0x1c
    u32 sp[3];                    // 0x20, an nuhspecial_s
    u32 sp2[3];                   // 0x2c, an nuhspecial_s
    nugspline_s *spline_ptr;      // 0x38
} HUBEPISODEINFO;

HUBAREAINFO g_unk00911498[51] = {{"negotiations", "de1_1", "lock_1_1_on", NULL, NULL, NULL, 0.1f, 1.0f, 1, 0, -1},
                                 {"gungan", "de1_2", "lock_1_2_on", NULL, NULL, NULL, 0.025f, 0.8f, 1, 0, -1},
                                 {"palacerescue", "de1_3", "lock_1_3_on", NULL, NULL, NULL, 0.0f, 0.5f, 1, 0, -1},
                                 {"podsprint", "de1_4", "lock_1_4_on", NULL, NULL, NULL, 0.025f, 1.0f, 1, 0, -1},
                                 {"retakepalace", "de1_5", "lock_1_5_on", NULL, NULL, NULL, 0.075f, 1.0f, 1, 0, -1},
                                 {"maul", "de1_6", "lock_1_6_on", NULL, NULL, NULL, 0.225f, 1.0f, 1, 0, -1},
                                 {"e1vehiclebonus", "de1_7", "lock_1_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"pursuit", "de2_1", "lock_2_1_on", NULL, NULL, NULL, 0.125f, 1.0f, 1, 0, -1},
                                 {"kamino", "de2_2", "lock_2_2_on", NULL, NULL, NULL, 0.075f, 1.0f, 1, 0, -1},
                                 {"factory", "de2_3", "lock_2_3_on", NULL, NULL, NULL, 0.25f, 1.0f, 1, 0, -1},
                                 {"jedi", "de2_4", "lock_2_4_on", NULL, NULL, NULL, 0.0125f, 1.0f, 1, 0, -1},
                                 {"gunship", "de2_5", "lock_2_5_on", NULL, NULL, NULL, 0.11f, 1.0f, 1, 0, -1},
                                 {"dooku", "de2_6", "lock_2_6_on", NULL, NULL, NULL, 0.42f, 0.5f, 1, 0, -1},
                                 {"e2vehiclebonus", "de2_7", "lock_2_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"dogfight", "de3_1", "lock_3_1_on", NULL, NULL, NULL, 0.275f, 1.0f, 1, 0, -1},
                                 {"cruiser", "de3_2", "lock_3_2_on", NULL, NULL, NULL, 0.02f, 1.0f, 1, 0, -1},
                                 {"grievous", "de3_3", "lock_3_3_on", NULL, NULL, NULL, 0.1375f, 1.0f, 1, 0, -1},
                                 {"kashyyyk", "de3_4", "lock_3_4_on", NULL, NULL, NULL, 0.01f, 1.0f, 1, 0, -1},
                                 {"temple", "de3_5", "lock_3_5_on", NULL, NULL, NULL, 0.025f, 1.0f, 1, 0, -1},
                                 {"vader", "de3_6", "lock_3_6_on", NULL, NULL, NULL, 0.21f, 1.0f, 1, 0, -1},
                                 {"e3vehiclebonus", "de3_7", "lock_3_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"blockaderunner", "de4_1", "lock_4_1_on", NULL, NULL, NULL, 0.16f, 1.0f, 1, 0, -1},
                                 {"tatooine", "de4_2", "lock_4_2_on", NULL, NULL, NULL, 0.01f, 1.0f, 1, 0, -1},
                                 {"moseisley", "de4_3", "lock_4_3_on", NULL, NULL, NULL, 0.02f, 1.0f, 1, 0, -1},
                                 {"deathstarrescue", "de4_4", "lock_4_4_on", NULL, NULL, NULL, 0.17f, 1.0f, 1, 0, -1},
                                 {"deathstarescape", "de4_5", "lock_4_5_on", NULL, NULL, NULL, 0.025f, 1.0f, 1, 0, -1},
                                 {"deathstarbattle", "de4_6", "lock_4_6_on", NULL, NULL, NULL, 0.165f, 1.0f, 1, 0, -1},
                                 {"e4vehiclebonus", "de4_7", "lock_4_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"hothbattle", "de5_1", "lock_5_1_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"hothescape", "de5_2", "lock_5_2_on", NULL, NULL, NULL, 0.01f, 1.0f, 1, 0, -1},
                                 {"asteroidchase", "de5_3", "lock_5_3_on", NULL, NULL, NULL, 0.1825f, 1.0f, 1, 0, -1},
                                 {"dagobah", "de5_4", "lock_5_4_on", NULL, NULL, NULL, 0.165f, 1.0f, 1, 0, -1},
                                 {"cloudcitytrap", "de5_5", "lock_5_5_on", NULL, NULL, NULL, 0.1f, 1.0f, 1, 0, -1},
                                 {"cloudcityescape", "de5_6", "lock_5_6_on", NULL, NULL, NULL, 0.0125f, 1.0f, 1, 0, -1},
                                 {"e5vehiclebonus", "de5_7", "lock_5_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"jabbaspalace", "de6_1", "lock_6_1_on", NULL, NULL, NULL, 0.01f, 1.0f, 1, 0, -1},
                                 {"sarlaccpit", "de6_2", "lock_6_2_on", NULL, NULL, NULL, 0.01f, 0.8f, 1, 0, -1},
                                 {"speederchase", "de6_3", "lock_6_3_on", NULL, NULL, NULL, 0.165f, 1.0f, 1, 0, -1},
                                 {"endorbattle", "de6_4", "lock_6_4_on", NULL, NULL, NULL, 0.01f, 1.0f, 1, 0, -1},
                                 {"emperorfight", "de6_5", "lock_6_5_on", NULL, NULL, NULL, 0.245f, 1.0f, 1, 0, -1},
                                 {"deathstar2battle", "de6_6", "lock_6_6_on", NULL, NULL, NULL, 0.1825f, 1.0f, 1, 0, -1},
                                 {"e6vehiclebonus", "de6_7", "lock_6_7_on", NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"podrace", "de7_1", "lock_7_1_on", "frame_1", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"anakinsflight", "de7_2", "lock_7_2_on", "frame_2", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"bonus_gunship", "de7_3", "lock_7_3_on", "frame_3", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"anewhope", "de7_4", "lock_7_4_on", "frame_4", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"bonus2", "de7_5", "lock_7_5_on", "frame_5", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"bonus", "de7_6", "lock_7_6_on", "frame_6", NULL, NULL, 0.0f, 0.0f, 1, 0, -1},
                                 {"losttemple", "de7_7", "lock_7_7_on", NULL, NULL, NULL, 0.0f, 0.0f, 1, 1, -1},
                                 {"senate", "network_door", NULL, NULL, NULL, NULL, 0.0f, 0.0f, 1, 1, -1},
                                 {0}};
NUVEC HubForceBackPosition = {-20.276f, 0.0f, -49.328f};
HUBEPISODEINFO g_unk009123c8[10] = {{0, 1, "DE1", "lock_1_on"},
                                    {1, 1, "DE2", "lock_2_on"},
                                    {2, 1, "DE3", "lock_3_on"},
                                    {3, 1, "DE4", "lock_4_on"},
                                    {4, 1, "DE5", "lock_5_on"},
                                    {5, 1, "DE6", "lock_6_on"},
                                    {102, 1, "DE7", "lock_7_on", NULL, NULL, 1},
                                    {100, 2, "hologram", "lock_8_on"},
                                    {101, 2, "jabba", "lock_B_on"},
                                    {-1}};
HUBAREAINFO g_unk00912620[22] = {
    {"losttemple", "de1_1", "lock_1_1_on", NULL, "mini_01", "cam_mini_01", 0.0f, 1.0f, 1, 0, 380, "mini_01_on", "mini_01_off"},
    {"caferaven", "de1_2", "lock_1_2_on", NULL, "mini_02", "cam_mini_02", 0.0f, 1.0f, 1, 0, 381, "mini_02_on", "mini_02_off"},
    {"cairostreets", "de1_3", "lock_1_3_on", NULL, "mini_03", "cam_mini_03", 0.0f, 1.0f, 1, 0, 382, "mini_03_on", "mini_03_off"},
    {"wellofsouls", "de1_4", "lock_1_4_on", NULL, "mini_04", "cam_mini_04", 0.0f, 1.0f, 1, 0, 383, "mini_04_on", "mini_04_off"},
    {"rescuetheark", "de1_5", "lock_1_5_on", NULL, "mini_05", "cam_mini_05", 0.0f, 1.0f, 1, 0, 384, "mini_05_on", "mini_05_off"},
    {"openingtheark", "de1_6", "lock_1_6_on", NULL, "mini_06", "cam_mini_06", 0.0f, 1.0f, 1, 0, 385, "mini_06_on", "mini_06_off"},
    {"shanghaishowdown", "de2_1", "lock_2_1_on", NULL, "mini_07", "cam_mini_07", 0.0f, 1.0f, 1, 0, 386, "mini_07_on", "mini_07_off"},
    {"pankotsecrets", "de2_2", "lock_2_2_on", NULL, "mini_08", "cam_mini_08", 0.0f, 1.0f, 1, 0, 387, "mini_08_on", "mini_08_off"},
    {"kalistemple", "de2_3", "lock_2_3_on", NULL, "mini_09", "cam_mini_09", 0.0f, 1.0f, 1, 0, 388, "mini_09_on", "mini_09_off"},
    {"freetheslaves", "de2_4", "lock_2_4_on", NULL, "mini_10", "cam_mini_10", 0.0f, 1.0f, 1, 0, 389, "mini_10_on", "mini_10_off"},
    {"escapethemines", "de2_5", "lock_2_5_on", NULL, "mini_11", "cam_mini_11", 0.0f, 1.0f, 1, 0, 390, "mini_11_on", "mini_11_off"},
    {"battleonthebridge", "de2_6", "lock_2_6_on", NULL, "mini_12", "cam_mini_12", 0.0f, 1.0f, 1, 0, 391, "mini_12_on", "mini_12_off"},
    {"venice", "de3_1", "lock_3_1_on", NULL, "mini_13", "cam_mini_13", 0.0f, 1.0f, 1, 0, 392, "mini_13_on", "mini_13_off"},
    {"castle", "de3_2", "lock_3_2_on", NULL, "mini_14", "cam_mini_14", 0.0f, 1.0f, 1, 0, 393, "mini_14_on", "mini_14_off"},
    {"escape", "de3_3", "lock_3_3_on", NULL, "mini_15", "cam_mini_15", 0.0f, 1.0f, 1, 0, 394, "mini_15_on", "mini_15_off"},
    {"airship", "de3_4", "lock_3_4_on", NULL, "mini_16", "cam_mini_16", 0.0f, 1.0f, 1, 0, 395, "mini_16_on", "mini_16_off"},
    {"canyon", "de3_5", "lock_3_5_on", NULL, "mini_17", "cam_mini_17", 0.0f, 1.0f, 1, 0, 396, "mini_17_on", "mini_17_off"},
    {"trials", "de3_6", "lock_3_6_on", NULL, "mini_18", "cam_mini_18", 0.0f, 1.0f, 1, 0, 397, "mini_18_on", "mini_18_off"},
    {"prologue", "prologue", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
    {"bonus_city", "bonuscity", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
    {"warehouse", "warehouse", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
    {0}};
HUBEPISODEINFO g_unk00912ca8[6] = {{0, 1, "door_to_raiders", "lock_1_on", "map_raiders", "map_raiders_cam"},
                                   {1, 1, "door_to_doom", "lock_2_on", "map_doom", "map_doom_cam"},
                                   {2, 1, "door_to_crusade", "lock_3_on", "map_crusade", "map_crusade_cam"},
                                   {102, 1, "DE7", "lock_7_on", NULL, NULL, 1},
                                   {100, 2, "stats", NULL, NULL, NULL, 1},
                                   {-1}};
HUBAREAINFO g_unk00912e10[29] = {{"gothamstreets", "h1_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"factory", "h1_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"streetschase", "h1_3", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"botanicgardens", "h1_4", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"wayneenterprises", "h1_5", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"fortblox", "h1_6", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"rooftops", "h2_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"sewers", "h2_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"thedocks", "h2_3", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"theharbour", "h2_4", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"zoo", "h2_5", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"arctic", "h2_6", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"fairground", "h3_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"slums", "h3_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilstreets", "v1_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilicecream", "v1_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilstreetschase", "v1_3", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"botanicvillain", "v1_4", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"waynevillain", "v1_5", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"fortbloxvillain", "v1_6", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"roofbottoms", "v2_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"nastysewers", "v2_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evil_docks", "v2_3", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilharbour", "v2_4", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilzoo", "v2_5", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilarctic", "v2_6", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"fairgroundbad", "v3_1", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {"evilslums", "v3_2", NULL, NULL, NULL, NULL, 0.0f, 1.0f, 1, 0, -1},
                                 {0}};
f32 HubForceBackRadius = 2.3f;
HUBEPISODEINFO g_unk009136b0[9] = {{0, 1, "DE1", "lock_1_on", "herolevselect1_on", "level_cam1"},
                                   {2, 1, "DE2", "lock_2_on", "herolevselect2_on", "level_cam2"},
                                   {4, 1, "DE3", "lock_3_on", "herolevselect3_on", "level_cam3"},
                                   {1, 1, "DE4", "lock_4_on", "villevselect1_on", "level_cam4"},
                                   {3, 1, "DE5", "lock_5_on", "villevselect2_on", "level_cam5"},
                                   {5, 1, "DE6", "lock_6_on", "villevselect3_on", "level_cam6"},
                                   {102, 1, "DE7", "lock_7_on", NULL, NULL, 1},
                                   {100, 2, "stats", NULL, NULL, NULL, 1},
                                   {-1}};

extern char *g_unk009c3cec;
extern char *g_unk009c3cf0;
extern char *g_unk009c3cf4;
extern char *g_unk009c3cf8;
extern char *g_unk009c3cfc;
extern char *g_unk009c3d00;
extern char *g_unk009c3ca4;
extern char *g_unk009c3ca8;
extern char *g_unk009c3cac;
extern char *g_unk009c3cb0;
extern char *g_unk009c3cb4;
extern char *g_unk009c3cb8;

char **HubArcadeLevels[12] = {&g_unk009c3cec, &g_unk009c3cf0, &g_unk009c3cf4, &g_unk009c3cf8, &g_unk009c3cfc, &g_unk009c3d00,
                              &g_unk009c3ca4, &g_unk009c3ca8, &g_unk009c3cac, &g_unk009c3cb0, &g_unk009c3cb4, &g_unk009c3cb8};
i32 Arcade_TextCrawlID = -1;
HUBAREAINFO_s *HubAreaInfo_Get(void);

// from lb1 legogame/hub_unk.cpp
extern "C" i32 Hub_BonusBuildIt(i32 key) {
    HubAreaEntry *e = (HubAreaEntry *)HubAreaInfo_Get();
    if (e && e->active) {
        do {
            if (e->key && *e->key == key) {
                return 1;
            }
            e++;
        } while (e->active);
    }
    return 0;
}

struct HubE64 {
    int a;
    u8 pad4[0x40 - 0x4];
    void **p40;
    u8 pad44[0x4c - 0x44];
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern "C" GAMESAVE_s Game;
struct GIZBUILDIT_s;
void FUN_00611030(GIZBUILDIT_s *buildit);
extern GIZMO_s *g_unk009c3238[12];

extern u8 g_unk009ad3c8;

// from lb1 legogame/hub_unk.cpp
void HubBuildits_Update() {
    int i = 0;
    int bit = 0;
    HubE64 *info = (HubE64 *)HubAreaInfo_Get();
    if (info != 0 && info[0].a != 0) {
        do {
            void **q = info[i].p40;
            if (q != 0) {
                if (g_unk009ad3c8 & (1 << bit)) {
                    FUN_00611030((GIZBUILDIT_s *)(*q));
                }
                bit++;
            }
            i++;
        } while (info[i].a != 0);
    }
    if (g_unk009ad3c8 & 0x80) {
        if (g_unk009c3238[0] != 0) {
            FUN_00611030(*(GIZBUILDIT_s **)g_unk009c3238[0]);
        }
    }
}

extern void *g_unklb1x009c971c;
extern "C" i32 FreePlay;
extern char *LDataList;
extern char *ADataList;
extern "C" char *EDataList;
extern char *CurLevelData;
extern char *PrevLevelData;

void HubSelectLevelFromEvent(void) {
    if (FreePlay == 0 && CurLevelData[0xab] != -1 && *(ADataList + CurLevelData[0xab] * 0xbc + 0x8f) == 0 && CurLevelData[0xaa] != -1 &&
        *(i32 *)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) != 0) {
        PrevLevelData = CurLevelData;
        CurLevelData = LDataList + *(i16 *)(*(char **)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) + 0x60) * 0x150;
    }
}

extern i32 g_unklb1x009c9f68;
extern i32 g_unklb1x009ca990;
extern f32 g_unk00ac16a4;

extern "C" void *NewCutScene(void *info, void *system, char *name, i32 extra);

extern "C" void BackupMenu(void);

void Hub_StartLevelEntry(char *level) {
    i32 flag = 0;
    if (level[0xab] >= 0) {
        flag = *(i32 *)(ADataList + level[0xab] * 0xbc + 0x7c) & 0x800000;
    }
    CurLevelData = level;
    HubSelectLevelFromEvent();
    g_unklb1x009c9f68 = 0;
    if (flag == 0 && g_unklb1x009c971c != 0) {
        *(i16 *)((char *)g_unklb1x009c971c + 0xf4) = *(i16 *)(CurLevelData + 0x62);
        CurLevelData = 0;
        NewCutScene(g_unklb1x009c971c, *(void **)((char *)WORLD + 0x2af0), 0, 0);
        if (GameMenuLevel != 0) {
            do {
                BackupMenu();
            } while (GameMenuLevel != 0);
        }
    } else {
        g_unklb1x009ca990 = 1;
        FADETYPE t = {6};
        FadeSys.SetFade(t, 2);
        FadeSys.SetStage(2);
        g_unk00ac16a4 = 1.0f;
        g_unklb1x0095f834 = 1;
    }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);
extern "C" i32 Arcade;

#include <stddef.h>

extern "C" void ResetForceBack(void);

extern "C" void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type);

i32 Arcade_BothPlayersActive(void);

extern "C" i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

struct HubAreaHdr {
    i32 active;
    u8 pad4[0x40 - 0x4];
    i32 *key;
    u8 pad44[0x4c - 0x44];
};

extern "C" char *CDataList;

extern "C" i32 Collection_Got(i32 id);
extern TIMER JoinInTimer;
extern const char *g_unk00accd88;
extern "C" char DoorExitName[];
extern f32 g_unk00ac16a0;
extern i32 bonusmodearcade;
extern i32 g_unklb1x009cac58;

void MenuReset(void);

void ResetTimer(TIMER_s *timer, f32 reset_time);

extern "C" i32 StartDoorPositions(void);

extern "C" void NewGameMode();

struct HubSpecialView {
    u8 pad0[0x14 - 0x0];
    void **specials;        // 0x14
    HubSpecialView *parent; // 0x18
    u8 pad1c[0x6c - 0x1c];
    u8 count; // 0x6c
    u8 pad6d[0x70 - 0x6d];
};

struct HubGizmoEntry {
    HubSpecialView *view;
};

struct HubE70 {
    int a;
    u8 pad4[0x40 - 0x4];
    HubGizmoEntry *p40;
    u8 pad44[0x4c - 0x44];
};

void FUN_lb1x004935c0() {
    MenuReset();
    ResetTimer(&JoinInTimer, 0.0f);
    NuStrCpy(DoorExitName, g_unk00accd88);
    StartDoorPositions();
    NewGameMode();
    g_unk00ac16a0 = 1.0f;
    bonusmodearcade = 0;
    g_unklb1x009cac58 = 1;
}
struct AREADATA_s;
struct COLLECTION_s;

COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);

struct Unklb1x_49b_2e0Inner {
    i16 f0;
    char pad2[0x1c - 2];
    i16 f1c;
};

struct Unk49b2e0Area {
    Unklb1x_49b_2e0Inner *f0;
    char pad4[0x16 - 4];
    u8 f16;
};

extern Unk49b2e0Area g_unklb1x009c58b8;
extern i32 hub_new_level;
extern i32 g_unklb1x009c90b8;

struct GIZFORCEANIMDATA_s;
struct GIZBUILDITANIMDATA_s;
struct nuinstanim_s;
struct gameanimset_s;
struct NUGSCN_s;
struct nudisplay_special_s;

struct nuhspecial_s_491c50 {                     // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    NUMTX *special;                              // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

typedef struct gameanimobj_s GAMEANIMOBJ;

struct gameanimobj_s {                // size 0x28
    GAMEANIMOBJ *next;                // 0x00
    nuhspecial_s_491c50 special;      // 0x04
    nuinstanim_s *instance_animation; // 0x10
    void *animation;                  // 0x14
    f32 start_frame;                  // 0x18
    f32 end_frame;                    // 0x1c

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

/* A build-it: a pile of bricks the players build into the anim_objects, one batch per step. Indexed by the
 * GIZBUILDITSYS_s; the gizmo system's buildit gizmos point at these records. */
typedef struct GIZBUILDIT {              // size 0x7c
    char name[16];                       // 0x00
    struct gameanimset_s *anim_set;      // 0x10
    struct gameanimobj_s **anim_objects; // 0x14
    struct GIZBUILDIT *linked_buildit;   // 0x18
    NUVEC file_position;                 // 0x1c
    NUVEC start_position;                // 0x28
    NUVEC position;                      // 0x34
    f32 bounds_radius;                   // 0x40
    f32 step_timer;                      // 0x44
    f32 step_duration;                   // 0x48
    f32 interaction_radius;              // 0x4c
    f32 reflection_height;               // 0x50
    i16 wobble_parameter;                // 0x54
    u16 completion_score;                // 0x56
    i16 reward_pitch;                    // 0x58
    i16 reward_yaw;                      // 0x5a
    NUVEC effect_position;               // 0x5c
    f32 activation_radius;               // 0x68
    u8 anim_object_count;                // 0x6c
    u8 build_state;                      // 0x6d
    u8 builders_active;                  // 0x6e
    u8 built_object_count;               // 0x6f
    u8 batch_size;                       // 0x70
    u8 progress;                         // 0x71
    u16 state_flags;                     // 0x72
    u16 linked_rotation;                 // 0x74
    i16 room_index;                      // 0x76
    i16 blowup_type;                     // 0x78

    union { // size 0x2
        u16 availability_flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x7a:0
            u16 visible : 1;         // 0x7a:1
            u16 flag_04 : 1;         // 0x7a:2
            u16 unknown_bits_3 : 4;  // 0x7a:3
            u16 flag_80 : 1;         // 0x7a:7
            u16 unknown_bit_8 : 1;   // 0x7a:8
            u16 reward_released : 1; // 0x7a:9
        } availability;

        struct {
            u16 active_7a : 1;
        };
    }; // 0x7a
} GIZBUILDIT;

extern "C" void NuSpecialSetVisibility(nuhspecial_s_491c50 *, i32);

// from saga-pc legogame/hub.cpp
static void HubSetBuildItPiecesVisible(GIZBUILDIT *buildit, i32 count) {
    if (buildit->linked_buildit != NULL) {
        buildit = buildit->linked_buildit;
    }
    for (i32 i = 0; i < buildit->anim_object_count; ++i) {
        if (buildit->anim_objects[i] != NULL) {
            if (i < count) {
                NuSpecialSetVisibility(&buildit->anim_objects[i]->special, 1);
            } else {
                NuSpecialSetVisibility(&buildit->anim_objects[i]->special, 0);
            }
        }
    }
}

struct GIZMO_s {
    void *object;   // 0x00
    i16 user_index; // 0x04
    u8 type_id;     // 0x06
    u8 pad7;        // 0x07
};

extern u8 g_unk009ad3c6;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 b);

// from lb1 batman/hub_unk.cpp
static void FUN_00491cc0(WORLDINFO_s *world) {
    i32 i = 0;
    i32 bit = 0;
    const i32 gold_bricks = g_unk009ad3c6;
    HUBAREAINFO_s *info = HubAreaInfo_Get();
    if (info != 0) {
        for (; info[i].area != 0; ++i) {
            GIZMO_s *gizmo = info[i].gizmo2_ptr;
            if (gizmo == 0) {
                continue;
            }
            if (GizmoGetOutput(world->gizmoSys2b0c, gizmo, 0, 0) == 0) {
                gizmo = info[i].gizmo2_ptr;
                GIZBUILDIT *buildit = (GIZBUILDIT *)gizmo->object;
                if (buildit->anim_object_count <= gold_bricks) {
                    if (!buildit->active_7a) {
                        GizmoActivate(world->gizmoSys2b0c, gizmo, 1, 0);
                    }
                } else {
                    GizmoSetVisibility(world->gizmoSys2b0c, gizmo, 0, 0);
                    HubSetBuildItPiecesVisible((struct GIZBUILDIT *)buildit, gold_bricks);
                }
            }
            if (GizmoGetOutput(world->gizmoSys2b0c, info[i].gizmo2_ptr, 0, 0) != 0) {
                g_unk009ad3c8 |= (u8)(1 << bit);
            }
            ++bit;
        }
    }
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 b);
void Hub_SetSpecialsVisible(HubSpecialView *obj, i32 limit);

void Unk_InlineUser_00491c50(GIZBUILDIT *buildit, i32 count) {
    HubSetBuildItPiecesVisible(buildit, count);
}

struct nugspline_s;

typedef struct TIMER_s_491e00 {   // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER_491e00;

void ResetTimer(TIMER_491e00 *timer, f32 reset_time);

typedef struct NUVEC4_491e00 { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4_491e00;

typedef struct menu_s_491e00 { // size 0xe0
    f32 menu_time;             // 0x00
    f32 time_04;               // 0x04
    i16 selected_column;       // 0x08
    i16 selected_row;          // 0x0a
    i16 first_column;          // 0x0c
    i16 first_row;             // 0x0e
    i16 last_column;           // 0x10
    i16 last_row;              // 0x12
    i16 menu;                  // 0x14
    i8 previous_menu;          // 0x16
    i8 flags_17;               // 0x17
    f32 transition_time;       // 0x18
    f32 transition_duration;   // 0x1c
    f32 repeat_up_time;        // 0x20
    f32 repeat_down_time;      // 0x24
    f32 repeat_left_time;      // 0x28
    f32 repeat_right_time;     // 0x2c
    u8 repeat_up_count;        // 0x30
    u8 repeat_down_count;      // 0x31
    u8 repeat_left_count;      // 0x32
    u8 repeat_right_count;     // 0x33
    i32 selected_item;         // 0x34
    i32 selected_item_column;  // 0x38
    i32 previous_item;         // 0x3c
    u32 buttons_held;          // 0x40
    u32 buttons_pressed;       // 0x44
    i32 column_count;          // 0x48
    i32 row_count;             // 0x4c
    i32 enter_state;           // 0x50
    i32 up_pressed;            // 0x54
    i32 down_pressed;          // 0x58
    i32 left_pressed;          // 0x5c
    i32 right_pressed;         // 0x60
    i32 confirm_pressed;       // 0x64
    i32 cancel_pressed;        // 0x68
    i32 up_held;               // 0x6c
    i32 down_held;             // 0x70
    i32 left_held;             // 0x74
    i32 right_held;            // 0x78
    u32 start_pressed;         // 0x7c
    u32 select_pressed;        // 0x80
    u32 action_04_pressed;     // 0x84
    u32 action_08_pressed;     // 0x88
    i32 draw_item;             // 0x8c
    f32 item_scale;            // 0x90
    f32 draw_x;                // 0x94
    f32 draw_y;                // 0x98
    f32 draw_z;                // 0x9c
    f32 draw_offset;           // 0xa0
    f32 centre_offset;         // 0xa4
    u8 reserved_a8[4];         // 0xa8
    i32 paused;                // 0xac
    i32 state_b0;              // 0xb0
    i32 state_b4;              // 0xb4
    i32 state_b8;              // 0xb8
    i32 state_bc;              // 0xbc
    i32 state_c0;              // 0xc0
    f32 *item_offsets;         // 0xc4
    f32 item_offset_scale;     // 0xc8
    u8 unknown_00cc[4];        // 0xcc
    f32 item_scale_x;          // 0xd0
    f32 item_spacing;          // 0xd4
    i32 input_disabled;        // 0xd8
    i32 state;                 // 0xdc
} MENU_491e00;

extern "C" MENU_491e00 *NewMenu(i32 menu_id, i32 remember, i32 argument);

typedef union nuplane_s { // size 0x10

    struct {   // size 0x10
        f32 a; // 0x0
        f32 b; // 0x4
        f32 c; // 0x8
        f32 d; // 0xc
    };

    struct {          // size 0x10
        NUVEC normal; // 0x0
        f32 distance; // 0xc
    };

    NUVEC4_491e00 equation;
} NUPLANE;

extern i32 bonusmodearcade;

extern i32 HubMainRenderTimeHack;

extern "C" char DoorExitName[64];

struct DOOR_s {                        // size 0x128
    char name[64];                     // 0x000
    char gizmo_name[64];               // 0x040
    char camera_spline_name[32];       // 0x080
    struct nugspline_s *spline;        // 0x0a0
    NUVEC point0;                      // 0x0a4
    NUVEC point1;                      // 0x0b0
    NUVEC opposite_midpoint;           // 0x0bc
    NUVEC point3;                      // 0x0c8
    NUVEC pos;                         // 0x0d4
    f32 radius;                        // 0x0e0
    NUVEC normal;                      // 0x0e4
    i16 level;                         // 0x0f0
    i16 freeplay_level;                // 0x0f2
    i8 next_sock;                      // 0x0f4
    u8 flags;                          // 0x0f5
    i8 vehicle;                        // 0x0f6
    u8 active;                         // 0x0f7
    struct nugspline_s *camera_spline; // 0x0f8
    f32 camera_wait;                   // 0x0fc
    f32 camera_blend_time;             // 0x100

    union { // size 0x8
        u64 takeover_character_mask;

        struct {                    // size 0x8
            u32 takeover_mask_low;  // 0x108
            u32 takeover_mask_high; // 0x10c
        };
    }; // 0x108

    NUPLANE plane;  // 0x110
    void *cutscene; // 0x120
};

extern struct DOOR_s *Door_Last;

// from saga-pc legogame/hub.cpp
extern "C" void WipeBackToHub(void) {
    NewMenu(-1, -1, -1);
    ResetTimer(&(*(TIMER_491e00 *)&JoinInTimer), 0);
    NuStrCpy(DoorExitName, Door_Last->name);
    StartDoorPositions();
    NewGameMode();
    bonusmodearcade = 0;
    HubMainRenderTimeHack = 1;
}

extern i32 g_unk009c20c0;
extern i32 g_unk009c20b4;

// from lb1 legogame/hub_unk.cpp
static void HubInitSelectMode() {
    i32 area = *(char *)(((char *)LDataList) + hub_new_level * 0x148 + 0xab);
    if ((*(i32 *)((char *)ADataList + area * 0xac + 0x7c) & 0x1000) == 0 && *(char *)((char *)&Game + area * 16 + 0x782f) != 0) {
        g_unk009c20c0 = 1;
    } else {
        g_unk009c20c0 = 0;
    }
    g_unk009c20b4 = 0;
}

struct HubMenuLevel {
    u8 pad0[0xab - 0x0];
    char area_index;
    u8 padac[0x148 - 0xac];
};

struct HubMenuAreaSave { // size 16
    u8 done[2];
    u8 open;
    u8 area_complete;
    u8 minikit_order;
    u8 minikit_count;
    u8 minikit_complete;
    u8 flags;
    u8 pad8[4];
    f32 challenge_time; // 0xc
};

struct HubMenuEpisodeSave { // size 0xc
    f32 superstory_time_limit;
    i32 superstory_score_target;
    u8 superstory_complete; // 0x8
    u8 pad9[3];
};

struct HubMenuGame {
    u8 pad0[0x782c];
    HubMenuAreaSave area_save[72];
    HubMenuEpisodeSave episodes[6]; // 0x7cac
};

extern i16 g_unk009c59c0;
extern i16 g_unk009c59c8;
extern i16 g_unk009c59d0;
extern i16 g_unk009c59d8;
extern i16 g_unk009c59e0;
extern i16 g_unk009c59e8;

extern i16 g_unk009c529c;
extern i16 g_unk009c5288;

struct HubMenuArea {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0xac - 0x80];
};

extern i16 g_unk009c528c;
extern i32 g_unk00aab330;
extern i16 g_unk009c5150;
extern i32 g_unk009c20c0;
extern "C" i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" char **TTab;

// from lb1 legogame/hub_unk.cpp
void HubDrawSelectModeMenu(i32 selected, f32 alpha) {
    const i32 area = ((HubMenuLevel *)LDataList)[hub_new_level].area_index;
    const i32 complete = ((HubMenuGame *)&Game)->area_save[area].area_complete;
    i32 ids[10];
    i32 opacity[10];
    i32 count;
    ids[0] = complete != 0 ? g_unk009c529c : g_unk009c5288;
    opacity[0] = 128;
    count = 1;
    if ((((HubMenuArea *)(char *)ADataList)[area].flags & 0x1000) == 0) {
        ids[1] = g_unk009c528c;
        opacity[1] = complete != 0 ? 128 : 32;
        count = 2;
        if (g_unk00aab330 != 0 && (((HubMenuArea *)(char *)ADataList)[area].flags & 0x10) != 0) {
            ids[2] = g_unk009c5150;
            opacity[2] = opacity[1];
            count = 3;
        }
    }
    f32 y = (f32)(HubSelectMenuY - (count - 1) * -0.20000000298023224 * 0.5);
    for (i32 i = 0; i < count; ++i) {
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk009c20c0 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        SmartTextEx(TTab[ids[i]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue, 1.7f, 1, NULL, 0, (i32)(opacity[i] * alpha));
        y = (f32)(y - 0.20000000298023224);
    }
}

extern f32 HubArcadeMenuY;

struct HubArcadeEntry {
    i16 *text;
    i8 index;
    u8 count;
};

struct HubArcadeMode {
    i16 *text;
    u32 target;
    u32 unk8;
};

extern i16 g_unk009c5190;
extern i16 g_unk009c5194;
extern i16 g_unk009c5198;

HubArcadeMode Arcade_Mode[7] = {{&g_unk009c5190, 0, 25},     {&g_unk009c5194, 10, 18},    {&g_unk009c5194, 25, 18},
                                {&g_unk009c5194, 50, 18},    {&g_unk009c5198, 0xc350, 4}, {&g_unk009c5198, 0x186a0, 4},
                                {&g_unk009c5198, 0x3d090, 4}};

extern i16 g_unk009c52c0;
extern i16 g_unk009c51c4;
extern i16 g_unk009c51dc;
extern i16 g_unk009c51b0;
extern i16 g_unk009c52a4;

HubArcadeEntry HubArcadeEntries[5] = {
    {&g_unk009c52c0, 0, 12}, {&g_unk009c51c4, 0, 7}, {&g_unk009c51dc, 0, 5}, {&g_unk009c51b0, 0, 2}, {&g_unk009c52a4, 0, 1}};
i32 Arcade_TextCrawlParagraphs = 1;
f32 g_unk00913980 = 0.75f;
f32 g_unk00913984[6] = {-0.15f, -0.45000002f, 0.75f, -0.75f, 0.45000002f, 0.15f};
f32 g_unk0091399c[6] = {-0.3f, 0.0f, 0.6f, -0.6f, -99.99f, 0.3f};
f32 g_unk009139b4[6] = {-0.4f, 0.0f, 0.4f, 99.99f, 99.99f, 99.99f};
f32 g_unk009139cc[6] = {-0.4f, 0.0f, 0.4f, 99.99f, 99.99f, 99.99f};
f32 *HubAreaPanelX = g_unk0091399c;
nuvec_s g_unk009139e8 = {-28.421f, 0.0f, -52.462f};
i32 g_unk009139f4 = 45;
f32 g_unk009139f8 = 0.01f;
u32 g_unk009139fc = 127;
u32 g_unk00913a00 = 255;

extern "C" void Text_MakeScore(u32 score, char *text);
extern "C" i16 tOFF;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern i16 g_unk009c51e0;
extern "C" i16 g_unk009c5258;
extern "C" i16 g_unk009c5248;
extern i32 HubArcadeScore[2];
struct ArcLevel;
ArcLevel *FUN_0061f110(int *out, ArcLevel **tbl[]);
extern i32 g_unk009c2144;

struct OPTIONSSAVE_s { // size 0xd
    u8 rumble[2];
    u8 dolby_surround;
    u8 sfx_volume;    // 0x3
    u8 music_volume;  // 0x4
    u8 master_volume; // 0x5
    u8 music_enabled; // 0x6
    u8 option7[4];    // 0x7
    u8 widescreen;    // 0xb
    u8 brightness;    // 0xc
};

// from lb1 legogame/hub_unk.cpp
void HubDrawArcadeMenu(i32 selected, f32 alpha) {
    const i32 full_opacity = (i32)(alpha * 128.0);
    f32 y = (f32)(HubArcadeMenuY - -0.3499999940395355);
    for (i32 i = 0; i < 5; ++i, y = (f32)(y - 0.17499999701976776)) {
        i32 opacity = full_opacity;
        char text[100];
        char number[32];
        if (HubArcadeEntries[i].text != NULL) {
            NuStrCpy(text, TTab[*HubArcadeEntries[i].text]);
        } else {
            text[0] = 0;
        }
        switch (i) {
            case 0: {
                if (text[0] != 0) {
                    NuStrCat(text, ": ");
                }
                char *area = *HubArcadeLevels[HubArcadeEntries[i].index];
                if (area != NULL && *(u16 *)(area + 0x78) != 0 && TTab[*(i16 *)(area + 0x78)] != NULL) {
                    NuStrCat(text, TTab[*(i16 *)(area + 0x78)]);
                } else {
                    NuStrCat(text, "?");
                }
                if (((HubMenuGame *)&Game)->area_save[*(u8 *)(area + 0x80)].open == 0) {
                    opacity /= 3;
                }
                break;
            }
            case 1: {
                if (text[0] != 0) {
                    NuStrCat(text, ": ");
                }
                char *mode_name = TTab[*Arcade_Mode[HubArcadeEntries[i].index].text];
                if (mode_name != NULL) {
                    NuStrCat(text, mode_name);
                } else {
                    NuStrCat(text, "?");
                }
                if (Arcade_Mode[HubArcadeEntries[i].index].target > 0) {
                    NuStrCat(text, " (");
                    Text_MakeScore(Arcade_Mode[HubArcadeEntries[i].index].target, number);
                    NuStrCat(text, number);
                    NuStrCat(text, ")");
                }
                break;
            }
            case 2: {
                NuStrCat(text, ": ");
                const i32 target = HubArcadePointGoals[HubArcadeEntries[i].index];
                if (target == 0) {
                    NuStrCat(text, TTab[tOFF]);
                } else {
                    sprintf(number, "%i", target);
                    NuStrCat(text, number);
                    if (TTab[g_unk009c51e0] != NULL) {
                        NuStrCat(text, " ");
                        NuStrCat(text, TTab[g_unk009c51e0]);
                    }
                }
                break;
            }
            case 3:
                NuStrCat(text, ": ");
                NuStrCat(text, TTab[HubArcadeEntries[i].index == 0 ? g_unk009c5258 : g_unk009c5248]);
                if (HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
                    opacity /= 3;
                }
                break;
            case 4:
                if (((void *(*)(int *, char ***))FUN_0061f110)(NULL, HubArcadeLevels) == NULL) {
                    opacity /= 3;
                }
                break;
        }
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk009c2144 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        SmartTextEx(text, 0.0f, y, 1.0f, .7f, .7f, .7f, 0, red, green, blue, 1.7f, 1, NULL, 0, opacity);
    }
}

extern f32 HubArcadeMenuY;

extern HubArcadeMode HubArcadeModes[7];
void Text_MakeScore(u32 score, char *text);
extern i16 tOFF;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern i16 g_unk009cd828;
extern i16 g_unk009c5258;
extern i16 g_unk009c5248;
extern i32 HubArcadeScore[2];
struct ArcLevel;
ArcLevel *FUN_00648170(int *out, ArcLevel **tbl[]);
extern i32 g_unk009c9170;

void fun_lb1x00476210() {
    if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
        SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
    } else {
        ResetForceBack();
    }
}

// from saga-pc legogame/hub.cpp
void Arcade_Kill(i32 player_index, i32 killed_player) {
    if (Arcade != 0 && (player_index == 0 || player_index == 1)) {
        if ((killed_player == 0 || killed_player == 1)) {
            Arcade_PlayerKilled(player_index, 0);
        } else if (killed_player == -1) {
            Arcade_AIKilled(player_index);
        }
    }
}

#include "lb1/gameapi/menu_unk.h"

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" i32 menu_flash;
extern "C" i16 g_unk009c5140;
extern "C" char **TTab;

// from saga-pc legogame/hub.cpp
extern "C" void PlaySfx(char *name, struct nuvec_s *position);
extern "C" char *NewLData;

void Unk_00492b20(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        NewLData = (char *)WORLD->current_level;
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", NULL);
        BonusWinFlag = 1;
    }
}

extern i32 g_unk009c2144;

extern "C" void Arcade_DrawEndMenu(MENU *menu) {
    if (MenuStopDraw != 0) {
        return;
    }
    SmartTextEx(TTab[g_unk009c5140], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 128);
}

extern i32 hub_new_level;
extern i32 g_unk009c2144;
extern i32 g_unk009c2140;
extern i32 g_unk009c2090;
extern i32 g_unk009c26c4;
extern char *g_unk009c3cec;
extern i32 bonusmodearcade;

extern i32 hub_new_level;
extern i32 g_unk009c2144;
extern i32 g_unk009c2140;
extern i32 g_unk009c2090;
extern i32 g_unk009c26c4;
extern char *g_unk009c3cec;
extern i32 bonusmodearcade;

struct HubLevelData {
    u8 unk_00[0xab];
    i8 area; // 0xab
    u8 unk_ac[0x148 - 0xac];
};

void HubInitBonusMode(void) {
    g_unk009c2144 = 0;
    g_unk009c2140 = ((HubLevelData *)LDataList)[hub_new_level].area;
    g_unk009c2090 = *(i8 *)(ADataList + g_unk009c2140 * 0xac + 0x8a);
    g_unk009c26c4 = 0;
    if (g_unk009c3cec != 0 && ((HubLevelData *)LDataList)[hub_new_level].area == *(u8 *)(g_unk009c3cec + 0x80)) {
        bonusmodearcade = 1;
    } else {
        bonusmodearcade = 0;
    }
}

#include "lb1/gameapi/area_unk.h"

extern i16 g_unk009c5100;
extern i16 g_unk009c5104;
extern i16 g_unk009c5108;

struct EDATA_s {
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    i16 area_ids[10];
    u8 pad18[0x19 - 0x18];
    u8 regular_areas;
    u8 index; // 0x1a
    u8 pad1b;
};

i32 FUN_0061fcd0(struct EDATA_s *o, u32 mask, u32 value);
i32 FUN_006157a0(COLLECTION_s *list, u32 mask, u32 value, i16 *out, int *a, int *b, i32 c);

struct COLLECTION_s {
    COLLECTID *list; // 0x00
    u16 columns;     // 0x04
    u16 count;       // 0x06
    void *title;     // 0x08
    char *name;      // 0x0c
    f32 scale;       // 0x10
    u16 unlisted;    // 0x14
    u8 flags;        // 0x16
    u8 pad17;        // 0x17
};

// from lb1 batman/hub_unk.cpp
void HubDrawBonusModeMenu(i32 selected, f32 alpha) {
    if (bonusmodearcade != 0) {
        HubDrawArcadeMenu(selected, alpha);
        return;
    }
    char text[3][128];
    i32 count;
    if (g_unk009c2090 != -1) {
        NuStrCpy(text[0], TTab[g_unk009c5100]);
        NuStrCpy(text[1], TTab[g_unk009c5104]);
        NuStrCpy(text[2], TTab[g_unk009c5108]);
        const i32 character_area = FUN_0061fcd0(&((EDATA_s *)EDataList)[g_unk009c2090], 5, 4);
        const i32 vehicle_area = FUN_0061fcd0(&((EDATA_s *)EDataList)[g_unk009c2090], 5, 5);
        if (character_area != -1) {
            const i32 name = ((AREADATA_s *)ADataList)[character_area].name_id;
            if (name != -1 && TTab[name] != NULL) {
                NuStrCat(text[1], " (");
                NuStrCat(text[1], TTab[name]);
                NuStrCat(text[1], ")");
            }
        }
        if (vehicle_area != -1) {
            const i32 name = ((AREADATA_s *)ADataList)[vehicle_area].name_id;
            if (name != -1 && TTab[name] != NULL) {
                NuStrCat(text[2], " (");
                NuStrCat(text[2], TTab[name]);
                NuStrCat(text[2], ")");
            }
        }
        count = 3;
    } else {
        NuStrCpy(text[0], TTab[g_unk009c2140 != -1 ? ((AREADATA_s *)ADataList)[g_unk009c2140].name_id : -1]);
        count = 1;
    }
    const i32 full_opacity = (i32)(alpha * 128.0);
    f32 y = (f32)(HubBonusMenuY - (count - 1) * -0.10000000149011612);
    for (i32 i = 0; i < count; ++i) {
        i32 red;
        i32 green;
        i32 blue;
        if (selected != 0 && g_unk009c2144 == i) {
            if (menu_flash != 0) {
                red = MENUFLASH0R;
                green = MENUFLASH0G;
                blue = MENUFLASH0B;
            } else {
                red = MENUFLASH1R;
                green = MENUFLASH1G;
                blue = MENUFLASH1B;
            }
            if (menu_pulsate > 0.0f) {
                red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
            }
        } else {
            red = MENUENTRYR;
            green = MENUENTRYG;
            blue = MENUENTRYB;
        }
        i32 opacity = full_opacity;
        if (i == 2 && FUN_006157a0((COLLECTION_s *)&MiniKitCollection, 0x4000000, 0x4000000, NULL, NULL, NULL, 0) < 1) {
            opacity = full_opacity / 4;
        }
        SmartTextEx(text[i], 0.0f, y, 1.0f, .7f, .7f, .7f, 0, red, green, blue, 1.7f, 1, NULL, 0, opacity);
        y = (f32)(y - 0.20000000298023224);
    }
}

static HubCollectionView *HubGetAreaCollection(i32 area) {
    i32 flags = *(i32 *)(ADataList + area * 0xac + 0x7c);
    if (flags & 1) {
        if (flags & 4) {
            return &MiniKitCollection;
        }
        return &VehicleCollection;
    }
    return &CharacterCollection;
}

HubCollectionView *Unk_InlineUser_00493200(i32 area) {
    return HubGetAreaCollection(area);
}

struct APICHARACTERMODELLIST { // size 0x4
    i16 model_id;              // 0x0
    i16 unknown_02;            // 0x2
};

extern u8 net_recievedFreePlayList;
extern i8 net_FreePlayModelCount;
extern APICHARACTERMODELLIST NetFreePlayModelList[];
extern APICHARACTERMODELLIST FreePlayModelList[];
extern APICHARACTERMODELLIST fplist[];
static i32 fpcount;
extern "C" i32 NextArea_FreePlay;

// from saga-pc legogame/hub.cpp
i32 HubCopyNetworkFreePlayList(void) {
    if (net_recievedFreePlayList == 0) {
        return 0;
    }
    fpcount = 0;
    for (i32 i = 0; i < net_FreePlayModelCount; ++i) {
        FreePlayModelList[i] = NetFreePlayModelList[i];
        if (Collection_Got(NetFreePlayModelList[i].model_id) != 0) {
            fplist[fpcount++] = NetFreePlayModelList[i];
        }
    }
    fplist[fpcount].model_id = -1;
    if (fpcount > 3) {
        for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
            i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
            const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
            const i32 second_index = (second + first) % (fpcount - 2) + 2;
            first += 2;
            const APICHARACTERMODELLIST saved = fplist[first];
            fplist[first] = fplist[second_index];
            fplist[second_index] = saved;
        }
    }
    NextArea_FreePlay = 1;
    FreePlay = 1;
    return 1;
}

extern i32 FreePlayModelCount;
extern i32 FreePlayResidentCount;
extern i32 FreePlayBonusCount;

extern HubCollectionView MiniKitCollection;
extern i16 PlayerList[3];

i32 InCollectList_Index(i32 id, void *list, i32 count);

void MakeFreePlayModelList(i32 first, i32 second, i32 area, i32 a, i32 b);

struct HubFreeLevel { // size 0x148
    u8 pad0[0xab];
    i8 area_index; // 0xab
    u8 padac[0x148 - 0xac];
};

struct HubFreeArea { // size 0xac
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xac - 0x80];
};

struct HubFreeChar { // size 0x48
    u32 unknown_00;
    u32 model_flags; // 0x4
    u8 pad8[0x48 - 8];
};

// from lb1 legogame/hub_unk.cpp
static void Hub_MakeFreePlayList(i32 first_model, i32 second_model) {
    fpcount = 0;
    const i32 area = ((HubFreeLevel *)LDataList)[hub_new_level].area_index;
    MakeFreePlayModelList(first_model, second_model, area, -1, 1);
    if ((((HubFreeArea *)(char *)ADataList)[area].flags & 5) == 5) {
        for (i32 index = 0; index < FreePlayModelCount; ++index) {
            const i32 model = FreePlayModelList[index].model_id;
            if ((((HubFreeChar *)CDataList)[model].model_flags & 0x4000000) == 0 ||
                InCollectList_Index(model, (struct CollectEntry_s *)MiniKitCollection.list, MiniKitCollection.count) == -1 ||
                model == PlayerList[0] || model == PlayerList[1] || Collection_Got(model) == 0) {
                continue;
            }
            fplist[fpcount++] = FreePlayModelList[index];
        }
    } else {
        const i32 count = FreePlayResidentCount + FreePlayBonusCount;
        for (i32 offset = 0; offset < count; ++offset) {
            const i32 index = offset + 2;
            const i32 model = FreePlayModelList[index].model_id;
            if (model == -1) {
                break;
            }
            if (area != -1) {
                if ((((HubFreeArea *)(char *)ADataList)[area].flags & 1) != 0) {
                    if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) == 0) {
                        continue;
                    }
                } else if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) != 0) {
                    continue;
                }
            }
            if (Collection_Got(model) != 0) {
                fplist[fpcount++] = FreePlayModelList[index];
            }
        }
    }
    fplist[fpcount].model_id = -1;
    if (fpcount > 3) {
        for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
            i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
            const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
            const i32 second_index = (second + first) % (fpcount - 2) + 2;
            first += 2;
            const APICHARACTERMODELLIST saved = fplist[first];
            fplist[first] = fplist[second_index];
            fplist[second_index] = saved;
        }
    }
}

struct Customiser {
    static i32 LoadAll(WORLDINFO_s *);
    static void Draw3D();
};

extern "C" f32 FRAMETIME;
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 HubIconWibbleRate[4];

// from saga-pc legogame/hub.cpp
void HubUpdateIconWibble(void) {
    for (i32 i = 0; i < 4; ++i) {
        const f32 remaining = HubIconWibbleTime[i] - FRAMETIME;
        HubIconWibbleTime[i] = remaining;
        if (remaining <= 0) {
            HubIconWibbleRate[i] = (i32)(qrand() * (1.0f / 65535.0f) * 262144.0 - 131072.0);
            HubIconWibbleTime[i] = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + 1.0);
        }
        HubIconWibbleAngle[i] = (u16)(i32)((f64)HubIconWibbleAngle[i] + (f64)HubIconWibbleRate[i] * FRAMETIME);
    }
}

struct HubCursorIcon {
    u8 pad0[0x14];
    f32 grid_x; // 0x14
    f32 grid_y; // 0x18
};

struct HubCursorCollection {
    HubCursorIcon *list; // 0x0
    u8 pad4[2];
    u16 count; // 0x6
    u8 pad8[8];
    f32 scale; // 0x10
};

extern i16 HubFreePlayModel[2];

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

extern u8 MissionPacket[];
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern f32 g_unk009c26b8[2];
extern i32 g_unk009c2120[2];
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
extern f32 MissionPlayerIconSize;

// from lb1 legogame/hub_unk.cpp
static void HubDrawIconCursors(HubCursorCollection *collection, i32 active_cursors, f32 alpha, f32 scale) {
    if (alpha <= 0.0f || scale < -0.0f) {
        return;
    }
    f32 z = 0.0f;
    for (i32 player = 1; player >= 0; --player) {
        const i32 wibble = player << 1;
        i32 model = HubFreePlayModel[player];
        i32 index = InCollectList_Index(model, (CollectEntry_s *)collection->list, collection->count);
        if (index == -1) {
            continue;
        }
        if (!Collection_Got(model)) {
            model = -1;
        }
        const i32 frame = player != 0 ? 0xcf : 0xd0;
        if (active_cursors != 0 && ((u8 *)MissionPacket)[player] != 0) {
            z = (f32)(z - 0.0024999999441206455);
            f32 size = g_unk0091146c;
            f32 amount;
            if ((u8 *)Game_OptionsSave != NULL && ((u8 *)Game_OptionsSave)[0xb] != 0) {
                size = (f32)(g_unk0091146c * 0.875);
            }
            size = (f32)(size * (collection->scale / 0.675000011920929));
            if (g_unk009c26b8[player] > 0.0f) {
                amount = g_unk009c26b8[player] / g_unk00913980;
                if (g_unk009c2120[player] == 0) {
                    amount = 1.0f - amount;
                }
                size = (f32)(size * (1.0 - (NuSinApprox(0x4000 - (i32)(amount * -32768.0)) + 1.0) * 0.5));
            } else if (g_unk009c2120[player] != 0) {
                size = 0.0f;
            }
            size *= scale;
            if (size > 0.0f) {
                amount = (f32)((collection->scale / 0.675000011920929) * (f64)0.01f);
                DrawCharIcon(model, collection->list[index].grid_x + amount * NuSinApprox(HubIconWibbleAngle[wibble]),
                             collection->list[index].grid_y + amount * NuSinApprox(HubIconWibbleAngle[wibble + 1]), z, size, frame, alpha,
                             alpha, 1, NULL);
            }
        } else {
            DrawCharIcon(model, collection->list[index].grid_x, collection->list[index].grid_y, 0.0f,
                         collection->scale * MissionPlayerIconSize * scale, frame, alpha, alpha, 1, NULL);
        }
    }
}

void Unk_InlineUser_004942f0(HubCursorCollection *collection, i32 active_cursors, f32 alpha, f32 scale) {
    HubDrawIconCursors(collection, active_cursors, alpha, scale);
}

struct HubFreePlayEntry {
    i16 id;
    u8 pad2[0x1c - 2];
};

struct HubFreePlayCollection {
    HubFreePlayEntry *list;
    u16 columns;
    u16 count;
};

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/gamelib/listman.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "nu2api/nucore/nuvuvectype.h"
struct AREADATA_s;
struct COLLECTION_s;
struct LEVELDATA_s;

LEVELDATA_s *Area_FindNextPlayLevel(i32 levelIdx);

int DivCeil(int a, int b);

void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count, f32 interval, f32 elapsed);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void InitChallenge(i32 area);

extern "C" float SeekLinearF(float current, float target, float step);

extern i32 g_unklb1x009c96b0;
extern i32 g_unk009c2128;
extern f32 g_unklb1x009c90bc;
extern f32 g_unklb1x009c90a0;
extern f32 g_unklb1x009c96b8[2];
extern f32 g_unklb1x009c9104[2];
extern i32 g_unklb1x009c9174[2];
extern i32 g_unk009c2120[2];
extern i16 HubFreePlayModel[2];
extern u8 g_unk00acc8a0[];
extern u32 g_unklb1x0095f740;
extern u32 g_unklb1x0095f744;
extern u32 g_unklb1x0095f748;
extern u32 g_unklb1x0095f74c;
extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern f32 g_unklb1x009cacb0[2];
extern f32 g_unklb1x009caca8[2];
extern f32 g_unklb1x009cacdc[2];
extern f32 g_unklb1x009cac94[2];
extern u8 g_unklb1x009cacd8[2];
extern u8 g_unklb1x009cade8[2];
extern u8 g_unklb1x009cacc8[2];
extern u8 g_unklb1x009cac8c[2];
extern f32 g_unklb1x0093f584;
extern i32 fpcount;
extern i32 g_unklb1x009c96ac;
extern i32 g_unklb1x009c5974;
extern i32 g_unk00ad1d40[2];

// from saga-pc legogame/hub.cpp
void Unk_00493790(void) {
    HubFreePlayCollection *collection;
    const i32 area = g_unklb1x009c96b0;
    if (*(u8 *)(ADataList + area * 0xac + 0x7c) & 1) {
        collection = (HubFreePlayCollection *)VehicleArea_GetCollection((AREADATA_s *)(ADataList + area * 0xac));
    } else {
        collection = (HubFreePlayCollection *)&g_unklb1x009c58b8;
    }
    const i32 count = collection->count;
    const i32 columns = collection->columns;
    i32 player;
    if (g_unklb1x009c96b8[0] > 0.0f) {
        g_unklb1x009c96b8[0] -= FRAMETIME;
    }
    if (g_unklb1x009c96b8[1] > 0.0f) {
        g_unklb1x009c96b8[1] -= FRAMETIME;
    }
    HubUpdateIconWibble();
    switch (g_unk009c2128) {
        case 0:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unklb1x009c90bc = 0.0f;
                g_unk009c2128 = 1;
                g_unklb1x009c90a0 = 0.0f;
                for (player = 0; player < 2; ++player) {
                    g_unklb1x009c9174[player] = InCollectList_Index(HubFreePlayModel[player], collection->list, collection->count);
                    if (g_unklb1x009c9174[player] == -1) {
                        g_unklb1x009c9174[player] = player;
                        if (player == 1 && g_unklb1x009c9174[0] == 1) {
                            g_unklb1x009c9174[1] = 0;
                        }
                    }
                    g_unk009c2120[player] = 0;
                }
            }
            break;
        case 1: {
            i32 exit = 0;
            const i32 rows = DivCeil(count, columns);
            i32 confirmed = 0;
            i32 active = 0;
            for (player = 0; player < 2; ++player) {
                const i32 other = (player - 1) & 1;
                i32 select = 0;
                i32 cancel = 0;
                const i32 previous = g_unklb1x009c9174[player];
                i32 index = previous;
                if (g_unk00acc8a0[player] != 0) {
                    if (GamePadStorage[player].bound_pad->digital_buttons_pressed & g_unk00933178) {
                        select = 1;
                    } else if (GamePadStorage[player].bound_pad->digital_buttons_pressed & g_unk0093317c) {
                        cancel = 1;
                    } else if (g_unk009c2120[player] == 0) {
                        const u32 held = GamePadStorage[player].left_held | GamePadStorage[player].buttons_held;
                        const u32 pressed = GamePadStorage[player].left_pressed | GamePadStorage[player].buttons_pressed;
                        i32 up = g_unklb1x0095f740 & pressed;
                        i32 up_held = g_unklb1x0095f740 & held;
                        i32 down = g_unklb1x0095f744 & pressed;
                        i32 down_held = g_unklb1x0095f744 & held;
                        i32 left = g_unklb1x0095f748 & pressed;
                        i32 left_held = g_unklb1x0095f748 & held;
                        i32 right = g_unklb1x0095f74c & pressed;
                        i32 right_held = g_unklb1x0095f74c & held;
                        if (up && down) {
                            up = down = 0;
                        }
                        if (left && right) {
                            left = right = 0;
                        }
                        if (up_held && down_held) {
                            up_held = down_held = 0;
                        }
                        if (left_held && right_held) {
                            left_held = right_held = 0;
                        }
                        MenuRepeat(&up_held, &up, &g_unklb1x009cacb0[player], &g_unklb1x009cacd8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&down_held, &down, &g_unklb1x009caca8[player], &g_unklb1x009cade8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&left_held, &left, &g_unklb1x009cacdc[player], &g_unklb1x009cacc8[player], 0.1f, FRAMETIME);
                        MenuRepeat(&right_held, &right, &g_unklb1x009cac94[player], &g_unklb1x009cac8c[player], 0.1f, FRAMETIME);
                        if (up) {
                            do {
                                index -= columns;
                                if (index < 0) {
                                    index += rows * columns;
                                    if (index >= count) {
                                        index -= columns;
                                    }
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (down) {
                            do {
                                index += columns;
                                if (index >= count) {
                                    if (index < rows * columns) {
                                        index += columns;
                                    }
                                    index -= rows * columns;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (left) {
                            do {
                                i32 column = index % columns - 1;
                                if (column < 0) {
                                    column += columns;
                                }
                                index = index / columns * columns + column;
                                if (index >= count) {
                                    index = count - 1;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        } else if (right) {
                            do {
                                i32 column = index % columns + 1;
                                if (column >= columns) {
                                    column -= columns;
                                }
                                const i32 start = index / columns * columns;
                                index = start + column;
                                if (index >= count) {
                                    index = start;
                                }
                            } while (collection->list[index].id == HubFreePlayModel[other]);
                        }
                    }
                    ++active;
                    if (g_unk009c2120[player] >= 2) {
                        ++confirmed;
                    }
                    if (select) {
                        switch (g_unk009c2120[player]) {
                            case 1:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    g_unk009c2120[player] = 2;
                                    GameAudio_PlaySfx(0x39, NULL, 0, 0);
                                }
                                break;
                            case 0:
                                if (g_unklb1x009c96b8[player] <= 0.0f && g_unk009c2120[player] == 0) {
                                    const i32 model = collection->list[g_unklb1x009c9174[player]].id;
                                    if (Collection_Got(model) != 0) {
                                        g_unk009c2120[player] = 1;
                                        g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                        GameAudio_PlaySfx(0x39, NULL, 0, 0);
                                    } else {
                                        GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                                    }
                                }
                                break;
                        }
                    }
                    if (cancel) {
                        switch (g_unk009c2120[player]) {
                            case 2:
                                if (g_unk00acc8a0[other] != 0 && g_unk009c2120[other] < g_unk009c2120[player]) {
                                    g_unk009c2120[player] = 1;
                                    GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                                }
                                break;
                            case 1:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    g_unklb1x009c9104[player] = 0.0f;
                                    g_unk009c2120[player] = 0;
                                    g_unklb1x009c96b8[player] = g_unklb1x0093f584;
                                    GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                                }
                                break;
                            case 0:
                                if (g_unklb1x009c96b8[player] <= 0.0f) {
                                    exit = 1;
                                }
                                break;
                        }
                    }
                    if (index != previous) {
                        g_unklb1x009c9174[player] = index;
                        HubFreePlayModel[player] = collection->list[index].id;
                        GameAudio_PlaySfx(0x38, NULL, 0, 0);
                        g_unklb1x009c9104[player] = 0.0f;
                    }
                }
            }
            if (confirmed == active) {
                if (netclient == 0) {
                    Hub_MakeFreePlayList(HubFreePlayModel[0], HubFreePlayModel[1]);
                } else if (HubCopyNetworkFreePlayList() == 0) {
                    break;
                }
                g_unklb1x009c90bc = 0.0f;
                g_unk009c2128 = 3;
                g_unklb1x009c90a0 = 1.0f;
            } else if (exit) {
                g_unklb1x009c90bc = 0.0f;
                g_unklb1x009c90a0 = 0.6f;
                g_unk009c2128 = 2;
                fpcount = 0;
                GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                BackupMenu();
            }
            break;
        }
        case 3:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unk009c2128 = 4;
                g_unklb1x009c90bc = 0.0f;
                g_unklb1x009c90a0 = 1.5f;
            }
            break;
        case 4:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                g_unklb1x009c5974 = 1;
                NextArea_FreePlay = 1;
                FreePlay = 1;
                if (g_unklb1x009c96ac == 0) {
                    if (g_unklb1x009c90b8 == 2) {
                        InitChallenge(*(i8 *)(NewLData + 0xab));
                    }
                } else if (g_unklb1x009c96ac == 1 && bonusmodearcade != 0) {
                    Arcade = 1;
                    g_unk00ad1d40[0] = 0;
                    g_unk00ad1d40[1] = 0;
                }
                Hub_StartLevelEntry((char *)Area_FindNextPlayLevel(*(i16 *)(LDataList + hub_new_level * 0x150 + 0x62)));
            }
            break;
        case 2:
            g_unklb1x009c90bc += FRAMETIME;
            if (g_unklb1x009c90bc >= g_unklb1x009c90a0) {
                FUN_lb1x004935c0();
            }
            break;
    }
    for (player = 0; player < 2; ++player) {
        if (g_unk009c2128 == 1) {
            g_unklb1x009c9104[player] = SeekLinearF(g_unklb1x009c9104[player], 1.0f, FRAMETIME + FRAMETIME);
        } else {
            g_unklb1x009c9104[player] = 0.0f;
        }
    }
}

void FUN_00494630(WORLDINFO_s *wi, i32 unused) {
    Customiser::LoadAll(wi);
}

extern "C" i32 AREACOUNT;
struct MINIKIT;

struct HubMiniKitArea {
    u8 unk_00[0x7c];
    u32 flags; // 0x7c
    u8 unk_80[0x8e - 0x80];
    i16 minikit_id; // 0x8e
    u8 unk_90[0xac - 0x90];
};

void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *end, i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *end);

// from lb1 batman/hub_unk.cpp
void FUN_00494640(WORLDINFO_s *world, variptr_u *buf, variptr_u *end) {
    i32 i;
    u32 size;
    buf->addr = (buf->addr + 3) & ~3u;
    UAT(world, 0x2bbc, void *) = buf->void_ptr;
    buf->addr = (AREACOUNT * 0x80 + buf->addr + 3) & ~3u;
    UAT(world, 0x2998, MINIKIT **) = (MINIKIT **)buf->void_ptr;
    size = AREACOUNT * 4;
    memset(UAT(world, 0x2998, MINIKIT **), 0, size);
    buf->addr += size;
    for (i = 0; i < AREACOUNT; i++) {
        UAT(world, 0x2998, MINIKIT **)[i] = 0;
    }
    for (i = 0; i < AREACOUNT; i++) {
        UAT(world, 0x2998, MINIKIT **)[i] = 0;
        HubMiniKitArea *area = &((HubMiniKitArea *)ADataList)[i];
        i32 count;
        if (area->flags & 0x10) {
            count = 10;
        } else {
            count = 0;
        }
        i32 id = area->minikit_id;
        if (count > 0 && id != -1) {
            UAT(world, 0x2998, MINIKIT **)[i] = (MINIKIT *)buf->void_ptr;
            buf->addr += 0x18;
            MiniKit_Load(UAT(world, 0x2998, MINIKIT **)[i], id, buf, end, 0);
            if (UAT(UAT(world, 0x2998, MINIKIT **)[i], 0, i32) != 0) {
                MiniKit_InitPieces(UAT(world, 0x2998, MINIKIT **)[i], 10, buf, end);
                UAT(UAT(world, 0x2998, MINIKIT **)[i], 9, u8) = i;
            } else {
                UAT(world, 0x2998, MINIKIT **)[i] = 0;
                buf->addr -= 0x18;
            }
        }
    }
}

// Raw view of the hub's WORLDINFO_s: only what the mini-kit code touches.
struct HubMkLevel {
    u16 pad0[0x62 / 2];
    i16 id; // 0x62
};

struct HubMkPiece {
    nuhspecial_s special;
    numtx_s matrix; // 0x0c
    u8 pad4c[0x66 - 0x4c];
    u8 enabled; // 0x66
    u8 pad67;
};

struct MINIKIT {
    u32 pad0;
    HubMkPiece *pieces; // 4
    u8 piece_count;     // 8
    u8 pad9[3];
    nuhspecial_s shadow; // 0xc
};

struct HubMkWorld {
    u32 pad0[0x12c / 4];
    HubMkLevel *current_level; // 0x12c
    u8 pad130[0x2998 - 0x130];
    MINIKIT **minikits; // 0x2998, one per area
    u8 pad299c[0x2ad8 - 0x299c];
    void *gizmo_sys; // 0x2ad8
    u32 pad2adc[(0x2bf0 - 0x2b10) / 4];
    f32 *area_entries; // 0x2bbc, 0x80 bytes per area
};

extern "C" i32 AREACOUNT;
extern LEVELDATA_s *BatcaveLevels[6];
struct nulstnode_s *bgGetProcActive(void);

struct StreamState00ab39d0 {
    i32 abort;   // 0x0
    f32 timer;   // 0x4
    i32 target;  // 0x8
    i32 current; // 0xc, waiting_for_level
};

extern StreamState00ab39d0 g_unk00aae250;
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *end, i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *end);

struct HubAreaEnt {
    f32 x, y, z; // 0x00
    f32 f0c, f10;
    i32 r14, r18, r1c, r20, r24, r28, r2c, r30;
    i16 ang; // 0x34
    i16 s36, s38, s3a;
    u8 b3c, b3d;
    i8 shadow; // 0x3e
    u8 pad3f;
    u32 pad40[(0x6c - 0x40) / 4];
    f32 f6c, f70, f74, f78;
    u32 pad7c;
};

extern "C" i32 AREACOUNT;

// Raw views for the hub area entry setup.
struct HubAreaBox {
    u32 pad0[4];
    f32 a10;
    f32 pad14;
    f32 a18;
    f32 a1c;
    u32 pad20;
    f32 a24;
};

struct HubAreaBoxRef {
    HubAreaBox *box;
};

struct HubPosHolder {
    u32 pad0[2];
    f32 *pos; // 0x8, position at +0xc
};

struct HubAreaInfo95f40 {
    u32 pad0[0xe];
    u8 pad38[0x44 - 0x38];
    HubAreaBoxRef *gizmo; // 0x44
    HubPosHolder *holder; // 0x48
};

HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern "C" void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern "C" const f64 GameObjectNearFloorNoFloorHeight;
extern "C" i32 ShadowInfo(void);

// from lb1 legogame/hub_unk.cpp
void Unk_004947d0(HubMkWorld *w) {
    HubAreaEnt *e = (HubAreaEnt *)w->area_entries;
    i32 i;
    if (e != 0 && (i = 0, 0 < AREACOUNT)) {
        do {
            HubAreaInfo95f40 *info = (HubAreaInfo95f40 *)HubAreaInfo_FindFromAreaIndex(i);
            u32 *p;
            i32 ang;
            f32 h;
            e->y = 2000000.0f;
            e->f0c = 0.0f;
            e->f10 = 0.0f;
            e->shadow = -1;
            if (info != 0 && info->gizmo != 0) {
                HubAreaBox *b = info->gizmo->box;
                ang = NuAtan2D(b->a1c - b->a10, b->a24 - b->a18) + 0x8000;
            } else {
                ang = qrand();
            }
            e->ang = (i16)ang;
            if (g_unk009c2134 == 0 && info != 0) {
                if (info->gizmo != 0) {
                    p = (u32 *)GizmoGetPos((GIZMOSYS_s *)w->gizmo_sys, (GIZMO_s *)info->gizmo);
                    if (p != 0) {
                        ((u32 *)e)[0] = p[0];
                        ((u32 *)e)[1] = p[1];
                        ((u32 *)e)[2] = p[2];
                    }
                } else if (info->holder != 0) {
                    p = (u32 *)(info->holder->pos + 3);
                    ((u32 *)e)[0] = p[0];
                    ((u32 *)e)[1] = p[1];
                    ((u32 *)e)[2] = p[2];
                }
            }
            h = GameShadow(0, (nuvec_s *)e, 5.0f, -1);
            if (h != GameObjectNearFloorNoFloorHeight) {
                e->y = h;
                e->shadow = (i8)ShadowInfo();
                if (e->shadow < 0 || e->shadow >= 0x20) {
                    e->shadow = -1;
                }
            }
            e->r14 = qrand();
            e->r1c = qrand();
            e->r24 = qrand();
            e->r2c = qrand();
            e->r18 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r20 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r28 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
            e->r30 = (i32)((f32)qrand() * (1.0f / 65535.0f) * 10922.0 + 10922.0);
            e->f74 = 0.0f;
            e->f6c = 0.0f;
            e->f78 = 0.0f;
            e->s3a = e->ang;
            e->f70 = 0.0f;
            e->s36 = 0;
            e->s38 = 0;
            e->b3d = 0;
            e->b3c = 0;
            i++;
            e++;
        } while (i < AREACOUNT);
    }
}

struct HubMiniKitDisplay {
    nuvec_s position; // 0x00
    f32 scale;        // 0x0c
    u8 unk_10[0x2c - 0x10];
    i32 bob_angle; // 0x2c
    u8 unk_30[0x40 - 0x30];
    nuvec_s centre;  // 0x40
    nuvec_s min;     // 0x4c
    nuvec_s max;     // 0x58
    f32 radius;      // 0x64
    f32 half_height; // 0x68
    f32 offset_x;    // 0x6c
    f32 offset_z;    // 0x70
    u8 unk_74[0x80 - 0x74];
};

struct HubCharacterSize {
    u8 unk_00[0x30];
    f32 radius; // 0x30
    f32 bottom; // 0x34
    f32 top;    // 0x38
    u8 unk_3c[0x48 - 0x3c];
};

extern f32 g_unk00938abc;
struct HUBAREAINFO_s;
HUBAREAINFO_s *HubAreaInfo_FindFromAreaIndex(i32 index);

// from lb1 batman/hub_unk.cpp
static i32 FUN_00494a70(i32 index, WORLDINFO_s *world) {
    i32 id = UAT(ADataList, index * 0xac + 0x8e, i16);
    if (id == -1 || UAT(world, 0x2bbc, HubMiniKitDisplay *) == 0) {
        return 0;
    }
    HubMiniKitDisplay *kit = &UAT(world, 0x2bbc, HubMiniKitDisplay *)[index];
    HUBAREAINFO_s *info = HubAreaInfo_FindFromAreaIndex(index);
    f32 bottom = ((HubCharacterSize *)CDataList)[id].bottom;
    f32 top = ((HubCharacterSize *)CDataList)[id].top;
    f32 radius = ((HubCharacterSize *)CDataList)[id].radius;
    kit->radius = radius;
    f32 height = (top - bottom) / (radius * 2.0);
    kit->half_height = height;
    f32 x = kit->offset_x + kit->position.x;
    kit->centre.x = x;
    f32 z = kit->offset_z + kit->position.z;
    kit->centre.z = z;
    f32 y = (top + bottom) * 0.5 + kit->position.y;
    kit->centre.y = y;
    f32 scale = kit->scale;
    y = y + (1.0f - (1.0f + NuSinApprox(0x4000 - (i32)(scale * -32768.0))) * 0.5) * g_unk00938abc;
    kit->centre.y = NuSinApprox(kit->bob_angle) * 0.025f * scale + y;
    f32 lift = info ? UAT(info, 0x18, f32) : 0.0f;
    kit->centre.y = kit->centre.y + lift;
    kit->min.x = x - radius;
    kit->max.x = x + radius;
    kit->min.y = kit->centre.y - height * radius;
    kit->max.y = kit->centre.y + height * radius;
    kit->min.z = z - radius;
    kit->max.z = z + radius;
    return 1;
}

i32 Unk_InlineUser_00494a70(i32 index, WORLDINFO_s *world) {
    return FUN_00494a70(index, world) + FUN_00494a70(index + 1, world);
}

struct HubMiniKit {
    nuvec_s position;
    f32 scale;
    f32 scale_target;
    i32 phase_x_14;
    i32 phase_x;
    i32 rate_x;
    i32 phase_y;
    i32 rate_y;
    i32 phase_z;
    i32 rate_z;
    i32 phase_rotation;

    union {
        i32 rate_rotation;

        struct {
            u8 pad34_36[0x2];
            u16 rotation_velocity_36;
        };
    };

    u16 rotation;
    u16 rotation_velocity;

    union {
        u16 tilt;

        struct {
            u8 pad3c_3d[0x1];
            u8 target_count_3d;
        };
    };

    u16 target_rotation;
    u8 displayed_count;
    u8 target_count;
    i8 shadow_surface;
    u8 pad43[0x44 - 0x43];

    union {
        struct {
            nuvec_s center;
            nuvec_s min;
            nuvec_s max;
        };

        struct {
            u8 pad44_4c[0x8];
            nuvec_s min_4c;
            nuvec_s max_58;
            f32 radius_64;
        };
    };

    f32 radius;
    f32 height;
    f32 offset_x;
    f32 offset_z;
    f32 velocity_x;
    f32 velocity_z;
    f32 glow;
};

extern f32 g_unk0096685c;

// from lb1 legogame/hub_unk.cpp
// index in eax in the original.

extern i32 g_unk009c26f4;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern i32 HubMiniKitArea;

// from lb1 legogame/hub_unk.cpp
i32 Unk_00494c70(void) {
    if (g_unk009c2134 != 0) {
        return g_unk009c26f4;
    }
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(HubMiniKitArea);
    if (info) {
        return *(i32 *)((char *)info + 0x48);
    }
    return 0;
}

struct MINIKIT;

struct GameObject_s;

struct nuhspecial_s;

void Unk_00494cb0(void) {
}
struct nuhspecial_s;

i32 Unk_00494cc0(void) {
    return GetMenuID();
}

extern i32 g_unk009c2738;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 g_unk00938a94;
extern struct TIMER_s g_unk00a90c38;
extern const f32 g_unk0081e574;
extern f32 g_unk00938a8c;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;

// from lb1 legogame/hub_unk.cpp
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha) {
    char buf[128];
    u16 ang;
    f32 v;
    const i32 idx = g_unk009c2738 != 0 ? 0xfc : 0xf8;
    g_unk009c2738 = 0;
    if (total == 1) {
        NuStrCpy(buf, count == total ? "$" : "X");
    } else {
        sprintf(buf, "%i/%i", count, total);
    }
    Text3DEx(buf, x, y, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    ang = (u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed, g_unk0081e574) * 0.25 * 65536.0);
    v = NuSinApprox((i32)(alpha * 16384.0)) * g_unk00938a8c;
    DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, (u16)(i32)(NuSinApprox(ang * 2) * 1820.0), ang, 0,
                             (nuhspecial_s *)((char *)WORLD->lev_objs + idx * 16), 2);
    if (idx == 0xf8) {
        char *p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xf9e) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 15.0f)) / 15.0 * -65536.0),
                                     (nuhspecial_s *)(p + 0xf90), 2);
        }
        p = (char *)WORLD->lev_objs;
        if (*(u8 *)(p + 0xfae) != 0) {
            DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, v, v, v, 0, 0,
                                     (u16)(i32)((f64)(NuFmod(GameTimer.time_elapsed, 15.0f)) / 15.0 * 65536.0), (nuhspecial_s *)(p + 0xfa0),
                                     2);
        }
    }
}

// TCS layout, from saga-pc legoapi/core/input/timer.h
extern struct TIMER_s g_unk00a90c38;
extern const f32 g_unklb1x008513fc;
extern f32 PANEL_REDBRICKSCALE;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;
extern "C" int sprintf(char *buf, const char *fmt, ...);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 g_unk00938a94;

// from lb1 legogame/hub_unk.cpp
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total) {
    char text[32];
    u16 rotation = (u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed, g_unklb1x008513fc) * 0.25 * 65536.0);
    f32 scale = NuSinApprox((i32)(alpha * 16384.0)) * PANEL_REDBRICKSCALE;
    if (object != -1) {
        DrawPanel3DObjectNoAlpha(x, g_unk00938a90 + y - g_unk00938a98, 1.0f, scale, scale, scale,
                                 (u16)(-910 - (i32)(NuSinApprox(rotation * 2) * -1820.0)), rotation, 0,
                                 (nuhspecial_s *)((char *)WORLD->lev_objs + object * 16), 2);
    }
    if (count > -1 && total > -1) {
        if (total == 1) {
            NuStrCpy(text, count == total ? "$" : "X");
        } else {
            sprintf(text, "%i/%i", count, total);
        }
        Text3DEx(text, x, y, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
    }
}

struct HubWmArea {
    u32 pad0[0x60 / 4];
    i16 levels[0xe];
    u32 pad7c;
    u8 area; // 0x80
    u8 pad81[0x84 - 0x81];
};

struct HubWmDisp {
    u32 pad0[0x954 / 4];
    HubWmArea *sel; // 0x954
};
class InteractiveDisplay;

struct InteractiveDisplayManager {
    static HubWmDisp *IsDisplayOfClassInteractiveMode(char const *name);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
};

extern u8 HubEpisodeBlue;
i32 Episode_CountOpenAreas(i32 episode, i32 area);
extern i32 g_unk00aab2e0;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern i16 g_unk009c5288;
extern i16 g_unk009c528c;
extern i32 GOLDBRICKPOINTS;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 g_unk00aab330;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
extern i16 g_unk009c50e8;

// from lb1 legogame/hub_unk.cpp
void FUN_004953f0(f32 phase, i32 area_index, i32 flag) {
    char *area = (char *)ADataList + area_index * 0xac;
    const i32 alpha = (i32)(phase * 128.0);
    SmartTextEx(TTab[*(i16 *)(area + 0x78)], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    if (((HubMenuGame *)&Game)->area_save[area_index].area_complete != 0 && (*(u8 *)(area + 0x7c) & 4) == 0) {
        char text[128];
        f32 x;
        Episode_CountOpenAreas(*(i8 *)(area + 0x8a), area_index);
        if ((*(u8 *)(area + 0x7c) & 0x10) != 0) {
            if (g_unk00aab2e0 != 0) {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[0] != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c5288], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
                x = HubAreaPanelX[4];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[1] != 0 ? "$" : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c528c], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
                }
            } else {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                                 1.0f, 0);
                    NuStrCpy(text, ((HubMenuGame *)&Game)->area_save[area_index].done[0] != 0 ||
                                           ((HubMenuGame *)&Game)->area_save[area_index].done[1] != 0
                                       ? "$"
                                       : "X");
                    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f,
                             (u8)(phase * 128.0));
                }
            }
            x = HubAreaPanelX[0];
            if (x > -99.0f) {
                Hub_DrawMiniKitCount(((HubMenuGame *)&Game)->area_save[area_index].minikit_count, x, HubEpisodeTitleY, 10, phase);
            }
            x = HubAreaPanelX[2];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0xff, x, HubEpisodeTitleY, phase, ((HubMenuGame *)&Game)->area_save[area_index].flags & 1, 1);
            }
        }
        if (GOLDBRICKPOINTS > 0) {
            x = HubAreaPanelX[3];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(0x100, x, HubEpisodeTitleY, phase, EpGoldBrickCount, EpGoldBrickTotal);
            }
        }
        if (g_unk00aab330 != 0) {
            x = HubAreaPanelX[5];
            if (x > -99.0f) {
                g_unk009c2738 = 1;
                Hub_DrawMiniKitCount(EpCharKitCount, x, HubEpisodeTitleY, EpCharKitTotal, phase);
            }
        }
    } else if (*(i8 *)(area + 0x8b) != -1 && (*(i32 *)(area + 0x7c) & 0x14) == 0x10) {
        char text[128];
        sprintf(text, "%s %i", TTab[g_unk009c50e8], *(i8 *)(area + 0x8b) + 1);
        SmartTextEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, HubEpisodeRed,
                    HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    }
}

extern HUBAREAINFO_s *HubAreaInfo_FindFromAreaIndex(i32 area);
extern i16 g_unk009c50e8;
extern i16 tUNKNOWN;
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha);

// from lb1 batman/hub_unk.cpp
static void Hub_DrawMiniKitPanel(i32 index, f32 phase) {
    char title[128];
    HUBAREAINFO_s *info = HubAreaInfo_FindFromAreaIndex(index);
    char *area = (char *)ADataList + index * 0xac;
    const i32 alpha = (i32)(phase * 128.0);
    f32 scale;
    char *text;
    if (UAT(&Game, index * 16 + 0x7832, u8) != 0) {
        scale = HubEpisodeTitleSize;
        const i32 kit = UAT(area, 0x8e, i16);
        if (kit != -1 && UAT(CDataList, kit * 0x48, i32) != -1 && UAT(CDataList, kit * 0x48, i32) != tUNKNOWN) {
            SmartTextEx(TTab[UAT(CDataList, kit * 0x48, i32)], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                        HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
        } else if (info != NULL && UAT(info, 0x22, i16) != -1) {
            SmartTextEx(TTab[UAT(info, 0x22, i16)], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                        HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
        }
        sprintf(title, "(%s)", TTab[UAT(area, 0x78, i16)]);
        text = title;
    } else if (UAT(&Game, index * 16 + 0x7831, u8) > 0) {
        scale = HubEpisodeSubtitleSize;
        Hub_DrawMiniKitCount(UAT(&Game, index * 16 + 0x7831, u8), 0.0f, HubEpisodeTitleY, 10, phase);
        text = TTab[UAT(area, 0x78, i16)];
    } else if (g_unk009c2134 != 0) {
        const i32 episode = UAT(area, 0x8a, i8);
        if (episode != -1 && UAT(area, 0x8b, i8) != -1) {
            scale = HubEpisodeSubtitleSize;
            Hub_DrawMiniKitCount(UAT(&Game, index * 16 + 0x7831, u8), 0.0f, HubEpisodeTitleY, 10, phase);
            sprintf(title, "%s, %s %i", TTab[UAT(EDataList, episode * 0x1c, i16)], TTab[g_unk009c50e8],
                    UAT(ADataList, index * 0xac + 0x8b, i8) + 1);
            text = title;
        } else {
            return;
        }
    } else if (UAT(&Game, index * 16 + 0x782e, u8) != 0) {
        scale = HubEpisodeSubtitleSize;
        Hub_DrawMiniKitCount(UAT(&Game, index * 16 + 0x7831, u8), 0.0f, HubEpisodeTitleY, 10, phase);
        sprintf(title, "%s", TTab[UAT(area, 0x78, i16)]);
        text = title;
    } else {
        return;
    }
    if (scale > 0.0f && text != NULL) {
        SmartTextEx(text, 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1,
                    NULL, 0, alpha);
    }
}

extern i16 tUNKNOWN;
extern u8 HubEpisodeBlue;
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha);
extern i32 g_unk009c9130;
extern i16 g_unk009c50e8;

extern f32 g_unk009c26fc;
extern GAMEPAD_s GamePad[64];
extern u32 g_unk0093317c;
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern i32 g_unk009c2700;
extern i32 g_unk009c26cc;
extern AREASAVE_s *Game_AreaSave;
extern f32 CoinTotalScale;
extern i32 g_unk009c2708;

// from lb1 legogame/hub_unk.cpp
void FUN_00496130(MENU *menu) {
    if (g_unk009c26fc <= 0.0f) {
        for (i32 i = 0; i < 2; i++) {
            if (((u8 *)MissionPacket)[i] == 0) {
                continue;
            }
            if ((GamePad[i].buttons_pressed & g_unk0093317c) != 0) {
                MakeMenuPacket();
                Hint_CancelCurrent();
                BackupMenu();
                g_unk009c2700 = 0;
            }
            if (menu->confirm_pressed != 0) {
                if (menu->selected_item == 0) {
                    *(i32 *)(((u8 *)&Game) + 0x7d38) -= g_unk009c26cc;
                    ((u8 *)Game_AreaSave)[HubMiniKitArea * 16 + 8] = 1;
                    *(u16 *)(((u8 *)&Game) + 0x7d48) += 1;
                    CoinTotalScale = 1.5f;
                    g_unk009c2708 += 1;
                    PlaySfx("Shop_BuyCheat", 0);
                    g_unk009c2700 = 0;
                    BackupMenu();
                } else {
                    g_unk009c2700 = 0;
                    BackupMenu();
                }
            }
        }
    }
}

struct InteractiveDisplay;

extern u8 HubEpisodeBlue;
i32 Episode_CountOpenAreas(i32 episode, i32 area);
extern i32 g_unk00aab2e0;
void FUN_004deae0(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, u16 d);
extern f32 g_unk00938a90;
extern f32 g_unk00938a98;
extern f32 g_unk00938a94;
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total, f32 alpha);
extern i32 GOLDBRICKPOINTS;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 g_unk009c2738;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
extern i16 g_unk009c50e8;

struct InteractiveDisplay;
struct HubWmDisp;

extern u8 HubEpisodeBlue;
extern f32 goldbricktime;
extern f32 cointotaltime;
extern f32 statstime;

struct HubResetAreaData {
    u8 pad0[0x80 - 0x0];
    u8 area; // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode; // 0x8a
};

struct HubResetGizObj {
    u8 pad0[0xc4 - 0x0];
    u32 flags; // 0xc4
};

struct HubResetGizRef {
    HubResetGizObj *obj;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubResetArea {
    char *area; // 0x00
    u8 pad4[0x10 - 0x4];
    char *special; // 0x10
    u8 pad14[0x2c - 0x14];
    HubResetAreaData *areadata; // 0x2c
    HubResetGizRef *gizmo;      // 0x30
    nuhspecial_s sp;            // 0x34
    u8 pad40[0x4c - 0x40];
};

// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubResetEpisode {
    i16 episode; // 0x00
    u8 pad2[0x14 - 2];
    u8 b14; // 0x14
    u8 pad15[0x1c - 0x15];
    HubResetGizRef *gizmo; // 0x1c
    nuhspecial_s sp;       // 0x20
    u8 pad2c[0x3c - 0x2c];
};

struct HubResetLight {
    i32 type; // 0x00
    u8 pad4;
    u8 b5; // 0x05
};

// from saga-pc legogame/hub.cpp
extern "C" void Hub_ClearStats(void) {
    statstime = 0.0f;
    cointotaltime = 0.0f;
    goldbricktime = 0.0f;
}

extern i32 HubMiniKitArea;
extern f32 HubMiniKitPanelTime;
extern i32 HubEpisode;
extern f32 HubStatsTime;
extern i32 HubLastArea;
extern f32 HubEpisodeTime;
extern i32 HubArea;
extern f32 HubAreaTime;

struct Hub4988f0Inner {
    char pad0[4];
    i16 areas[10]; // 0x04
    u8 pad18;
    u8 count;   // 0x19
    u8 episode; // 0x1a
};

struct Hub4988f0Obj {
    char pad0[0x15];
    u8 cursor; // 0x15
    char pad16[2];
    Hub4988f0Inner *inner; // 0x18
};

extern "C" LEVELDATA_s *HUB_LDATA;

struct STATUSCOLLECT_s {
    u16 completion_points; // 0x00
};

extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;
extern "C" i32 HubCompletionPoints;
extern "C" GameObject_s *Player[8];

// from saga-pc legogame/hub.cpp
i32 Percent_UpdateHint(HINT *hint) {
    if (hint->unknown_15[1] == 0 && WORLD->current_level == HUB_LDATA && g_unk00ac16a0 == 0.0f && CustomiserCompletionSave != NULL &&
        CustomiserCompletionSave->completion_points >= HubCompletionPoints) {
        i32 nearby = 0;
        i32 active = 0;
        i32 index;
        for (index = 0; index < 2; ++index) {
            GameObject_s *object = Player[index];
            if (object != NULL && (object->flags1fc & 0x80) != 0) {
                ++active;
                if (NuVecXZDistSqr(&object->position, &g_unk009139e8, NULL) < 4.0f) {
                    ++nearby;
                }
            }
        }
        if (active > 0 && nearby == active) {
            hint->colour_index = 4;
            return 1;
        }
    }
    return 0;
}

extern LEVELDATA_s *BatcaveLevelE;

extern u8 g_unk009ad3c9;

// from lb1 legogame/hub_unk.cpp
i32 Unk_00496330(HINT *hint) {
    if (hint->unknown_15[1] == 0 && WORLD->current_level == BatcaveLevelE && FadeSys.fade == 0.0f && g_unk009ad3c9 != 0) {
        hint->colour_index = 4;
        return 1;
    }
    return 0;
}

struct HubEpisodeEntry {
    i16 name_id; // 0x00
    i16 text_id; // 0x02
    u8 unk_04[0x1c - 4];
};

extern i32 EpCompleteCount;
extern i32 EpStoryBuildUpCount;
extern i32 EpStoryBuildUpTotal;
extern i32 EpFreePlayBuildUpCount;
extern i32 EpFreePlayBuildUpTotal;
extern i32 EpBuildUpCount;
extern i32 EpBuildUpTotal;
extern i32 EpMiniKitCount;
extern i32 EpMiniKitTotal;
extern i32 EpRedBrickCount;
extern i32 EpRedBrickTotal;

// from lb1 batman/hub_unk.cpp
static void Hub_DrawEpisodeStats(i32 index, f32 phase) {
    char text[256];
    HubEpisodeEntry *episode = &((HubEpisodeEntry *)EDataList)[index];
    i32 alpha = (i32)(128.0 * phase);
    Episode_CountOpenAreas(index, -1);
    if (EpCompleteCount == 0) {
        if (episode->name_id != -1) {
            SmartTextEx(TTab[episode->name_id], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize,
                        0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
        }
    } else {
        if (g_unk00aab2e0) {
            f32 x = HubAreaPanelX[1];
            if (x > -99.0f) {
                FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f,
                             0);
                sprintf(text, "%i/%i", EpStoryBuildUpCount, EpStoryBuildUpTotal);
                Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                SmartTextEx(TTab[g_unk009c5288], x, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                            HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                            HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
            }
            f32 x2 = HubAreaPanelX[4];
            if (x2 > -99.0f) {
                FUN_004deae0(x2, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f,
                             1.0f, 0);
                sprintf(text, "%i/%i", EpFreePlayBuildUpCount, EpFreePlayBuildUpTotal);
                Text3DEx(text, x2, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
                SmartTextEx(TTab[g_unk009c528c], x2, HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f, HubTrueJediLabelScale,
                            HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                            HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)((f32)HubTrueJediTypeAlpha * phase));
            }
        } else {
            f32 x = HubAreaPanelX[1];
            if (x > -99.0f) {
                FUN_004deae0(x, HubEpisodeTitleY + g_unk00938a90 - g_unk00938a98, 100, 100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f,
                             0);
                sprintf(text, "%i/%i", EpBuildUpCount, EpBuildUpTotal);
                Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00938a94, g_unk00938a94, g_unk00938a94, 0, 0xff, 0, 0x7f, alpha);
            }
        }
        f32 px = HubAreaPanelX[0];
        if (px > -99.0f) {
            Hub_DrawMiniKitCount(EpMiniKitCount, px, HubEpisodeTitleY, EpMiniKitTotal, phase);
        }
        px = HubAreaPanelX[2];
        if (px > -99.0f) {
            Hub_DrawImportantBrick(0xff, px, HubEpisodeTitleY, phase, EpRedBrickCount, EpRedBrickTotal);
        }
        px = HubAreaPanelX[3];
        if (px > -99.0f) {
            Hub_DrawImportantBrick(0x100, px, HubEpisodeTitleY, phase, EpGoldBrickCount, EpGoldBrickTotal);
        }
        px = HubAreaPanelX[5];
        if (px > -99.0f) {
            g_unk009c2738 = 1;
            Hub_DrawMiniKitCount(EpCharKitCount, px, HubEpisodeTitleY, EpCharKitTotal, phase);
        }
    }
    if (episode->text_id != -1) {
        SmartTextEx(TTab[episode->text_id], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                    HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    }
}

// Episode data entries (32 bytes).

extern i32 EpCompleteCount;
extern i32 EpStoryBuildUpCount;
extern i32 EpStoryBuildUpTotal;
extern i32 EpFreePlayBuildUpCount;
extern i32 EpFreePlayBuildUpTotal;
extern i32 EpBuildUpCount;
extern i32 EpBuildUpTotal;
extern i32 EpMiniKitCount;
extern i32 EpMiniKitTotal;
extern i32 EpRedBrickCount;
extern i32 EpRedBrickTotal;

void Hub_DrawEpisodeStats(i32 index, f32 phase);

i32 Unk_00496bd0() {
    i32 id = GetMenuID();
    if (id == 13 || id == 12 || id == 14 || id == 15 || id == 17 || id == 18 || id == 19 || id == 16 || id == 8) {
        return 1;
    }
    return 0;
}

// from saga-pc legogame/hub.cpp
extern "C" void Hub_ResetPanel(void) {
    HubAreaTime = 0.0f;
    HubArea = -1;
    HubEpisodeTime = 0.0f;
    HubLastArea = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    HubMiniKitPanelTime = 0.0f;
    HubMiniKitArea = -1;
}

extern "C" i32 AREACOUNT;

struct WMAREA_s;

class WorldMapBase {
  public:
    void SetAreaComplete(i32 area, i32 complete);
    void SetMap(i32 map);
    i32 FUN_00645970(i32 map);
    void FUN_00648220(i32 confirm);
    WMAREA_s *FUN_00646850();
    void FadeOut(f32 time);
    void ZoomFull(f32 time);

    u8 pad000[0x30];
    i32 mode; // 0x030
    u8 pad034[0x398 - 0x34];
    f32 alpha; // 0x398

    i32 IsActive() {
        return mode == 1 || mode == 2 || alpha > 0.0f;
    }
};

extern WorldMapBase g_unk00ad33c0;

void FUN_00496c60(void) {
    for (i32 i = 0; i < AREACOUNT; i++) {
        g_unk00ad33c0.SetAreaComplete(i, *(u8 *)((char *)&Game + i * 16 + 0x782e));
    }
}

extern f32 g_unk009c2748;
struct HUBEPISODEINFO_s;
extern HUBEPISODEINFO_s *g_unk00ace858;

void FUN_00496ca0(void) {
    g_unk009c2748 = 0.0f;
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0) {
        g_unk00ad33c0.SetMap(*(i16 *)g_unk00ace858);
        FUN_00496c60();
    } else {
        u8 *info = (u8 *)g_unk00ace858;
        if (((u8 *)Game_AreaSave)[*(i16 *)(*(char **)(info + 0x18) + info[0x15] * 2 + 4) * 16 + 2] == 0) {
            info[0x15] = 0;
        }
    }
}

extern AREADATA_s *g_unk009c274c;
extern i32 g_unk009c28ac;
extern f32 g_unk009c28b0;
extern f32 MissionDropInAlpha;
struct SUIT_s;
extern f32 ICONX;
extern u8 *const pMissionPacket1;
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
extern i16 g_unk009c526c;
extern i16 tBACK;
extern i16 g_unk009c58ac;
extern AREASAVE_s g_unk009aceb4[];

// from lb1 batman/hub_unk.cpp
void FUN_00496d10(void) {
    if (MenuStopDraw != 0) {
        return;
    }
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0) {
        if (g_unk00ad33c0.mode != 2) {
            g_unk009c274c = 0;
            g_unk00ad33c0.FUN_00648220(1);
        }
        AREADATA_s *sel = (AREADATA_s *)g_unk00ad33c0.FUN_00646850();
        if (sel != g_unk009c274c) {
            if (g_unk009c28ac != 1 && g_unk009c28b0 == 0.0f) {
                g_unk009c2748 = 0.0f;
                g_unk009c28ac = sel != 0;
                g_unk009c274c = sel;
            } else if (g_unk009c28ac == 0 && g_unk009c28b0 > 0.0f) {
                g_unk009c2748 = 0.0f;
                g_unk009c28ac = 2;
            }
        }
        if (g_unk009c28ac != 0) {
            if (g_unk009c28ac == 1) {
                g_unk009c28b0 = !(g_unk009c2748 / g_unk00914290 < 1.0f) ? 1.0f : g_unk009c2748 / g_unk00914290;
            } else {
                g_unk009c28b0 = 0.0f < 1.0f - g_unk009c2748 / g_unk00914290 ? 1.0f - g_unk009c2748 / g_unk00914290 : 0.0f;
            }
            if (g_unk009c28b0 == 0.0f && g_unk009c28ac == 2) {
                g_unk009c28ac = 0;
            }
            if (g_unk009c28b0 == 1.0f && g_unk009c28ac == 1) {
                g_unk009c28ac = 0;
            }
        }
        if (g_unk009c274c != 0) {
            FUN_004953f0(g_unk009c28b0, g_unk009c274c->index, -1);
        }
    } else {
        f32 y = (f32)(0.0 - (((EDATA_s *)g_unk00ace858->level)->regular_areas - 1) * -0.20000000298023224 * 0.5);
        for (i32 i = 0; i < ((EDATA_s *)g_unk00ace858->level)->regular_areas; i++, y = (f32)(y - 0.20000000298023224)) {
            i32 red;
            i32 green;
            i32 blue;
            if ((*(u8 *)((u8 *)g_unk00ace858 + 0x15)) == i) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * menu_pulsate + MENUFLASH1R * (1.0f - menu_pulsate));
                    green = (i32)(MENUFLASH0G * menu_pulsate + MENUFLASH1G * (1.0f - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * menu_pulsate + MENUFLASH1B * (1.0f - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            i32 a = ((EDATA_s *)g_unk00ace858->level)->area_ids[i];
            i32 id = ((AREADATA_s *)ADataList)[a].name_id;
            char *text = (id != -1 && TTab[id] != 0) ? TTab[id] : ((AREADATA_s *)ADataList)[a].file;
            i32 opacity = g_unk009aceb4[a].open != 0 ? 0x80 : 0x20;
            SmartTextEx(text, 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue, 1.7f, 1, NULL, 0, (i32)(f32)opacity);
        }
    }
    f64 d0 = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
    f32 a = (f32)d0;
    DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, a, a, 1, 0);
    f64 d1 = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
    a = (f32)d1;
    DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, a, a, 1, 0);
    DrawPlayerIconPrompts(MissionPacket[0], g_unk009c526c, 1.0f, -1, tBACK, -1, g_unk009c58ac, MissionPacket[1], g_unk009c526c, 1.0f, -1,
                          tBACK, -1, g_unk009c58ac);
}

extern i32 g_unk009c5870;
extern HubWmArea *g_unk009c9768;
extern i32 g_unk009c98cc;
extern f32 g_unk009c98d0;
extern f32 g_unk009c9764;
extern f32 g_unk0093f924;
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
extern Hub4988f0Obj *g_unk00acb6c8;
extern f32 MissionDropInAlpha;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, nuhspecial_s *special);
extern i32 PlayerID[2];
extern f32 ICONX;
extern u8 *const pMissionPacket1;
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g, i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
extern i16 g_unk009c526c;
extern i16 tBACK;
extern i16 g_unk009c58ac;

struct HubWmArea;

extern u8 HubMissionActive0;
extern u8 HubMissionActive1;

void HubInitSelectMode(void);

// from saga-pc legogame/hub.cpp
extern "C" void MenuInitSelectMode(MENU *) {
    HubInitSelectMode();
}

void HubInitBonusMode(void);

// from saga-pc legogame/hub.cpp
extern "C" void MenuInitBonusMode(MENU *) {
    HubInitBonusMode();
}

void Unk_00497310(void) {
}

void Unk_00497320(void) {
    Unk_00493790();
}

struct HubModelEntry {
    i16 id;
    u8 b2;
    u8 b3;
};

extern HubModelEntry Hub_ModelList[17];
extern i32 g_unk00908700;
void FUN_006012e0(HubModelEntry *list, i32 count, i32 a, i16 *out, i32 max);

void FUN_00497330(AREADATA_s *area) {
    i16 extra[16];
    i32 count;
    Hub_ModelList[0].id = PlayerID[0];
    Hub_ModelList[0].b2 = 1;
    Hub_ModelList[1].id = PlayerID[1];
    Hub_ModelList[1].b2 = 1;
    count = 2;
    if (area != 0) {
        HubModelEntry *entry = *(HubModelEntry **)((char *)area + 0xa0);
        if (entry != 0) {
            while (count < 16 && entry->id != -1) {
                Hub_ModelList[count].id = entry->id;
                Hub_ModelList[count].b2 = 1;
                Hub_ModelList[count].b3 = 0;
                count++;
                entry++;
            }
        }
    }
    Hub_ModelList[count].id = -1;
    FUN_006012e0(Hub_ModelList, count, g_unk00908700, extra, 16);
    for (i32 i = 0; extra[i] != -1 && count < 16; i++) {
        Hub_ModelList[count].id = extra[i];
        Hub_ModelList[count].b2 = 1;
        count++;
    }
    Hub_ModelList[count].id = -1;
    PlayerList[0] = Hub_ModelList[0].id;
    PlayerList[1] = Hub_ModelList[1].id;
    PlayerList[2] = -1;
}

struct HubCharInfo {
    char pad0[0x64];
    i32 flags;
    i32 bit;
};

struct HubObjView {
    char pad0[0x12c];
    HubCharInfo *info;
};

// from saga-pc legogame/hub.cpp
extern "C" i32 Hub_PanelBusy(void) {
    return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 || HubEpisode != -1;
}

f32 NuPowCached(f32 base, f32 exponent);

struct HubAreaSaveView {
    char pad0[5];
    u8 b5;
    char pad6[2];
    u8 flags7; // 0x08
    char pad9[7];
};

// from lb1 legogame/hub_unk.cpp
i32 FUN_004974c0() {
    i32 mult;
    i16 n = *(i16 *)(((u8 *)&Game) + 0x7d48);
    if (n != 0) {
        if (n >= 4) {
            mult = (i32)NuPowCached(5.0f, 4.0f);
        } else {
            mult = (i32)NuPowCached(5.0f, (f32)n);
        }
    } else {
        mult = 1;
    }
    u32 cost = (10 - ((HubAreaSaveView *)Game_AreaSave)[HubMiniKitArea].b5) * mult * 1000;
    g_unk009c26cc = cost;
    if (*(u8 *)(((u8 *)&Game) + HubMiniKitArea * 16 + 0x7832) == 0 && ((HubAreaSaveView *)Game_AreaSave)[HubMiniKitArea].flags7 == 0 &&
        *(u32 *)(((u8 *)&Game) + 0x7d38) > cost) {
        return 1;
    }
    return 0;
}

extern u32 g_unk009207e0;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x630];       // 0x000
    f32 custom_aspect;     // 0x630

    f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
    switch (g_unk009207e0) {
        case 0:
            return 4.0f / 3.0f;
        case 1:
            return 16.0f / 9.0f;
        case 2:
            return 1.6f;
        case 3:
            return custom_aspect;
        default:
            return 4.0f / 3.0f;
    }
}

extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];

void fun_lb1x00476b70() {
    for (i32 i = 0; i < 4; i++) {
        HubIconWibbleAngle[i] = qrand();
        HubIconWibbleTime[i] = 0.0f;
    }
}

struct HubAreaInfoView {
    u8 pad0[0x2c - 0x0];
    char *obj;
};

struct Area00499f20 {
    char pad0[0x7c];
    u32 flags;
};

struct World00499f20 {
    char pad0[0x130];
    Area00499f20 *area;
};

extern i32 HubArcadeScore[2];

void *FUN_0061f110(i32 *out, char ***tbl);
extern i16 g_unk009c519c;
extern i16 g_unk009c51a8;
extern i16 *g_unk00ad1d54;
extern f32 g_unk00a90c40;

void FUN_004df250(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

void HubDrawArcadeStats(f32 alpha) {
    const i32 menu = GetMenuID();
    const f64 alpha_scaled = alpha * 128.0;
    SmartTextEx(TTab[g_unk009c519c], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)alpha_scaled);
    i32 first;
    i32 second;
    if (menu == -1) {
        first = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0;
        second = Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
    } else {
        first = HubMissionActive0;
        second = HubMissionActive1;
    }
    FUN_004df250(STATSPOSY, first, second, alpha, HubArcadeScore);
    i32 text;
    if (GetMenuID() == 0x12) {
        if (bonusmodearcade == 0 || g_unk009c2144 != 4) {
            return;
        }
        i32 unavailable;
        if (FUN_0061f110(&unavailable, HubArcadeLevels) != NULL || unavailable != 1) {
            return;
        }
        text = g_unk009c51a8;
    } else {
        if (menu != -1 || Arcade_BothPlayersActive() != 0) {
            return;
        }
        if (g_unk00ad1d54 == NULL) {
            return;
        }
        text = *g_unk00ad1d54;
    }
    if (text == -1) {
        return;
    }
    const f64 pulse = (f64)NuSinApprox((u16)(i32)((f64)(NuFmod(g_unk00a90c40, .5f) * 2.0f) * 65536.0)) * .25 + .75;
    SmartTextEx(TTab[text], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize, 0, 255, 0, 0, 1.7f,
                1, NULL, 0, (i32)(pulse * alpha_scaled));
}

struct HubStatsArea {
    u8 pad0[0x78 - 0x0];
    i16 name_id; // 0x78
    u8 pad7a[0x80 - 0x7a];
    u8 index; // 0x80
    u8 pad81[0xd1 - 0x81];
};

struct HubGameAreaSave { // size 0xc
    u8 pad0[3];
    u8 area_complete; // 0x3
    u8 pad4[8];
    f32 challenge_trial_time; // 0x8
};

struct HubGameSave {
    u8 pad0[0x782c];
    HubGameAreaSave area_save[1]; // 0x77d8
};

struct Unk_lb1x00499ff0_s {
    f32 m[16];
    void CopyFromGlobal();
};

enum HubFreePlayMenuMode {
    FREEPLAY_MENU_OPENING,
    FREEPLAY_MENU_CHOOSING,
    FREEPLAY_MENU_CANCELLED,
    FREEPLAY_MENU_CONFIRMED,
    FREEPLAY_MENU_STARTING
};

struct Unklb1x009c96b4 {
    u8 pad0[0x28];
    f32 f28;
};

struct HubLightState {
    i32 d[0xbb];
};

struct HubTerSurface {
    u32 f0;
    u32 flags; // 0x4
    u32 pad8[5];
};

extern u8 g_unk00acc8a0[2];

struct Unklb1x_49e_860Slot {
    GameObject_s *obj;
    nuhspecial_s sp;
};

struct Unklb1x_49e_860Vec4 {
    f32 x, y, z, w;

    Unklb1x_49e_860Vec4(f32 a, f32 b, f32 c, f32 d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
struct HubUpdateView9114;

struct HubPanelArea {
    u8 pad0[0x7c - 0x0];
    i32 flags; // 0x7c
    u8 pad80[0x8c - 0x80];
    u16 challenge_trial_time; // 0x8c
    i8 episode_index;         // 0x8e
    u8 pad8f[0xac - 0x8f];
};

struct HubPanelSave {
    u8 pad0[3];
    u8 area_complete; // 0x03
    u8 pad4[4];
    f32 challenge_trial_time; // 0x08
};

struct HubAreaAnchor {
    u8 pad0[0x1c - 0x0];
    nuvec_s position; // 0x1c
    u8 pad28[0x34 - 0x28];
};

struct HubAreaAnchorRef {
    HubAreaAnchor *anchor;
};

// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubUpdateArea {
    char *area; // 0x00
    u8 pad4[0x20 - 0x4];
    HubResetAreaData *areadata; // 0x20
    HubResetGizRef *gizmo;      // 0x24
    nuhspecial_s special;       // 0x28
    u8 pad34[0x40 - 0x34];
    HubGizmoEntry *buildit;   // 0x40
    HubAreaAnchorRef *anchor; // 0x44
    u8 pad48[0x4c - 0x48];
};

// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubUpdateEpisode {
    i16 episode; // 0x00
    u16 output;  // 0x02
    u8 pad4[0x14 - 4];
    u8 b14; // 0x14
    u8 pad15[0x18 - 0x15];
    struct AreaListlb1x00648de0 *areas; // 0x18
    HubResetGizRef *gizmo;              // 0x1c
    nuhspecial_s special;               // 0x20
    u8 pad2c[0x3c - 0x2c];
};

struct HubLight {
    u8 pad0[0x4 - 0x0];
    u8 on; // 0x04
    u8 pad5[0x30 - 0x5];
    f32 f30;
    u8 pad34[0x40 - 0x34];
    f32 f40;
    u8 pad44[0x54 - 0x44];
    nuvec_s colour; // 0x54
};

struct HubUpdateView9114 {
    u8 pad0[0x28];
    f32 f28;
};

struct HubCustomiserSlot {
    i32 words[15];
};

struct HubAreaFlagsEntry {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xbc - 0x80];
};

struct HubPlayerPad {
    u8 pad0[4];
    i32 held; // 0x04
    u8 pad8[0x28 - 8];
    f32 stick; // 0x28
};

#define HUB_SAVE_AREA(area, field) (*(u8 *)(g_unklb1x009c59cc + (area) * 12 + 0x77d8 + (field)))
#define HUB_IS_PLAYER(object) ((object) != 0 && ((object)->flags1fc & 0x80))

extern "C" void ReleaseTakeOver(GameObject_s *object, i32 a);

extern i32 g_unk009c26cc;

i32 Unk_00497590(void) {
    return g_unk009c26cc;
}

extern "C" i32 Unk_004975a0(i32 area) {
    return ((HubAreaSaveView *)Game_AreaSave)[area].flags7;
}

extern GIZOBSTACLE_s *g_unk009c31c4[3];
extern GIZOBSTACLE_s *g_unk009c31d0;
extern GIZMO_s *g_unk009c26c8;
extern i32 g_unk009c2138;
extern i32 techno_gizmotype_id;

void FUN_004975f0(WORLDINFO_s *world) {
    g_unk009c31c4[0] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "bonusDoor1");
    g_unk009c31c4[1] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "bonusDoor2");
    g_unk009c31c4[2] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "bonusDoor3");
    g_unk009c31d0 = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "doorGrates");
    g_unk009c26c8 = GizmoFindByName(*(GIZMOSYS_s **)((char *)WORLD + 0x2ad8), techno_gizmotype_id, "Grates");
    if (g_unk009c26c8 != 0) {
        g_unk009c2138 = *(i32 *)g_unk009c26c8;
    }
}

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;
extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;
extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
extern GIZAIMESSAGE_s *g_unk009c26c0;
extern i16 g_unk009ad3ce;

void FUN_004976b0(WORLDINFO_s *world, i32 reset) {
    g_unk009c26c0 = CheckGizAIMessage(gizaimessagesys, "Crank", 0);
    if (reset != 0) {
        g_unk009ad3ce = 2;
        if (g_unk009c26c0 != 0) {
            UAT(g_unk009c26c0, 0x28, f32) = 2.0f;
        }
    }
    if (UAT(g_unk009c26c0, 0x28, f32) != 0.0f && g_unk009ad3ce < UAT(g_unk009c26c0, 0x28, f32)) {
        g_unk009ad3ce = (i32)UAT(g_unk009c26c0, 0x28, f32);
    }
    if (g_unk009ad3ce != 0 && g_unk009c2138 != 0 && g_unk009c31d0 != 0 && g_unk009c26c8 != 0) {
        if (g_unk009ad3ce == 1) {
            UAT(g_unk009c2138, 0x87, u8) |= 0x10;
        } else if (g_unk009ad3ce == 2) {
            UAT(g_unk009c2138, 0x87, u8) |= 0x10;
            GizmoActivate(UAT(world, 0x2ad8, GIZMOSYS_s *), g_unk009c26c8, 1, 0);
            UAT(g_unk009c31d0, 0xc4, u32) |= 0x2000;
        }
    }
}

extern GIZAIMESSAGE_s *g_unk009c212c;
extern i16 g_unk009ad3cc;

void FUN_004977d0(WORLDINFO_s *world, i32 reset) {
    g_unk009c212c = CheckGizAIMessage(gizaimessagesys, "JewelPlaced", 0);
    if (UAT(g_unk009c212c, 0x28, f32) != 0.0f && g_unk009ad3cc == 0) {
        g_unk009ad3cc = (i32)UAT(g_unk009c212c, 0x28, f32);
    }
    if (reset != 0) {
        g_unk009ad3cc = 1;
        UAT(g_unk009c212c, 0x28, f32) = 1.0f;
    }
    if (g_unk009ad3cc != 0) {
        if (g_unk009c31c4[0] != 0 && g_unk009c31c4[1] != 0 && g_unk009c31c4[2] != 0) {
            UAT(g_unk009c31c4[0], 0xc4, u32) &= ~0x4000;
            UAT(g_unk009c31c4[1], 0xc4, u32) &= ~0x4000;
            UAT(g_unk009c31c4[2], 0xc4, u32) &= ~0x4000;
        }
    } else {
        if (g_unk009c31c4[0] != 0 && g_unk009c31c4[1] != 0 && g_unk009c31c4[2] != 0) {
            UAT(g_unk009c31c4[0], 0xc4, u32) |= 0x4000;
            UAT(g_unk009c31c4[1], 0xc4, u32) |= 0x4000;
            UAT(g_unk009c31c4[2], 0xc4, u32) |= 0x4000;
        }
    }
}

extern HubAreaSaveView g_unk009aceb0[];

i32 FUN_004975c0(i32 area) {
    if (((HubAreaSaveView *)Game_AreaSave)[area].flags7 != 0) {
        return 10;
    }
    return *(u8 *)((char *)&Game + area * 16 + 0x7831);
}

extern i32 g_unk00936690;

void Unk_004978e0(i32 value) {
    g_unk00936690 = value;
}

struct Unk_004978f0_s {
    u8 unk_00[0x30];
    i32 mode; // 0x30
    u8 unk_34[0x390 - 0x34];
    i32 state; // 0x390
    u8 unk_394[0x3d8 - 0x394];
    i32 i3d8; // 0x3d8
    i32 IsBusy();
};

i32 Unk_004978f0_s::IsBusy() {
    return i3d8 != 0 || (mode == 2 && state == 2);
}

i32 FUN_00648d80(struct Unk00648d80Obj *o, u32 mask, u32 value);
extern i16 g_unk009cd734;
extern i16 g_unk009c50f0;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
extern i32 EpisodeGoldBrickForSuperStory;

extern i16 g_unk009cd730;

// from lb1 legogame/hub_unk.cpp
static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode) {
    char text[64];
    char score[64];
    if (episode == -1) {
        if (area == -1) {
            return;
        }
        episode = *(i8 *)((char *)ADataList + area * 0xac + 0x8a);
        if (episode == -1) {
            return;
        }
    }
    const i32 opacity = (i32)(alpha * 128.0);
    const i32 character_area = FUN_00648d80((Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x1c), 5, 4);
    const i32 vehicle_area = FUN_00648d80((Unk00648d80Obj *)(*(char **)&EDataList + episode * 0x1c), 5, 5);
    i32 title;
    if (episode == 0) {
        title = g_unk009c59c0;
    } else if (episode == 1) {
        title = g_unk009c59c8;
    } else if (episode == 2) {
        title = g_unk009c59d0;
    } else if (episode == 3) {
        title = g_unk009c59d8;
    } else if (episode == 4) {
        title = g_unk009c59e0;
    } else {
        title = g_unk009c59e8;
    }
    SmartTextEx(TTab[title], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    f32 x;
    f32 time;
    switch (mode) {
        case 0:
            x = -0.4f;
            time = ((HubMenuGame *)&Game)->episodes[episode].superstory_time_limit;
            SmartTextEx(TTab[g_unk009cd734], 0.4f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                        HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
            Text_MakeScore(((HubMenuGame *)&Game)->episodes[episode].superstory_score_target, score);
            Text3DEx(score, 0.4f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255,
                     255, 255, opacity);
            break;
        case 1:
            if (character_area == -1) {
                return;
            }
            time = ((HubMenuGame *)&Game)->area_save[character_area].challenge_time;
            x = 0.0f;
            break;
        case 2:
            if (vehicle_area == -1) {
                return;
            }
            time = ((HubMenuGame *)&Game)->area_save[vehicle_area].challenge_time;
            x = 0.0f;
            break;
        default:
            time = 0.0f;
            x = 0.0f;
            break;
    }
    if (mode != -1) {
        SmartTextEx(TTab[g_unk009cd730], x, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(time, 1, 1, 1, text);
        Text3DEx(text, x, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
                 opacity);
    } else {
        i32 total = 0;
        i32 count = 0;
        if (character_area != -1) {
            total++;
            if (((HubMenuGame *)&Game)->area_save[character_area].challenge_time <
                *(u16 *)((char *)ADataList + character_area * 0xac + 0x88)) {
                count++;
            }
        }
        if (vehicle_area != -1) {
            total++;
            if (((HubMenuGame *)&Game)->area_save[vehicle_area].challenge_time < *(u16 *)((char *)ADataList + vehicle_area * 0xac + 0x88)) {
                count++;
            }
        }
        if (EpisodeGoldBrickForSuperStory != 0) {
            total++;
            if (((HubMenuGame *)&Game)->episodes[episode].superstory_complete != 0) {
                count++;
            }
        }
        Hub_DrawImportantBrick(256, 0.0f, HubEpisodeTitleY, alpha, count, total);
    }
}

struct CustomiserOwnerView;
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
void FUN_004efba0(char *w);
void Hub_DrawMiniKits(WORLDINFO_s *wi);
extern i32 g_unk0093f5c8;
extern f32 g_unk0093f5cc;
extern f32 g_unk009c96dc;
extern i32 COMPLETIONPOINTS;
extern nuvec_s g_unk0093ea00;
void NuQFntPushPrintMode(u32 mode);
void NuQFntSet(struct vufnt_s *font);
void NuQFntSetMtx(struct vufnt_s *font, numtx_s *mtx);
i32 NuQFntSetCoordinateSystem(i32 mode);
extern u32 g_unk0093f5d4;
extern u32 g_unk0093f5d0;
extern u8 g_unk009c9760;
void NuQFntSetColour(struct vufnt_s *font, u32 colour);
void NuQFntSetScale(struct vufnt_s *font, f32 x_scale, f32 y_scale);
void NuQFntMove(struct vufnt_s *font, f32 x, f32 y, f32 z);
f32 NuQFntStringWidthUTF8Unk(vufnt_s *font_, char *str);
void NuQFntPrintU(struct vufnt_s *font, char *text);
void NuQFntPopPrintMode(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern nuhspecial_s LevHSpecial[88];
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

extern i16 g_unk009c50f0;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
extern i32 EpisodeGoldBrickForSuperBonus;

// from lb1 legogame/hub_unk.cpp
static void HubDrawSuperBonusStats(HubStatsArea *area, f32 alpha) {
    const i32 opacity = (i32)(alpha * 128.0);
    if (area == NULL) {
        SmartTextEx((char *)"?", 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                    HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
        return;
    }
    SmartTextEx(TTab[area->name_id], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    if (((HubGameSave *)&Game)->area_save[area->index].area_complete != 0) {
        char text[64];
        SmartTextEx(TTab[g_unk009c50f0], 0.0f, (f32)(HubEpisodeTitleY + 0.125), 1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                    HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
        Text_MakeTime(((HubGameSave *)&Game)->area_save[area->index].challenge_trial_time, 1, 1, 1, text);
        Text3DEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255,
                 255, opacity);
        if (EpisodeGoldBrickForSuperBonus != 0) {
            Hub_DrawImportantBrick(256, 0.0f, (f32)(HubEpisodeTitleY + 0.125), alpha, -1, -1);
        }
    }
}

extern FadeSystem *g_unk009c4168;
extern "C" f32 selectmodetime;
extern f32 g_unk009c20a4;
extern i32 last_hub_area;
struct SUIT_s;
i32 GetParentMenuID(void);
extern "C" f32 MainRenderTime;

// from lb1 batman/hub_unk.cpp
extern FadeSystem *g_unk009c4168;
extern "C" f32 selectmodetime;
extern f32 g_unk009c20a4;
extern i32 last_hub_area;
struct SUIT_s;
i32 GetParentMenuID(void);
extern "C" f32 MainRenderTime;

// from lb1 batman/hub_unk.cpp
void HubDrawFreePlaySelect(void) {
    const i32 state = g_unk009c20b4;
    if ((state == 2 || state == 1 || state == 3) && FadeSys.fade > 0.0f) {
        return;
    }
    if (state == 4 && g_unk009c4168->fade > 0.0f) {
        return;
    }
    f32 alpha = 1.0f;
    if (state == 2 || state == 1 || state == 3 || state == 4) {
        if (!(selectmodetime < 0.5f)) {
            return;
        }
        alpha = 1.0f - NuSinApprox((i32)(selectmodetime / g_unk009c20a4 * 16384.0));
        if (!(alpha > 0.0f)) {
            return;
        }
    }
    if (((AREADATA_s *)ADataList)[last_hub_area].flags & 0x100) {
        HubDrawSuperBonusStats((HubStatsArea *)&((AREADATA_s *)ADataList)[last_hub_area], alpha);
    } else if (((AREADATA_s *)ADataList)[last_hub_area].flags & 4) {
        HubDrawBonusStats(alpha, -1, g_unk009c2090, -1);
    } else {
        FUN_004953f0(alpha, last_hub_area, g_unk009c20c0);
    }

    const f32 first_alpha = (MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, first_alpha, first_alpha, 1, 0);
    const f32 second_alpha = (MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, second_alpha, second_alpha, 1, 0);

    if (GetParentMenuID() == 0x10) {
        HubDrawSelectModeMenu(1, MenuAlpha * alpha);
    } else {
        if (MainRenderTime <= 0.0f) {
            HubDrawSelectModeMenu(1, alpha);
        } else if (MainRenderTime < 1.0f) {
            HubDrawSelectModeMenu(0, (1.0f - NuSinApprox(0x4000 - (i32)((1.0f - MainRenderTime) * -16384.0))) * alpha);
        }
        if (MainRenderTime > 0.0f) {
            return;
        }
    }
    if (g_unk009c20b4 == 0 && alpha == 1.0f) {
        DrawPlayerIconPrompts(MissionPacket[0], g_unk009c526c, 1.0f, -1, tBACK, -1, g_unk009c58ac, MissionPacket[1], g_unk009c526c, 1.0f,
                              -1, tBACK, -1, g_unk009c58ac);
    }
}

extern i32 g_unk009c26c4;
extern f32 g_unk009c20b0;
extern f32 g_unk009c26d0;
extern i32 bonusmodearcade;
extern i32 g_unk009c2090;
extern i32 g_unk009c2140;
extern "C" f32 MainRenderTime;
void HubDrawBonusModeMenu(i32 selected, f32 alpha);
extern f32 HubBlipL[8];
extern char *g_unk0090995c[5];

// from lb1 legogame/hub_unk.cpp
static void HubDrawBonusMode(void) {
    const i32 state = g_unk009c26c4;
    if ((state == 1 || state == 2 || state == 3 || state == 4) && FadeSys.fade > 0.0f) {
        return;
    }
    f32 alpha = 1.0f;
    if (state == 1 || state == 2 || state == 3 || state == 4) {
        if (!(g_unk009c20b0 < 0.5f)) {
            return;
        }
        alpha = 1.0f - NuSinApprox((i32)(g_unk009c20b0 / g_unk009c26d0 * 16384.0));
        if (!(alpha > 0.0f)) {
            return;
        }
    }
    if (bonusmodearcade != 0) {
        HubDrawArcadeStats(alpha);
    } else if (g_unk009c2090 != -1) {
        HubDrawBonusStats(alpha, -1, g_unk009c2090, g_unk009c2144);
    } else {
        HubDrawSuperBonusStats((HubStatsArea *)(g_unk009c2140 != -1 ? (char *)ADataList + g_unk009c2140 * 0xac : NULL), alpha);
    }

    f32 icon_alpha = (HubMissionActive0 != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, icon_alpha, icon_alpha, 1, 0);
    icon_alpha = (HubMissionActive1 != 0 ? 1.0f : MissionDropInAlpha) * alpha;
    DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, icon_alpha, icon_alpha, 1, 0);

    if (MainRenderTime <= 0.0f) {
        HubDrawBonusModeMenu(1, alpha);
    } else if (MainRenderTime < 1.0f) {
        HubDrawBonusModeMenu(0, (1.0f - NuSinApprox(0x4000 - (i32)((1.0f - MainRenderTime) * -16384.0))) * alpha);
    }
    if (MainRenderTime > 0.0f || g_unk009c26c4 != 0 || alpha != 1.0f) {
        return;
    }
    f32 prompt_alpha = 1.0f;
    if (bonusmodearcade != 0) {
        prompt_alpha = 0.333f;
        if ((g_unk009c2144 == 4 && ((void *(*)(int *, char ***))FUN_0061f110)(NULL, HubArcadeLevels) != NULL) ||
            (g_unk009c2144 == 3 && HubArcadeEntries[3].index == 1)) {
            prompt_alpha = 1.0f;
        }
        const i32 colour = menu_flash != 0 ? 191 : 255;
        const f32 y = (f32)(STATSPOSY - 0.22499999403953552);
        for (i32 player = 0; player < 2; ++player) {
            if (((u8 *)MissionPacket)[player] == 0) {
                continue;
            }
            const f32 x = player == 0 ? -ICONX : ICONX;
            i32 horizontal_alpha;
            if (g_unk009c2144 == 4) {
                horizontal_alpha = 32;
            } else if (g_unk009c2144 == 3 && HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
                horizontal_alpha = 32;
            } else {
                horizontal_alpha = 128;
            }
            const f32 left = HubBlipL[player] > 0.0f ? 0.015000001f : 0.0f;
            Text3DEx("<", (f32)(x - 0.05000000074505806 - left), y, 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour, horizontal_alpha);
            const f32 right = HubBlipL[player + 2] > 0.0f ? 0.015000001f : 0.0f;
            Text3DEx(">", (f32)(x + 0.05000000074505806 + right), y, 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour, horizontal_alpha);
            const f32 up = HubBlipL[player + 4] > 0.0f ? -0.021000002f : 0.0f;
            Text3DEx(g_unk0090995c[0], x, (f32)(y - (-0.07000000029802322) - up), 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
                     g_unk009c2144 != 0 ? 128 : 32);
            const f32 down = HubBlipL[player + 6] > 0.0f ? -0.021000002f : 0.0f;
            Text3DEx(g_unk0090995c[1], x, (f32)(y - 0.07000000029802322 + down), 1.0f, 0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
                     g_unk009c2144 >= 4 ? 32 : 128);
        }
    }
    DrawPlayerIconPrompts(HubMissionActive0, g_unk009c526c, prompt_alpha, -1, tBACK, -1, -1, HubMissionActive1, g_unk009c526c, prompt_alpha,
                          -1, tBACK, -1, -1);
}

extern i16 HubFreePlayModel[2];
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 g_unk009c2120[2];
extern i32 g_unk009c2128;
extern f32 g_unk009c20c4;
extern f32 g_unk009c20a8;
extern f32 g_unk009c421c[2];
extern f32 g_unk009c4214[2];
extern f32 g_unk009c4248[2];
extern f32 g_unk009c4200[2];
extern i32 g_unk009c26b4;

// from lb1 batman/hub_unk.cpp
static HubCollectionView *HubGetAreaCollection(i32 area);
extern i16 HubFreePlayModel[2];
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 g_unk009c2120[2];
extern i32 g_unk009c2128;
extern f32 g_unk009c20c4;
extern f32 g_unk009c20a8;
extern f32 g_unk009c421c[2];
extern f32 g_unk009c4214[2];
extern f32 g_unk009c4248[2];
extern f32 g_unk009c4200[2];
extern i32 g_unk009c26b4;

// from lb1 batman/hub_unk.cpp
void FUN_00498b90(i32 area, i32 first, i32 second) {
    HubCollectionView *collection = HubGetAreaCollection(area);
    if (collection == &VehicleCollection) {
        if (first == -1) {
            first = UAT(VehicleCollection.list, 0, i16);
        }
        if (second == -1) {
            second = UAT(VehicleCollection.list, 0x1c, i16);
        }
    } else if (collection == &MiniKitCollection) {
        if (first == -1) {
            first = UAT(MiniKitCollection.list, 0, i16);
        }
        if (second == -1) {
            second = UAT(MiniKitCollection.list, 0x1c, i16);
        }
    } else {
        first = second = -1;
    }
    Hub_MakeFreePlayList(first, second);
    if (first != -1 && second != -1) {
        HubFreePlayModel[0] = first;
        HubFreePlayModel[1] = second;
    } else {
        if (Player[0] != NULL) {
            HubFreePlayModel[0] = UAT(Player[0], 0x150c, i16);
        } else {
            HubFreePlayModel[0] = -1;
        }
        if (Player[1] != NULL) {
            HubFreePlayModel[1] = UAT(Player[1], 0x150c, i16);
        } else {
            HubFreePlayModel[1] = -1;
        }
    }
    g_unk009c20c4 = 0.0f;
    g_unk009c2128 = 0;
    g_unk009c2120[0] = 0;
    g_unk009c20a8 = 1.0f;
    g_unk009c2120[1] = 0;
    g_unk009c421c[0] = 0.0f;
    g_unk009c4214[0] = 0.0f;
    g_unk009c4248[0] = 0.0f;
    g_unk009c4200[0] = 0.0f;
    g_unk009c421c[1] = 0.0f;
    g_unk009c4214[1] = 0.0f;
    g_unk009c4248[1] = 0.0f;
    g_unk009c4200[1] = 0.0f;
    for (i32 i = 0; i < 4; i++) {
        HubIconWibbleAngle[i] = qrand();
        HubIconWibbleTime[i] = 0.0f;
    }
    g_unk009c26b4 = area;
}

extern i32 last_hub_area;
struct SUIT_s;
extern f32 g_unk009c210c[2];
extern f32 HubFreePlayBigY;
extern f32 g_unk00938610;
char *FUN_005b1990(i32 model, GameObject_s *object, char *buffer, i32 use_file_name);
extern APICHARACTERMODELLIST HubFreePlayDrawList[398];
extern f32 g_unk00938614;
struct Unk00640b80Collection;
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale, APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
struct Unk00640b80Collection;
struct Unk00640b80Collection;
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c58b0;
extern i16 g_unk009c5274;
extern i16 g_unk009c58b4;
struct Unk00640b80Collection;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
struct Unk00640b80Collection;
extern f32 g_unk00938604;
extern CD3DCoreGrab g_d3dCoreGrab;
extern f32 g_unk00938608;

// from lb1 batman/hub_unk.cpp
void HubDrawSelectMode(void) {
    f32 alpha;
    f32 opacity;
    f32 progress;
    f32 base_size;
    f32 target_size;
    f32 eased;
    f32 x;
    f32 base_y;
    COLLECTION_s *collection;
    if (((AREADATA_s *)ADataList)[g_unk009c26b4].flags & 1) {
        if (((AREADATA_s *)ADataList)[g_unk009c26b4].flags & 4) {
            collection = (COLLECTION_s *)&MiniKitCollection;
        } else {
            collection = (COLLECTION_s *)&VehicleCollection;
        }
    } else {
        collection = (COLLECTION_s *)&CharacterCollection;
    }
    if (FadeSys.fade > 0.0f) {
        return;
    }
    if (g_unk009c2128 == FREEPLAY_MENU_OPENING) {
        alpha = (f32)(g_unk009c20c4 / (g_unk009c20a8 * .5));
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        alpha = 1.0f - alpha;
        if (alpha > 0.0f) {
            if ((((AREADATA_s *)ADataList)[last_hub_area].flags & 0x100) != 0) {
                HubDrawSuperBonusStats((HubStatsArea *)&((AREADATA_s *)ADataList)[last_hub_area], alpha);
                HubDrawBonusModeMenu(0, alpha);
            } else if ((((AREADATA_s *)ADataList)[last_hub_area].flags & 4) != 0) {
                if (bonusmodearcade != 0) {
                    HubDrawArcadeStats(alpha);
                } else {
                    HubDrawBonusStats(alpha, -1, g_unk009c2090, g_unk009c2144);
                }
                HubDrawBonusModeMenu(0, alpha);
            } else {
                FUN_004953f0(alpha, last_hub_area, -1);
                HubDrawSelectModeMenu(0, alpha);
            }
        }
    }
    if (g_unk009c2128 != FREEPLAY_MENU_CONFIRMED && g_unk009c2128 != FREEPLAY_MENU_STARTING) {
        if (g_unk009c2128 == FREEPLAY_MENU_CANCELLED) {
            if (g_unk009c20c4 >= g_unk009c20a8 - .10000000149011612) {
                alpha = 0.0f;
            } else {
                alpha = (f32)(1.0f - g_unk009c20c4 / (g_unk009c20a8 - .10000000149011612));
            }
        } else {
            alpha = 1.0f;
        }
        {
            i32 model = FreePlayModelList[0].model_id;
            opacity = (MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha) * alpha;
            if (g_unk009c26b8[0] > 0.0f) {
                progress = g_unk009c26b8[0] / g_unk00913980;
                if (g_unk009c2120[0] == 0) {
                    progress = 1.0f - progress;
                }
                opacity *= progress;
            } else if (g_unk009c2120[0] != 0) {
                model = HubFreePlayModel[0];
            }
            if (opacity > 0.0f) {
                DrawCharIcon(model, -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, opacity, opacity, 1, NULL);
            }
        }
        {
            i32 model = FreePlayModelList[1].model_id;
            opacity = (MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha) * alpha;
            if (g_unk009c26b8[1] > 0.0f) {
                progress = g_unk009c26b8[1] / g_unk00913980;
                if (g_unk009c2120[1] == 0) {
                    progress = 1.0f - progress;
                }
                opacity *= progress;
            } else if (g_unk009c2120[1] != 0) {
                model = HubFreePlayModel[1];
            }
            if (opacity > 0.0f) {
                DrawCharIcon(model, ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, opacity, opacity, 1, NULL);
            }
        }
        if (g_unk009c2128 == FREEPLAY_MENU_CHOOSING) {
            for (i32 player = 0; player < 2; ++player) {
                const i32 other = (player + 1) & 1;
                if (MissionPacket[player] == 0) {
                    continue;
                }
                i32 model = HubFreePlayModel[player];
                if (Collection_Got(model) == 0) {
                    model = -1;
                }
                opacity = MissionPacket[player] != 0 ? 1.0f : MissionDropInAlpha;
                if (g_unk009c26b8[player] <= 0.0f) {
                    opacity *= g_unk009c210c[player];
                }
                i32 frame;
                f32 target_x;
                if (player == 0) {
                    x = -.4f;
                    frame = 0xd0;
                    target_x = -ICONX;
                } else {
                    x = .4f;
                    frame = 0xcf;
                    target_x = ICONX;
                }
                if (MissionPacket[other] == 0) {
                    x = 0.0f;
                }
                base_size = HubFreePlayBigSize;
                if ((u8 *)Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
                    base_size = (f32)(HubFreePlayBigSize * .875);
                }
                f32 target_y = STATSPOSY;
                target_size = g_unk00938610;
                f32 text_alpha;
                if (g_unk009c26b8[player] > 0.0f) {
                    progress = g_unk009c26b8[player] / g_unk00913980;
                    if (g_unk009c2120[player] == 0) {
                        progress = 1.0f - progress;
                    }
                    eased = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)((1.0f - progress) * -32768.0)) + 1.0) * .5);
                    text_alpha = progress;
                } else {
                    eased = 0.0f;
                    if (g_unk009c2120[player] != 0) {
                        opacity = 0.0f;
                        text_alpha = 0.0f;
                    } else {
                        text_alpha = 1.0f;
                    }
                }
                if (opacity > 0.0f) {
                    DrawCharIcon(model, (target_x - x) * eased + x, (target_y - HubFreePlayBigY) * eased + HubFreePlayBigY, 0.0f,
                                 (target_size - base_size) * eased + base_size, frame, opacity, opacity, 1, NULL);
                }
                if (model != -1 && text_alpha > 0.0f) {
                    char name[64];
                    SmartTextEx(FUN_005b1990(model, NULL, name, 0), x, HubFreePlayNameY, 1.0f, 0.45f, 0.45f, 0.45f, 1, 255, 191, 0, 0.75f,
                                2, NULL, 0, (i32)(opacity * 128.0 * text_alpha));
                }
            }
        }
    }
    APICHARACTERMODELLIST_s *list = ((APICHARACTERMODELLIST_s *)HubFreePlayDrawList);
    if (g_unk009c2128 == FREEPLAY_MENU_OPENING) {
        list->model_id = HubFreePlayModel[0];
        list[1].model_id = HubFreePlayModel[1];
        list[2].model_id = -1;
        base_y = -((1.0f - NuFabs(g_unk00938614)) + 1.0f);
        const f32 y = (g_unk00938614 - base_y) * NuSinApprox((i32)(g_unk009c20c4 / g_unk009c20a8 * 16384.0)) + base_y;
        Collection_Draw((Unk00640b80Collection *)collection, 0.0f, y, collection->scale, list, 1.0f, 1);
        HubDrawIconCursors((HubCursorCollection *)collection, 1, 1.0f, 1.0f);
        return;
    }
    if (g_unk009c2128 == FREEPLAY_MENU_CHOOSING) {
        list->model_id = HubFreePlayModel[0];
        list[1].model_id = HubFreePlayModel[1];
        list[2].model_id = -1;
        Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00938614, collection->scale, list, 1.0f, 1);
        HubDrawIconCursors((HubCursorCollection *)collection, 1, 1.0f, 1.0f);
        i32 select[2];
        i32 back[2];
        i32 status[2];
        for (i32 player = 0; player < 2; ++player) {
            const i32 other = (player + 1) & 1;
            status[player] = back[player] = select[player] = -1;
            switch (g_unk009c2120[player]) {
                case 0:
                    if (g_unk009c26b8[player] <= 0.0f) {
                        select[player] = g_unk009c526c;
                        back[player] = g_unk009c5228;
                        status[player] = g_unk009c58ac;
                    }
                    break;
                case 1:
                    if (g_unk009c26b8[player] <= 0.0f) {
                        select[player] = g_unk009c5248;
                        back[player] = g_unk009c5258;
                        status[player] = g_unk009c58b0;
                    }
                    break;
                case 2:
                case 3:
                    if (MissionPacket[other] != 0 && g_unk009c2120[other] < g_unk009c2120[player]) {
                        back[player] = g_unk009c5274;
                        status[player] = g_unk009c58b4;
                    }
                    break;
            }
        }
        DrawPlayerIconPrompts(MissionPacket[0], select[0], 1.0f, -1, back[0], -1, status[0], MissionPacket[1], select[1], 1.0f, -1, back[1],
                              -1, status[1]);
        return;
    }
    if (g_unk009c2128 != FREEPLAY_MENU_CONFIRMED && g_unk009c2128 != FREEPLAY_MENU_STARTING) {
        if (g_unk009c2128 == FREEPLAY_MENU_CANCELLED) {
            list->model_id = HubFreePlayModel[0];
            list[1].model_id = HubFreePlayModel[1];
            i32 count = 2;
            for (i32 i = 0; i < fpcount; ++i) {
                list[count++] = ((APICHARACTERMODELLIST_s *)fplist)[i];
            }
            list[count].model_id = -1;
            f32 cursor_alpha;
            if (g_unk009c20c4 >= g_unk009c20a8 - .10000000149011612) {
                alpha = cursor_alpha = 0.0f;
            } else {
                alpha = cursor_alpha = (f32)(1.0f - g_unk009c20c4 / (g_unk009c20a8 - .10000000149011612));
            }
            Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00938614, collection->scale, list, alpha, 1);
            HubDrawIconCursors((HubCursorCollection *)collection, 1, 1.0f, cursor_alpha);
            return;
        }
        return;
    }
    list->model_id = HubFreePlayModel[0];
    list[1].model_id = HubFreePlayModel[1];
    i32 count = 2;
    list[count].model_id = -1;
    for (i32 i = 0; i < fpcount; ++i) {
        if (InModelList(list, ((APICHARACTERMODELLIST_s *)fplist)[i].model_id, NULL) == 0) {
            list[count++] = ((APICHARACTERMODELLIST_s *)fplist)[i];
            list[count].model_id = -1;
        }
    }
    list[count++].model_id = -1;
    progress = g_unk009c20c4 / g_unk009c20a8;
    if (g_unk009c2128 == FREEPLAY_MENU_CONFIRMED) {
        opacity = g_unk009c20c4 < .800000011920929 ? (f32)(1.0 - g_unk009c20c4 / .800000011920929) : 0.0f;
        Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00938614, collection->scale, list, opacity, 1);
    }
    --count;
    f32 size = HubFreePlayFinalSize;
    if (count > 8) {
        size = (f32)(HubFreePlayFinalSize - (count - 8) * .019999999552965164);
    }
    if (size < .10000000149011612) {
        size = .1f;
    }
    eased = size / g_unk00938610;
    f32 dx = g_unk00938604 * eased;
    if ((u8 *)Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
        dx = (f32)(dx * ((f64)(4.0f / 3.0f) / ((PC_DEVICE_BACKEND *)&g_d3dCoreGrab)->GetActiveAspect()));
    }
    const f32 dy = (f32)(g_unk00938608 * eased * .5 * .875);
    x = (f32) - ((count - 1) * dx * .5 * .5);
    for (i32 i = 0; i < count; ++i, x = (f32)(x + dx * .5)) {
        const i32 model = list[i].model_id;
        f32 y = (i & 1) == 0 ? -dy : dy;
        f32 draw_x;
        f32 draw_size;
        f32 draw_alpha;
        i32 frame;
        if (g_unk009c2128 == FREEPLAY_MENU_CONFIRMED) {
            f32 source_x;
            f32 opacity;
            if (i == 0) {
                source_x = -ICONX;
                base_y = STATSPOSY;
                base_size = g_unk00938610;
                opacity = MissionPacket[0] != 0 ? 1.0f : MissionDropInAlpha;
                frame = 0xd0;
            } else if (i == 1) {
                source_x = ICONX;
                base_y = STATSPOSY;
                base_size = g_unk00938610;
                opacity = MissionPacket[1] != 0 ? 1.0f : MissionDropInAlpha;
                frame = 0xcf;
            } else {
                const i32 index = InCollectList_Index(model, collection->list, collection->count);
                if (index == -1) {
                    continue;
                }
                source_x = collection->list[index].grid_x;
                base_y = collection->list[index].grid_y;
                base_size = collection->scale * g_unk00938610;
                if ((u8 *)Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
                    base_size = (f32)(base_size * .875);
                }
                opacity = 1.0f;
                frame = 0xd1;
            }
            target_size = size;
            if ((u8 *)Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
                target_size = (f32)(target_size * .875);
            }
            eased = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(progress * -32768.0)) + 1.0) * .5);
            draw_x = (x - source_x) * eased + source_x;
            y = (y - base_y) * eased + base_y;
            draw_size = (target_size - base_size) * eased + base_size;
            draw_alpha = (1.0f - opacity) * eased + opacity;
        } else {
            if (i == 0) {
                frame = 0xd0;
            } else {
                frame = i == 1 ? 0xcf : 0xd1;
            }
            draw_x = (f32)((1.0 - NuSinApprox(0x4000 - (i32)(progress * -16384.0))) * 2.0 + x);
            draw_size = size;
            if ((u8 *)Game_OptionsSave != NULL && Game_OptionsSave->widescreen != 0) {
                draw_size = (f32)(draw_size * .875);
            }
            draw_alpha = 1.0f;
        }
        DrawCharIcon(model, draw_x, y, 0.0f, draw_size, frame, draw_alpha, draw_alpha, 1, NULL);
    }
}

extern i32 g_unk009c90ac;

extern FadeSystem *g_unk009cabec;
extern f32 g_unk009c9184;
extern f32 g_unk009c909c;
extern i32 last_hub_area;
extern i32 g_unk009c9088;
extern i32 g_unk009c90b8;
i32 GetParentMenuID(void);
extern f32 MainRenderTime;
extern i16 g_unk009cd8bc;
extern i16 g_unk009cda70;

extern i32 g_unk009c96c4;
extern f32 g_unk009c90a8;
extern f32 g_unk009c96d0;
extern i32 g_unk009c90a4;
extern i32 g_unk009c916c;
void HubDrawBonusModeMenu(i32 selected, f32 alpha);
extern f32 HubBlipL[8];
extern char *g_unk00936e6c[5];

extern i32 g_unk009c96b0;
extern COLLECTION_s g_unk009c58b8;
extern i32 g_unk009c9124;
extern f32 g_unk009c90bc;
extern f32 g_unk009c90a0;
extern f32 g_unk009c96b8[2];
extern f32 g_unk0093f584;
extern i32 g_unk009c911c[2];
extern f32 g_unk009c9104[2];
extern f32 HubFreePlayBigY;
extern f32 g_unk00965960;
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer, i32 use_file_name);
extern f32 HubFreePlayNameSize;
extern i32 HubFreePlayNameAlign;
extern APICHARACTERMODELLIST HubFreePlayDrawList[398];
extern f32 g_unk00965964;
struct Unk00640b80Collection;
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale, APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
extern "C" i16 g_unk009cd878;
extern i16 g_unk009cd898;
extern i16 g_unk009cd8a8;
extern i16 g_unk009cda6c;
extern i16 g_unk009cd8c4;
extern i16 g_unk009cda94;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
extern f32 g_unk00965954;
extern CD3DCoreGrab g_d3dCoreGrab;
extern f32 g_unk00965958;

void HubDrawSelectMode(void);

// from lb1 legogame/hub_unk.cpp
static char *FUN_0049aa00(i32 area, i32 mode) {
    char *list[72];
    i32 count;
    i32 i;
    i32 j;
    if (UAT(&Game, area * 16 + 0x7832, u8) == 0 && UAT(Game_AreaSave, area * 16 + 8, u8) == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < AREACOUNT; i++) {
        char *a = (char *)ADataList + i * 0xac;
        if (*(u8 *)(a + 0xa4) > 0) {
            list[count++] = a;
        }
    }
    if (count > 1) {
        for (i = 0; i < count - 1; i++) {
            for (j = 0; j < count - 1; j++) {
                if (*(u8 *)(list[j] + 0xa4) > *(u8 *)(list[j + 1] + 0xa4)) {
                    i32 t = *(u8 *)(list[j] + 0xa4);
                    *(u8 *)(list[j] + 0xa4) = *(u8 *)(list[j + 1] + 0xa4);
                    *(u8 *)(list[j + 1] + 0xa4) = t;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        if (UAT(&Game, area * 16 + 0x7830, u8) < *(u8 *)(list[i] + 0xa4) &&
            (i == 0 || UAT(&Game, area * 16 + 0x7830, u8) >= *(u8 *)(list[i - 1] + 0xa4))) {
            if (mode == 0) {
                if (i == 0) {
                    return (char *)&LevHSpecial[16];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[17];
                }
                return i == 2 ? (char *)&LevHSpecial[18] : 0;
            } else if (mode == 1) {
                if (i == 0) {
                    return (char *)&LevHSpecial[23];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[19];
                }
                return i == 2 ? (char *)&LevHSpecial[21] : 0;
            } else if (mode == 2) {
                if (i == 0) {
                    return (char *)&LevHSpecial[24];
                }
                if (i == 1) {
                    return (char *)&LevHSpecial[20];
                }
                return i == 2 ? (char *)&LevHSpecial[22] : 0;
            }
        }
    }
    return 0;
}

struct RTL_SET;
extern f32 *g_unk009c2718;
extern i32 g_unk009c26ec;
extern f32 g_unk009c26f8;
extern f32 g_unk00938ac0;
extern i32 g_unk00937ec4;
extern f32 g_unk009c20bc;
void EnableShadowMapRendering(i32 enable);
i32 RotDiff(u16 current, u16 target);
extern GAMECAMERA_s *GameCam;
extern i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);
extern TERRSURFACE_s SurfaceTypes[32];
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
void ResetShadowMapRendering(void);
void SetLevelLights(void *set, f32 scale);
int NuSpecialExistsFn(nuhspecial_s *sp);
void FUN_006132f0(void *position, f32 scale, void *set, void *buf);

// from lb1 batman/hub_unk.cpp
void Hub_DrawMiniKits(WORLDINFO_s *wi) {
    WORLDINFO_s *world = wi;
    i32 areas[72];
    HubLightState lights;
    i32 drawn;
    HubMiniKitDisplay *kit;
    f32 bottom = 1000000000.0f;
    f32 top = -1000000000.0f;
    i32 total = 0;
    g_unk009c2718 = 0;
    if (UAT(world, 0x2998, MINIKIT **) == 0 || UAT(world, 0x2bbc, HubMiniKitDisplay *) == 0) {
        return;
    }
    i32 count = 0;
    i32 selected = -1;
    i32 area;
    for (area = 0; area < AREACOUNT; area++) {
        if (UAT(ADataList, area * 0xac + 0x7c, u8) & 0x10) {
            if (area == g_unk009c26ec) {
                selected = count;
            }
            areas[count++] = area;
        }
    }
    EnableShadowMapRendering(0);
    for (i32 index = 0; index < count; index++, kit++) {
        area = areas[index];
        if (UAT(world, 0x2998, MINIKIT **)[area] == 0 || UAT(ADataList, area * 0xac + 0x8e, i16) == -1) {
            continue;
        }
        HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
        kit = &UAT(world, 0x2bbc, HubMiniKitDisplay *)[area];
        NUVEC position;
        if (g_unk009c2134 != 0) {
            f32 offset;
            if (area == areas[(selected + count - 2) % count]) {
                offset = -HubMiniKitViewerStep * 2.0f;
            } else if (area == areas[(selected + count - 1) % count]) {
                offset = -HubMiniKitViewerStep;
            } else if (area == areas[selected]) {
                offset = 0.0f;
            } else if (area == areas[(selected + 1) % count]) {
                offset = HubMiniKitViewerStep;
            } else if (area == areas[(selected + 2) % count]) {
                offset = HubMiniKitViewerStep * 2.0f;
            } else {
                continue;
            }
            position.x = g_unk00911444.x + offset;
            if (g_unk009c26fc > 0.0f) {
                const f32 ease = 1.0 - (NuSinApprox(0x4000 - (i32)(g_unk009c26fc * -32768.0)) + 1.0) * 0.5;
                position.x += ease * HubMiniKitViewerStep * g_unk009c26f8;
                position.y = g_unk00911444.y;
            } else {
                position.y = g_unk00911444.y;
            }
            position.z = g_unk00911444.z;
        } else {
            position = kit->position;
        }
        MINIKIT *pieces = UAT(world, 0x2998, MINIKIT **)[area];
        const f32 scale = kit->scale;
        const f32 lift = (1.0 - (NuSinApprox(0x4000 - (i32)(scale * -32768.0)) + 1.0) * 0.5) * g_unk00938abc;
        const u16 phase_x = (i32)(NuSinApprox(UAT(kit, 0x14, i32)) * 910.0);
        const u16 phase_y = (i32)(NuSinApprox(UAT(kit, 0x1c, i32)) * 910.0);
        const u16 phase_z = (i32)(NuSinApprox(UAT(kit, 0x24, i32)) * 910.0);
        const u16 rotation = (i32)(RotDiff(0, phase_y) * scale) + UAT(kit, 0x34, u16);
        const f32 bob = NuSinApprox(UAT(kit, 0x2c, i32)) * g_unk00938ac0 * scale;
        const f32 tilt_scale = (info ? UAT(info, 0x1c, f32) : 1.0f) * scale;
        numtx_s matrix;
        numtx_s matrix_b;
        numtx_s matrix_c;
        NuMtxSetRotationXInline(&matrix.m00, (i32)(RotDiff(0, UAT(kit, 0x38, u16)) * tilt_scale));
        NuMtxRotateXInline(&matrix.m00, (i32)(RotDiff(0, phase_x) * scale));
        NuMtxRotateZInline(&matrix.m00, (i32)(RotDiff(0, phase_z) * scale));
        matrix_b = matrix;
        matrix_c = matrix;
        NuMtxRotateZInline(&matrix_c.m00,
                           ((index * 20) << 16) / 360 - (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
        NuMtxRotateZInline(&matrix_b.m00,
                           (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0) - ((index * 20) << 16) / 360);
        NuMtxRotateYInline(&matrix_c.m00, RotDiff(0, UAT(GameCam, 0x1fc, u16)));
        NuMtxRotateYInline(&matrix_b.m00, RotDiff(0, UAT(GameCam, 0x1fc, u16)));
        NuMtxRotateYInline(&matrix.m00, rotation);
        *(NUVEC *)&matrix.m30 = position;
        matrix.m30 += UAT(kit, 0x6c, f32);
        matrix_c.m30 = matrix_b.m30 = matrix.m30;
        matrix.m31 += lift + bob + (info ? UAT(info, 0x18, f32) : 0.0f);
        matrix_c.m31 = matrix_b.m31 = matrix.m31;
        matrix.m32 += UAT(kit, 0x70, f32);
        matrix_c.m32 = matrix_b.m32 = matrix.m32;
        NuMtxPreRotateZ(&matrix, (i32)(RotDiff(0, UAT(kit, 0x36, u16)) * scale));
        NuMtxPreRotateZ(&matrix_c, (i32)(RotDiff(0, UAT(kit, 0x36, u16)) * scale));
        NuMtxPreRotateZ(&matrix_b, (i32)(RotDiff(0, UAT(kit, 0x36, u16)) * scale));
        FUN_006132f0(&matrix.m30, 1.0f, UAT(wi, 0x2ac4, struct RTL_SET *), &lights);
        f32 kit_bottom = 1000000000.0f;
        f32 kit_top = -1000000000.0f;
        i32 pieces_drawn = 0;
        NUVEC min;
        NUVEC max;
        for (i32 piece = 0; piece < pieces->piece_count; piece++) {
            if ((pieces->pieces[piece].enabled || UAT(Game_AreaSave, area * 16 + 8, u8) != 0) &&
                NuSpecialExistsFn(&pieces->pieces[piece].special) && piece < UAT(kit, 0x3c, u8)) {
                numtx_s piece_matrix = pieces->pieces[piece].matrix;
                NuMtxMulVU0(&piece_matrix, &piece_matrix, &matrix);
                if (pieces->pieces[piece].enabled) {
                    drawn = NuSpecialDrawAt(&pieces->pieces[piece].special, &piece_matrix);
                } else if (NuFmod((&GameTimer.time_elapsed)[2], 0.5f) < 0.25f) {
                    NuSpecialDrawAt(&pieces->pieces[piece].special, &piece_matrix);
                }
                NuSpecialGetBounds(&pieces->pieces[piece].special, &min, &max);
                min.y += lift + position.y;
                max.y += lift + position.y;
                if (HubMiniKitArea == area) {
                    if (bottom > min.y) {
                        bottom = min.y;
                    }
                    if (top < max.y) {
                        top = max.y;
                    }
                    total++;
                }
                if (kit_bottom > min.y) {
                    kit_bottom = min.y;
                }
                if (kit_top < max.y) {
                    kit_top = max.y;
                }
                pieces_drawn++;
                const f32 plane = g_unk009c2134 != 0                                                            ? HubMiniKitViewerReflectY
                                  : UAT(kit, 0x3e, i8) != -1 && (SurfaceTypes[UAT(kit, 0x3e, i8)].flags_14 & 2) ? kit->position.y
                                                                                                                : 2000000.0f;
                numtx_s reflected;
                if (plane != 2000000.0 && MatrixReflection(&piece_matrix, 2, plane, 2000000.0f, &reflected)) {
                    NuRndrStartReflectionRender(drawn);
                    NuSpecialDrawAt(&pieces->pieces[piece].special, &reflected);
                    NuRndrEndReflectionRender();
                }
            }
        }
        matrix_c.m31 = matrix_b.m31 = (kit_top + kit_bottom) * 0.5;
        if (g_unk00937ec4 != 0 && NuSpecialExistsFn(&pieces->shadow)) {
            numtx_s base_matrix;
            NuMtxSetRotationY(&base_matrix, rotation);
            base_matrix.m30 = position.x;
            if (g_unk009c2134 != 0) {
                base_matrix.m31 = HubMiniKitViewerBaseY;
                base_matrix.m32 = g_unk00911444.z;
            } else {
                base_matrix.m31 = kit->position.y + 0.004999999888241291;
                base_matrix.m32 = position.z;
            }
            NuSpecialDrawAtAlpha(&pieces->shadow, &base_matrix, 1.0 - kit->scale * 0.5);
        }
        if (UAT(kit, 0x7c, f32) > 0.0f && pieces_drawn > 0) {
            nuhspecial_s *glow = (nuhspecial_s *)FUN_0049aa00(area, 0);
            nuhspecial_s *glow_c = (nuhspecial_s *)FUN_0049aa00(area, 1);
            nuhspecial_s *glow_b = (nuhspecial_s *)FUN_0049aa00(area, 2);
            if (NuSpecialExistsFn(glow) && NuSpecialExistsFn(glow_c) && NuSpecialExistsFn(glow_b)) {
                NUVEC centre;
                NUVEC delta;
                numtx_s glow_matrix;
                centre.x = position.x;
                centre.y = (kit_top + kit_bottom) * 0.5;
                centre.z = position.z;
                NuVecSub(&delta, &g_unk00911478, &centre);
                NuMtxSetRotationX(&glow_matrix, -NuAtan2D(delta.y, NuFsqrt(delta.x * delta.x + delta.z * delta.z)));
                NuMtxRotateY(&glow_matrix, NuAtan2D(delta.x, delta.z));
                NuMtxTranslate(&glow_matrix, &centre);
                NuSpecialDrawAtAlpha(glow, &glow_matrix, UAT(kit, 0x7c, f32));
                NuSpecialDrawAtAlpha(glow_c, &matrix_c, UAT(kit, 0x7c, f32));
                NuSpecialDrawAtAlpha(glow_b, &matrix_b, UAT(kit, 0x7c, f32));
            }
        }
    }
    ResetShadowMapRendering();
    SetLevelLights(UAT(wi, 0x2ac4, struct RTL_SET *), 1.0f);
    if (total > 0) {
        const f32 middle = (top + bottom) * 0.5;
        g_unk009c2718 = &g_unk009c20bc;
        g_unk009c20bc = middle + g_unk00911474;
    }
}

struct HubPad {
    u32 buttons_held;    // 0x00
    u32 buttons_pressed; // 0x04
    u8 unk_08[0x60 - 8];
};

extern HubPad g_unk00a90fbc[2];
extern u32 g_unk00933138;
extern u32 g_unk0093313c;
extern u32 g_unk0093317c;
extern u32 g_unk00933178;
extern i32 g_unk009c2700;
extern i32 g_unk009c2704;
extern i32 g_unk009c2708;
extern f32 g_unk009c26fc;
extern f32 g_unk009c26f8;
extern f32 g_unk009c26f0;
extern i32 g_unk009c26ec;
extern f32 g_unk009c2130;
extern u8 g_unk00acc8a0[];
extern i32 HubMiniKitArea;
extern f32 HubMiniKitPanelTime;
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
extern f32 CoinTotalScale;
extern u8 LevLock[];
extern f32 LevTime[];
i32 TriggerAutoSave(void);
i32 FUN_004974c0(void);
void MakeMenuPacket();
void Hint_CancelCurrent(void);
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void MenuReset(void);
extern "C" i32 AREACOUNT;

// from lb1 batman/hub_unk.cpp
void FUN_0049bb50(void) {
    i32 left = 0;
    i32 right = 0;
    i32 cancel = 0;
    if (g_unk009c2704 != 0) {
        g_unk009c2700 = 0;
        g_unk009c2704 = 0;
        g_unk009c2708 = 0;
        cancel = 1;
    }
    if (g_unk009c26fc <= 0.0f) {
        for (i32 i = 0; i < 2; i++) {
            HubPad *pad = &g_unk00a90fbc[i];
            if (g_unk00acc8a0[i] != 0) {
                if ((pad->buttons_held & g_unk00933138) != 0 && (pad->buttons_held & g_unk0093313c) == 0) {
                    left++;
                } else if ((pad->buttons_held & g_unk0093313c) != 0 && (pad->buttons_held & g_unk00933138) == 0) {
                    right++;
                }
                if (pad->buttons_pressed & g_unk0093317c) {
                    if (UAT(Game_AreaSave, HubMiniKitArea * 16 + 8, u8) != 0 && g_unk009c2708 != 0) {
                        if (TriggerAutoSave() != 0) {
                            g_unk009c2708 = 0;
                            cancel = 1;
                        } else if (g_unk009c2704 == 0) {
                            NewMenuBatte(0x3e8, -1, -1);
                            g_unk009c2704 = 1;
                        }
                    } else {
                        cancel = 1;
                    }
                }
                if (pad->buttons_pressed & g_unk00933178) {
                    if (FUN_004974c0() != 0) {
                        MakeMenuPacket();
                        Hint_CancelCurrent();
                        NewMenuBatte(0xf, 1, -1);
                        g_unk009c2700 = 1;
                    } else if (UAT(Game_AreaSave, HubMiniKitArea * 16 + 8, u8) == 0) {
                        CoinTotalScale = 1.5f;
                        PlaySfx("Shop_NotEnufMuny", 0);
                    }
                }
            }
        }
    }
    i32 index = g_unk009c26ec;
    i32 previous = index;
    i32 count;
    if (left != 0 && right == 0) {
        g_unk009c26f8 = -1.0f;
        count = 0;
        do {
            index--;
            if (index < 0) {
                index = AREACOUNT;
            }
            if (++count >= AREACOUNT) {
                break;
            }
        } while ((UAT(ADataList, index * 0xac + 0x7c, u8) & 0x10) == 0);
    } else if (right != 0 && left == 0) {
        g_unk009c26f8 = 1.0f;
        count = 0;
        do {
            index++;
            if (index >= AREACOUNT) {
                index = 0;
            }
            if (++count >= AREACOUNT) {
                break;
            }
        } while ((UAT(ADataList, index * 0xac + 0x7c, u8) & 0x10) == 0);
    } else {
        goto done;
    }
    g_unk009c26ec = index;
    if (index != previous) {
        g_unk009c26f0 = 0.0f;
        g_unk009c26fc = 1.0f;
        PlaySfx("JForcePush", &g_unk00911444);
    }
done:
    if (cancel != 0) {
        GameAudio_PlaySfx(0x3a, NULL, 0, 0);
        MenuReset();
        HubMiniKitPanelTime = 0.0f;
        HubMiniKitArea = -1;
        g_unk009c2130 = 0.0f;
        LevLock[2] = 1;
        LevTime[2] = 0.6f;
    }
}

extern u8 g_unk009ad3d2;
extern i32 g_unk00aab2e0;
extern i32 g_unk009c26f4;
extern i32 g_unk009b5598;
extern f32 LevTime[16];
extern f32 g_unk_00acc8cc;
extern f32 g_unk009c26dc;
extern f32 g_unk009c26e0;
extern void (*g_unk009c270c)(WORLDINFO_s *);
extern i32 obstacle_gizmotype_id;
struct HubSpecialView;
extern HubSpecialView *g_unk009c3098[12];
extern i32 hub_startoutsidebonusdoor_area;
extern i32 last_hub_area;
extern f32 HubAreaTime;
extern f32 HubEpisodeTime;
extern f32 HubStatsTime;
extern f32 HubMiniKitPanelTime;
extern i32 Arcade;
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
void HubAreaInfo_Init(WORLDINFO_s *world);
void HubEpisodeInfo_Init(WORLDINFO_s *world);
void FUN_004ed390(WORLDINFO_s *world);
void Unk_004947d0(HubMkWorld *w);
void FUN_005f4bd0(WORLDINFO_s *world, i32 a, i32 b, i32 c, i32 d, i32 e, i32 f);
void CutScenePlayer_Reset(void);
char *FUN_005cab70(struct Unk005cab70Obj *obj, const char *name);

void FUN_0049be60(WORLDINFO_s *world) {
    g_unk009ad3d2 |= 1;
    if (StartupGameFlag0 != 0) {
        HubAreaPanelX = g_unk009139b4;
        g_unk0091141c = 1.0f;
    } else if (g_unk009b5598 != 0) {
        HubAreaPanelX = g_unk009139cc;
        g_unk0091141c = 1.0f;
    } else {
        HubAreaPanelX = g_unk00aab2e0 != 0 ? g_unk00913984 : g_unk0091399c;
        g_unk0091141c = 0.8f;
    }
    HubAreaInfo_Init(world);
    HubEpisodeInfo_Init(world);
    g_unk009c2134 = (i32)GizmoFindByName(UAT(world, 0x2ad8, GIZMOSYS_s *), obstacle_gizmotype_id, "conveyor_test");
    g_unk009c26f4 = (i32)NuSplineFind(UAT(world, 0x140, nugscn_s *), "mini_cam_e1_1");
    if (g_unk009c2134 == 0) {
        g_unk009c26f4 = 0;
    }
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[0], "lock_4_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[1], "lock_4_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[2], "lock_5_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[3], "lock_5_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[4], "lock_6_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[5], "lock_6_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[6], "lock_b_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[7], "lock_b_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[8], "lock_4_7_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[9], "lock_4_7_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[10], "lock_5_7_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[11], "lock_5_7_on", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[12], "lock_6_7_off", 1);
    NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[13], "lock_6_7_on", 1);
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[15], "holo", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[15], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[16], "ray1", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[16], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[17], "ray2", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[17], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[18], "ray3", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[18], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[19], "relicGlow_A_1", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[19], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[20], "relicGlow_A_2", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[20], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[21], "relicGlow_B_1", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[21], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[22], "relicGlow_B_2", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[22], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[23], "relicGlow_C_1", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[23], 0);
    }
    if (NuSpecialFind(UAT(world, 0x140, nugscn_s *), &LevHSpecial[24], "relicGlow_C_2", 1) != 0) {
        NuSpecialSetVisibility(&LevHSpecial[24], 0);
    }
    HubAreaTime = 0.0f;
    HubArea = -1;
    HubEpisodeTime = 0.0f;
    HubLastArea = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    HubMiniKitPanelTime = 0.0f;
    HubMiniKitArea = -1;
    if (UAT(UAT(world, 0x12c, char *), 0x64, u32) & 0x8000000) {
        FUN_004ed390(world);
    }
    Unk_004947d0((HubMkWorld *)world);
    LevTime[0] = g_unk_00acc8cc = 3.0f;
    g_unk009c26dc = 0.0f;
    g_unk009c26e0 = 0.0f;
    FUN_005f4bd0(world, 12, 18, 15, 0xd0, 0xcf, 0xd1);
    if (StartupGameFlag0 != 0 && g_unk009c270c != 0) {
        g_unk009c270c(world);
    }
    hub_startoutsidebonusdoor_area = -1;
    CutScenePlayer_Reset();
    g_unk009c3098[0] = (HubSpecialView *)FUN_005cab70((Unk005cab70Obj *)world, "fountain");
    g_unk009c3238[0] = GizmoFindByName(UAT(world, 0x2ad8, GIZMOSYS_s *), -1, "fountain");
    if (g_unk009c3098[0] == 0 || g_unk009c3238[0] == 0) {
        g_unk009c3098[0] = 0;
        g_unk009c3238[0] = 0;
    }
    last_hub_area = -1;
    Arcade = 0;
}

struct HubAreaView {
    i32 active; // 0x00
    u8 unk_04[0x24 - 4];
    char *closed_name;    // 0x24
    char *open_name;      // 0x28
    AREADATA_s *area;     // 0x2c
    GIZOBSTACLE_s **door; // 0x30
    nuhspecial_s special; // 0x34
    i32 *key;             // 0x40
    u8 unk_44[0x4c - 0x44];
};

struct HubEpisodeView {
    i16 episode; // 0x00
    u8 unk_02[0x14 - 2];
    u8 open; // 0x14
    u8 unk_15[0x1c - 0x15];
    GIZOBSTACLE_s **door; // 0x1c
    nuhspecial_s special; // 0x20
    u8 unk_2c[0x3c - 0x2c];
};
struct HUBEPISODEINFO_s;
HUBEPISODEINFO_s *HubEpisodeInfo_Get(void);
i32 CustomiserEntryLoaded(struct CustomiserOwnerView *o);
void FUN_005f4e50(void);
extern void (*g_unk009c2710)(WORLDINFO_s *);
extern f32 g_unk009c2118;
extern f32 g_unk009c26dc;
extern f32 g_unk009c26e0;
extern i32 g_unk009c2740;
extern f32 g_unk009c26e8;
i32 Episode_CountOpenAreas(i32 episode, i32 area);
void FUN_004975f0(WORLDINFO_s *world);

void FUN_0049c470(WORLDINFO_s *world) {
    nuhspecial_s closed;
    nuhspecial_s open;
    HubAreaView *areas = (HubAreaView *)HubAreaInfo_Get();
    HubEpisodeView *episodes = (HubEpisodeView *)HubEpisodeInfo_Get();
    i32 i;
    i32 visible;
    if (CustomiserEntryLoaded((CustomiserOwnerView *)world) != 0) {
        FUN_005f4e50();
    }
    if (g_unk009c2710 != 0) {
        g_unk009c2710(world);
    }
    FUN_004975f0(world);
    for (i = 0; areas[i].active != 0; i++) {
        if (areas[i].closed_name == 0 || areas[i].open_name == 0) {
            break;
        }
        NuSpecialFind(UAT(world, 0x140, nugscn_s *), &closed, areas[i].closed_name, 1);
        NuSpecialFind(UAT(world, 0x140, nugscn_s *), &open, areas[i].open_name, 1);
        if (areas[i].area != 0 && UAT(&Game, UAT(areas[i].area, 0x80, u8) * 16 + 0x782f, u8) == 0) {
            NuSpecialSetVisibility(&closed, 0);
            NuSpecialSetVisibility(&open, 1);
        } else if (areas[i].area != 0 && UAT(&Game, UAT(areas[i].area, 0x80, u8) * 16 + 0x782f, u8) != 0) {
            NuSpecialSetVisibility(&closed, 1);
            NuSpecialSetVisibility(&open, 0);
        }
    }
    for (i = 0; areas[i].active != 0; i++) {
        if (areas[i].door != 0) {
            GIZOBSTACLE_s *door = *areas[i].door;
            if (UAT(areas[i].area, 0x8a, i8) != -1) {
                if (Episode_CountOpenAreas(UAT(areas[i].area, 0x8a, i8), UAT(areas[i].area, 0x80, u8)) != 0) {
                    UAT(door, 0xc4, u32) &= ~0x4000;
                    visible = 1;
                } else {
                    UAT(door, 0xc4, u32) |= 0x4000;
                    visible = 0;
                }
            } else {
                if (UAT(&Game, UAT(areas[i].area, 0x80, u8) * 16 + 0x782e, u8) != 0) {
                    UAT(door, 0xc4, u32) &= ~0x4000;
                    visible = 1;
                } else {
                    UAT(door, 0xc4, u32) |= 0x4000;
                    visible = 0;
                }
            }
            if (NuSpecialExistsFn(&areas[i].special) != 0) {
                NuSpecialSetVisibility(&areas[i].special, visible);
            }
        }
    }
    i = 0;
    if (episodes != 0) {
        i32 episode;
        for (; (episode = episodes[i].episode) != -1; i++) {
            if (episodes[i].door != 0 && *episodes[i].door != 0) {
                if (Episode_CountOpenAreas(episode, -1) == 0 && episodes[i].open == 0) {
                    UAT(*episodes[i].door, 0xc4, u32) |= 0x4000;
                    NuSpecialSetVisibility(&episodes[i].special, 0);
                } else {
                    UAT(*episodes[i].door, 0xc4, u32) &= ~0x4000;
                    NuSpecialSetVisibility(&episodes[i].special, 1);
                }
            }
        }
    }
    g_unk009c2118 = 0.0f;
    g_unk009c26dc = 0.0f;
    g_unk009c26e0 = 0.0f;
    g_unk009c2740 = 0;
    g_unk009c26e8 = 0.0f;
}

struct ShopArg;
struct CustomiserOwnerView;
i32 FUN_004ebb20(ShopArg *a);
void FUN_004f3ee0(ShopArg *a);
i32 FUN_004f5500(i32 a);
i32 FUN_005f4eb0(void);
void FUN_005f5050(CustomiserOwnerView *world);
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
i32 CustomiserCharactersLoaded(void);
i32 MenuAutosaveBusyCheck(void);
void FUN_004222e0(void);
u32 Hub_CanStartMenu(u32 mask, u32 *out);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddMiscPickups(nuvec_s *pos, i32 player_id, i32 coins, i32 torpedoes, i32 a);
struct MISSIONSYS_s;
extern MISSIONSYS_s *MissionSys;
i32 Missions_PartyAvailable(MISSIONSYS_s *system);
i32 Episode_IsComplete(EDATA_s *episode, i32 *count);
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info);
HUBEPISODEINFO_s *HubEpisodeInfo_FindNearestMapToPlayers(u32 players);
HUBEPISODEINFO_s *HubEpisodeInfo_FindFromEpisodeIndex(i32 index);
GIZBUILDIT *FUN_0060eca0(WORLDINFO_s *world, GameObject_s *player, i32 mode, i32 a);
void PlaySfxAndSetPitch(char *name, nuvec_s *position, f32 pitch);
void Hub_UpdateMiniKits(WORLDINFO_s *wi);
extern u8 g_unk00995770[0x7f80];
extern u8 g_unk0099d708[0x7f80];
extern i32 g_unk00ace868;
extern f32 DrawCoinTotalTime;
extern i32 SHOPACTIVE;
extern u16 g_unk009ad3c4;
extern i32 HubCompletionPoints;
extern f32 g_unk009c48ec;
extern f32 g_unk009c4930;
extern i32 g_unk009c43e4;
extern i32 g_unk009c43e0;
extern f32 g_unk00acc918;

struct GIZOBSTACLE_s {
    char name[0x10];   // 0x00
    nuvec_s position;  // 0x10
    nuvec_s position2; // 0x1c
    u8 pad28[0xc4 - 0x28];
    u32 flags; // 0xc4
};

extern i32 EPISODECOUNT;
extern i32 g_unk009c48d4;
extern GameObject_s *player2;
extern GIZMO_s *LevGizmo[12];
extern GIZBUILDIT *HubBuildIt[12];
extern void (*g_unk009c2714)(WORLDINFO_s *);

// from lb1 batman/hub_unk.cpp
void Hub_Update(WORLDINFO_s *world) {
    u32 start_mask;
    i32 menu = GetMenuID();
    HUBAREAINFO_s *areas = HubAreaInfo_Get();
    HUBEPISODEINFO_s *episodes = HubEpisodeInfo_Get();
    i32 i;
    i32 active;
    f32 target;
    u32 can;
    nuvec_s position;
    int num_done;

    if (StartupGameFlag0 != 0 && g_unk009ad3c4 >= HubCompletionPoints && ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        i32 who = 0;
        if (player2 != 0 && qrand() < 0x8000) {
            who = 1;
        }
        f32 chance = qrand() * (1.0f / 65535.0f);
        i32 value;
        if (chance < 0.05f) {
            value = 10000;
        } else if (chance < 0.15f) {
            value = 1000;
        } else if (chance < 0.575f) {
            value = 100;
        } else {
            value = 10;
        }
        position.x = 0.0f;
        position.y = qrand() * (1.0f / 65535.0f) + 0.21f;
        position.z = qrand() * (1.0f / 65535.0f) + 0.5f;
        NuVecRotateY(&position, &position, qrand());
        NuVecAdd(&position, &position, &Player[who]->upper_position);
        AddMiscPickups(&position, 0, value, 0, 0);
    }
    if (g_unk009c2740 == 0) {
        HubBuildits_Update();
        g_unk009c2740 += 1;
    }
    FUN_004976b0(world, 0);
    FUN_004977d0(world, 0);
    if (MenuAutosaveBusyCheck()) {
        statstime = 0.0f;
        cointotaltime = 0.0f;
        goldbricktime = 0.0f;
        g_unk009c26e8 = 1.0f;
    } else if (menu == 0xc || menu == 0xd || menu == 0xe || menu == 0xf) {
        g_unk009c26e8 = 1.0f;
    }
    HubTrueJediTypeAlpha =
        (i32)(NuSinApprox((u16)(i32)((f64)(NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0f) * 65536.0)) * 16.0 + 80.0);
    if (menu == 8) {
        g_unk009c2118 = 1.0f;
    } else if (g_unk009c2118 > 0.0f) {
        g_unk009c2118 -= FRAMETIME * 0.333f;
        if (g_unk009c2118 < 0.0f) {
            g_unk009c2118 = 0.0f;
        }
    }
    g_unk009c26dc = SeekLinearF(g_unk009c26dc, g_unk009c26e0, FRAMETIME * 20.0f);
    if (g_unk009c26dc == g_unk009c26e0) {
        g_unk009c26e0 = qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
    }
    if (g_unk009c26e8 > 0.0f) {
        g_unk009c26e8 -= FRAMETIME;
    }
    FUN_004222e0();

    can = Hub_CanStartMenu(0x8000000, 0);
    g_unk00ace868 = 0;
    if (LevLock[1]) {
        if (!can) {
            LevLock[1] = 0;
        }
    } else if (LevTime[1] > 0.0f) {
        LevTime[1] -= FRAMETIME;
    } else if (GetMenuID() == -1 && can) {
        HUBEPISODEINFO_s *nearest = HubEpisodeInfo_FindNearestMapToPlayers(can);
        if (nearest != 0 && nearest->level != 0 && Episode_CountOpenAreas(((EDATA_s *)nearest->level)->index, -1) != 0) {
            if (bgGetProcActive() == 0 || FUN_004919e0() == 0 ||
                (((EDATA_s *)nearest->level)->index != -1 && g_unk00ad33c0.FUN_00645970(((EDATA_s *)nearest->level)->index) != 0)) {
                MakeMenuPacket();
                g_unk00ace858 = nearest;
                NewMenuBatte(0x10, -1, -1);
                Hint_CancelCurrent();
            }
        }
    }

    if (SHOPACTIVE != 0) {
        if (FUN_004ebb20((ShopArg *)world)) {
            DrawCoinTotalTime = 1.0f;
        }
        can = 0;
    } else {
        can = Hub_CanStartMenu(0xf1000000, &start_mask);
    }
    if (LevLock[0]) {
        if (!can) {
            LevLock[0] = 0;
        }
    } else if (LevTime[0] > 0.0f) {
        if (!MenuAutosaveBusyCheck()) {
            LevTime[0] -= FRAMETIME;
        }
    } else if (GetMenuID() == -1 && can &&
               (FUN_004f5500(start_mask & 0x10000000   ? 1
                             : start_mask & 0x40000000 ? 2
                             : start_mask & 0x80000000 ? 3
                             : start_mask & 0x20000000 ? 5
                                                       : -1) ||
                (start_mask & 0x1000000))) {
        SHOPACTIVE = 1;
        memcpy(g_unk00995770, &Game, sizeof(g_unk00995770));
        MakeMenuPacket();
        Hint_CancelCurrent();
        NewMenuBatte(0xd, -1, -1);
        g_unk009c48ec = 0.0f;
        g_unk009c4930 = 1.0f;
        g_unk009c43e4 = 0;
        g_unk009c43e0 = 0;
    }
    FUN_004f3ee0((ShopArg *)world);

    if (CustomiserEntryLoaded((CustomiserOwnerView *)world) && CustomiserCharactersLoaded()) {
        can = Hub_CanStartMenu(0x10, 0);
    } else {
        can = 0;
    }
    if (LevLock[4]) {
        if (!can) {
            LevLock[4] = 0;
        }
    } else if (LevTime[4] > 0.0f) {
        if (!MenuAutosaveBusyCheck()) {
            LevTime[4] -= FRAMETIME;
        }
    } else if ((GetMenuID() == -1 && can && !Hub_AnyCustomiserSlotState2()) || FUN_005f4eb0()) {
        memcpy(g_unk0099d708, &Game, sizeof(g_unk0099d708));
        MakeMenuPacket();
        NewMenuBatte(0xc, -1, -1);
        Hint_CancelCurrent();
        g_unk00936690 = 0;
    }
    FUN_005f5050((CustomiserOwnerView *)world);

    if (Missions_PartyAvailable(0)) {
        can = Hub_CanStartMenu(0x4000000, 0);
    } else {
        can = 0;
    }
    if (LevLock[3]) {
        if (!can) {
            LevLock[3] = 0;
        }
    } else if (LevTime[3] > 0.0f) {
        if (!MenuAutosaveBusyCheck()) {
            LevTime[3] -= FRAMETIME;
        }
    } else if (GetMenuID() == -1 && can) {
        MakeMenuPacket();
        NewMenuBatte(8, -1, -1);
        Hint_CancelCurrent();
    }

    active = -1;
    if (g_unk00ac16a0 != 0.0f) {
        HubArea = -1;
        HubAreaTime = 0.0f;
    } else {
        if (episodes != 0) {
            i32 episode;
            for (i = 0; (episode = episodes[i].episode) != -1; i++) {
                if (episodes[i].gizmo_ptr != 0 && GizmoGetOutput(world->gizmoSys2b0c, episodes[i].gizmo_ptr, episodes[i].output, 0)) {
                    active = episode;
                    if (episode == 0x64) {
                        Episode_CountOpenAreas(0, -1);
                        if (EpCompleteCount == 0) {
                            active = -1;
                        }
                    }
                    break;
                }
            }
            if (g_unk00acc918 > 0.0f) {
                active = -1;
            }
            for (i = 0; (episode = episodes[i].episode) != -1; i++) {
                HUBEPISODEINFO_s *entry = &episodes[i];
                if (entry->gizmo_ptr != 0 && entry->gizmo_ptr->object != 0) {
                    if (episode != active && active != -1) {
                        ((GIZOBSTACLE_s *)entry->gizmo_ptr->object)->flags |= 0x4000;
                    } else if (entry->open != 0 || Episode_CountOpenAreas(episode, -1)) {
                        ((GIZOBSTACLE_s *)entry->gizmo_ptr->object)->flags &= ~0x4000;
                    }
                }
            }
            if (Missions_PartyAvailable(MissionSys)) {
                HUBEPISODEINFO_s *entry = HubEpisodeInfo_FindFromEpisodeIndex(0x65);
                if (entry != 0) {
                    entry->open = 1;
                    NuSpecialSetVisibility((nuhspecial_s_491c50 *)entry->sp, 1);
                }
            }
            FUN_00491cc0(world);
            if (HubAreaTime == 0.0f) {
                HubArea = active;
            }
            target = HubArea != -1 && HubArea == active ? 1.0f : 0.0f;
            HubAreaTime = SeekLinearF(HubAreaTime, target, FRAMETIME * 2.0f);
        }
    }
    active = -1;
    if (areas != 0) {
        for (i = 0; i < EPISODECOUNT; i++) {
            HUBEPISODEINFO_s *entry = HubEpisodeInfo_FindFromEpisodeIndex(i);
            if (entry != 0) {
                Episode_IsComplete((EDATA_s *)entry->level, &num_done);
            }
        }
        for (i = 0; areas[i].area != 0; i++) {
            if (areas[i].areadata != 0 && areas[i].gizmo_ptr != 0 && GizmoGetOutput(world->gizmoSys2b0c, areas[i].gizmo_ptr, 1, 0)) {
                active = ((AREADATA_s *)areas[i].areadata)->index;
                break;
            }
        }
        i = 0;
        if (active != -1) {
            for (; areas[i].area != 0; i++) {
                if (areas[i].gizmo_ptr != 0 && areas[i].areadata != 0 && ((AREADATA_s *)areas[i].areadata)->index != active) {
                    ((GIZOBSTACLE_s *)areas[i].gizmo_ptr->object)->flags |= 0x4000;
                }
            }
        } else {
            for (; areas[i].area != 0; i++) {
                if (areas[i].gizmo_ptr != 0 && HubAreaInfo_IsAreaOpen(world, &areas[i])) {
                    ((GIZOBSTACLE_s *)areas[i].gizmo_ptr->object)->flags &= ~0x4000;
                    if (NuSpecialExistsFn((nuhspecial_s *)areas[i].sp)) {
                        NuSpecialSetVisibility((nuhspecial_s_491c50 *)areas[i].sp, 1);
                    }
                }
            }
        }
    }

    menu = GetMenuID();
    if (g_unk00ac16a0 == 0.0f && menu == -1) {
        i32 area = -1;
        if (!(HubArea != -1 && HubAreaTime > 0.0f) && active != -1) {
            area = active;
        }
        if (HubEpisodeTime == 0.0f) {
            HubLastArea = area;
            last_hub_area = area;
        }
        target = HubLastArea != -1 && HubLastArea == area ? 1.0f : 0.0f;
        HubEpisodeTime = SeekLinearF(HubEpisodeTime, target, FRAMETIME * 2.0f);
    } else {
        HubAreaTime = 0.0f;
        HubArea = -1;
        HubEpisodeTime = 0.0f;
        HubLastArea = -1;
        HubStatsTime = 0.0f;
        HubEpisode = -1;
        HubMiniKitPanelTime = 0.0f;
        HubMiniKitArea = -1;
    }

    active = -1;
    i = 0;
    if (areas != 0 && g_unk00ac16a0 == 0.0f) {
        for (; areas[i].area != 0; i++) {
            if (areas[i].areadata != 0 && g_unk009aceb4[((AREADATA_s *)areas[i].areadata)->index].open != 0 && areas[i].camera_gizmo != 0 &&
                GizmoGetOutput(world->gizmoSys2b0c, areas[i].camera_gizmo, 1, 0)) {
                GIZOBSTACLE_s *anchor = (GIZOBSTACLE_s *)areas[i].camera_gizmo->object;
                if ((HUB_IS_PLAYER(Player[0]) && Player[0]->b24d != 0 &&
                     NuVecXZDistSqr(&Player[0]->position, &anchor->position2, 0) < 0.09f) ||
                    (HUB_IS_PLAYER(Player[1]) && Player[1]->b24d != 0 &&
                     NuVecXZDistSqr(&Player[1]->position, &anchor->position2, 0) < 0.09f)) {
                    active = ((AREADATA_s *)areas[i].areadata)->index;
                    break;
                }
            }
        }
    }
    if (g_unk009c2134 != 0) {
        if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)g_unk009c2134, 1, 0)) {
            active = g_unk009c26ec;
        } else {
            active = -1;
        }
    }
    if (LevLock[2]) {
        if (active == -1) {
            LevLock[2] = 0;
        }
    } else if (LevTime[2] > 0.0f) {
        LevTime[2] -= FRAMETIME;
    }
    if (g_unk00ac16a0 != 0.0f) {
        HubMiniKitPanelTime = 0.0f;
        HubMiniKitArea = -1;
        g_unk009c2130 = 0.0f;
    } else if (!LevLock[2]) {
        i32 area = -1;
        if (!(HubArea != -1 && HubAreaTime > 0.0f) && !(HubLastArea != -1 && HubEpisodeTime > 0.0f) && active != -1 &&
            (HUB_IS_PLAYER(Player[0]) || HUB_IS_PLAYER(Player[1]))) {
            area = g_unk009c2134 != 0 ? g_unk009c26ec : active;
        }
        if (HubMiniKitPanelTime == 0.0f) {
            if (HubMiniKitArea != area) {
                g_unk009c2130 = 0.0f;
            }
            HubMiniKitArea = area;
            areas = HubAreaInfo_FindFromAreaIndex(area);
        }
        if (HubMiniKitArea != -1 && HubMiniKitArea == area) {
            if ((HUB_IS_PLAYER(Player[0]) && ((GAMEPAD_s *)Player[0]->p112c)->buttons_held == 0 &&
                 ((GAMEPAD_s *)Player[0]->p112c)->input_magnitude == 0.0f) ||
                (HUB_IS_PLAYER(Player[1]) && ((GAMEPAD_s *)Player[1]->p112c)->buttons_held == 0 &&
                 ((GAMEPAD_s *)Player[1]->p112c)->input_magnitude == 0.0f)) {
                g_unk009c2130 += FRAMETIME;
            } else {
                g_unk009c2130 = 0.0f;
            }
            target = 1.0f;
        } else {
            g_unk009c2130 = 0.0f;
            target = 0.0f;
        }
        if (GetMenuID() == 0xe || GetMenuID() == 0xf) {
            target = 1.0f;
        }
        HubMiniKitPanelTime = SeekLinearF(HubMiniKitPanelTime, target, FRAMETIME * 2.0f);
        if (g_unk009c2130 >= g_unk00911470) {
            MakeMenuPacket();
            Hint_CancelCurrent();
            NewMenuBatte(0xe, -1, -1);
            PlaySfxAndSetPitch("JForcePush", 0, 1.5f);
        }
    }
    Hub_UpdateMiniKits(world);

    GIZBUILDIT *near_buildit = FUN_0060eca0(WORLD, Player[0], 2, g_unk009c48d4);
    if (g_unk00ac16a0 != 0.0f) {
        HubEpisode = -1;
        HubStatsTime = 0.0f;
    } else {
        i32 buildit = -1;
        if (areas != 0) {
            for (i = 0; areas[i].area != 0 && buildit == -1; i++) {
                if (areas[i].gizmo2_ptr != 0 && !GizmoGetOutput(world->gizmoSys2b0c, areas[i].gizmo2_ptr, 0, 0) &&
                    HUB_IS_PLAYER(Player[0]) && Player[0]->b9db != 0x2d) {
                    if ((((GIZBUILDIT *)areas[i].gizmo2_ptr->object)->availability.flag_04) ||
                        (near_buildit != 0 && near_buildit == areas[i].gizmo2_ptr->object)) {
                        buildit = i;
                    }
                }
            }
        }
        if (LevGizmo[0] != 0) {
            if (buildit == -1 && !GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[0], 0, 0)) {
                if (HUB_IS_PLAYER(Player[0]) && Player[0]->b9db != 0x2d) {
                    if ((HubBuildIt[0]->availability.flag_04) || (near_buildit != 0 && near_buildit == HubBuildIt[0])) {
                        buildit = 999;
                    }
                }
                if (g_unk009ad3c6 < 160.0) {
                    GizmoSetVisibility(world->gizmoSys2b0c, LevGizmo[0], 0, 0);
                    HubSetBuildItPiecesVisible((GIZBUILDIT *)LevGizmo[0]->object, (i32)(g_unk009ad3c6 * 0.5));
                } else if (!(((GIZBUILDIT *)LevGizmo[0]->object)->active_7a)) {
                    GizmoActivate(world->gizmoSys2b0c, LevGizmo[0], 1, 0);
                }
            } else if (GizmoGetOutput(world->gizmoSys2b0c, LevGizmo[0], 0, 0)) {
                g_unk009ad3c8 |= 0x80;
            }
        }
        if (HubStatsTime == 0.0f) {
            HubEpisode = buildit;
        }
        target = HubEpisode != -1 && HubEpisode == buildit ? 1.0f : 0.0f;
        HubStatsTime = SeekLinearF(HubStatsTime, target, FRAMETIME * 2.0f);
    }
    if (g_unk009c2714 != 0) {
        g_unk009c2714(world);
    }
    if (HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 || HubEpisode != -1 || ((menu = GetMenuID()) != -1 && menu != 0xd)) {
        Hint_CancelCurrent();
    }
    fun_lb1x00476210();
}

void FUN_005f5500(void);
void FUN_004f59a0(char *world);
struct vufnt_s;
extern "C" vufnt_s *QFont3DZ;
extern f32 g_unk009c26dc;
extern u16 g_unk009ad3c4;
extern i32 HubCompletionPoints;
extern f32 g_unk009ad3d4;
extern u8 g_unk009c2744;

// from lb1 batman/hub_unk.cpp
void FUN_005f5500(void);
void FUN_004f59a0(char *world);
struct vufnt_s;
extern "C" vufnt_s *QFont3DZ;
extern f32 g_unk009c26dc;
extern u16 g_unk009ad3c4;
extern i32 HubCompletionPoints;
extern f32 g_unk009ad3d4;
extern u8 g_unk009c2744;

// from lb1 batman/hub_unk.cpp
void FUN_005f5500(void);
void FUN_004f59a0(char *world);
struct vufnt_s;
extern "C" vufnt_s *QFont3DZ;
extern f32 g_unk009c26dc;
extern u16 g_unk009ad3c4;
extern i32 HubCompletionPoints;
extern f32 g_unk009ad3d4;
extern u8 g_unk009c2744;

// from lb1 batman/hub_unk.cpp
void Hub_Draw3D(WORLDINFO_s *world) {
    if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
        FUN_005f5500();
    }
    FUN_004f59a0((char *)world);
    Hub_DrawMiniKits(world);
    if (QFont3DZ != NULL) {
        i32 spin = (i32)((f64)NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0);
        u16 angle = (u16)(i32)((f64)NuSinApprox(spin) * 2730.0 + (f32)((g_unk009139f4 << 16) / 360));
        i32 pulse = (i32)((f64)NuFmod(GameTimer.time_elapsed, 3.21f) / (f64)3.21f * 65536.0);
        f32 bob = NuSinApprox(pulse) * g_unk009139f8;
        i32 alpha = (i32)((f64)g_unk009c26dc * 15.0 + 56.0);
        char text[128];
        f32 matrix[16];
        u32 colour;
        sprintf(text, "%.1f%%", (f64)(g_unk009ad3c4 * 100) / (f64)HubCompletionPoints);
        NuMtxSetRotationYInline(matrix, angle);
        NuMtxTranslate((numtx_s *)matrix, &g_unk0091140c);
        matrix[13] += bob;
        NuQFntPushPrintMode(4);
        NuQFntSet(QFont3DZ);
        NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
        NuQFntSetCoordinateSystem(4);
        colour = ((((u32)alpha << 8) | (u8)g_unk00913a00) << 8 | (u8)g_unk009139fc) << 8 | g_unk009c2744;
        NuQFntSetColour(QFont3DZ, colour);
        NuQFntSetScale(QFont3DZ, 0.00375f, 0.005f);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntStringWidthUTF8Unk(QFont3DZ, text) * 0.5), 0.0f, 0.0f);
        NuQFntPrintU(QFont3DZ, text);
        NuQFntPopPrintMode();
        Text_MakeTime(g_unk009ad3d4, 1, 1, 1, text);
        NuMtxSetRotationYInline(matrix, angle);
        NuMtxTranslate((numtx_s *)matrix, &g_unk0091140c);
        bob += matrix[13];
        matrix[13] = (f32)(bob + (f64)0.16f);
        NuQFntPushPrintMode(4);
        NuQFntSet(QFont3DZ);
        NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
        NuQFntSetCoordinateSystem(4);
        colour = ((((u32)alpha << 8) | (u8)g_unk00913a00) << 8 | (u8)g_unk009139fc) << 8 | g_unk009c2744;
        NuQFntSetColour(QFont3DZ, colour);
        NuQFntSetScale(QFont3DZ, 0.0028124998f, 0.00375f);
        NuQFntMove(QFont3DZ, (f32)(-NuQFntStringWidthUTF8Unk(QFont3DZ, text) * 0.5), 0.0f, 0.0f);
        NuQFntPrintU(QFont3DZ, text);
        NuQFntPopPrintMode();
        if (NuSpecialExistsFn(&LevHSpecial[15])) {
            nuvec_s position = *NuSpecialGetDrawPos(&LevHSpecial[15]);
            NuMtxSetRotationYInline(matrix, angle);
            NuMtxTranslate((numtx_s *)matrix, &position);
            NuSpecialDrawAtAlpha(&LevHSpecial[15], (numtx_s *)matrix, (f32)(g_unk009c26dc * (f64)0.2f + (f64)0.8f));
        }
    }
}

struct HubPanelAreaData {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0x88 - 0x80];
    u16 challenge_trial_time; // 0x88
    i8 episode_index;         // 0x8a
    u8 pad8b[0xac - 0x8b];
};

struct HubPanelAreaSave {
    u8 pad0[3];
    u8 area_complete; // 0x03
    u8 pad4[0xc - 4];
    f32 challenge_trial_time; // 0x0c
};

static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode);
extern "C" i32 newgamecam;
extern f32 g_unk009c43c8;
extern i16 g_unk009c50d0;
void DrawShopPanel();
extern i16 g_unk009c5154;
extern i32 g_unk00aab300;
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
struct UnkMissionSysView;
struct UnkMissionSave;
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save, i32 complete);
extern f32 HubAreaTime;
extern f32 HubEpisodeTime;
extern f32 HubMiniKitPanelTime;
extern f32 HubStatsTime;

// from lb1 batman/hub_unk.cpp
void Hub_DrawPanel(WORLDINFO_s *world) {
    char text[256];
    if (newgamecam != 0) {
        f32 fade = 0.0f;
        if (g_unk009c43c8 < 2.0f) {
            fade = 0.0f;
        } else if (g_unk009c43c8 < 2.5f) {
            fade = (f32)((g_unk009c43c8 - 2.0) * 2.0);
        } else if (g_unk009c43c8 < 7.5) {
            fade = 1.0f;
        } else if (g_unk009c43c8 < 8.0f) {
            fade = (f32)(1.0f - (g_unk009c43c8 - 7.5) * 2.0f);
        }
        if (fade > 0.0f) {
            SmartTextEx(TTab[g_unk009c50d0], 0.0f, (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f, 0.8f, 0.8f, 0.8f, 0,
                        HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)(fade * 128.0));
        }
    }
    DrawShopPanel();

    if (HubArea != -1 && HubAreaTime > 0.0f) {
        const i32 alpha = (i32)(128.0 * HubAreaTime);
        if (HubArea == 100) {
            i32 mini_count = 0;
            i32 mini_total = 0;
            i32 char_count = 0;
            i32 char_total = 0;
            i32 buildup_count = 0;
            i32 buildup_total = 0;
            i32 story_count = 0;
            i32 story_total = 0;
            i32 free_count = 0;
            i32 free_total = 0;
            i32 red_count = 0;
            i32 red_total = 0;
            i32 i = 0;
            for (; i < EPISODECOUNT; ++i) {
                Episode_CountOpenAreas(i, -1);
                mini_count += EpMiniKitCount;
                mini_total += EpMiniKitTotal;
                char_count += EpCharKitCount;
                char_total += EpCharKitTotal;
                buildup_count += EpBuildUpCount;
                buildup_total += EpBuildUpTotal;
                if (g_unk00aab2e0 != 0) {
                    story_count += EpStoryBuildUpCount;
                    story_total += EpStoryBuildUpTotal;
                    free_count += EpFreePlayBuildUpCount;
                    free_total += EpFreePlayBuildUpTotal;
                }
                red_count += EpRedBrickCount;
                red_total += EpRedBrickTotal;
            }
            g_unk00911418 = g_unk0091141c;
            f32 x;
            if (g_unk00aab2e0 != 0) {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, g_unk00938a90 + HubEpisodeSubtitleY - g_unk00938a98, 100, 100,
                                 NuSinApprox((i32)(16384.0 * HubAreaTime)), 1.0f, 1.0f, 0);
                    sprintf(text, "%i/%i", story_count, story_total);
                    Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0,
                             0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c5288], x, HubTrueJediLabelOffset + HubEpisodeSubtitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)(HubTrueJediTypeAlpha * HubAreaTime));
                }
                x = HubAreaPanelX[4];
                if (x > -99.0f) {
                    FUN_004deae0(x, g_unk00938a90 + HubEpisodeSubtitleY - g_unk00938a98, 100, 100,
                                 NuSinApprox((i32)(16384.0 * HubAreaTime)), 1.0f, 1.0f, 0);
                    sprintf(text, "%i/%i", free_count, free_total);
                    Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0,
                             0x7f, alpha);
                    SmartTextEx(TTab[g_unk009c528c], x, HubTrueJediLabelOffset + HubEpisodeSubtitleY, 1.0f, HubTrueJediLabelScale,
                                HubTrueJediLabelScale, HubTrueJediLabelScale, 0, HubTrueJediLabelRed, HubTrueJediLabelGreen,
                                HubTrueJediLabelBlue, HubTrueJediLabelWidth, 1, NULL, 0, (i32)(HubTrueJediTypeAlpha * HubAreaTime));
                }
            } else {
                x = HubAreaPanelX[1];
                if (x > -99.0f) {
                    FUN_004deae0(x, g_unk00938a90 + HubEpisodeSubtitleY - g_unk00938a98, 100, 100,
                                 NuSinApprox((i32)(16384.0 * HubAreaTime)), 1.0f, 1.0f, 0);
                    sprintf(text, "%i/%i", buildup_count, buildup_total);
                    Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f, g_unk00938a94 * g_unk00911418, g_unk00938a94, g_unk00938a94, 0, 0xff, 0,
                             0x7f, alpha);
                }
            }
            x = HubAreaPanelX[0];
            if (x > -99.0f) {
                Hub_DrawMiniKitCount(mini_count, x, HubEpisodeSubtitleY, mini_total, HubAreaTime);
            }
            x = HubAreaPanelX[2];
            if (x > -99.0f) {
                Hub_DrawImportantBrick(255, x, HubEpisodeSubtitleY, HubAreaTime, red_count, red_total);
            }
            if (GOLDBRICKPOINTS > 0) {
                x = HubAreaPanelX[3];
                if (x > -99.0f) {
                    Hub_DrawImportantBrick(0x100, x, HubEpisodeSubtitleY, HubAreaTime, UAT(&Game, 0x7d3e, u8), GOLDBRICKPOINTS);
                }
            }
            if (g_unk00aab330 != 0) {
                x = HubAreaPanelX[5];
                if (x > -99.0f) {
                    g_unk009c2738 = 1;
                    Hub_DrawMiniKitCount(char_count, x, HubEpisodeSubtitleY, char_total, HubAreaTime);
                }
            }
            g_unk00911418 = 1.0f;
        } else if (HubArea == 101) {
            if (MissionSys != NULL) {
                Hub_DrawImportantBrick(
                    g_unk00aab300 != 0 ? 0x100 : -1, 0.0f, HubEpisodeSubtitleY, HubAreaTime,
                    Missions_NumCompleted((struct UnkMissionSysView *)MissionSys, (struct UnkMissionSave *)((u8 *)&Game + 0x7dc0), 0),
                    ((u8 *)MissionSys)[0x1c]);
            }
        } else if (HubArea == 102) {
            i32 gold_total = 0;
            i32 gold_count = 0;
            HubPanelAreaData *area = (HubPanelAreaData *)ADataList;
            HubPanelAreaSave *save = (HubPanelAreaSave *)((u8 *)&Game + 0x782c);
            for (i32 i = 0; i < AREACOUNT; ++i, ++area) {
                if ((area->flags & 0x62) != 0 || area->episode_index != -1 || (area->flags & 0x10) != 0 || (area->flags & 0x2000) != 0) {
                    continue;
                }
                if ((area->flags & 0x100) != 0) {
                    if (EpisodeGoldBrickForSuperBonus != 0) {
                        ++gold_total;
                        if (save[i].area_complete != 0) {
                            ++gold_count;
                        }
                    }
                } else if ((area->flags & 4) != 0) {
                    ++gold_total;
                    if (save[i].challenge_trial_time < area->challenge_trial_time) {
                        ++gold_count;
                    }
                } else if ((area->flags & 0x800) == 0) {
                    ++gold_total;
                    if (save[i].area_complete != 0) {
                        ++gold_count;
                    }
                }
            }
            Hub_DrawImportantBrick(0x100, 0.0f, HubEpisodeTitleY, HubAreaTime, gold_count, gold_total);
            SmartTextEx(TTab[g_unk009c5154], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                        HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
        } else if (HubArea >= 0 && HubArea < EPISODECOUNT) {
            Hub_DrawEpisodeStats(HubArea, HubAreaTime);
        }
    }

    if (HubLastArea != -1 && HubEpisodeTime > 0.0f) {
        if (((HubPanelAreaData *)ADataList)[HubLastArea].flags & 0x100) {
            HubDrawSuperBonusStats((HubStatsArea *)&((HubPanelAreaData *)ADataList)[HubLastArea], HubEpisodeTime);
        } else if (((HubPanelAreaData *)ADataList)[HubLastArea].flags & 4) {
            if (g_unk009c3cec != 0 && HubLastArea == UAT(g_unk009c3cec, 0x80, u8)) {
                HubDrawArcadeStats(HubEpisodeTime);
            } else {
                HubDrawBonusStats(HubEpisodeTime, HubLastArea, -1, -1);
            }
        } else {
            FUN_004953f0(HubEpisodeTime, HubLastArea, -1);
        }
    }

    if (GetMenuID() == 14 || GetMenuID() == 15) {
        if (g_unk009c2134 != 0) {
            Hub_DrawMiniKitPanel(g_unk009c26ec, g_unk009c26f0);
        } else {
            Hub_DrawMiniKitPanel(HubMiniKitArea, 1.0f);
        }
    } else if (HubMiniKitArea != -1 && HubMiniKitPanelTime > 0.0f) {
        Hub_DrawMiniKitPanel(HubMiniKitArea, HubMiniKitPanelTime);
    }

    if (HubEpisode != -1 && HubStatsTime > 0.0f) {
        if (HubEpisode == 999) {
            const i32 total = UAT(g_unk009c3098[0], 0x6c, u8) * 2;
            Hub_DrawImportantBrick(0x100, 0.0f, HubEpisodeSubtitleY, HubStatsTime,
                                   UAT(&Game, 0x7d3e, u8) > total ? total : UAT(&Game, 0x7d3e, u8), total);
        } else {
            HUBAREAINFO_s *info = HubAreaInfo_Get();
            if (info != NULL) {
                void **gizmo = UAT(info, HubEpisode * 0x4c + 0x40, void **);
                if (gizmo != NULL) {
                    void *buildit = *gizmo;
                    i32 count = UAT(&Game, 0x7d3e, u8);
                    if (count > UAT(buildit, 0x6c, u8)) {
                        count = UAT(buildit, 0x6c, u8);
                    }
                    Hub_DrawImportantBrick(0x100, 0.0f, HubEpisodeSubtitleY, HubStatsTime, count, UAT(buildit, 0x6c, u8));
                }
            }
        }
    }
}

void Unk_InlineUser_00497ea0(HubStatsArea *area, f32 alpha) {
    HubDrawSuperBonusStats(area, alpha);
}

struct Unk009c96b4 {
    u8 pad0[0x24 - 0x0];
    f32 f24;
};

extern Unk009c96b4 *g_unk009c96b4;
extern f32 g_unk009c26fc;
extern f32 g_unk00acb6b4[2];
i32 RotDiff(u16 current, u16 target);
extern u16 g_unk00acb6a0[2];
extern GAMECAMERA_s *GameCam;
extern f32 g_unk009c96f0;
extern f32 g_unk009c96f8;
extern nuvec_s g_unk0093ea38;
i32 Hub_GetAreaValue(i32 area);
extern AREASAVE_s *Game_AreaSave;
extern i32 g_unk009c9130;
extern i32 g_unk009c96ec;
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
extern GAMEPAD_s GamePad[64];
extern u32 g_unk00933128;
extern u32 g_unk0093312c;
extern u8 *const pMissionPacket1;
u16 SeekRot(u16 current, u16 target, f32 rate);
int NuSpecialExistsFn(nuhspecial_s *sp);
i32 Unk_004961e0(i32 idx, HubMkWorld *w);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum, i32 object_, i32 excluded, i32 excluded_count, f32 speed_multiplier,
              i32 flags);
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

extern f32 *g_unk009c9718;
void EnableShadowMapRendering(i32 enable);
extern f32 g_unk00966860;
void FUN_0063e330(void *position, f32 scale, void *set, void *buf);
extern i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);
extern TERRSURFACE_s SurfaceTypes[32];
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
extern i32 g_unk00964e54;
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
char *FUN_0049d190(i32 area, i32 mode);
extern nuvec_s g_unk0093ea74;
void ResetShadowMapRendering(void);
void SetLevelLights(void *set, f32 scale);
extern f32 g_unk009c90b4;
extern f32 g_unk0093ea70;

void Hub_DrawMiniKits(WORLDINFO_s *wi);

extern i32 g_unk009c9704;
extern i32 g_unk009c2700;
extern i32 g_unk009c2708;
extern u32 GAMEPAD_TOGGLELEFT;
extern u32 g_unk0095f73c;
extern u32 g_unk0093317c;
i32 TriggerAutoSave(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
extern i32 g_unk00acb6dc;
extern u32 g_unk00933178;
i32 FUN_004974c0();
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern f32 CoinTotalScale;
extern f32 g_unk009c912c;
extern u8 LevLock[16];
extern f32 LevTime[16];

extern i32 g_unk009cae58;
extern f32 g_unk009cae5c;
extern i16 g_unk009cd710;
void Unk004ecb50();
extern f32 g_unk0093ea10;
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 g_unk00ab092c;
struct UnkMissionSysView;
struct UnkMissionSave;
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save, i32 complete);
extern i16 g_unk009cd79c;
static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode);
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
static void Hub_DrawMiniKitPanel(i32 index, f32 phase);
void Hub_DrawSuperBonusStats(i32 index, f32 phase);
extern HubSpecialView *g_unk009c3098[12];

void HubDrawFreePlaySelect(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5a0(void) {
    if (MenuStopDraw == 0) {
        HubDrawFreePlaySelect();
    }
}

void HubDrawBonusMode(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5c0(void) {
    if (MenuStopDraw == 0) {
        HubDrawBonusMode();
    }
}

void HubDrawSelectMode(void);

// from lb1 legogame/hub_unk.cpp
void FUN_0049f5e0(void) {
    if (MenuStopDraw == 0) {
        HubDrawSelectMode();
    }
}

#include "lb1/legogame/leveldata_unk.h"
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
i32 FUN_006157a0(COLLECTION_s *list, u32 mask, u32 value, i16 *out, int *a, int *b, i32 c);
extern i32 g_unk009c215c;
extern "C" f32 selectmodetime;
extern f32 g_unk009c20a4;
extern i32 g_unk00995718;
extern i32 g_unk009c3d1c;
extern i32 g_unk00934154;
extern i32 g_unk00915ee4;
extern AREASAVE_s g_unk009aceb4[];
extern u32 g_unk0093317c;
extern u8 g_unk009ad3c9;
i32 FUN_00491a40(void);

static inline FADETYPE MakeFadeType(i32 type) {
    FADETYPE fade = {type};
    return fade;
}

// from lb1 batman/hub_unk.cpp
void HubUpdateSelectMode(void) {
    i16 ids[340];
    i32 first;
    i32 second;
    if (FadeSys.fade > 0.0f || (MainRenderTime > 0.0f && GetParentMenuID() != 0x10)) {
        return;
    }
    const i32 area = ((LEVELDATA_s *)LDataList)[hub_new_level].area_index;
    switch (g_unk009c20b4) {
        case 0: {
            i32 confirm = 0;
            i32 down = 0;
            i32 up = 0;
            i32 cancel = 0;
            i32 last_choice = 0;
            if (!(((AREADATA_s *)ADataList)[area].flags & 0x1000)) {
                last_choice = 1;
                if (g_unk00aab330 != 0 && (((AREADATA_s *)ADataList)[area].flags & 0x10)) {
                    last_choice = 2;
                }
            }
            for (i32 player = 0; player < 2 && !confirm && !cancel; ++player) {
                if (MissionPacket[player] != 0) {
                    if (g_unk00933178 & GamePad[player].buttons_pressed) {
                        confirm = 1;
                    } else if (g_unk0093317c & GamePad[player].buttons_pressed) {
                        cancel = 1;
                    } else if ((GAMEPAD_DUP & GamePad[player].left_pressed) != 0 || (GAMEPAD_DUP & GamePad[player].buttons_pressed) != 0) {
                        up = 1;
                    } else if ((GAMEPAD_DDOWN & GamePad[player].left_pressed) != 0 ||
                               (GAMEPAD_DDOWN & GamePad[player].buttons_pressed) != 0) {
                        down = 1;
                    }
                }
            }
            if (confirm) {
                GameAudio_PlaySfx(0x39, NULL, 0, 0);
                // The original tests the address of FUN_00491a40, not its result.
                if (FUN_00491a40 && !FUN_00491a10()) {
                    g_unk00ad33c0.FadeOut(0.0f);
                    g_unk00ad33c0.FUN_00648220(1);
                }
                switch (g_unk009c20c0) {
                    case 0:
                        g_unk009c20b4 = 2;
                        break;
                    case 1:
                        if (((AREADATA_s *)ADataList)[area].flags & 1) {
                            const i32 count = FUN_006157a0((COLLECTION_s *)&VehicleCollection, 0x4002000, 0x2000, ids, &first, &second, 0);
                            if (count == 1) {
                                g_unk009c20b4 = count;
                                HubFreePlayModel[0] = HubFreePlayModel[1] = ids[0];
                                break;
                            }
                            g_unk009c215c = 0;
                            FUN_00498b90(area, first, second);
                            NewMenuBatte(0x13, -1, -1);
                            return;
                        }
                        g_unk009c215c = 0;
                        FUN_00498b90(area, -1, -1);
                        NewMenuBatte(0x13, -1, -1);
                        return;
                    case 2:
                        g_unk009c215c = 0;
                        FUN_00498b90(area, -1, -1);
                        NewMenuBatte(0x13, -1, -1);
                        return;
                    default:
                        return;
                }
                selectmodetime = 0.0f;
                g_unk009c20a4 = 0.6f;
            } else if (cancel) {
                if (FUN_004919e0() && g_unk00ad33c0.IsActive()) {
                    g_unk00ad33c0.ZoomFull(1.0f);
                }
                GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                if (GetParentMenuID() == 0x10) {
                    BackupMenu();
                    return;
                }
                g_unk009c20b4 = 3;
                selectmodetime = 0.0f;
                g_unk009c20a4 = 0.6f;
            } else {
                const i32 previous = g_unk009c20c0;
                if (up) {
                    if (g_unk009c20c0 <= 0) {
                        return;
                    }
                    g_unk009c20c0 = g_unk009c20c0 - 1;
                } else if (down) {
                    if (g_unk009c20c0 >= last_choice) {
                        return;
                    }
                    if (g_unk009aceb4[area].area_complete == 0) {
                        return;
                    }
                    g_unk009c20c0 = g_unk009c20c0 + 1;
                } else {
                    return;
                }
                if (g_unk009c20c0 != previous) {
                    GameAudio_PlaySfx(0x38, NULL, 0, 0);
                }
            }
            return;
        }
        case 1: {
            selectmodetime += FRAMETIME;
            if (!(selectmodetime >= g_unk009c20a4)) {
                return;
            }
            MakeFreePlayModelList(HubFreePlayModel[0], HubFreePlayModel[1], ((LEVELDATA_s *)LDataList)[hub_new_level].area_index, -1, 1);
            g_unk00995718 = 2;
            NextArea_FreePlay = 1;
            FreePlay = 1;
            NewLData = (char *)Area_FindNextPlayLevel(hub_new_level);
            g_unk009c3d1c = 1;
            FadeSys.SetFade(MakeFadeType(3), 0);
            g_unk00934154 = 0;
            return;
        }
        case 2: {
            selectmodetime += FRAMETIME;
            if (!(selectmodetime >= g_unk009c20a4) || NewLData != 0) {
                return;
            }
            NextArea_FreePlay = 0;
            FreePlay = 0;
            NewLData = (char *)&((LEVELDATA_s *)LDataList)[hub_new_level];
            g_unk009c3d1c = 1;
            FadeSys.SetFade(MakeFadeType(3), 0);
            g_unk00934154 = 1;
            return;
        }
        case 3:
            selectmodetime += FRAMETIME;
            if (selectmodetime >= g_unk009c20a4) {
                WipeBackToHub();
            }
            return;
        case 4:
            selectmodetime += FRAMETIME;
            if (selectmodetime >= g_unk009c20a4) {
                NewLData = (char *)WORLD->current_level;
                g_unk00915ee4 = g_unk009c20c0;
                if (g_unk009c20c0 == 2) {
                    g_unk009ad3c9 = 1;
                }
            }
            return;
        default:
            return;
    }
}

extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
void Arcade_AwardPoint(i32 player_index, i32 reset_streak, i32 amount);
extern i32 g_unk009c215c;
extern i32 SuperStoryEpisode;
#include "lb1/legogame/leveldata_unk.h"
i32 FUN_006157a0(COLLECTION_s *list, u32 mask, u32 value, i16 *out, int *a, int *b, i32 c);
void InitSuperStory(i32 episode);
extern i32 g_unk009c3d1c;
extern i32 g_unk00934154;
extern i32 g_unk00995718;

// from lb1 batman/hub_unk.cpp
void HubUpdateBonusMode(void) {
    i32 first;
    i32 second;
    i32 player_up[2];
    i32 player_down[2];
    i32 player_left[2];
    i32 player_right[2];
    if (FadeSys.fade > 0.0f || MainRenderTime > 0.0f) {
        return;
    }
    if (HubBlipL[0] > 0.0f) {
        HubBlipL[0] -= FRAMETIME;
    }
    if (HubBlipL[2] > 0.0f) {
        HubBlipL[2] -= FRAMETIME;
    }
    if (HubBlipL[4] > 0.0f) {
        HubBlipL[4] -= FRAMETIME;
    }
    if (HubBlipL[6] > 0.0f) {
        HubBlipL[6] -= FRAMETIME;
    }
    player_up[0] = 0;
    player_down[0] = 0;
    player_left[0] = 0;
    player_right[0] = 0;
    if (HubBlipL[1] > 0.0f) {
        HubBlipL[1] -= FRAMETIME;
    }
    if (HubBlipL[3] > 0.0f) {
        HubBlipL[3] -= FRAMETIME;
    }
    if (HubBlipL[5] > 0.0f) {
        HubBlipL[5] -= FRAMETIME;
    }
    if (HubBlipL[7] > 0.0f) {
        HubBlipL[7] -= FRAMETIME;
    }
    player_up[1] = 0;
    player_down[1] = 0;
    player_left[1] = 0;
    player_right[1] = 0;
    switch (g_unk009c26c4) {
        case 0: {
            i32 confirm;
            i32 cancel;
            i32 up;
            i32 down;
            i32 left;
            i32 right;
            confirm = cancel = up = down = left = right = 0;
            for (i32 player = 0; player < 2 && !confirm && !cancel; ++player) {
                if (MissionPacket[player] != 0) {
                    if ((GamePad[player].buttons_pressed & g_unk00933178) != 0) {
                        confirm = 1;
                    } else if ((GamePad[player].buttons_pressed & g_unk0093317c) != 0) {
                        cancel = 1;
                    } else if ((GamePad[player].left_pressed & GAMEPAD_DUP) != 0 || (GamePad[player].buttons_pressed & GAMEPAD_DUP) != 0) {
                        player_up[player] = up = 1;
                    } else if ((GamePad[player].left_pressed & GAMEPAD_DDOWN) != 0 ||
                               (GamePad[player].buttons_pressed & GAMEPAD_DDOWN) != 0) {
                        player_down[player] = down = 1;
                    } else if ((GamePad[player].left_pressed & GAMEPAD_DLEFT) != 0 ||
                               (GamePad[player].buttons_pressed & GAMEPAD_DLEFT) != 0) {
                        player_left[player] = left = 1;
                    } else if ((GamePad[player].left_pressed & GAMEPAD_DRIGHT) != 0 ||
                               (GamePad[player].buttons_pressed & GAMEPAD_DRIGHT) != 0) {
                        player_right[player] = right = 1;
                    }
                }
            }
            if (bonusmodearcade != 0) {
                if (g_unk009c2144 == 0) {
                    player_up[0] = player_up[1] = 0;
                } else if (g_unk009c2144 >= 4) {
                    player_down[0] = player_down[1] = 0;
                }
                if (player_up[0]) {
                    HubBlipL[4] = 0.1f;
                }
                if (player_down[0]) {
                    HubBlipL[6] = 0.1f;
                }
                if (player_left[0]) {
                    HubBlipL[0] = 0.1f;
                }
                if (player_right[0]) {
                    HubBlipL[2] = 0.1f;
                }
                if (player_up[1]) {
                    HubBlipL[5] = 0.1f;
                }
                if (player_down[1]) {
                    HubBlipL[7] = 0.1f;
                }
                if (player_left[1]) {
                    HubBlipL[1] = 0.1f;
                }
                if (player_right[1]) {
                    HubBlipL[3] = 0.1f;
                }
                if (confirm) {
                    if (g_unk009c2144 == 3) {
                        if (HubArcadeEntries[3].index != 1) {
                            return;
                        }
                        if (HubArcadeScore[0] != 0 || HubArcadeScore[1] != 0) {
                            Arcade_AwardPoint(0, 1, 0);
                            Arcade_AwardPoint(1, 1, 0);
                            HubArcadeScore[1] = HubArcadeScore[0] = 0;
                            HubArcadeEntries[g_unk009c2144].index = 0;
                        } else {
                            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                        }
                    } else if (g_unk009c2144 == 4) {
                        AREADATA_s *area = (AREADATA_s *)FUN_0061f110(NULL, (ArcLevel ***)HubArcadeLevels);
                        if (area != NULL) {
                            GameAudio_PlaySfx(0x39, NULL, 0, 0);
                            hub_new_level = area->levels_60[0];
                            g_unk009c215c = 1;
                            FUN_00498b90(area->index, -1, -1);
                            NewMenuBatte(0x13, -1, -1);
                        } else {
                            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                        }
                    }
                } else if (cancel) {
                    GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                    g_unk009c20b0 = 0.0f;
                    g_unk009c26d0 = 0.6f;
                    g_unk009c26c4 = 4;
                } else if (up) {
                    if (g_unk009c2144 > 0) {
                        GameAudio_PlaySfx(0x38, NULL, 0, 0);
                        --g_unk009c2144;
                    }
                } else if (down) {
                    if (g_unk009c2144 < 4) {
                        GameAudio_PlaySfx(0x38, NULL, 0, 0);
                        ++g_unk009c2144;
                    }
                } else {
                    const i32 count = HubArcadeEntries[g_unk009c2144].count;
                    if (count > 1) {
                        if (g_unk009c2144 == 3 && HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
                            return;
                        }
                        if (left) {
                            GameAudio_PlaySfx(0x38, NULL, 0, 0);
                            if (--HubArcadeEntries[g_unk009c2144].index < 0) {
                                HubArcadeEntries[g_unk009c2144].index = (i8)(count - 1);
                            }
                        } else if (right) {
                            GameAudio_PlaySfx(0x38, NULL, 0, 0);
                            if (++HubArcadeEntries[g_unk009c2144].index >= count) {
                                HubArcadeEntries[g_unk009c2144].index = 0;
                            }
                        }
                    }
                }
                if (g_unk009c2144 != 3) {
                    HubArcadeEntries[3].index = 0;
                }
                return;
            }
            if (confirm) {
                GameAudio_PlaySfx(0x39, NULL, 0, 0);
                SuperStoryEpisode = g_unk009c2090;
                switch (g_unk009c2144) {
                    case 0:
                        if (g_unk009c2090 != -1) {
                            hub_new_level = ((AREADATA_s *)ADataList)[((EDATA_s *)EDataList)[g_unk009c2090].area_ids[0]].levels_60[0];
                            g_unk009c26c4 = 1;
                            g_unk009c20b0 = 0.0f;
                            g_unk009c26d0 = 0.6f;
                        } else {
                            g_unk009c215c = 1;
                            FUN_00498b90(((LEVELDATA_s *)LDataList)[hub_new_level].area_index, -1, -1);
                            NewMenuBatte(0x13, -1, -1);
                        }
                        return;
                    case 1:
                        if (g_unk009c2090 != -1) {
                            const i32 area = FUN_00648d80((Unk00648d80Obj *)&((EDATA_s *)EDataList)[g_unk009c2090], 5, 4);
                            if (area != -1) {
                                hub_new_level = ((AREADATA_s *)ADataList)[area].levels_60[0];
                                g_unk009c215c = 1;
                                FUN_00498b90(((LEVELDATA_s *)LDataList)[hub_new_level].area_index, -1, -1);
                                NewMenuBatte(0x13, -1, -1);
                            }
                        }
                        return;
                    case 2: {
                        i32 count;
                        if (g_unk009c2090 == -1 || (count = FUN_006157a0((COLLECTION_s *)&MiniKitCollection, 0x4000000, 0x4000000, NULL,
                                                                         &first, &second, 0)) < 1) {
                            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                            return;
                        }
                        const i32 area = FUN_00648d80((Unk00648d80Obj *)&((EDATA_s *)EDataList)[SuperStoryEpisode], 5, 5);
                        if (area == -1) {
                            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                            return;
                        }
                        if (count > 1) {
                            hub_new_level = ((AREADATA_s *)ADataList)[area].levels_60[0];
                            g_unk009c215c = 1;
                            FUN_00498b90(((LEVELDATA_s *)LDataList)[hub_new_level].area_index, first, second);
                            NewMenuBatte(0x13, -1, -1);
                        } else if (first != -1) {
                            hub_new_level = ((AREADATA_s *)ADataList)[area].levels_60[0];
                            g_unk009c26c4 = 2;
                            HubFreePlayModel[1] = (i16)first;
                            HubFreePlayModel[0] = (i16)first;
                            g_unk009c20b0 = 0.0f;
                            g_unk009c26d0 = 0.6f;
                        } else {
                            GameAudio_PlaySfx(0x3b, NULL, 0, 0);
                        }
                        return;
                    }
                    default:
                        return;
                }
            }
            if (cancel) {
                GameAudio_PlaySfx(0x3a, NULL, 0, 0);
                g_unk009c26c4 = 4;
                g_unk009c20b0 = 0.0f;
                g_unk009c26d0 = 0.6f;
                return;
            }
            if (g_unk009c2090 == -1) {
                return;
            }
            if (up) {
                if (g_unk009c2144 <= 0) {
                    return;
                }
                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                --g_unk009c2144;
            } else if (down) {
                if (g_unk009c2144 >= 1) {
                    if (g_unk009c2144 != 1) {
                        return;
                    }
                    if (FUN_006157a0((COLLECTION_s *)&MiniKitCollection, 0x4000000, 0x4000000, NULL, NULL, NULL, 0) == 0) {
                        return;
                    }
                }
                GameAudio_PlaySfx(0x38, NULL, 0, 0);
                ++g_unk009c2144;
            }
            return;
        }
        case 1:
            g_unk009c20b0 += FRAMETIME;
            if (!(g_unk009c20b0 >= g_unk009c26d0)) {
                return;
            }
            InitSuperStory(SuperStoryEpisode);
            FadeSys.fade = 1.0f;
            NewLData = (char *)&((LEVELDATA_s *)LDataList)[hub_new_level];
            g_unk009c3d1c = 1;
            g_unk00934154 = 0;
            return;
        case 2:
        case 3:
            g_unk009c20b0 += FRAMETIME;
            if (!(g_unk009c20b0 >= g_unk009c26d0)) {
                return;
            }
            MakeFreePlayModelList(HubFreePlayModel[0], HubFreePlayModel[1], ((LEVELDATA_s *)LDataList)[hub_new_level].area_index, -1, 1);
            FadeSys.fade = 1.0f;
            NextArea_FreePlay = 1;
            FreePlay = 1;
            g_unk009c3d1c = 1;
            g_unk00934154 = 0;
            g_unk00995718 = 2;
            NewLData = (char *)&((LEVELDATA_s *)LDataList)[hub_new_level];
            return;
        case 4:
            g_unk009c20b0 += FRAMETIME;
            if (g_unk009c20b0 >= g_unk009c26d0) {
                WipeBackToHub();
            }
            return;
        default:
            return;
    }
}

struct AIPATHCNX_s {
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    f32 extra_cost;                  // 0x24
};

struct AIPATHNODE_s {
    char *name;                 // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    f32 radius_squared;         // 0x14
    f32 min_height;             // 0x18
    f32 min_height_offset;      // 0x1c
    f32 max_height;             // 0x20
    f32 max_height_offset;      // 0x24
    u8 connection_count;        // 0x28
    u8 flags;                   // 0x29
    u8 has_special;             // 0x2a
    u8 runtime_flags;           // 0x2b
    i16 path_flags;             // 0x2c
    u8 distance_cache_nodes[2]; // 0x2e
    u8 special_route_index;     // 0x30
    u8 pad31[0x34 - 0x31];
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};
struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct AIPATH_s {
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};
struct AIPATHCNXHELPER_s;
struct Ai445Obj;
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Ai445Obj;
struct Ai445Entry;
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
struct AIPATHCNXHELPERSYS_s;

struct AIPATHCNXHELPERSYS_s {
    i16 max;                    // 0x00
    i16 count;                  // 0x02
    AIPATHCNXHELPER_s *helpers; // 0x04
};

struct AIPATHCNXHELPER_s {
    i32 id;          // 0x00
    i32 targets[2];  // 0x04
    u8 bc;           // 0x0c
    u8 type;         // 0x0d
    u8 mode;         // 0x0e
    u8 padf;         // 0x0f
    f32 jump_off_dy; // 0x10
};

extern i32 g_unk00933c0c;
void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);
struct AIPATHSYS_s;
struct AICREATURE_s;

struct AIROW_s {
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[0x34 - 0x32];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    }; // 0x34
};

struct AIGROUP_s {
    APIOBJECT_s *leader; // 0x00
    i16 rotation_speed;  // 0x04
    u8 row_count;        // 0x06
    u8 member_count;     // 0x07
    u8 count_across;     // 0x08
    u8 pad9[0xc - 0x9];
    APIOBJECT_s *members[16]; // 0x0c
    i32 member_is_alive;      // 0x4c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    }; // 0x50

    AIROW_s rows[4]; // 0x54
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct AISYS_s {
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    VARIPTR script_buffer;        // 0x10
    VARIPTR script_buffer_end;    // 0x14
    VARIPTR script_buffer_start;  // 0x18
    char *script_names[0x80];     // 0x1c
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1692 - 0x1690];
    u8 flags1692; // 0x1692
    u8 pad1693[0x1698 - 0x1693];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};
struct TERRAIN_SET;
extern struct TERRAIN_SET *CurTerr;
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern i32 g_unk00933c18;

struct Flags004a0b20 {
    u32 low : 14;
    u32 jump_pending : 1;
    u32 high : 17;
};

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a0b20(void *system, void *arg, GameObject_s *object) {
    AIPACKET_s *packet = (AIPACKET_s *)arg;
    GameObject_s *go = object->objptr;
    u32 capabilities = packet->path_info.connection->traversal_flags[packet->path_info.direction] & packet->cnx_capabilities;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    AIPATHNODE_s *source = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]];
    nuvec_s *look = &go->v153c;
    NuVecSub(look, &destination->position, &source->position);
    NuVecNorm(look, look);
    NuVecAdd(look, look, &destination->position);
    packet->look_target = look;
    if (capabilities & 0x800) {
        if (((AIPATHCNXHELPER_s *)go->u15d0) != 0) {
            if (FUN_005c5990((Ai445Obj *)go, 2) == 0) {
                go->u15d0 = 0;
            }
        }
        if (((AIPATHCNXHELPER_s *)go->u15d0) == 0) {
            go->u15d0 = (u32)(AIPATHCNXHELPER_s *)FUN_005c58f0((Unk5e2220Table *)WORLD->ai_path_cnx_helper_sys, (Ai445Obj *)go,
                                                               UAT(go, 0x3ec, i32), go->path_direction, 2, 0);
        }
        if (((AIPATHCNXHELPER_s *)go->u15d0) != 0) {
            GameObjectSetCanUse(go, (void *)((AIPATHCNXHELPER_s *)go->u15d0)->targets[packet->path_info.direction == 0], 6, 0, 1.0f);
        } else {
            GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
        }
        if (go->b9db == g_unk00933c0c) {
            ClearSpecialMove((UnkAIResetView *)go);
            return 0;
        }
    } else if (capabilities & 0x1000) {
        if (go->b9db == g_unk00933c18) {
            ClearSpecialMove((UnkAIResetView *)go);
            return 0;
        }
    } else {
        i8 context = go->b9db;
        if (context != 0x5b && context != 0x55) {
            GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
        } else {
            ((GAMEPAD_s *)go->p112c)->buttons_pressed |= g_unk00933128;
        }
    }
    AIPATHNODE_s *node = ((AIPATHNODE_s *)go->u418);
    i32 skip_inside;
    if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
        AIPATH_s *path = go->path;
        skip_inside = 1;
        if (path != 0) {
            i32 index = node - path->nodes;
            if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0) {
                AIPathNodeUpdatePos((AISYS_s *)system, path, node);
            }
        }
        if (go->b24d != 0 && go->supporting_platform_id != -1 && CurTerr != 0 &&
            NuSpecialGetInstanceix(&((AIPATHNODE_s *)go->u418)->special_handle) ==
                UAT(UAT(CurTerr, 0x68, char *), go->supporting_platform_id * 0x6c + 0x4a, i16)) {
            skip_inside = 0;
        }
    } else {
        skip_inside = 0;
    }
    if (object->respawn_timer > 2.0f ||
        (skip_inside == 0 && go->s3b4 == ((AIPATHNODE_s *)go->u418) - go->path->nodes && (capabilities & 0x800) == 0)) {
        ClearSpecialMove((UnkAIResetView *)go);
    } else if (go->b9db != 0 && go->b9db != 0x5b && go->b9db != 0x55 && go->b9db != 0x4e &&
               (go->position.y < ((AIPATHNODE_s *)go->u418)->min_height ||
                (packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80000000) != 0 || go->f15d4 < -5.0f)) {
        ClearSpecialMove((UnkAIResetView *)go);
    }
    if (((AIPATHNODE_s *)go->u418) == 0) {
        return 0;
    }
    if (((Flags004a0b20 *)&go->flags140c)->jump_pending && go->velocity.y < 0.0f) {
        ((GAMEPAD_s *)go->p112c)->buttons_pressed |= g_unk00933128;
        ((Flags004a0b20 *)&go->flags140c)->jump_pending = 0;
    }
    go->movement_destination = ((AIPATHNODE_s *)go->u418)->position;
    go->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x4000;
    return 1;
}

char *FindClimbObject(void *sys, void *connection);

i32 FUN_004a0f90(Packet00411d90 *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    if (UAT(owner, 0x1558, char *) == 0 || UAT(UAT(owner, 0x1558, char *), 0x14, Connection00411d90 *) != packet->connection) {
        UAT(owner, 0x1558, char *) = FindClimbObject(UAT(WORLD, 0x4758, void *), packet->connection);
    }
    if (UAT(owner, 0x1558, char *) != 0) {
        PathNode00411d90 *destination = &packet->path->nodes[packet->connection->node_indices[packet->direction == 0]];
        PathNode00411d90 *source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) == 0) {
            if (destination->position.y > source->position.y) {
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 3);
                return 1;
            }
            if (UAT(owner, 0x24d, u8) != 0 && UAT(owner, 0x60, f32) < UAT(source, 0x18, f32)) {
                return 0;
            }
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)source, 4);
        }
    }
    return 1;
}

i32 FUN_004a10c0(void *system, Packet00411d90 *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    f32 *climb = UAT(owner, 0x1558, f32 *);
    if (climb != 0 && UAT(climb, 0x14, Connection00411d90 *) == packet->connection) {
        PathNode00411d90 *destination = UAT(owner, 0x418, PathNode00411d90 *);
        if (UAT(owner, 0x194, f32) > UAT(destination, 0x20, f32)) {
            if (packet->connection->traversal_flags[packet->direction] & packet->capabilities & 4) {
                StartBigJump((GameObject_s *)owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, 0, 2);
                return 1;
            }
            UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
            SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
            return 1;
        }
        if (UAT(owner, 0x9c5, i8) == 0x43) {
            packet->movement_destination.x = climb[3] - climb[0];
            packet->movement_destination.y = UAT(owner, 0x60, f32);
            packet->movement_destination.z = UAT(owner, 0x1558, f32 *)[4] - UAT(owner, 0x1558, f32 *)[2];
            UAT(owner, 0x3a0, f32) = 0.0f;
            return 1;
        }
        UAT(owner, 0x394, f32) = climb[3];
        UAT(owner, 0x398, f32) = destination->position.y;
        UAT(owner, 0x39c, f32) = climb[4];
        UAT(owner, 0x3a0, f32) = 0.0f;
        return 1;
    }
    ClearSpecialMove((UnkAIResetView *)owner);
    return 0;
}

#include "legoapi/actions/movement/climbing.h"
struct climb_slot_s;
struct AIPATHCNX_s;

void ClearSpecialMove(GameObject_s *o);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1240(void *system, AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    climb_slot_s *zip = (climb_slot_s *)(*(char **)&owner->u1558);
    if (zip != 0 && (AIPATHCNX_s *)zip->connection == packet->path_info.connection) {
        if ((u8)owner->b9db == 0x43) {
            packet->movement_destination.x = zip->impact_x + zip->normal.x;
            packet->movement_destination.y = owner->position.y;
            climb_slot_s *zip2 = (climb_slot_s *)(*(char **)&owner->u1558);
            packet->movement_destination.z = zip2->impact_z + zip2->normal.z;
            packet->movement_stopping_distance = 0.0f;
            return 1;
        }
        u8 b = (u8)owner->b24d;
        if (b != 0 && owner->position.y < owner->previous_path_target->min_height) {
            goto reset;
        }
        if (owner->b24d != 0) {
            owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
            owner->movement_stopping_distance = 0.0f;
            return 1;
        }
        AIPATHNODE_s *node = (struct AIPATHNODE_s *)owner->u418;
        owner->movement_destination.x = zip->impact_x;
        owner->movement_destination.y = node->position.y;
        owner->movement_destination.z = zip->impact_z;
        owner->movement_stopping_distance = 0.0f;
        return 1;
    }
reset:
    ClearSpecialMove(owner);
    return 0;
}

char *FindGameObjectByOwner(i32 a, char *skip, i32 c);

i32 FUN_004a1380(AIPACKET_s *packet, GameObject_s *object) {
    i32 sys = *(i32 *)((char *)packet + 4);
    return FindGameObjectByOwner(sys, (char *)object, *(i32 *)((char *)object + 0x3ec)) != 0;
}

extern i32 g_unk00933c5c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;

i32 FUN_004a1790(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    char *target = UAT(UAT(owner, 0x1530, char *), 4, char *);
    GameObjectSetCanUse((GameObject_s *)owner, target, 1, 0x32, 0.0f);
    if (g_unk00933c5c != -1 &&
        (UAT(owner, 0x9c5, i8) == g_unk00933c5c || UAT(owner, 0x9c5, i8) == g_unk00933c60 || UAT(owner, 0x9c5, i8) == g_unk00933c64) &&
        UAT(owner, 0x9a8, char *) == target) {
        UAT(owner, 0x394, nuvec_s) = UAT(owner, 0x5c, nuvec_s);
        UAT(owner, 0x3a0, f32) = 0.0f;
        SetSpecialMove((UnkAIResetView *)owner, UAT(owner, 0x418, u32), UAT(owner, 0x1538, u32), 6);
        return 1;
    }
    if (UAT(owner, 0x1534, f32) < -1.0f && UAT(owner, 0x9c5, i8) != 0) {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    if (UAT(owner, 0x1534, f32) < g_unk009142ac && UAT(owner, 0x9c5, i8) != g_unk00933c5c && UAT(owner, 0x9c5, i8) != g_unk00933c60 &&
        UAT(owner, 0x9c5, i8) != g_unk00933c64) {
        ClearSpecialMove((UnkAIResetView *)owner);
        return 0;
    }
    UAT(owner, 0x394, nuvec_s) = UAT(target, 0x24, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
    if (UAT(owner, 0x9c5, i8) != 0) {
        UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
        UAT(owner, 0x1370, u32) |= 0x4000;
    }
    return 1;
}

struct UnkAIResetView;
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1d30(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0) {
        SetSpecialMove((struct UnkAIResetView *)owner, (u32)(struct AIPATHNODE_s *)owner->u418, (u32)0, 0);
        owner->movement_destination = ((struct AIPATHNODE_s *)owner->u418)->position;
        owner->movement_stopping_distance = 0.0f;
    } else {
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= g_unk00933128;
        object->collision_priority |= 0x4000;
    }
    return 1;
}

enum { AIJUMP_NONE, AIJUMP_APPROACH, AIJUMP_BACK_UP, AIJUMP_RUN_UP, AIJUMP_TAKE_OFF, AIJUMP_JUMP };

extern f32 g_unk0090d50c;
extern "C" f32 ai_moveradius;
extern i32 g_unk00933c0c;
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern GameObject_s *player;
extern "C" i32 HIGHGAMEOBJECT;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a1dd0(void *self, void *p2, void *p3) {
    Packet00411d90 *packet = (Packet00411d90 *)self;
    i32 index;
    char *owner;
    u32 flags;
    i32 destination_index = 0;
    PathNode00411d90 *source = 0;
    PathNode00411d90 *destination = 0;
    nuvec_s offset;
    Connection00411d90 *connection;
    f32 distance;
    f32 radius;
    i32 ready = 0;
    f32 jump_distance;
    char *other;

    owner = UAT(p2, 0, char *);
    flags = packet->connection->traversal_flags[packet->direction] & packet->capabilities;
    if (packet->path_flags & 1) {
        source = &packet->path->nodes[packet->connection->node_indices[packet->direction]];
        destination_index = packet->connection->node_indices[packet->direction == 0];
        destination = &packet->path->nodes[destination_index];
        if ((flags & 0x800) == 0 && UAT(owner, 0x9c5, i8) != g_unk00933c0c) {
            distance = NuVecXZDistSqr(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
            if (!(distance < destination->radius_squared)) {
                if ((packet->connection->traversal_flags[packet->direction] & 0x20) == 0 && packet->inside_path_node != destination_index &&
                    (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                    if (UAT(owner, 0x9c5, u8) != 0x67 && FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                        return 1;
                    }
                    packet->path_connection_state = AIJUMP_APPROACH;
                } else if (packet->path_connection_state == AIJUMP_NONE) {
                    distance = packet->path_distance * packet->connection->horizontal_distance;
                    packet->path_connection_state = AIJUMP_APPROACH;
                    if (packet->direction != 0) {
                        if (distance < source->radius) {
                            packet->path_connection_state = AIJUMP_NONE;
                        }
                    } else if (distance > packet->connection->horizontal_distance - destination->radius) {
                        packet->path_connection_state = AIJUMP_NONE;
                    }
                }
            } else {
                packet->path_connection_state = AIJUMP_NONE;
            }
        } else {
            if (UAT(owner, 0x9c5, i8) == g_unk00933c0c) {
                nuvec_s pos;
                pos.x = UAT(owner, 0x5c, f32);
                pos.y = UAT(owner, 0x950, f32);
                pos.z = UAT(owner, 0x64, f32);
                if (BugPitPosInCylinder(&pos, (struct BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            if (packet->path_connection_state == AIJUMP_NONE) {
                packet->path_connection_state = AIJUMP_APPROACH;
            }
        }
    } else {
        packet->path_connection_state = AIJUMP_NONE;
    }
    if (packet->path_connection_state != AIJUMP_NONE) {
        offset.x = destination->position.x - source->position.x;
        offset.y = 0.0f;
        offset.z = destination->position.z - source->position.z;
        radius = source->radius;
        if (radius < 0.0f) {
            radius = 0.0f;
        }
        NuVecScale(&offset, &offset, radius / packet->connection->horizontal_distance);
        NuVecAdd(&packet->movement_destination, &source->position, &offset);
        distance = NuVecXZDistSqr(&UAT(p2, 0x5c, nuvec_s), &packet->movement_destination, &offset);
        if (UAT(owner, 0x9c5, i8) == 0x67) {
            packet->movement_destination = UAT(p2, 0x5c, nuvec_s);
            packet->movement_look_target = &destination->position;
        } else if (p3 != 0 && (distance < ai_moveradius * ai_moveradius || UAT(owner, 0x1d8, f32) > g_unk0090d50c || (flags & 0x800) != 0 ||
                               UAT(owner, 0x9c5, i8) == g_unk00933c0c || UAT(owner, 0x9c5, i8) == 0x44)) {
            ready = 1;
            packet->movement_destination = UAT(p2, 0x5c, nuvec_s);
        }
        packet->movement_stopping_distance = 0.0f;
        if (flags & 2) {
            jump_distance = g_unk009142b4;
        } else {
            jump_distance = g_unk009142b0;
        }
        if (packet->connection->traversal_flags[packet->direction] & 0x80) {
            packet->flags |= 0x800000;
            packet->path_connection_state = AIJUMP_APPROACH;
        }
        switch (packet->path_connection_state) {
            case AIJUMP_APPROACH:
                if (ready != 0) {
                    u32 traversal = packet->connection->traversal_flags[packet->direction];
                    if ((traversal & 0x20) == 0 && packet->inside_path_node != destination_index &&
                        (packet->path->inside_node_bits[destination_index / 8] & (1 << (destination_index % 8))) != 0) {
                        if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                            return 1;
                        }
                    } else if ((traversal & 0x80) == 0) {
                        if ((traversal & 0x40) != 0 || ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
                            NuSpecialCompare((nuhspecial_s *)source->special_handle, (nuhspecial_s *)destination->special_handle) != 0) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                        } else {
                            packet->path_connection_state = AIJUMP_BACK_UP;
                        }
                    }
                }
                break;
            case AIJUMP_BACK_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x40) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius > jump_distance) {
                        packet->path_connection_state = AIJUMP_RUN_UP;
                        if ((destination->runtime_flags & 2) == 0) {
                            UAT(owner, 0x1350, f32) = distance;
                        } else {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                    }
                }
                break;
            case AIJUMP_RUN_UP:
                if (packet->connection->traversal_flags[packet->direction] & 0x40) {
                    packet->path_connection_state = AIJUMP_TAKE_OFF;
                } else {
                    distance = NuVecDist(&UAT(p2, 0x5c, nuvec_s), &destination->position, &offset);
                    if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 || distance - destination->radius < jump_distance) {
                        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0) {
                            UAT(owner, 0x1350, f32) = 0.0f;
                        }
                        if (distance > UAT(owner, 0x1350, f32)) {
                            packet->path_connection_state = AIJUMP_TAKE_OFF;
                            UAT(owner, 0x1350, f32) = 0.0f;
                        } else {
                            UAT(owner, 0x1350, f32) = distance;
                        }
                    }
                }
                break;
            case AIJUMP_TAKE_OFF:
                if (packet->connection->traversal_flags[packet->direction] & 0x2) {
                    if (UAT(owner, 0x1190, f32) <= 0.0f) {
                        packet->path_connection_state = AIJUMP_JUMP;
                        UAT(owner, 0x1370, u32) |= 0x4000;
                    }
                    break;
                }
                packet->path_connection_state = AIJUMP_JUMP;
                UAT(owner, 0x1370, u32) &= ~0x4000u;
            case AIJUMP_JUMP:
                if (FUN_00447e80((GameObject_s *)owner, (TeleportNodeView *)destination, 0, 0) != 0) {
                    return 1;
                }
                connection = packet->connection;
                if ((connection->traversal_flags[packet->direction] & 0x20) == 0) {
                    other = (char *)Obj;
                    for (index = 0; index < HIGHGAMEOBJECT; ++index, other += 0x15b0) {
                        if ((UAT(other, 0x1fc, u32) & 1) == 0 || other == owner || (UAT(other, 0x1fc, u32) & 0x1000) == 0 ||
                            UAT(other, 0x257, u8) != 0) {
                            continue;
                        }
                        if (other != (char *)player && UAT(other, 0x3ec, Connection00411d90 *) == connection &&
                            UAT(other, 0x418, void *) == 0 && UAT(other, 0x3c9, u8) < packet->path_connection_state) {
                            continue;
                        }
                        if (UAT(owner, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                            if (UAT(other, 0x17c, f32) > destination->position.y + 0.5 * ai_moveradius) {
                                continue;
                            }
                        } else if (destination->position.y - 0.5 * ai_moveradius > UAT(owner, 0x17c, f32) &&
                                   destination->position.y - 0.5 * ai_moveradius > UAT(other, 0x17c, f32)) {
                            continue;
                        }
                        radius = UAT(other, 0x3b0, f32) + UAT(other, 0x3b0, f32) + packet->mover_height;
                        offset.x = UAT(other, 0x5c, f32) - destination->position.x;
                        if (!(offset.x < radius && offset.x > -radius)) {
                            continue;
                        }
                        offset.z = UAT(other, 0x64, f32) - destination->position.z;
                        if (!(offset.z < radius && offset.x > -radius) || !(UAT(other, 0x188, f32) >= destination->position.y) ||
                            !(UAT(other, 0x17c, f32) <= destination->position.y + UAT(owner, 0xb4, f32))) {
                            continue;
                        }
                        distance = offset.x * offset.x + offset.z * offset.z;
                        if (!(distance < radius * radius)) {
                            continue;
                        }
                        packet->path_connection_state = AIJUMP_APPROACH;
                        UAT(p2, 0x25e, u16) |= 0x2000;
                        return 1;
                    }
                }
                SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)0, 1);
                UAT(UAT(owner, 0x1114, char *), 8, u32) |= g_unk00933128;
                break;
        }
        UAT(p2, 0x25e, u16) |= 0x2000;
        return 1;
    }
    return 0;
}

extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk0095f748;
extern u32 g_unk0095f74c;
void Arcade_AwardPoint(i32 player_index, i32 reset_streak, i32 amount);
extern i32 g_unk009c96ac;
void FUN_0049b2e0(i32 area, i32 a, i32 b);
extern i32 SuperStoryEpisode;
struct Unk640aa0List;
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, int *a, int *b, i32 c);
void InitSuperStory(i32 episode);
extern i32 g_unk009ca990;
extern i32 g_unk0095f834;
extern i32 g_unk009c5974;
void FUN_004935c0();

void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, i32 checks, i32 ground);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a27b0(AISYS_s *system, Packet00411d90 *packet, Object00412f80 *object) {
    char *owner = (char *)object->owner;
    if (UAT(owner, 0x9c5, u8) == 0xf) {
        char *node = UAT(owner, 0x418, char *);
        UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(node + 4);
        UAT(owner, 0x3a0, f32) = 0.0f;
        object->flags |= 0x4000;
        return 1;
    }
    UAT(owner, 0x1534, f32) = 1.0f;
    u32 flags = UAT(owner, 0x48c, u32);
    UAT(owner, 0x152b, u8) = 1;
    UAT(owner, 0x48c, u32) = flags & ~0x4000;
    AISysGetCharacterPathPos(system, (GameObject_s *)owner, (AIPACKET_s *)(owner + 0x290), 0xff, 1);
    UAT(owner, 0x48c, u32) = flags;
    ((void (*)(UnkAIResetView *o))ClearSpecialMove)((UnkAIResetView *)owner);
    return 0;
}

struct AIPATHROUTE_s;
struct AIPATHNODELINK_s;

struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2880(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
    if ((packet->path_info.connection->traversal_flags[packet->path_info.direction] & 0x80) != 0) {
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_event_flags |= 0x800000;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
    if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
        return 1;
    }
    StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
    SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 2);
    return 0;
}

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2990(void *system, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->b9db == 0x1f) {
        owner->v958 = ((struct AIPATHNODE_s *)owner->u418)->position;
        object->collision_priority |= 0x4000;
        return 1;
    }
    ClearSpecialMove(owner);
    return 0;
}

extern "C" f32 ai_moveradius;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a29f0(AIPACKET_s *packet, GameObject_s *object) {
    i32 far_index;
    if (packet->path_info.dist > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    AIPATHNODE_s *near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    AIPATHNODE_s *far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];
    nuvec_s offset;
    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    f32 radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    f32 distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        AIPATHCNX_s *current = packet->path_info.connection;
        i32 reset = 0;
        if (packet->fallback_path_info.connection == current) {
            f32 edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.dist < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.dist > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_update_flag = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_update_flag) {
                case 0:
                    if (current->open == 0) {
                        packet->path_update_flag = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove((struct UnkAIResetView *)object->objptr, (u32)far_node, (u32)0, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_update_flag = 0;
    }
    object->collision_priority |= 0x2000;
    return 1;
}

extern "C" u32 GAMEPAD_SPECIAL;
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a2c50(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if (((u8)owner->b9db) == 0x47) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((struct UnkAIResetView *)owner, (u32)destination, (u32)0, 8);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (struct TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((struct GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 4, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

i32 FUN_004a2e10(void *system, void *packet, GameObject_s *object) {
    char *owner = UAT(object, 0, char *);
    switch (UAT(owner, 0x152b, i8)) {
        case 0:
            if (UAT(owner, 0x9c5, u8) == 0x47) {
                UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
                UAT(owner, 0x3a0, f32) = 0.0f;
                UAT(object, 0x25e, u16) |= 0x4000;
                return 1;
            }
            UAT(owner, 0x152b, i8) = 1;
            UAT(owner, 0x1534, f32) = 1.0f;
        case 1:
            UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
            UAT(owner, 0x3a0, f32) = 0.0f;
            if (UAT(owner, 0x3b4, i16) == (UAT(owner, 0x418, char *) - UAT(UAT(owner, 0x3e8, char *), 0x7c, char *)) / 0x5c ||
                UAT(owner, 0x1534, f32) <= 0.0f) {
                ClearSpecialMove((UnkAIResetView *)owner);
                return 0;
            }
            UAT(object, 0x25e, u16) |= 0x4000;
            return 1;
    }
    return 0;
}

void HubDrawSelectMode(void);

void HubDrawSelectMode(void);

void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b, f32 time);
struct UnkAIResetView;
extern "C" void ClearSpecialMove(UnkAIResetView *o);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a2f40(void *system, Packet00411d90 *packet, Object00412f80 *object) {
    Owner00412f80 *owner = object->owner;
    if (owner->context == 0x1f && UAT(owner, 0x9c3, u8) == 1) {
        owner->launch_origin = *(nuvec_s *)(owner->node + 4);
        owner->launch_origin.y = owner->launch_origin.y - (UAT(owner, 0x194, f32) - UAT(owner, 0x60, f32));
        object->flags |= 0x4000;
        return 1;
    }
    GameObjectSetCanUse((GameObject_s *)owner, UAT(UAT(owner, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *), 6, 0, 1.0f);
    ClearSpecialMove((UnkAIResetView *)owner);
    nuvec_s pos = UAT(owner, 0x80, nuvec_s);
    i32 angle;
    i32 hit = Ledge_AttachPoint(owner, WORLD, &pos.x, 0, 0, &angle, 0, 0, 0);
    if (hit != 0) {
        Ledge_AttachTo((struct Unk5e1230Obj *)owner, hit, (nuvec_s *)&pos.x, angle);
    }
    return 0;
}

#define STOP004a3080(packet, p2)                                                                                                           \
    {                                                                                                                                      \
        (packet)->movement_stopping_distance = 0.0f;                                                                                       \
        UAT(p2, 0x25e, u16) |= 0x2000;                                                                                                     \
        return 1;                                                                                                                          \
    }
struct TeleportNodeView;
i32 FUN_00447e80(GameObject_s *object, TeleportNodeView *node, i32 tightrope, i32 (*callback)(GameObject_s *));
i32 FUN_004a08e0(GameObject_s *o);
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v);
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
struct Ai445Entry *FUN_005c58f0(Unk5e2220Table *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
                                i32 (*)(struct Unk5e2220Entry *, struct Unk5e22c0 *, i32, u8, u8));
extern i32 g_unk00933c0c;
struct BugPitCyl;
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
extern "C" void SetSpecialMove(UnkAIResetView *o, u32 a, u32 b, u8 c);
i32 FUN_004a1dd0(void *self, void *p2, void *p3);

// from lb1 legogame/unk_004117f0.cpp
i32 FUN_004a3080(Packet00411d90 *packet, void *p2, void *p3) {
    char *go = UAT(p2, 0, char *);
    nuvec_s pos;
    if (UAT(go, 0x1534, f32) <= g_unk009142c8) {
        Connection00411d90 *connection = packet->connection;
        u8 dir = packet->direction;
        PathNode00411d90 *source = &packet->path->nodes[connection->node_indices[dir]];
        PathNode00411d90 *destination = &packet->path->nodes[connection->node_indices[dir == 0]];
        if (connection->traversal_flags[dir] & 0x80) {
            packet->movement_destination = source->position;
            packet->flags |= 0x800000;
            STOP004a3080(packet, p2);
        }
        if (FUN_00447e80((GameObject_s *)go, (TeleportNodeView *)destination, 0, FUN_004a08e0)) {
            return 1;
        }
        if (UAT(go, 0x1530, i32) != 0) {
            if (FUN_005c5990((struct Ai445Obj *)go, 2) == 0) {
                UAT(go, 0x1530, i32) = 0;
            }
        }
        if (UAT(go, 0x1530, i32) == 0) {
            UAT(go, 0x1530, void *) = (Unk5e2220Entry *)FUN_005c58f0(UAT(WORLD, 0x4750, Unk5e2220Table *), (struct Ai445Obj *)go,
                                                                     UAT(go, 0x3ec, i32), UAT(go, 0x3f0, u8), 2, 0);
        }
        if (UAT(go, 0x1530, i32) != 0) {
            void *other = UAT(UAT(go, 0x1530, char *), 4 + (packet->direction == 0) * 4, void *);
            if (UAT(go, 0x9c5, i8) == g_unk00933c0c && (other == UAT(go, 0x9a8, void *) || other == 0)) {
                pos.x = UAT(go, 0x5c, f32);
                pos.y = UAT(go, 0x950, f32);
                pos.z = UAT(go, 0x64, f32);
                if (BugPitPosInCylinder((nuvec_s *)&pos, (BugPitCyl *)destination) != 0) {
                    return 0;
                }
            }
            pos = destination->position;
            pos.y = pos.y - (UAT(go, 0x194, f32) - UAT(go, 0x60, f32));
            StartBigJump((GameObject_s *)go, &pos, 0, g_unk009142b8, 1.0f, 0, 0);
            if (UAT(go, 0x9c5, i8) == 0x1f) {
                if (other != 0) {
                    UAT(go, 0x246, i16) = UAT(go, 0x58, i16) = UAT(go, 0x5a, i16) = UAT(other, 0x44, i16) + (i16)0x8000;
                }
                SetSpecialMove((UnkAIResetView *)go, (u32)destination, 0, 10);
                f32 d = g_unk009142c4 != 0 ? NuVecDist(&source->position, &pos, 0) : NuVecDist((nuvec_s *)(go + 0x80), &pos, 0);
                if (g_unk009142bc > 0.0f) {
                    d = NuFdiv(d, g_unk009142bc * UAT(UAT(UAT(go, 0x54, char *), 0x24, char *), 0x58, f32));
                    UAT(go, 0x988, f32) = d;
                    if (UAT(go, 0x988, f32) < g_unk009142c0) {
                        UAT(go, 0x988, f32) = g_unk009142c0;
                    }
                }
            }
        } else {
            return FUN_004a1dd0(packet, p2, p3);
        }
    }
    packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
    STOP004a3080(packet, p2);
}

i32 FUN_004a3430(Packet00411d90 *packet, void *p2, void *p3) {
    GameObject_s *owner = UAT(p2, 0, GameObject_s *);
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags & 0x2003) {
        if (UAT(packet, 0x1fc, u32) & flags & 0x2003) {
            if (g_unk009142cc != 0) {
                return FUN_004a3080(packet, p2, p3);
            }
            return FUN_004a1dd0(packet, p2, p3);
        }
        return 1;
    }
    GameObjectSetCanUse(owner, 0, 6, 0, 1.0f);
    return 0;
}

i32 FUN_004a34d0(Packet00411d90 *packet, void *p2, void *p3) {
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags & 0x2003) {
        if (*(u32 *)((char *)packet + 0x1fc) & flags & 0x2003) {
            return FUN_004a1dd0(packet, p2, p3);
        }
        return 1;
    }
    return 0;
}

struct AIPATHNODE_s;

extern "C" u32 GAMEPAD_SPECIAL;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a3520(AIPACKET_s *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    if (owner->f15d4 <= 0.0f) {
        AIPATHNODE_s *destination =
            &packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction == 0]];
        if ((u8)owner->b9db == 0xf) {
            packet->movement_destination = destination->position;
            packet->movement_stopping_distance = 0.0f;
            SetSpecialMove((UnkAIResetView *)owner, (u32)destination, (u32)0, 9);
            object->collision_priority |= 0x2000;
            return 1;
        }
        if (FUN_00447e80(owner, (TeleportNodeView *)destination, 0, 0) != 0) {
            return 1;
        }
        packet->movement_destination =
            packet->path_info.path->nodes[packet->path_info.connection->node_indices[packet->path_info.direction]].position;
        packet->movement_stopping_distance = 0.0f;
        ((GAMEPAD_s *)owner->p112c)->buttons_held |= GAMEPAD_SPECIAL;
        ((GAMEPAD_s *)owner->p112c)->buttons_pressed |= GAMEPAD_SPECIAL;
        GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
        object->collision_priority |= 0x2000;
        return 1;
    } else {
        packet->movement_destination = object->position;
        packet->movement_stopping_distance = 0.0f;
        object->collision_priority |= 0x2000;
        return 1;
    }
}

struct SpecialMoveStart {
    u32 flags;
    i32 (*start)(Packet00411d90 *packet, void *object, void *arg);
};

i32 FUN_004a13b0(Packet00411d90 *, void *, void *);

SpecialMoveStart g_unk00914300[10] = {{2048, FUN_004a3430},
                                      {8195, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a1dd0},
                                      {8, FUN_004a13b0},
                                      {16, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a0f90},
                                      {4, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a2880},
                                      {0x20000000, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a29f0},
                                      {1024, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a2c50},
                                      {4096, FUN_004a34d0},
                                      {0x4000, (i32(*)(Packet00411d90 *, void *, void *))FUN_004a3520},
                                      {0}};
f32 g_unk00914350 = 10.0f;
f32 g_unk00914354 = 5.0f;
i32 g_unk00914358 = 30;
i32 g_unk0091435c = 60;
char *g_unk00914454[8] = {"MAINROOM", "LIBRARY", "THEATRE", "OFFICE", "CLASSROOM", "GARDEN", "MAILROOM", "HALL"};
i32 g_unk00914474[9] = {-1, 2, 4, 8, 16, -1, 64, -1, 256};

extern f32 drop_back_in_timer;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a36e0(Packet00411d90 *packet, void *object, void *arg) {
    char *owner = UAT(object, 0, char *);
    u32 flags = packet->connection->traversal_flags[packet->direction];
    if (flags != 0 && !(flags & 0x40000000)) {
        u32 usable = packet->capabilities & flags;
        if (usable == 0 || flags & 0x98000000) {
            packet->movement_destination = UAT(object, 0x5c, nuvec_s);
            packet->movement_stopping_distance = 0.0f;
            UAT(object, 0x25e, u16) |= 0x2000;
            packet->path_connection_state = 0;
            return 1;
        }
        for (SpecialMoveStart *move = g_unk00914300; move->start != 0; move++) {
            if (move->flags & usable) {
                if (move->start(packet, object, arg) != 0) {
                    return 1;
                }
                break;
            }
        }
    }
    packet->path_connection_state = 0;
    if (packet->flags & 0x20000000 && !(UAT(owner, 0x9d5, u8) & 2) && drop_back_in_timer > 0.0f &&
        !(packet->connection->traversal_flags[packet->direction] & 0xd8000000)) {
        FUN_00447e80((GameObject_s *)owner,
                     (TeleportNodeView *)&packet->path->nodes[packet->connection->node_indices[packet->direction == 0]], 0, 0);
    }
    return 0;
}

extern GIZOBSTACLE_s *LevGizObst[];

void FUN_004a4870(WORLDINFO_s *world) {
    g_unk009c2f20.area = -1;
    LevGizObst[0] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "BandDoor_Open");
}

extern f32 FRAMETIME;

// from lb1 batman/unk_004117f0.cpp
i32 FUN_004a3850(void *self, void *packet, GameObject_s *object) {
    GameObject_s *owner = object->objptr;
    UAT(owner, 0x1534, f32) -= FRAMETIME;
    if (UAT(owner, 0x418, void *) != 0) {
        if (FUN_00447e80(owner, UAT(owner, 0x418, TeleportNodeView *), 0, FUN_004a08e0) != 0) {
            ClearSpecialMove((UnkAIResetView *)owner);
            return 0;
        }
    } else {
        return 0;
    }
    i32 (*move)(void *, void *, GameObject_s *) = g_unk009142d0[UAT(owner, 0x152a, i8)];
    if (move != 0) {
        return move(self, packet, object);
    }
    return 0;
}

struct AIPathNodeView {
    u8 unk_00[4];
    nuvec_s position; // 0x04
    u8 unk_10[8];
    f32 min_height; // 0x18
    u8 unk_1c[4];
    f32 max_height; // 0x20
    u8 unk_24[0x5c - 0x24];
};

struct AIPathCnxView {
    u32 flags[2]; // 0x00
    u8 unk_08[8];
    u8 nodes[2];  // 0x10
    u16 rotation; // 0x12
    u8 unk_14[0x28 - 0x14];
};

struct AIPathView {
    u8 unk_00[0x12];
    u16 connection_count; // 0x12
    u8 unk_14[0x7c - 0x14];
    AIPathNodeView *nodes;      // 0x7c
    AIPathCnxView *connections; // 0x80
};

struct AIPathSysView {
    u8 path_count; // 0x00
    u8 unk_01[3];
    AIPathView **paths; // 0x04
};
struct Unk5a9b80Ent;
struct Unk5a9b80Obj;
Unk5a9b80Ent *FUN_0059c210(Unk5a9b80Obj *world, nuvec_s *position);
struct Unk5e2220Table;
struct AIPATHCNXHELPER_s *FUN_005c5850(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);

// from lb1 batman/unk_004117f0.cpp
void FUN_004a38e0(WORLDINFO_s *world) {
    AIPathSysView *system;
    if (world != NULL && UAT(world, 0x2bc4, char *) != NULL && (system = UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)) != NULL) {
        for (i32 i = 0; i < UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)->path_count; i++) {
            AIPathView *path = UAT(UAT(world, 0x2bc4, char *), 0x21c, AIPathSysView *)->paths[i];
            if (path != NULL) {
                AIPathCnxView *connection = path->connections;
                for (i32 k = 0; k < path->connection_count; k++, connection++) {
                    for (u16 j = 0; j < 2; j++) {
                        nuvec_s position;
                        if (connection->flags[j] & 8) {
                            if (connection->flags[j == 0] & 8) {
                                j = 0xff;
                            }
                            AIPathNodeView *first = &path->nodes[connection->nodes[0]];
                            AIPathNodeView *second = &path->nodes[connection->nodes[1]];
                            position.x = (second->position.x + first->position.x) * 0.5;
                            position.y = (second->position.y + first->position.y) * 0.5;
                            position.z = (second->position.z + first->position.z) * 0.5;
                            i32 target = (i32)FUN_0059c210((Unk5a9b80Obj *)world, &position);
                            if (target != 0) {
                                FUN_005c5850(UAT(world, 0x4750, Unk5e2220Table *), (i32)connection, j, target, 1);
                            }
                        }
                        if (connection->flags[j] & 0x800) {
                            j = 0xff;
                            i32 turned = 0;
                            AIPathNodeView *first = &path->nodes[connection->nodes[0]];
                            AIPathNodeView *second = &path->nodes[connection->nodes[1]];
                            nuvec_s high;
                            nuvec_s low;
                            i32 angle;
                            position.x = (second->position.x + first->position.x) * 0.5;
                            position.y = (second->position.y + first->position.y) * 0.5;
                            position.z = (second->position.z + first->position.z) * 0.5;
                            low.x = -1000000000.0f;
                            low.y = (second->min_height + first->min_height) * 0.5;
                            low.z = -1000000000.0f;
                            high.x = 1000000000.0f;
                            high.y = (second->max_height + first->max_height) * 0.5;
                            high.z = 1000000000.0f;
                            if (Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0) != 0 &&
                                RotDiff(connection->rotation, angle) < 0) {
                                turned = 1;
                            }
                            position = first->position;
                            low.y = first->min_height;
                            high.y = first->max_height;
                            i32 from = Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0);
                            position = second->position;
                            low.y = second->min_height;
                            high.y = second->max_height;
                            i32 to = Ledge_AttachPoint(0, world, &position.x, &low.x, &high.x, &angle, 0, 0, 0);
                            AIPATHCNXHELPER_s *helper = FUN_005c5850(UAT(world, 0x4750, Unk5e2220Table *), (i32)connection, 0xff, from, 2);
                            if (helper != NULL) {
                                UAT(helper, 0xe, u8) = turned;
                                UAT(helper, 8, i32) = to;
                            }
                        }
                    }
                }
            }
        }
    }
}

extern u32 g_unk00aab1e8;
extern "C" u32 LEGO_AIPATHCNX_FORGOODIES;
extern "C" u32 LEGO_AIPATHCNX_FORBADDIES;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern u32 LEGO_AIPATHCNX_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 g_unk00aab1dc;
extern u32 g_unk00aab1e0;
extern u32 g_unk00aab214;
void SetUnk00ad78b0(i32 a);
void SetUnk00ad78b4(i32 a);
void FUN_004a4610(WORLDINFO_s *world);
void FUN_004a4870(WORLDINFO_s *world);
void FUN_004a5020(WORLDINFO_s *world);
void FUN_004a38e0(WORLDINFO_s *world);
extern void (*g_unk009c270c)(WORLDINFO_s *);
extern void (*g_unk009c2710)(WORLDINFO_s *);
extern void (*g_unk009c2714)(WORLDINFO_s *);
extern "C" void (*AIPathCnxHelperSysInitFn)(WORLDINFO_s *);

void FUN_004a3ca0(void) {
    g_unk00aab1e8 = 1;
    LEGO_AIPATHCNX_FORGOODIES = 0x100;
    LEGO_AIPATHCNX_FORBADDIES = 0x200;
    LEGO_AIPATHCNX_BIGJUMP = 4;
    LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x20;
    LEGO_AIPATHCNX_JUMP_NOW = 0x40;
    LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x80;
    LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x10;
    g_unk00aab1dc = 0x800;
    g_unk00aab1e0 = 0x1000;
    g_unk00aab214 = 8;
    SetUnk00ad78b0((i32)FUN_004a36e0);
    SetUnk00ad78b4((i32)FUN_004a3850);
    g_unk009c270c = FUN_004a4610;
    g_unk009c2710 = FUN_004a4870;
    g_unk009c2714 = FUN_004a5020;
    AIPathCnxHelperSysInitFn = FUN_004a38e0;
}

extern i16 g_unk009349ec;
extern i16 g_unk009349f8;

void FUN_004a3d80(GameObject_s *object) {
    UAT(object, 0x48c, u32) = 0x20000000;
    if (UAT(object, 0x1f8, u32) & 1) {
        UAT(object, 0x48c, u32) |= 0x200;
    } else if (!(UAT(object, 0x1f8, u32) & 4)) {
        UAT(object, 0x48c, u32) |= 0x100;
    }
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x18, void *) != 0) {
        UAT(object, 0x48c, u32) |= 3;
    }
    if (UAT(object, 0x1378, u32) & 0x1000) {
        UAT(object, 0x48c, u32) |= 0x2000;
    }
    if (!(UAT(UAT(object, 0x54, char *), 4, u32) & 0x200000)) {
        UAT(object, 0x48c, u32) |= 4;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x100000) {
        UAT(object, 0x48c, u32) |= 8;
    }
    if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xf8, u32) & 0x80000000 && !(UAT(object, 0x137c, u32) & 0x100000)) {
        UAT(object, 0x48c, u32) |= 0x400;
    }
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x338, void *) != 0) {
        UAT(object, 0x48c, u32) |= 0x10;
    }
    if (g_unk009349ec != -1 && UAT(UAT(object, 0x50, char *), 0xc, void **)[g_unk009349ec] != 0) {
        UAT(object, 0x48c, u32) |= 0x800;
    }
    if (g_unk009349f8 != -1 && UAT(UAT(object, 0x50, char *), 0xc, void **)[g_unk009349f8] != 0) {
        UAT(object, 0x48c, u32) |= 0x1000;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x40000) {
        UAT(object, 0x48c, u32) |= 0x4000;
    }
    if (UAT(UAT(object, 0x54, char *), 4, u32) & 0x40000000) {
        UAT(object, 0x48c, u32) |= 0x8000;
    }
}

// from lb1 batman/aiactions_unk.cpp
u32 AIPathParseIndyFlag(char *name) {
    if (NuStrICmp(name, "DBLJUMP") == 0) {
        return 0x2;
    }
    if (NuStrICmp(name, "HIGHJUMP") == 0) {
        return 0x2000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return 0x4;
    }
    if (NuStrICmp(name, "JUMP") == 0) {
        return 0x1;
    }
    if (NuStrICmp(name, "GRAPPLE") == 0) {
        return 0x8;
    }
    if (NuStrICmp(name, "CLIMB") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "LEDGEMOVE") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "NO_DEST_CHECK") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x200;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "WHIPSWING") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "HANG") == 0) {
        return 0x1000;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "BEAST") == 0) {
        return 0x8000;
    }
    return 0;
}

struct AISCRIPTPROCESS_s;
struct AICREATURE_s;
struct AISCRIPT_s;
struct AISTATE_s;
extern "C" void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                                      char *script_name, char *start_state_name, i32 can_use_default, AISCRIPT_s *script,
                                      AISTATE_s *start_state);
AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);

void SleepDartWake(GameObject_s *object) {
    UAT(object, 0x12c4, f32) = 0.0f;
    if (UAT(object, 0x12c0, AISCRIPT_s *) != 0) {
        AICREATURE_s *creature = 0;
        if (UAT(WORLD, 0x2bc4, char *) != 0 && UAT(object, 0x3c8, u8) != 0xff) {
            creature = (AICREATURE_s *)(UAT(UAT(WORLD, 0x2bc4, char *), 0x224, char *) + UAT(object, 0x3c8, u8) * 0xa8);
        }
        UAT(object, 0x290, i32) = 0;
        UAT(object, 0x2f4, i32) = 0;
        UAT(object, 0x1f8, u32) = (UAT(object, 0x1f8, u32) & ~0x10005) | UAT(object, 0x12c8, u32);
        AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                              (AISCRIPTPROCESS_s *)((char *)object + 0x290), creature, 0, 0, 0, UAT(object, 0x12c0, AISCRIPT_s *), 0);
        UAT(object, 0x12c0, AISCRIPT_s *) = 0;
    }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i32 a, i32 b, i32 c);
void FUN_00437b50(GameObject_s *object, f32 time, i32 flags);
extern f32 FRAMETIME;

void SleepDartUpdate(GameObject_s *object) {
    if (UAT(object, 0x12c4, f32) > 0.0f) {
        UAT(object, 0x12c4, f32) = UAT(object, 0x12c4, f32) - FRAMETIME;
        if (UAT(object, 0x12c4, f32) <= 0.0f) {
            GameAudio_PlaySfx(0x92, (nuvec_s *)((char *)object + 0x80), 0, 0);
            SleepDartWake(object);
            FUN_00437b50(object, g_unk00914354, 0);
        } else {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xbb8, i32),
                                              (nuvec_s *)((char *)object + 0x80), g_unk00914358, FRAMETIME, 0, 0, 0);
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xbcc, i32),
                                              (nuvec_s *)((char *)object + 0x80), g_unk0091435c, FRAMETIME, 0, 0, 0);
        }
    }
}

extern "C" i32 qrand(void);

void SleepDartHit(GameObject_s *object, GameObject_s *other) {
    if (object == other || object == 0 || UAT(object, 0x24c, i8) != -1 || !(UAT(object, 0x1f8, u32) & 0x10005)) {
        return;
    }
    if (other != 0 && UAT(other, 0x1f8, u8) & 1) {
        if (UAT(object, 0x1523, i8) != 0) {
            UAT(object, 0x1523, i8) += 2;
            if (UAT(object, 0x1523, i8) > UAT(object, 0x1522, u8)) {
                UAT(object, 0x1523, i8) = UAT(object, 0x1522, u8);
            }
        }
        return;
    }
    if (UAT(object, 0x12c4, f32) == 0.0f) {
        UAT(object, 0x1378, u32) &= ~0x4000;
        UAT(object, 0x12c0, AISCRIPT_s *) = UAT(object, 0x290, AISCRIPT_s *);
        UAT(object, 0x290, i32) = 0;
        UAT(object, 0x2f4, i32) = 0;
        UAT(object, 0x12c8, u32) = UAT(object, 0x1f8, u32) & 0x10005;
        UAT(object, 0x1f8, u32) &= ~0x10005;
        if (AIScriptFind(UAT(WORLD, 0x2bc4, AISYS_s *), "blacksleep", 0, 1, 0) != 0) {
            AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                                  (AISCRIPTPROCESS_s *)((char *)object + 0x290), 0, "blacksleep", 0, 1, 0, 0);
        } else {
            AIScriptProcessorInit(UAT(WORLD, 0x2bc4, AISYS_s *), (AIPACKET_s *)((char *)object + 0x290),
                                  (AISCRIPTPROCESS_s *)((char *)object + 0x290), 0, "GeneralParty", 0, 1, 0, 0);
        }
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((char *)object + 0x80), 0, 0);
    UAT(object, 0x12c4, f32) = qrand() * (g_unk00914350 / 65535.0) + g_unk009142fc;
}

extern char *g_unklb1x00ab364c;
extern i32 HIGHGAMEOBJECT;

void SleepDartHitRadius(GameObject_s *source, nuvec_s *pos, f32 radius) {
    char *object = g_unklb1x00ab364c;
    f32 radius_sq = radius * radius;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
        if (object != (char *)source && UAT(object, 0x1fc, u32) & 1 && UAT(object, 0x1fc, u32) & 0x1000 && UAT(object, 0x257, u8) == 0 &&
            UAT(object, 0x1f8, u32) & 0x10005 && !(UAT(UAT(object, 0x54, char *), 4, u32) & 0x2000)) {
            f32 dx = UAT(object, 0x5c, f32) - pos->x;
            f32 dz = UAT(object, 0x64, f32) - pos->z;
            f32 d = dx * dx + dz * dz;
            if (d < radius_sq) {
                SleepDartHit((GameObject_s *)object, source);
            }
        }
    }
}

struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
extern "C" int sprintf(char *buf, const char *fmt, ...);
UnkAIArea *AISysFindArea(AISYS_s *sys, char *name);
extern "C" AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
extern "C" AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);

void FUN_004a4610(WORLDINFO_s *world) {
    char name[32];
    i32 i;
    i32 j;
    memset(&g_unk009c2f20, 0, sizeof(g_unk009c2f20));
    for (i = 0; i < 8; i++) {
        g_unk009c2f20.areas[i] = AISysFindArea(UAT(world, 0x2bc4, AISYS_s *), g_unk00914454[i]);
        g_unk009c2f20.paths[i] = AISysFindPath(UAT(world, 0x2bc4, AISYS_s *), g_unk00914454[i]);
        for (j = 0; j < 4; j++) {
            sprintf(name, "%s_%d", g_unk00914454[i], j + 1);
            g_unk009c2f20.locators[i][j] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        }
    }
    g_unk009c2f20.area = -1;
    g_unk009c2f20.area_message = SetGizAIMessage(gizaimessagesys, "Area", 0.0f, 0);
    g_unk009c2f20.serving = SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, 0);
    g_unk009c2f20.counter_count = 0;
    for (i = 0; i < 4; i++) {
        sprintf(name, "CounterA_%d", i);
        g_unk009c2f20.counters[0][i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        sprintf(name, "CounterB_%d", i);
        g_unk009c2f20.counters[1][i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
        if (g_unk009c2f20.counters[0][i] == 0 || g_unk009c2f20.counters[1][i] == 0) {
            break;
        }
        g_unk009c2f20.counter_count++;
    }
    g_unk009c2f20.serve_player = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), "ServePlayer");
    g_unk009c2f20.table_count = 0;
    for (i = 0; i < 8; i++) {
        g_unk009c2f20.tables[i] = 0;
    }
}

i32 FUN_004a48a0(void) {
    if (*(u32 *)(*(char **)((char *)WORLD + 0x12c) + 0x64) & 0x1000000) {
        return g_unk009c2f20.area;
    }
    return -1;
}

i32 FUN_004a48d0(void) {
    if (FUN_004a48a0() == 5) {
        return 1;
    }
    return 0;
}

struct AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, i32 id, u8 b, i32 c, u8 d);

void Unk_InlineUser_004a45e0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

i32 Unk_004a4910(void) {
    return 0;
}

void Unk_004a4920(char *format, ...) {
}

extern i32 StartupGameFlag0;
extern i16 g_unk00908a64;
extern i16 g_unk00908a68;
extern i16 g_unk00908a6c;
extern i16 g_unk00908a70;
extern i16 g_unk00908a84;
extern i16 g_unk00908a88;
extern i16 g_unk00908a8c;
extern i32 g_unk00933d00;
u64 PlayerItems_GetAllCarriedItemFlags(struct GameObject_s *obj);

static f32 NuSinApprox_004a5160(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_004a5160(i32 angle) {
    return NuSinApprox_004a5160(angle);
}

f32 Unk_InlineUser_004a5220(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_004a5240(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_004a5240(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004a5240(v, x, y, z, w);
}

// from lb1 batman/gameobjects_unk.cpp
static void TakeOver_SetAction(char *rider, char *vehicle) {
    char *data = *(char **)(*(char **)(vehicle + 0x54) + 0x24);
    i32 action = *(i16 *)(data + 0x178);
    if (action == -1) {
        if (*(u32 *)(data + 0xfc) & 0x20000) {
            if (PlayerItems_GetAllCarriedItemFlags((struct GameObject_s *)rider) & 0x40) {
                if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) > 0.0f) {
                    action = 0x126;
                } else {
                    action = 0x170;
                }
            } else {
                action = 0x147;
            }
        }
    }
    if (StartupGameFlag0 != 0) {
        i16 type = *(i16 *)(vehicle + 0x150c);
        if (type == g_unk00908a64) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x86;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0x84;
            }
        } else if (type == g_unk00908a70) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0xc3;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0xc2;
            }
        } else if (type == g_unk00908a68) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x1be;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0xc5;
            }
        } else if (type == g_unk00908a6c) {
            if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 3, 1, 0)) {
                action = 0x1c1;
            } else if (AnimPlaying((ANIMPACKET_s *)(vehicle + 8), 0, 1, 0)) {
                action = 0x1c0;
            }
        } else if (type == g_unk00908a8c) {
            if (g_unk00933d00 != -1 && *(i8 *)(vehicle + 0x9c5) == g_unk00933d00) {
                action = 0x1ba;
            }
        } else if (type == g_unk00908a84) {
            if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) > 0.0f) {
                action = 0x1c9;
            }
        } else if (type == g_unk00908a88) {
            if (*(f32 *)(*(char **)(vehicle + 0x1114) + 0x28) == 0.0f) {
                action = 0x1cc;
            }
        }
    }
    if (action != -1 && (*(void ***)(*(char **)(rider + 0x50) + 0xc))[action] != 0) {
        *(i16 *)(rider + 0x9ba) = (i16)action;
        return;
    }
    *(i16 *)(rider + 0x9ba) = 0x6c;
}

#define UNK4A3E80_OK(o, a)                                                                                                                 \
    ((o) && (*(u32 *)((o) + 0x1fc) & 1) && (*(u32 *)((o) + 0x1fc) & 0x1000) && (o) != (a) && *(u8 *)((o) + 0x257) == 0 &&                  \
     ((*(u32 *)((o) + 0x1fc) & 0x80) == 0) && !(*(u8 *)((o) + 0x9d5) & 2))
i32 TagCode(GameObject_s *source_in, GameObject_s *destination_in, i32 takeover, i32 blend_camera, i32 unused);
void SetPlayerControl(struct GameObject_s *object, i32 on);

// from lb1 legogame/gameobjects_unk.cpp
i32 TagCharacter(char *a, char *b, i32 c) {
    i32 index;
    i32 found;
    char *candidate;
    u32 source_active;
    u32 target_active;
    i32 result;
    found = 0;
    if (UNK4A3E80_OK(b, a)) {
        found = 1;
    } else {
        for (index = 0; index < 8; ++index) {
            candidate = (char *)Player[index];
            if (UNK4A3E80_OK(candidate, a)) {
                b = candidate;
                found = 1;
                break;
            }
        }
    }
    if (found != 0) {
        source_active = (*(u32 *)(a + 0x1fc) >> 7) & 1;
        target_active = (*(u32 *)(b + 0x1fc) >> 7) & 1;
        result = TagCode((GameObject_s *)a, (GameObject_s *)b, 0, 0, c);
        if (result == 2) {
            *(f32 *)(a + 0x9d0) = 3.0f;
            *(char **)(a + 0x9d8) = b;
            *(u8 *)(a + 0x9d5) = (*(u8 *)(a + 0x9d5) & ~8) | 4;
            return 0;
        }
        if (result != 0) {
            SetPlayerControl((struct GameObject_s *)b, source_active);
            SetPlayerControl((struct GameObject_s *)a, target_active);
            return 1;
        }
    }
    return 0;
}

struct Tab_004a5e10 {
    char pad0[0x14];
    i32 present[1];
};

struct Inner_004a5e10 {
    u8 pad0[0x19c - 0x0];
    char slot;
};

struct Mid_004a5e10 {
    char pad0[0x24];
    Inner_004a5e10 *inner;
};

struct Obj_004a5e10 {
    u8 pad0[0x50 - 0x0];
    Tab_004a5e10 *tab;
    Mid_004a5e10 *mid;
    u8 pad58[0x5c - 0x58];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    u8 pad68[0x194 - 0x68];
    f32 f194;
    u8 pad198[0xbb0 - 0x198];

    struct {
        nuvec_s v;
        char pad[0x40 - 12];
    } slots[1];
};

// from lb1 legogame/gameobjects_unk.cpp
void Obj_GetSlotPos_004a5e10(Obj_004a5e10 *o, nuvec_s *out) {
    i32 s = o->mid->inner->slot;
    if (s != -1 && o->tab->present[s] != 0) {
        *out = o->slots[s].v;
    } else {
        out->x = o->f5c;
        out->y = o->f194;
        out->z = o->f64;
    }
}

struct Tab_004a3fc0 {
    char pad0[0x14];
    i32 present[1];
};

struct Inner_004a3fc0 {
    u8 gap0[0x19c - 0x0];
    char slot;
};

struct Mid_004a3fc0 {
    char pad0[0x24];
    Inner_004a3fc0 *inner;
};

struct Obj_004a3fc0 {
    u8 gap0[0x50 - 0x0];
    Tab_004a3fc0 *tab;
    Mid_004a3fc0 *mid;
    u8 pad58[0x5c - 0x58];
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    u8 pad68[0x194 - 0x68];
    f32 f194;
    u8 pad198[0xbb0 - 0x198];

    struct {
        nuvec_s v;
        char pad[0x40 - 12];
    } slots[1];
};

struct Obj_004a5e90 {
    u8 gap0[0x58 - 0x0];
    i16 s58;
    i16 s5a;
    nuvec_s v5c;
    u8 pad68[0xb8 - 0x68];
    char mtx[0x244 - 0xb8];
    i16 s244;
    i16 s246;
    i16 s248;
    u8 pad24a[0x1140 - 0x24a];
    Obj_004a3fc0 *p1140;
};

void Obj_GetSlotPos_004a5e10(Obj_004a3fc0 *o, nuvec_s *out);

struct Obj_004a5e90Src {
    char pad0[0x58];
    i16 s58;
};

void GameObjectOrigin(GameObject_s *);

// from lb1 legogame/gameobjects_unk.cpp
static void FUN_004a5e90(Obj_004a5e90 *o, nuvec_s *v) {
    if (o->p1140 != 0) {
        if (v != 0) {
            o->v5c = *v;
        } else {
            Obj_GetSlotPos_004a5e10(o->p1140, &o->v5c);
        }
        o->s244 = 0;
        o->s248 = 0;
        o->s246 = ((Obj_004a5e90Src *)o->p1140)->s58;
        o->s58 = ((Obj_004a5e90Src *)o->p1140)->s58;
        o->s5a = ((Obj_004a5e90Src *)o->p1140)->s58;
        NuMtxSetTranslation((numtx_s *)o->mtx, &o->v5c);
        NuMtxPreRotateY((numtx_s *)o->mtx, (u16)o->s246);
    }
    GameObjectOrigin((GameObject_s *)o);
}

void FUN_0041b480(char *obj);
void Unk_004a4920(char *format, ...);
void FUN_0060e1d0(char *obj, char *target);
void FUN_004b5d10(GameObject_s *object);
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
extern "C" void AIScriptProcess(AISYS_s *system, GameObject_s *object, AIPACKET_s *packet, AISCRIPTPROCESS_s *processor, f32 elapsed);

struct Unk004a5f40Stats {
    u8 unknown_00[0x64];
    f32 hover_height; // 0x64
};

struct Unk004a5f40Character {
    u8 unknown_00[0xc];
    char *file; // 0x0c
    u8 unknown_10[0x24 - 0x10];
    Unk004a5f40Stats *stats; // 0x24
};

// from lb1 batman/gameobjects_unk.cpp
void ReleaseTakeOver(GameObject_s *self, i32 a) {
    i32 special = 0;
    if (self->p1158 == NULL) {
        return;
    }
    GameObject_s *rider;
    GameObject_s *object;
    if (self->b9db == 0x6a) {
        special = 1;
        rider = self;
        object = self->p1158;
        UAT(self, 0x1f8, u32) = (UAT(self, 0x1f8, u32) & ~4) | UAT(self, 0x150a, i8);
        UAT(object, 0x1f8, u32) = (UAT(object, 0x1f8, u32) & ~4) | UAT(object, 0x150a, i8);
    } else if ((self->flags1418 & 0x200) != 0) {
        special = 1;
        rider = self->p1158;
        object = self;
        UAT(rider, 0x1f8, u32) = (UAT(rider, 0x1f8, u32) & ~4) | UAT(rider, 0x150a, i8);
        UAT(object, 0x1f8, u32) = (UAT(object, 0x1f8, u32) & ~4) | UAT(object, 0x150a, i8);
    } else if (self->b9db == 0x3b) {
        rider = self;
        object = self->p1158;
    } else {
        object = self;
        rider = self->p1158;
    }
    AISCRIPTPROCESS_s rider_script = UAT(rider, 0x290, AISCRIPTPROCESS_s);
    AISCRIPTPROCESS_s object_script = UAT(object, 0x290, AISCRIPTPROCESS_s);
    i32 rider_flag = rider->ai_override_control;
    i32 object_flag = object->ai_override_control;
    if ((rider->flags1414 & 4) != 0 || TagCode(rider, object, 1, 0, 0) != 0) {
        Unk_004a4920(((Unk004a5f40Character *)rider->p54)->file, ((Unk004a5f40Character *)object->p54)->file);
        u8 object_set = UAT(&object_script, 0xb4, u8);
        UAT(rider, 0x290, AISCRIPTPROCESS_s) = object_script;
        UAT(object, 0x290, AISCRIPTPROCESS_s) = rider_script;
        UAT(rider, 0x344, u8) = UAT(&rider_script, 0xb4, u8);
        UAT(object, 0x344, u8) = object_set;
        FUN_0041b480((char *)object);
        rider->ai_override_control = object_flag;
        object->ai_override_control = rider_flag;
        rider->p1158 = NULL;
        rider->b9db = -1;
        if (special == 0) {
            FUN_004a5e90((Obj_004a5e90 *)rider, 0);
            FUN_0060e1d0((char *)rider, (char *)object);
        } else {
            FUN_004b5d10(rider);
        }
        if (((Unk004a5f40Character *)object->p54)->stats->hover_height > 0.0f) {
            UAT(object, 0x6c, f32) -= UAT(rider, 0x6c, f32) * 0.5;
        }
        object->p1158 = NULL;
        rider->flags1310 &= ~1;
        object->flags1310 &= ~1;
        object->flags1418 &= ~0x200;
        rider->path_flags3f6 &= ~1;
        object->saved_position = object->position;
        if (rider->b24c != -1 || object->b24c != -1) {
            GameCam_Blend((GAMECAMERA_s *)GameCam, 0.3f, 0.0f, 1);
        }
        if (AIScriptSetBaseScriptStateByName(&UAT(rider, 0x290, AISCRIPTPROCESS_s), "ReleasedTakeOver") != 0) {
            AIScriptProcess(UAT(WORLD, 0x2bc4, AISYS_s *), rider, (AIPACKET_s *)((char *)rider + 0x290),
                            &UAT(rider, 0x290, AISCRIPTPROCESS_s), FRAMETIME);
        }
        if (AIScriptSetBaseScriptStateByName(&UAT(object, 0x290, AISCRIPTPROCESS_s), "ReleasedTakeOver") != 0) {
            AIScriptProcess(UAT(WORLD, 0x2bc4, AISYS_s *), object, (AIPACKET_s *)((char *)object + 0x290),
                            &UAT(object, 0x290, AISCRIPTPROCESS_s), FRAMETIME);
        }
    }
}

void Unk_InlineUser_004a5e90(nuvec_s *v, Obj_004a5e90 *o) {
    FUN_004a5e90(o, v);
}

void Unk_004a5150(void) {
}

extern i32 CHARCOUNT;
extern i32 HIGHGAMEOBJECT;
extern char *apicharsys;
extern char *g_unklb1x00ab364c;
extern i16 g_unk00908aac;
extern i16 g_unk00908a90;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;
extern i16 g_unk00908730;
extern i16 g_unk00908ab8;
extern i16 g_unk00908ab4;
extern i16 g_unk00908a30;
extern i32 g_unk00acc978;

static void BandGetFreeCharacters(i16 *list) {
    i32 i;
    for (i = 0; i < CHARCOUNT; i++) {
        list[i] = (*(i16 **)(apicharsys + 0x1c))[i];
    }
    char *object = g_unklb1x00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
        if (object[0x1fc] & 1) {
            list[*(i16 *)(object + 0x150c)] = -1;
        }
    }
    if (g_unk00908aac != -1) {
        list[g_unk00908aac] = -1;
    }
    if (g_unk00908a90 != -1) {
        list[g_unk00908a90] = -1;
    }
    if (g_unk00908818 != -1) {
        list[g_unk00908818] = -1;
    }
    if (g_unk0090881c != -1) {
        list[g_unk0090881c] = -1;
    }
    if (g_unk00908730 != -1) {
        list[g_unk00908730] = -1;
    }
    if (g_unk00acc978 == 0) {
        if (g_unk00908ab8 != -1) {
            list[g_unk00908ab8] = -1;
        }
        if (g_unk00908ab4 != -1) {
            list[g_unk00908ab4] = -1;
        }
        if (g_unk00908a30 != -1) {
            list[g_unk00908a30] = -1;
        }
    }
}

u32 NuRandInt(void);
extern u32 g_unk009ace85c;
i32 FUN_006018e0(u32 mask, i32 id);

static i32 BandPickCharacter(i16 *list) {
    i32 candidates[340];
    i32 count = 0;
    i32 i;
    for (i = 0; i < CHARCOUNT; i++) {
        if (i == g_unk00908a30 && *(u8 *)((char *)&Game + 0x785f) == 0 && *(u8 *)((char *)&Game + 0x78bf) == 0) {
            i++;
        }
        if (list[i] != -1) {
            candidates[count++] = i;
        }
    }
    if (count != 0) {
        i32 pick = NuRandInt() % count;
        i32 slot = 0;
        for (u32 mask = 1; mask < g_unk009ace85c; mask *= 2) {
            if (mask == g_unk00914474[slot]) {
                for (i = 0; i < count; i++) {
                    i32 id = candidates[i];
                    if (id == FUN_006018e0(mask, id)) {
                        g_unk00914474[slot] = -1;
                        return id;
                    }
                }
            }
            slot++;
        }
        return candidates[pick];
    }
    if (g_unk00acc978 != 0) {
        i32 n;
        if ((*(u8 *)((char *)&Game + 0x7862) != 0 || *(u8 *)((char *)&Game + 0x78c2) != 0) && g_unk00908a30 != -1 &&
            (*(i16 **)(apicharsys + 0x1c))[g_unk00908a30] != -1) {
            candidates[0] = g_unk00908a30;
        }
        n = 0;
        if (g_unk00908ab8 != -1 && (*(i16 **)(apicharsys + 0x1c))[g_unk00908ab8] != -1) {
            candidates[n++] = g_unk00908ab8;
        }
        if (g_unk00908ab4 != -1 && (*(i16 **)(apicharsys + 0x1c))[g_unk00908ab4] != -1) {
            candidates[n++] = g_unk00908ab4;
        }
        if (n != 0) {
            return candidates[NuRandInt() % n];
        }
    }
    return -1;
}

i32 FUN_004a4c90(void) {
    i16 list[340];
    BandGetFreeCharacters(list);
    return BandPickCharacter(list);
}

struct TORPEDOPACKET_s;
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);

struct HubPlayerStart {
    nuvec_s *position; // 0x00
    u8 unk_04[0xc];
};

extern "C" HubPlayerStart PlayerStart[8];
extern GameObject_s *player;
i32 CheckPosAIArea(struct UnkAIArea *area, nuvec_s *position, f32 tolerance);
extern "C" i32 AISysSetLevelPath(AISYS_s *sys, const char *name);
void AISysCharacterSetPath(AIPACKET_s *packet, struct AIPATHSET_s *path);
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);

static void HubBand_UpdateArea(WORLDINFO_s *world) {
    i32 area;
    i32 i;
    char name[32];
    i16 list[340];
    if (player != 0) {
        area = -1;
        for (i = 0; i < 8; i++) {
            if (CheckPosAIArea((UnkAIArea *)g_unk009c2f20.areas[i], PlayerStart[((i8 *)player)[0x24c]].position, 0.0f) != 0) {
                area = i;
                break;
            }
        }
        if (area != -1 && area != g_unk009c2f20.area) {
            g_unk009c2f20.area = area;
            g_unk00914474[1] = 2;
            g_unk00914474[2] = 4;
            g_unk00914474[3] = 8;
            g_unk00914474[4] = 0x10;
            g_unk00914474[6] = 0x40;
            g_unk00914474[8] = 0x100;
            if (g_unk009c2f20.paths[(i16)area] != 0 &&
                AISysSetLevelPath(UAT(world, 0x2bc4, AISYS_s *), (char *)g_unk009c2f20.paths[(i16)area]) != 0) {
                for (i = 0; i < 8; i++) {
                    char *object = (char *)Player[i];
                    if (object != 0 && object[0x1fc] & 1) {
                        AIPACKET_s *packet = (AIPACKET_s *)(object + 0x290);
                        AISysCharacterSetPath(packet, *(AIPATHSET_s **)(*(char **)((char *)UAT(world, 0x2bc4, AISYS_s *) + 0x21c) + 8));
                        AISysGetCharacterPathPos(UAT(world, 0x2bc4, AISYS_s *), (GameObject_s *)object, packet, 0xff,
                                                 *(i8 *)(object + 0x24d));
                    }
                }
            }
            BandGetFreeCharacters(list);
            char *object = g_unklb1x00ab364c;
            for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
                if (object[0x1fc] & 1 && *(i8 *)(object + 0x24c) == -1 && *(i8 *)(object + 0x3c8) == -1) {
                    *(i32 *)(object + 0x1328) = 0;
                    FreeTorpedoPacket((TORPEDOPACKET_s **)(object + 0x1134));
                    RemoveGameObject((GameObject_s *)object, 1);
                }
            }
            g_unk009c2f20.wc2 = 0;
            g_unk009c2f20.icc = 0;
            g_unk009c2f20.id0 = 0;
            SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, g_unk009c2f20.serving);
            if (g_unk009c2f20.area_message != 0) {
                *(f32 *)((char *)g_unk009c2f20.area_message + 0x28) = g_unk009c2f20.area;
            }
            g_unk009c2f20.table_count = 0;
            for (i = 0; i < 8; i++) {
                if (g_unk009c2f20.area != 0) {
                    sprintf(name, "Table%d_%d", g_unk009c2f20.area, i);
                } else {
                    sprintf(name, "Table_%d", i);
                }
                g_unk009c2f20.tables[i] = AIPathFindLocator(UAT(world, 0x2bc4, AISYS_s *), name);
                if (g_unk009c2f20.tables[i] == 0) {
                    break;
                }
                g_unk009c2f20.table_count++;
            }
        }
    }
}

void Unk_InlineUser_004a4ce0(WORLDINFO_s *world) {
    HubBand_UpdateArea(world);
}

i32 Unk_InlineUser_004a4a90(i16 *list) {
    return BandPickCharacter(list);
}

extern i32 g_unk00909308;
void FUN_004ea1b0(WORLDINFO_s *world);
extern "C" i32 netclient;
extern u8 aicreature_sets_alive[];

void FUN_004a5020(WORLDINFO_s *world) {
    if (g_unk00909308 != -1) {
        FUN_004ea1b0(world);
        g_unk00909308 = -1;
    }
    if (netclient == 0 && g_unk009c2f20.area == -1) {
        HubBand_UpdateArea(world);
    }
    if (netclient == 0 && LevGizObst[0] != 0) {
        if (aicreature_sets_alive[2] != 0) {
            UAT(LevGizObst[0], 0xc4, u32) |= 0x2000;
            UAT(LevGizObst[0], 0xc4, u32) &= ~0x4000;
        } else {
            UAT(LevGizObst[0], 0xc4, u32) &= ~0x2000;
            UAT(LevGizObst[0], 0xc4, u32) |= 0x4000;
        }
    }
}

void Unk_InlineUser_004a4930(i16 *list) {
    BandGetFreeCharacters(list);
}

f32 Condition_BandDoor(AISYS_s *sys, void *process, AIPACKET_s *packet, char *name, i32 value) {
    if (g_unk009c2f20.area == value) {
        return 1.0f;
    }
    return 0.0f;
}

extern "C" i32 NuStrICmp(const char *a, const char *b);

i32 FUN_004a50e0(char *a, char *name) {
    if (name != 0) {
        for (i32 i = 0; i < 8; i++) {
            if (NuStrICmp(name, g_unk00914454[i]) == 0) {
                return i;
            }
        }
    }
    return -1;
}

// from saga-pc legogame/legoapi_tag.cpp
void ReleaseAllTakeOvers(void) {
    i32 index;
    for (index = 0; index < 8; ++index) {
        if (Player[index] != NULL) {
            ReleaseTakeOver(Player[index], 0);
        }
    }
}

void FUN_004c5b50(GameObject_s *obj_, i32 arg);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_0062dfd0(GameObject_s *object);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
extern f32 g_unk00938250;
void NewBuzz(nupad_s *pad, f32 time, i32);
void Hint_SetComplete(i32 id);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);

// from lb1 legogame/gameobjects_unk.cpp
i32 TakeOverStart_004a6360(char *obj, char *other, i32 blend, i32 unused) {
    FUN_004c5b50((GameObject_s *)obj, 0);
    ReleaseBuildIt((GameObject_s *)obj, 0);
    FUN_0062dfd0((GameObject_s *)obj);
    Player_ResetContexts((GameObject_s *)obj);
    if ((*(u32 *)(obj + 0x1370) & 0x40) == 0) {
        SetWeaponIn((GameObject_s *)obj);
    }
    *(char **)(obj + 0x1140) = other;
    *(char **)(other + 0x1140) = obj;
    *(i32 *)(obj + 0x1324) = 0;
    *(i32 *)(other + 0x1324) = 0;
    *(char **)(obj + 0x1144) = other;
    *(char *)(obj + 0x9c5) = 0x3b;
    TakeOver_SetAction(obj, *(char **)(obj + 0x1140));
    *(f32 *)(obj + 0x1220) = g_unk00938250;
    *(nuvec_s *)(obj + 0x94c) = *(nuvec_s *)(obj + 0x5c);
    if (blend != 0) {
        GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
    }
    NewBuzz((nupad_s *)(**(void ***)(other + 0x1114)), 0.1f, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, 0.1f, 0, 0);
    Hint_SetComplete(0x28c);
    return 1;
}

i32 TakeOverStart_004a6360(char *a, char *b, i32 c, i32 d);
extern void RegisterTakeOverObject(GameObject_s *obj);
extern f32 g_unk00938248;

extern LEVELDATA_s *g_unk009c3b3c;
extern i32 disable_narrow_socks;

// from lb1 legogame/gameobjects_unk.cpp
void TakeOverGameObject2(GameObject_s *rider, GameObject_s *vehicle, i32 c) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    if (a && (*(u32 *)(a + 0x1fc) & 1)) {
        if (b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1140) == 0 && *(i32 *)(b + 0x1140) == 0) {
            i32 r;
            if (*(u32 *)(a + 0x1378) & 0x4) {
                r = TakeOverStart_004a6360(a, b, c, 1);
            } else {
                if (WORLD->current_level == g_unk009c3b3c && disable_narrow_socks == 0 && (*(u32 *)(a + 0x1fc) & 0x80)) {
                    c = 1;
                }
                RegisterTakeOverObject((GameObject_s *)b);
                r = TagCode((GameObject_s *)a, (GameObject_s *)b, 1, c, 1);
            }
            if (r == 2) {
                a[0x9d5] |= 4;
                *(f32 *)(a + 0x9d0) = g_unk00938248;
                a[0x9d5] |= 8;
                *(char **)(a + 0x9d8) = b;
            }
        }
    }
}

extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern "C" void PlayJumpSfx(struct GameObject_s *object_, i32 type);

// from lb1 legogame/gameobjects_unk.cpp
void TakeOver2GetIn(GameObject_s *rider, GameObject_s *vehicle) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    i32 i;
    char *o = (char *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
        if ((*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) && o[0x9c5] == 0x3c && *(char **)(o + 0x994) == b) {
            return;
        }
        o += 0x15b0;
    }
    if (a && (a[0x1fc] & 1) && b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1140) == 0 && *(i32 *)(b + 0x1140) == 0) {
        a[0x9c5] = 0x3c;
        if (*(i32 *)(*(char **)(*(char **)(a + 0x50) + 0xc) + *(i16 *)(a + 0x15ac) * 4) != 0) {
            ResetAnimPacket((ANIMPACKET_s *)(a + 8), -1);
            *(i16 *)(a + 0x9ba) = *(u16 *)(a + 0x15ac);
            *(f32 *)(a + 0x988) = AnimDuration(*(i16 *)(a + 0x150c), *(i16 *)(a + 0x15ac), 0.0f, 0.0f, 1);
        } else {
            *(f32 *)(a + 0x988) = 0.5f;
            *(i16 *)(a + 0x9ba) = 5;
        }
        *(f32 *)(a + 0x980) = 0.0f;
        *(nuvec_s *)(a + 0x94c) = *(nuvec_s *)(a + 0x5c);
        *(u16 *)(a + 0x9b6) = *(u16 *)(a + 0x246);
        *(char **)(a + 0x994) = b;
        *(i32 *)(a + 0x1324) = 0;
        *(i32 *)(b + 0x1324) = 0;
        PlayJumpSfx((struct GameObject_s *)a, 0);
    }
}

void TakeOverGameObject2(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera);

void TakeOver2GetIn(GameObject_s *rider, GameObject_s *vehicle);

// from saga-pc legogame/legoapi_tag.cpp
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate) {
    if (immediate != 0) {
        TakeOverGameObject2(rider, vehicle, blend_camera);
    } else {
        TakeOver2GetIn(rider, vehicle);
    }
}

extern i32 g_unk00936974;
extern i32 g_unk00936970;
extern i32 g_unk00936968;
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
extern i32 g_unk00938254;
extern f32 g_unk00938250;
extern u32 g_unk00933128;
struct TagObj;
i32 TagHasEntry(TagObj *obj);
extern i32 g_unk0093696c;
extern i32 MiniCutCam;
i32 Unk_00631a40(GameObject_s *obj);
i32 ObjLandReady(GameObject_s *obj);
i32 Grabber_IsActiveGrabber(GameObject_s *object);
extern i16 g_unk00908ad0;
extern i16 g_unk00908a64;
extern i16 g_unk00908a74;
extern i16 g_unk00908a6c;
extern i16 g_unk00908aa0;
extern i16 g_unk00908adc;
extern "C" u32 GAMEPAD_TAG;
extern CHARCONTEXTINFO *CInfo;
extern u32 g_unk009bc550;
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

struct ActionFlags {
    u8 pad0[4];
    u32 flags; // 0x04
};

// from lb1 batman/gameobjects_unk.cpp
void TakeOverCode(GameObject_s *object_, i32 tag_pressed) {
    GameObject_s *object = object_;
    nuvec_s dest;

    if (UAT(object, 0x9c5, i8) == 0x3c) {
        GameObject_s *target = UAT(object, 0x994, GameObject_s *);
        if (target == NULL) {
            UAT(object, 0x9c5, i8) = -1;
            return;
        }
        f32 timer = UAT(object, 0x980, f32);
        timer += FRAMETIME;
        UAT(object, 0x980, f32) = timer;
        if (timer >= UAT(object, 0x988, f32)) {
            UAT(object, 0x9c5, i8) = -1;
            if (UAT(object, 0x1fc, u32) & 0x80) {
                if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xfc, u32) & 0x80000) {
                    Hint_SetComplete(g_unk00936974);
                } else if (UAT(UAT(target, 0x54, char *), 0x4, u32) & 0x40000000) {
                    Hint_SetComplete(g_unk00936970);
                } else {
                    Hint_SetComplete(g_unk00936968);
                }
            }
            if (UAT(WORLD, 0x47cc, void *) != 0 &&
                (UAT(UAT(UAT(UAT(object, 0x994, GameObject_s *), 0x54, char *), 0x24, char *), 0xfc, u32) & 0x80000)) {
                PlaySfx("env_crane_in", &UAT(object, 0x80, nuvec_s));
            } else {
                PlayLandSfx(object_, 0, 0);
            }
            NewBuzz((nupad_s *)UAT(object, 0x1114, nupad_s **)[0], 0.1f, 0);
            TakeOverGameObject2(object, UAT(object, 0x994, GameObject_s *), 1);
            return;
        }
        f32 fraction = timer / UAT(object, 0x988, f32);
        Obj_GetSlotPos_004a5e10((Obj_004a5e10 *)target, &dest);
        UAT(object, 0x5c, nuvec_s).x = (dest.x - UAT(object, 0x94c, nuvec_s).x) * fraction + UAT(object, 0x94c, nuvec_s).x;
        UAT(object, 0x5c, nuvec_s).y = (dest.y - UAT(object, 0x94c, nuvec_s).y) * fraction + UAT(object, 0x94c, nuvec_s).y;
        UAT(object, 0x5c, nuvec_s).z = (dest.z - UAT(object, 0x94c, nuvec_s).z) * fraction + UAT(object, 0x94c, nuvec_s).z;
        f32 height = UAT(target, 0x1e0, f32);
        if ((((ActionFlags *)APIActionInfo)[UAT(object, 0x9ba, i16)].flags & 0x400) || UAT(object, 0x9ba, i16) == 0xca) {
            if (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x70, f32) > height) {
                height = UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x70, f32);
            }
        }
        UAT(object, 0x5c, nuvec_s).y += NuSinApprox_004a5160((i32)(fraction * 32768.0f)) * height;
        UAT(object, 0x58, u16) = UAT(object, 0x5a, u16) = UAT(object, 0x246, u16) =
            (u16)((1.0f - (NuSinApprox_004a5160(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) * 0.5f) *
                      RotDiff(UAT(object, 0x9b6, u16), UAT(target, 0x246, u16)) +
                  UAT(object, 0x9b6, u16));
        return;
    }

    UAT(object, 0x9d5, u8) &= 0xfe;
    if (UAT(object, 0x1140, GameObject_s *) != NULL) {
        if (UAT(object, 0x9c5, i8) != 0x3b) {
            return;
        }
        TakeOver_SetAction((char *)object, (char *)UAT(object, 0x1140, GameObject_s *));
        GameObject_s *target = UAT(object, 0x1140, GameObject_s *);
        if (UAT(target, 0x9c5, u8) == 0x2a || !((g_unk00938254 != 0 && (UAT(UAT(target, 0x1114, char *), 0x8, u32) & g_unk00933128)) ||
                                                (g_unk00938254 == 0 && (UAT(UAT(target, 0x1114, char *), 0x8, u32) & GAMEPAD_TAG)))) {
            FUN_004a5e90((Obj_004a5e90 *)object, 0);
            UAT(object, 0x1220, f32) = g_unk00938250;
            return;
        }
        if (TagHasEntry((struct TagObj *)object) == 0 && TagHasEntry((struct TagObj *)target) == 0) {
            ReleaseTakeOver(object_, 1);
            if (UAT(object, 0x1fc, u32) & 0x80) {
                Hint_SetComplete(g_unk0093696c);
            }
            return;
        }
        if (g_unk00938254 == 0) {
            UAT(object, 0x9d5, u8) |= 4;
            UAT(target, 0x9d5, u8) |= 4;
        }
        return;
    }

    if (UAT(object, 0x1220, f32) >= 0.0f) {
        UAT(object, 0x1220, f32) -= FRAMETIME;
        return;
    }
    if (MiniCutCam != 0 || !(UAT(object, 0x1fc, u32) & 0x80) || UAT(object, 0x257, u8) != 0 || !(UAT(object, 0x1220, f32) <= 0.0f) ||
        UAT(object, 0x9c5, i8) == 0x2b) {
        return;
    }
    i32 special;
    if (Unk_00631a40(object) != 0 && UAT(object, 0x1240, f32) > 0.0f && ObjLandReady(object) != 0) {
        special = 1;
    } else if (UAT(object, 0x9c5, i8) == 0x4b) {
        special = 1;
    } else {
        special = 0;
    }
    if (special == 0 && UAT(object, 0x9c5, i8) != -1 &&
        (UAT(object, 0x9c5, i8) != 0 || UAT(object, 0x9c8, i8) == 3 || UAT(object, 0x9c8, i8) == 4)) {
        return;
    }
    f32 nearest_distance = 9.0f;
    GameObject_s *nearest = NULL;
    if (UAT(object, 0x24d, u8) == 0 && special == 0) {
        return;
    }
    GameObject_s *candidate = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if (!(UAT(candidate, 0x1fc, u32) & 1) || !(UAT(candidate, 0x1fc, u32) & 0x1000) || UAT(candidate, 0x257, u8) != 0 ||
            UAT(candidate, 0x24c, i8) != -1 || (CInfo[UAT(candidate, 0x9c5, i8)].flags & 0x8000) ||
            UAT(candidate, 0x1140, GameObject_s *) != NULL || !(UAT(UAT(UAT(candidate, 0x54, char *), 0x24, char *), 0xf0, u32) & 0x40) ||
            ((UAT(UAT(candidate, 0x54, char *), 0x4, u32) & 0x40000000) &&
             (UAT(candidate, 0x9c5, i8) == 0x17 || UAT(candidate, 0x9c5, i8) == 0x3e)) ||
            (UAT(candidate, 0x9d5, u8) & 2) || !Grabber_IsActiveGrabber(candidate)) {
            continue;
        }
        if (UAT(candidate, 0x150c, i16) == g_unk00908ad0 || UAT(candidate, 0x150c, i16) == g_unk00908a64 ||
            UAT(candidate, 0x150c, i16) == g_unk00908a74 || UAT(candidate, 0x150c, i16) == g_unk00908a6c ||
            UAT(candidate, 0x150c, i16) == g_unk00908aa0 || UAT(candidate, 0x150c, i16) == g_unk00908adc) {
            if (UAT(object, 0x17c, f32) > UAT(candidate, 0x188, f32) + 0.5) {
                continue;
            }
            if (UAT(object, 0x188, f32) < UAT(candidate, 0x17c, f32) - 0.5) {
                continue;
            }
        } else {
            if (UAT(object, 0x17c, f32) > UAT(candidate, 0x188, f32) || UAT(object, 0x188, f32) < UAT(candidate, 0x17c, f32)) {
                continue;
            }
        }
        f32 range;
        if (UAT(candidate, 0x150c, i16) == g_unk00908ad0 || UAT(candidate, 0x150c, i16) == g_unk00908a64 ||
            UAT(candidate, 0x150c, i16) == g_unk00908a74 || UAT(candidate, 0x150c, i16) == g_unk00908a6c ||
            UAT(candidate, 0x150c, i16) == g_unk00908aa0 || UAT(candidate, 0x150c, i16) == g_unk00908adc) {
            range = UAT(candidate, 0x1dc, f32) * 2.0 + UAT(object, 0x1dc, f32) * 2.0;
        } else {
            range = UAT(candidate, 0x1dc, f32) * 2.0f + UAT(object, 0x1dc, f32);
        }
        dest.x = UAT(candidate, 0x80, nuvec_s).x - UAT(object, 0x80, nuvec_s).x;
        dest.z = UAT(candidate, 0x80, nuvec_s).z - UAT(object, 0x80, nuvec_s).z;
        if (UAT(object, 0x13c8, nuvec_s).x * dest.x + UAT(object, 0x13c8, nuvec_s).z * dest.z > 0.0) {
            f32 distance = dest.x * dest.x + dest.z * dest.z;
            range *= range;
            if (distance < range) {
                if (UAT(UAT(UAT(candidate, 0x54, char *), 0x24, char *), 0xfc, u32) & 0x20000) {
                    if ((UAT(object, 0x1fc, u32) & 0x80) && !(g_unk009bc550 & 8)) {
                        g_unk009bc550 |= 8;
                    }
                    if (!(PlayerItems_GetAllCarriedItemFlags(object) & 0x40)) {
                        continue;
                    }
                }
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = candidate;
                }
            }
        }
    }
    if (nearest != NULL) {
        if (tag_pressed == 0) {
            UAT(object, 0x9d5, u8) |= 1;
            if (UAT(object, 0x1fc, u32) & 0x80) {
                UAT(nearest, 0x128c, u32) |= 1;
            }
        } else {
            TakeOver2GetIn(object, nearest);
        }
    }
}

void Unk_005f8400(HINT *hint);
HINT *Hint_FindHint(i32 id);
u32 Unk_GetByte16_005f7f30(const u8 *hint);
extern i32 g_unk009c3080;
extern i32 VehicleArea;
extern i32 StartupGameFlag0;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;
extern GameObject_s *player2;
extern GameObject_s *Obj;
extern i32 g_unk00936968;
extern i32 g_unk0093696c;
extern i32 g_unk00936970;
extern i32 g_unk00936974;
extern i32 g_unk00936978;
extern i32 g_unk009369d8;
extern i32 g_unk009369dc;

struct Unk004a7140Stats {
    u8 unknown_00[0xfc];
    u32 flags_fc; // 0xfc
};

struct Unk004a7140Character {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
    u8 unknown_08[0x24 - 8];
    Unk004a7140Stats *stats; // 0x24
};

// from lb1 batman/gameobjects_unk.cpp
i32 FUN_004a7140(HINT *hint) {
    if (*(i16 *)hint == -1) {
        return 0;
    }
    if ((WORLD->area != NULL && (*(u8 *)&WORLD->area->flags & 0x40) != 0) ||
        (WORLD->current_level != NULL && (WORLD->current_level->flags & 0x400) != 0)) {
        return 0;
    }
    i32 id = *(i16 *)hint;
    if (id == g_unk009369d8) {
        if (StartupGameFlag0 == 0) {
            return 0;
        }
        if (g_unk009c3080 != 0) {
            Unk_005f8400(hint);
            return 0;
        }
        if (VehicleArea != 0) {
            return 0;
        }
        if (WORLD->area != NULL && (*(u8 *)&WORLD->area->flags & 0x40) != 0) {
            return 0;
        }
        if (player != NULL && (player->flags1fc & 0x80) != 0 && player->p1158 != NULL) {
            return 0;
        }
        if (player2 != NULL && (player2->flags1fc & 0x80) != 0 && player2->p1158 != NULL) {
            return 0;
        }
        i32 active = 0;
        i32 count = 0;
        for (i32 i = 0; i < 2; i++) {
            if (Player[i] != NULL) {
                ++count;
                if ((Player[i]->flags1fc & 0x1000) != 0 && (Player[i]->flags1fc & 0x80) != 0) {
                    ++active;
                }
            }
        }
        if (count == 2 && active == count) {
            return 0;
        }
        if ((player != NULL && player->p1158 == NULL) || (player2 != NULL && player2->p1158 == NULL)) {
            return 1;
        }
    } else if (id == g_unk009369dc) {
        if (StartupGameFlag0 != 0) {
            HINT *other = Hint_FindHint(g_unk009369d8);
            if (g_unk009c3080 == 2) {
                Unk_005f8400(hint);
                return 0;
            }
            if (g_unk009c3080 != 1) {
                return 0;
            }
            if (other != NULL && Unk_GetByte16_005f7f30((const u8 *)other) == 0) {
                return 0;
            }
            if (VehicleArea != 0) {
                return 0;
            }
            if (WORLD->area != NULL && (*(u8 *)&WORLD->area->flags & 0x40) != 0) {
                return 0;
            }
            if ((player != NULL && player->p1158 == NULL) || (player2 != NULL && player2->p1158 == NULL)) {
                return 1;
            }
        } else if (g_unk009c3080 > 1) {
            g_unk009c3080 = 1;
        }
    } else if (id == g_unk0093696c) {
        if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 && Player[0]->p1158 != NULL) ||
            (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 && Player[1]->p1158 != NULL)) {
            return 1;
        }
    } else if (id == g_unk00936968 || id == g_unk00936970 || id == g_unk00936974) {
        GameObject_s *obj = Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj++) {
            if ((obj->flags1fc & 1) == 0 || (obj->flags1fc & 0x1000) == 0 || obj->b257 != 0 || ((*(u8 *)&obj->flags1310) & 1) == 0) {
                continue;
            }
            if ((((Unk004a7140Character *)obj->p54)->stats->flags_fc & 0x80000) != 0) {
                if (id == g_unk00936974) {
                    return 1;
                }
            } else if ((((Unk004a7140Character *)obj->p54)->model_flags & 0x40000000) != 0) {
                if (id == g_unk00936970) {
                    return 1;
                }
            } else if (id == g_unk00936968) {
                return 1;
            }
        }
    } else if (id == g_unk00936978) {
        if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
             (((Unk004a7140Character *)Player[0]->p54)->stats->flags_fc & 0x80000) != 0) ||
            (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 &&
             (((Unk004a7140Character *)Player[1]->p54)->stats->flags_fc & 0x80000) != 0)) {
            return 1;
        }
    }
    return 0;
}

int FUN_0063d4c0(void *unused, GameObject_s *obj);
extern CHARCONTEXTINFO *CInfo;
extern i32 VehicleArea;
extern "C" u32 GAMEPAD_TAG;
extern i32 g_unk00ace8f0;
extern f32 TOGGLEHOLDTIME;
extern i32 g_unk00938244;
char *Tag_FindGameObject_TRANSFER(GameObject_s *me);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
char *Tag_FindGameObject_HUBTOGGLE(GameObject_s *src);
i32 Tag_FindGameObject_TOGGLE(GameObject_s *obj);
i32 GetUnk00ad1090();
extern f32 g_unk009c308c;
extern GameObject_s *g_unk009c3084;
extern GameObject_s *g_unk009c3088;
extern i32 g_unk009c3090;
extern f32 g_unk0093824c;
void GameCam_Reset(GAMECAMERA_s *cam_);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void FUN_0060de50(GameObject_s *s, GameObject_s *p);
void Tag_SetDone(GameObject_s *obj);
extern void (*g_unk00ad1094)(GameObject_s *obj);

// from lb1 batman/gameobjects_unk.cpp
void Tag_Check(GameObject_s *object) {
    GameObject_s *from = NULL;
    GameObject_s *to = NULL;
    i32 result = 0;

    if (FUN_0063d4c0(WORLD, object) != 0) {
        return;
    }
    if (UAT(object, 0x9c5, i8) == 0x72) {
        return;
    }
    if (Customiser_GetSlotState_005f2af0(0) == 2) {
        return;
    }
    if (Customiser_GetSlotState_005f2af0(1) == 2) {
        return;
    }
    if (Arcade != 0 || (UAT(object, 0x9d5, u8) & 1) != 0 || UAT(object, 0x9c5, i8) == 0x51) {
        if ((UAT(object, 0x9d5, u8) & 1) != 0 || UAT(object, 0x9c5, i8) == 0x51) {
            UAT(object, 0x11c8, f32) = 0.0f;
        }
        UAT(object, 0x1374, u32) &= ~0x600000;
        UAT(object, 0x1364, f32) = 0.0f;
        UAT(object, 0x1368, f32) = 0.0f;
        if (Arcade == 0) {
            return;
        }
    }
    if (UAT(object, 0x24c, i8) == -1) {
        return;
    }

    if ((UAT(object, 0x9d5, u8) & 4) == 0) {
        UAT(object, 0x9d4, i8) = -1;
        u32 flags = UAT(object, 0x1fc, u32);
        if ((flags & 0x80) != 0 && UAT(object, 0x257, u8) == 0 && (CInfo[UAT(object, 0x9c5, i8)].flags & 0x800) == 0 &&
            (flags & 0x100) == 0 && UAT(object, 0x9d0, f32) <= 0.0f) {
            if (VehicleArea != 0 && VehicleArea != 0) {
                if ((UAT(UAT(object, 0x1114, char *), 0x8, u32) & GAMEPAD_TAG) != 0) {
                    UAT(object, 0x11c8, f32) = 2.0f;
                }
            } else if ((UAT(UAT(object, 0x1114, char *), 0x8, u32) & GAMEPAD_TAG) != 0) {
                if (g_unk00ace8f0 != 0) {
                    UAT(object, 0x11c8, f32) = 2.0f;
                    UAT(object, 0x11f4, f32) = TOGGLEHOLDTIME;
                } else if (Arcade == 0 && g_unk00938244 == 3 && StartupGameFlag0 == 0) {
                    if (UAT(object, 0x9c5, i8) == -1 || UAT(object, 0x9c5, i8) == 0x17 || (CInfo[UAT(object, 0x9c5, i8)].flags & 4) != 0 ||
                        (CInfo[UAT(object, 0x9c5, i8)].flags & 0x1000000000ULL) != 0) {
                        from = object;
                        to = (GameObject_s *)Tag_FindGameObject_TRANSFER(object);
                        if (to != NULL) {
                            if (InCollectList_Index(UAT(to, 0x150c, i16), NULL, 0) == -1) {
                                GameAudio_PlaySfx(0x2a, &UAT(object, 0x80, nuvec_s), 0, 0);
                                NewRumble(*UAT(object, 0x1114, nupad_s **), 0.5f, 0);
                                if (AIScriptSetBaseScriptStateByName(&UAT(to, 0x290, AISCRIPTPROCESS_s), "MapRunAway")) {
                                    AIScriptProcess(UAT(WORLD, 0x2bc4, AISYS_s *), to, &UAT(to, 0x290, AISCRIPTPROCESS_s),
                                                    &UAT(to, 0x290, AISCRIPTPROCESS_s), FRAMETIME);
                                }
                                from = NULL;
                            }
                        }
                    }
                } else if ((UAT(object, 0x137c, u32) & 0x200) != 0) {
                    ReleaseTakeOver(object, 1);
                } else if (Arcade == 0) {
                    if (g_unk00938244 != 2) {
                        if (UAT(object, 0x9c5, i8) == -1 || UAT(object, 0x9c5, i8) == 0x17 ||
                            (CInfo[UAT(object, 0x9c5, i8)].flags & 4) != 0 ||
                            (CInfo[UAT(object, 0x9c5, i8)].flags & 0x1000000000ULL) != 0) {
                            if (g_unk00938244 == 1) {
                                to = (GameObject_s *)Tag_FindGameObject_TRANSFER(object);
                                if (to != NULL && UAT(to, 0x24c, i8) != -1) {
                                    UAT(object, 0x9d4, i8) = UAT(to, 0x24c, i8);
                                }
                            } else {
                                from = object;
                                to = (GameObject_s *)Tag_FindGameObject_HUBTOGGLE(object);
                            }
                        }
                    } else {
                        UAT(object, 0x9d4, i8) = (char)Tag_FindGameObject_TOGGLE(object);
                    }
                    if (UAT(object, 0x9d4, i8) >= 0) {
                        to = Player[UAT(object, 0x9d4, i8)];
                        from = object;
                    } else if ((GetUnk00ad1090() & 8) != 0 && to == NULL) {
                        GameAudio_PlaySfx(0x2a, &UAT(object, 0x80, nuvec_s), 0, 0);
                    }
                }

                if (from != NULL && to != NULL) {
                    if ((UAT(to, 0x1378, u32) & 0x4) != 0) {
                        TakeOver2GetIn(to, from);
                    } else if ((UAT(from, 0x1fc, u32) & 0x80) != 0 && (UAT(to, 0x1fc, u32) & 0x80) != 0) {
                        if (g_unk009c308c > 0.0f && g_unk009c3084 == from && g_unk009c3088 == to) {
                            g_unk009c3090 = 1;
                        } else {
                            g_unk009c3084 = to;
                            g_unk009c308c = g_unk0093824c;
                            g_unk009c3088 = from;
                        }
                    } else {
                        result = TagCode(from, to, 0, 0, 1);
                        if (result == 2) {
                            UAT(object, 0x9d5, u8) |= 4;
                            UAT(object, 0x9d0, f32) = g_unk00938248;
                            UAT(object, 0x9d8, GameObject_s *) = to;
                            UAT(object, 0x9d5, u8) &= ~8;
                        }
                    }
                } else if (UAT(object, 0x1140, void *) == NULL) {
                    UAT(object, 0x11c8, f32) = 2.0f;
                }
            }
        }
    } else {
        f32 time = UAT(object, 0x9d0, f32) - FRAMETIME;
        UAT(object, 0x9d0, f32) = time;
        if (time > 0.0f) {
            to = UAT(object, 0x9d8, GameObject_s *);
            from = object;
            if (to != NULL) {
                if ((UAT(object, 0x1378, u32) & 0x4) != 0) {
                    result = TakeOverStart_004a6360((char *)object, (char *)to, 0, 1);
                } else {
                    result = TagCode(object, to, (UAT(object, 0x9d5, u8) >> 3) & 1, 0, 1);
                }
            }
        }
        if (result == 0) {
            UAT(object, 0x9d5, u8) &= ~4;
        }
    }

    if (result == 1) {
        UAT(object, 0x9d5, u8) &= ~4;
        GameAudio_PlaySfx(0x29, &UAT(from, 0x80, nuvec_s), 0, 0);
        if (UAT(to, 0x254, u8) == 0 && !(NuVecDistSqr(&UAT(object, 0x5c, nuvec_s), &UAT(to, 0x5c, nuvec_s), NULL) < 25.0) &&
            (GetUnk00ad1090() & 4) == 0) {
            GameCam_Reset((GAMECAMERA_s *)GameCam);
        } else {
            GameCam_Blend((GAMECAMERA_s *)GameCam, 0.75f, 0.0f, 1);
        }
        RememberPlayerIDs(0, Player[0] != NULL ? UAT(Player[0], 0x150c, i16) : -1, Player[1] != NULL ? UAT(Player[1], 0x150c, i16) : -1);
        FUN_0060de50(from, to);
        Tag_SetDone(to);
        if ((UAT(from, 0x24c, i8) == 0 || UAT(from, 0x24c, i8) == 1) && (UAT(to, 0x24c, i8) == 0 || UAT(to, 0x24c, i8) == 1)) {
            ResetTimer(&JoinInTimer, 0.0f);
        }
    }

    if (g_unk00ad1094 != NULL) {
        g_unk00ad1094(object);
    }
}

extern i32 g_unk00960dd4;
extern i32 g_unk00960dd0;
extern i32 g_unk00960dc8;

struct World004a4b70 {
    u8 gap0[0x12c - 0x0];
    void *current_level;
    u8 gap130[0x47cc - 0x130];
    i32 grabber;
};

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, nuvec_s *out);

struct ActInfo004a67e0 {
    u32 f0;
    u32 flags; // 0x04
};
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 g_unk00965498;
extern u32 g_unk0095f728;
extern u32 g_unk0095f734;

struct Obj_004a4040 {
    u8 gap0[0x58 - 0x0];
    i16 s58;
    i16 s5a;
    nuvec_s v5c;
    u8 pad68[0xb8 - 0x68];
    char mtx[0x244 - 0xb8];
    i16 s244;
    i16 s246;
    i16 s248;
    u8 pad24a[0x1140 - 0x24a];
    Obj_004a3fc0 *p1140;
};

void FUN_004a4040(nuvec_s *v, Obj_004a4040 *o);
extern f32 g_unk00965494;
struct TagObj;
i32 TagHasEntry(TagObj *obj);
extern i32 g_unk00960dcc;
extern i32 MiniCutCam;
i32 Unk_0065c4c0(char *obj);
i32 ObjLandReady(GameObject_s *obj);
i32 TurnOnCraneDirtyHack();
extern CHARCONTEXTINFO *CInfo;
i32 Grabber_IsActiveGrabber(GameObject_s *object);
typedef struct FLIGHTOBJ_s FLIGHTOBJ;
i32 CraneDirtyHackCheck(FLIGHTOBJ *obj, FLIGHTOBJ *other);
extern i32 g_unk009ca868;
extern u16 id_WATER_CANNON;

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cc0(void) {
}

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cd0(i32 a, i32 b) {
}
