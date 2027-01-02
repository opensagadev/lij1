// legogame/unk_00429ad0.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamepads_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0090ca08 = 30.0f;
f32 g_unk0090ca0c = 0.1f;
i32 g_unk00909754 = 3;
i32 g_unk00909758 = 1;
extern "C" {
    i8 DropInPendingPlayer = -1;
    i8 DropInConfigurationPlayer = -1;
}
u8 g_unk00909824[2] = {5, 5};
i16 g_unk00909828[2] = {-1, -1};
nuvec_s g_unk00909844 = {0.075f, 0.0f, 0.4f};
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

extern "C" void *memset(void *dst, int c, unsigned int n);
struct Unk429e20;
extern "C" Unk429e20 *Player[8];
#define PLAYER(i) (((Unklb1x_42d_220Obj **)Player)[i])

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

struct Unk42def0A {
    char pad0[0x1fc];
    u32 f1fc;
};

// from saga-pc legogame/dropinout.cpp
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
    u8 pad448[0x9c5 - 0x448];
    i8 context;
    u8 pad9c6[0x9d5 - 0x9c6];
    u8 tag_flags;
    u8 pad9d6[0x1140 - 0x9d6];
    void *takeover;
    u8 pad1144[0x1274 - 0x1144];
    nuvec_s reset_velocity;
    u8 pad1280[0x1568 - 0x1280];
    u32 flags1580;
    u8 pad156c[0x1598 - 0x156c];
    u16 f1598;
    u8 pad159a[0x15f0 - 0x159a];
    nuvec_s ai_update_position;
};

extern i32 FreePlay;
extern i32 VehicleArea;
extern i32 g_unk00ab0938;
extern i32 Arcade;
extern CHARCONTEXTINFO_s *CInfo;
extern GameObject_s *player;
i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void ResetPlayerMoves(GameObject_s *object);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void GameObjectOrigin(GameObject_s *object);
i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i32 g_unk00966620;

extern void *g_unk009c38dc;

// from lb1 legogame/unk_0042dc90.cpp
i32 FUN_00429b20(Unk0042Obj *object) {
    if (WORLD != NULL && WORLD->level == g_unk009c38dc) {
        return 0;
    }
    if (FreePlay != 0 && g_unk00909754 >= 2 && VehicleArea == 0 && (Arcade != 0 || g_unk00909758 != 0) && object->takeover == 0 &&
        (((CHARCONTEXTINFO *)CInfo)[object->context].flags & 0x8000) == 0 && object->context != 0x2b && object->draw_result == 0 &&
        (object->tag_flags & 2) == 0) {
        nuvec_s position = ((Unk0042Obj *)player)->last_safe_position;
        if (position.x == ((Unk0042Obj *)player)->position.x && position.y == ((Unk0042Obj *)player)->position.y &&
            position.z == ((Unk0042Obj *)player)->position.z) {
            position.z = (f32)((f64)position.z + (f64)0.01f);
        }
        if (NuCameraClipTestSphere(&position, object->radius, &numtx_identity) == 0) {
            ResetPlayerMoves((GameObject_s *)object);
            Player_ClearContext((GameObject_s *)object, 1);
            Player_ResetContexts((GameObject_s *)object);
            object->start_position = position;
            object->position = position;
            object->velocity = v000;
            object->angle = ((Unk0042Obj *)player)->angle;
            ResetPlayerMoves((GameObject_s *)object);
            object->respawn_timer = 0.0f;
            InitSurfaceInfo((GameObject_s *)object);
            SetObjOnSurface((GameObject_s *)object, 1);
            GameObjectOrigin((GameObject_s *)object);
            AddGameDebris((struct APIDEBRISSYS_s *)WORLD->debris, 0x5f, &object->collision_position);
            return 1;
        }
    }
    return 0;
}

struct Unk42e480 {
    u8 pad0[0x980 - 0x0];
    f32 a;
    u8 pad984[0x988 - 0x984];
    f32 b;
    u8 pad98c[0x9c5 - 0x98c];
    char kind;
};

// from lb1 legogame/unk_0042dc90.cpp
f32 FUN_00429da0(Unk42e480 *o) {
    if (o->kind == 0x23) {
        return NuSinApprox((i32)(o->a / o->b * 16384.0));
    }
    if (o->kind == 0x24) {
        return NuCosApprox(-(i32)(o->a / o->b * -16384.0));
    }
    return 1.0f;
}

struct Unk42de40 {
    u8 pad0[0x54 - 0x0];
    Unk42de40Flags *fl;
    u8 pad58[0x5c - 0x58];
    nuvec_s pos;
    f32 f68;
    f32 f6c;
    u8 pad70[0x24d - 0x70];
    char f24d;
    u8 pad24e[0x980 - 0x24e];
    f32 timer;
    u8 pad984[0x988 - 0x984];
    f32 limit;
    u8 pad98c[0x9c5 - 0x98c];
    unsigned char type;
};

extern "C" f32 FRAMETIME;

// from lb1 legogame/unk_0042dc90.cpp
extern "C" void DropInOutCode(Unk42de40 *o) {
    if (o->type == 0x23 || o->type == 0x24) {
        o->timer = o->timer + FRAMETIME;
        if (o->timer >= o->limit) {
            if (o->type == 0x24) {
                Unk42de40 *p = (Unk42de40 *)Player[0];
                if (o == p) {
                    p = (Unk42de40 *)Player[1];
                }
                o->pos = p->pos;
            }
            o->type = 0xff;
            if (!(o->fl->flags & 0x2000)) {
                o->f6c = -0.1f;
                o->f24d = 0;
            }
        }
    }
}

struct CHARACTERDATA;
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

