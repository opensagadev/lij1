// legogame/game.cpp: ported from saga-pc.
#include "batman.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamehint.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/menus/screens/gamestructure.h"
#include "legoapi/menus/screens/menu.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episode.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/hub.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvideo.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/Stubs.h"
#include <string.h>
#include <stdio.h>
#include "legoapi/characters/motion/charplatforms.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/items/objects/legoapi_traffic.h"
#include "legoapi/world/world_shared.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nu3d/nurndr.h"
#include "legoapi/characters/motion/chris.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" { /* character id fixed up from "PenguinBomb" */
}

struct GIZBUILDIT;

i32 GizBuildit_AutoBuildPos_Game(void *context, NUVEC *position, NUVEC *result, u16 *angle) {
    WORLDINFO *world = (WORLDINFO *)context;
    ATTRACTO *attracto;
    if (world == NULL) {
        world = WorldInfo_CurrentlyActive();
    }
    attracto = Attracto_FindNearest(world, position, NULL, NULL);
    if (attracto != NULL) {
        Attracto_GetPos_Top(attracto, result);
        if (angle != NULL) {
            *angle = attracto->angle;
        }
        return 1;
    }
    return 0;
}

struct Unk0042d6d0Obj {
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

i32 FUN_006338d0(struct PickV *o);
extern f32 g_unk009652c8;

struct APIDEBRISSYS_s {
    u8 pad0[0xc - 0x0];
};

extern i32 g_unk00aca57c;
extern "C" int qrand(void);

struct AnimSfxObj {
    char pad0[0x50];
    void *model;
    char pad1[0x80 - 0x54];
    char position[0x9ba - 0x80];
    i16 anim;
};

struct CHARACTERMODEL_s {
    u8 pad0[0x6c - 0x0];
};

u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);

// from lb1 legogame/unk_00431950.cpp
void AnimSfxPlay_0042db00(AnimSfxObj *obj, void *position) {
    if (AnimFlags((CHARACTERMODEL_s *)obj->model, obj->anim) & 0x1000000) {
        if (position != 0) {
            GameAudio_PlaySfx(0x5e, (nuvec_s *)position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x5f, (nuvec_s *)obj->position, 0, 0);
        }
    }
}

struct WORLDINFO_s;

struct AISYS_s;

struct Unk42d2e0World {
    char pad0[0x12c];
    char *level;
    void *area;
    char pad134[0x2bf8 - 0x134];
    AISYS_s *aiSys;
};

extern WORLDINFO_s *WORLD;

extern i32 g_unk009c3c04;

extern f32 nusound_fade_end;

extern f32 nusound_fade_start;

struct WORLDINFO_s;

void Unk_0042dbf0(void) {
}

i32 Unk_0042dc00(void) {
    if ((i32)((Unk42d2e0World *)WORLD)->area == g_unk009c3c04) {
        nusound_fade_start = 400.0f;
        nusound_fade_end = 500.0f;
        return 1;
    }
    return 0;
}

void FUN_0042dc50(void) {
    Hub_ResetPanel();
}

i32 Unk_0042dcd0(void) {
    return 0;
}

i32 GizBuildIt_CanStartBuildingFn_Game(GIZBUILDIT *input, GAMEOBJECT *object) {
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_HUB_AREA) != 0) {
        if (input == HubBuildIt) {
            if (Game.gold_bricks < 2 * input->anim_object_count) {
                return 0;
            }
        } else if (Game.gold_bricks < input->anim_object_count && Hub_BonusBuildIt(input) != 0) {
            return 0;
        }
    }
    return 1;
}

void BackDrop_Alpha(f32 *alpha) {
    if (WORLD != NULL) {
        if (WORLD->current_level == TITLES_LDATA) {
            *alpha *= newgamealpha;
            return;
        }
        if (WORLD->current_level == CREDITS_LDATA && CreditsFlag == 3) {
            *alpha *= CreditsAlpha;
            return;
        }
        if ((WORLD->current_level->flags & LEVEL_STATUS) != 0 && StatusPacket.status_flags != 0 &&
            StatusPacket.stage->type == STATUS_STAGE_FADE && (StatusPacket.flags_word & STATUSPACKET_CONTINUE_STORY) == 0) {
            if (StatusPacket.stage->step_time < 0.5f) {
                *alpha = 1.0f - StatusPacket.stage->step_time * 2.0f;
            } else {
                *alpha = 0.0f;
            }
            return;
        }
    }
    if (GetMenuID() == 0x11 && selectmodemode == 4) {
        if (selectmodetime < 0.5f) {
            *alpha = 1.0f - selectmodetime * 2.0f;
        } else {
            *alpha = 0.0f;
        }
    }
}

