// legogame/game.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>
#include "../nu2api/numath/nuvec.h"

struct Unk432290Data {
    u8 pad0[0xf0 - 0x0];
    u32 flags;
};

struct Unk432290Char {
    char pad0[0x24];
    Unk432290Data *data;
};

struct Unk432290Obj {
    char pad0[0x54];
    Unk432290Char *chr;
};

extern "C" i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;

// The u16 MakeSaveHash returns, at 0x9ad3c4 in the zeroed part of .data.
// Its identity is unproven: saga-pc's MakeSaveHash returns a field of the
// Game global, and whether this game's global at this address is that is
// open - the bytes prove only a u16 here. The name is the pairing's; the
// global takes the repo's unknown-name form.
static u16 g_unk009ad3c4 = 0;

// from saga-pc legogame/game.cpp; not static, as there nothing references
// it here and a static would never be emitted
i32 MakeSaveHash(void) {
    return g_unk009ad3c4;
}

struct TIMER_s;
struct WORLDINFO_s;
struct GAMECAMERA_s;
struct OPTIONSSAVE_s;
struct SC_LEVELSAVE;
struct AREASAVE_s;
struct EPISODESAVE_s;
struct STATUSCOLLECT_s;
struct GAMESAVE_s;

struct GameSave_0042c960 { // size 0x7f80
    u8 pad0[0x4];
    u8 options[0x11 - 0x4];       // 0x0004
    u8 levels[0x782c - 0x11];     // 0x0011
    u8 areas[0x7cac - 0x782c];    // 0x782c
    u8 episodes[0x7d20 - 0x7cac]; // 0x7cac
    u32 items;                    // 0x7d20
    u32 cheats_on;                // 0x7d24
    u8 pad7d28[0x7d38 - 0x7d28];
    u32 coins;             // 0x7d38
    u16 completion_points; // 0x7d3c
    u8 pad7d3e[0x7d42 - 0x7d3e];
    u8 b7d42; // 0x7d42
    u8 pad7d43[0x7dc0 - 0x7d43];
    u8 mission_times[0x7e24 - 0x7dc0]; // 0x7dc0
    u8 characters[0x7f78 - 0x7e24];    // 0x7e24
    u32 i7f78;                         // 0x7f78
    u32 i7f7c;                         // 0x7f7c
};

extern i32 g_unk00a90cb8;
extern char g_unk009c4158[];
extern f32 g_unk00a90c2c;
extern "C" f32 FRAMETIME;
extern f32 DEFAULTFPS;
extern f32 g_unk00a90c64;
extern "C" GAMESAVE_s Game;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern SC_LEVELSAVE *g_unk00acc97c;
extern AREASAVE_s *Game_AreaSave;
extern struct EPISODESAVE_s *EpisodeSave;
extern u8 *Game_CharacterSave;
extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;
extern u8 *g_unk00ad08d0;
extern u32 *g_unk00aab284;
extern u8 *g_unk00aae224;
extern u32 *g_unk00ad17f4;
extern u32 *g_unk00acc2b8;
extern u8 *g_unk00ad1d3c;
extern u32 *g_unk00aab378;
extern struct TIMER_s g_unk00a90c38;
extern struct TIMER_s g_unk00a90c98;
extern "C" i32 Text_Language;
extern void (*Text_GameSetLanguageFn)(i32 language);
extern "C" u8 WorldInfo[];
extern char g_unk00ab3598[];
extern char ZeroRTL[];
extern "C" GAMECAMERA_s *GameCam;
extern char *g_unk0090d068[];
extern i32 g_unk009b5598;
extern i32 g_unk00934bcc;
extern u8 g_unk00916008[8];
extern u8 g_unk009c43ac[3];

extern "C" char *NuStrCpy(char *dst, const char *src);
extern "C" void SaveSystemInitialiseEx(i32 slots, i32 (*make_save_hash)(void), void *save, i32 save_size, i32 arg5, i32 arg6);
extern "C" void *memset(void *dst, int c, unsigned int n);
void Unk_004dccf0(void);
void ResetSeeds(void);
extern "C" void ResetTimer(TIMER_s *timer, f32 reset_time);
void SetAnimBlendMode(i32 mode);
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *));
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void SetUnk00978324(i32 v);
i32 NuVideoGetAspect(void);
f32 GameSetSoundVolume(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions005950a0(OPTIONSSAVE_s *options);
void Text_SetLanguage_Game(i32 language);
i32 NuLanguageGet(void);
void Text_SetLanguage(i32 language, i32 unused);
void SetGizActionDefsDefault(void);
i32 FUN_005b41d0(WORLDINFO_s *world, i32 level_index);
void UnlockCheat(i32 cheat);
void InitPartTable(char **names);
extern "C" void GameAudio_Reset(void);
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled);
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r, u8 entry_g, u8 entry_b, u8 header_r, u8 header_g, u8 header_b, u8 a9,
                    u8 a10, u8 a11, u8 a12, u8 a13, u8 a14, u8 a15, u8 a16, u8 a17);

