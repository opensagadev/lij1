// legogame/unk_004298f0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/nu2api/nu3d/nucamera.h"
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUCAMERA CameraMtx;
// GLOBAL: LEGOINDY 0x00acc6cc
extern i32 VehicleArea;
// GLOBAL: LEGOINDY 0x009086e8
extern f32 DrawGameObjectsVehicleFarClip;
// GLOBAL: LEGOINDY 0x009086e4
extern f32 DrawGameObjectsFarClip;

extern "C" void NuCameraSet(void *cam);

extern "C" void DrawGameObjectsDraw(i32 a);

// FUNCTION: LEGOINDY 0x00428b70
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
struct MISSIONSYS_s;

struct Unk0042Char24 {
    char pad0[0xb0];
    f32 run_speed; // 0xb0
};

struct Unk0042Char {
    char pad0[0x24];
    Unk0042Char24 *game; // 0x24
};

struct Unk0042Obj {
    char pad0[0x54];
    Unk0042Char *character; // 0x54
    u16 f58;
    u16 f5a;
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    char pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position; // 0x1b4
    char pad1c0[0x1cc - 0x1c0];
    nuvec_s respawn_position; // 0x1cc
    f32 respawn_timer;        // 0x1d8
    char pad1dc[0x1e0 - 0x1dc];
    f32 radius; // 0x1e0
    char pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    char pad200[0x246 - 0x200];
    u16 angle; // 0x246
    char pad248[0x254 - 0x248];
    u8 draw_result; // 0x254
    char pad255[0x334 - 0x255];
    i32 area334;
    i32 locator338;
    char pad33c[0x344 - 0x33c];
    u8 area; // 0x344
    char pad345[0x3c8 - 0x345];
    u8 creature_index; // 0x3c8
    char pad3c9[0x444 - 0x3c9];
    i32 creature_set; // 0x444
    char pad448[0x9db - 0x448];
    i8 context; // 0x9db
    char pad9dc[0x9ed - 0x9dc];
    u8 tag_flags; // 0x9ed
    char pad9ee[0x1158 - 0x9ee];
    void *takeover; // 0x1158
    char plb1x_ad1_15c[0x128c - 0x115c];
    nuvec_s reset_velocity; // 0x128c
    char pad1298[0x1580 - 0x1298];
    u32 flags1580;
    char pad1584[0x15b0 - 0x1584];
    u16 f15b0;
    char pad15b2[0x1608 - 0x15b2];
    nuvec_s ai_update_position; // 0x1608
};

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
extern nuvec_s v000;
extern nuvec_s plr_lastpos;
extern i32 FreePlay;
extern void *g_unklb1x009ca890;
extern u16 g_unklb1x009364f8;
struct MISSIONDATA_s;

MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
struct AISCRIPTPROCESS_s;

i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);

void ResetAICreature(GameObject_s *obj, AISYS_s *sys);
struct ANIMPACKET_s;

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

void AISysGetCharacterPathPos(AISYS_s *system, void *object, void *packet, i32 checks, i32 ground);

void InitSurfaceInfo(GameObject_s *obj);

i32 SetObjOnSurface(GameObject_s *o, i32 mode);
struct LgoObj;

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

extern CharSysSpawnView *apicharsys;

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

struct Unklb1x_42d_220Progress {
    i32 coins;
    u16 helmet;        // 4
    u8 active;         // 6
    u8 weapon_out;     // 7
    u8 hitpoints;      // 8
    f32 powerup_time;  // 0xc
    i32 attract_count; // 0x10
};

struct Unklb1x_42d_220Story {
    u16 model_id;
    u16 pad;
};

extern "C" void *memset(void *dst, int c, unsigned int n);
extern i32 netclient;
struct Unk429e20;
// GLOBAL: LEGOINDY 0x00aae1f0
extern Unk429e20 *Player[8];
#define PLAYER(i) (((Unklb1x_42d_220Obj **)Player)[i])
extern Unklb1x_42d_220Progress PlayerProgress[];
extern i32 PLAYERCOUNT;
extern i32 UsePlayerList;
extern i16 PlayerList[8];
extern i16 Area_PlayerIDList[];
extern i32 LevelChangesInArea;
extern Unklb1x_42d_220Story Area_StoryModelList[];
extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
extern char g_unklb1x00ab37a0[][0x38];
extern char g_unklb1x009be678[][0x190];
extern i32 g_unklb1x009c5880[8];
extern u8 g_unk009c5e68[8];
extern Unklb1x_42d_220Score g_unklb1x009c594c[];
extern u16 g_unklb1x009631f0;
extern char g_unklb1x009c62d8[][0x630];
extern char g_unklb1x009bf2f8[][0x840];
extern char *g_unklb1x00965a14;

