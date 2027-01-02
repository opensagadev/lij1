// legogame/game.cpp: ported from saga-pc.
#include <new>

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
#include "nu2api/numusic/numusic.h"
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

extern "C" int qrand(void);

struct LEVELDATA_s;
struct AREADATA_s;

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

struct GameFnConfig { // GCDataList entry
    u8 pad0[0xf0];
    u32 flags; // 0xf0
    u32 extra; // 0xf4
    u8 padf8[0x1a0 - 0xf8];
    u8 weapon_type; // 0x1a0
};

struct GameFnCharacter { // CDataList entry, size 0x48
    i32 name_id;
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 0x8];
    GameFnConfig *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct GameFnObject {
    GameFnObject *link; // 0x0
    u8 pad4[0x54 - 0x4];
    GameFnCharacter *character_data; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xa8 - 0x8c];
    f32 scale; // 0xa8
    u8 padac[0x17c - 0xac];
    f32 f17c;
    u8 pad180[0x1e0 - 0x180];
    f32 f1e0;
    u8 pad1e4[0x1fc - 0x1e4];
    u32 flags1fc;
    u8 pad200[0x220 - 0x200];
    f32 water_height; // 0x220
    u8 pad224[0x24c - 0x224];
    i8 player_index; // 0x24c
    i8 ground_flags; // 0x24d
    u8 pad24e;
    i8 ground_layer; // 0x24f
    u8 pad250;
    i8 surface; // 0x251
    u8 pad252;
    i8 b253;
    u8 pad254[0x257 - 0x254];
    i8 dead; // 0x257
    u8 pad258[0x364 - 0x258];
    GameFnObject *target; // 0x364
    f32 target_distance;  // 0x368
    u8 pad36c[0x374 - 0x36c];
    GameFnObject *attacker; // 0x374
    u8 pad378[0x9c5 - 0x378];
    i8 context; // 0x9c5
    u8 pad9c6[0x1378 - 0x9c6];
    u32 flags1378;
    u8 pad137c[0x1488 - 0x137c];
    f32 f1488;
    u8 pad148c[0x14ac - 0x148c];
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id; // 0x150c
    u8 pad150e[0x151f - 0x150e];
    u8 reflection_enabled; // 0x151f
    u8 pad1520[0x15a0 - 0x1520];
    i16 s15a0;
    i16 s15a2;
};

struct GameFnWorld {
    u8 pad0[0x12c];
    LEVELDATA_s *level; // 0x12c
    u8 pad130[0x2ac0 - 0x130];
    struct cutsys_s *cutscene_sys; // 0x2ac0
};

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

struct SUIT_s;
struct SuitRouteList;

struct GameFnSuit { // size 0x44
    u8 pad0[0x40];
    i16 character_id; // 0x40
    u8 pad42[0x44 - 0x42];
};

struct GameFnSuitTable {
    GameFnSuit *items;
    i32 count;
};

struct GameFnSuitObject {
    u8 pad0[0x80];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x112c - 0x8c];
    GameFnSuit *suit; // 0x112c
    u8 pad1130[0x150c - 0x1130];
    i16 character_id; // 0x150c
};
struct GameObject_s;
extern SuitRouteList *g_itemTable;
extern u32 g_unk00acc690;
i32 Unk_FindItemIndex(char *item);
void InitPlayerAI(GameObject_s *object);

// from lb1 batman/unk_00431950.cpp
i32 FUN_0042d820(GameFnSuitObject *object, i32 reverse, i32 play_sfx) {
    i32 first;
    i32 i;
    if (object->suit != NULL) {
        i = Unk_FindItemIndex((char *)object->suit);
        first = i;
        do {
            if (reverse != 0) {
                i--;
            } else {
                i++;
            }
            if (i < 0 || i == 10) {
                return 0;
            }
            if (((GameFnSuitTable *)g_itemTable)->items[i].character_id != object->character_id) {
                return 0;
            }
            if (i == first) {
                return 0;
            }
        } while ((g_unk00acc690 & (1 << i)) == 0);
        if (i != -1) {
            NewPlayerCharacter((GAMEOBJECT *)object, object->character_id, -1, 1);
            if (play_sfx != 0) {
                if (reverse != 0) {
                    GameAudio_PlaySfx(0x2c, &object->collision_position, 0, 0);
                } else {
                    GameAudio_PlaySfx(0x2d, &object->collision_position, 0, 0);
                }
            }
            object->suit = &((GameFnSuitTable *)g_itemTable)->items[i];
            InitPlayerAI((GameObject_s *)object);
            return 1;
        }
    }
    return 0;
}

struct GameFnPathInfo { // size 0x1c
    i32 values[7];
};

struct GameFnAiObject {
    u8 pad0[0x3cc];
    u8 b3cc;
    u8 b3cd;
    u8 pad3ce[0x3e8 - 0x3ce];
    GameFnPathInfo path_info; // 0x3e8
    u8 pad404[0x490 - 0x404];
    u32 u490;
    u8 pad494[0x112c - 0x494];
    char *suit; // 0x112c
    u8 pad1130[0x1374 - 0x1130];
    u32 flags1374_0 : 23;
    u32 b1374_23 : 1;
    u32 flags1374_24 : 8;
    u8 pad1378[0x138c - 0x1378];
    u32 u138c;
    u8 pad1390[0x13a0 - 0x1390];
    void *doomed_escape_locator; // 0x13a0
    u8 pad13a4[0x150c - 0x13a4];
    i16 character_id; // 0x150c
};
struct GameObject_s;
extern i16 g_unk00908708;
extern "C" i16 ID_DEFAULTCHARACTER_B;
char *FUN_00618b50(i32 id, i32 a);
char *Unk_FindItemByIds(i32 id);
void InitPlayerAI(GameObject_s *object);

// from lb1 batman/unk_00431950.cpp
void FUN_0042d970(GameFnAiObject *obj, i32 flag) {
    char *old = obj->suit;
    if (obj->character_id == g_unk00908708 || obj->character_id == ID_DEFAULTCHARACTER_B) {
        if (flag != 0) {
            obj->suit = FUN_00618b50(obj->character_id, 1);
            if (obj->suit == NULL) {
                obj->suit = Unk_FindItemByIds(obj->character_id);
            }
        } else {
            obj->suit = Unk_FindItemByIds(obj->character_id);
        }
    } else {
        obj->suit = NULL;
    }
    if (old != obj->suit) {
        void *c = obj->doomed_escape_locator;
        u8 a = obj->b3cc;
        u32 bit = obj->b1374_23;
        u8 b = obj->b3cd;
        GameFnPathInfo path_info = obj->path_info;
        u32 d = obj->u138c;
        u32 e = obj->u490;
        InitPlayerAI((GameObject_s *)obj);
        obj->doomed_escape_locator = c;
        obj->b1374_23 = bit;
        obj->b3cc = a;
        obj->b3cd = b;
        obj->path_info = path_info;
        obj->u138c = d;
        obj->u490 = e;
    }
}

void FUN_0042d6d0(Unk0042d6d0Obj *obj) {
    if (obj->cdc > 0) {
        if (VehicleArea != 0) {
            DrawBuildUpTime = COINMSGTIME + 1.0;
            return;
        }
        if (obj->b102 == 1) {
            AddGameDebris(WORLD->game_debris_sys, 0x38, (nuvec_s *)obj->pos);
            if (WORLD->area != NULL && (WORLD->area->flags & 0x100) != 0) {
                obj->f94 += qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f;
                obj->f98 += qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f;
                obj->f9c += qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f;
                obj->bfd = 0;
            }
        }
    }
}

i32 FUN_0042d6a0(GameFnObject *object) {
    if (object->character_data->game_character->weapon_type == 0 && (object->character_data->model_flags & 0x80) != 0) {
        return 0x7f;
    }
    return object->s15a2;
}

i32 FUN_0042d670(GameFnObject *object) {
    if (object->character_data->game_character->weapon_type == 0 && (object->character_data->model_flags & 0x80) != 0) {
        return 0x7e;
    }
    return object->s15a0;
}

