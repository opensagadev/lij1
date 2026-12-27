// legogame/unk_0042c6d0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/game_types.h"

struct Get4_lb1x00431a60 {
    int pad0;
    int v;
    int Get();
};

struct EpisodeCheckGame {
    char pad0[0x7bd4];
    u16 v;
    u8 gold_bricks; // 0x7bd6
    char pad1[0x7be1 - 0x7bd7];
    u8 flag;
};

struct Unk431ac0Ctr {
    i32 i;
    f32 f;
    f32 g;
};

struct ADAPTIVEDIFFICULTY {
    i32 level;
    f32 accumulator;
    f32 time_elapsed;
};

struct Unklb1x_431_d20Options {
    u8 rumble_player1;
    u8 rumble_player2;
    u8 dolby_surround : 1;
    u8 flag2_1 : 1;
    u8 flag2_rest : 6;
    u8 pad3;
    u8 sound_volume;
    u8 music_volume;
    u8 master_volume;
    u8 music_enabled;
    u8 option_0008;
    u8 option_0009;
    u8 pada[2];
    u8 widescreen;
    u8 brightness;
};

struct AnimSfxObj {
    char pad0[0x50];
    void *model;
    char pad1[0x80 - 0x54];
    char position[0x9d0 - 0x80];
    i16 anim;
};

struct Unklb1x_432_380Obj {
    char pad0[0x24c];
    u8 b24c;
};
struct WORLDINFO_s;

#define SAVE_AT(off) ((u8 *)g_unklb1x009c59cc + (off))

struct Unklb1x_432_1d0Obj {
    char pad0[0x94];
    u32 flags94;
    char pad98[0xc5 - 0x98];
    u8 type;
};

struct Unk432200Data {
    char pad0[0x14];
    u32 flags14;
};

struct Unklb1x_432_200Obj {
    char pad0[0x1144];
    Unk432200Data *data1144;
};

struct Unk432230Data {
    char pad0[0x13c];
    u32 flags;
};

struct Unk432230Char {
    char pad0[0x24];
    Unk432230Data *data;
};

struct Unklb1x_432_230Obj {
    char pad0[0x54];
    Unk432230Char *chr;
};

struct Unk432290Data {
    char pad0[0x13c];
    u32 flags;
};

struct Unk432290Char {
    char pad0[0x24];
    Unk432290Data *data;
};

struct Unklb1x_432_290Obj {
    char pad0[0x54];
    Unk432290Char *chr;
};

struct Unk4322d0Data {
    char pad0[0x144];
    u32 flags144;
};

struct Unk4322d0Char {
    char pad0[0x24];
    Unk4322d0Data *data;
};

struct Unklb1x_432_2d0Ride {
    char pad0[0x14];
    u8 flags14;
};

struct Unklb1x_432_2d0Obj {
    char pad0[0x54];
    Unk4322d0Char *chr;
    char pad58[0x1144 - 0x58];
    Unklb1x_432_2d0Ride *p1144;
};

// GLOBAL: LEGOINDY 0x00917ec0
extern char g_unk00917ec0[];

// FUNCTION: LEGOINDY 0x0042d190
i32 FUN_0042d190(i32 a, char **name) {
    if (name != 0) {
        *name = g_unk00917ec0;
    }
    return 0;
}
struct GameObject_s;
struct AISYS_s;

struct Unk432480Char {
    char pad0[4];
    u32 flags4;
    char pad8[4];
    char *scriptName;
};

struct Unk42d2e0Obj {
    char pad0[0x54];
    Unk432480Char *chr;
    char pad58[0x1fc - 0x58];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    u8 b24c;
    char pad24d[0x290 - 0x24d];
    u32 f290;
    char pad294[0x2f4 - 0x294];
    u32 f2f4;
    char pad2f8[0x1418 - 0x2f8];
    u32 f1418;
};

struct Unk42d2e0World {
    char pad0[0x12c];
    char *level;
    void *area;
    char pad134[0x2bf8 - 0x134];
    AISYS_s *aiSys;
};

