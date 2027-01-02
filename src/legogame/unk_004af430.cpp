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

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

SAGA_DEFINE_VUVEC_CONSTANTS()
char *g_unk00915e64 = "null.ico";
char g_unk00915e68[64] = "LEGO Star Wars Saga";
char *g_unk00915ea8 = "mem_card";
i32 g_unk00915eac = -1;
i32 g_unk00915eb0 = 1;

struct TrailerEntry {
    char *name;
    i16 *text_id;
    i32 unk8;
};

extern i16 g_unk009c51f0;
extern i16 g_unk009c5a78;

extern "C" {
    TrailerEntry g_unk00915eb4[4] = {{"demointro", &g_unk009c51f0}, {"batman"}, {"indy", &g_unk009c5a78}, {"tt"}};
}
i32 g_unk00915ee8 = 1;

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

struct AIPACKET_s;
extern i16 g_unk009c40b0;

f32 Condition_InHubArea(AISYS_s *sys, void *process, AIPACKET_s *packet, char *name, i32 value) {
    if (g_unk009c40b0 == value) {
        return 1.0f;
    }
    return 0.0f;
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

typedef void (*WorldCallback)(WORLDINFO_s *);
struct RailSys;

struct DebrisSysView {
    u8 pad0[8];

    struct {
        i32 effect;
        u8 pad4[0x14 - 4];
    } *entries; // 0x08
};

void FUN_0048c020(void);
void FUN_00598a70(WORLDINFO_s *world);
i32 CutScene_IsSkippable(i32 id);
extern i32 g_unk00ace880;
extern char *g_unk00ad2528;
extern i16 g_unk00908a14;
extern i16 g_unk00908a18;
void FUN_004b7740(void);

struct ProcessData004aee90 {
    f32 frame_time;       // 0x00
    i32 paused;           // 0x04
    void **pads;          // 0x08
    i32 controller_count; // 0x0c
};

void UpdateFrameCounters(void);
extern "C" void PortalDoors_Update(WORLDINFO_s *world);
void FUN_006c1450(i32 v);
struct Ai446990Sys;
void GameAISysStartFrame(Ai446990Sys *system);
extern "C" f32 AddCoinDelay[2];
extern i32 g_unk00933ea0;
void Shadow_SetMode(void);
void DoInput(WORLDINFO_s *world);
extern i32 memcard_autosaveenabled;
extern i32 memcard_autosavedisabled;
struct SUPERCOUNTER;
struct AREACUTSCENECHARACTER;
struct PLAYERITEMTYPESYS_s;

struct AREADATA_s {
    char dir[0x40];                                    // 0x00
    char file[0x20];                                   // 0x40
    i16 levels[0xc];                                   // 0x60
    i16 name_id;                                       // 0x78
    u8 minikits_required;                              // 0x7a
    u8 pad7b;                                          // 0x7b
    u32 flags;                                         // 0x7c
    u8 index;                                          // 0x80
    u8 level_count;                                    // 0x81
    i8 cheat;                                          // 0x82
    u8 super_counter_count;                            // 0x83
    struct SUPERCOUNTER *super_counters;               // 0x84
    u16 challenge_trial_time;                          // 0x88
    i8 episode_index;                                  // 0x8a
    u8 area_index;                                     // 0x8b
    i16 s8c;                                           // 0x8c
    i16 minikit_id;                                    // 0x8e
    u32 true_hero_targets[2];                          // 0x90
    i16 text_id;                                       // 0x98
    u8 text_line_count;                                // 0x9a
    u8 cutscene_character_count;                       // 0x9b
    struct AREACUTSCENECHARACTER *cutscene_characters; // 0x9c
    struct APICHARACTERMODELLIST_s *player_model_list; // 0xa0
    struct APICHARACTERMODELLIST_s *hub_model_list;    // 0xa4
    struct PLAYERITEMTYPESYS_s *player_item_types;     // 0xa8
    u32 coin_total;                                    // 0xac
    f32 icon_scale;                                    // 0xb0
};

extern LEVELDATA_s *NewLData;

struct FADEINFO_s {
    i32 mask;  // 0x00
    f32 fade;  // 0x04
    f32 rate;  // 0x08
    i32 busy;  // 0x0c
    u32 flags; // 0x10
};
class FadeBase;

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
extern i32 (*GamePads_IgnoreInputFn)(void);
extern i32 MiniCutCam;
extern i32 g_unk00ace8ec;
extern GAMEMENU_s GameMenu[10];
i32 MenuAutosaveBusyCheck(void);
struct menu_s;
typedef void (*MENUFN)(struct menu_s *menu);

typedef struct MENUFNINFO {
    i32 id;
    MENUFN enter_fn;
    MENUFN draw_fn;
    MENUFN update_fn;
    MENUFN exit_fn;
    i16 memory_x;
    i16 memory_y;
    u8 wrap_rows;
    i8 confirm_prompt;
    i8 cancel_prompt;
} MENUFNINFO;

extern MENUFNINFO MenuInfo[0x64];
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
struct STATUSPACKET_s;

struct STATUS_STAGE_s {
    void (*draw_callback)(STATUS_STAGE_s *stage, STATUSPACKET_s *packet,
                          i32 current); // 0x00
    void (*update_callback)(STATUS_STAGE_s *stage, STATUSPACKET_s *packet,
                            f32 elapsed);                                 // 0x04
    void (*skip_callback)(STATUS_STAGE_s *stage, STATUSPACKET_s *packet); // 0x08
    i32 type;                                                             // 0x0c
    i16 s10;                                                              // 0x10
    u8 shown;                                                             // 0x12
    u8 pad13[0x14 - 0x13];
    i32 state;    // 0x14
    f32 timer;    // 0x18
    f32 duration; // 0x1c
};
struct EDATA_s;
struct MISSIONDATA_s;

struct STATUSPACKET_s {
    void *lsw_packet;                                         // 0x00
    i32 (*init_callback)(void *world, STATUSPACKET_s *p);     // 0x04
    void *callback_8;                                         // 0x08
    void *callback_c;                                         // 0x0c
    void (*draw_background_callback)(STATUSPACKET_s *packet); // 0x10
    void (*area_callback)(struct AREADATA_s *area);           // 0x14
    void (*completed_callback)(STATUSPACKET_s *p);            // 0x18
    struct AREADATA_s *area;                                  // 0x1c
    struct EDATA_s *episode;                                  // 0x20
    u32 *score;                                               // 0x24
    struct MISSIONDATA_s *mission;                            // 0x28
    char rumble0[0x14];                                       // 0x2c
    char rumble1[0x14];                                       // 0x40
    f32 area_time;                                            // 0x54
    f32 collected_score;                                      // 0x58
    f32 true_hero_target;                                     // 0x5c
    u8 pad60[0x64 - 0x60];
    f32 true_hero_percent;    // 0x64
    f32 previous_best_time;   // 0x68
    f32 new_best_time;        // 0x6c
    f32 elapsed_time;         // 0x70
    f32 f74;                  // 0x74
    u32 previous_best_score;  // 0x78
    u32 new_best_score;       // 0x7c
    u32 original_score;       // 0x80
    u32 reward_score;         // 0x84
    u32 time_reward_score;    // 0x88
    u32 final_reward_score;   // 0x8c
    u32 coins_remaining[2];   // 0x90
    u32 coins_collected[2];   // 0x98
    i32 new_minikits;         // 0xa0
    i32 fa4;                  // 0xa4
    u32 fa8;                  // 0xa8
    i16 player_models[2];     // 0xac
    u8 player_active[2];      // 0xb0
    u8 challenge_state;       // 0xb2
    u8 mission_state;         // 0xb3
    f32 superstory_time;      // 0xb4
    u32 superstory_score;     // 0xb8
    u8 status_flags;          // 0xbc
    u8 minikit_count;         // 0xbd
    u8 minikit_current;       // 0xbe
    u8 stage_count;           // 0xbf
    i8 current;               // 0xc0
    char padc7;               // 0xc1
    u8 choice;                // 0xc2
    u8 newly_completed;       // 0xc3
    u8 previous_completion;   // 0xc4
    u8 previous_gold_bricks;  // 0xc5
    u8 displayed_gold_bricks; // 0xc6
    u8 completion_shown;      // 0xc7
    i8 pending_area;          // 0xc8
    u8 padc9[0xd0 - 0xc9];
    i8 stage_types[0x28];   // 0xd0
    u8 stage_enabled[0x28]; // 0xf8
    i8 chapter;             // 0x120
    char pad121;            // 0x121
    i16 area_id;            // 0x122
    i16 next_area;          // 0x124
    u8 pad126[0x12c - 0x126];
    i8 episode_id; // 0x12c
    u8 pad12d[0x130 - 0x12d];
    STATUS_STAGE_s *previous2;  // 0x130
    STATUS_STAGE_s *stage;      // 0x134
    STATUS_STAGE_s *next_stage; // 0x138
    u8 pad13c[0x140 - 0x13c];
    i16 messages[16]; // 0x140
};

extern STATUSPACKET_s g_unklb1x00ad08a8;
extern GameObject_s *Player[8];
extern "C" void PauseGame(i32 pad_index);

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};

