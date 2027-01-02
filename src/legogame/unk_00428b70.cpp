// legogame/unk_00428b70.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/nu2api/nu3d/nucamera.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/ai/aisys_unk.h"
#include "lb1/legogame/worldinfo_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" NUCAMERA CameraMtx;
extern "C" i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;

extern "C" void NuCameraSet(void *cam);

extern "C" void DrawGameObjectsDraw(i32 a);

struct Unk42a990Obj {
    u8 gap0[0x50 - 0x0];
    char *f50;
    u8 gap54[0x14ac - 0x54];
    f32 f1548;
    u8 pad14b0[0x151f - 0x14b0];
    u8 f15c3;
    u8 f1520;
    u8 pad1521[0x1524 - 0x1521];
};

struct Unk42a990CharSys {
    char pad0[0x18];
    char *f18;
    u16 *f1c;
};

struct CharSysView2 {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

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
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);

struct Unk42a990WorldPlayer {
    char padd[0xd0];
    f32 fd0;
};

struct Unk42a990World {
    char pad0[0x12c];
    Unk42a990WorldPlayer *f12c;
};

extern WORLDINFO_s *WORLD;
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection, numtx_s *auxiliary,
                           char *object, u32 flags, void *character_data);

// from lb1 legogame/unk_0041d1c0.cpp
static void FUN_00426ae0(i32 locator, numtx_s *override_matrix, Unk42a990Obj *obj, i32 ci, numtx_s *joints, i32 a4, i32 a6, i32 a7) {
    i16 model_index;
    char *model;
    numtx_s matrix;
    numtx_s reflected;
    numtx_s *reflection;
    if (override_matrix == 0 && (locator == -1 || *(i32 *)(obj->f50 + locator * 4 + 0x14) == 0)) {
        return;
    }
    model_index = ((Unk42a990CharSys *)(CharSysView2 *)apicharsys)->f1c[ci];
    if (model_index == -1) {
        return;
    }
    model = ((Unk42a990CharSys *)(CharSysView2 *)apicharsys)->f18 + model_index * 0x6c;
    if (override_matrix != 0) {
        matrix = *override_matrix;
    } else {
        matrix = joints[locator];
    }
    if (obj->f1520 != 0 && obj->f1548 != 2000000.0 &&
        MatrixReflection(&matrix, obj->f15c3, obj->f1548, ((Unk42a990World *)WORLD)->f12c->fd0, &reflected) != 0) {
        reflection = &reflected;
    } else {
        reflection = 0;
    }
    GameDrawCharacterModel((char *)model, (void *)a6, (numtx_s *)&matrix, 0, (numtx_s *)reflection, (numtx_s *)a4, 0, a7, 0);
}

void Unk_InlineUser_00426ae0(i32 locator, numtx_s *override_matrix, Unk42a990Obj *obj, i32 ci, numtx_s *joints, i32 a4, i32 a6, i32 a7) {
    FUN_00426ae0(locator, override_matrix, obj, ci, joints, a4, a6, a7);
}

typedef void (*PostAnimateFn)(char *);
void EnableShadowMapRendering(i32 enable);
i32 SetUnk00581890(i32 value);
#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

struct Unk42cbd0Locators {
    u32 unknown_0 : 4;
    u32 locators_updated : 1;
};

extern i32 drawcharactermodel_locatorsupdated;
void FUN_004273c0(void *object);
void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha, void *object);
extern f32 ForceGlowTime;
void FUN_00619160(struct SnakeObject_s *object);
void ResetShadowMapRendering(void);

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_00426c30(Unk42a990Obj *obj, i32 ci, i32 locator, numtx_s *joints, i32 a4, numtx_s *override_matrix, i32 a6) {
    FUN_00426ae0(locator, override_matrix, obj, ci, joints, a4, a6, -1);
}