// from lb1 batman/unk_0042dc90.cpp
void FUN_00429ed0(GameObject_s *o) {
    CHARACTERDATA *fl = (CHARACTERDATA *)o->p54;
    o->b9db = 0x23;
    if (fl->model_flags & 0x2000) {
        o->s9d0 = 1;
    } else {
        o->s9d0 = 5;
    }
    o->f98c = 0.0f;
    o->f998 = 0.5f;
}

i32 CurrentAnim(ANIMPACKET_s *packet);

// from lb1 legogame/unk_0042dc90.cpp
void FUN_00429f20(GameObject_s *o) {
    o->b9db = 0x24;
    i32 anim = CurrentAnim((ANIMPACKET_s *)o->anim_packet);
    o->f98c = 0.0f;
    o->f998 = 0.5f;
    o->s9d0 = (u16)anim;
}

extern "C" void CheckForPlayersTurnedOff();
extern "C" i32 newgamecam;
i32 GetMenuID();
extern f32 drop_back_in_timer;
i32 NuPadGetPort(i32 player);
extern "C" i32 PcInput_ScanForAnyInput(u32 mask, u8 flags, i32 *out1, i32 *out2, i32 check);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
void PcInput_Call520220(i32 a, i32 b);
void NuPadMapPlayerToPort(int player, int port);
extern "C" void PauseGame(i32 pad_index);
void PcControlInit(i32 a, i32 b, i32 c);
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
i32 PC_CtrlConfigGetPlayerPort(i32 player);
extern i32 MiniCutCam;
i32 TagCharacter(GameObject_s *a, GameObject_s *b, i32 c);
void SetPlayerControl(GameObject_s *object, i32 on);
extern f32 TOGGLEHOLDTIME;
void NuSound3StopRumble(void);
struct TIMER_s;
extern "C" void ResetTimer(TIMER_s *timer, f32 reset_time);

struct TIMER_s {
    union {
        struct {
            f32 time_elapsed;             // 0x00
            f32 last_time_elapsed;        // 0x04
            f32 time_elapsed_mod_seconds; // 0x08
        };

        nuvec_s elapsed_components; // 0x00
    }; // 0x00

    u32 update_count; // 0x0c
};

extern TIMER_s JoinInTimer;
void SetHitPoints(GameObject_s *obj, i32 hp);

struct PLAYERPROGRESS_s {
    i32 coins;          // 0x00
    u16 helmet;         // 0x04
    u8 active;          // 0x06
    u8 weapon_out;      // 0x07
    u8 hitpoints;       // 0x08
    u8 saved_hitpoints; // 0x09
    u8 jump_variant;    // 0x0a
    u8 padb;            // 0x0b
    f32 powerup_time;   // 0x0c
    i32 attract_count;  // 0x10
};
typedef struct PLAYERPROGRESS_s PLAYERPROGRESS;
extern PLAYERPROGRESS PlayerProgress[8];
void FUN_00484090(GameObject_s *p);
void FUN_0040e910(GameObject_s *o);
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern "C" GAMECAMERA_s *GameCam;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 g_unk0090d504;

struct Unk00429f70_Camera {
    u8 pad0[0x11c];
    nuvec_s position; // 0x11c
};

extern GAMEPAD_s GamePad[];
void NuPadSetStatus(int slot, int state);
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
extern "C" void ReleaseEat(GameObject_s *object);
void FUN_0041aac0(GameObject_s *object, void *character);
void FUN_0041b480(char *obj);
extern "C" void ResumeGame(i32 play_sound);
void GameCam_Reset(GAMECAMERA_s *camera);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);

// from lb1 batman/unk_0042dc90.cpp
extern "C" void FUN_00429f70(i32 player, i32 resume, i32 quiet, i32 unused) {
    GameObject_s *object = (GameObject_s *)Player[player];
    nuvec_s delta;
    if (object != NULL) {
        if (quiet == 0) {
            NuPadSetStatus((GAMEPAD_s *)object->p112c - GamePad, 0);
            GameAudio_PlaySfx(0x28, &object->v80, 0, 0);
        }
        ReleaseTakeOver(object, 1);
        i32 secondary = (i16)object->secondary_lean_angle;
        i32 movement = (i16)object->movement_lean_angle;
        i32 tertiary = (i16)object->tertiary_lean_angle;
        ReleaseEat(object);
        if (VehicleArea != 0) {
            FUN_0041aac0(object, object->p54);
            object->secondary_lean_angle = secondary;
            object->movement_lean_angle = movement;
            object->tertiary_lean_angle = tertiary;
        }
        SetPlayerControl(object, 0);
        FUN_0041b480((char *)object);
        if (VehicleArea != 0) {
            FUN_00429f20(object);
        }
        if (object->b257 == 0 && object->b9db != 0x2b) {
            PlayerProgress[player].hitpoints = object->current_hp;
        } else {
            PlayerProgress[player].hitpoints = object->hitpoints;
        }
        object->f1278 = 0.0f;
        if (VehicleArea == 0) {
            GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        } else {
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        }
        if (resume != 0) {
            ResumeGame(1);
        }
        object = (GameObject_s *)Player[player == 0];
        if (object != NULL) {
            NuVecSub(&delta, &object->v80, &((Unk00429f70_Camera *)GameCam)->position);
            if (NewRayCastScaleYMask(&((Unk00429f70_Camera *)GameCam)->position, &delta, 0.0f, 1.0f, 0, 0x1f) != 0) {
                GameCam_Reset(GameCam);
            }
        }
    }
}

struct Unk0042a1f0_Character {
    u8 pad0[0x64];
    f32 hover_height; // 0x64
    u8 pad68[0xfc - 0x68];
    u32 flagsfc; // 0xfc
};

struct Unk0042a1f0_CharacterData {
    u8 pad0[0x24];
    Unk0042a1f0_Character *game_character; // 0x24
};