int sprintf(char *buf, const char *fmt, ...);
struct AISCRIPT_s;

AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);
struct MISSIONDATA_s;
struct MISSIONSYS_s;

MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a, char *name, void *c, i32 d, void *script, void *state);
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
extern i32 FreePlay;

// Not paired with a LIJ1 address: the functions here need it.
void InitPartyCharacterScript(Unk42d2e0Obj *obj, i32 flag) {
    char buf[32];
    u32 f;
    obj->f1418 &= 0xffff7fff;
    if (obj->b24c == 0xff) {
        return;
    }
    if (flag != 0 && (obj->f1fc & 0x80) != 0 && AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "PlayerControl", 0, 1, 0) != 0) {
        sprintf(buf, "PlayerControl");
        obj->f1418 |= 0x8000;
        goto init;
    }
    if (FreePlay != 0) {
        if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "Freeplay", 0, 1, 0) != 0) {
            sprintf(buf, "Freeplay");
        } else {
            if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                sprintf(buf, "party");
            } else {
                sprintf(buf, "GeneralParty");
            }
        }
    } else if (Mission_Active(0) != 0) {
        if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "Mission", 0, 1, 0) != 0) {
            sprintf(buf, "Mission");
        } else {
            if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                sprintf(buf, "party");
            } else {
                sprintf(buf, "GeneralParty");
            }
        }
    } else {
        if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, obj->chr->scriptName, 0, 1, 0) != 0) {
            sprintf(buf, obj->chr->scriptName);
        } else {
            f = obj->chr->flags4;
            if ((f & 8) != 0) {
                sprintf(buf, "Jedi");
            } else if ((f & 0x80) != 0) {
                sprintf(buf, "Blaster");
            } else {
                sprintf(buf, "NoWeapon");
            }
            if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, buf, 0, 1, 0) == 0) {
                if (AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "party", 0, 1, 0) != 0) {
                    sprintf(buf, "party");
                } else {
                    sprintf(buf, "GeneralParty");
                }
            }
        }
    }
init:
    obj->f290 = 0;
    obj->f2f4 = 0;
    if (obj->f1fc & 0x1000) {
        AIScriptProcessorInit(((Unk42d2e0World *)WORLD)->aiSys, &obj->f290, &obj->f290, 0, buf, 0, 1, 0, 0);
    } else {
        AIScriptProcessorInit(((Unk42d2e0World *)WORLD)->aiSys, &obj->f290, &obj->f290, 0, buf, (void *)"InActive", 1, 0, 0);
    }
}

// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

struct Unklb1x00432860Obj {
    char pad0[0x7c];
    f32 pos[3];
    char pad88[0x94 - 0x88];
    f32 f94;
    f32 f98;
    f32 f9c;
    char pada0[0xdc - 0xa0];
    u32 cdc;
    char pade0[0xfd - 0xe0];
    u8 bfd;
    char padfe[0x102 - 0xfe];
    u8 b102;
};

struct ATTRACTO_s {
    char pad0[0x5c];
    u16 angle;
};
struct GameObject_s;
struct nuvec_s;

ATTRACTO_s *Attracto_FindNearest(WORLDINFO_s *world, nuvec_s *position, GameObject_s *object, f32 *distance);

void Attracto_GetPos_Top(ATTRACTO_s *attracto, nuvec_s *position);