void Unk_InlineUser_00426c30(Unk42a990Obj *obj, i32 ci, i32 locator, numtx_s *joints, i32 a4, numtx_s *override_matrix, i32 a6) {
    FUN_00426c30(obj, ci, locator, joints, a4, override_matrix, a6);
}

// from lb1 legogame/unk_0041d1c0.cpp
extern "C" void DrawGameObjectsDraw(i32 pass) {
    char *object;
    i32 index;
    u8 drawn;
    void *model;
    PostAnimateFn post_animate;
    EnableShadowMapRendering(0);
    SetUnk00581890(0);
    object = (char *)Obj;
    for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x15b0) {
        if ((OF(u32, object, 0x1f8) & 0x800) != 0) {
            if (OF(char *, object, 0x1140) != 0 && OF(u8, object, 0x9c5) == 0x3b) {
                OF(u8, object, 0x254) = OF(u8, OF(char *, object, 0x1140), 0x254);
            }
            continue;
        }
        model = OF(void *, object, 0x50);
        drawn = GameDrawCharacterModel((char *)model, object + 8, (numtx_s *)(object + 0xb8),
                                       (numtx_s *)((OF(u32, object, 0x1374) & 0x80000) != 0 ? object + 0xf8 : 0),
                                       (numtx_s *)(OF(u8, object, 0x1520) != 0 ? object + 0x138 : 0), (numtx_s *)(object + 0xb80), object,
                                       OF(u32, object, 0x14e8), 0);
        OF(u8, object, 0x254) = drawn;
        ((Unk42cbd0Locators *)(object + 0x128c))->locators_updated = drawcharactermodel_locatorsupdated;
        if (drawn != 0) {
            FUN_004273c0(object);
        } else if (((OF(u32, object, 0x1288) & 0x400) != 0 || OF(u8, object, 0x9c5) == 8) && OF(f32, object, 0xb54) > 0.0f &&
                   OF(f32, object, 0xb60) > 0.0f && WORLD->lev_objs[OF(i16, object, 0xb68)].active != 0 &&
                   (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0xf0) & 0x400) == 0) {
            DrawForceGlowSprite((nuvec_s *)(object + 0xb40), OF(f32, object, 0xb60), OF(i16, object, 0xb68),
                                OF(f32, object, 0xb54) / ForceGlowTime, object);
        }
        if (OF(u32, object, 0x1550) != 0) {
            FUN_00619160((struct SnakeObject_s *)object);
        }
        OF(u8, object, 0x258) = 1;
        if (OF(u8, object, 0x254) != 0) {
            OF(u32, object, 0x1374) |= 0x100000;
        }
        if (Paused == 0 && (post_animate = OF(PostAnimateFn, OF(char *, object, 0x54), 0x20)) != 0) {
            post_animate(object);
        }
    }
    ResetShadowMapRendering();
    SetUnk00581890(1);
}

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

struct Character_00428c00 {
    u8 pad0[0x58];
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;          // 0x80
    nuvec_s previous_collision_position; // 0x8c
    nuvec_s previous_position;           // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s respawn_position; // 0x1b4
    u8 pad1c0[0x1cc - 0x1c0];
    nuvec_s last_safe_position; // 0x1cc
    u8 pad1d8[0x1f8 - 0x1d8];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 movement_angle; // 0x246
    u8 pad248[0x290 - 0x248];
    i32 ai_packet; // 0x290
    u8 pad294[0x3c8 - 0x294];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x1258 - 0x3c9];
    nuvec_s reset_velocity; // 0x1258
    u8 pad1264[0x1560 - 0x1264];
    nuvec_s saved_position; // 0x1560
};

struct World_00428c00 {
    u8 pad0[0x2ac4];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2bc4 - 0x2ac8];
    struct AISYS_s *ai_sys; // 0x2bc4
};
struct LgoObj;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
extern "C" MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
extern "C" GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
extern "C" void ResetAICreature(GameObject_s *object, AISYS_s *sys);
extern "C" void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, AIPACKET_s *ai, i32 a, i32 b);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void LightGameObject(LgoObj *object, void *rtl_set);
extern "C" i32 FreePlay;
extern "C" nuvec_s plr_lastpos;
extern "C" nuvec_s v000;

