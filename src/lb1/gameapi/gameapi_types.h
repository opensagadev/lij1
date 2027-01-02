#pragma once

#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nucore/common.h"
#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/nu2api/numath/nuvec.h"

struct ChainNodeB;
struct PLAYERITEMTYPE_s;
struct nuvec_s;

struct APICHARACTERMODELLIST_s {
    i16 model_id;
    u8 load;
    u8 pad03;
};

struct APIDEBRISENTRY_s {
    i32 effect;      // 0x00
    char name[0x10]; // 0x04
};

struct APIDEBRISSYS_s {
    i32 named_count;           // 0x00
    i32 capacity;              // 0x04
    APIDEBRISENTRY_s *entries; // 0x08
};

typedef struct AREASAVE_s {
    u8 done[2];
    u8 open;
    u8 area_complete;
    u8 minikit_order;
    u8 minikit_count;
    u8 minikit_complete;
    u8 flags7;
    u8 pad8[0xc - 0x8];
    f32 challenge_trial_time;
} AREASAVE_s;

typedef struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
} CHEAT_s;

typedef struct COINPACKET_s {
    u32 coins;              // 0x00
    f32 scale;              // 0x04
    u16 lastcoin;           // 0x08
    u8 active;              // 0x0a
    u8 field_0xb;           // 0x0b
    f32 double_score_timer; // 0x0c
} COINPACKET;

struct COLLECTID {                // size 0x1c
    i16 id;                       // 0x00
    u8 type;                      // 0x02
    u8 area_index;                // 0x03
    u32 price;                    // 0x04
    u8 can_buy;                   // 0x08
    u8 counts_towards_completion; // 0x09
    u16 gold_bricks;              // 0x0a

    union { // size 0x10
        char cheat_code[16];

        struct {                 // size 0x10
            u8 grid_reserved[8]; // 0x0c
            f32 grid_x;          // 0x14
            f32 grid_y;          // 0x18
        };
    }; // 0x0c
};

struct ChainOwnerB {
    i32 count;
    i32 peak;
    i32 flag8;
    i32 bucket_count[0x8b];
    u8 pad_0x238[0x20];
    ChainNodeB *bucket[0x8b];
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    char *Fn586d10(i32 size);
    void Fn587eb0(i32 n);
    void Link(char *arg, u32 mask, i32 val, i32 set);
    void Unlink(char *arg, i32 unused);
    i32 Fn586bc0(ChainNodeB *node, i32 size);
    void Release(ChainNodeB *node, i32 size, char keep);
};

struct FADETYPE {
    i32 type;
};

struct GAMEMENU_s {
    u8 pad_0x0[0x14];
    i16 menu;
    u8 pad_0x16[0xca];
};

struct GIZMOPICKUPTYPE_s {
    u8 pad_0x0[0x4];
    char *sfx;
    u8 pad_0x8[0x4];
    char code;
    u8 variants;
    u8 flags;
    u8 pad_0xf[0x3];
    u16 score;
    f32 f14;
    f32 f18;
    f32 f1c;
    u8 pad20[0x28 - 0x20];
    void *collect;
    i16 debris;
    u8 pad_0x2e[0x6];
    f32 f34;
    f32 f38;
};

typedef struct HINT { // size 0x1c

    union { // size 0xc

        struct {                  // size 0xc
            i16 id;               // 0x00
            u8 flags;             // 0x02
            i8 colour_index;      // 0x03
            u32 price;            // 0x04
            f32 display_duration; // 0x08
        };
    }; // 0x00

    f32 repeat_delay; // 0x0c

    union { // size 0x4
        i32 (*update_fn)(struct HINT *);
        u8 unknown_10[4];
    }; // 0x10

    u8 completed;     // 0x14
    u8 unknown_15[3]; // 0x15
    f32 cooldown;     // 0x18
} HINT;

typedef struct HINTSYS { // size 0x20

    union { // size 0x4
        u8 unknown_0[4];
        void (*draw_fn)(HINT *, i32);
    }; // 0x00

    HINT *hints; // 0x04

    union {
        HINT *active_hint;

        struct {
            u8 pad8_9[0x1];
            u8 state_9;
        };
    }; // 0x08

    u8 unknownc;         // 0x0c
    u8 state;            // 0x0d
    u8 unknowne[2];      // 0x0e
    u32 *save_bits;      // 0x10
    i32 save_word_count; // 0x14
    f32 display_elapsed; // 0x18
    f32 alpha;           // 0x1c
} HINTSYS;

struct PLAYERITEM_s {
    NULISTLNK link;
    PLAYERITEMTYPE_s *type;

    union {
        nuvec_s pos;

        struct {
            u8 padc_14[0x8];
            struct PLAYERITEMPLACE_s *place;
        };
    };

    f32 hold_timer;
    f32 scale;
    f32 lifetime;
    u8 ammo;
    u8 flags25;
    u8 state;
    u8 flags;
};

typedef struct PLAYERSTARTENTRY_s {
    nuvec_s *pos;
    u8 pad_0x4[0x8];
    i16 angle;
    u16 pade;
} PLAYERSTARTENTRY;

typedef void (*SHARDTARGETFN)(struct GameObject_s *object, struct nuvec_s *target);

typedef struct SHARDSYS_s {
    i16 *list;                // 0x00, -1 terminated
    SHARDTARGETFN get_target; // 0x04
    i32 count;                // 0x08
} SHARDSYS;

struct TERRSURFACE_s {
    f32 f0;
    u32 flags; // 0x04

    union {
        u32 pad8[5];

        struct {
            u8 pad8_14[0xc];
            u32 flags_14;
        };
    };
};

struct Unk5e7600Ent {
    i32 a;
    u32 mask;
};