struct Unklb1x_432_eb0World {
    char pad0[0x12c];
    void *level;
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOINDY 0x0042d5e0
void FUN_0042d5e0(Unk42d2e0Obj *obj) {
    InitPartyCharacterScript(obj, 1);
}

// FUNCTION: LEGOINDY 0x0042d600
i32 GizBuildit_AutoBuildPos_Game(void *context, nuvec_s *position, nuvec_s *result, u16 *angle) {
    WORLDINFO_s *world = (WORLDINFO_s *)context;
    ATTRACTO_s *attracto;
    if (world == 0) {
        world = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
    }
    attracto = Attracto_FindNearest(world, position, 0, 0);
    if (attracto != 0) {
        Attracto_GetPos_Top(attracto, result);
        if (angle != 0) {
            *angle = attracto->angle;
        }
        return 1;
    }
    return 0;
}

struct Unklb1x_40c_550Obj {
    char pad0[0x72];
    u8 f72;
    char pad73[0x76 - 0x73];
    u8 f76;
};

struct Unk432c60Blk {
    u32 w[7];
};

struct Unklb1x_434_120Item {
    char pad0[0x18];
    u8 b18;
    char pad19[0x48 - 0x19];
    i16 w48;
    i16 w4a;
    char pad4c[0x50 - 0x4c];
};

struct Unklb1x_434_120List {
    Unklb1x_434_120Item *items;
    i32 count;
};

struct Unklb1x_432_c60Obj {
    char pad0[0x3cc];
    u8 b3cc;
    char b3cd;
    char pad3ce[0x3e8 - 0x3ce];
    Unk432c60Blk blk;
    char pad404[0x490 - 0x404];
    u32 c490;
    char pad494[0x1144 - 0x494];
    char *item;
    char pad1148[0x1410 - 0x1148];
    u32 fpad : 25;
    u32 fbit : 1;
    char pad1414[0x1428 - 0x1414];
    u32 c1428;
    char pad142c[0x143c - 0x142c];
    u32 c143c;
    char pad1440[0x15b0 - 0x1440];
    i16 id;
};

struct Unk4329d0Big {
    u32 w[0x27];
};

// GLOBAL: LEGOINDY 0x009c3c04
extern i32 g_unk009c3c04;
// GLOBAL: LEGOINDY 0x00922bc8
extern f32 g_unk00922bc8;
// GLOBAL: LEGOINDY 0x00922bcc
extern f32 g_unk00922bcc;

// FUNCTION: LEGOINDY 0x0042dc00
i32 Unk_0042dc00(void) {
    if ((i32)((Unk42d2e0World *)WORLD)->area == g_unk009c3c04) {
        g_unk00922bcc = 400.0f;
        g_unk00922bc8 = 500.0f;
        return 1;
    }
    return 0;
}

extern "C" void Hub_ResetPanel(void);

// FUNCTION: LEGOINDY 0x0042dc50
void FUN_0042dc50(void) {
    Hub_ResetPanel();
}

struct Unk432f70BuildIt {
    char pad0[0x70];
    u8 anim_object_count;
};

struct Unklb1x_432_ff0Stage {
    char pad0[0xc];
    i32 type;
    char pad10[0x24 - 0x10];
    f32 step_time;
};
struct LevelData004afd60;

i32 GetMenuID();

// FUNCTION: LEGOINDY 0x0042dcd0
i32 Unk_0042dcd0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0042dfb0
void LEGO_AllGoldBricksFn(void) {
}

// FUNCTION: LEGOINDY 0x0042dfc0
int ReturnZero_0042dfc0(i32 unused) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0042e1e0
i32 Unk_0042e1e0(void) {
    GetMenuID();
    return 0;
}

struct EpisodeCheckEntry {
    char pad0[4];
    u16 id;
};

struct EpisodeCheckObj {
    char pad0[0xc9];
    u8 active;
    char pad1[0x128 - 0xca];
    u16 id;
};

struct CharDataView {
    char pad0[4];
    u32 flags;
};

struct CharDataBlock {
    char pad0[0x13c];
    u32 f13c;
    u32 out;
    u32 f144;
    u32 f148;
    char pad1[0x150 - 0x14c];
    u8 f150;
    char pad2[0x235 - 0x151];
    i8 f235;
    char pad3;
    i8 f237;
    char pad4[0x240 - 0x238];
};

// FUNCTION: LEGOINDY 0x0042e1f0
i32 Unk_0042e1f0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0042e250
i32 Unk_0042e250(void) {
    return 0;
}

struct Unklb1x_433_310Obj {
    char pad0[0x5c];
    NUVEC pos;
    char pad68[0x1548 - 0x68];
    f32 f1548;
    char pad154c[0x15c3 - 0x154c];
    u8 b15c3;
};

// GLOBAL: LEGOINDY 0x00ad1cbc
extern f32 minikittime;
// GLOBAL: LEGOINDY 0x00aab224
extern i32 ChallengeMode;
// GLOBAL: LEGOINDY 0x00acc918
extern f32 g_unk00acc918;

// FUNCTION: LEGOINDY 0x0042e360
f32 Unk_0042e360(void) {
    if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00acc918 > 0.0f) {
        return 0.0f;
    }
    return 1.0f;
}