i32 InitCreature(char *object, i32 id, i32 parameter);

void FUN_lb1x004b8eb0(GameObject_s *go);

void FUN_lb1x004d9290(GameObject_s *o);

struct TORPEDOPACKET *GetTorpedoPacket(void);

i32 GetMaxHitPoints(GameObject_s *obj);

void SetHitPoints(GameObject_s *obj, i32 hp);

void RememberPlayerIDs(i32 a, i32 b, i32 c);

extern "C" void SetPlayerControl(void *obj, i32 on);

struct AICREATURE_s {
    char pad0[0x50];
    i16 type; // 0x50
    char pad52[2];
    u8 count;        // 0x54
    u8 count_across; // 0x55
    u8 area;         // 0x56
    u8 pad57;
    u32 active_mask; // 0x58
    f32 x_spacing;   // 0x5c
    f32 z_spacing;   // 0x60
    char pad64[0x78 - 0x64];
    i32 locator;         // 0x78
    i32 respawn_locator; // 0x7c
    i32 set;             // 0x80
    char pad84[0x90 - 0x84];
    f32 start_stagger; // 0x90
    char pad94[0xa8 - 0x94];
};

struct Unk0042AiSys {
    char pad0[0x220];
    i32 creature_count;      // 0x220
    AICREATURE_s *creatures; // 0x224
    char pad228[0x1692 - 0x228];
    i16 reset_flags; // 0x1692
};

extern i32 g_unklb1x009cac1c;
struct Slot0067e640;
struct AIGROUP;
struct APIOBJECT;

Slot0067e640 *FUN_0067e640(char *obj, i32 type, f32 a, f32 b, f32 c);

void AddToAIGroup(AIGROUP *group, APIOBJECT *object);

struct CharSys_428e90 {
    u8 pad00[0x1c];
    i16 *model_ids; // 0x1c
};

// from saga-pc legogame/creature.cpp
// FUNCTION: LEGOINDY 0x00428e90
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

// FUNCTION: LEGOINDY 0x004298f0
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOINDY 0x004299b0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOINDY 0x004299d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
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

extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00aae1f0
extern Unk429e20 *Player[8];
extern Unk429e20 *g_unk00aae1f4;

struct Unk42ddb0Fl {
    u32 f0;
    u32 f4;
};

struct Unklb1x_42d_db0 {
    u32 f0;
    u32 f4;
    u32 f8;
    char pad0[0x54 - 0xc];
    Unk42ddb0Fl *f54;
    char pad1[0x98c - 0x58];
    f32 f98c;
    char pad2[0x998 - 0x990];
    f32 f998;
    char pad3[0x9d0 - 0x99c];
    u16 f9d0;
    char pad4[0x9db - 0x9d2];
    u8 f9db;
};

i32 CurrentAnim(ANIMPACKET_s *packet);

struct Unk_lb1x0042dda0_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

// (takes the object in eax, as called by 0x42e500)
// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void FUN_lb1x0042ddb0(Unklb1x_42d_db0 *o) {
    Unk42ddb0Fl *fl = o->f54;
    o->f9db = 0x23;
    if (fl->f4 & 0x2000) {
        o->f9d0 = 1;
    } else {
        o->f9d0 = 5;
    }
    o->f98c = 0.0f;
    o->f998 = 0.5f;
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_lb1x0042de00(Unklb1x_42d_db0 *o) {
    o->f9db = 0x24;
    i32 anim = CurrentAnim((ANIMPACKET_s *)&o->f8);
    o->f98c = 0.0f;
    o->f998 = 0.5f;
    o->f9d0 = (u16)anim;
}

struct Unklb1x_42e_480 {
    char pad0[0x98c];
    f32 a;
    char pad1[0x998 - 0x990];
    f32 b;
    char pad2[0x9db - 0x99c];
    char kind;
};

struct Unk42def0Fl {
    char pad0[0xbc];
    f32 f_bc;
};