extern i32 StartupGameFlag0;

u8 FUN_0042df40(char *name) {
    if (name != NULL && StartupGameFlag0 != 0) {
        if (NuStrICmp(name, "snakes") == 0) {
            return 1;
        }
        if (NuStrICmp(name, "bugs") == 0) {
            return 2;
        }
        if (NuStrICmp(name, "rats") == 0) {
            return 4;
        }
    }
    return 0;
}

void LEGO_AllGoldBricksFn(void) {
}

int ReturnZero_0042dfc0(i32 unused) {
    return 0;
}

i32 PauseRenderOff(void) {
    GetMenuID();
    return 0;
}

i32 Unk_0042e1f0(void) {
    return 0;
}

i32 MatrixReflection_CanOverride(void) {
    if (WORLD->current_level == DEATHSTARESCAPEA_LDATA && GameCam->sock_position.sock_index != 0 &&
        GameCam->sock_position.sock_index != 3) {
        return 0;
    }
    return 1;
}

i32 Unk_0042e240(void) {
    return 1;
}

i32 Unk_0042e250(void) {
    return 0;
}

extern f32 minikittime;

extern i32 ChallengeMode;

extern f32 g_unk00acc918;

f32 Unk_0042e360(void) {
    if ((minikittime > 0.0f && ChallengeMode == 0) || g_unk00acc918 > 0.0f) {
        return 0.0f;
    }
    return 1.0f;
}

struct AIPACKET_s {
    AISCRIPTPROCESS process; // 0x0
    u8 padcc[0x200 - 0xcc];
};

// from lb1 legogame/aiactions_unk.cpp
f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *str, void *data) {
    return 0.0f;
}

i32 Tag_NoHiddenIcon(GAMEOBJECT *object) {
    if (WorldInfo_CurrentlyActive()->current_level == DEATHSTARESCAPEB_LDATA && GameCam->sock_position.sock_index == 5) {
        return 1;
    }
    return 0;
}

i32 GetMenuID();

extern i32 g_unk009c2128;

extern i32 g_unk009c2120[2];

extern i16 HubFreePlayModel[2];

extern u8 HubMissionActive0;

extern u8 HubMissionActive1;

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

// from lb1 legogame/unk_00431950.cpp
void FUN_0042e680(i32 a, void *position) {
    GameAudio_PlaySfx(0x3c, (nuvec_s *)position, 0, 0);
}

// from lb1 legogame/unk_00431950.cpp
char *Unk_0042e6a0(char *obj) {
    if (*(i16 *)(obj + 0xe6) == 0xfd) {
        return *(char **)((char *)WORLD + 0x2ad0) + 0xfe0;
    }
    return 0;
}

void Unk_0042e6d0(void) {
}

void Unk_0042e6e0(void) {
}

extern i32 g_unk0090a280;

i32 Unk_0042ebb0(void) {
    return g_unk0090a280;
}

i32 Unk_0042ebc0(void) {
    return 0;
}

extern i32 g_unk0090a284;

i32 Unk_0042ebd0(void) {
    return g_unk0090a284;
}

struct EpisodeCheckObj {
    u8 gap0[0xc3 - 0x0];
    u8 active;
    u8 padc4[0x122 - 0xc4];
    u16 id;
};

extern i32 g_unk00909924;

struct EpisodeCheckGame {
    char pad0[0x7bd4];
    u16 v;
    u8 gold_bricks; // 0x7bd6
    char pad1[0x7be1 - 0x7bd7];
    u8 flag;
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

struct EpisodeCheckEntry {
    char pad0[4];
    u16 id;
};

// from lb1 legogame/unk_00431950.cpp
i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
    if (g_unk00909924 != 0 && (((u8 *)&Game)[0x7d4a] & 1) == 0 && obj->active != 0 && EPISODECOUNT > 0 &&
        obj->id == ((EpisodeCheckEntry *)EDataList)->id) {
        return 1;
    }
    return 0;
}

struct AreaData00434630 {
    u8 gap0[0x7c - 0x0];
    u32 flags;
    u8 gap80[0x8c - 0x80];
    u16 trialTime;
    u8 gap8e[0xac - 0x8e];
};