// GLOBAL: LEGOINDY 0x009c2128
extern i32 g_unk009c2128;
// GLOBAL: LEGOINDY 0x009c2120
extern i32 g_unk009c2120[2];
// GLOBAL: LEGOINDY 0x00acc89c
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOINDY 0x00acc8a0
extern u8 HubMissionActive0;
// GLOBAL: LEGOINDY 0x00acc8a1
extern u8 HubMissionActive1;

// FUNCTION: LEGOINDY 0x0042e3f0
void FUN_0042e3f0(i16 *ids) {
    i32 count;
    if (((Unk42d2e0World *)WORLD)->area == 0 || (((u8 *)((Unk42d2e0World *)WORLD)->area)[0x7c] & 0x40) == 0 || GetMenuID() != 0x13 ||
        !(g_unk009c2128 == 0 || g_unk009c2128 == 1 || g_unk009c2128 == 2 || g_unk009c2128 == 3)) {
        return;
    }
    count = 0;
    if (HubMissionActive0 != 0 && g_unk009c2120[0] <= 2) {
        ids[0] = HubFreePlayModel[0];
        count = 1;
    }
    if (HubMissionActive1 != 0 && g_unk009c2120[1] <= 2) {
        ids[count] = HubFreePlayModel[1];
    }
}

struct Unk433910Data {
    char pad0[0x228];
    i8 set_bit;   // 0x228
    i8 clear_bit; // 0x229
};

struct Unklb1x_433_910Obj {
    char pad0[0x24];
    Unk433910Data *data;
};

struct Unklb1x_433_b50Obj {
    char pad0[0x16c];
    u16 flags;
    char pad16e[0x180 - 0x16e];
    NUVEC position;
    char pad18c[0x1bc - 0x18c];
    f32 f1bc;
};

struct Unk433f50Area {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x8f - 0x80];
    u8 b8f;
    char pad90[0xbc - 0x90];
};

struct Unklb1x_433_f50Obj {
    char pad0[0x64];
    u32 flags;
    char pad68[0xab - 0x68];
    i8 area;
};
struct LevelData004afd60;

struct Unklb1x_434_000Obj {
    char pad0[0x12c];
    LevelData004afd60 *level;
};

struct Unklb1x_434_040Obj {
    char pad0[0x9d9];
    u8 b9d9;
    u8 pad9da;
    u8 id;
};

struct Save4_lb1x00434120 {
    i32 a, b, c, d;
};

struct SaveArea00434120 {
    u8 trueHero[2];
    u8 open;
    u8 complete;
    char pad4[4];
    f32 trialTime;
};

struct SaveEpisode00434120 {
    f32 time;
    i32 score;
    u8 superStory;
    char pad9[3];
};

struct Save00434120 {
    char pad0[0x77d8];
    SaveArea00434120 areas[72];
    SaveEpisode00434120 episodes[6];
};

struct SaveGlobalslb1x00434120 {
    Save00434120 *game;
    u8 *customiser;
};

#define SAVE_lb1x00434120 (((SaveGlobalslb1x00434120 *)&g_unklb1x009c59cc)->game)

struct AreaData00434120 {
    char pad0[0x8c];
    u16 trialTime;
    char pad8e[0xbc - 0x8e];
};

struct AreaListlb1x00434120 {
    AreaData00434120 *list;
    i32 pad4[2];
    i32 count;
};

