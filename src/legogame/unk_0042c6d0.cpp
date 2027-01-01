// legogame/unk_0042c6d0.cpp: ported from lb1.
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

extern i32 g_unk009b5598;
struct Unk40f840Obj;
i32 Unk_0040eb40(Unk40f840Obj *obj);

// from lb1 legogame/unk_00431950.cpp
i32 FUN_0042d1b0(Unk432290Obj *obj) {
    if (g_unk009b5598 != 0) {
        return 1;
    }
    if ((obj->chr->data->flags & 0x20000000) != 0 && Unk_0040eb40((Unk40f840Obj *)obj)) {
        return 0;
    }
    return 2;
}

struct Unk432380Obj {
    char pad0[0x24c];
    u8 b24c;
};

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x9099e8, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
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
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

extern i16 g_unk00941770[4][8];
i32 FUN_00422bb0(struct Unk426f80Obj *obj);

// from lb1 legogame/unk_00431950.cpp
i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
    if (obj->b24c != 0xff) {
        if (Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE])) {
            return 1;
        }
        if (obj->b24c != 0xff && FUN_00422bb0((struct Unk426f80Obj *)obj)) {
            return 4;
        }
    }
    if (sfx == -1) {
        return 2;
    }
    return sfx;
}

extern i32 g_unk009b5598;
struct Unk40f840Obj;
i32 Unk_0040eb40(Unk40f840Obj *obj);

extern i32 g_unk009b5598;
struct Unk40f840Obj;
i32 Unk_0040eb40(Unk40f840Obj *obj);

struct Unk432200Data {
    u8 pad0[0xc - 0x0];
    u32 flags14;
};

struct Unk432200Obj {
    u8 pad0[0x112c - 0x0];
    Unk432200Data *data1144;
};

// from lb1 legogame/unk_00431950.cpp
i32 Unk_0042d270(Unk432200Obj *obj) {
    if (obj->data1144 != 0 && (obj->data1144->flags14 & 0x100) != 0) {
        return 1;
    }
    return 0;
}

struct GameObject_s;
void FUN_004c5b50(GameObject_s *obj, i32 arg);
extern "C" void ReleaseEat(GameObject_s *object);
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);

void FUN_0042d2a0(GameObject_s *obj, i32 take_over) {
    FUN_004c5b50(obj, 0);
    ReleaseEat(obj);
    if (take_over != 0) {
        ReleaseTakeOver(obj, 1);
    }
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
    char pad2f8[0x137c - 0x2f8];
    u32 f137c;
};

struct Unk42d2e0World {
    char pad0[0x12c];
    char *level;
    void *area;
    char pad134[0x2bc4 - 0x134];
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
    obj->f137c &= 0xffffdfff;
    if (obj->b24c == 0xff) {
        return;
    }
    if (flag != 0 && (obj->f1fc & 0x80) != 0 && AIScriptFind(((Unk42d2e0World *)WORLD)->aiSys, "PlayerControl", 0, 1, 0) != 0) {
        sprintf(buf, "PlayerControl");
        obj->f137c |= 0x2000;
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
    u8 pad0[0x11c - 0x0];
    i32 resetFlags;
    u8 pad120[0x12c - 0x120];
    Levellb1x00435140 *level;
    Area00435140 *area;
    Progresslb1x00435140 *progress;
    u8 pad138[0x140 - 0x138];
    RS_SCN *scene;
    u8 pad144[0x2968 - 0x144];
    GAMEANIMSYS_s *gameAnimSys;
    u8 pad296c[0x29a0 - 0x296c];
    ObjectSyslb1x00435140 *objectSys;
    u8 pad29a4[0x2ac0 - 0x29a4];
    cutsys_s *cutSys;
    u8 pad2ac4[0x2ad4 - 0x2ac4];
    nugspline_s **splines;
    GIZMOSYS_s *gizmoSys;
    GIZFLOW *gizFlow;
    u8 pad2ae0[0x2bb8 - 0x2ae0];
    Unklb1x_639_100Sys *platforms;
    u8 pad2bbc[0x2bc4 - 0x2bbc];
    AISYS_s *aiSys;
    u8 pad2bc8[0x4754 - 0x2bc8];
    char *p4754;
    u8 pad4758[0x5190 - 0x4758];
    level_sfx_pulse_prefix_s *pulses;
    u8 pad5194[0x5200 - 0x5194];
    i32 blowupTargets;
    u8 pad5204[0x521c - 0x5204];
    Listlb1x006323a0 *list528c;
    u8 pad5220[0x5274 - 0x5220];
    char *traffic;
    u8 *backdrop;
    u8 pad527c[0x5284 - 0x527c];
    Listlb1x00430f30 *list5300;
    i32 beltActive;
    u8 pad528c[0x5338 - 0x528c];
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
