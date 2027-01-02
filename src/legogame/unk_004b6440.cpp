// legogame/unk_004b6440.cpp: ported from lb1.

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/gameobject_unk.h"

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00916464 = 0.03f;
f32 g_unk00916468 = 0.2f;
f32 g_unk0091646c = 0.01f;
f32 g_unk00916470 = 0.1f;
f32 MissionIconGap = 0.035f;
f32 MissionIconStep = 0.12f;

struct MISSIONSYS {
    u8 pad00[0x1c];
    u8 count; // 0x1c
};

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);
static i32 MissionMenuSelection;
static f32 MissionIconTargetX[20];
static f32 MissionIconX[20];
struct MENU;
extern u8 LevLock[];
extern f32 LevTime[];

struct GAMEMENU_e0 {
    char pad[0xe0];
};

extern GAMEMENU_e0 GameMenu[];
extern TIMER JoinInTimer;
struct menu_s;

extern "C" void MenuRememberCursor(menu_s *menu);

void MenuReset(void);
struct TIMER_s;

extern "C" void ResetTimer(TIMER_s *timer, f32 reset_time);

struct TakeOverFlags {
    u8 unk_0000[0x1fc];
    u32 flag_1fc_0 : 1; // 0x1fc
    u32 flag_1fc_1 : 1;
    u32 flags_1fc_2 : 30;
    u8 unk_0200[0x1144 - 0x200];
    i32 i1144; // 0x1144
    u8 unk_1148[0x137c - 0x1148];
    u32 flags_137c_0 : 9; // 0x137c
    u32 flag_137c_9 : 1;
    u32 flag_137c_10 : 1;
    u32 flags_137c_11 : 21;
};

void FUN_004b5d10(GameObject_s *object) {
    ((TakeOverFlags *)object)->flag_1fc_1 = ((TakeOverFlags *)object)->flag_137c_10;
    ((TakeOverFlags *)object)->i1144 = 0;
}

void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate);

i32 FUN_004b5d40(GameObject_s *rider, GameObject_s *vehicle) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    TakeOverGameObject(rider, vehicle, 1, 1);
    ((TakeOverFlags *)a)->flag_137c_10 = ((TakeOverFlags *)a)->flag_1fc_1;
    ((TakeOverFlags *)a)->flag_1fc_1 = 1;
    *(u8 *)(a + 0x9c5) = 0x6a;
    *(i16 *)(a + 0x9ba) = 0x172;
    ((TakeOverFlags *)b)->flag_137c_9 = 1;
    *(i8 *)(a + 0x150a) = *(u32 *)(a + 0x1f8) & 5;
    *(u32 *)(a + 0x1f8) = (*(u32 *)(a + 0x1f8) & ~*(i8 *)(a + 0x150a)) | 4;
    *(i8 *)(b + 0x150a) = *(u32 *)(b + 0x1f8) & 5;
    *(u32 *)(b + 0x1f8) = (*(u32 *)(b + 0x1f8) & ~*(i8 *)(b + 0x150a)) | 4;
    return 1;
}

__declspec(noinline) void EndMissionsMenu() {
    LevLock[3] = 1;
    LevTime[3] = 0.6f;
    MenuRememberCursor((menu_s *)&GameMenu[GameMenuLevel]);
    MenuReset();
    ResetTimer(&JoinInTimer, 0.0f);
}

f32 Unk_InlineUser_004b63f0(f32 f) {
    return NuFabs(f);
}

void Unk_InlineUser_004b6410(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

// from saga-pc legogame/missions.cpp
static void UpdateMissionIconX(MISSIONSYS *system, i32 initialize) {
    i32 index;
    f32 x;
    for (index = 0; index < system->count; ++index) {
        if (index < MissionMenuSelection) {
            x = 0.0f - MissionIconGap - (MissionMenuSelection - index) * MissionIconStep;
        } else if (index == MissionMenuSelection) {
            x = 0.0f;
        } else {
            x = 0.0f + MissionIconGap + (index - MissionMenuSelection) * MissionIconStep;
        }
        MissionIconTargetX[index] = x;
        if (initialize != 0) {
            MissionIconX[index] = x;
        } else {
            MissionIconX[index] = SeekValF(MissionIconX[index], x, 5.0f);
        }
    }
}

struct MS_MISSION {
    i16 find_character; // 0x00
    u8 pad02[2];
    i16 name_id; // 0x04
    u8 pad06[0xa];
    u16 time;
    u8 pad12[6];
};

struct MS_ACTIVE {
    u8 pad00[2];
    i16 level; // 0x02
    u8 pad04[0xe];
    i8 index; // 0x12
};

struct MS_SYS {
    MS_MISSION *missions;
    MS_ACTIVE *active_mission;
    u8 pad08[0x14];
    u8 count; // 0x1c
    u8 state;
};

extern "C" MS_SYS *MissionSys;
extern "C" i32 menu_flash;
extern f32 g_unk00a90c18;
extern "C" char **TTab;
extern i16 g_unk009c50cc;

extern "C" void Text_MakeTime(float time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text);

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center);