#define AREAS_lb1x00434120 ((AreaListlb1x00434120 *)&g_lb1x_aca_554)

struct CheatSysViewlb1x_434_e90 {
    char **entries;
    i32 count;
};

struct AreaSave00434630 {
    u8 trueHero[2];
    u8 open;
    u8 complete;
    u8 pad4[2];
    u8 minikit;
    u8 flags; // 1: red brick, 2: challenge
    f32 time;
};

struct EpisodeSave00434630 {
    u8 superStory;
    u8 pad1[0xc - 1];
};

struct Game00434630 {
    char pad0[0x77d8];
    AreaSave00434630 areas[(0x7b40 - 0x77d8) / 0xc];
    char pad7b34[(0x7b40 - 0x77d8) % 0xc];
    EpisodeSave00434630 episodes[5];
    char pad7b7c[4];
    u32 hintBits[9];
    u32 goldBrickBits[(0x7bd4 - 0x7ba4) / 4];
    u16 completionPoints;
    u8 goldBricks;
    char pad7bd7[0x7bdc - 0x7bd7];
    u8 trueHeroCount[2];
    char pad7bde[0x7cb0 - 0x7bde];
    u8 missions[1];
};

#define GAME_0042f530 ((Game00434630 *)g_unklb1x009c59cc)

struct AreaData00434630 {
    char pad0[0x7c];
    u32 flags;
    char pad80[0x8c - 0x80];
    u16 trialTime;
    char pad8e[0xbc - 0x8e];
};

struct CollectId00434630 {
    i16 id;
    char pad2[6];
    u8 flags;
    char pad9[0x1c - 9];
};

struct Collection0042f530 {
    CollectId00434630 *list;
    u16 pad4;
    u16 count;
};

struct MissionSys0042f530 {
    char pad0[0x1c];
    u8 count;
};

struct Hint0042f530 {
    u16 id;
    u8 type;
    char pad3[5];
    u32 price;
};

struct CheatDef00434630 {
    char pad0[8];
    u64 flags;
};

struct Cheat0042f530 {
    CheatDef00434630 *def;
    char pad4[0xf - 4];
    i8 area; // -1: none
    char pad10[0x1c - 0x10];
};

// Points per kind: 0 super story, 1 area, 2 character, 3 mission, 4 cheat,
// 5 hint, 6 gold brick.
struct PointInfo0042f530 {
    i32 total[7];
    i32 got[7];
};

struct CoinPacketlb1x00434f60 {
    char pad0[8];
    i16 lastCoin;
};

struct Playerlb1x00434f60 {
    char pad0[0xb88];
    CoinPacketlb1x00434f60 *coinPacket;
    char padb8c[0x1410 - 0xb8c];
    u32 flags1410;
};

struct CoinType00434f60 {
    char pad0[0xd];
    u8 randomCount;
    char pade[0x10 - 0xe];
    i16 firstModel;
    char pad12[0x3c - 0x12];
};

struct Objectlb1x00434f60 {
    char pad0[0x1fc];
    u32 flags1fc;
    char pad200[0x1410 - 0x200];
    u32 flags1410;
    char pad1414[0x1648 - 0x1414];
};
struct RS_SCN;
struct WORLDINFO_s;

struct Listlb1x00656910 {
    void Reset();
};
struct level_sfx_pulse_prefix_s;
struct GAMEANIMSYS_s;
struct GIZMOSYS_s;
struct Unklb1x_639_100Sys;
struct GIZFLOW;
struct Listlb1x006323a0;
struct Listlb1x00430f30;
struct cutsys_s;

struct Levellb1x00435140 {
    char pad0[0x64];
    u32 flags64;
    char pad68[0x70 - 0x68];
    void (*reset)(WORLDINFO_s *world);
    char pad74[0xd8 - 0x74];
    i8 index;
};

struct Area00435140 {
    char pad0[0x7c];
    u32 flags;
};

struct Progresslb1x00435140 {
    char pad0[0x2800];
    u32 flags;
    char pad2804[0x2c28 - 0x2804];
    char flow[1];
};
struct nugspline_s;