struct AreaSave00434630 {
    u8 trueHero[2];
    u8 open;
    u8 complete;
    u8 pad4[0x6 - 0x4];
    u8 minikit;
    u8 flags;
    f32 time;
    u8 padc[0x10 - 0xc];
};

struct EpisodeSave00434630 {
    u8 superStory;
    u8 pad1[0x10 - 0x1];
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

#define GAME_0042f530 ((Game00434630 *)(*(EpisodeCheckGame **)&Game_))

// Points per kind: 0 super story, 1 area, 2 character, 3 mission, 4 cheat,
// 5 hint, 6 gold brick.
struct PointInfo0042f530 {
    i32 total[7];
    i32 got[7];
};

extern PointInfo0042f530 g_unk009c5a1c;
int AllMiniKitsDone(char *p, u32 mask);
i32 AddToCollection(i32 id);

struct CollectId00434630 {
    i16 id;
    char pad2[6];
    u8 flags;
    char pad9[0x1c - 9];
};

struct Collection0042f530 { // size 0x18, a COLLECTION_s
    CollectId00434630 *list;
    u16 pad4;
    u16 count;
    u8 pad8[0x18 - 0x8];
};

extern Collection0042f530 g_unk00ad0bd8;
extern i32 g_unk00ab08d0;
i32 Collection_Got(i32 id);
extern i32 g_unk00ab08d8;
extern i32 g_unk00ab08dc;
extern i32 g_unk00ab0928;
extern i32 g_unk00ab08e0;
extern i32 g_unk00ab0910;
extern i32 g_unk00ab08e8;
extern i32 g_unk00ab0914;
extern i32 g_unk00ab090c;
extern i32 g_unk00ab08ec;
extern i32 g_unk00ab0918;
extern i32 g_unk00ab08f0;
extern i32 g_unk00ab08e4;
extern i32 g_unk00ab0924;

struct MissionSys0042f530 {
    char pad0[0x1c];
    u8 count;
};

extern i32 g_unk00ab08f4;
extern i32 g_unk00ab092c;
extern i32 g_unk00ab08d4;

struct CheatSysView434e90 {
    char **entries;
    i32 count;
};

typedef struct CHEAT_s {
    u8 pad0[0x8 - 0x0];
    u32 flags;
    u8 padc[0x10 - 0xc];
} CHEAT_s;

struct CHEATENTRY_s {
    CHEAT_s *cheat;
    i32 price;
    char code[7];
    i8 b0f;
    char *name;
    u8 enabled;
    i8 b19;
    u8 pad16[0x18 - 0x16];
};

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    u64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;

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

extern i32 g_unk00ab08f8;
i32 CheatUnlocked(i32 cheat);
extern i32 g_unk009ccca0;

struct Hint0042f530 {
    u16 id;
    u8 type;
    u8 pad3[0x8 - 0x3];
    u32 price;
    u8 padc[0x10 - 0xc];
};

struct Unk004e59a0Ent {
    i16 id;
    u8 b2;
    i8 b3;
    void *area;
    u32 f8;
    u8 padc[0x10 - 0xc];
};

extern Unk004e59a0Ent *g_unk009ccd18;
extern i32 g_unk00ab08fc;
extern i32 g_unk00ab0908;
extern i32 g_unk00ab0900;

// from lb1 legogame/unk_00431950.cpp
// Recalculates the completion points and gold bricks of the whole save.

struct CoinPacket0042fb60 {
    char pad0[8];
    i16 lastCoin;
};

struct Player0042fb60 {
    u8 gap0[0xb70 - 0x0];
    CoinPacket0042fb60 *coinPacket;
    u8 padb74[0x1374 - 0xb74];
    u32 flags1410;
};

struct Unk432480World {
    u8 gap0[0x12c - 0x0];
    char *level;
    void *area;
    u8 gap134[0x2bc4 - 0x134];
    AISYS_s *aiSys;
};

extern "C" void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface);
extern "C" f32 GetVehicleAreaRememberSpeed(void);
extern f32 g_unk009c4628;
extern "C" void AveragePlayerCurrentSpeedMul();
extern i32 g_unk00acc678;
extern i32 g_unk00acc664, g_unk00acc66c, g_unk00acc674;

struct CoinType00434f60 {
    char pad0[0xd];
    u8 randomCount;
    char pade[0x10 - 0xe];
    i16 firstModel;
    char pad12[0x3c - 0x12];
};
struct Unk0093e348;
extern "C" Unk0093e348 GizmoPickupType[];
extern "C" i32 GetRandomCoinType();
extern "C" int qrand(void);