i32 FUN_006338d0(struct PickV *o);
extern f32 g_unk009652c8;

struct APIDEBRISSYS_s {
    u8 pad0[0xc - 0x0];
};

extern i32 g_unk00aca57c;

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

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00909a84;

extern "C" void GameCam_NewShake(GAMECAMERA *camera, f32 a, f32 b, f32 c);

i32 FUN_0042db60(GameFnObject *object, GameFnObject *other) {
    if ((object->flags1378 & 0x1000) != 0 && Cheat_IsOn(&g_unk00909a84) != 0) {
        GameAudio_PlaySfx(0x5b, other != NULL ? &other->collision_position : &object->collision_position, 0, 0);
        GameCam_NewShake(NULL, 0.75f, 0.75f, 1.0f);
        return -1;
    }
    return 1;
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

extern LEVELDATA_s *g_unk009c387c;
extern LEVELDATA_s *g_unk009c38d4;
extern i32 g_unk009c8cf4;
extern i32 g_unk009c9cdc;

struct cutinfo_s *FUN_0042dc60(GameFnWorld *world) {
    if (world->level == g_unk009c387c) {
        if (g_unk009c8cf4 != 0) {
            return CutScene_Find(world->cutscene_sys, "LostTemple_OutroLose");
        }
    } else if (world->level == g_unk009c38d4 && g_unk009c9cdc != 0) {
        return CutScene_Find(world->cutscene_sys, "BattleOnTheBridge_MidtroLose");
    }
    return NULL;
}

i32 Unk_0042dcd0(void) {
    return 0;
}

extern i32 g_unk009b55d4;
extern LEVELDATA_s *g_unk009c386c;
extern LEVELDATA_s *g_unk009c391c;
extern LEVELDATA_s *g_unk009c38a0;
i32 FUN_0050b380(WORLDINFO_s *world);
i32 FUN_0050cfe0(void);

i32 FUN_0042dce0(void) {
    i32 handle;
    if (g_unk009b55d4 != 0) {
        handle = music_man.GetTrackHandle(8, "RA_LostTemple_B_Spiders");
        if (handle != -1) {
            music_man.SelectTrackByHandle(8, handle);
            music_man.PlayTrack(8);
        }
        g_unk009b55d4 = 0;
    }
    if (((GameFnWorld *)WORLD)->level == g_unk009c386c && FUN_0050b380(WORLD) != 0) {
        return 1;
    }
    if (((GameFnWorld *)WORLD)->level == g_unk009c391c && GameCam->sock_position.sock_index != 1) {
        return 1;
    }
    if (((GameFnWorld *)WORLD)->level == g_unk009c38a0 && FUN_0050cfe0() != 0) {
        return 1;
    }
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

extern f32 g_unk009b55d8;
extern LEVELDATA_s *g_unk009c38b0;
extern "C" i32 Arcade;
extern "C" i32 DoubleScore;
extern "C" i32 Cheat_PowerUpActive(i32 player);
i32 FUN_0050b710(WORLDINFO_s *world);
i32 FUN_00513cf0(WORLDINFO_s *world);
i32 FUN_00507240(WORLDINFO_s *world);
i32 FUN_005072a0(WORLDINFO_s *world);
i32 FUN_0042dfd0(i32 id);

i32 FUN_0042e000(void) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 i;
    if (g_unk009b55d8 > 0.0f) {
        g_unk009b55d8 -= FRAMETIME;
        if (g_unk009b55d8 < 0.0f) {
            g_unk009b55d8 = 0.0f;
        }
    }
    if (FUN_0050b380(WORLD) != 0) {
        return 1;
    }
    if (Arcade != 0 || DoubleScore != 0 || Cheat_PowerUpActive(-1) != 0 || ((GameFnWorld *)world)->level == g_unk009c38b0 ||
        FUN_0050b710(world) != 0 || FUN_00513cf0(WORLD) != 0) {
        return 1;
    }
    if (FUN_00507240(WORLD) != 0) {
        return 0;
    }
    if (FUN_005072a0(WORLD) != 0 || g_unk009b55d8 > 0.0f) {
        return 1;
    }
    for (i = 0; i < 2; i++) {
        GameFnObject *object = ((GameFnObject **)Player)[i];
        if (object != NULL && (object->flags1fc & 0x80) != 0) {
            if (object->attacker != NULL && object->attacker->link != NULL && FUN_0042dfd0(object->attacker->link->character_id) == 0) {
                return 1;
            }
            if (object->target != NULL && object->target->dead == 0 && object->target_distance < 3.0f && object->target->link != NULL &&
                FUN_0042dfd0(object->target->link->character_id) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern i16 g_unk00908a14;
extern i16 g_unk00908a18;

i32 FUN_0042dfd0(i32 id) {
    if (id == g_unk00908a18 || id == g_unk00908a14) {
        return 1;
    }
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

extern LEVELDATA_s *g_unk009c3ab8;
extern LEVELDATA_s *g_unk009c398c;

void FUN_0042e260(GameFnObject *object) {
    if (((GameFnWorld *)WORLD)->level == g_unk009c3ab8) {
        if (object->position.z > 20.75f) {
            object->reflection_enabled = 3;
            object->reflection_height = 22.4f;
        }
        if (object->position.x < -20.75f) {
            object->reflection_enabled = 1;
            object->reflection_height = -22.4f;
        }
    }
    if (((GameFnWorld *)WORLD)->level == g_unk009c398c && object->position.x > -56.0 && object->position.x < -50.0 &&
        object->position.z > -5.4f && object->position.z < -4.0f) {
        object->reflection_enabled = 3;
        object->reflection_height = -4.128f;
    }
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

extern LEVELDATA_s *g_unk009c3938;
extern LEVELDATA_s *g_unk009c393c;
extern LEVELDATA_s *g_unk009c3940;
struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;
struct GameObject_s;

struct GameFnLevel {
    u8 pad0[0x62];
    i16 index; // 0x62
};

struct GameFnCutScene {
    char name[0x2c];
    i16 s2c; // 0x2c
};

i32 FUN_0048bf00(GameObject_s *obj, i32 kind);
void FUN_0043a0b0(GameObject_s *obj, i32 a, f32 b);
extern "C" GIZAIMESSAGE_s *SetGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel, f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

void FUN_0042e4e0(GameFnCutScene *cut, GameFnObject *object, u32 flags) {
    i32 count;
    if (((GameFnWorld *)WORLD)->level != g_unk009c3938) {
        return;
    }
    if (cut != NULL && NuStrICmp(cut->name, "Grail") == 0) {
        if ((flags & 0x80) != 0) {
            if ((object->flags1fc & 0x80) != 0) {
                count = FUN_0048bf00((GameObject_s *)object, 1);
                if (count > 0) {
                    AddPickups(count, 0, 0, 0, &object->collision_position, NULL, 2.0f, object->player_index, 1.0f, 2000000.0f, NULL, 1, 0);
                }
            }
            FUN_0043a0b0((GameObject_s *)object, 1, 0.0f);
            KillPlayer((GAMEOBJECT *)object, 3, 1, NULL);
            SetGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, "KnightAttack", 1.0f, NULL);
            cut->s2c = 0;
            return;
        }
        if ((flags & 0x100) != 0) {
            if (FreePlay != 0) {
                if (g_unk009c393c != NULL) {
                    GoToNewLevel(((GameFnLevel *)g_unk009c393c)->index);
                }
            } else if (g_unk009c3940 != NULL) {
                GoToNewLevel(((GameFnLevel *)g_unk009c3940)->index);
            }
        }
    }
}

void FUN_0042e490(char *name, i32 type) {
    if (name == NULL) {
        return;
    }
    if (type == 0xf) {
        sprintf(name, "Plug ID Torch");
    } else if (type == 0x10) {
        sprintf(name, "Plug ID Sword");
    }
}

extern LEVELDATA_s *g_unk009c3aac;

i32 FUN_0042e650(GameFnWorld *world) {
    if (world->level == g_unk009c3aac && GameCam->sock_position.sock_index == 2) {
        return 1;
    }
    return 0;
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

struct MoveObj;
void Unk_0040bc20(struct MoveObj *object, struct nuvec_s *out);

// The shard system's get_target: where collected shards fly to.
void FUN_0042e6f0(GameObject_s *object, nuvec_s *target) {
    Unk_0040bc20((MoveObj *)object, target);
}

struct GameFnArea { // ADataList entry, size 0xac
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xac - 0x80];
};
struct GameFnHubArea;
extern GameFnHubArea *g_unk009c3bf4;
extern LEVELDATA_s *g_unk009c3858;

extern LEVELDATA_s *g_unk009c385c;

LEVELDATA_s *FUN_0042e9b0(u8 *object) {
    i8 area = object[0xab];
    if (area != -1) {
        if (&((GameFnArea *)ADataList)[area] == (GameFnArea *)g_unk009c3bf4) {
            return g_unk009c385c;
        }
        if ((((GameFnArea *)ADataList)[area].flags & 4) != 0) {
            return g_unk009c385c;
        }
    }
    return g_unk009c3858;
}

struct GameFnHubArea {
    u8 pad0[0x80];
    u8 index; // 0x80
};

struct GameFnStoryArea { // ADataList entry, size 0xac
    u8 pad0[0x8a];
    i8 episode; // 0x8a
    u8 pad8b[0xac - 0x8b];
};

extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
extern GameFnHubArea *g_unk009c3bf4;
extern GameFnHubArea *g_unk009c3bf8;
extern GameFnHubArea *g_unk009c3bfc;
extern LEVELDATA_s *g_unk009c3858;
extern "C" i32 Arcade;
extern char *g_unk0090a268[5];

i32 FUN_0042ea00(void) {
    i32 area;
    i32 episode;
    if (Arcade != 0 || g_unk00935f14 == -1) {
        return 0;
    }
    area = g_unk00935f14;
    episode = ((GameFnStoryArea *)ADataList)[area].episode;
    if (episode == -1 && (g_unk009c3bfc == NULL || area != g_unk009c3bfc->index) &&
        (g_unk009c3bf8 == NULL || area != g_unk009c3bf8->index) && (g_unk009c3bf4 == NULL || area != g_unk009c3bf4->index) &&
        g_unk00acc650 != -1) {
        episode = ((GameFnStoryArea *)ADataList)[g_unk00acc650].episode;
        area = g_unk00acc650;
    }
    if (episode == 0 || (g_unk009c3bfc != NULL && area == g_unk009c3bfc->index)) {
        return (i32)g_unk0090a268[qrand() / (0xffff / 3 + 1)];
    }
    if (episode == 1 || (g_unk009c3bf8 != NULL && area == g_unk009c3bf8->index)) {
        return (i32)g_unk0090a268[3];
    }
    if (episode == 2 || (g_unk009c3bf4 != NULL && area == g_unk009c3bf4->index)) {
        return (i32)g_unk0090a268[4];
    }
    if (LastLData == TITLES_LDATA && NewLData == (LEVELDATA *)g_unk009c3858) {
        return (i32)g_unk0090a268[qrand() / (0xffff / 3 + 1)];
    }
    return 0;
}

struct GameFnItemType {
    u8 pad0[0x30];
    u32 flags; // 0x30
};

struct GameFnConfigFull { // GCDataList entry, size 0x1cc
    u8 pad0[0xf0];
    u32 flags;  // 0xf0
    u32 extra;  // 0xf4
    u32 flags2; // 0xf8
    u8 padfc[0x16e - 0xfc];
    i16 item_type; // 0x16e
    u8 pad170[0x1c9 - 0x170];
    i8 security_door_type; // 0x1c9
    u8 pad1ca[0x1cc - 0x1ca];
};

extern u32 g_unk00ace85c;
extern u32 g_unk00ace990;
i32 SecurityDoor_FindTypeIX(char *name);
struct PLAYERITEMTYPE_s;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

void FUN_0042e7b0(void) {
    i32 enemy;
    i32 thuggee;
    GameFnConfigFull *config;
    GameFnCharacter *character;
    i32 i;
    g_unk00ace990 |= 0x1ff;
    g_unk00ace85c |= 0x15e;
    enemy = SecurityDoor_FindTypeIX("Enemy");
    thuggee = SecurityDoor_FindTypeIX("Thuggee");
    config = (GameFnConfigFull *)GCDataList;
    character = (GameFnCharacter *)CDataList;
    for (i = 0; i < CHARCOUNT; i++, character++, config++) {
        u32 flags;
        if ((config->flags2 & 0x80000000) != 0) {
            config->extra |= 1;
        }
        if ((config->flags & 0x20000) != 0) {
            config->extra |= 4;
        }
        flags = 0;
        if (config->item_type != -1) {
            GameFnItemType *item = (GameFnItemType *)PlayerItemType_FindFromIx(config->item_type);
            if (item != NULL) {
                flags = item->flags;
            }
        }
        if ((flags & 0x100000) != 0) {
            config->extra |= 8;
        }
        if ((flags & 0x10) != 0) {
            config->extra |= 0x10;
        }
        if ((flags & 0x20) != 0) {
            config->extra |= 0x20;
        }
        if (config->security_door_type >= 0) {
            if (config->security_door_type == enemy) {
                config->extra |= 0x80;
                if ((flags & 0x800000) != 0) {
                    config->extra |= 2;
                }
            } else if (config->security_door_type == thuggee) {
                config->extra |= 0x40;
            }
        }
        if ((character->model_flags & 0x40000) != 0) {
            config->extra |= 0x100;
        }
    }
}

i32 FUN_0042e990(GameFnObject *object) {
    if ((object->character_data->model_flags & 0x20) != 0) {
        return SetProtocolDroidFallAnim((GAMEOBJECT *)object);
    }
    return -1;
}

extern u32 g_unk00ace990;

void FUN_0042e700(void) {
    GameFnCharacter *character = (GameFnCharacter *)CDataList;
    GameFnConfig *config = (GameFnConfig *)GCDataList;
    i32 i;
    g_unk00ace990 |= 0x1ffff;
    for (i = 0; i < CHARCOUNT; i++, character++) {
        if ((character->model_flags & 0x400000) != 0) {
            config->extra |= 0x100;
        }
        if ((character->model_flags & 0x2000000) != 0) {
            config->extra |= 0x200;
        }
        if ((character->model_flags & 0x4000000) != 0) {
            config->extra |= 0x400;
        }
        if ((config->flags & 0x800000) != 0) {
            config->extra |= 0x800;
        }
    }
}

struct GameFnAreaState { // size 0x10
    u8 complete;
    u8 pad1[0xf];
};

extern AREADATA_s *g_unk009c3bac;
extern u8 g_unk009aceb7[];
extern LEVELDATA_s *g_unk009c3878;

i32 FUN_0042e910(char *object, i32 flag) {
    if (g_unk009c3bac != NULL && g_unk009aceb7[((u8 *)g_unk009c3bac)[0x80] * 0x10] == 0) {
        if (((GameFnWorld *)WORLD)->level != g_unk009c3878 || flag != 0 || NuStrICmp(object + 0xfe, "big_crate1") != 0) {
            return 0;
        }
    }
    return 1;
}

extern char *g_unk0090a280;

i32 Unk_0042ebb0(void) {
    return (i32)g_unk0090a280;
}

i32 Unk_0042ebc0(void) {
    return 0;
}

extern char *g_unk0090a284;

i32 Unk_0042ebd0(void) {
    return (i32)g_unk0090a284;
}

extern LEVELDATA_s *g_unk009c386c;
extern nuvec_s g_unk0090a288;

i32 FUN_0042ed70(GameFnObject *object) {
    if (g_unk009c386c != NULL && ((GameFnWorld *)WORLD)->level == g_unk009c386c &&
        NuVecDistSqr(&object->collision_position, &g_unk0090a288, NULL) < 2.25f) {
        return 1;
    }
    return 0;
}

extern LEVELDATA_s *g_unk009c38fc;

i32 FUN_0042ec70(GameFnObject *object) {
    if ((object->character_data->model_flags & 0x2000) == 0 && object->ground_flags != 0 && object->context == -1) {
        if ((object->b253 != 0 || (object->ground_layer == 4 && object->f17c < object->water_height)) &&
            object->water_height - (object->f1488 * object->scale + object->position.y) > object->f1e0 * 0.5) {
            return 1;
        }
        if (StartupGameFlag0 != 0 && g_unk009c38fc != NULL && ((GameFnWorld *)WORLD)->level == g_unk009c38fc &&
            object->position.y < 1.25f && (object->surface == 0x11 || object->ground_layer == 8)) {
            return 1;
        }
    }
    return 0;
}

extern LEVELDATA_s *g_unk009c3958;

i32 FUN_0042ec40(void) {
    if (WORLD != NULL && ((GameFnWorld *)WORLD)->level == g_unk009c3958) {
        return 1;
    }
    return 0;
}

extern LEVELDATA_s *g_unk009c3868;

i32 FUN_0042ebe0(i32 unused, nuvec_s *direction) {
    direction->x = 0.0f;
    direction->z = 0.0f;
    if (((GameFnWorld *)WORLD)->level == g_unk009c3868 && GameCam->sock_position.sock_index == 2) {
        direction->x = 0.0f;
        direction->z = -0.2f;
        return 1;
    }
    return 0;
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

extern u8 g_unk009acebb[];
extern i32 g_unk009ad398[2];
void UnlockCheat(i32 cheat);
void Unk004f6280(i32 n);

// from lb1 batman/unk_00431950.cpp
void FUN_0042fab0() {
    i32 n = 0;
    i32 i;
    for (i = 0; i < CheatSystem->cheats_count; i++) {
        CHEAT_s *cheat = CheatSystem->cheats[i].cheat;
        if (cheat != NULL && (cheat->flags & 0x1000000) == 0) {
            UnlockCheat(i);
            Unk004f6280(n);
            if (CheatSystem->cheats[i].b0f != -1) {
                if ((g_unk009acebb[CheatSystem->cheats[i].b0f * 0x10] & 1) == 0) {
                    g_unk009acebb[CheatSystem->cheats[i].b0f * 0x10] |= 1;
                }
            }
            n++;
        }
    }
    for (i = 0; i < 2; i++) {
        g_unk009ad398[i] = -1;
    }
}

struct GameFnLevelFull { // LDataList entry, size 0x148
    u8 pad0[0x62];
    i16 index; // 0x62
    u32 flags; // 0x64
    u8 pad68[0x148 - 0x68];
};

struct GameFnWorldFull {
    u8 pad0[0x120];
    i32 level_index; // 0x120
    u8 pad124[0x12c - 0x124];
    GameFnLevelFull *level;   // 0x12c
    struct area_data_s *area; // 0x130
};

struct GameFnMessage { // size 0x118
    u8 pad0[0xdc];
    u32 count; // 0xdc
    u8 pade0[0xfc - 0xe0];
    i8 active; // 0xfc
    u8 padfd[0x101 - 0xfd];
    i8 state; // 0x101
    u8 pad102[0x114 - 0x102];
    i32 u114; // 0x114
};
struct GAMEMESSAGE_s;
extern GAMEMESSAGE_s GameMsgs[];
extern LEVELDATA_s *g_unk009c3858;
extern GameFnLevelFull *g_unk009c3860;
extern GameFnLevelFull *g_unk009c38f4;
extern GameFnLevelFull *g_unk009c38f8;
extern i32 g_unk00937004;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;
extern f32 g_unk00acce08;
extern "C" i32 g_unk00aae250;
struct DOOR_s;
i32 Door_DestinationLevel(DOOR_s *door);

i32 FUN_0042ee90(GameFnWorldFull *world, DOOR_s *door) {
    i32 level;
    i32 i;
    if ((world->level->flags & 0x1000000) != 0) {
        level = Door_DestinationLevel(door);
        if (level != -1 && level != world->level_index && (((GameFnLevelFull *)LDataList)[level].flags & 0x1000000) != 0 &&
            g_unk00937004 != -1) {
            g_unk00acce08 = 0.5f;
            return 1;
        }
    }
    if (world->level == (GameFnLevelFull *)g_unk009c3858) {
        if ((g_unk009c3860 != NULL && Door_DestinationLevel(door) == g_unk009c3860->index &&
             (APICharacterLoaded(g_unk00908818) == NULL || APICharacterLoaded(g_unk0090881c) == NULL)) ||
            (Door_DestinationLevel(door) != world->level->index && bgGetProcActive() != 0 &&
             (waiting_for_level != -1 || g_unk00aae250 != 0))) {
            g_unk00acce08 = 0.5f;
            return 1;
        }
    } else if (world->level == g_unk009c38f8) {
        if (g_unk009c38f4 != NULL) {
            level = g_unk009c38f4->index;
            if (Door_DestinationLevel(door) == level) {
                if (waiting_for_level == level) {
                    return 1;
                }
                if (g_unk00aae250 != 0) {
                    return 1;
                }
            }
        }
    } else if (world->area != NULL && (world->area->flags & 0x100) != 0) {
        GameFnMessage *message = (GameFnMessage *)GameMsgs;
        for (i = 0; i < 0x80; i++, message++) {
            if (message->active != 0 && message->count > 0 && (message->state == 0 || message->state == 1) && message->u114 != 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern i16 g_unk009089e4;
extern i16 g_unk009089fc;
extern i16 g_unk00908a00;
extern i16 g_unk00908a7c;
extern i16 g_unk00908abc;
extern i16 g_unk00908a48;
extern i16 g_unk00908a3c;
extern i16 g_unk00908a08;
extern i16 g_unk00908a28;

extern "C" i32 AddToCollection(i32 id);
extern "C" void CollectAllCharacters(i32 mode);

void FUN_0042f080(void) {
    if (StartupGameFlag0 != 0) {
        AddToCollection(g_unk009089e4);
        AddToCollection(g_unk009089fc);
        AddToCollection(g_unk00908a00);
        AddToCollection(g_unk00908a7c);
        AddToCollection(g_unk00908abc);
        AddToCollection(g_unk00908a48);
        AddToCollection(g_unk00908a3c);
        AddToCollection(g_unk00908a08);
        AddToCollection(g_unk00908a28);
    } else {
        CollectAllCharacters(0);
    }
}

struct GameFnAreaSave { // size 0x10
    u8 done[2];         // 0x00
    u8 open;            // 0x02
    u8 area_complete;   // 0x03
    u8 pad4[0x6 - 0x4];
    u8 minikit_complete; // 0x06
    u8 flags;            // 0x07
    u8 pad8[0xc - 0x8];
    f32 challenge_trial_time; // 0x0c
};

struct GameFnEpisodeSave {  // size 0xc
    f32 time;               // 0x00
    u32 coins;              // 0x04
    u8 superstory_complete; // 0x08
    u8 pad9[0xc - 0x9];
};

struct GameFnSave { // size 0x7f80
    u8 pad0[0x1 - 0x0];
    u8 version; // 0x0001
    u8 pad2[0x4 - 0x2];
    OPTIONSSAVE options; // 0x0004
    u8 pad14[0x782c - 0x4 - sizeof(OPTIONSSAVE)];
    GameFnAreaSave areas[72];      // 0x782c
    GameFnEpisodeSave episodes[6]; // 0x7cac
    u32 hints[9];                  // 0x7cf4
    u32 gold_bricks_bought[2];     // 0x7d18
    u32 items;                     // 0x7d20
    u8 pad7d24[0x7d3c - 0x7d24];
    u16 completion_points; // 0x7d3c
    u8 gold_bricks;        // 0x7d3e
    u8 pad7d3f[0x7e10 - 0x7d3f];
    u8 missions_completed[0x14];    // 0x7e10
    u8 characters[0x7f80 - 0x7e24]; // 0x7e24
};

struct GameFnDifficulty { // size 0xc
    i32 level;            // 0x00
    f32 f4;               // 0x04
    f32 f8;               // 0x08
};

struct GameFnEpisodeData { // size 0x1c
    u8 pad0[0x4 - 0x0];
    i16 area; // 0x04
    u8 pad6[0x1b - 0x6];
    u8 flags; // 0x1b
};

struct GameFnAreaData { // size 0xac
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
    u8 pad80[0x88 - 0x80];
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0xac - 0x8a];
};

struct GameFnItem { // size 0x44
    u8 pad0[0x10 - 0x0];
    u8 group; // 0x10
    u8 pad11[0x44 - 0x11];
};

struct GameFnItemTable {
    GameFnItem *items; // 0x00
    i32 count;         // 0x04
};

struct ADAPTIVEDIFFICULTY;
struct SuitRouteList;
extern "C" ADAPTIVEDIFFICULTY adaptivedifficulty;
extern SuitRouteList *g_itemTable;
extern i32 g_unk009b5598;
extern CHEAT_s g_unk00909c28;
extern "C" void (*g_unk00acceb4)(void);
extern i16 g_unk00908704;
extern i16 g_unk00908706;
extern i32 g_unk0090a294;
extern i32 g_unk0090a298;
extern "C" void Cheats_TurnOff(i32 mode);
i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unk);
void Unk_005f80a0(void);
void FUN_00408ba0(void);
void Customiser_CopyNames_005f6240(void);
u8 *Unk_005f2b40(i32 slot, i32 a);
void Unk004f61a0(void);
void UnlockCheat(i32 cheat);
extern i16 g_unk00908818;
extern i16 g_unk0090881c;

void FUN_0042f130(void) {
    i32 i;
    i32 cheat;
    u8 group = 0;
    GameFnSave *save = (GameFnSave *)&Game;
    TempOptions = ((GameFnSave *)&Game)->options;
    memset(save, 0, sizeof(*save));
    ((GameFnSave *)&Game)->options = TempOptions;
    memset(&adaptivedifficulty, 0, sizeof(GameFnDifficulty));
    ((GameFnDifficulty *)&adaptivedifficulty)->level = 0;
    ((GameFnDifficulty *)&adaptivedifficulty)->f4 = 0.5f;
    ((GameFnDifficulty *)&adaptivedifficulty)->f8 = 0.0f;
    ((GameFnSave *)&Game)->version = 5;
    if (EDataList != NULL) {
        if (g_unk009b5598 != 0) {
            for (i = 0; i < EPISODECOUNT; i++) {
                if ((((GameFnEpisodeData *)EDataList)[i].flags & 1) != 0) {
                    ((GameFnSave *)&Game)->areas[((GameFnEpisodeData *)EDataList)[i].area].open = 1;
                }
            }
        } else {
            ((GameFnSave *)&Game)->areas[((GameFnEpisodeData *)EDataList)->area].open = 1;
        }
    } else {
        ((GameFnSave *)&Game)->areas[0].open = 1;
    }
    Cheats_TurnOff(0);
    cheat = Cheat_SetOn(&g_unk00909c28, 1, 1);
    if (cheat != -1) {
        UnlockCheat(cheat);
    }
    Unk_005f80a0();
    if (g_unk00acceb4 != NULL) {
        g_unk00acceb4();
    }
    FUN_00408ba0();
    for (i = 0; i < AREACOUNT; i++) {
        ((GameFnSave *)&Game)->areas[i].challenge_trial_time = ((GameFnAreaData *)ADataList)[i].challenge_trial_time;
    }
    for (i = 0; i < 6; i++) {
        ((GameFnSave *)&Game)->episodes[i].time = 3600.0f;
        ((GameFnSave *)&Game)->episodes[i].coins = 100000;
    }
    Customiser_CopyNames_005f6240();
    if (g_unk00908704 != -1) {
        ((GameFnSave *)&Game)->characters[g_unk00908704] |= 2;
        ((GameFnSave *)&Game)->characters[g_unk00908704] |= 1;
    }
    if (g_unk00908706 != -1) {
        ((GameFnSave *)&Game)->characters[g_unk00908706] |= 2;
        ((GameFnSave *)&Game)->characters[g_unk00908706] |= 1;
    }
    if (g_unk00908818 != -1) {
        ((GameFnSave *)&Game)->characters[g_unk00908818] |= 2;
        ((GameFnSave *)&Game)->characters[g_unk00908818] |= 1;
        if (CDataList != NULL) {
            ((GameFnCharacter *)CDataList)[g_unk00908818].name_id = g_unk0090a294;
        }
    }
    if (g_unk0090881c != -1) {
        ((GameFnSave *)&Game)->characters[g_unk0090881c] |= 2;
        ((GameFnSave *)&Game)->characters[g_unk0090881c] |= 1;
        if (CDataList != NULL) {
            ((GameFnCharacter *)CDataList)[g_unk0090881c].name_id = g_unk0090a298;
        }
    }
    Unk_005f2b40(0, 0)[0x34] = 1;
    Unk_005f2b40(1, 0)[0x34] = 1;
    for (i = 0; i < ((GameFnItemTable *)g_itemTable)->count; i++) {
        if (((GameFnItemTable *)g_itemTable)->items[i].group != group) {
            group = ((GameFnItemTable *)g_itemTable)->items[i].group;
            ((GameFnSave *)&Game)->items |= 1 << i;
        }
    }
    Unk004f61a0();
}

struct GameFnCollectionEntry { // size 0x1c
    i16 id;                    // 0x00
    u8 pad2[0x9 - 0x2];
    u8 counted; // 0x09
    u8 pada[0x1c - 0xa];
};

struct GameFnCollection {
    GameFnCollectionEntry *list; // 0x00
    u8 pad4[0x6 - 0x4];
    u16 count; // 0x06
};

struct GameFnMissionSys {
    u8 pad0[0x1c];
    u8 count; // 0x1c
};

struct GameFnHint {
    i32 i00;
    u32 price; // 0x04
};

extern GameFnCollection g_unk009956b0;
extern i32 g_unk009b55dc[7];
extern i16 g_unk00908890;
extern i32 g_unk00aab2a4;
extern i32 g_unk00aab2a8;
extern i32 g_unk00aab2ac;
extern i32 g_unk00aab2b0;
extern i32 g_unk00aab2b4;
extern i32 g_unk00aab2b8;
extern i32 g_unk00aab2bc;
extern i32 g_unk00aab2c0;
extern i32 g_unk00aab2c4;
extern i32 g_unk00aab2c8;
extern i32 g_unk00aab2cc;
extern i32 g_unk00aab2d0;
extern i32 g_unk00aab2d4;
extern i32 g_unk00aab2dc;
extern i32 g_unk00aab2e0;
extern i32 g_unk00aab2e4;
extern i32 g_unk00aab2e8;
extern i32 g_unk00aab2ec;
extern i32 EpisodeGoldBrickForSuperBonus;
extern i32 EpisodeGoldBrickForSuperStory;
extern i32 g_unk00aab2f8;
extern i32 g_unk00aab2fc;
extern i32 g_unk00aab300;
extern i32 g_unk009c4968;
extern i16 g_unk0091a494[];
i32 AllMiniKitsDone(GameFnAreaSave *areas);
i32 CheatUnlocked(i32 cheat);
extern "C" i32 AddToCollection(i32 id);
extern "C" i32 Collection_Got(i32 id);

// from lb1 batman/unk_00431950.cpp
// Recalculates the completion points and gold bricks of the whole save.
extern "C" void ReCalculateCompletionPoints(void) {
    GameFnAreaData *area;
    GameFnHint *hint;
    i32 i;
    ((GameFnSave *)&Game)->completion_points = 0;
    ((GameFnSave *)&Game)->gold_bricks = 0;
    memset(g_unk009b55dc, 0, sizeof(g_unk009b55dc));
    if (AllMiniKitsDone(((GameFnSave *)&Game)->areas) != 0) {
        AddToCollection(g_unk00908890);
    }
    for (i = 0; i < g_unk009956b0.count; i++) {
        if (g_unk009956b0.list[i].counted != 0) {
            g_unk009b55dc[2] += g_unk00aab2a4;
            if (Collection_Got(g_unk009956b0.list[i].id) != 0) {
                AddToCompletionPoints(g_unk00aab2a4);
            }
        }
    }
    area = (GameFnAreaData *)ADataList;
    for (i = 0; i < AREACOUNT; i++, area++) {
        if ((area->flags & 0x62) != 0 || (area->flags & 0x2000) != 0) {
            continue;
        }
        if ((area->flags & 0x100) != 0) {
            g_unk009b55dc[1] += g_unk00aab2ac;
            if (((GameFnSave *)&Game)->areas[i].area_complete != 0) {
                AddToCompletionPoints(g_unk00aab2ac);
                if (EpisodeGoldBrickForSuperBonus != 0) {
                    AddToGoldBricks();
                }
            }
        } else if ((area->flags & 4) != 0) {
            g_unk009b55dc[1] += g_unk00aab2b0;
            if (((GameFnSave *)&Game)->areas[i].challenge_trial_time < (f32)area->challenge_trial_time) {
                AddToCompletionPoints(g_unk00aab2b0);
                if (g_unk00aab2fc != 0) {
                    AddToGoldBricks();
                }
            }
        } else {
            g_unk009b55dc[1] += g_unk00aab2b4;
            if (((GameFnSave *)&Game)->areas[i].area_complete != 0) {
                AddToCompletionPoints(g_unk00aab2b4);
                if (g_unk00aab2e4 != 0 && (area->flags & 0x800) == 0) {
                    AddToGoldBricks();
                }
            }
            if ((area->flags & 0x10) != 0) {
                g_unk009b55dc[1] += g_unk00aab2bc;
                if (((GameFnSave *)&Game)->areas[i].minikit_complete != 0) {
                    AddToCompletionPoints(g_unk00aab2bc);
                    if (g_unk00aab2e8 != 0) {
                        AddToGoldBricks();
                    }
                }
                if (g_unk00aab2e0 != 0) {
                    g_unk009b55dc[1] += g_unk00aab2c0;
                    if (((GameFnSave *)&Game)->areas[i].done[0] != 0) {
                        AddToCompletionPoints(g_unk00aab2c0);
                        if (g_unk00aab2ec != 0) {
                            AddToGoldBricks();
                        }
                    }
                    g_unk009b55dc[1] += g_unk00aab2c0;
                    if (((GameFnSave *)&Game)->areas[i].done[1] != 0) {
                        AddToCompletionPoints(g_unk00aab2c0);
                        if (g_unk00aab2ec != 0) {
                            AddToGoldBricks();
                        }
                    }
                } else {
                    g_unk009b55dc[1] += g_unk00aab2c0;
                    if (((GameFnSave *)&Game)->areas[i].done[0] != 0 || ((GameFnSave *)&Game)->areas[i].done[1] != 0) {
                        AddToCompletionPoints(g_unk00aab2c0);
                        if (g_unk00aab2ec != 0) {
                            AddToGoldBricks();
                        }
                    }
                }
                g_unk009b55dc[1] += g_unk00aab2c4;
                if ((((GameFnSave *)&Game)->areas[i].flags & 1) != 0) {
                    AddToCompletionPoints(g_unk00aab2c4);
                }
                g_unk009b55dc[1] += g_unk00aab2b8;
                if ((((GameFnSave *)&Game)->areas[i].flags & 2) != 0) {
                    AddToCompletionPoints(g_unk00aab2b8);
                    if (g_unk00aab2f8 != 0) {
                        AddToGoldBricks();
                    }
                }
            }
        }
    }
    if (MissionSys != NULL) {
        for (i = 0; i < ((GameFnMissionSys *)MissionSys)->count; i++) {
            g_unk009b55dc[3] += g_unk00aab2c8;
            if (((GameFnSave *)&Game)->missions_completed[i] != 0) {
                AddToCompletionPoints(g_unk00aab2c8);
                if (g_unk00aab300 != 0) {
                    AddToGoldBricks();
                }
            }
        }
    }
    for (i = 0; i < EPISODECOUNT; i++) {
        g_unk009b55dc[0] += g_unk00aab2a8;
        if (((GameFnSave *)&Game)->episodes[i].superstory_complete != 0) {
            AddToCompletionPoints(g_unk00aab2a8);
            if (EpisodeGoldBrickForSuperStory != 0) {
                AddToGoldBricks();
            }
        }
    }
    for (i = 0; i < CheatSystem->cheats_count; i++) {
        if (!(CheatSystem->cheats[i].cheat->flags & 0x1000000)) {
            g_unk009b55dc[4] += g_unk00aab2cc;
            if (CheatUnlocked(i) != 0) {
                AddToCompletionPoints(g_unk00aab2cc);
            }
        }
    }
    for (i = 0; i < g_unk009c4968; i++) {
        hint = (GameFnHint *)Hint_FindHint(g_unk0091a494[i]);
        if (hint != NULL && hint->price > 0) {
            g_unk009b55dc[5] += g_unk00aab2d0;
            if ((((GameFnSave *)&Game)->hints[i / 32] & (1ULL << (i % 32))) != 0) {
                AddToCompletionPoints(g_unk00aab2d0);
            }
        }
    }
    for (i = 0; i < g_unk00aab2dc; i++) {
        g_unk009b55dc[6] += g_unk00aab2d4;
        if ((((GameFnSave *)&Game)->gold_bricks_bought[i / 32] & (1ULL << (i % 32))) != 0) {
            AddToCompletionPoints(g_unk00aab2d4);
            AddToGoldBricks();
        }
    }
}

extern LEVELDATA_s *g_unk009c394c;
extern i16 g_unk00908a98;

struct GameFnCutInfo {
    u8 pad0[0x8];
    char name[0x8]; // 0x08
};

i32 FUN_0042ee30(GameFnWorld *world, GameFnCutInfo *cut, i32 id) {
    if (g_unk009c394c != NULL && world->level == g_unk009c394c && id == g_unk00908a98 && NuStrICmp(cut->name, "canyon_midtro2") == 0) {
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
struct RS_PROG;

struct ObjectSys0042fd50 {
    char pad0[0x210];
    u32 flags;
};
struct Unk639100Sys;
struct List006323a0;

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
    u8 pad4758[0x5154 - 0x4758];
    level_sfx_pulse_prefix_s *pulses;
    u8 pad5158[0x51c4 - 0x5158];
    i32 blowupTargets;
    u8 pad51c8[0x521c - 0x51c8];
    List006323a0 *rails;
    u8 pad5220[0x5278 - 0x5220];
    char *traffic;
    u8 *backdrop;
    u8 pad5280[0x5284 - 0x5280];
    void *list5284;
    i32 beltActive;
    u8 pad528c[0x5338 - 0x528c];
    void *list5338;
};

#define WORLD00435140 ((World00435140 *)WORLD)

struct Object0042fd50 {
    u8 gap0[0x1fc - 0x0];
    u32 flags1fc;
    u8 gap200[0x290 - 0x200];
    AISCRIPTPROCESS process; // 0x290
    u8 pad294[0x1140 - 0x290 - sizeof(AISCRIPTPROCESS)];
    void *rider;
    u8 pad1144[0x129e - 0x1144];
    u8 hitPoints;
    u8 pad129f[0x1498 - 0x129f];
    f32 spawnTimer;
};

#define PLAYERS0042fd50 ((Object0042fd50 **)Player)
struct GIZMOBLOWUPTYPE_s;
struct SUPERCOUNTER;
extern f32 g_unk009b55d8;
extern i32 g_unk00acc978;
extern f32 g_unk00acce0c;
extern f32 g_unk009bc384;
extern GameObject_s *g_unk009bc380;
extern RIPPLE_SET *g_unk009bbccc;
extern f32 g_unk009bbe78;
extern f32 g_unk009bbe7c;
extern i32 TerrainLastChatterSfx;
extern f32 TerrainChatterWait;
extern f32 g_unklb1x00aca83c;
extern i32 g_unk00acc988;
extern i32 g_unk00acc948;
extern i32 g_unk00acc698;
extern i32 g_unk009bbeec;
extern i32 g_unk009bbee4;
extern i32 g_unk00ad1c9c;
extern nuvec_s g_unk0099d6fc;
extern LEVELDATA_s *g_unk009c38ac;
extern LEVELDATA_s *g_unk009c38dc;
extern LEVELDATA_s *g_unk009c3b18;
extern LEVELDATA_s *g_unk009c3b54;
extern f32 g_unk009c3314;
extern f32 g_unk009c31e0;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;
extern u16 g_unk009c3214;
extern i32 g_unk00aab248;
extern GIZMOBLOWUPTYPE_s *g_unk00ac939c;
extern GIZMOBLOWUPTYPE_s *g_unk00ac93a0;
extern i32 g_unk009b55f8;
extern u64 g_unk009c3268;
extern i32 g_unk00acce00;
extern i32 g_unk00accd60;
extern i32 g_unk009b5604;
extern void *g_unk00ace90c;
extern f32 g_unk0090930c;
extern u32 g_unk00aab258;
extern SUPERCOUNTER *g_unk00aab334;
void FUN_004a92e0(i32 index, char *src);
void ResetScene(RS_SCN *scene, RS_PROG *progress);
void Rail_Reset(List006323a0 *list);
void FUN_005f5bd0(void);
void FUN_005dec80();
extern "C" void ResetStreaks(void);
extern "C" void Bolts_Reset();
void Unk_0040e180(void);
void PartsClear(void);
void ResetExplosions(void);
void ResetShoveSystem(void);
void FUN_0060d2f0(i32 a, i32 b);
void GameCam_Reset(GAMECAMERA *cam);
void Tag_ResetTransfers(void);
void Backdrop_initLists(u8 *obj);
void Pulses_Reset(level_sfx_pulse_prefix_s *system);
void Unk_ClearShort_004e4940(void);
void ResetRippleSet(RIPPLE_SET *set);
struct Unk00628680Obj;
void HideAllFaderSpecials(Unk00628680Obj *obj);
void GameAnimSys_ReStoreProgress(GAMEANIMSYS *system, i32 index);
extern "C" void ClearAICreatures();
void ResetForceBack();
void GameAISysReset(AISYS_s *system);
void FUN_0060dc00(i32 restore_progress);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);
void FUN_005d9300(GameObject_s *obj, i32 current);
void InitPartyCharacterScript(GameObject_s *obj, i32 flag);
struct Unk5edc20World;
void FUN_005d8ba0(Unk5edc20World *world);
void FUN_00440fc0(i32 check_los);
void ResetRadios(void);
void FUN_00408cc0(char *p);
void FUN_0040a150(char *a, char *objs);
void FUN_0060e820(Unk639100Sys *sys);
void GameCameraMakeMiniCut(NUGSPLINE *spline, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 borders, i32 hold_until_players_move);
i32 FUN_0048ba90(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5, i32 *o6, i32 *o7);
void CreditsClearDebris(char *obj);
void Credits_FillFlags(char *p);
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count);
void Tag_SetMode(i32 mode, f32 a, i32 b);

// from lb1 batman/unk_00431950.cpp
void FUN_0042fd50() {
    i32 i;
    RTL_DATA *lighting = &LevelLightingData;
    g_unk009b55d8 = 0.0f;
    g_unk00acc978 = 0;
    if ((ResetBits & 0x20) != 0 && WORLD00435140->level->index != -1) {
        FUN_004a92e0(WORLD00435140->level->index, (char *)WORLD);
    }
    Cheats_Reset();
    g_unk00acce0c = 0.0f;
    if (WORLD00435140->progress != 0) {
        ResetScene(WORLD00435140->scene, (RS_PROG *)WORLD00435140->progress);
        WORLD00435140->progress->flags |= 1;
    }
    GizmoBlowupVisibilityOverrides(WORLD);
    texanimbits = 0;
    SetTexAnimSignals();
    SetTexAnimSignals();
    CutScenes_Reset(WORLD);
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    if ((ResetBits & 0x40) == 0) {
        FUN_0042fb60();
    }
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    Rail_Reset(WORLD00435140->rails);
    FUN_005f5bd0();
    FUN_005dec80();
    ResetStreaks();
    Bolts_Reset();
    Unk_0040e180();
    Detonators_Reset();
    PartsClear();
    ResetExplosions();
    ResetShoveSystem();
    FUN_0060d2f0(g_unk00908a18, g_unk00908a14);
    Panel_Clear();
    GameCam_Reset(GameCam);
    ResetGameMessages();
    Tag_ResetTransfers();
    Hint_Reset();
    Hint_CancelCurrent();
    TrafficAnimSys_Reset((TRAFFICANIMSYS_s *)WORLD00435140->traffic);
    Backdrop_initLists(WORLD00435140->backdrop);
    Pulses_Reset(WORLD00435140->pulses);
    NuSound3StopRumble();
    ResetTimer(&GameTimer, 0.0f);
    ResetTimer(&GamePlayTimer, 0.0f);
    ResetTimer(&PauseTimer, 0.0f);
    ResetTimer(&JoinInTimer, 0.0f);
    Unk_ClearShort_004e4940();
    memset(&g_unk0099d6fc, 0, sizeof(g_unk0099d6fc));
    g_unk00ad1c9c = 0;
    if (StartupGameFlag0 != 0 && (LEVELDATA_s *)WORLD00435140->level == g_unk009c38ac) {
        g_unk00ad1c9c = 1;
    }
    if ((ResetBits & 0x20) != 0 && MissionSys != 0) {
        ResetTimer(&MissionSys->timer, 0.0f);
    }
    Hint_SetHintFromId(-1, 0, 0);
    ResetRepeatSfx();
    DEFAULT_MOVE_RANGE = 0.0f;
    g_unk009bc384 = 0.0f;
    g_unk009bc380 = 0;
    drop_back_in_timer = 0.0f;
    ResetRippleSet(g_unk009bbccc);
    Grabber_Reset(WORLD);
    HideAllFaderSpecials((Unk00628680Obj *)WORLD);
    TerrainChatterWait = 3.0f;
    g_unk009bbe78 = 1.0f;
    g_unk009bbe7c = 1.0f;
    TerrainLastChatterSfx = -1;
    g_unk00acc918 = 0.0f;
    g_unklb1x00aca83c = g_unk00acc988 != 0 && (WORLD00435140->level->flags64 & 0x1000000) != 0 ? 3.0f
                        : g_unk00acc948 != 0 && (g_unk00acc698 & 1) == 0                       ? 3.0f
                                                                                               : 0.0f;
    memset(lighting, 0, 0x2ec);
    if (VehicleArea != 0) {
        if ((LEVELDATA_s *)WORLD00435140->level != g_unk009c3b18 && (LEVELDATA_s *)WORLD00435140->level != g_unk009c3b54) {
            g_unk009c31e0 = 6.25f;
            g_unk009c30ec = 0x1c71;
            g_unk009c30f0 = 0xe38;
            g_unk009c3214 = 0x2aaa;
            g_unk009c3314 = 100.0f;
        } else {
            g_unk009c3214 = 0x38e3;
            g_unk009c31e0 = 6.25f;
            g_unk009c30ec = 0x31c7;
            g_unk009c30f0 = 0x2aaa;
            g_unk009c3314 = 100.0f;
        }
    } else {
        g_unk009c31e0 = 0.25f;
        g_unk009c30ec = 0x2000;
        g_unk009c30f0 = 0x1555;
        g_unk009c3214 = 0x2aaa;
        g_unk009c3314 = 1.0f;
    }
    party_under_cover = 0;
    nbaddies_can_see_players = 0;
    g_unk009bbeec = 0;
    g_unk009bbee4 = 0;
    if (reset_restart != 0) {
        LevTime[1] = 0.0f;
        LevTime[0] = 0.0f;
        g_unk00aab248 = 0;
    }
    if (WORLD00435140->objectSys != 0) {
        WORLD00435140->objectSys->flags &= ~1;
    }
    if ((ResetBits & 0x20) != 0) {
        GizmoSysClearLevelProgress(WORLD, WORLD00435140->level->index);
    }
    GameAnimSys_ReStoreProgress(WORLD00435140->gameAnimSys, WORLD00435140->level->index);
    GizmoSysReset(WORLD00435140->gizmoSys, WORLD, WORLD00435140->level->index);
    g_unk00ac939c = (GIZMOBLOWUPTYPE_s *)GizmoBlowup_FindType("red_brick", WORLD);
    g_unk00ac93a0 = (GIZMOBLOWUPTYPE_s *)GizmoBlowup_FindType("Mushroom", WORLD);
    if ((ResetBits & 1) != 0) {
        DrawBossHitPoints(NULL);
        ResetForceBack();
        ClearAICreatures();
        GameAISysReset(WORLD00435140->aiSys);
        FUN_0060dc00(1);
        AIScriptInitConditions((AISYS *)WORLD00435140->aiSys);
        for (i = 0; i < 8; ++i) {
            if (PLAYERS0042fd50[i] == 0) {
                continue;
            }
            InitPlayerAI((gameobject_s *)PLAYERS0042fd50[i]);
            ((void (*)(GameObject_s *, i32, i32, i32, u64))PlayerItems_RemoveItems)((GameObject_s *)PLAYERS0042fd50[i], 1, 1, 0, 0);
            FUN_005d9300((GameObject_s *)PLAYERS0042fd50[i], 1);
            InitPartyCharacterScript((GameObject_s *)PLAYERS0042fd50[i], 0);
            if (FreePlay == 0 && Mission_Active(NULL) == 0 && PLAYERS0042fd50[i]->rider == 0 &&
                AIScriptSetBaseScriptStateByName(&PLAYERS0042fd50[i]->process, "InActive") != 0) {
                PLAYERS0042fd50[i]->flags1fc &= ~0x1000;
            } else {
                InitPartyCharacterScript((GameObject_s *)PLAYERS0042fd50[i], 1);
            }
        }
    } else {
        FUN_0060dc00(0);
    }
    FUN_005d8ba0((Unk5edc20World *)WORLD);
    if (g_unk009b55f8 != 0) {
        FUN_00440fc0(0);
    }
    if ((ResetBits & 2) != 0) {
        for (i = 0; i < 8; ++i) {
            if (PLAYERS0042fd50[i] != 0) {
                PLAYERS0042fd50[i]->hitPoints = 4;
            }
        }
    }
    if ((ResetBits & 4) != 0) {
        for (i = 0; i < 8; ++i) {
            if (PLAYERS0042fd50[i] != 0) {
                if ((PLAYERS0042fd50[i]->flags1fc & 0x80) != 0) {
                    PLAYERS0042fd50[i]->spawnTimer = 2.5f;
                } else {
                    PLAYERS0042fd50[i]->spawnTimer = 0.0f;
                }
            }
        }
    }
    ResetRadios();
    SpecialMiniKits_Reset(WORLD);
    SuperCounters_FixUpGizmos(WORLD);
    FUN_00408cc0(WORLD00435140->p4754);
    FUN_0040a150((char *)WORLD, WORLD00435140->p4754);
    if ((ResetBits & 0x10) != 0) {
        for (i = 0; i < 8; ++i) {
            if (PLAYERS0042fd50[i] != 0) {
                ResetPlayer((char *)PLAYERS0042fd50[i], 1, 0, 0);
            }
        }
        g_unk009c4628 = GetVehicleAreaRememberSpeed();
    }
    g_unk009c3268 = 0;
    for (i = 0; i < 88; ++i) {
        if (NuSpecialExistsFn(&LevHSpecial[i]) != 0) {
            g_unk009c3268 |= (u64)1 << i;
        }
    }
    WORLD00435140->blowupTargets = 0;
    void (*reset_level)(WORLDINFO_s *) = WORLD00435140->level->reset;
    if (reset_level != 0) {
        reset_level(WORLD);
    }
    FUN_0060e820(WORLD00435140->platforms);
    SetSoundFadeDist((WORLDINFO *)WORLD, &Game.options_save);
    TempOptions.sound_volume = Game.options_save.sound_volume;
    TempOptions.music_volume = Game.options_save.music_volume;
    TempOptions.master_volume = Game.options_save.master_volume;
    if (WORLD00435140->progress != 0 && (WORLD00435140->progress->flags & 2) == 0 && WORLD00435140->splines[1] != 0 && g_unk00acce00 == 0 &&
        g_unk00accd60 == 0 && g_unk009b5604 == 0) {
        GameCameraMakeMiniCut(WORLD00435140->splines[1], 0.0f, 2.0f, 0.0f, 1.0f, 0, 1);
    }
    g_unk00acce00 = 0;
    g_unk009b5604 = 0;
    if (g_unk00ace90c != 0) {
        NewCutScene((cutinfo_s *)g_unk00ace90c, WORLD00435140->cutSys, 0, 0);
        g_unk00ace90c = 0;
    }
    if (BonusArea != 0) {
        Cheats_TurnOff(1);
    }
    g_unk00aab258 = FUN_0048ba90((char *)WORLD, 0, 0, 0, 0, 0, 0, 0);
    if (g_unk00aab258 > 1000000) {
        g_unk00aab258 = 1000000;
    }
    if (netclient != 0) {
        g_unk00aab258 = 1000000;
    }
    ResetBits = 0;
    reset_restart = 0;
    reset_reimport = 0;
    CutScene_StartAudio();
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    g_unk0090930c = 0.1f;
    WORLD00435140->resetFlags = 1;
    LookAtBoth = 0;
    oneAtOnce_SetNumAttackers(1);
    if (WORLD00435140->progress != 0 && (WORLD00435140->progress->flags & 2) != 0) {
        WORLD00435140->beltActive = (WORLD00435140->progress->flags >> 2) & 1;
    }
    if (WORLD00435140->progress != 0) {
        ResetGizFlow(WORLD00435140->gizFlow, (GIZFLOWPROGRESS *)WORLD00435140->progress->flow);
    } else {
        ResetGizFlow(WORLD00435140->gizFlow, 0);
    }
    CreditsClearDebris((char *)WORLD00435140->progress);
    Credits_FillFlags((char *)WORLD00435140->progress);
    SuperCounters_TurnOffChars((char *)g_unk00aab334, (u16 *)((u8 *)&Game + 0x7f7c), 1);
    if (StartupGameFlag1 != 0) {
        if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x40) != 0) {
            Tag_SetMode(3, 0.0f, 2);
        } else if (StartupGameFlag0 != 0) {
            Tag_SetMode(2, 0.0f, 2);
        } else {
            Tag_SetMode(1, 0.0f, 2);
        }
    } else if (StartupGameFlag0 != 0) {
        if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x40) != 0) {
            Tag_SetMode(3, 1.0f, 0xe);
        } else if (WORLD00435140->level != 0 && (LEVELDATA_s *)WORLD00435140->level == g_unk009c38dc) {
            Tag_SetMode(2, 100.0f, 0xe);
        } else {
            Tag_SetMode(2, 7.5f, 0xe);
        }
    } else {
        Tag_SetMode(2, 0.0f, 0);
    }
    WeaponInOut_NoAIJediSfx = WORLD00435140->area != 0 && (AREA_DATA *)WORLD00435140->area == JEDI_ADATA;
    bonusmodearcade = 0;
    if (WORLD00435140->area != 0 && (WORLD00435140->area->flags & 0x10) != 0 && g_unk00acc66c < g_unk00acc664) {
        g_unk00acc66c = g_unk00acc664;
        if (g_unk00acc664 > 10) {
            g_unk00acc66c = 10;
        }
    }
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