struct Unk0042a1f0_Object {
    u8 pad0[0x54];
    Unk0042a1f0_CharacterData *character; // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    u8 pad8c[0x1fc - 0x8c];

    union {
        u8 flags1fc; // 0x1fc

        struct {
            u32 : 7;
            u32 player_active : 1;
        };
    };

    u8 pad200[0x24d - 0x200];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 on_screen; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x9c5 - 0x258];
    u8 context; // 0x9c5
    u8 pad9c6[0x9d5 - 0x9c6];
    u8 tag_flags; // 0x9d5
    u8 pad9d6[0x10d8 - 0x9d6];
    nuvec_s screen; // 0x10d8
    u8 pad10e4[0x11c8 - 0x10e4];
    f32 invulnerable_time; // 0x11c8
    u8 pad11cc[0x11f4 - 0x11cc];
    f32 toggle_time;    // 0x11f4
    f32 offscreen_time; // 0x11f8
    u8 pad11fc[0x1298 - 0x11fc];
    u8 jump_state; // 0x1298
    u8 pad1299[0x1364 - 0x1299];
    f32 f1364; // 0x1364
    f32 f1368; // 0x1368
    u8 pad136c[0x1370 - 0x136c];
    u32 flags1370; // 0x1370
    u32 flags1374; // 0x1374
};

#define PLAYERS ((Unk0042a1f0_Object **)Player)
#define ON_SCREEN(o)                                                                                                                       \
    ((o)->screen.x > -0.8500000238418579 && (o)->screen.x < 0.8500000238418579 && (o)->screen.y > -0.8500000238418579 &&                   \
     (o)->screen.y < 0.8500000238418579)
#define OFF_SCREEN(o) ((o)->screen.x < -1.0f || (o)->screen.x > 1.0f || (o)->screen.y < -1.0f || (o)->screen.y > 1.0f)

struct Unk0042a1f0_World {
    u8 pad0[0x12c];
    void *area; // 0x12c
};

extern void *g_unk009c3b3c;
extern i32 disable_narrow_socks;