struct MS_LDATA {
    u8 pad[0x148];
};

#define MissionActivePlayer MissionPacket
#define MissionSelected(i) MissionPacket[(i) + 2]
static f32 MissionsAlpha;
static f32 MissionIconScale[20];

// from saga-pc legogame/missions.cpp
void MenuInitMissions(MENU *menu) {
    MISSIONSYS *system = (MISSIONSYS *)MissionSys;
    i32 index;
    MissionsAlpha = 0.0f;
    if (system == 0) {
        return;
    }
    for (index = 0; index < system->count; ++index) {
        MissionIconScale[index] = index == MissionMenuSelection ? 1.0f : 0.0f;
    }
    UpdateMissionIconX(system, 1);
}

extern GAMEPAD_s GamePad[64];
extern u32 g_unk00933178;
extern u32 g_unk0093317c;
extern u32 g_unk00933148;
extern u32 g_unk0093314c;
void InitMission(MISSIONSYS *system, i32 index);
extern i32 NextArea_FreePlay;
extern i32 FreePlay;
extern LEVELDATA_s *NewLData;
extern LEVELDATA_s *LDataList;
extern f32 FRAMETIME;
extern u8 MissionPacket[];

// from lb1 legogame/unk_004b69c0.cpp
void MenuUpdateMissions(MENU *menu) {
    i32 previous = MissionMenuSelection;
    i32 right = 0;
    i32 left = 0;
    i32 start = 0;
    i32 cancel = 0;
    i32 player = 0;
    i32 index;
    if ((MS_SYS *)MissionSys == 0) {
        cancel = 1;
    }
    for (; player < 2; ++player) {
        GAMEPAD_s *pad;
        if (start != 0 || cancel != 0) {
            break;
        }
        if (MissionActivePlayer[player] == 0) {
            continue;
        }
        pad = &GamePad[player];
        if (pad->buttons_pressed & g_unk00933178) {
            if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0) {
                start = 1;
            } else if (MissionSelected(player) == 0) {
                MissionSelected(player) = 1;
                if (MissionSelected(0) != 0 && MissionSelected(1) != 0) {
                    start = 1;
                } else {
                    GameAudio_PlaySfx(0x39, 0, 0, 0);
                }
            }
        } else if (pad->buttons_pressed & g_unk0093317c) {
            if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0 || MissionSelected(player) == 0) {
                cancel = 1;
            } else {
                MissionSelected(player) = 0;
                GameAudio_PlaySfx(0x3a, 0, 0, 0);
            }
        } else if (MissionSelected(0) == 0 && MissionSelected(1) == 0) {
            if ((pad->left_pressed & g_unk00933148) != 0 || (pad->buttons_pressed & g_unk00933148) != 0) {
                left = 1;
            } else if ((pad->left_pressed & g_unk0093314c) != 0 || (pad->buttons_pressed & g_unk0093314c) != 0) {
                right = 1;
            }
        }
    }
    if (start != 0) {
        InitMission((MISSIONSYS *)(MS_SYS *)MissionSys, MissionMenuSelection);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
        NextArea_FreePlay = 0;
        FreePlay = 0;
        (*(MS_LDATA **)&NewLData) = &((MS_LDATA *)LDataList)[((MS_SYS *)MissionSys)->active_mission->level];
    } else if (cancel != 0) {
        GameAudio_PlaySfx(0x3a, 0, 0, 0);
        EndMissionsMenu();
    } else if (left != 0) {
        if (MissionMenuSelection > 0) {
            --MissionMenuSelection;
        }
    } else if (right != 0 && MissionMenuSelection < ((MISSIONSYS *)(MS_SYS *)MissionSys)->count - 1) {
        ++MissionMenuSelection;
    }
    if (MissionMenuSelection != previous) {
        GameAudio_PlaySfx(0x38, 0, 0, 0);
        MissionsAlpha = 0.0f;
    } else {
        MissionsAlpha += FRAMETIME * 2.0f;
        if (MissionsAlpha > 1.0f) {
            MissionsAlpha = 1.0f;
        }
    }
    if ((MS_SYS *)MissionSys != 0) {
        for (index = 0; index < ((MISSIONSYS *)(MS_SYS *)MissionSys)->count; ++index) {
            MissionIconScale[index] = SeekValF(MissionIconScale[index], index == MissionMenuSelection ? 1.0f : 0.0f, 5.0f);
        }
        UpdateMissionIconX((MISSIONSYS *)(MS_SYS *)MissionSys, 0);
    }
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 MissionNameY;
extern f32 MissionNameScale;
extern i16 MissionMenuInstructionText;
struct GAMESAVE_s;
extern "C" GAMESAVE_s Game;
extern u8 HubMissionActive0;
extern u8 HubMissionActive1;
extern u8 g_unk00acc8a2;
extern u8 g_unk00acc8a3;
extern i32 g_unk00aab300;
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);
extern f32 MissionBestBrickX;
extern f32 HubEpisodeTitleY;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 MissionBestTimeX;
extern f32 MissionBestTimeY;
extern f32 MissionBestTimeScale;
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
extern f32 MissionIconY;
extern f32 MissionIconBaseSize;
extern f32 MissionIconSelectedSize;
extern f32 MissionDropInAlpha;
extern i16 HubFreePlayModel[2];
extern f32 ICONX;
extern f32 MissionPlayerIconSize;
extern i16 g_unk009c526c;
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c58ac;
extern i16 g_unk009c5274;
extern i16 g_unk009c58b0;
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1);