extern GAMEPAD_s GamePad[64];
extern f32 FRAMETIME;

struct GameThingslb1x004afd60 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void ProcessThings(void *p);
    virtual void RenderThings(void *p);
};
struct GameThingManager;
extern GameThingManager *g_sfxThingManager;
extern "C" i32 NOSOUND;
extern "C" void NuSound3SetDPL(i32 dolby_surround, i32 a);

struct Optionslb1x004aee90 {
    u8 rumble[2]; // 0x00
    u8 dolby_surround : 1;
    u8 b1 : 7;
    u8 pad3[0x6 - 0x3];
    u8 music_volume;  // 0x06
    u8 music_enabled; // 0x07
    u8 pad8[0xc - 0x8];
    u8 widescreen; // 0x0c
};

struct Save4_lb1x00434120 {
    i32 a;            // 0x00
    u8 sound_volume;  // 0x04
    u8 music_volume;  // 0x05
    u8 master_volume; // 0x06
    u8 music_enabled; // 0x07
    i32 c;            // 0x08
    u8 widescreen;    // 0x0c
};

extern Save4_lb1x00434120 TempOptions;

struct OPTIONSSAVE_s {
    i32 field_0;      // 0x00
    u8 sfx_volume;    // 0x04
    u8 music_volume;  // 0x05
    u8 master_volume; // 0x06
    u8 music_enabled; // 0x07
    i32 field_8;      // 0x08
    u8 widescreen;    // 0x0c
    u8 brightness;    // 0x0d
};

struct SC_LEVELSAVE {
    char minikit_names[10][8]; // 0x00
    u8 minikit_count;          // 0x50
    u8 pad51[0x54 - 0x51];
};

struct EPISODESAVE_s {
    f32 superstory_time_limit;   // 0x00
    i32 superstory_score_target; // 0x04

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x08
};

struct CUSTOMISERSLOT_s {
    u8 pad0[0x14 - 0x0];
    char name[0x20];   // 0x14
    u8 use_saved_name; // 0x34
    u8 b35;            // 0x35
    u8 b36;            // 0x36
    u8 b37;            // 0x37
};

struct MISSIONSAVE_s {
    f32 best_times[20]; // 0x00
    u8 completed[20];   // 0x50
};