// from lb1 batman/unk_0041d1c0.cpp
GameObject_s *ActivateCharacter(char *name, nuvec_s *position, i32 angle) {
    Character_00428c00 *object;
    if (Mission_Active((MISSIONSYS_s *)0) != NULL) {
        return NULL;
    }
    if (name != NULL && (object = (Character_00428c00 *)GetNamedGameObject(((World_00428c00 *)WORLD)->ai_sys, name)) != NULL &&
        (object->flags1fc & 0x1000) == 0 && (FreePlay == 0 || (object->flags1f8 & 0x400) != 0)) {
        if (object->creature_index == 0xff) {
            object->flags1fc |= 0x1000;
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&object->ai_packet, "Base");
        } else {
            ResetAICreature((GameObject_s *)object, ((World_00428c00 *)WORLD)->ai_sys);
        }
        if (position != NULL) {
            object->position = *position;
            object->movement_facing_angle = object->facing_angle = object->movement_angle = angle;
            AISysGetCharacterPathPos(((World_00428c00 *)WORLD)->ai_sys, (GameObject_s *)object, (AIPACKET_s *)&object->ai_packet, 0xff, 1);
            object->collision_position = object->position;
            object->previous_position = object->position;
            plr_lastpos = object->collision_position;
            object->previous_collision_position = object->collision_position;
            object->last_safe_position = object->position;
            object->respawn_position = object->position;
            object->saved_position = object->position;
            object->reset_velocity = v000;
            object->velocity = object->reset_velocity;
            InitSurfaceInfo((GameObject_s *)object);
            SetObjOnSurface((GameObject_s *)object, 0);
        }
        LightGameObject((LgoObj *)object, ((World_00428c00 *)WORLD)->rtl_set);
        return (GameObject_s *)object;
    }
    return NULL;
}
struct GameObject_s;
struct AISYS_s;