// from lb1 batman/unk_004b69c0.cpp
void MenuDrawMissions(MENU *menu) {
    f32 alpha;
    f32 opacity;
    f32 size;
    f32 absolute_x;
    i32 i;
    char time[64];
    char text[64];
    i32 select0;
    i32 back0;
    i32 status0;
    i32 select1;
    i32 back1;
    i32 status1;
    if (MenuStopDraw) {
        return;
    }
    alpha = MenuAlpha;
    SmartTextEx(TTab[MissionSys->missions[MissionMenuSelection].name_id], 0.0f, MissionNameY, 1.0f, MissionNameScale, MissionNameScale,
                MissionNameScale, 0, 255, 191, 0, 1.7f, 1, 0, 0, (i32)(128.0f * MissionsAlpha * alpha));
    SmartTextEx(TTab[MissionMenuInstructionText], 0.0f, 0.525f, 1.0f, MissionNameScale, MissionNameScale, MissionNameScale, 0, 255, 255,
                255, 1.25f, 1, 0, 0, (i32)(96.0f * alpha));
    if (UAT(&Game, 0x7e10 + MissionMenuSelection, u8) != 0) {
        opacity = alpha * MissionsAlpha;
        if (opacity > 0.0f) {
            if (g_unk00aab300 != 0) {
                Hub_DrawImportantBrick(0x100, MissionBestBrickX, HubEpisodeTitleY + 0.1f, opacity, -1, -1);
            }
            Text_MakeTime(UAT(&Game, 0x7dc0 + MissionMenuSelection * 4, f32), 0, 1, 1, time);
            NuSPrintf(text, "~0(~2%s~0)", time);
            Text3DEx(text, MissionBestTimeX, MissionBestTimeY, 1.0f, MissionBestTimeScale, MissionBestTimeScale, MissionBestTimeScale, 0, 0,
                     255, 0, (u8)(opacity * 128.0f));
        }
    }
    for (i = 0; i < MissionSys->count; ++i) {
        opacity = (MissionIconScale[i] * 0.3f + 0.7f) * alpha;
        absolute_x = NuFabs(MissionIconX[i] - 0.0f);
        if (!(absolute_x > 1.0f)) {
            if (absolute_x > 0.5f) {
                opacity *= 1.0f - (absolute_x - 0.5f) * 2.0f;
            }
            if (opacity > 0.0f) {
                DrawCharIcon(MissionSys->missions[i].find_character, MissionIconX[i], MissionIconY, 0.0f,
                             MissionIconBaseSize + MissionIconScale[i] * (MissionIconSelectedSize - MissionIconBaseSize),
                             (UAT(&Game, 0x7e10 + i, u8) != 0) + 0xd1, opacity,
                             (i == MissionMenuSelection && menu_flash ? 0.7f : 1.0f) * opacity, 1, 0);
            }
        }
    }
    size = HubMissionActive0 ? 1.0f : MissionDropInAlpha;
    DrawCharIcon(HubFreePlayModel[0], -ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xd0, size, size, 1, 0);
    size = HubMissionActive1 ? 1.0f : MissionDropInAlpha;
    DrawCharIcon(HubFreePlayModel[1], ICONX, STATSPOSY, 0.0f, MissionPlayerIconSize, 0xcf, size, size, 1, 0);
    if (HubMissionActive0 != 0 && HubMissionActive1 != 0) {
        const i16 select = g_unk009c526c;
        const i16 back = g_unk009c5228;
        const i16 status = g_unk009c58ac;
        const i16 unselect = g_unk009c5274;
        if (g_unk00acc8a2 != 0) {
            select0 = -1;
            back0 = unselect;
            status0 = g_unk009c58b0;
        } else {
            select0 = select;
            back0 = back;
            status0 = status;
        }
        if (g_unk00acc8a3 != 0) {
            select1 = -1;
            back1 = unselect;
            status1 = g_unk009c58b0;
        } else {
            select1 = select;
            back1 = back;
            status1 = status;
        }
    } else {
        select0 = select1 = g_unk009c526c;
        back0 = back1 = g_unk009c5228;
        status0 = status1 = g_unk009c58ac;
    }
    DrawPlayerIconPrompts(HubMissionActive0, select0, 1.0f, -1, back0, -1, status0, HubMissionActive1, select1, 1.0f, -1, back1, -1,
                          status1);
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 MissionNameY;
extern f32 MissionNameScale;
extern i16 MissionMenuInstructionText;

struct MS_SAVE {
    u8 pad00[0x7c60];
    f32 best_times[20]; // 0x7c60
    u8 completed[20];   // 0x7cb0
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern i32 g_unk00ab092c;
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count, i32 total);
extern f32 MissionBestBrickX;
extern f32 HubEpisodeTitleY;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern f32 MissionBestTimeX;
extern f32 MissionBestTimeY;
extern f32 MissionBestTimeScale;
struct Unk_GameObject1144;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, nuhspecial_s *special);
extern f32 MissionIconY;
extern f32 MissionIconBaseSize;
extern f32 MissionIconSelectedSize;
extern f32 MissionDropInAlpha;
extern i16 HubFreePlayModel[2];
extern GameObject_s *Player[8];
extern f32 ICONX;
extern f32 MissionPlayerIconSize;
extern i16 g_unk009c526c;
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c58ac;
extern i16 g_unk009c5274;
extern i16 g_unk009cda6c;
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0, i32 back0, i32 alternate0, i32 selecting0, i32 active1,
                           i32 select1, f32 alpha1, i32 other1, i32 back1, i32 alternate1, i32 selecting1);