struct GAMESAVE_s {
    u8 b0; // 0x00
    u8 pad1[0x9a5689 - 0x1];
    u8 adaptive_difficulty;   // 0x9a5689
    u8 b9a568a;               // 0x9a568a
    OPTIONSSAVE_s options;    // 0x9a568b
    SC_LEVELSAVE levels[365]; // 0x9a569b
    u8 pad9ace5f[0x9aceb4 - 0x9ace5f];
    AREASAVE_s areas[72]; // 0x9aceb4
    u8 pad9ad214[0x9ad334 - 0x9ad214];
    EPISODESAVE_s episodes[6]; // 0x9ad334
    u32 shop_hints[2];         // 0x9ad37c
    u32 shop_characters[4];    // 0x9ad384
    u32 shop_cheats[3];        // 0x9ad394
    u32 shop_gold_bricks[1];   // 0x9ad3a0
    u32 shop_suits[3];         // 0x9ad3a4
    u32 item_mask;             // 0x9ad3b0
    u32 cheats_on[3];          // 0x9ad3b4
    u32 coins;                 // 0x9ad3c0
    u16 completion_points;     // 0x9ad3c4
    u8 gold_bricks;            // 0x9ad3c6
    u8 pad9ad3c7;              // 0x9ad3c7
    u8 hub_flags;              // 0x9ad3c8
    u8 b9ad3c9;                // 0x9ad3c9
    u8 minikits_completed;     // 0x9ad3ca
    u8 pad9ad3cb;              // 0x9ad3cb
    u8 true_hero_count[2];     // 0x9ad3cc
    u8 pad9ad3ce[0x9ad3d0 - 0x9ad3ce];
    u8 minikits_bought; // 0x9ad3d0
    u8 b9ad3d1;         // 0x9ad3d1
    u8 pad9ad3d2[0x9ad3d4 - 0x9ad3d2];
    f32 game_time;                  // 0x9ad3d4
    CUSTOMISERSLOT_s customiser[2]; // 0x9ad3d8
    MISSIONSAVE_s missions;         // 0x9ad450
    u8 characters[0x7e0c - 0x7cc4]; // 0x9ad4b4
    u8 longest_combo;               // 0x9ad5fc
    u8 pad9ad5fd[0x9ad600 - 0x9ad5fd];
    u16 super_counters[4]; // 0x9ad600
};
struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;
extern struct GAMECAMERA_s *GameCam;
extern "C" void NuSound3Update();
void UpdateLevelSfx(WORLDINFO_s *world, i32 paused);
extern "C" void NuSound3SetRumblePads(void *pad0, void *pad1);
extern "C" void NuSound3UpdateRumble(f32 frame_time);
void SoundUpdate(f32 frame_time);
struct Unk5a0880Obj;
struct MusicOptionslb1x005a0ad0;
extern "C" void ProcessMusicChanges(Unk5a0880Obj *level, MusicOptionslb1x005a0ad0 *options);
extern "C" i32 screendump;
extern "C" u8 IsGrabbingScreen(void);
void SetUnk00978700(f32 v);
void SetUnk00978258(u16 v);
void SetUnk029f3be0(i32 v);

struct NuCamlb1x004aee90 {
    numtx_s mtx; // 0x00
};
struct nucamera_s;
extern "C" nucamera_s *pNuCam;

struct SOCKROT_s {
    u16 x; // 0x00
    u16 y; // 0x02
};
typedef struct SOCKROT_s SOCKROT;

struct SOCKPOSITION_s {
    u8 unknown_0;              // 0x00
    i8 sock_index;             // 0x01
    i16 segment;               // 0x02
    f32 ratio;                 // 0x04
    NUVEC midpoint;            // 0x08
    NUVEC camera_position;     // 0x14
    SOCKROT camera_rotation;   // 0x20
    SOCKROT midpoint_rotation; // 0x24
    i16 next_segment;          // 0x28
    i8 candidate_count;        // 0x2a
    u8 flags;                  // 0x2b
    f32 distance;              // 0x2c
    f32 normalized_distance;   // 0x30
    u32 candidate_mask;        // 0x34
};
typedef struct SOCKPOSITION_s SOCKPOSITION;

struct GAMECAMERA_s {
    SOCKPOSITION sock_position;       // 0x00
    NUMTX mtx;                        // 0x38
    NUMTX target_mtx;                 // 0x78
    NUMTX render_mtx;                 // 0xb8
    NUVEC shaken_right;               // 0xf8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 unknown_170[0xc];              // 0x170
    NUVEC blend_end_target;           // 0x17c
    NUVEC blend_destination_target;   // 0x188
    NUVEC shake_offset;               // 0x194
    NUVEC shake_direction;            // 0x1a0
    NUVEC shake_target;               // 0x1ac
    i32 seek_override;                // 0x1b8
    f32 blend_time;                   // 0x1bc
    f32 blend_duration;               // 0x1c0
    f32 blend_curve;                  // 0x1c4
    f32 judder_time;                  // 0x1c8
    f32 judder_duration;              // 0x1cc
    f32 shake_amplitude;              // 0x1d0
    f32 shake_intensity;              // 0x1d4
    f32 shake_decay;                  // 0x1d8
    f32 shake_freq;                   // 0x1dc
    f32 position_seek;                // 0x1e0
    f32 angle_seek;                   // 0x1e4
    f32 pullback_target;              // 0x1e8
    f32 pullback;                     // 0x1ec
    f32 lateral_target;               // 0x1f0
    f32 lateral;                      // 0x1f4
    i32 pitch;                        // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    i32 roll;              // 0x200
    u16 blend_start_pitch; // 0x204
    u8 pad206[0x21e - 0x206];
    u16 desired_pitch;         // 0x21e
    u16 blend_start_yaw;       // 0x220
    u16 desired_yaw;           // 0x222
    u16 blend_start_roll;      // 0x224
    u16 desired_roll;          // 0x226
    u8 judder_reverse;         // 0x228
    u8 judder_axis;            // 0x229
    u8 reset_blend;            // 0x22a
    u8 blend_mode;             // 0x22b
    i8 mode;                   // 0x22c
    i8 previous_mode;          // 0x22d
    i8 previous_camera_mode;   // 0x22e
    u8 unknown_22f;            // 0x22f
    f32 unknown_230[4];        // 0x230
    f32 look_pitch_target;     // 0x240
    f32 look_yaw_target;       // 0x244
    f32 look_pitch;            // 0x248
    f32 look_yaw;              // 0x24c
    f32 adjusted_pitch_offset; // 0x250
    f32 adjusted_yaw_offset;   // 0x254
};

void NuCameraSet(i32 a);
struct NUCAMERA;
void FUN_004b39e0(GAMEPAD_s *pad, i32 check_buttons);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void FUN_00579810(i32 a);
void rtlFrameUpdate(f32 frame_time);
extern "C" i32 DoubleScore;
extern "C" void SetTexAnimSignals(void);
void CutScenes_Start(WORLDINFO_s *world);
void CutScenes_Update(WORLDINFO_s *world, i32 arg);
struct ADAPTIVEDIFFICULTY;
f32 FUN_0042c7e0(ADAPTIVEDIFFICULTY *c);