struct GameObject_s {
    u8 pad0[0x54 - 0x0];
    CHARACTERDATA *p54;
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0xa4 - 0x8c];
    f32 scaled_radius;
    u8 pada8[0xac - 0xa8];
    f32 collision_radius;
    u8 padb0[0x178 - 0xb0];
    nuvec_s collision_min;
    nuvec_s collision_max;
    u8 pad190[0x1e0 - 0x190];
    f32 height;
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    nuvec_s v200;
    u8 pad20c[0x24c - 0x20c];
    char b24c;
    u8 pad24d[0x257 - 0x24d];
    char b257;
    u8 pad258[0x259 - 0x258];
    u8 object_id;
    u8 pad25a[0x290 - 0x25a];
    u32 u290;
    u8 pad294[0x3cc - 0x294];
    u8 b3cc;
    u8 b3cd;
    u8 pad3ce[0x3e8 - 0x3ce];
    AIPATHINFO path_info;
    u8 pad404[0x490 - 0x404];
    u32 u490;
    u8 pad494[0x9c5 - 0x494];
    char character_context;
    u8 pad9c6[0x1114 - 0x9c6];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c;
    u8 pad1130[0x1134 - 0x1130];
    struct TORPEDOPACKET_s *torpedo;
    u8 pad1138[0x1140 - 0x1138];
    struct GameObject_s *p1140;
    u8 pad1144[0x1198 - 0x1144];
    f32 f1198;
    u8 pad119c[0x1288 - 0x119c];
    u8 b1288;
    u8 pad1289[0x129d - 0x1289];
    u8 shield_hitpoints;
    u8 shield_state;
    u8 pad129f[0x12a9 - 0x129f];
    i8 blade_12a9;
    u8 pad12aa[0x12ae - 0x12aa];
    i8 blade;
    u8 pad12af[0x1374 - 0x12af];

    union {
        u32 flags1410;

        struct {
            u32 : 6;
            u32 dont_move : 1;
            u32 dont_set_stopped : 1;
            u32 : 5;
            u32 doomed_take_damage : 1;
            u32 still_do_take_hit_anim : 1;
            u32 : 8;
            u32 b1410_25 : 1;
            u32 invulnerable : 1;
            u32 : 1;
            u32 not_with_party : 1;
        };

        struct {
            u32 : 25;
            u32 b1410_25_1374 : 1;
        };
    }; // 0x1374

    u8 pad1378[0x138c - 0x1378];
    u32 u138c;
    u8 pad1390[0x13a0 - 0x1390];
    struct AILOCATOR_s *doomed_escape_locator;
    u8 pad13a4[0x1498 - 0x13a4];
    f32 f1498;
    u8 pad149c[0x150c - 0x149c];
    i16 character_id;
    u8 pad150e[0x1522 - 0x150e];
    u8 hitpoints;
    i8 current_hp;
    u8 pad1524[0x15b0 - 0x1524];
};
struct UnkShadowObj;
extern "C" void ConfigureComplexShadow(UnkShadowObj *object);

// from lb1 legogame/unk_00431950.cpp
void FUN_0042fb60() {
    i32 i;
    Player0042fb60 **players = (Player0042fb60 **)Player;
    if (((Unk432480World *)WORLD)->level[0x64] & 2) {
        MenuReset();
    }
    for (i = 0; i < 8; ++i) {
        if (players[i] != 0 && (players[i]->flags1410 & 0x4000000) == 0) {
            ResetPlayer((char *)players[i], 1, 0, 1);
        }
    }
    f32 speed = GetVehicleAreaRememberSpeed();
    if (speed > g_unk009c4628) {
        g_unk009c4628 = speed;
    }
    AveragePlayerCurrentSpeedMul();
    SetPlayer();
    g_unk00acc66c = ((Unk432480World *)WORLD)->area != 0 ? g_unk00acc664 : 0;
    g_unk00acc678 = g_unk00acc674;
    NewLData = 0;
    NewMode = 0;
    for (i = 0; i < 2; ++i) {
        if (players[i] != 0 && players[i]->coinPacket != 0) {
            CoinType00434f60 *type = &((CoinType00434f60 *)GizmoPickupType)[GetRandomCoinType()];
            players[i]->coinPacket->lastCoin = type->firstModel;
            if (type->randomCount > 0) {
                players[i]->coinPacket->lastCoin += (i16)(qrand() / (0xffff / type->randomCount + 1));
            }
        }
    }
    GameObject_s *object = (GameObject_s *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0) {
            object->flags1410 |= 0x200;
        }
    }
    GameFog_Reset();
    ConfigureComplexShadow(0);
}