struct ObjectSyslb1x00435140 {
    char pad0[0x210];
    u32 flags;
};

struct World00435140 {
    char pad0[0x11c];
    i32 resetFlags;
    char pad120[0x12c - 0x120];
    Levellb1x00435140 *level;
    Area00435140 *area;
    Progresslb1x00435140 *progress;
    char pad138[0x140 - 0x138];
    RS_SCN *scene;
    char pad144[0x2968 - 0x144];
    GAMEANIMSYS_s *gameAnimSys;
    char pad296c[0x29d0 - 0x296c];
    ObjectSyslb1x00435140 *objectSys;
    char pad29d4[0x2af0 - 0x29d4];
    cutsys_s *cutSys;
    char plb1x_ad2_af4[0x2b08 - 0x2af4];
    nugspline_s **splines;
    GIZMOSYS_s *gizmoSys;
    GIZFLOW *gizFlow;
    char pad2b14[0x2bec - 0x2b14];
    Unklb1x_639_100Sys *platforms;
    char pad2bf0[0x2bf8 - 0x2bf0];
    AISYS_s *aiSys;
    char pad2bfc[0x4788 - 0x2bfc];
    char *p4788;
    char pad478c[0x51c4 - 0x478c];
    level_sfx_pulse_prefix_s *pulses;
    char pad51c8[0x5234 - 0x51c8];
    i32 blowupTargets;
    char pad5238[0x528c - 0x5238];
    Listlb1x006323a0 *list528c;
    char pad5290[0x52f0 - 0x5290];
    char *traffic;
    u8 *backdrop;
    char pad52f8[0x5300 - 0x52f8];
    Listlb1x00430f30 *list5300;
    i32 beltActive;
    char pad5308[0x53b4 - 0x5308];
    Listlb1x00656910 *list53b4;
};

struct Objectlb1x00435140 {
    char pad0[0x1fc];
    u32 flags1fc;
    char pad200[0x1158 - 0x200];
    void *rider;
    char plb1x_ad1_15c[0x1322 - 0x115c];
    u8 hitPoints;
    char pad1323[0x1534 - 0x1323];
    f32 spawnTimer;
};

#define WORLD00435140 ((World00435140 *)WORLD)
#define WORLDINFOlb1x00435140 ((WORLDINFO_s *)WORLD)
#define PLAYERSlb1x00435140 ((Objectlb1x00435140 **)Player)
// GLOBAL: LEGOINDY 0x00acc918
extern f32 g_unk00acc918;
struct nuhspecial_s;
struct PART_s;

struct Ownerlb1x00435ea0 {
    char pad0[0x68];
    nuvec_s velocity;
    char pad74[0x80 - 0x74];
    nuvec_s position;
    char pad8c[0x24c - 0x8c];
    i8 playerIndex;
};

struct PART_s {
    union {
        NUMTX transform;

        struct {
            char pad0[0x30];
            nuvec_s position; // 0x30
        };
    };

    char pad40[0x80 - 0x40];
    nuvec_s velocity; // 0x80
    char pad8c[0xd4 - 0x8c];
    Ownerlb1x00435ea0 *owner;
    char padd8[0xe4 - 0xd8];
    f32 radius;
    char pade8[0xfc - 0xe8];
    f32 scaleTime; // 0xfc
    char pad100[0x10c - 0x100];
    u32 flags;
    i32 pickupData; // 0x110
    i32 pickupFlags;
    char pad118[0x13e - 0x118];
    u16 rotationY; // 0x13e
    char pad140[0x142 - 0x140];
    i16 type;
    char pad144[0x148 - 0x144];
    u8 state; // 0x148
    char pad149[0x14c - 0x149];
    nuhspecial_s *special;
    char pad150[0x1b8 - 0x150];
    void (*deflectFn)(PART_s *part);
    char pad1bc[0x214 - 0x1bc];
    u16 damage;    // 0x214
    i8 playerMask; // 0x216
    i8 hostility;  // 0x217
    char pad218[0x21a - 0x218];
    u8 state21a; // 0x21a
    char pad21b[0x228 - 0x21b];
    i32 forceFlags;
    char pad22c[0x250 - 0x22c];
};