struct ADAPTIVEDIFFICULTY {
    i32 level;        // 0x00
    f32 accumulator;  // 0x04
    f32 time_elapsed; // 0x08
};

extern ADAPTIVEDIFFICULTY adaptivedifficulty;
void SockSlotsFixup(WORLDINFO_s *owner);
void TerrainPlatformOldUpdate(void);
struct GIZFLOW;
struct Cutlb1x004aee90;

struct Cutlb1x004aee90 {
    u8 pad0[0x50 - 0x0];
    u32 b0 : 17;
    u32 giz_flow : 1;
    u32 b18 : 14;
};
struct CUTINFO_s;
extern "C" CUTINFO_s *CutStopInfo;
void ProcessGizFlow(struct GIZFLOW *system, f32 delta_time);
struct ai_control_system_s;
void FUN_00444440(struct ai_control_system_s *system);
extern "C" void NuGScnUpdate(void *scene, f32 delta);
struct GAMEANIMSYS_s;
void GameAnimSys_Update(GAMEANIMSYS_s *system);
void edanimUpdateObjects(f32 elapsed);
extern i32 Grass_Available;
struct NuWVec;
void NuWindUpdateArray(NuWVec **positions);
extern "C" void NuFadeObjUpdateArray(nuvec_s **positions);
struct RtlUpdView;
void FUN_00584610(RtlUpdView *view, f32 v);
struct RTL_SET;
struct Unk6390d0Sys;
void FUN_0060e8d0(Unk6390d0Sys *sys);
void FUN_0060d2f0(i32 a, i32 b);
struct Unk5f3600Set;
void Unk_005d7690(Unk5f3600Set *set);
void Grabber_Update(struct WORLDINFO_s *world);
struct TRAFFICANIMSYS_s;
extern "C" void TrafficAnimSys_Update(struct TRAFFICANIMSYS_s *system);
struct BDSYS_s;
void FUN_0040ca30(BDSYS_s *sys);
void GizmoSysEarlyUpdate(struct GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void PartsRunCallback_0057a730(f32 frame_time);
extern "C" void TerrainPlatformNewUpdate(void);
extern "C" void UpdateSpecialSfx(WORLDINFO_s *world);
void Teleports_ClearE8(WORLDINFO_s *world);
void FUN_005d4430(void);
extern f32 g_unk00a927dc[2];
extern i32 g_unk00ad1c98;
extern i32 g_unk00acc3bc;
void FUN_004360e0(void);
void UpdateGameObjects(WORLDINFO_s *world);
extern "C" void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetShoveSystem(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unklb1x00935f10[71];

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

void FloorTarget_Update(void);
void FUN_006199a0(void);
extern i32 g_unklb1x00ac63a8;
extern f32 g_unklb1x009c2500;
void FUN_00644180(WORLDINFO_s *world);
struct level_sfx_pulse_prefix_s;
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;
extern "C" void Pulses_Update(LEVEL_SFX_PULSE *system);
void FUN_005bcd10(WORLDINFO_s *world);
void FUN_0040fd20(WORLDINFO_s *pl);
void UpdateCables();
struct Unklb1x0060eee0Obj;
extern "C" void FUN_005f1b80(Unklb1x0060eee0Obj *obj);
struct BTWorld_s;
void Bolts_Update(struct BTWorld_s *world);
void UpdateParts(f32 time);
extern f32 brickimpactwait;
extern f32 g_unk009c1f40;
extern f32 g_unk009c462c;
extern "C" f32 TerrainChatterWait;
extern f32 g_unk009bbe78;
extern f32 g_unk009bbe7c;
void UpdateExplosions(void);
void FUN_0060df70(i32 effect0, i32 effect1, i32 count);
extern "C" void UpdateRepeatSfx(void);
void GizmoSysLateUpdate(struct GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
struct RAILSYS_s;
void RailSys_Update(RAILSYS_s *sys, f32 blend);
void FUN_00638340(WORLDINFO_s *obj);
struct Listlb1x00430f60;
void FUN_lb1x00430ff0(struct Listlb1x00430f60 *l, f32 dt);
void UpdateRadios();
void FUN_005f8430(f32 elapsed);
void Cheats_Update(void);
struct LightningManager;

struct LIGHTNINGCUTSTRIKE {
    u8 on; // 0x00
    u8 pad1[0x4 - 0x1];
    i32 frame;       // 0x04
    nuhspecial_s sp; // 0x08
    u8 pad14[0x18 - 0x14];
};

struct LightningManager {
    u8 strikes; // 0x00, left

    union {
        u8 flags; // 0x01

        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1; // strikes by itself
            u8 b5 : 1;
            u8 b6 : 2;
        };

        u8 low2 : 2;
    };

    i8 special_count;                   // 0x02
    i8 cut_strike_count;                // 0x03
    nuhspecial_s *special;              // 0x04, the one shown
    nuhspecial_s specials[16];          // 0x08
    LIGHTNINGCUTSTRIKE cut_strikes[32]; // 0xc8
    f32 flash_time;                     // 0x3c8, left
    f32 flash_duration;                 // 0x3cc
    f32 hold_time;                      // 0x3d0, left
    f32 hold_duration;                  // 0x3d4
    f32 wait_time;                      // 0x3d8, until the next by itself
    numtl_s *mtl_a;                     // 0x3dc
    numtl_s *mtl_b;                     // 0x3e0

    LightningManager();
    void Init();
    static void Lightning_Configure(struct WORLDINFO_s *world, char *buffer);
    int Add(void *frame, nuhspecial_s *sp);
    int AddId(void *frame);
    void AddHidden(struct WORLDINFO_s *world, char *name);
    void Reset();
    void Start(LIGHTNINGCUTSTRIKE *strike);
    nuhspecial_s *Pick();
    void Strike(i32 hold, i32 bit);
    void Set(i32 unused, i32 randomise, i32 flag);
    void SetAutomatic(i32 on);
    i32 IsIdle();
    void Trigger();
    void UpdateAutomatic();
    void Update();
    void Render();
    void Destroy();
    void DestroyMtls();
};

void FUN_00434bb0(void);
struct RIPPLE_SET;
void UpdateRippleSet(RIPPLE_SET *set);
extern RIPPLE_SET *g_unk009bbccc;
void FUN_006318a0(WORLDINFO_s *o, i32 i);
void SetUnk009786fc(int v);
void MoveGameCamera(GAMECAMERA_s *camera);
extern "C" void GameObjectToCameraDistances();
extern "C" void SetCameraMatrices(void);
extern "C" void UpdateStreaks(f32 dt);
extern "C" LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern "C" LEVELDATA_s *CREDITS_LDATA;
extern "C" void BackDrop_Update(f32 dt);
void FUN_005b4860(WORLDINFO_s *w);
extern "C" void UpdateCutBorders(void);
void NuTexUnk006bdae0(float f);
void NuTexUnk006bd6e0();
void FUN_005968b0(WORLDINFO_s *world, f32 *game_time);
void FUN_004dcd00(void);
struct LEVEL_DISPLAY_unk;
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours);
extern "C" i32 back_rgba[2];
extern AREADATA_s *ADataList;
void NeedScreenGrab(i32 needed);
extern i32 SuperStory;
extern i32 g_unk00ace83c;
extern i32 (*g_unk0091a974)(void);
extern i32 (*g_unk0091a970)(void);

// from lb1 batman/unk_004aed90.cpp
static void NuMainUpdateFrame(WORLDINFO_s *world, i32 *frame_flag) {
    GameObject_s *object;
    LEVELDATA_s *level;
    i32 i;
    WorldCallback callback;
    void *wind_objects[8];
    void *pads[2];
    ProcessData004aee90 packet;

    UpdateFrameCounters();
    PortalDoors_Update(world);
    FUN_006c1450(g_unk00915ee8);
    if (Paused == 0) {
        GameAISysStartFrame(UAT(world, 0x2bc4, Ai446990Sys *));
    }
    AddCoinDelay[1] = 0.0f;
    AddCoinDelay[0] = 0.0f;
    g_unk00933ea0 = -1;
    Shadow_SetMode();
    FUN_0048c020();
    FUN_00598a70(WORLD);
    if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0 &&
        (world == 0 || UAT(world, 0x130, void *) == 0 || !(UAT(UAT(world, 0x130, void *), 0x7c, u32) & 2)) && NewMode == 0 &&
        NewLData == 0 && FadeSys.fade == 0.0f && editor_active == 0 && (GamePads_IgnoreInputFn == 0 || GamePads_IgnoreInputFn() == 0)) {
        if ((CUTSTOPGAME == 0 || CutScene_IsSkippable(g_unk00ace880) != 0) && MiniCutCam == 0 && g_unk00ace8ec == 0) {
            if (GameMenu[GameMenuLevel].menu != -1) {
                if (MenuAutosaveBusyCheck() == 0 && MenuInfo[GameMenu[GameMenuLevel].menu].id != 1 &&
                    MenuInfo[GameMenu[GameMenuLevel].menu].id != 4) {
                    NewMenuBatte(0x3f3, 0, -1);
                } else {
                    memcard_autosavedisabled = 0;
                    memcard_autosaveenabled = 0;
                }
            } else if (world != 0 && UAT(UAT(world, 0x12c, LEVELDATA *), 0x64, u32) & 0x400) {
                if (UAT(g_unk00ad2528, 0xc, i32) == 0xb) {
                    NewMenuBatte(0x3f3, 0, -1);
                }
            } else if (Paused == 0) {
                for (i = 0; i < 2; ++i) {
                    object = Player[i];
                    if (object != 0 && ((UAT(object, 0x1fc, u32) >> 7) & 1)) {
                        PauseGame(UAT(object, 0x1114, GAMEPAD_s *) - GamePad);
                        break;
                    }
                }
            }
        }
    }
    pads[0] = GamePad->bound_pad;
    pads[1] = GamePad[1].bound_pad;
    packet.frame_time = FRAMETIME;
    packet.paused = Paused;
    packet.pads = pads;
    packet.controller_count = 2;
    ((GameThingslb1x004afd60 *)g_sfxThingManager)->ProcessThings(&packet);
    if (NOSOUND == 0) {
        if (Paused != 0 && GameMenu[GameMenuLevel].menu == 4) {
            NuSound3SetDPL(UAT(&TempOptions, 2, u8) & 1, 0);
        } else {
            NuSound3SetDPL(UAT(&Game, 6, u8) & 1, 0);
        }
        NuSound3Update();
        UpdateLevelSfx(world, Paused);
        NuSound3SetRumblePads(
            UAT(&Game, 4, u8) != 0 && Player[0] != 0 && (UAT(Player[0], 0x1fc, u32) & 0x80) ? UAT(Player[0], 0x1114, GAMEPAD_s *)->bound_pad
                                                                                            : 0,
            UAT(&Game, 5, u8) != 0 && Player[1] != 0 && (UAT(Player[1], 0x1fc, u32) & 0x80) ? UAT(Player[1], 0x1114, GAMEPAD_s *)->bound_pad
                                                                                            : 0);
        NuSound3UpdateRumble(FRAMETIME);
        SoundUpdate(FRAMETIME);
        ProcessMusicChanges((Unk5a0880Obj *)UAT(world, 0x12c, LEVELDATA *), (MusicOptionslb1x005a0ad0 *)((u8 *)&Game + 4));
    }
    for (i = 0; i < 8; ++i) {
        if (Player[i] != 0) {
            wind_objects[i] = &UAT(Player[i], 0x19c, nuvec_s);
        } else {
            wind_objects[i] = 0;
        }
    }
    if (Paused != 0 && screendump == 0 && !IsGrabbingScreen()) {
        SetUnk00978700(0.0f);
        SetUnk00978258(2);
        SetUnk029f3be0(1);
        ((NuCamlb1x004aee90 *)pNuCam)->mtx = UAT(GameCam, 0xb8, NUMTX);
        NuCameraSet((i32)((NUCAMERA *)pNuCam));
        FUN_004b39e0(GamePad, 1);
        for (i = 0; i < 2; ++i) {
            object = Player[i];
            if (object != 0) {
                UpdateCoinPacket(UAT(object, 0xb70, struct COINPACKET_s *), ((UAT(object, 0x1fc, u32) >> 7) & 1), UAT(object, 0x24c, i8));
            }
        }
        FUN_00579810(1);
    } else {
        SetUnk029f3be0(0);
        rtlFrameUpdate(FRAMETIME);
        DoubleScore = 0;
        SetTexAnimSignals();
        SetUnk00978258(0xffff);
        CutScenes_Start(world);
        CutScenes_Update(world, Paused != 0 && !IsGrabbingScreen());
        FUN_0042c7e0(&adaptivedifficulty);
        if (UAT(UAT(world, 0x12c, LEVELDATA *), 0x64, u32) & 8) {
            TerrainPlatformOldUpdate();
        }
        ProcessGizFlow(UAT(world, 0x2adc, struct GIZFLOW *), FRAMETIME);
        if (UAT(world, 0x474c, struct ai_control_system_s *) != 0) {
            FUN_00444440(UAT(world, 0x474c, struct ai_control_system_s *));
        }
        if (UAT(world, 0x140, nugscn_s *) != 0) {
            NuGScnUpdate(UAT(world, 0x140, nugscn_s *), FRAMETIME * 60.0f);
        }
        GameAnimSys_Update(UAT(world, 0x2968, GAMEANIMSYS_s *));
        edanimUpdateObjects(FRAMETIME);
        if (Grass_Available != 0) {
            NuWindUpdateArray((NuWVec **)wind_objects);
            NuFadeObjUpdateArray((nuvec_s **)wind_objects);
        }
        FUN_00584610(UAT(world, 0x2ac4, RtlUpdView *), FRAMETIME);
        FUN_0060e8d0(UAT(world, 0x2bb8, Unk6390d0Sys *));
        FUN_0060d2f0(g_unk00908a18, g_unk00908a14);
        Unk_005d7690(UAT(WORLD, 0x5324, Unk5f3600Set *));
        Grabber_Update(world);
        TrafficAnimSys_Update(UAT(world, 0x5278, TRAFFICANIMSYS_s *));
        FUN_0040ca30(UAT(world, 0x527c, BDSYS_s *));
        GizmoSysEarlyUpdate(UAT(world, 0x2ad8, GIZMOSYS_s *), world, FRAMETIME);
        PartsRunCallback_0057a730(FRAMETIME);
        callback = UAT(UAT(world, 0x12c, char *), 0x74, WorldCallback);
        if (callback != 0) {
            callback(world);
        }
        if (UAT(UAT(world, 0x12c, LEVELDATA *), 0x64, u32) & 8) {
            TerrainPlatformNewUpdate();
        }
        UpdateSpecialSfx(world);
        Teleports_ClearE8(world);
        FUN_005d4430();
        if (g_unk00a927dc[0] > 0.0f) {
            g_unk00a927dc[0] -= FRAMETIME;
        }
        if (g_unk00a927dc[1] > 0.0f) {
            g_unk00a927dc[1] -= FRAMETIME;
        }
        g_unk00ad1c98 = 0;
        g_unk00acc3bc = 0;
        if (CUTSTOPGAME == 0) {
            FUN_004360e0();
            UpdateGameObjects(world);
        } else {
            for (i = 0; i < 8; ++i) {
                object = Player[i];
                if (object != 0 && ((UAT(object, 0x1fc, u32) >> 7) & 1) && UAT(object, 0x1114, GAMEPAD_s *)->bound_pad != 0) {
                    UpdateRumble((RUMBLE_PACKET_RESOURCE *)((u8 *)UAT(object, 0x1114, GAMEPAD_s *) + 0x40));
                }
            }
        }
        ResetShoveSystem();
        if (CUTSTOPGAME == 0) {
            if (Cheat_IsOn(&g_unk00909c28) == 0) {
                UAT(&adaptivedifficulty, 4, f32) = 0.0f;
            }
            FloorTarget_Update();
            FUN_006199a0();
            FUN_00644180(world);
            Pulses_Update(UAT(world, 0x5154, LEVEL_SFX_PULSE *));
            FUN_005bcd10(world);
            FUN_0040fd20(world);
            UpdateCables();
            FUN_005f1b80((Unklb1x0060eee0Obj *)world);
            Bolts_Update((BTWorld_s *)world);
            UpdateParts(FRAMETIME);
            if (brickimpactwait > 0.0f) {
                brickimpactwait -= FRAMETIME;
            }
            if (g_unk009c1f40 > 0.0f) {
                g_unk009c1f40 -= FRAMETIME;
            }
            if (g_unk009c462c > 0.0f) {
                g_unk009c462c -= FRAMETIME;
            }
            if (TerrainChatterWait > 0.0f) {
                TerrainChatterWait -= FRAMETIME;
            }
            if (g_unk009bbe78 > 0.0f) {
                g_unk009bbe78 -= FRAMETIME;
            }
            if (g_unk009bbe7c > 0.0f) {
                g_unk009bbe7c -= FRAMETIME;
            }
            UpdateExplosions();
            FUN_0060df70(UAT(world, 0x138, DebrisSysView *)->entries[39].effect, UAT(world, 0x138, DebrisSysView *)->entries[40].effect,
                         180);
            UpdateRepeatSfx();
            GizmoSysLateUpdate(UAT(world, 0x2ad8, GIZMOSYS_s *), world, FRAMETIME);
            RailSys_Update((RAILSYS_s *)UAT(world, 0x521c, RailSys *), FRAMETIME);
            FUN_00638340(world);
            UpdateRadios();
            FUN_005f8430(FRAMETIME);
            Cheats_Update();
            FUN_004b7740();
        }
        FUN_004b39e0(GamePad, 1);
        FUN_00579810(0);
        if (CUTSTOPGAME == 0) {
            FUN_00434bb0();
        }
        UpdateRippleSet(g_unk009bbccc);
        FUN_006318a0(world, 0x7d);
        SetUnk00978700(1.0f);
        SetUnk009786fc(0xffff);
        MoveGameCamera(GameCam);
        GameObjectToCameraDistances();
        SetCameraMatrices();
        if (CUTSTOPGAME == 0) {
            UpdateStreaks(FRAMETIME);
        }
        if ((UAT(world, 0x130, void *) != 0 && UAT(UAT(world, 0x130, void *), 0x7c, u32) & 0x40) ||
            UAT(world, 0x12c, LEVELDATA *) == TITLES_LDATA || UAT(world, 0x12c, LEVELDATA *) == STATUS_LDATA ||
            UAT(UAT(world, 0x12c, LEVELDATA *), 0x64, u32) & 0x400 || UAT(world, 0x12c, LEVELDATA *) == CREDITS_LDATA) {
            BackDrop_Update(FRAMETIME);
        }
    }
    callback = UAT(UAT(world, 0x12c, char *), 0x7c, WorldCallback);
    if (callback != 0) {
        callback(world);
    }
    FUN_005b4860(world);
    UpdateCutBorders();
    if (Paused != 0 && editor_active == 0) {
        NuTexUnk006bdae0(0.0f);
    } else {
        NuTexUnk006bdae0(FRAMETIME / (1.0f / 60.0f));
    }
    NuTexUnk006bd6e0();
    FUN_005968b0(world, (f32 *)((u8 *)&Game + 0x7d4c));
    FUN_004dcd00();
    *frame_flag = 0;
    GameDisplaySettings((LEVEL_DISPLAY_unk *)(UAT(world, 0x12c, char *) + 0x90), back_rgba);
    if ((NewMode == 0 && NewLData == 0) || FadeSys.fade != 0.0f) {
        return;
    }
    level = UAT(world, 0x12c, LEVELDATA *);
    if (level != 0 && UAT(level, 0x64, u32) & 0x400 && (UAT(NewLData, 0x64, u32) & 0x1000000) == 0 && UAT(NewLData, 0xab, i8) != -1 &&
        !(UAT(ADataList, UAT(NewLData, 0xab, i8) * 0xac + 0x7c, u32) & 2)) {
        FadeSys.fade = 1.0f;
        NeedScreenGrab(0);
        return;
    }
    if (FadeSys.current == -1 || (NewLData != 0 && UAT(WORLD, 0x12c, LEVELDATA *) != NewLData && (UAT(NewLData, 0x64, u32) & 0x1000000))) {
        FADETYPE fade_type;

        if ((UAT(WORLD, 0x12c, LEVELDATA *) != 0 && NewLData != 0 && UAT(WORLD, 0x12c, LEVELDATA *) != NewLData &&
             (NewLData == TITLES_LDATA || UAT(WORLD, 0x12c, LEVELDATA *) == TITLES_LDATA || NewLData == CREDITS_LDATA ||
              (SuperStory != 0 && UAT(UAT(WORLD, 0x12c, LEVELDATA *), 0x64, u32) & 0x400 &&
               UAT(ADataList, UAT(NewLData, 0xab, i8) * 0xac + 0x7c, u32) & 2)) &&
             g_unk00ace83c == 0) ||
            (NewLData != 0 && UAT(NewLData, 0xab, i8) != UAT(WORLD, 0x124, i32) &&
             (SuperStory == 0 || UAT(UAT(WORLD, 0x130, void *), 0x7c, u32) & 2) && g_unk00ace83c == 0)) {
            fade_type.type = g_unk0091a974();
            FadeSys.SetFade(fade_type, 0);
        } else {
            fade_type.type = g_unk0091a970();
            FadeSys.SetFade(fade_type, 0);
        }
    }
    FadeSys.SetStage(2);
}