// from lb1 batman/unk_0042dc90.cpp
i32 PlayersDropInOut() {
    Unk0042a1f0_Object *object;
    i32 force_join = 0;
    i32 changed = 0;
    i32 menu;
    i32 drop_index;
    i32 index;
    CheckForPlayersTurnedOff();
    if (newgamecam != 0) {
        return 0;
    }
    menu = GetMenuID();
    if (Paused == 0 && menu == -1 && drop_back_in_timer > 0.0f) {
        drop_back_in_timer -= FRAMETIME;
        if (drop_back_in_timer < 0.0f) {
            drop_back_in_timer = 0.0f;
            for (index = 0; index < 8; ++index) {
                object = PLAYERS[index];
                if (object == 0 || (object->flags1fc & 0x80)) {
                    continue;
                }
                if (object->flags1374 & 0x800000) {
                    if (FUN_00429b20((struct Unk0042Obj *)PLAYERS[index]) || PLAYERS[index]->screen.z < 1.0f) {
                        force_join = 1;
                    }
                    break;
                }
                if (g_unk00909754 == 3 && FUN_00429b20((struct Unk0042Obj *)object)) {
                    force_join = 1;
                    break;
                }
            }
        }
    }
    for (index = 0; index < 2; ++index) {
        i32 input_join;
        i32 port0;
        i32 port;
        u8 join;
        u32 excluded;
        object = PLAYERS[index];
        if (object == 0) {
            continue;
        }
        input_join = 0;
        excluded = 0;
        port0 = NuPadGetPort(0);
        if (port0 >= 0) {
            g_unk00909828[0] = (i16)port0;
        }
        port = NuPadGetPort(1);
        if (port >= 0) {
            g_unk00909828[1] = (i16)port;
        }
        if (GetMenuID() == -1) {
            i32 kind;
            i32 value;
            if (object->player_active == 0 && g_unk00909824[index]) {
                --g_unk00909824[index];
                if (g_unk00909828[index] >= 0) {
                    u32 mask = 1u << g_unk00909828[index];
                    port = PcInput_ScanForAnyInput(~mask, 0x1a, &kind, &value, 1);
                    if (port >= 0) {
                        g_unk00909824[index] = 5;
                    }
                }
            } else if (object->player_active == 0) {
                i32 port1;
                port0 = NuPadGetPort(0);
                if (port0 >= 0) {
                    excluded = 1u << port0;
                }
                port1 = NuPadGetPort(1);
                if (port1 >= 0) {
                    excluded |= 1u << port1;
                }
                excluded &= ~(1u << 10);
                port = PcInput_ScanForAnyInput(excluded, 0x1a, &kind, &value, 1);
                if (port >= 0) {
                    g_unk00909828[index] = (i16)port;
                    g_unk00909824[index] = 5;
                    input_join = 1;
                    if (port >= 10 && port <= 13) {
                        port = PcInput_RemapVirtualKeyboard(port, index);
                        input_join = index != 0 ? value == 0x3c : value == 0x3b;
                        if (input_join && !((u8(*)(i32, i32))PcInput_Call520220)(port, index)) {
                            NuPadMapPlayerToPort(index, port);
                            PauseGame(index);
                            PcControlInit(2, index, index);
                            NewMenuBatte(0x17, 0, -1);
                            input_join = 0;
                            DropInConfigurationPlayer = (i8)index;
                        }
                    }
                }
            }
        }
        if (index == DropInPendingPlayer) {
            input_join = 1;
            port = PC_CtrlConfigGetPlayerPort(index);
            DropInPendingPlayer = -1;
        }
        if (!((input_join && MiniCutCam == 0) || drop_back_in_timer > 0.0f || force_join || index == -1)) {
            continue;
        }
        if (input_join) {
            NuPadMapPlayerToPort(index, port);
        }
        if (Paused != 0 || menu != -1 || (object->flags1fc & 0x80)) {
            continue;
        }
        join = VehicleArea != 0 && object->context != 0x24;
        if (!join && CUTSTOPGAME == 0 && MiniCutCam != 2 && !(object->tag_flags & 2) && !(object->flags1370 & 0x10000000) &&
            object->context != 0x24 && object->context != 0x1f && ((object->on_screen != 0 && ON_SCREEN(object)) || force_join) &&
            (force_join || object->ground_flags != 0 ||
             (object->jump_state == 1 && object->character->game_character->hover_height > 0.0f) || object->context == 0x4b ||
             (object->character->game_character->flagsfc & 0x200000) || object->context == 0x5b)) {
            join = 1;
        }
        if (!join) {
            i32 target_index;
            for (target_index = 2; target_index < 8; ++target_index) {
                Unk0042a1f0_Object *target = PLAYERS[target_index];
                u8 tag;
                if (target == 0) {
                    continue;
                }
                tag = VehicleArea != 0 && object->context != 0x24;
                if (!tag && CUTSTOPGAME == 0 && MiniCutCam != 2 && !(target->tag_flags & 2) && !(target->flags1370 & 0x10000000) &&
                    target->context != 0x24 && target->context != 0x1f && target->on_screen != 0 &&
                    (target->ground_flags != 0 || (target->jump_state == 1 && target->character->game_character->hover_height > 0.0f) ||
                     target->context == 0x4b || (target->character->game_character->flagsfc & 0x200000)) &&
                    ON_SCREEN(target)) {
                    tag = 1;
                }
                if (tag && TagCharacter((GameObject_s *)object, (GameObject_s *)target, 1)) {
                    object = target;
                    join = 1;
                    break;
                }
            }
        }
        if (join) {
            SetPlayerControl((GameObject_s *)object, 1);
            object->invulnerable_time = 2.0f;
            object->toggle_time = TOGGLEHOLDTIME;
            NuSound3StopRumble();
            ResetTimer(&JoinInTimer, 0.0f);
            changed = 1;
            SetHitPoints((GameObject_s *)object, PlayerProgress[index].hitpoints);
            FUN_00484090((GameObject_s *)object);
            FUN_0040e910((GameObject_s *)object);
            object->flags1374 &= 0xff9fffff;
            object->f1364 = 0.0f;
            object->f1368 = 0.0f;
            if (MiniCutCam != 2 && VehicleArea == 0) {
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            }
            if (VehicleArea != 0 && object->context != 0x24) {
                FUN_00429ed0((GameObject_s *)object);
            }
            object->flags1374 |= 0x200;
            GameAudio_PlaySfx(0x27, &object->position, 0, 0);
            drop_back_in_timer = 0.0f;
            force_join = 0;
        } else if (VehicleArea == 0) {
            if (drop_back_in_timer == 0.0f && !force_join) {
                drop_back_in_timer = g_unk0090d504;
            }
            object->flags1374 |= 0x800000;
        }
    }
    if (VehicleArea == 0 && CUTSTOPGAME == 0 && MiniCutCam == 0 &&
        (((Unk0042a1f0_World *)WORLD)->area != g_unk009c3b3c || disable_narrow_socks != 0) && menu != 0xd && menu != 0xc && menu != 0xe &&
        menu != 0xf && menu != 0x11 && menu != 0x12 && menu != 0x13 && menu != 0x10 && menu != 8) {
        drop_index = -1;
        for (index = 0; index < 2; ++index) {
            object = PLAYERS[index];
            if (object == 0 || object->dead != 0 || object->context == 0x2b || object->context == 0x51 || object->context == 0x1f) {
                continue;
            }
            if (object->flags1374 & 0x800000) {
                if (ON_SCREEN(object) && object->screen.z < 1.0f) {
                    i32 clear_index;
                    for (clear_index = 0; clear_index < 8; ++clear_index) {
                        if (PLAYERS[clear_index] != 0) {
                            PLAYERS[clear_index]->flags1374 &= ~0x800000;
                        }
                    }
                } else if (!(object->offscreen_time >= 2.0f) && (object->on_screen != 0 || !OFF_SCREEN(object)) &&
                           !(object->tag_flags & 2) && !(object->flags1370 & 0x10000000)) {
                    drop_back_in_timer = 0.000001f;
                }
            } else if (((Unk0042a1f0_World *)WORLD)->area != g_unk009c38dc && PLAYERS[0] != 0 && (PLAYERS[0]->flags1fc & 0x80) &&
                       PLAYERS[1] != 0 && (PLAYERS[1]->flags1fc & 0x80)) {
                if (object->offscreen_time >= 2.0f || (object->on_screen == 0 && OFF_SCREEN(object))) {
                    drop_index = index;
                }
            }
        }
        if (drop_index != -1 && BonusWinner == -1) {
            drop_back_in_timer = g_unk0090d504;
            FUN_00429f70(drop_index, 0, 1, 0);
        }
    }
    return changed;
}

struct Unk42f3a0Tab {
    char pad0[0x14];
    i32 v[1];
};

struct Unk42fe30Cfg {
    u8 pad0[0x180 - 0x0];
    signed char idxC;
    u8 pad181[0x190 - 0x181];
    signed char idxA;
    signed char idxB;
};

struct Unk42fe30Ref {
    char pad0[0x24];
    Unk42fe30Cfg *cfg;
};

struct Unk42fe30 {
    char pad0[0x50];
    Unk42f3a0Tab *tab;
    Unk42fe30Ref *ref;
    char pad58[0x80 - 0x58];
    char base[0x258 - 0x80];
    char enabled;
};