// from lb1 batman/unk_00431950.cpp
void FUN_0042c960(void) {
    GameSave_0042c960 *save = (GameSave_0042c960 *)&Game;
    if (g_unk00a90cb8 != 0) {
        NuStrCpy(g_unk009c4158, "BESLES-55133");
        g_unk00a90c2c = 0.02f;
    } else {
        NuStrCpy(g_unk009c4158, "BASLUS-21759");
        g_unk00a90c2c = 1.0f / 60.0f;
    }
    FRAMETIME = g_unk00a90c2c;
    DEFAULTFPS = 1.0f / g_unk00a90c2c;
    g_unk00a90c2c = 1.0f / 60.0f;
    g_unk00a90c64 = 0.1f;
    SaveSystemInitialiseEx(6, MakeSaveHash, &Game, 0x7f80, 1, (i32)Unk_004dccf0);
    Game_OptionsSave = (OPTIONSSAVE_s *)save->options;
    g_unk00acc97c = (SC_LEVELSAVE *)save->levels;
    Game_AreaSave = (AREASAVE_s *)save->areas;
    EpisodeSave = (EPISODESAVE_s *)save->episodes;
    Game_CharacterSave = save->characters;
    CustomiserCompletionSave = (STATUSCOLLECT_s *)&save->completion_points;
    g_unk00ad08d0 = save->mission_times;
    g_unk00aab284 = &save->coins;
    g_unk00aae224 = (u8 *)&save->i7f78;
    g_unk00ad17f4 = &save->items;
    g_unk00acc2b8 = &save->cheats_on;
    g_unk00ad1d3c = &save->b7d42;
    g_unk00aab378 = &save->i7f7c;
    ResetSeeds();
    ResetTimer(&g_unk00a90c38, 0.0f);
    ResetTimer(&g_unk00a90c98, 0.0f);
    SetAnimBlendMode(2);
    SetAPIObjPlaySfxByIdFn(PlaySfxById);
    SetUnk00978324(0);
    i32 aspect = NuVideoGetAspect();
    save->options[2] &= 0xfe;
    save->options[0] = 0;
    save->options[1] = 0;
    save->options[4] = 10;
    save->options[3] = 10;
    save->options[7] = 0;
    save->options[8] = 0;
    save->options[5] = 10;
    save->options[6] = 1;
    if (aspect != 0 && aspect != 3) {
        save->options[0xb] = 1;
    } else {
        save->options[0xb] = 0;
    }
    save->options[0xc] = 10;
    GameSetSoundVolume((OPTIONSSAVE_s *)save->options);
    SetMusicVolumeFromOptions005950a0((OPTIONSSAVE_s *)save->options);
    i32 language = Text_Language;
    Text_GameSetLanguageFn = Text_SetLanguage_Game;
    if (language != 0 && language != 1 && g_unk00a90cb8 != 0) {
        Text_SetLanguage(NuLanguageGet(), 0);
    }
    SetGizActionDefsDefault();
    FUN_005b41d0((WORLDINFO_s *)WorldInfo, -1);
    FUN_005b41d0((WORLDINFO_s *)g_unk00ab3598, -1);
    UnlockCheat(0x30);
    memset(ZeroRTL, 0, 0x2ec);
    memset(GameCam, 0, 0x230);
    InitPartTable(g_unk0090d068);
    GameAudio_Reset();
    if (StartupGameFlag0 != 0 || g_unk009b5598 != 0) {
        NuAnimSetUseQuatsFlag(1);
        g_unk00934bcc = 0;
        if (g_unk009b5598 != 0) {
            MenuSetColours(0, 0xff, 0, 0xff, 0xbf, 0, 0, 0x7f, 0xff, 0xff, 0, 0x1f, 0xff, 0xff, 0xff, 0xaf, 0xaf, 0xaf);
            g_unk00916008[0] = 0;
            g_unk00916008[1] = 0xff;
            g_unk00916008[2] = 0xff;
            g_unk009c43ac[0] = 0;
            g_unk00916008[3] = 0;
            g_unk00916008[4] = 0x80;
            g_unk00916008[5] = 0xff;
            g_unk009c43ac[1] = 0;
            g_unk00916008[6] = 0;
            g_unk00916008[7] = 0x50;
            g_unk009c43ac[2] = 0;
        } else if (StartupGameFlag0 != 0) {
            MenuSetColours(0xff, 0xbf, 0, 0xff, 0x7f, 0, 0xff, 0x9f, 0, 0xff, 0, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xbf, 0);
            g_unk00916008[0] = 0xff;
            g_unk00916008[1] = 0xff;
            g_unk009c43ac[0] = 0;
            g_unk00916008[2] = 0xff;
            g_unk00916008[3] = 0x2f;
            g_unk00916008[4] = 0x80;
            g_unk00916008[5] = 0xff;
            g_unk009c43ac[1] = 0x17;
            g_unk00916008[6] = 0x2f;
            g_unk00916008[7] = 0x50;
            g_unk009c43ac[2] = 0x17;
        }
    }
}