void Unk_InlineUser_004af550(WORLDINFO_s *world, i32 *frame_flag) {
    NuMainUpdateFrame(world, frame_flag);
    NuMainUpdateFrame(world + 1, frame_flag);
}

void GameFog_Update(WORLDINFO_s *world);
void FUN_00408c20(void);
void HideAllSpecials(WORLDINFO_s *obj);
void SetLevelLights(void *set, f32 scale);
struct RTL_SET;
extern "C" void SetSpotLightMode(void);
void FUN_0070ebd0();
i32 DrawGameObjectsProcess(void);
void SetShadowLight(void);
extern "C" i32 NuRndrBeginScene(i32);
struct Unk714e20Params;

struct BlurParamslb1x004afd60 {
    f32 f0;  // 0x00
    f32 f4;  // 0x04
    f32 f8;  // 0x08
    f32 fc;  // 0x0c
    f32 f10; // 0x10
    f32 f14; // 0x14
    i32 f18; // 0x18
};

extern BlurParamslb1x004afd60 g_unklb1x009c9bc0;
void SpeedBlur_Update(void);
extern "C" i32 back_rgba[2];
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 alpha);
void EnableShadowMapRendering(i32 v);
void DrawParts(i32 keep_offscreen);
void ResetShadowMapRendering(void);
void DrawGameObjects();
void Grabber_Draw(WORLDINFO_s *world);
void FUN_0059cfc0(WORLDINFO_s *world);
extern i32 g_unklb1x00aaf944;
void FUN_0060a530(void);
void FUN_004c9c60(void);
void FUN_0060a820(void);
extern "C" i32 screendump;
extern i32 g_unk00aab260;
extern "C" u8 IsGrabbingScreen(void);
extern i32 g_unk00ace8fc;
void FUN_005b9cd0(nuhspecial_s *sp);
void FUN_005b38a0(WORLDINFO_s *w);
void FUN_005f1c10(WORLDINFO_s *world);
extern i32 g_unk009956c4;
extern u32 g_unk00ad24b0;
void DrawFaders(WORLDINFO_s *world);
extern "C" void DrawStreaks(void);
void Bolts_Draw(WORLDINFO_s *world);
void DrawExplosions(void);
void FUN_005e3040();
void FUN_00414bb0(void);
void FUN_005bd270();
void FUN_0040e6c0(void);
struct TRAFFICANIMSYS_s;
extern "C" void TrafficAnimSys_Draw(TRAFFICANIMSYS_s *sys);
struct BDSYS_s;
void Unk0040cf70(BDSYS_s *sys);
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
extern f32 FRAMETIME;
struct Listlb1x00430f60;
void FUN_lb1x00431190(struct Listlb1x00430f60 *l);
void SpecialMiniKits_Draw(WORLDINFO_s *world);
void FUN_lb1x006655e0(void);
void CutScene_DrawGizmos(WORLDINFO_s *world);
extern i32 Grass_Available;
void NuWindDraw(void);
extern "C" void NuFadeObjDraw(void);
class GameThingManager;
extern GameThingManager *g_sfxThingManager;
void FUN_005fd7e0(WORLDINFO_s *w);
void FUN_006f57e0(i32 material);
void NuLgtLaserDraw(i32 paused);
extern "C" LEVELDATA_s *TITLES_LDATA;
extern "C" LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern "C" void BackDrop_Draw(f32 alpha, i32 flag);
extern "C" f32 MainRenderTime;
void Unk_006c3cb0(void);
void Unk_SetGlobal_00556e90(i32 v);
extern i32 g_unk00ace8c8;
struct RIPPLE_SET;
void DrawRippleSet(RIPPLE_SET *set);
extern RIPPLE_SET *g_unk009bbccc;
void Unk00432480(WORLDINFO_s *world);
void FUN_006141a0(void);
void TextNoOp(void);
extern i32 g_unk009384f8;
void FUN_00435430(void *view);
void Unk_00582d60(void);
extern "C" void NuRndrEndScene(void);
void FUN_00614630(i32 paused);
void NuRndrFx(i32 paused, nuvec_s *position);
extern nuvec_s plr_lastpos;
void FUN_0070dc40(i32 v);
void FUN_005755c0(void);
void Unk004166a0(void);