struct Unk0042Area {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk0042World {
    u8 pad0[0x12c - 0x0];
    void *level;       // 0x12c
    Unk0042Area *area; // 0x130
    u8 pad134[0x138 - 0x134];
    void *debris; // 0x138
    u8 pad13c[0x2ac4 - 0x13c];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2bc4 - 0x2ac8];
    AISYS_s *ai_sys; // 0x2bc4
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
#define WORLD ((Unk0042World *)WORLD)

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

struct InitPlayersLevel_00428ef0 {
    u8 pad0[0x64 - 0x0];
    u8 flags; // 0x64
};

struct InitPlayersArea_00428ef0 {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
};

struct InitPlayersWorld_00428ef0 {
    u8 pad0[0x12c - 0x0];
    InitPlayersLevel_00428ef0 *current_level; // 0x12c
    InitPlayersArea_00428ef0 *area;           // 0x130
};

struct InitPlayersConfig_00428ef0 {
    u8 pad0[0xa0 - 0x0];
    f32 view_range;      // 0xa0
    f32 hear_distance;   // 0xa4
    f32 max_view_height; // 0xa8
    f32 min_view_height; // 0xac
};

struct InitPlayersCharacter_00428ef0 {
    u8 pad0[0x24 - 0x0];
    InitPlayersConfig_00428ef0 *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct InitPlayersCharSys_00428ef0 {
    u8 pad0[0x1c - 0x0];
    i16 *playermodelids;                      // 0x1c
    InitPlayersCharacter_00428ef0 *char_data; // 0x20
};

struct InitPlayersCoins_00428ef0 { // size 0x10
    i32 coins;                     // 0x0
    i32 pad4;
    i16 last_coin; // 0x8
    u8 pada[0x10 - 0xa];
};

struct InitPlayersSock_00428ef0 {
    u8 pad0[0x38];
};

struct InitPlayersBatarang_00428ef0 {
    u8 pad0[0x11c];
};

struct InitPlayersLos_00428ef0 {
    u8 pad0[0x630];
};

struct InitPlayersTrail_00428ef0 {
    u8 pad0[0x840];
};

struct InitPlayersStory_00428ef0 {
    u16 model_id; // 0x0
    u16 pad2;
};

struct InitPlayersProgress_00428ef0 { // size 0x14
    i32 coins;                        // 0x0
    u16 helmet;                       // 0x4
    u8 active;                        // 0x6
    u8 weapon_out;                    // 0x7
    i8 hitpoints;                     // 0x8
    u8 pad9[0xc - 0x9];
    f32 powerup_time; // 0xc
    void *hat;        // 0x10
};

struct InitPlayersObject_00428ef0 {
    u8 pad0[0x230 - 0x0];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x24c - 0x240];
    i8 player_index; // 0x24c
    u8 pad24d[0x259 - 0x24d];
    u8 index; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 mask270; // 0x270
    u8 pad278[0x364 - 0x278];
    u32 alert_target; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 nearest_opponent; // 0x36c
    f32 nearest_metric;   // 0x370
    u32 pending_opponent; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 opponent;        // 0x37c
    f32 opponent_metric; // 0x380
    u8 pad384[0x420 - 0x384];
    f32 alert_target_timer; // 0x420
    u8 pad424[0x480 - 0x424];
    u32 flags480; // 0x480
    u8 pad484[0xb70 - 0x484];
    InitPlayersCoins_00428ef0 *coins;  // 0xb70
    InitPlayersLos_00428ef0 *los_info; // 0xb74
    u8 padb78[0xb7c - 0xb78];
    InitPlayersTrail_00428ef0 *trail; // 0xb7c
    u8 padb80[0x1118 - 0xb80];
    InitPlayersSock_00428ef0 *previous_sock; // 0x1118
    u8 pad111c[0x112c - 0x111c];
    u32 suit;                               // 0x112c
    InitPlayersBatarang_00428ef0 *batarang; // 0x1130
    Unklb1x_42d_220Torpedo *torpedo;        // 0x1134
    u8 pad1138[0x123c - 0x1138];
    f32 powerup_time; // 0x123c
    u8 pad1240[0x1288 - 0x1240];

    union {
        u32 flags1288;

        struct {
            u32 : 18;
            u32 weapon_out : 1;
        };
    }; // 0x1288

    u8 pad128c[0x1330 - 0x128c];
    u64 mask1330; // 0x1330
    u64 mask1338; // 0x1338
    u32 u1340;    // 0x1340
    f32 f1344;    // 0x1344
    u8 pad1348[0x134c - 0x1348];
    f32 f134c; // 0x134c
    u8 pad1350[0x1370 - 0x1350];
    u32 flags1370; // 0x1370
    u8 pad1374[0x1378 - 0x1374];
    u32 flags1378; // 0x1378
    u8 pad137c[0x14d8 - 0x137c];
    void *hat; // 0x14d8
    u8 pad14dc[0x14e4 - 0x14dc];
    u32 flags14e4; // 0x14e4
    u8 pad14e8[0x1508 - 0x14e8];
    u16 helmet; // 0x1508
    u8 pad150a[0x150c - 0x150a];
    i16 character_id; // 0x150c
    u8 pad150e[0x1522 - 0x150e];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x1548 - 0x1524];
    u32 last_attacker; // 0x1548
    u32 u154c;         // 0x154c
};

#define INIT_PLAYER(i) (((InitPlayersObject_00428ef0 **)Player)[i])