struct Unk0042cdc0Creature { // size 0xa8
    u8 pad0[0x20];
    nuvec_s position; // 0x20
    u8 pad2c[0xa8 - 0x2c];
};

struct Unk0042cdc0AiSys {
    u8 pad0[0x224];
    Unk0042cdc0Creature *creatures; // 0x224
};

struct Unk0042cdc0Level {
    u8 pad0[0x62];
    i16 index; // 0x62
};

struct Unk0042cdc0World {
    u8 pad0[0x12c];
    Unk0042cdc0Level *level; // 0x12c
    u8 pad130[0x2bc4 - 0x130];
    Unk0042cdc0AiSys *ai_sys; // 0x2bc4
};

struct Unk0042cdc0Link {
    u8 pad0[0x138];
    u8 creature_index; // 0x138
};

struct Unk0042cdc0Obj {
    u8 pad0[0x4];
    Unk0042cdc0Link *link; // 0x04
    u8 pad8[0x80 - 0x8];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x98 - 0x8c];
    nuvec_s previous_position; // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s start_position; // 0x1b4
};

struct Unk0042cdc0Area {
    u8 pad0[0xf0];
    i16 level_index; // 0xf0
};

extern f32 g_unk009c4628;
extern Unk0042cdc0Level *g_unk009c38a8;
extern "C" f32 GetVehicleAreaRememberSpeed(void);
extern "C" Unk0042cdc0Obj *GetNamedGameObject(Unk0042cdc0AiSys *sys, char *name);

void FUN_0042cdc0(Unk0042cdc0World *world, Unk0042cdc0Area *area) {
    Unk0042cdc0Obj *obj;
    i32 index;
    g_unk009c4628 = GetVehicleAreaRememberSpeed();
    if (area->level_index == world->level->index && world->level == g_unk009c38a8) {
        obj = GetNamedGameObject(world->ai_sys, "staffcar");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
        obj = GetNamedGameObject(world->ai_sys, "motorbike");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
        obj = GetNamedGameObject(world->ai_sys, "bicycle");
        if (obj != NULL) {
            index = obj->link->creature_index;
            if (index != -1) {
                obj->start_position = world->ai_sys->creatures[index].position;
                obj->previous_position = obj->start_position;
                obj->collision_position = obj->start_position;
            }
        }
    }
}

struct Unk432200Data {
    u8 pad0[0xc - 0x0];
    u32 flags14;
};

struct Unk432200Obj {
    u8 pad0[0x112c - 0x0];
    Unk432200Data *data1144;
};

// from lb1 legogame/unk_00431950.cpp
i32 Unk_0042d070(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x40) != 0) {
        return 1;
    }
    return 0;
}

struct Unk0042d0d0Data {
    u8 pad0[0xf0 - 0x0];
    u32 flags;
    u8 padf4[0xfc - 0xf4];
    u32 flagsfc;
};

struct Unk0042d0d0Char {
    char pad0[0x4];
    u32 model_flags; // 0x04
    char pad8[0x24 - 0x8];
    Unk0042d0d0Data *data;
};

struct Unk0042d0d0Obj {
    char pad0[0x54];
    Unk0042d0d0Char *chr;
};

i32 FUN_0042d0d0(Unk0042d0d0Obj *obj) {
    if (StartupGameFlag0 != 0) {
        if ((obj->chr->data->flagsfc & 4) != 0) {
            return 1;
        }
        if ((obj->chr->model_flags & 0x40000000) == 0) {
            return 1;
        }
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

// from lb1 batman/unk_00431950.cpp
i32 FUN_0042d0a0(Unk432290Obj *obj) {
    if (StartupGameFlag0 != 0) {
        return 1;
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

// from lb1 legogame/unk_00431950.cpp
u32 FUN_0042d120(Unk432290Obj *obj) {
    if (StartupGameFlag0 != 0) {
        return 1;
    }
    if (StartupGameFlag1 != 0) {
        return 1;
    }
    return (obj->chr->data->flags & 0x800000) != 0;
}

// from lb1 batman/unk_00431950.cpp
i32 Unk_0042d160(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x2) != 0) {
        return 1;
    }
    return 0;
}
