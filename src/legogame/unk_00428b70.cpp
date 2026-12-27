// legogame/unk_00428b70.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/nu2api/nu3d/nucamera.h"
extern "C" NUCAMERA CameraMtx;
extern "C" i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;

extern "C" void NuCameraSet(void *cam);

extern "C" void DrawGameObjectsDraw(i32 a);

void DrawGameObjects() {
    const f32 saved_far_clip = CameraMtx.far_clip_override;
    CameraMtx.far_clip_override = VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
    if (CameraMtx.far_clip_override > saved_far_clip) {
        CameraMtx.far_clip_override = saved_far_clip;
    }
    NuCameraSet(&CameraMtx);
    DrawGameObjectsDraw(0);
    CameraMtx.far_clip_override = saved_far_clip;
    NuCameraSet(&CameraMtx);
}
struct GameObject_s;
struct AISYS_s;

struct Unk0042Area {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk0042World {
    char pad0[0x12c];
    void *level;       // 0x12c
    Unk0042Area *area; // 0x130
    char pad134[4];
    void *debris; // 0x138
    char pad13c[0x2af4 - 0x13c];
    void *rtl_set; // 0x2af4
    char p9c45e4[0x2bf8 - 0x2af8];
    AISYS_s *ai_sys; // 0x2bf8
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
#define WORLD ((Unk0042World *)WORLD)

struct CharSysModelData {
    char pad0[4];
    u32 model_flags;
    char pad8[0x24 - 8];
    char *game; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharSysSpawnView {
    char pad0[0x1c];
    i16 *char_map;
    CharSysModelData *char_data;
};

extern "C" CharSysSpawnView *apicharsys;

GameObject_s *AddGameObject();

void InitCreature(GameObject_s *obj, u32 idx, void *arg);

struct Unklb1x_42d_220Torpedo {
    u8 count;
};

struct Unklb1x_42d_220Score {
    i32 coins;
    i32 pad4;
    u16 last_coin; // 8
    char padA[0x10 - 0xa];
};

struct Unklb1x_42d_220Obj {
    char pad0[0x230];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    char pad240[0x24c - 0x240];
    i8 player_index; // 0x24c
    char pad24d[0x259 - 0x24d];
    u8 object_id; // 0x259
    char pad25a[0x270 - 0x25a];
    i32 awareness;      // 0x270
    i32 seen_opponents; // 0x274
    char pad278[0x364 - 0x278];
    void *nearest_opponent; // 0x364
    char pad368[4];
    void *pending_nearest_opponent; // 0x36c
    f32 pending_nearest_metric;     // 0x370
    void *opponent;                 // 0x374
    char pad378[4];
    void *pending_opponent;      // 0x37c
    f32 pending_opponent_metric; // 0x380
    char pad384[0x420 - 0x384];
    f32 antinode_timer; // 0x420
    char pad424[0x480 - 0x424];
    u32 ai_flags; // 0x480
    char pad484[0xb88 - 0x484];
    Unklb1x_42d_220Score *score; // 0xb88
    void *fb8c;
    char padb90[4];
    void *fb94;
    char padb98[0x1130 - 0xb98];
    void *batarang; // 0x1130
    char pad1134[0x1144 - 0x1134];
    i32 suit;                        // 0x1144
    void *sock_pos;                  // 0x1148
    Unklb1x_42d_220Torpedo *torpedo; // 0x114c
    char pad1150[0x1278 - 0x1150];
    f32 powerup_time; // 0x1278
    char plb1x_ad1_27c[0x130c - 0x127c];
    u32 : 19;
    u32 weapon_out : 1; // 0x130c bit 19
    u32 : 12;
    char pad1310[0x134c - 0x1310];
    char *items; // 0x134c
    char pad1350[0x13c8 - 0x1350];
    void *ai_opponent;   // 0x13c8
    void *last_attacker; // 0x13cc
    void *f13d0;
    void *f13d4;
    void *f13d8;
    f32 alert_timer; // 0x13dc
    char pad13e0[4];
    f32 timer_13e4; // 0x13e4
    char pad13e8[0x140c - 0x13e8];
    u32 portal_flags; // 0x140c
    char pad1410[4];
    u32 flags1414;
    char pad1418[0x1574 - 0x1418];
    i32 attract_count; // 0x1574
    char pad1578[0x1580 - 0x1578];
    u32 flags1580;
    char pad1584[0x15ac - 0x1584];
    u16 helmet; // 0x15ac
    char pad15ae[0x15b0 - 0x15ae];
    i16 id; // 0x15b0
    char pad15b2[0x15c6 - 0x15b2];
    i8 max_hitpoints; // 0x15c6
    u8 hitpoints;     // 0x15c7
    char pad15c8[0x15e8 - 0x15c8];
    void *f15e8;
    void *f15ec;
};
struct Unk429e20;
extern Unk429e20 *Player[8];
#define PLAYER(i) (((Unklb1x_42d_220Obj **)Player)[i])

struct CharSys_428e90 {
    u8 pad00[0x1c];
    i16 *model_ids; // 0x1c
};

// from saga-pc legogame/creature.cpp
GameObject_s *AddCreature(i32 id, void *parameter) {
    GameObject_s *object;
    if ((u32)id > 0x153 || ((CharSys_428e90 *)apicharsys)->model_ids[id] == -1) {
        return 0;
    }
    object = AddGameObject();
    if (object == 0) {
        return 0;
    }
    InitCreature(object, id, parameter);
    return object;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004298f0(f32 *v, f32 a, i32 i) {
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

struct Unk42de40Flags {
    int pad0;
    unsigned int flags;
};

struct Unk429e20 {
    char pad0[0x54];
    Unk42de40Flags *fl;
    char pad58[4];
    nuvec_s pos;
    f32 f68;
    f32 f6c;
    char pad70[0x24d - 0x70];
    char f24d;
    char pad24e[0x98c - 0x24e];
    f32 timer;
    char pad990[8];
    f32 limit;
    char pad99c[0x9db - 0x99c];
    unsigned char type;
};

struct Unk42def0Fl {
    char pad0[0xbc];
    f32 f_bc;
};

struct Unklb1x_42d_ef0Mid {
    char pad0[0x24];
    Unk42def0Fl *p24;
};

#include "lb1/gameapi/gamepads_unk.h"

struct Unklb1x_42e_500Obj {
    char pad0[0x54];
    Unklb1x_42d_ef0Mid *f54;
    char pad1[0x80 - 0x58];
    nuvec_s pos80;
    char pad2[0x1fc - 0x8c];

    union {
        u32 flags1fc;
        u8 b1fc;

        struct {
            u32 : 7;
            u32 active : 1;
        };
    };

    char pad3[0x24d - 0x200];
    u8 f24d;
    char pad4[0x254 - 0x24e];
    u8 f254;
    char pad5[0x257 - 0x255];
    u8 f257;
    char pad6[0x9db - 0x258];
    u8 context;
    char pad7[0x9ed - 0x9dc];
    u8 tag_flags;
    char pad8[0x10f0 - 0x9ee];
    f32 screen_x; // 0x10f0
    f32 screen_y;
    f32 screen_z;
    char pad9[0x120c - 0x10fc];
    f32 f120c;
    char pad10[0x1234 - 0x1210];
    f32 f1234;
    f32 keep_time; // 0x1238
    char pad11[0x131c - 0x123c];
    u8 f131c;
    char pad12[0x13fc - 0x131d];
    f32 f13fc;
    f32 f1400;
    char pad13[0x140c - 0x1404];
    u32 flags140c;
    u32 flags1410;
};

#define PLAYERS ((Unklb1x_42e_500Obj **)Player)
#define ON_SCREEN(o)                                                                                                                       \
    ((o)->screen_x > -0.8500000238418579 && (o)->screen_x < 0.8500000238418579 && (o)->screen_y > -0.8500000238418579 &&                   \
     (o)->screen_y < 0.8500000238418579)
#define OFF_SCREEN(o) ((o)->screen_x < -1.0f || (o)->screen_x > 1.0f || (o)->screen_y < -1.0f || (o)->screen_y > 1.0f)

struct CHEAT_s;

struct CHEAT_s;