static f32 NuSinApprox_0042af10(i32 angle) {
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

static f32 NuCosApprox_0042afd0(i32 angle) {
    return NuSinApprox_0042af10(angle + 0x4000);
}

f32 Unk_InlineUser_0042afd0(i32 angle) {
    return NuCosApprox_0042afd0(angle);
}

struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};

// from lb1 batman/unk_0042f290.cpp
nuvec_s *FUN_0042b020(GameObject_s *o) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        NuSinApprox(0);
        NuCosApprox(0);
    }
    if (o->b258 != 0) {
        GAMECHARACTERDATA_s *c = ((struct CHARACTERDATA *)o->p54)->game_character;
        int a = c->weapon_shoot_locator[0];
        if (a == -1 || ((struct CHARACTERMODEL_s *)o->p50)->points_of_interest[a] == 0) {
            a = c->weapon_locator[0];
            if (a == -1 || ((struct CHARACTERMODEL_s *)o->p50)->points_of_interest[a] == 0) {
                return &o->v80;
            }
        }
        return (nuvec_s *)&(*(numtx_s(*)[20]) & o->locator_mtx)[a].m30;
    }
    return &o->v80;
}

struct Unk0042f410Obj;

struct Model_0042b090 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct CharacterData_0042b090 {
    i32 name_id;
    u32 model_flags; // 0x04
};

struct Object_0042b090 {
    u8 pad0[0x50];
    Model_0042b090 *model;        // 0x50
    CharacterData_0042b090 *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    i8 dead; // 0x257
    u8 pad258[0x9c5 - 0x258];
    i8 context; // 0x9c5
};

// from lb1 batman/unk_0042f290.cpp
i32 FUN_0042b090(Unk0042f410Obj *object_) {
    Object_0042b090 *object = (Object_0042b090 *)object_;
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) && object->dead == 0 && (object->data->model_flags & 0x10)) {
        void **animations = object->model->animations;
        if (animations[0x41] != 0) {
            i8 context = object->context;
            if ((CInfo[context].flags & 0x8000) == 0) {
                if (object->data->model_flags & 0x20) {
                    if (animations[0x42] == 0 || animations[0x43] == 0 || animations[0x44] == 0) {
                        return 0;
                    }
                }
                if (context != 0x15 && context != 0x17 && context != 0x41 && context != 0x33 && context != 0x3b && context != 0x39) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

f32 Unk_InlineUser_0042af10(i32 angle) {
    return NuSinApprox_0042af10(angle);
}

// from lb1 legogame/unk_0042f290.cpp
char *FUN_0042ba10(Unk42fe30 *o) {
    if (o->enabled != 0) {
        Unk42fe30Cfg *c = o->ref->cfg;
        int a = c->idxA;
        if (a == -1 || o->tab->v[a] == 0) {
            a = c->idxB;
            if (a == -1 || o->tab->v[a] == 0) {
                a = c->idxC;
                if (a == -1 || o->tab->v[a] == 0) {
                    goto fail;
                }
            }
        }
        return (char *)o + 0xbb0 + a * 64;
    }
fail:
    return o->base;
}

struct Unk42fec0Target {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x246 - 0x5c];
    u16 f246;
};

struct Unk42fec0Obj {
    u8 pad0[0x5a - 0x0];
    u16 f5a;
    f32 f5c;
    u8 pad60[0x64 - 0x60];
    f32 f64;
    f32 f68;
    f32 f6c;
    f32 f70;
    u8 pad74[0x994 - 0x74];
    Unk42fec0Target *f994;
    u8 pad998[0x13a4 - 0x998];
    f32 f13a4;
    f32 f13a8;
    f32 f13ac;
};

// from lb1 legogame/unk_0042f290.cpp
void FUN_0042baa0(Unk42fec0Obj *obj) {
    Unk42fec0Target *t = obj->f994;
    if (t != 0) {
        i32 iv[3];
        iv[0] = ((i32 *)&g_unk00909844)[0];
        iv[1] = ((i32 *)&g_unk00909844)[1];
        iv[2] = ((i32 *)&g_unk00909844)[2];
        f32 *v = (f32 *)iv;
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
        NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x5c));
        obj->f68 = obj->f13a4 = (v[0] - obj->f5c) * 10.0;
        obj->f6c = obj->f13a8 = 0.0f;
        obj->f70 = obj->f13ac = (v[2] - obj->f64) * 10.0;
        obj->f5a = t->f5a + 0x8000;
    } else {
        obj->f68 = obj->f13a4 = 0.0f;
        obj->f6c = obj->f13a8 = 0.0f;
        obj->f70 = obj->f13ac = 0.0f;
    }
}

struct ShockConfig_0042bbb0 {
    u8 pad0[0xfc - 0x0];
    u32 flagsfc; // 0xfc
    u8 pad100[0x190 - 0x100];
    i8 hand_locator; // 0x190
    u8 pad191[0x1a0 - 0x191];
    u8 b1a0; // 0x1a0
};

struct ShockCharacter_0042bbb0 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    ShockConfig_0042bbb0 *game_character; // 0x24
};

struct ShockModel_0042bbb0 {
    u8 pad0[0xc - 0x0];
    void **animations; // 0xc
};

struct ShockPad_0042bbb0 {
    struct nupad_s *bound_pad; // 0x0
    u8 pad4[0x28 - 0x4];
    f32 input_magnitude; // 0x28
};

struct ShockDebris_0042bbb0 {
    u8 pad0[0x8 - 0x0];
    i32 *entries; // 0x8
};

struct ShockWorld_0042bbb0 {
    u8 pad0[0x138 - 0x0];
    ShockDebris_0042bbb0 *debris; // 0x138
    u8 pad13c[0x2ad0 - 0x13c];
    u8 *level_objects; // 0x2ad0
};