extern "C" i32 netclient;
extern i32 g_unk00aae218;
extern "C" i32 UsePlayerList;
extern i16 PlayerList[8];
extern i16 Area_PlayerIDList[10];
extern InitPlayersStory_00428ef0 Area_StoryModelList[49];
extern "C" InitPlayersProgress_00428ef0 PlayerProgress[8];
extern i32 g_unk009c3d18;
extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
extern i32 g_unk00936214;
extern u8 g_unk00933dc4;
extern u32 g_unk00995628[8];
extern u8 g_unk009c5e68[8];
extern InitPlayersSock_00428ef0 g_unk00aae030[8];
extern InitPlayersBatarang_00428ef0 DAT_0098e930[8];
extern InitPlayersCoins_00428ef0 g_unk009956dc[2];
extern InitPlayersLos_00428ef0 g_unk009bf2e8[2];
extern InitPlayersTrail_00428ef0 g_unk0098f210[2];
extern "C" Unklb1x_42d_220Torpedo *GetTorpedoPacket(void);
void FUN_004b8c70(GameObject_s *object);
void FUN_004dc920(GameObject_s *object);
void SetPlayerControl(GameObject_s *object, i32 on);
void RememberPlayerIDs(i32 a, i32 b, i32 c);

// from lb1 batman/unk_0041d1c0.cpp
void Players_Init(void) {
    i16 *list;
    i32 index;
    memset(Player, 0, sizeof(Player));
    if (netclient != 0) {
        return;
    }
    g_unk00aae218 = 0;
    if ((((InitPlayersWorld_00428ef0 *)WORLD)->current_level->flags & 2) != 0) {
        if (FreePlay == 0 &&
            (((InitPlayersWorld_00428ef0 *)WORLD)->area == 0 || (((InitPlayersWorld_00428ef0 *)WORLD)->area->flags & 0x40) == 0)) {
            if (UsePlayerList == 1) {
                list = PlayerList;
                if (PlayerList[0] != -1) {
                    if (((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[PlayerList[0]] == -1) {
                        list = Area_PlayerIDList;
                    } else if (PlayerList[1] != -1 && ((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[PlayerList[1]] == -1) {
                        list = Area_PlayerIDList;
                    }
                }
            } else {
                list = Area_PlayerIDList;
            }
        } else {
            list = PlayerList;
        }
        if (g_unk009c3d18 == 0 && UsePlayerList != 0 && PlayerProgress[0].active == 0 && PlayerProgress[1].active != 0 && FreePlay == 0 &&
            (((InitPlayersWorld_00428ef0 *)WORLD)->area->flags & 5) == 1 && list[0] != -1 &&
            (u16)list[0] == Area_StoryModelList[0].model_id && list[1] != -1 && (u16)list[1] == Area_StoryModelList[1].model_id &&
            list[0] != list[1]) {
            i16 first = list[0];
            list[0] = list[1];
            list[1] = first;
        }
        for (index = 0; list[index] != -1 && index < 8; ++index) {
            i32 id = list[index];
            if ((u32)id > 0x153 || ((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[id] == -1) {
                continue;
            }
            InitPlayersObject_00428ef0 *object = (InitPlayersObject_00428ef0 *)AddGameObject();
            if (object == 0) {
                continue;
            }
            InitCreature((GameObject_s *)object, id, (void *)1);
            FUN_004b8c70((GameObject_s *)object);
            FUN_004dc920((GameObject_s *)object);
            INIT_PLAYER(g_unk00aae218) = object;
            object->previous_sock = &g_unk00aae030[g_unk00aae218];
            INIT_PLAYER(g_unk00aae218)->player_index = (i8)g_unk00aae218;
            INIT_PLAYER(g_unk00aae218)->batarang = &DAT_0098e930[g_unk00aae218];
            INIT_PLAYER(g_unk00aae218)->torpedo = GetTorpedoPacket();
            ++g_unk00aae218;
            object->flags14e4 |= 1;
            object->hitpoints = g_unk00933dc4;
            object->hat = 0;
            if (UsePlayerList != 0) {
                SetPlayerControl((GameObject_s *)object, PlayerProgress[object->player_index].active);
                if (g_unk00935f14 != g_unk00acc650) {
                    object->weapon_out = 0;
                    object->helmet = 0;
                } else if (UsePlayerList == 1) {
                    i32 slot = object->player_index;
                    object->weapon_out = PlayerProgress[slot].weapon_out;
                    object->current_hp = PlayerProgress[slot].hitpoints;
                    if (object->current_hp > object->hitpoints) {
                        object->current_hp = object->hitpoints;
                    }
                    object->hat = PlayerProgress[slot].hat;
                    object->helmet = PlayerProgress[slot].helmet;
                    object->powerup_time = PlayerProgress[slot].powerup_time;
                    object->suit = g_unk00995628[slot];
                    if (object->torpedo != 0) {
                        object->torpedo->count = g_unk009c5e68[slot];
                    }
                }
            } else {
                if (object->index == 0) {
                    SetPlayerControl((GameObject_s *)object, 1);
                } else {
                    SetPlayerControl((GameObject_s *)object, 0);
                }
                PlayerProgress[object->index].hitpoints = object->current_hp;
                object->helmet = 0;
            }
            object->view_distance = ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->view_range;
            object->hear_distance =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->hear_distance;
            object->max_view_height =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->max_view_height;
            object->min_view_height =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->min_view_height;
            object->flags480 &= ~0x5000;
            object->flags1370 &= 0xffffdff8;
            object->flags1378 |= 0x80;
            object->nearest_metric = 1.0e9f;
            object->opponent_metric = 1.0e9f;
            object->alert_target = 0;
            object->nearest_opponent = 0;
            object->pending_opponent = 0;
            object->opponent = 0;
            object->f1344 = 0.0f;
            object->alert_target_timer = 0.0f;
            object->mask270 = 0;
            object->mask1330 = 0;
            object->last_attacker = 0;
            object->u154c = 0;
            object->u1340 = 0;
            object->mask1338 = 0;
            object->f134c = 0.0f;
        }
    }
    UsePlayerList = 0;
    for (index = 0; index < 2; ++index) {
        if (INIT_PLAYER(index) != 0) {
            INIT_PLAYER(index)->coins = &g_unk009956dc[index];
            INIT_PLAYER(index)->coins->last_coin = g_unk00936214;
            if (g_unk00935f14 == g_unk00acc650) {
                INIT_PLAYER(index)->coins->coins = PlayerProgress[index].coins;
            } else {
                INIT_PLAYER(index)->coins->coins = 0;
            }
            INIT_PLAYER(index)->los_info = &g_unk009bf2e8[index];
            INIT_PLAYER(index)->trail = &g_unk0098f210[index];
        }
    }
    RememberPlayerIDs(0, INIT_PLAYER(0) != 0 ? INIT_PLAYER(0)->character_id : -1, INIT_PLAYER(1) != 0 ? INIT_PLAYER(1)->character_id : -1);
}

struct Unk0042AiSys {
    char pad0[0x220];
    i32 creature_count;      // 0x220
    AICREATURE_s *creatures; // 0x224
    char pad228[0x1692 - 0x228];
    i16 reset_flags; // 0x1692
};

extern i32 g_unk009c4198;
struct MISSIONDATA_s;
typedef struct MISSIONSYS_s MISSIONSYS;
extern "C" MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
struct Slot006a7200;

struct Unk0042Char24 {
    u8 gap0[0x58 - 0x0];
    f32 run_speed;
};

struct Unk0042Char {
    char pad0[0x24];
    Unk0042Char24 *game; // 0x24
};

struct Unk0042Obj {
    u8 pad0[0x54 - 0x0];
    Unk0042Char *character;
    u16 f58;
    u16 f5a;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position;
    u8 pad1c0[0x1cc - 0x1c0];
    nuvec_s respawn_position;
    f32 respawn_timer;
    u8 pad1dc[0x1e0 - 0x1dc];
    f32 radius;
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 angle;
    u8 pad248[0x254 - 0x248];
    u8 draw_result;
    u8 pad255[0x334 - 0x255];
    i32 area334;
    i32 locator338;
    u8 pad33c[0x344 - 0x33c];
    u8 area;
    u8 pad345[0x3c8 - 0x345];
    u8 creature_index;
    u8 pad3c9[0x444 - 0x3c9];
    i32 creature_set;
    u8 pad448[0x9db - 0x448];
    i8 context;
    u8 pad9dc[0x9ed - 0x9dc];
    u8 tag_flags;
    u8 pad9ee[0x1158 - 0x9ee];
    void *takeover;
    u8 pad115c[0x128c - 0x115c];
    nuvec_s reset_velocity;
    u8 pad1298[0x14e4 - 0x1298];
    u32 flags1580;
    u8 pad14e8[0x1514 - 0x14e8];
    u16 f1514;
    u8 pad1516[0x156c - 0x1516];
    nuvec_s ai_update_position;
};

Slot006a7200 *FUN_0067e640(char *obj, i32 type, f32 a, f32 b, f32 c);

struct AIPATHCNX_s {                 // size 0x28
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
    u32 unknown_24;                  // 0x24
};

struct AIROW_s {                  // size 0x38
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_s {       // size 0x144
    APIOBJECT_s *leader; // 0x000
    i16 rotation_speed;  // 0x004
    u8 row_count;        // 0x006
    u8 member_count;     // 0x007
    u8 count_across;     // 0x008
    u8 pad09[3];
    APIOBJECT_s *members[16]; // 0x00c
    i32 member_is_alive;      // 0x04c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_s rows[4]; // 0x054
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);

// from lb1 legogame/unk_0041d1c0.cpp
void InitAICreatures(AISYS_s *system_) {
    Unk0042AiSys *system = (Unk0042AiSys *)system_;
    if (g_unk009c4198 != 0 || Mission_Active((MISSIONSYS_s *)0) != 0 || netclient != 0 || system == 0) {
        return;
    }
    for (i32 i = 0; i < system->creature_count; ++i) {
        AICREATURE_s *creature = &system->creatures[i];
        Slot006a7200 *group = 0;
        for (i32 member = 0; member < creature->count; ++member) {
            if (((u64)(u32)creature->active_mask & ((u64)1 << member)) == 0) {
                continue;
            }
            i32 type = creature->type;
            if ((u32)type > 0x153 || ((CharSysSpawnView *)apicharsys)->char_map[type] == -1) {
                continue;
            }
            Unk0042Obj *object = (Unk0042Obj *)AddGameObject();
            if (object == 0) {
                continue;
            }
            InitCreature((GameObject_s *)object, type, (void *)1);
            object->flags1f8 |= 0x400;
            object->flags1fc &= ~0x1000;
            if (WORLD->area != 0 && (WORLD->area->flags & 0x8000) != 0) {
                u32 model_flags = ((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags;
                if ((model_flags & 0x200) != 0) {
                    object->flags1f8 |= 4;
                } else if ((model_flags & 4) == 0) {
                    object->flags1f8 |= 1;
                }
            } else {
                u32 model_flags = ((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags;
                if ((model_flags & 0x200) != 0) {
                    object->flags1f8 |= 4;
                } else if ((model_flags & 4) != 0) {
                    object->flags1f8 |= 1;
                }
            }
            object->flags1580 |= 1;
            if ((((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags & 0x1000) != 0) {
                object->flags1580 |= 4;
            }
            object->creature_index = (u8)i;
            if (member == 0 && creature->count > 1 && creature->start_stagger == 0.0f) {
                group = FUN_0067e640((char *)system, creature->count_across, creature->x_spacing, creature->z_spacing,
                                     object->character->game->run_speed);
            }
            if (group != 0) {
                AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
            }
            object->area334 = (i32)creature->area;
            object->locator338 = (i32)creature->locator;
            object->creature_set = (i32)creature->respawn_locator;
            object->area = creature->set;
        }
    }
    system->reset_flags &= ~1;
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