void MenuDrawMissions(MENU *menu);

struct IconDrawName;

struct Unklb1x_4b7_890Player {
    char pad0[0x1e8];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0
    char pad1f8[4];
    u32 b1fc; // 0x1fc
    char pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    char pad24d[0x257 - 0x24d];
    u8 dead; // 0x257
    char pad258[0x1144 - 0x258];
    IconDrawName *icon_name; // 0x1144
    char pad1148[0x1648 - 0x1148];
};

struct MENU {
    f32 menu_time;
};
struct WORLDINFO_s;

extern "C" void CompleteLevel(WORLDINFO_s *world);

extern "C" void PlaySfx(char *name, nuvec_s *position);
extern "C" WORLDINFO_s *WORLD;

void MenuUpdateEndMission(MENU *menu) {
    if (menu->menu_time >= 5.0f) {
        CompleteLevel(WORLD);
    } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
        PlaySfx("Victory", 0);
        BonusWinFlag = 1;
    }
}

void MenuDrawEndMission(MENU *menu) {
    char text[32];
    i32 index;
    f32 remaining;
    if (MenuStopDraw != 0) {
        return;
    }
    if (MissionSys->state == 2) {
        if ((f64)NuFmod(GameTimer.time_elapsed, 0.3f) < (f64)0.2f) {
            index = MissionSys->active_mission->index;
            remaining = (f32)(i32)MissionSys->missions[index].time - g_unk00a90c18;
            if (remaining < 0.0f) {
                remaining = 0.0f;
            }
            Text_MakeTime(remaining, 0, 1, 1, text);
            Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
        }
    } else {
        i32 colour_a = 255;
        i32 colour_b = 63;
        if (menu_flash != 0) {
            colour_a = 191;
            colour_b = 31;
        }
        SmartText(TTab[g_unk009c50cc], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, colour_a, colour_b, 0, 1.7f, 1);
    }
}

struct Unklb1x_4b7_890Obj {
    char pad0[0x1d];
    u8 mode;
};
struct menu_s;

struct Unk4b7950Arg {
    char pad0[4];
    i16 *p4; // 0x04
    f32 f8;  // 0x08
    char padc[0x11];
    u8 mode; // 0x1d
};