struct Unklb1x_42d_ef0Mid {
    char pad0[0x24];
    Unk42def0Fl *p24;
};

struct Unk42def0B {
    char pad0[0x54];
    Unklb1x_42d_ef0Mid *f54;
    char pad1[0x9db - 0x58];
    u8 f9db;
};

struct Unk42def0A {
    char pad0[0x1fc];
    u32 f1fc;
};

struct Unk42def0C {
    char pad0[0x24d];
    u8 f24d;
    char pad1[0x9ed - 0x24e];
    u8 f9ed;
    char pad2[0x131c - 0x9ee];
    u8 f131c;
    char pad3[0x140c - 0x131d];
    u32 f140c;
};

// from saga-pc legogame/dropinout.cpp
// FUNCTION: LEGOINDY 0x00429ad0
i32 GetNumLocalPlayers(void) {
    i32 count = 0;
    if (Player[0] != 0 && (((Unk42def0A *)Player[0])->f1fc & 0x80)) {
        count = 1;
    }
    if (Player[1] != 0 && (((Unk42def0A *)Player[1])->f1fc & 0x80)) {
        count++;
    }
    return count < 0 ? 0 : count;
}

struct CHARCONTEXTINFO {
    char pad0[8];
    u64 flags; // 0x08
};

#include "lb1/gameapi/gamepads_unk.h"

struct Unklb1x_42e_280Slot {
    u8 b0;
    u8 pad[19];
};

struct Unklb1x_42e_280Obj {
    char pad0[0x54];
    void *f54;
    char pad1[0x80 - 0x58];
    nuvec_s pos80;
    char pad2[0x257 - 0x8c];
    u8 f257;
    char pad3[0x9db - 0x258];
    u8 f9db;
    char pad4[0x112c - 0x9dc];
    GAMEPAD_s *f112c;
    char pad5[0x1278 - 0x1130];
    f32 f1278;
    char pad6[0x1304 - 0x127c];
    i16 f1304;
    i16 f1306;
    i16 f1308;
    char pad7[0x15c6 - 0x130a];
    u8 f15c6;
    u8 f15c7;
};

extern "C" void SetPlayerControl(void *obj, i32 on);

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

struct Unk42def0Fl148 {
    char pad0[0x148];
    u32 flags148;
};

#define PLAYERS ((Unklb1x_42e_500Obj **)Player)
#define ON_SCREEN(o)                                                                                                                       \
    ((o)->screen_x > -0.8500000238418579 && (o)->screen_x < 0.8500000238418579 && (o)->screen_y > -0.8500000238418579 &&                   \
     (o)->screen_y < 0.8500000238418579)
#define OFF_SCREEN(o) ((o)->screen_x < -1.0f || (o)->screen_x > 1.0f || (o)->screen_y < -1.0f || (o)->screen_y > 1.0f)

struct ADAPTIVEDIFFICULTY {
    i32 level;
    f32 accumulator;
    f32 time_elapsed;
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;

// FUNCTION: LEGOINDY 0x0042c6d0
void AdaptiveDifficultyReset(void) {
    memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
    adaptivedifficulty.level = 0;
    adaptivedifficulty.accumulator = 0.5f;
    adaptivedifficulty.time_elapsed = 0.0f;
}

extern struct CHEAT_s;

i32 Cheat_IsOn(CHEAT_s *cheat);

extern i32 GAMEDEMO;

extern i32 BonusArea;

extern struct CHEAT_s;

extern CHEAT_s g_unk00909c28;

struct Unk431ac0Ctr {
    i32 i;
    f32 f;
    f32 g;
};

// FUNCTION: LEGOINDY 0x0042c710
f32 FUN_0042c710(Unk431ac0Ctr *c, f32 delta) {
    if (c) {
        if (Cheat_IsOn(&g_unk00909c28) && BonusArea == 0 && GAMEDEMO == 0) {
            f32 v = delta + c->f;
            c->f = v;
            if (v >= 1.0f) {
                if (c->i < 4) {
                    c->i++;
                    c->f = 0.5f;
                    c->g = 0.0f;
                }
            } else if (v <= 0.0f) {
                if (c->i > -4) {
                    c->i--;
                    c->f = 0.5f;
                    c->g = 0.0f;
                }
            }
        }
        return c->f;
    }
    return 0.0f;
}