i32 Game_IgnoreInput(void) {
    return newgamecam != 0;
}

struct PART_s;
struct GIZMOBLOWUP_s;

struct BLOWUPREF_s {
    u32 flags;      // 0x00
    u32 plug_flags; // 0x04
};
struct PLAYERITEMTYPE_s;

struct PART_s {
    union {
        numtx_s transform; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    numtx_s previous_transform; // 0x40
    nuvec_s velocity;           // 0x80
    nuvec_s collision_min;      // 0x8c
    nuvec_s collision_max;      // 0x98
    nuvec_s impact_position;    // 0xa4
    nuvec_s impact_normal;      // 0xb0
    nuvec_s guided_target;      // 0xbc
    nuvec_s previous_position;  // 0xc8
    GameObject_s *owner;        // 0xd4
    GameObject_s *recipient;    // 0xd8
    f32 radius;                 // 0xdc
    f32 glow_radius;            // 0xe0
    f32 collision_radius;       // 0xe4
    f32 gravity;                // 0xe8
    f32 bounce;                 // 0xec
    f32 cutoff_height;          // 0xf0
    f32 time_of_impact;         // 0xf4
    f32 time_step;              // 0xf8
    f32 scale_time;             // 0xfc
    f32 time_remaining;         // 0x100
    f32 initial_time;           // 0x104
    f32 f108;                   // 0x108

    union {
        u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris

        struct {
            u32 : 10;
            u32 ignore_terrain : 1; // bit 10
            u32 : 8;
            u32 record_platform_impact : 1; // bit 19
            u32 : 12;
        };
    }; // 0x10c

    union {
        struct {
            i32 pickup_data;  // 0x110
            i32 pickup_flags; // 0x114
            i32 i118;         // 0x118
        };

        i32 rotation_parameters[6]; // values, then ranges
    }; // 0x110

    union {
        struct {
            i32 rotation[3]; // 0x128
            i32 spin_rate;   // 0x134
        };

        i32 spin_rates[5]; // [3] and [4] about rotation_axes
    }; // 0x128

    u16 rotation_x;      // 0x13c
    u16 rotation_y;      // 0x13e
    u16 rotation_z;      // 0x140
    i16 type;            // 0x142
    u16 u144;            // 0x144
    u8 rotation_axes[2]; // 0x146

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 1;
            u32 stopped : 1;        // bit 1
            u32 impact_pending : 1; // bit 2
            u32 : 1;
            u32 impact_on_platform : 1; // bit 4
            u32 : 27;
        };
    }; // 0x148
    struct nuhspecial_s *source_special;                    // 0x14c
    nuhspecial_s special;                                   // 0x150
    nuvec_s lighting[7];                                    // 0x15c
    void (*callback1b0)(struct PART_s *part);               // 0x1b0
    void *move_callback;                                    // 0x1b4
    void (*deflect_callback)(struct PART_s *part);          // 0x1b8
    void *impact_callback;                                  // 0x1bc
    void (*collision_callback)(struct PART_s *part);        // 0x1c0
    void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
    void (*callback1c8)(struct PART_s *part);               // 0x1c8
    void (*update_callback)(struct PART_s *part);           // 0x1cc
    void (*stop_callback)(struct PART_s *part);             // 0x1d0
    void (*destroy_callback)(struct PART_s *part);          // 0x1d4
    i32 (*draw_callback)(struct PART_s *part);              // 0x1d8
    i32 inline_debris_handle;                               // 0x1dc
    i32 *debris_key;                                        // 0x1e0
    i32 *lighting_template;                                 // 0x1e4
    i32 trail_effects[2];                                   // 0x1e8
    f32 trail_rates[2];                                     // 0x1f0
    i32 impact_effect;                                      // 0x1f8
    i32 kill_effect;                                        // 0x1fc
    i32 impact_part;                                        // 0x200
    i32 i204;                                               // 0x204
    i32 i208;                                               // 0x208
    f32 kill_effect_scale;                                  // 0x20c
    u32 platform_id;                                        // 0x210
    u16 damage;                                             // 0x214
    i8 force_player_mask;                                   // 0x216
    i8 hostility;                                           // 0x217
    u8 first_frame;                                         // 0x218
    u8 surface219;                                          // 0x219
    u8 b21a;                                                // 0x21a
    i8 effect_slot;                                         // 0x21b
    f32 item_lifetime;                                      // 0x21c
    struct GIZMOBLOWUP_s *carried_blowup;                   // 0x220
    f32 f224;                                               // 0x224

    union {
        i32 force_flags;                     // 0x228
        struct GIZMOBLOWUP_s *thrown_blowup; // 0x228, what a super carry throws (FUN_lb1x00643e90)
    }; // 0x228

    union {
        f32 reflection_height; // 0x22c
        f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
    }; // 0x22c

    BLOWUPREF_s blowup; // 0x230
    void *target;       // 0x238
    u8 target_kind;     // 0x23c
    u8 b23d;            // 0x23d
    u8 pad23e[0x240 - 0x23e];
    CHARACTERDATA *hat;          // 0x240
    PLAYERITEMTYPE_s *item_type; // 0x244
    f32 item_timer;              // 0x248
    u8 pad24c[0x250 - 0x24c];
};
struct AddPartLightData;

