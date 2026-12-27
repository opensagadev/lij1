// legogame/unk_0042c6d0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/game_types.h"
struct WORLDINFO_s;

#define SAVE_AT(off) ((u8 *)g_unklb1x009c59cc + (off))

extern char g_unk00917ec0[];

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

extern "C" int sprintf(char *buf, const char *fmt, ...);
struct AISCRIPT_s;

AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a, i32 b);
struct MISSIONDATA_s;
struct MISSIONSYS_s;

extern "C" MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

extern "C" void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a, char *name, void *c, i32 d, void *script,
                                      void *state);
extern "C" WORLDINFO_s *WORLD;
extern "C" i32 FreePlay;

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
struct GameObject_s;
struct nuvec_s;

void FUN_0042d5e0(Unk42d2e0Obj *obj) {
    InitPartyCharacterScript(obj, 1);
}
struct LevelData004afd60;
struct LevelData004afd60;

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
