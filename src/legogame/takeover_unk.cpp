// legogame/takeover_unk.cpp: ported from lb1.
#include <new>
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

// A debug print, empty in the release build.
void Unk_004a5150(char *format, ...) {
}

#include "lb1/gameapi/timer_unk.h"

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern u32 g_unk00933128;
struct nuvec_s;
struct numtx_s;

i32 Customiser_GetSlotState_005f2af0(i32 i);

#include "lb1/gameapi/fade_unk.h"
extern i32 StartupGameFlag0;
extern "C" i32 Arcade;

#include <stddef.h>
extern TIMER JoinInTimer;

void ResetTimer(TIMER_s *timer, f32 reset_time);

typedef struct TIMER_s_491e00 {   // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER_491e00;

void ResetTimer(TIMER_491e00 *timer, f32 reset_time);

#include "lb1/gameapi/menu_unk.h"

// from saga-pc legogame/hub.cpp
extern "C" void PlaySfx(char *name, struct nuvec_s *position);

#include "lb1/gameapi/area_unk.h"

i32 InCollectList_Index(i32 id, void *list, i32 count);

extern "C" f32 FRAMETIME;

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
struct LEVELDATA_s;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct GameObject_s;
extern "C" GameObject_s *Player[8];

extern "C" void ReleaseTakeOver(GameObject_s *object, i32 a);
i32 RotDiff(u16 current, u16 target);
extern GAMECAMERA_s *GameCam;
extern i32 Arcade;
extern GameObject_s *player2;
i32 RotDiff(u16 current, u16 target);
extern GAMECAMERA_s *GameCam;
extern u32 g_unk00933128;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
struct AIANTINODE;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/leveldata_unk.h"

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

#include "legoapi/actions/movement/climbing.h"
struct AIPATHCNX_s;
extern GameObject_s *player;
extern "C" i32 HIGHGAMEOBJECT;

extern f32 FRAMETIME;

struct AISCRIPTPROCESS_s;
struct AICREATURE_s;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 FRAMETIME;
extern i32 HIGHGAMEOBJECT;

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

f32 Unk_InlineUser_004a5220(i32 angle) {
    return NuCosApprox(angle);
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

typedef void (*TagCallback)(GameObject_s *object);

struct TagFlags1fc {
    u32 low : 7;
    u32 player_active : 1;
    u32 ai_override_control : 1;
    u32 high : 23;
};

extern u8 g_unk00933dc4;
extern i32 g_unk00ace8f0;
struct Unklb1x0062bef0;
void Unk00609630_Init(Unklb1x0062bef0 *p);
void FUN_00484090(GameObject_s *p);
void FUN_0040e910(GameObject_s *o);
void SetPlayerControl(struct GameObject_s *object, i32 on);
void FUN_0041b480(GameObject_s *obj);
extern f32 TOGGLEHOLDTIME;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
extern f32 g_unk00938248;
extern GameObject_s *g_unk009c3084;
extern GameObject_s *g_unk009c3088;
extern f32 g_unk009c308c;
extern i32 g_unk009c3090;
void FUN_004c5b50(GameObject_s *obj_, i32 arg);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_0062dfd0(GameObject_s *object);
void Player_ResetContexts(struct GameObject_s *object);
extern f32 g_unk00938250;

// from lb1 batman/gameobjects_unk.cpp
i32 TagCode(GameObject_s *source_in, GameObject_s *destination_in, i32 takeover, i32 blend_camera, i32 unused) {
    GameObject_s *source = source_in;
    GameObject_s *destination = destination_in;
    GAMEPAD_s *source_pad;
    GAMEPAD_s *destination_pad;
    f32 source_keep_time;
    i32 source_hp;
    i32 destination_hp;
    u32 source_player;
    u32 destination_player;
    AISCRIPTPROCESS_s source_script;
    AISCRIPTPROCESS_s destination_script;
    u32 source_ai;
    u32 destination_ai;
    i32 player_index;
    f32 timer;
    u32 mask;
    void (*callback)(GameObject_s *object);
    if (g_unk00ace8f0 == 0) {
        source_pad = UAT(source, 0x1114, GAMEPAD_s *);
        destination_pad = UAT(destination, 0x1114, GAMEPAD_s *);
        source_keep_time = UAT(source, 0x11f8, f32);
        source_hp = UAT(source, 0x1523, i8);
        destination_hp = UAT(destination, 0x1523, i8);
        source_player = UAT(source, 0x1fc, TagFlags1fc).player_active;
        destination_player = UAT(destination, 0x1fc, TagFlags1fc).player_active;
        source_ai = 0;
        destination_ai = 0;
        if (takeover != 0) {
            source_script = UAT(source, 0x290, AISCRIPTPROCESS_s);
            destination_script = UAT(destination, 0x290, AISCRIPTPROCESS_s);
            source_ai = UAT(source, 0x1fc, TagFlags1fc).ai_override_control;
            destination_ai = UAT(destination, 0x1fc, TagFlags1fc).ai_override_control;
        } else {
            GameObject_s *source_rider = UAT(source, 0x1140, GameObject_s *);
            if (source_rider != 0 && UAT(source, 0x9c5, i8) != 0x3b) {
                source_hp = UAT(source_rider, 0x1523, i8);
            }
            GameObject_s *destination_rider = UAT(destination, 0x1140, GameObject_s *);
            if (destination_rider != 0 && UAT(destination, 0x9c5, i8) != 0x3b) {
                destination_hp = UAT(destination_rider, 0x1523, i8);
            }
        }
        Unk00609630_Init((Unklb1x0062bef0 *)((char *)source + 0xb40));
        Unk00609630_Init((Unklb1x0062bef0 *)((char *)destination + 0xb40));
        UAT(destination, 0x1114, GAMEPAD_s *) = source_pad;
        UAT(source, 0x1114, GAMEPAD_s *) = destination_pad;
        UAT(source, 0x11f8, f32) = UAT(destination, 0x11f8, f32);
        UAT(destination, 0x11f8, f32) = source_keep_time;
        void *coins = UAT(source, 0xb70, void *);
        UAT(source, 0xb70, void *) = UAT(destination, 0xb70, void *);
        UAT(destination, 0xb70, void *) = coins;
        player_index = UAT(source, 0x24c, i8);
        UAT(source, 0x24c, i8) = UAT(destination, 0x24c, i8);
        UAT(destination, 0x24c, i8) = player_index;
        timer = UAT(source, 0x123c, f32);
        UAT(source, 0x123c, f32) = UAT(destination, 0x123c, f32);
        UAT(destination, 0x123c, f32) = timer;
        void *los = UAT(source, 0xb74, void *);
        UAT(source, 0xb74, void *) = UAT(destination, 0xb74, void *);
        UAT(destination, 0xb74, void *) = los;
        FUN_00484090(source);
        FUN_00484090(destination);
        void *link = UAT(source, 0xb7c, void *);
        UAT(source, 0xb7c, void *) = UAT(destination, 0xb7c, void *);
        UAT(destination, 0xb7c, void *) = link;
        FUN_0040e910(source);
        FUN_0040e910(destination);
        mask = takeover != 0 ? 0x146fd : 0x46f8;
        u32 *a = &UAT(source, 0x1f8, u32);
        u32 *b = &UAT(destination, 0x1f8, u32);
        u32 saved = *a & mask;
        *a &= ~mask;
        *a |= *b & mask;
        UAT(destination, 0x1f8, u32) = (*b & ~mask) | (saved & mask);
        callback = UAT(source, 0x1328, TagCallback);
        UAT(source, 0x1328, TagCallback) = UAT(destination, 0x1328, TagCallback);
        UAT(destination, 0x1328, TagCallback) = callback;
        timer = UAT(source, 0x1498, f32);
        UAT(source, 0x1498, f32) = UAT(destination, 0x1498, f32);
        UAT(destination, 0x1498, f32) = timer;
        SetPlayerControl(source, destination_player);
        SetPlayerControl(destination, source_player);
        FUN_0041b480(source);
        if (takeover != 0) {
            if (UAT(source, 0x24c, i8) != -1) {
                Player[UAT(source, 0x24c, i8)] = source;
            }
            if (UAT(destination, 0x24c, i8) != -1) {
                Player[UAT(destination, 0x24c, i8)] = destination;
            }
        } else {
            UAT(source, 0x11c8, f32) = 0.0f;
            UAT(source, 0x11f4, f32) = TOGGLEHOLDTIME;
            UAT(source, 0x1374, u32) = (UAT(source, 0x1374, u32) & ~0x600000u) | 0x200;
            UAT(source, 0x1364, f32) = 0.0f;
            UAT(source, 0x1368, f32) = 0.0f;
            UAT(destination, 0x11c8, f32) = 2.0f;
            UAT(destination, 0x11f4, f32) = TOGGLEHOLDTIME;
            UAT(destination, 0x1374, u32) |= 0x200;
            NewBuzzFrames((nupad_s *)UAT(destination, 0x1114, GAMEPAD_s *)->bound_pad, 2, 0);
            if (UAT(source, 0x24c, i8) != -1) {
                Player[UAT(source, 0x24c, i8)] = source;
                if (UAT(source, 0x1140, GameObject_s *) != 0) {
                    UAT(source, 0x1522, u8) = UAT(UAT(UAT(source, 0x54, char *), 0x24, char *), 0x17c, u8);
                } else {
                    UAT(source, 0x1522, u8) = g_unk00933dc4;
                }
            } else {
                UAT(source, 0x1522, u8) = UAT(UAT(UAT(source, 0x54, char *), 0x24, char *), 0x17c, u8);
            }
            if (UAT(destination, 0x24c, i8) != -1) {
                Player[UAT(destination, 0x24c, i8)] = destination;
                if (UAT(destination, 0x1140, GameObject_s *) != 0) {
                    UAT(destination, 0x1522, u8) = UAT(UAT(UAT(destination, 0x54, char *), 0x24, char *), 0x17c, u8);
                } else {
                    UAT(destination, 0x1522, u8) = g_unk00933dc4;
                }
            } else {
                UAT(destination, 0x1522, u8) = UAT(UAT(UAT(destination, 0x54, char *), 0x24, char *), 0x17c, u8);
            }
            UAT(destination, 0x1523, i8) = source_hp;
            if (UAT(destination, 0x1523, i8) > UAT(destination, 0x1522, u8)) {
                UAT(destination, 0x1523, i8) = UAT(destination, 0x1522, u8);
            }
            if (UAT(destination, 0x1523, i8) == 0 && UAT(destination, 0x1522, u8) > 0) {
                UAT(destination, 0x1523, i8) = 1;
            }
            if (UAT(source, 0x1fc, TagFlags1fc).player_active) {
                UAT(source, 0x1523, i8) = destination_hp;
            } else if (UAT(UAT(source, 0x54, char *), 4, u8) & 0x20) {
                UAT(source, 0x1523, i8) = UAT(source, 0x129e, u8);
            } else {
                UAT(source, 0x1523, i8) = UAT(source, 0x1522, u8);
            }
        }
        UAT(destination, 0x1374, u32) &= ~0x600000u;
        UAT(destination, 0x1364, f32) = 0.0f;
        UAT(destination, 0x1368, f32) = 0.0f;
        UAT(destination, 0x9d0, f32) = g_unk00938248;
        if (source == g_unk009c3084 && destination != g_unk009c3088) {
            g_unk009c3084 = 0;
            g_unk009c308c = 0.0f;
            g_unk009c3088 = 0;
            g_unk009c3090 = 0;
        }
        if (takeover != 0) {
            void *script = (char *)destination + 0x290;
            if (AIScriptSetBaseScriptStateByName((struct AISCRIPTPROCESS_s *)script, "JustBeenTakenOver") != 0) {
                AIScriptProcess(UAT(WORLD, 0x2bc4, AISYS_s *), destination, (struct AISCRIPTPROCESS_s *)(struct AIPACKET_s *)script,
                                (struct AISCRIPTPROCESS_s *)script, FRAMETIME);
            }
            UAT(source, 0x290, AISCRIPTPROCESS_s) = destination_script;
            UAT(destination, 0x290, AISCRIPTPROCESS_s) = source_script;
            UAT(source, 0x344, u8) = UAT(&source_script, 0xb4, u8);
            UAT(destination, 0x344, u8) = UAT(&destination_script, 0xb4, u8);
            FUN_0041b480(source);
            UAT(source, 0x1fc, TagFlags1fc).ai_override_control = destination_ai;
            UAT(destination, 0x1fc, TagFlags1fc).ai_override_control = source_ai;
            FUN_004c5b50(source, 0);
            ReleaseBuildIt(source, 0);
            FUN_0062dfd0(source);
            Player_ResetContexts(source);
            if ((UAT(source, 0x1370, u8) & 0x40) == 0) {
                SetWeaponIn((struct gameobject_s *)source);
            }
            UAT(source, 0x1140, GameObject_s *) = destination;
            UAT(destination, 0x1140, GameObject_s *) = source;
            UAT(source, 0x1324, void *) = 0;
            UAT(destination, 0x1324, void *) = 0;
            UAT(source, 0x1144, GameObject_s *) = destination;
            UAT(source, 0x9c5, i8) = 0x3b;
            TakeOver_SetAction((char *)source, (char *)UAT(source, 0x1140, GameObject_s *));
            UAT(source, 0x1220, f32) = g_unk00938250;
            UAT(source, 0x94c, nuvec_s) = UAT(source, 0x5c, nuvec_s);
            if (blend_camera != 0) {
                GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
            }
            if (UAT(UAT(UAT(destination, 0x54, char *), 0x24, char *), 0x64, f32) > 0.0f) {
                UAT(destination, 0x6c, f32) -= (f64)UAT(UAT(UAT(source, 0x54, char *), 0x24, char *), 0x68, f32) * 0.5;
            }
        }
        return 1;
    }
    return 0;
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
        Unk_004a5150(((Unk004a5f40Character *)rider->p54)->file, ((Unk004a5f40Character *)object->p54)->file);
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

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *player;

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
        UAT(object, 0x5c, nuvec_s).y += NuSinApprox((i32)(fraction * 32768.0f)) * height;
        UAT(object, 0x58, u16) = UAT(object, 0x5a, u16) = UAT(object, 0x246, u16) =
            (u16)((1.0f - (NuSinApprox(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) * 0.5f) *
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

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
struct ACTIONINFO_s;
extern ACTIONINFO_s *APIActionInfo;
struct TagObj;
i32 TagHasEntry(TagObj *obj);
extern i32 MiniCutCam;
i32 ObjLandReady(GameObject_s *obj);
extern CHARCONTEXTINFO *CInfo;
i32 Grabber_IsActiveGrabber(GameObject_s *object);

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cc0(void) {
}

// from lb1 legogame/gameobjects_unk.cpp
void Unk_004a7cd0(i32 a, i32 b) {
}