struct ADDPART_s {
    NUMTX *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity;   // 0x08
    GameObject_s *owner; // 0x0c
    u32 pad10;
    f32 startRadius; // 0x14
    f32 pad18;
    f32 gravity; // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 partId;            // 0x28
    u32 flags;             // 0x2c
    u32 pad30[4];
    void (*collisionFn)(PART_s *part); // 0x40
    u32 pad44[(0x9c - 0x44) / 4];
    f32 timeStep; // 0x9c
    u32 pada0[(0xd8 - 0xa0) / 4];
};

struct Deflectorlb1x00435ea0 {
    char pad0[0x5a];
    u16 facingAngle;
    char pad5c[0x1fc - 0x5c];
    u8 flags1fc;
    char pad1fd[0x9db - 0x1fd];
    i8 context;
    char pad9dc[0x112c - 0x9dc];
    void **pad;
};

struct GameCharacterlb1x00436170 {
    char pad0[0xb0];
    f32 runSpeed; // 0xb0
    char padb4[0x13c - 0xb4];
    u32 flags; // 0x13c
};

struct CharData00436170 {
    u32 pad0;
    u32 modelFlags; // 0x04
    char pad8[0x24 - 0x08];
    GameCharacterlb1x00436170 *game; // 0x24
};

struct Torpedolb1x00436170 {
    u8 count;
    char pad1[2];
    u8 state; // 0x03
    char pad4[4];
    f32 timer; // 0x08
    char padc[0x14 - 0x0c];
    i32 data[5];          // 0x14
    i32 flags[5];         // 0x28
    nuvec_s positions[5]; // 0x3c
};

struct Objectlb1x00436170 {
    char pad0[0x54];
    CharData00436170 *data; // 0x54
    char pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    char pad74[0x80 - 0x74];
    nuvec_s origin; // 0x80
    char pad8c[0xa4 - 0x8c];
    f32 scaledRadius; // 0xa4
    char pada8[0xac - 0xa8];
    f32 collisionRadius; // 0xac
    char padb0[0x178 - 0xb0];
    nuvec_s collisionMin; // 0x178
    nuvec_s collisionMax; // 0x184
    char pad190[0x1e0 - 0x190];
    f32 height; // 0x1e0
    char pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    f32 moveX; // 0x200
    char pad204[0x208 - 0x204];
    f32 moveZ; // 0x208
    char pad20c[0x24c - 0x20c];
    i8 playerIndex; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    u8 pad258;
    u8 objectId; // 0x259
    char pad25a[0x9db - 0x25a];
    i8 context; // 0x9db
    char pad9dc[0x112c - 0x9dc];
    void **pad; // 0x112c
    char pad1130[0x114c - 0x1130];
    Torpedolb1x00436170 *torpedo; // 0x114c
    char pad1150[0x11cc - 0x1150];
    f32 shieldScale; // 0x11cc
    char plb1x_ad1_1d0[0x130c - 0x11d0];
    u8 flags130c; // 0x130c
    char pad130d[0x1321 - 0x130d];
    u8 shieldHitpoints; // 0x1321
    char pad1322[0x1334 - 0x1322];
    i8 blade; // 0x1334
    char pad1335[0x15c6 - 0x1335];
    u8 maxHitpoints; // 0x15c6
    i8 hitpoints;    // 0x15c7
    char pad15c8[0x1648 - 0x15c8];
};

struct Pickuplb1x00436170 {
    char pad0[0x16];
    u8 variant; // 0x16
    char pad17[0x25 - 0x17];
    u8 type; // 0x25
    char pad26[0x2c - 0x26];
};

extern i32 newgamecam;

// FUNCTION: LEGOINDY 0x0042fd40
i32 Game_IgnoreInput(void) {
    return newgamecam != 0;
}