struct AddPartParams {
    NUMTX *matrix;                   // 0x00
    NUVEC *position;                 // 0x04
    NUVEC *velocity;                 // 0x08
    struct GameObject_s *owner;      // 0x0c
    struct GameObject_s *recipient;  // 0x10
    f32 start_radius;                // 0x14
    f32 end_radius;                  // 0x18
    f32 gravity;                     // 0x1c
    f32 bounce;                      // 0x20
    nuhspecial_s *special;           // 0x24
    i32 part_id;                     // 0x28
    u32 flags;                       // 0x2c
    PART_ACTION callback_30;         // 0x30
    PART_MOVE move_fn;               // 0x34
    PART_ACTION deflect_fn;          // 0x38
    PART_ACTION impact_fn;           // 0x3c
    PART_ACTION collision_fn;        // 0x40
    PART_KILL kill_fn;               // 0x44
    PART_ACTION unknown_fn_48;       // 0x48
    PART_ACTION update_fn;           // 0x4c
    PART_ACTION stop_fn;             // 0x50
    PART_ACTION destroy_fn;          // 0x54
    PART_DRAW draw_fn;               // 0x58
    i32 effect_id_5c;                // 0x5c
    i32 *debris_handle;              // 0x60
    i32 trail_effect_a;              // 0x64
    i32 trail_effect_b;              // 0x68
    f32 trail_rate_a;                // 0x6c
    f32 trail_rate_b;                // 0x70
    i32 impact_effect;               // 0x74
    i32 impact_part;                 // 0x78
    i32 kill_effect;                 // 0x7c
    f32 effect_scale;                // 0x80
    i32 word_84;                     // 0x84
    i32 word_88;                     // 0x88
    f32 float_8c;                    // 0x8c
    i32 *lighting_handle;            // 0x90
    i32 lighting_id;                 // 0x94
    f32 lifetime;                    // 0x98
    f32 time_step;                   // 0x9c
    u32 hostility_group;             // 0xa0
    AddPartLightData *lighting_data; // 0xa4
    f32 lighting_scale_x;            // 0xa8
    f32 lighting_scale_y;            // 0xac
    f32 lighting_scale_z;            // 0xb0
    f32 fade_time;                   // 0xb4
    u32 rotation_parameters[6];      // 0xb8
    f32 model_scale;                 // 0xd0
    u8 flicker_flags;                // 0xd4
};