struct ShockObject_0042bbb0 {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x48];
    ShockModel_0042bbb0 *model;         // 0x50
    ShockCharacter_0042bbb0 *character; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 movement_angle; // 0x246
    u8 pad248[0x24d - 0x248];
    i8 ground_flags; // 0x24d
    u8 pad24e[0x257 - 0x24e];
    u8 dead; // 0x257
    u8 pad258[0x94c - 0x258];
    nuvec_s force_right;    // 0x94c
    nuvec_s force_up;       // 0x958
    nuvec_s force_forward;  // 0x964
    nuvec_s force_position; // 0x970
    f32 shake_timer;        // 0x97c
    f32 context_timer;      // 0x980
    u8 pad984[0x994 - 0x984];
    ShockObject_0042bbb0 *force_target; // 0x994
    u8 pad998[0x99c - 0x998];
    u32 u99c; // 0x99c
    u8 pad9a0[0x9ba - 0x9a0];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u32 flags9cc; // 0x9cc
    u8 pad9d0[0xb80 - 0x9d0];
    numtx_s locators[20]; // 0xb80
    u8 pad1080[0x1114 - 0x1080];
    ShockPad_0042bbb0 *pad; // 0x1114
    u8 pad1118[0x1288 - 0x1118];
    u32 flags1288; // 0x1288
    u8 pad128c[0x1299 - 0x128c];
    u8 weapon_scale_state; // 0x1299
    u8 pad129a[0x1370 - 0x129a];
    u32 flags1370; // 0x1370
    u8 pad1374[0x15a0 - 0x1374];
    i16 weapon_in_animation; // 0x15a0
    u8 pad15a2[0x15a4 - 0x15a2];
    i16 shock_animation; // 0x15a4
    u8 pad15a6[0x15b0 - 0x15a6];
};

struct ANIMPACKET_s;
struct Obj005dfb50;
struct GAMECAMERA_s;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 x_angle, i16 y_angle,
                                                  numtx_s *matrix);
extern "C" GAMECAMERA_s *GameCam;
extern "C" void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
extern "C" void GameCam_HitJudder(void);
extern "C" void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
extern "C" i32 GetSfxId(const char *name);
extern "C" i32 GameAudio_GetPlrSfxBits(void *object);
extern "C" i32 GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 bits, i32 mode);
extern "C" void KillParts(GameObject_s *object, i32 a, i32 b, i32 c, f32 d, i32 e, i32 f, f32 g);
extern "C" i32 KillGameObject(GameObject_s *object, i32 a, i32 b);
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 mode, f32 a, f32 b, f32 c);
extern "C" i32 ObjLandReady(GameObject_s *object);
i32 CannotKill(Obj005dfb50 *object);
extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
void SlowWeaponIn(GameObject_s *object);
extern "C" void FastWeaponIn(GameObject_s *object, i32 force_sound);
extern "C" i32 qrand(void);
extern "C" void NuMtxSetIdentity(numtx_s *matrix);
extern "C" nuvec_s v001;
extern "C" GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;
static f32 g_unk00909918 = 3.0f;
extern f32 g_unk0090991c;