struct Unk5c9e20Obj {
    char pad0[0xc];
    i32 *flags;
};

typedef struct edanim_param_s { // size 0x2d4
    i32 instance_id;            // 0x000
    i32 effect_count;           // 0x004
    i32 sound_count;            // 0x008
    i32 control_mode;           // 0x00c
    i32 control_switch;         // 0x010
    f32 control_distance;       // 0x014
    f32 switch_delay;           // 0x018
    char effect_names[8][16];   // 0x01c
    i32 effect_ids[8];          // 0x09c
    i32 effect_intervals[8];    // 0x0bc
    i32 effect_flags[8];        // 0x0dc
    f32 effect_positions[8][3]; // 0x0fc
    i16 effect_angles[8];       // 0x15c
    i16 effect_angle_ranges[8]; // 0x16c
    f32 previous_time;          // 0x17c
    char sound_names[8][16];    // 0x180
    i32 sound_ids[8];           // 0x200
    i32 sound_flags[8];         // 0x220
    f32 sound_values[8];        // 0x240
    NUVEC sound_positions[8];   // 0x260
    i32 platform_id;            // 0x2c0
    f32 bounce_impulse;         // 0x2c4
    f32 bounce_spring;          // 0x2c8
    f32 bounce_damping;         // 0x2cc
    i8 page;                    // 0x2d0
    u8 unknown_2d1[3];          // 0x2d1
} EDANIM_PARAM;

typedef struct partdebrisentry_s { // size 0x14
    i32 id;                        // 0x00
    char name[16];                 // 0x04
} PARTDEBRISENTRY;

typedef struct partdebrissys_s { // size 0xc
    i32 named_count;             // 0x0
    i32 capacity;                // 0x4
    PARTDEBRISENTRY *entries;    // 0x8
} PARTDEBRISSYS;

struct GIZMOPICKUPSYS_s;
struct vufnt_s;
typedef float f32;
typedef short i16; // NOLINT(google-runtime-int)
typedef unsigned int u32;

extern EDANIM_PARAM AnimParams[64];
extern GIZMOPICKUPSYS_s *GizmoPickupSys;
extern HINTSYS hintsys;
extern char *g_unklb1x00936e70;
extern char *g_unk009324bc[32];
extern f32 DAT_lb1x00850fac;
extern f32 MenuAlpha;
extern "C" f32 STATSPOSY;
extern "C" f32 default_path_heighttol;
extern f32 g_unk0081e154;
extern f32 g_unk0093234c;
extern f32 g_unklb1x00a95ff0;
extern f32 g_unklb1x00a96060;
extern f32 g_unklb1x00a97d4c;
extern f32 memcard_deletemessage_delay;
extern f32 memcard_formatmessage_delay;
extern i16 g_unk009383bc[];
extern i16 g_unklb1x009618d0;
extern i32 *IndGrassClumpsUsed;
extern "C" i32 BonusArea;
extern "C" i32 BonusWinFlag;
extern i32 BonusWinner;
extern "C" i32 CHARCOUNT;
extern "C" i32 CUTSTOPGAME;
extern "C" i32 EPISODECOUNT;
extern i32 EdgraMaxClumps;
extern i32 IgnoreWallSplines;
extern i32 LEGOCONTEXT_TECHNO;
extern "C" i32 MenuStopDraw;
extern i32 Menu_Overwriteflag;
extern i32 NewMode;
extern "C" i32 Paused;
extern i32 edanim_nearest_param_id;
extern i32 edgra_clumps_used;
extern i32 edgra_ind_clumps_used;
extern i32 edgra_page_on[8];
extern i32 edgra_page_used[8];
extern i32 g_unk00a90cb8;
extern "C" i32 GAMEPAD_SKIP;
extern i32 g_unklb1x0095f834;
extern i32 g_unklb1x00960478;
extern i32 g_unklb1x0096049c;
extern i32 g_unklb1x009604a4;
extern i32 g_unklb1x0096052c;
extern i32 g_unk009383b8;
extern i32 g_unklb1x00962144;
extern i32 g_unklb1x009631b8;
extern i32 g_unk00938980;
extern i32 GameMenuLevel;
extern i32 g_unklb1x009c5a00;
extern i32 g_unk009c307c;
extern i32 g_unk009c3080;
extern i32 g_unk009e3944[8];
extern i32 g_unk009e3998;
extern i32 g_unk009f2310[8];
extern i32 g_unk00a0a48c[8];
extern i32 maxdebkeys;
extern i32 edpp_instances_used;
extern i32 g_unk00aae218;
extern i32 g_unklb1x00aca428;
extern i32 g_unklb1x00acb110;
extern i32 g_unklb1x00acb788;
extern i32 g_unk00ad1740;
extern i32 memcard_cardchanged;
extern i32 memcard_deletefailed;
extern i32 memcard_deleteneeded;
extern i32 memcard_formatfailed;
extern i32 memcard_formatme;
extern i32 memcard_formatting;
extern i32 memcard_savefailed;
extern i32 memcard_saveneeded;
extern i32 memcard_savestarted;
extern "C" i32 netclient;
extern i32 numspherecolldata;
extern i32 numtoruscolldata;
extern "C" i32 saveload_savepresent;
extern i32 saveload_status;
extern struct FRAME_PAD **Game_NuPad;
extern "C" struct vufnt_s *QFont2D;
extern "C" struct vufnt_s *QFont3DZ;
extern u32 g_unk00acc314;
extern "C" u8 (*LevelCharacterTypeIDFn)(char *name);
extern u8 *Game_CharacterSave;
extern void *edgra_page_scene[8];

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    u64 flags; // 0x08, 0x10: the context owns the animation
} CHARCONTEXTINFO;