void Jump_CalcLaunchVel(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 NewBlockAction(GameObject_s *obj);
struct nupad_s;
void NewRumble(struct nupad_s *pad, float strength, i32);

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

void GameCam_Judder(gamecamera_s *camera, f32 amount, i32 axis, nuvec_s *source);
void FUN_004c1f20(GameObject_s *p);

// from lb1 batman/unk_00431950.cpp
extern "C" void DeflectPart(struct PART *part_, struct gameobject_s *object_, f32 speed, f32 gravity, i32 deflect, i32 debris) {
    struct PART_s *part = (struct PART_s *)part_;
    struct GameObject_s *object = (struct GameObject_s *)object_;
    NUMTX matrix = part->transform;
    u32 flags = part->flags10c;
    i32 type = part->type;
    GameObject_s *owner = part->owner;
    nuhspecial_s *special = part->source_special;
    f32 radius = part->collision_radius;
    nuvec_s velocity;
    AddPartParams params;
    KillPart((struct PART *)part, 0);
    if (deflect != 0 && owner != 0) {
        if ((object->flags1fc & 0x80) != 0 && owner->b24c == -1) {
            Jump_CalcLaunchVel(&velocity, (nuvec_s *)&matrix.m30, &owner->collision_position, &owner->velocity, speed, gravity);
        } else {
            velocity.x = velocity.y = 0.0f;
            velocity.z = 2.0f;
            NuVecRotateX(&velocity, &velocity, (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
            NuVecRotateY(&velocity, &velocity, (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f + (object->movement_facing_angle - 0x1555)));
        }
        params = (*(struct AddPartParams *)&Default_ADDPART);
        params.matrix = &matrix;
        params.velocity = &velocity;
        params.start_radius = radius;
        params.gravity = gravity;
        params.part_id = type;
        params.special = special;
        params.flags = flags;
        params.owner = object;
        params.collision_fn = (PART_ACTION)(void (*)(PART_s *))PartCollide_3D;
        params.time_step = FRAMETIME;
        PART_s *deflected = (struct PART_s *)AddPart((struct ADDPART *)&params);
        if (deflected != 0) {
            deflected->force_flags = ObjHitObj_Flags(object);
            if (part->deflect_callback != 0) {
                part->deflect_callback(deflected);
            }
        }
    }
    if (object != 0) {
        if (object->character_context == 0x18) {
            NewBlockAction(object);
        }
        NewRumble((struct nupad_s *)object->p1114->bound_pad, 0.75f, 0);
        GameCam_Judder(((struct gamecamera_s *)GameCam), -0.2f, 0, 0);
        if (debris != -1) {
            FUN_004c1f20(object);
        }
    }
}

extern f32 g_unk009c5a14;
extern i32 g_unk00aca8f8;

struct Level0042fd50 {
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

struct Progress0042fd50 {
    char pad0[0x2800];
    u32 flags;
    char pad2804[0x2c28 - 0x2804];
    char flow[1];
};
struct RS_SCN;

struct ObjectSys0042fd50 {
    char pad0[0x210];
    u32 flags;
};
struct Unk639100Sys;
struct List006323a0;
struct List00430f30;

struct List00656910 {
    void Reset();
};

struct World00435140 {
    u8 gap0[0x11c - 0x0];
    i32 resetFlags;
    u8 gap120[0x12c - 0x120];
    Level0042fd50 *level;
    Area00435140 *area;
    Progress0042fd50 *progress;
    u8 gap138[0x140 - 0x138];
    RS_SCN *scene;
    u8 gap144[0x2968 - 0x144];
    GAMEANIMSYS *gameAnimSys;
    u8 gap296c[0x29a0 - 0x296c];
    ObjectSys0042fd50 *objectSys;
    u8 pad29a4[0x2ac0 - 0x29a4];
    cutsys_s *cutSys;
    u8 pad2ac4[0x2ad4 - 0x2ac4];
    nugspline_s **splines;
    GIZMOSYS *gizmoSys;
    GIZFLOW *gizFlow;
    u8 pad2ae0[0x2bb8 - 0x2ae0];
    Unk639100Sys *platforms;
    u8 pad2bbc[0x2bc4 - 0x2bbc];
    AISYS_s *aiSys;
    u8 pad2bc8[0x4754 - 0x2bc8];
    char *p4754;
    u8 pad4758[0x5190 - 0x4758];
    level_sfx_pulse_prefix_s *pulses;
    u8 pad5194[0x5200 - 0x5194];
    i32 blowupTargets;
    u8 pad5204[0x521c - 0x5204];
    List006323a0 *list528c;
    u8 pad5220[0x5274 - 0x5220];
    char *traffic;
    u8 *backdrop;
    u8 pad527c[0x5284 - 0x527c];
    List00430f30 *list5300;
    i32 beltActive;
    u8 pad528c[0x5338 - 0x528c];
    List00656910 *list53b4;
};

#define WORLD00435140 ((World00435140 *)WORLD)
void FUN_004a77e0(i32 index, char *src);
extern f32 g_unk00acb07c;
struct RS_PROG;
#define WORLDINFO0042fd50 ((WORLDINFO_s *)WORLD)
struct CutWorld;
extern i32 g_unk00a28b4c;
void FUN_00434f60();
void Rail_Reset(List006323a0 *list);
void FUN_00612090();
void FUN_005f8b30();
void FUN_005d83f0(void);
extern "C" void Bolts_Reset();
void Unk_0040e990(void);
void PartsClear(void);
void ResetExplosions(void);
void ResetShoveSystem(void);
void FUN_006374f0(i32 a, i32 b);
void GameCam_Reset(GAMECAMERA *cam);
void Tag_ResetTransfers(void);
void FUN_00659480(char *sys);
void Backdrop_initLists(u8 *obj);
void Pulses_Reset(level_sfx_pulse_prefix_s *system);
extern TIMER g_unk00a95fa4;
void Unk_ClearShort_004e27e0(void);
extern nuvec_s g_unk009c59e4;
struct Unk63fd30Owner;
void FUN_0063fd30(Unk63fd30Owner *owner);
extern i32 g_unk00ad10bc;

struct MissionSys00434630 {
    char pad0[0x1c];
    u8 count;
};

extern f32 g_unk009c5ffc;
struct AiAlertObj;
extern AiAlertObj *g_alertObjA;
extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;
extern u32 g_unk009623b4;
void FUN_005f8b20(int *p);
extern u32 g_unk00aca1f0;
extern u32 g_unk00aca1f4;
extern u32 g_unk00aca1f8;
struct RippleResetView;
void RippleReset(RippleResetView *v);
extern RIPPLE_SET *g_unk009c5b24;
struct GRVWorld;
struct Unk00655990Obj;
void HideAllFaderSpecials(Unk00655990Obj *obj);
extern f32 chattersfxwait;
extern f32 g_unk009c5b30;
extern f32 g_unk009c5b34;
extern i32 last_chatter_sfx;
extern i32 g_unk0093a4c4[2];
extern f32 g_unk00aca890;
extern f32 g_unk00aca83c;
extern i32 g_unk00aca908;
extern i32 g_unk00aca8c8;
extern i32 g_unk00aca458;
extern i32 g_unk009c5b54;
extern i32 g_unk009c5b4c;
extern i32 g_unk009c5a58;
void GameAnimSys_ReStoreProgress(GAMEANIMSYS *system, i32 index);
void List00430f30ClearFlag(List00430f30 *l);
struct GIZMOBLOWUPTYPE_s;
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac73a0;
void FUN_0041e3e0();
void FUN_00637e50(i32 restore_progress);

struct Object0042fd50 {
    u8 gap0[0x1fc - 0x0];
    u32 flags1fc;
    u8 gap200[0x1140 - 0x200];
    void *rider;
    u8 pad1144[0x129e - 0x1144];
    u8 hitPoints;
    u8 pad129f[0x1498 - 0x129f];
    f32 spawnTimer;
};

#define PLAYERS0042fd50 ((Object0042fd50 **)Player)
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);
void FUN_005f52c0(GameObject_s *obj, i32 current);
void InitPartyCharacterScript(GameObject_s *obj, i32 flag);
struct Unk006be0e0Proc;
struct Unk5edc20World;
void FUN_005f4b50(Unk5edc20World *world);
extern i32 g_unk009c5a54;
void FUN_00445230(i32 check_hostility);
void ResetRadios(void);
struct PlatWorld;
void FUN_00636520(PlatWorld *world);
void FUN_00409230(char *p);
void FUN_0040a6b0(char *a, char *objs);
extern f32 g_unk009cb090;
f32 FUN_004b9f70(void);
extern u32 g_unk009ca1b0[2];
extern i32 g_unk00936e34;
void FUN_004f2bc0(char *world);
void FUN_00639100(Unk639100Sys *sys);
struct OPTIONSSAVE_s;
void SetDefaultAudioOptions005a0700(i32 a, OPTIONSSAVE_s *options);
extern i32 g_unk00acb070;
extern i32 g_unk00acafd0;
extern i32 g_unk009c5a60;
void FUN_006170b0(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6);
extern void *g_unk00acb7a8;
struct Obj00636110;
void SetBonusCoinTarget(Obj00636110 *w);
extern i32 g_unk009c5a5c;
void Unk_0061b560(void);
extern f32 g_unk00936944;
struct FLOWPROGRESS;
void CreditsClearDebris(char *obj);
void Credits_FillFlags(char *p);
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count);
struct SUPERCOUNTER;
extern SUPERCOUNTER *g_unk00ab096c;
void Tag_SetMode(i32 mode, f32 a, i32 b);
extern i32 g_unk009c90a4;
extern i32 g_unk00aca42c;
extern i32 g_unk00aca424;