// from lb1 batman/unk_0042f290.cpp
void ElectricShock_MoveCode(GameObject_s *object_, i32 unused, i32 pressed) {
    ShockObject_0042bbb0 *object = (ShockObject_0042bbb0 *)object_;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 best;
    f32 distance;
    ShockObject_0042bbb0 *target;
    nuvec_s forward;
    nuvec_s delta;
    if (object->context == 0x16) {
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            object->context = -1;
        }
        if (AnimPlaying((ANIMPACKET_s *)object->anim_packet, object->context_animation, 0, 0) == NULL) {
            return;
        }
        target = object->force_target;
        nuvec_s *hand = (nuvec_s *)FUN_0042ba10((Unk42fe30 *)object);
        AddVariableShotDebrisEffectTimed1(((ShockWorld_0042bbb0 *)WORLD)->debris->entries[0xd5c / 4],
                                          (nuvec_s *)&object->locators[object->character->game_character->hand_locator].m30, 0x1e,
                                          FRAMETIME, 0, 0, NULL);
        if ((object->flags9cc & 0x40) == 0) {
            numtx_s matrix;
            forward = g_unk00909844;
            NuVecRotateY(&forward, &forward, object->movement_angle);
            NuVecAdd(&forward, &forward, &object->collision_position);
            NuMtxSetIdentity(&matrix);
            NuMtxTranslate(&matrix, &forward);
            object->force_right = *(nuvec_s *)&matrix.m00;
            object->force_up = *(nuvec_s *)&matrix.m10;
            object->force_forward = *(nuvec_s *)&matrix.m20;
            object->force_position = *(nuvec_s *)&matrix.m30;
            object->flags9cc |= 0x40;
        } else {
            if (target != NULL && ((ShockWorld_0042bbb0 *)WORLD)->level_objects[0x178e] != 0) {
                object->shake_timer -= FRAMETIME;
                if (object->shake_timer < 0.0f) {
                    object->shake_timer = 0.1f;
                    if ((f32)qrand() < g_unk0090991c) {
                        target->flags9cc |= 1;
                        object->flags9cc |= 1;
                        GameCam_NewShake(GameCam, 1.0f, 0.5f, 1.0f);
                    } else {
                        target->flags9cc &= ~1;
                        object->flags9cc &= ~1;
                    }
                }
            }
            if (object->context_timer <= 0.0f) {
                object->context = -1;
                AddGameDebris((APIDEBRISSYS_s *)((ShockWorld_0042bbb0 *)WORLD)->debris, 3, hand);
                NewBuzz(object->pad->bound_pad, 0.1f, 0);
                GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_end"), &object->collision_position, GameAudio_GetPlrSfxBits(object), 1);
                if (target != NULL) {
                    target->flags9cc &= ~1;
                    KillParts((GameObject_s *)target, -1, -1, 0, 0.0f, 0, 0, 0.0f);
                    KillGameObject((GameObject_s *)target, 2, 0);
                    if ((object->flags1fc & 0x80) != 0) {
                        GameCam_HitJudder();
                    }
                } else {
                    AddGameDebris((APIDEBRISSYS_s *)((ShockWorld_0042bbb0 *)WORLD)->debris, 0x5b, hand);
                }
            } else {
                GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_Loop"), &object->collision_position, GameAudio_GetPlrSfxBits(object), 1);
            }
        }
        SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)target, 3, 1.0f, 0.0f, 0.0f);
        return;
    }
    if (object->context == 0x71) {
        target = object->force_target;
        if (target != NULL && (target->flags1fc & 0x1000) != 0 && target->dead == 0 && target->context == 0x16 &&
            target->force_target == object) {
            return;
        }
        object->context = -1;
        return;
    }
    if ((object->flags1fc & 0x80) == 0 || pressed == 0 || (object->character->game_character->flagsfc & 8) == 0) {
        return;
    }
    if (ObjLandReady((GameObject_s *)object) == 0 || object->model->animations[object->shock_animation] == NULL ||
        object->ground_flags == 0 || ObjLandReady((GameObject_s *)object) == 0) {
        return;
    }
    best = 0.36f;
    object->force_target = NULL;
    object->u99c = 0;
    NuVecRotateY(&forward, &v001, object->facing_angle);
    object->force_target = NULL;
    ShockObject_0042bbb0 *candidate = (ShockObject_0042bbb0 *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; index++, candidate++) {
        if ((candidate->flags1fc & 0x1000) == 0 || candidate->dead != 0 || (candidate->flags1370 & 0x20000000) != 0 ||
            (candidate->character->model_flags & 0x2000) != 0) {
            continue;
        }
        if (CannotKill((Obj005dfb50 *)candidate) != 0 || candidate == object) {
            continue;
        }
        if (FUN_0042b090((Unk0042f410Obj *)candidate) == 0 &&
            ((object->flags1fc & 0x80) == 0 || (candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 ||
             candidate->dead != 0 || candidate->context == 0x17)) {
            continue;
        }
        distance = NuVecDistSqr(&candidate->collision_position, &object->collision_position, &delta);
        if (distance < best && delta.x * forward.x + delta.z * forward.z > 0.0) {
            best = distance;
            object->force_target = candidate;
        }
    }
    if (object->force_target == NULL) {
        return;
    }
    object->context_timer = g_unk00909918;
    object->context = 0x16;
    object->context_animation = 0x171;
    if (object->context_timer == 0.0f) {
        object->context_timer = 2.0f;
    }
    object->flags9cc &= 0xffffffbe;
    object->shake_timer = 0.0f;
    object->force_target->context = 0x71;
    object->force_target->force_target = object;
    object->force_target->context_animation = 0x171;
    object->force_target->flags9cc &= ~1;
    if ((object->flags1288 & 0x40000) != 0 && object->weapon_scale_state == 0 && object->context != 6 && object->context != 7) {
        if (object->ground_flags != 0 && object->pad->input_magnitude == 0.0f &&
            object->model->animations[object->character->game_character->b1a0 == 0 && (object->character->model_flags & 0x80) != 0
                                          ? 0x7e
                                          : object->weapon_in_animation] != NULL) {
            if (object->context == -1 || (CInfo[object->context].flags & 4) != 0) {
                SlowWeaponIn((GameObject_s *)object);
                return;
            }
        }
        FastWeaponIn((GameObject_s *)object, 1);
    }
}

struct NUHSPECIAL_0042c450;

struct LevelObject_0042c450 { // size 0x10
    i32 special[3];
    u8 pad0c[0x2];
    u8 active; // 0x0e
    u8 pad0f;
};

struct World_0042c450 {
    u8 pad0[0x2ad0];
    LevelObject_0042c450 *level_objects; // 0x2ad0
};

struct Object_0042c450 {
    u8 pad0[0x8];
    f32 anim_time; // 0x08
    u8 padc[0x80 - 0xc];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x246 - 0x8c];
    u16 movement_angle; // 0x246
    u8 pad248[0x9c5 - 0x248];
    i8 context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u8 flags9cc;
};
struct nuhspecial_s;
extern "C" void EvalAnim(nuhspecial_s *special, f32 time, numtx_s *matrix, i32 mode);
extern "C" void NuMtxRotateY(numtx_s *m, i32 a);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, numtx_s *matrix, f32 alpha);

// from lb1 batman/unk_0042f290.cpp
void FUN_0042c450(Object_0042c450 *obj) {
    if (obj != NULL && obj->context == 0x16 && ((World_0042c450 *)WORLD)->level_objects[0x178].active != 0 && (obj->flags9cc & 1) != 0) {
        nuvec_s position = g_unk00909844;
        numtx_s matrix;
        EvalAnim((nuhspecial_s *)&((World_0042c450 *)WORLD)->level_objects[0x178], obj->anim_time, &matrix, 0);
        NuMtxRotateY(&matrix, obj->movement_angle + 0x8000);
        NuVecRotateY(&position, &position, obj->movement_angle);
        NuVecAdd(&position, &position, &obj->collision_position);
        NuMtxTranslate(&matrix, &position);
        NuSpecialDrawAtAlpha((nuhspecial_s *)&((World_0042c450 *)WORLD)->level_objects[0x178], &matrix, 0.5f);
    }
}