// from lb1 batman/unk_004aed90.cpp
static void NuMainRenderWorld(WORLDINFO_s *world) {
    GameFog_Update(world);
    FUN_00408c20();
    SetLevelLights(UAT(world, 0x2ac4, void *), 1.0f);
    SetSpotLightMode();
    FUN_0070ebd0();
    if (CUTSTOPGAME == 0) {
        DrawGameObjectsProcess();
    }
    SetShadowLight();
    NuRndrBeginScene(1);
    SpeedBlur_Update();
    if (back_rgba[0] == back_rgba[1]) {
        NuRndrClear(0x1f00, back_rgba[0], 1.0f);
    } else {
        NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
    }
    if (CUTSTOPGAME == 0) {
        EnableShadowMapRendering(0);
        DrawParts(Paused);
        ResetShadowMapRendering();
        if (CUTSTOPGAME == 0) {
            DrawGameObjects();
        }
    }
    Grabber_Draw(world);
    FUN_0059cfc0(world);
    SetLevelLights(UAT(world, 0x2ac4, void *), 1.0f);
    if (editor_active == 0 && Paused == 0 && CUTSTOPGAME == 0) {
        FUN_0060a530();
        FUN_004c9c60();
    }
    if (CUTSTOPGAME == 0) {
        FUN_0060a820();
    }
    i32 paused = screendump != 0 ? g_unk00aab260 : Paused;
    if (IsGrabbingScreen()) {
        paused = 0;
    }
    if ((CUTSTOPGAME == 0 || g_unk00ace8fc != 0) && UAT(UAT(world, 0x2ad0, char *), 0x1e, u8) != 0) {
        FUN_005b9cd0((nuhspecial_s *)(UAT(world, 0x2ad0, char *) + 0x10));
    }
    if (CUTSTOPGAME == 0) {
        FUN_005b38a0(world);
        FUN_005f1c10(world);
        DrawFaders(world);
        DrawStreaks();
        Bolts_Draw(world);
        DrawExplosions();
        FUN_005e3040();
        FUN_00414bb0();
        FUN_005bd270();
        FUN_0040e6c0();
        TrafficAnimSys_Draw(UAT(world, 0x5278, TRAFFICANIMSYS_s *));
        Unk0040cf70(UAT(world, 0x527c, BDSYS_s *));
        GizmoSysDraw(UAT(world, 0x2ad8, GIZMOSYS_s *), world, FRAMETIME);
        SpecialMiniKits_Draw(world);
    } else {
        CutScene_DrawGizmos(world);
    }
    if (Grass_Available != 0) {
        NuWindDraw();
        NuFadeObjDraw();
    }
    ((GameThingslb1x004afd60 *)g_sfxThingManager)->RenderThings(0);
    FUN_005fd7e0(world);
    FUN_006f57e0(g_unk009956c4);
    NuLgtLaserDraw(paused);
    if (UAT(world, 0x12c, LEVELDATA *) == TITLES_LDATA || (UAT(UAT(world, 0x12c, LEVELDATA *), 0x64, u32) & 0x400) != 0 ||
        UAT(world, 0x12c, LEVELDATA *) == CREDITS_LDATA ||
        (UAT(world, 0x12c, LEVELDATA *) == STATUS_LDATA && (g_unk00ad24b0 & 0x400) != 0)) {
        BackDrop_Draw(1.0f, 0);
    }
    if (MainRenderTime != 1.0f) {
        BackDrop_Draw(1.0f - MainRenderTime, 0);
    }
    Unk_006c3cb0();
    Unk_SetGlobal_00556e90(g_unk00ace8c8);
    DrawRippleSet(g_unk009bbccc);
    Unk00432480(world);
    FUN_006141a0();
    TextNoOp();
    if (g_unk009384f8 != 0) {
        FUN_00435430((void *)paused);
    }
    Unk_00582d60();
    NuRndrEndScene();
    FUN_00614630(Paused);
    NuRndrFx(paused, &plr_lastpos);
    NuRndrBeginScene(1);
    UpdateDebrisRenderStackPriority();
    SortDebrisRenderStack();
    DebrisDraw(editor_active ^ paused, 1);
    DebrisDraw(editor_active ^ paused, 0);
    FUN_0070dc40(0);
    FUN_005755c0();
    if (screendump == 0) {
        Unk004166a0();
    }
}

void Unk_InlineUser_004b03f0(WORLDINFO_s *world) {
    NuMainRenderWorld(world);
    NuMainRenderWorld(world + 1);
}

void Unk_InlineUser_004af510(i32 paused) {
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
    DrawSortedDebris(paused);
}
