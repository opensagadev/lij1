// legogame/dropinout.cpp: ported from lb1.

#include <new>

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
i32 g_unk00909754 = 3;
i32 g_unk00909758 = 1;
extern "C" {
    i8 DropInPendingPlayer = -1;
    i8 DropInConfigurationPlayer = -1;
}
u8 g_unk00909824[2] = {5, 5};
i16 g_unk00909828[2] = {-1, -1};

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004298f0(f32 *v, f32 a, i32 i) {
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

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
        u32 flags1fc_word;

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

// from saga-pc legogame/dropinout.cpp
extern "C" void CheckForPlayersTurnedOff() {
    i32 source_index;
    for (source_index = 0; source_index < 2; ++source_index) {
        Unk0042a1f0_Object *source = (Unk0042a1f0_Object *)Player[source_index];
        if (source != NULL && !(source->flags1fc_word & 0x1000)) {
            i32 target_index;
            for (target_index = 2; target_index < 8; ++target_index) {
                Unk0042a1f0_Object *target = (Unk0042a1f0_Object *)Player[target_index];
                if (target == NULL || (target->tag_flags & 2) || (target->flags1370 & 0x10000000) || target->context == 0x24 ||
                    target->context == 0x1f) {
                    continue;
                }
                if (target->ground_flags != 0 || (target->jump_state == 1 && target->character->game_character->hover_height > 0.0f)) {
                    TagCharacter((GameObject_s *)Player[source_index], (GameObject_s *)target, 1);
                }
            }
        }
    }
}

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
                Unk0042a1f0_Object *target = (Unk0042a1f0_Object *)Player[target_index];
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