struct ADAPTIVEDIFFICULTY {
    i32 level;
    f32 accumulator;
    f32 time_elapsed;
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;

struct Unk_0042c6b0_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0042c6b0_s::Get() {
    return value;
}

struct Unk00acad34 {
    u8 pad0[0x78 - 0x0];
    i16 id_weirdo1; // 0x78
    i16 id_weirdo2; // 0x7a
};

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active; // 0x24
    f32 f28;    // 0x28
    u8 pad2c[0x30 - 0x2c];
    f32 position[3]; // 0x30
    i32 unknown_3c[5];
    i32 angle; // 0x50
    i32 unknown_54[3];
};

struct Cust006130b0Obj {
    u8 *saved;          // 0x00
    Unk00acad34 *chars; // 0x04
    i32 unknown_08[8];  // 0x08
    f32 f28;            // 0x28
    i32 f2c[2];         // 0x2c
    u8 pad34[0x40 - 0x34];
    i32 f40;    // 0x40
    f32 f44[2]; // 0x44
    i32 f4c[2]; // 0x4c
    i32 f54;    // 0x54
    u8 pad58[0x88 - 0x58];
    i32 f88; // 0x88
    u8 pad8c[0xd4 - 0x8c];
    i32 fd4[2];                          // 0xd4
    f32 mtx[32];                         // 0xdc, two matrices
    f32 f15c[2][4];                      // 0x15c
    i32 rot[6];                          // 0x17c, two sets of angles
    f32 f194[2];                         // 0x194
    CustomiserRecord00acaec0 records[2]; // 0x19c
    void *material;                      // 0x25c
    u32 buffer_start;                    // 0x260
    u32 buffer;                          // 0x264
    u32 buffer_end;                      // 0x268
    u32 load_state;                      // 0x26c
    u8 pad270[0x27c - 0x270];
    f32 f27c; // 0x27c
    i32 f280; // 0x280
    Cust006130b0Obj();
};

extern Cust006130b0Obj g_unk00936660;

static f32 NuSinApprox_0042c5a0(i32 angle) {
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

f32 Unk_InlineUser_0042c5a0(i32 angle) {
    return NuSinApprox_0042c5a0(angle);
}

static f32 NuCosApprox_0042c660(i32 angle) {
    return NuSinApprox_0042c5a0(angle + 0x4000);
}

f32 Unk_InlineUser_0042c660(i32 angle) {
    return NuCosApprox_0042c660(angle);
}

static void VuVecSet_0042c680(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0042c680(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0042c680(v, x, y, z, w);
}

// from lb1 legogame/unk_00431950.cpp
u8 *Unk_0042c6c0(void) {
    return ((u8 *)&g_unk00936660);
}

void AdaptiveDifficultyReset(void) {
    memset(&adaptivedifficulty, 0, sizeof(adaptivedifficulty));
    adaptivedifficulty.level = 0;
    adaptivedifficulty.accumulator = 0.5f;
    adaptivedifficulty.time_elapsed = 0.0f;
}

struct CHEAT_s;

i32 Cheat_IsOn(CHEAT_s *cheat);

extern "C" i32 GAMEDEMO;

extern "C" i32 BonusArea;

struct CHEAT_s;

extern CHEAT_s g_unk00909c28;

struct Unk431ac0Ctr {
    i32 i;
    f32 f;
    f32 g;
};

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

struct Unk431d20Options {
    u8 rumble_player1;
    u8 rumble_player2;
    u8 dolby_surround : 1;
    u8 flag2_1 : 1;
    u8 flag2_rest : 6;
    u8 sound_volume;
    u8 music_volume;
    u8 master_volume;
    u8 music_enabled;
    u8 option_0008;
    u8 option_0009;
    u8 pad9[0xb - 0x9];
    u8 widescreen;
    u8 brightness;
};

i32 NuVideoGetAspect(void);

// from lb1 legogame/unk_00431950.cpp
static void InitOptionsSaveDefaults_0042c900(Unk431d20Options *options) {
    i32 aspect = NuVideoGetAspect();

    options->rumble_player1 = 0;
    options->rumble_player2 = 0;
    options->dolby_surround = 0;
    options->music_volume = 10;
    options->sound_volume = 10;
    options->option_0008 = 0;
    options->option_0009 = 0;
    options->master_volume = 10;
    options->music_enabled = 1;
    if (aspect == 0 || aspect == 3) {
        options->widescreen = 0;
    } else {
        options->widescreen = 1;
    }
    options->brightness = 10;
}

void Unk_InlineUser_0042c900(Unk431d20Options *options) {
    InitOptionsSaveDefaults_0042c900(options);
}

extern CHEAT_s g_unk009098d8[71];

// The index of each cheat in the table at 0x936f10, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

extern CHEAT_s g_unk009099e8[54];

extern CHEAT_s g_unk009099e8[54];

extern CHEAT_s g_unk009099e8[54];

// from lb1 legogame/unk_00431950.cpp
f32 FUN_0042c7e0(ADAPTIVEDIFFICULTY *c) {
    if (c != 0 && Cheat_IsOn(&g_unk009099e8[48]) && BonusArea == 0 && GAMEDEMO == 0) {
        i32 inc;
        if (c->accumulator < 1.0f && c->accumulator > 1.0f - g_unk0090ca0c) {
            inc = 1;
        } else {
            inc = 0;
            if (!(c->accumulator > 0.0f && c->accumulator < g_unk0090ca0c + 0.0)) {
                return c->accumulator;
            }
        }
        c->time_elapsed += FRAMETIME;
        if (c->time_elapsed >= g_unk0090ca08) {
            c->accumulator = 0.5f;
            if (inc) {
                c->level += 1;
            } else {
                c->level += -1;
            }
            c->time_elapsed = 0.0f;
        }
    }
    return c->accumulator;
}
