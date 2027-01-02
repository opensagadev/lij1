// legogame/sfx.cpp: ported from saga-pc.
#include <new>
#include "legoapi/audio/sfx.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/numusic/sfx.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
GAMEAUDIO g_unk00919638 = {GameAudio_OverrideFootStep_LSW,
                           GameAudio_CheckReverb_LSW,
                           {"Jp_Ami_Jump",
                            0,
                            "Jp_OQ_Jump",
                            "Jp_OQ_DJump",
                            "JumpLunge",
                            "JumpSlam",
                            "Jp_OQ_BackF",
                            "FS_JLandS",
                            "FS_JLandM",
                            "FS_DLandS",
                            "FS_DLandM",
                            "JediLunge",
                            "JediSlam",
                            "Grv_GrievAngryJump",
                            0,
                            "FS_JWalkS",
                            "FS_JWalkM",
                            "FS_DWalkS",
                            "FS_DWalkM",
                            "FS_WaterWade",
                            "FS_CtrSma",
                            "FS_CtrMed",
                            "FS_CtrHuge",
                            "FS_CtrHuge",
                            0,
                            0,
                            0,
                            0,
                            "Leia_grunt",
                            "Rebel_grunt",
                            "Leia_Hurt",
                            "Luke_Hurt",
                            "Explode1",
                            "exp_thermalDet",
                            "DroidDie01",
                            "Leia_Death",
                            "Luke_Death",
                            "CountdownTimerTick",
                            "CountdownTimerTock",
                            "SwChar",
                            0,
                            "SwChar",
                            "MenuNoEntry",
                            "SwChar",
                            "ToggleChar",
                            "ToggleChar",
                            "MK-Loop",
                            "MK-Panel",
                            "PickupHeart",
                            "BlastHit",
                            "BlastRic",
                            "SabDefBlas",
                            "StatusAward",
                            "TrueJedi_100pc",
                            "WipeScreen",
                            "NegC_MagnetCoil",
                            "MenuMove",
                            "MenuSelect",
                            "MenuBack",
                            "MenuNoEntry",
                            "Explode1",
                            "imp_punch",
                            "ui_DoubleScoreText",
                            "MenuSelect",
                            "MenuBack",
                            "fly_paddle_rotate_lp",
                            "fly_paddle_stuck",
                            "MK-Pickup",
                            "LegoForm",
                            "LegoSingle",
                            "LegoSingle",
                            0,
                            "SaberOff",
                            "SaberOn",
                            "SaberSaber01",
                            "SaberMove01",
                            "SaberSmack01",
                            "SaberSparks",
                            "ComboSaber1",
                            "ComboSaber2",
                            "BlasterHolster",
                            "BlasterDraw",
                            0,
                            0,
                            0,
                            "FS_WaterJump",
                            "FS_WaterOut",
                            "Block_Shove",
                            "Block_Push_Lp",
                            "Blaster",
                            "Swipe",
                            "wpn_punch",
                            "Honk",
                            "whip_swish",
                            "whip_grab",
                            "whip_crack",
                            "FallApart01",
                            "PowerUp_On",
                            "PowerUp_Loop",
                            "PowerUp_Off",
                            "env_padLight_on",
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            "GrapAttach",
                            "GrapWindLp",
                            "GrapSwing",
                            "GrapDetach",
                            "Explode1",
                            "exp_thermalDet",
                            0,
                            "env_crane_mvt_lp",
                            "env_grabber_pickup",
                            "env_grabber_down",
                            "env_grabber_down",
                            "env_grabber_up",
                            "imp_C3PO_magnet",
                            "GrapWindLp",
                            "ThrowDet",
                            0,
                            "SwLever",
                            0,
                            0,
                            0,
                            "Char_Slide_Lp",
                            "env_door_flap"},
                           {-1}};
GAMEAUDIO g_unk009199b8 = {0,
                           0,
                           {"Jump",
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "FS_JWalkS",
                            "FS_JWalkM",
                            "FS_DWalkS",
                            "FS_DWalkM",
                            "FS_WaterWade",
                            "FS_CtrSma",
                            "FS_CtrMed",
                            "FS_CtrHuge",
                            "FS_CtrHuge",
                            "FS_Magnetic_Normal",
                            "FS_Magnetic_Surface",
                            0,
                            0,
                            "Girl_Grunt",
                            "Boy_Grunt",
                            "Girl_Hurt",
                            "Boy_Hurt",
                            "Explode1",
                            "exp_thermalDet",
                            "DroidDie01",
                            "Girl_Death",
                            "Boy_Death",
                            0,
                            0,
                            "SwChar",
                            "MenuNoEntry",
                            "SwChar",
                            "MenuNoEntry",
                            "SwChar",
                            "ToggleChar",
                            "ToggleChar",
                            "MK-Loop",
                            "MK-Panel",
                            "PickupHeart",
                            "BlastHit",
                            "ricochet",
                            "SabDefBlas",
                            "StatusAward",
                            "TrueJedi_100pc",
                            "WipeScreen",
                            "NegC_MagnetCoil",
                            "MenuMove",
                            "MenuSelect",
                            "MenuBack",
                            "MenuNoEntry",
                            "Explode1",
                            "imp_punch",
                            "ui_DoubleScoreText",
                            "MenuSelect",
                            "MenuBack",
                            "fly_paddle_rotate_lp",
                            "fly_paddle_stuck",
                            "MK-Pickup",
                            "LegoForm",
                            "LegoSingle",
                            "LegoSingle",
                            0,
                            "SaberOff",
                            "SaberOn",
                            "SaberSaber01",
                            "SaberMove01",
                            "SaberSmack01",
                            "SaberSparks",
                            "ComboSaber1",
                            "ComboSaber2",
                            "BlasterHolster",
                            "BlasterDraw",
                            "GrapAttach",
                            0,
                            "GrapDetach",
                            "FS_WaterJump",
                            "FS_WaterOut",
                            "Block_Shove",
                            "Block_Push_Lp",
                            "Blaster",
                            "Swipe",
                            "Punch",
                            "Honk",
                            "WhipSwish",
                            "WhipHit",
                            "WhipNowt",
                            "FallApart01",
                            "PowerUp_On",
                            "PowerUp_Loop",
                            "PowerUp_Off",
                            "env_padLight_on",
                            "GunShot",
                            "Ricochet",
                            "Demo_BombBeep",
                            "SuitChange",
                            "Batarang_Throw",
                            "Batarang_Catch",
                            "Batarang_Spin_Lp",
                            "GrapAttach",
                            "GrapWindLp",
                            "GrapSwing",
                            "GrapDetach",
                            "Explode1",
                            "Explode1",
                            0,
                            "env_crane_mvt_lp",
                            "env_grabber_pickup",
                            "env_grabber_down",
                            "env_grabber_down",
                            "env_grabber_up",
                            "imp_C3PO_magnet",
                            "RappelDownRope",
                            "ThrowDet",
                            0,
                            "SwLever",
                            0,
                            0,
                            "box_close",
                            "Char_Slide_Lp"},
                           {-1}};
GAMEAUDIO g_unk00919d38 = {0,
                           0,
                           {"Jump",
                            0,
                            "Jump",
                            "Jump",
                            "Jump",
                            "Jump",
                            "Jump",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "Land",
                            "FS_JWalkS",
                            "FS_JWalkM",
                            "FS_DWalkS",
                            "FS_DWalkM",
                            "FS_WaterWade",
                            "FS_CtrSma",
                            "FS_CtrMed",
                            "FS_CtrBig",
                            "FS_CtrHuge",
                            "FS_Magnetic_Normal",
                            "FS_Magnetic_Surface",
                            "elephant_walk_mud",
                            "fs_debris_stop",
                            "Girl_Grunt",
                            "IJ_Grunt",
                            "Girl_Hurt",
                            "IJ_Hurt",
                            "b_explo_Air",
                            "exp_thermalDet",
                            "DroidDie01",
                            "Girl_Death",
                            "IJ_Death",
                            0,
                            0,
                            "SwChar",
                            "MenuNoEntry",
                            "SwChar",
                            "MenuNoEntry",
                            "SwChar",
                            "ToggleChar",
                            "ToggleChar",
                            "MK-Loop",
                            "MK-Panel",
                            "PickupHeart",
                            "BlastHit",
                            "ricochet",
                            "SabDefBlas",
                            0,
                            "TrueJedi_100pc",
                            "WipeScreen",
                            "NegC_MagnetCoil",
                            "MenuMove",
                            "MenuSelect",
                            "MenuBack",
                            "MenuNoEntry",
                            "b_explo_Air",
                            "imp_punch",
                            "ui_DoubleScoreText",
                            "MenuSelect",
                            "MenuBack",
                            "fly_paddle_rotate_lp",
                            "fly_paddle_stuck",
                            "MK-Pickup",
                            "LegoForm",
                            "LegoSingle",
                            "LegoSingle",
                            "lego_debris_mult",
                            "sword_off",
                            "sword_on",
                            "sword_hit_sword",
                            "sword_swing",
                            "sword_impact",
                            0,
                            "sword_swing",
                            "sword_swing",
                            "BlasterHolster",
                            "BlasterDraw",
                            "rope_grab",
                            "rope_swing",
                            0,
                            "FS_WaterJump",
                            "FS_WaterOut",
                            "Block_Shove",
                            "Block_Push_Lp",
                            "GunShot",
                            "Swipe",
                            "Punch",
                            "BeepHonk",
                            "whip_swish",
                            "whip_grab",
                            "whip_crack",
                            "FallApart01",
                            0,
                            0,
                            0,
                            "env_padLight_on",
                            "GunShot",
                            "Ricochet",
                            "Demo_BombBeep",
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            0,
                            "b_explo_Air",
                            "b_explo_Air",
                            0,
                            "crane_move_horiz_Lp",
                            "crane_winch_Lp",
                            "crane_winch_attach",
                            "crane_winch_release",
                            "crane_winch_Lp",
                            "imp_C3PO_magnet",
                            "GrapWindLp",
                            "generic_throw",
                            "generic_pickup",
                            "SwLever",
                            "canopy_bounce_low",
                            "canopy_bounce_high",
                            "box_close",
                            "Char_Slide_Lp",
                            "door_hatch_small_open",
                            "door_hatch_small_close",
                            "dig_spade_dirt",
                            0,
                            "Willie_Scream_Lp",
                            "truck_engine_Lp",
                            "truck_engine_Lp",
                            "spanner_fix_loop",
                            "motorcycle_vintage_rev",
                            "Puzzle_Simon_Light",
                            "Puzzle_Select_Good",
                            "Puzzle_Select_Bad",
                            "Puzzle_Complete",
                            "Puzzle_Cursor",
                            "knock_panel_single",
                            "Lady_Scream",
                            "BlackSheepOfKaliFalling",
                            "BlackSheepOfKaliComingOut"},
                           {-1}};
AREA_DATA *DEATHSTARRESCUE_ADATA = 0;
AREA_DATA *DEATHSTARESCAPE_ADATA = 0;
AREA_DATA *HOTHESCAPE_ADATA = 0;

i32 GameAudio_OverrideFootStep_LSW(GAMEOBJECT *object, i32 on_platform) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    AREA_DATA *area = world->area;
    if ((area == HOTHESCAPE_ADATA || world->current_level == JABBASPALACEE_LDATA) && on_platform == 0) {
        return GetSfxId("fs_ice");
    }
    if (area == DAGOBAH_ADATA && on_platform == 0) {
        if (world->current_level != dat_0087b258 || object->jump_animation_state != 0x14) {
            if (world->current_level != dat_0087b264) {
                if (world->current_level != dat_0087b268 ||
                    (GameCam->sock_position.sock_index != 1 && GameCam->sock_position.sock_index != 4)) {
                    return GetSfxId("fs_swamp");
                }
            }
        }
    }
    if (world->current_level == JABBASPALACEA_LDATA && (object->jump_animation_state == 0x18 || object->jump_animation_state == 9)) {
        return GetSfxId("fs_ice");
    }
    if ((area == DEATHSTARRESCUE_ADATA || area == DEATHSTARESCAPE_ADATA || WORLD->area == JABBASPALACE_ADATA) &&
        object->jump_animation_state == 0x14) {
        return GetSfxId("FS_JWalkM");
    }
    return -1;
}

i32 GameAudio_CheckReverb_LSW(void) {
    LEVELDATA *level = WorldInfo_CurrentlyActive()->current_level;
    if (level == dat_0087b200) {
        return 1;
    }
    if (level == dat_0087b264) {
        return 1;
    }
    if (level == dat_0087b228 && GameCam->sock_position.sock_index == 4) {
        return 1;
    }
    return 0;
}

// The structs below name only the fields that the level's list of sounds uses.
struct SfxLevelSfx {
    i16 id; // 0x0
    u8 pad02[0x10 - 2];
};

struct SfxGrabber {
    u8 pad000[0x678];
    i16 sfx[7]; // 0x678
};

struct SfxCutSfx {
    i16 id; // 0x0
    u8 pad02[0x14 - 2];
};

struct SfxCutInfo {
    u8 pad00[0x74];
    SfxCutSfx sfx[6]; // 0x74
};

struct SfxCutSys {
    SfxCutInfo **records; // 0x0
    i32 count;            // 0x4
};

struct SfxCountedSys {
    void *items; // 0x0
    i32 count;   // 0x4
};

struct SfxSignal {
    u8 pad00[0x74];
    char name[0x3d0 - 0x74]; // 0x74
};

struct SfxLevel {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xa0 - 0x68];
    i16 sfx_ambient; // 0xa0
};

struct SfxArea {
    u8 pad00[0x7c];
    u8 flags; // 0x7c
    u8 pad7d[0x83 - 0x7d];
    u8 super_counter_count; // 0x83
};

struct SfxWorld {
    u8 pad0000[0x12c];
    LEVELDATA *current_level; // 0x12c
    SfxArea *area;            // 0x130
    u8 pad0134[0x2ac0 - 0x134];
    SfxCutSys *cutscene_sys; // 0x2ac0
    u8 pad2ac4[0x2ad4 - 0x2ac4];
    void **camera_splines;        // 0x2ad4
    struct GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2aec - 0x2adc];
    u16 sfx_bits[100]; // 0x2aec
    u8 pad2bb4[0x4760 - 0x2bb4];
    i32 teleport_count; // 0x4760
    u8 pad4764[0x47a0 - 0x4764];
    i32 pushblock_count; // 0x47a0
    u8 pad47a4[0x47c4 - 0x47a4];
    i32 spinner_count; // 0x47c4
    u8 pad47c8[0x47cc - 0x47c8];
    SfxGrabber *grabber_sys; // 0x47cc
    u8 pad47d0[0x47fc - 0x47d0];
    SfxLevelSfx level_sfx[63]; // 0x47fc
    u8 pad4bec[0x4bf0 - 0x4bec];
    i32 level_sfx_count; // 0x4bf0
    u8 pad4bf4[0x5154 - 0x4bf4];
    struct level_sfx_pulse_prefix_s *pulses_sys; // 0x5154
    u8 pad5158[0x5164 - 0x5158];
    SfxSignal *signals; // 0x5164
    i32 signal_count;   // 0x5168
    u8 pad516c[0x51ac - 0x516c];
    SfxCountedSys *securitydoor_sys; // 0x51ac
    u8 pad51b0[0x5284 - 0x51b0];
    SfxCountedSys *puzzle_sys; // 0x5284
};

struct SfxCharacterEffect {
    i16 character_id; // 0x0
    u8 pad02[0x22 - 2];
    i16 sound_id; // 0x22
    u8 pad24[0x2c - 0x24];
};

struct SfxCharacterConfig {
    u8 pad000[0xf0];
    u32 flagsf0; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u32 flagsfc; // 0xfc
    u8 pad100[0x144 - 0x100];
    i16 sfx_misc[6]; // 0x144
    i16 f150;        // 0x150
    i16 f152;        // 0x152
    i16 f154;        // 0x154
    i16 f156;        // 0x156
    i16 f158;        // 0x158
    i16 f15a;        // 0x15a
    i16 f15c;        // 0x15c
    i16 f15e;        // 0x15e
    i16 f160;        // 0x160
    i16 f162;        // 0x162
    i16 f164;        // 0x164
    i16 f166;        // 0x166
};

struct SfxCharacter {
    u8 pad00[0x4];
    u32 model_flags; // 0x4
    u8 pad08[0x18 - 0x8];
    void (*move_fn)(struct GameObject_s *object); // 0x18
    u8 pad1c[0x24 - 0x1c];
    SfxCharacterConfig *game_character; // 0x24
    SfxCharacterEffect *effects;        // 0x28
    u8 pad2c[0x48 - 0x2c];
};

struct SfxCharacterModel {
    u8 pad00[0x2];
    u8 flags; // 0x2
    u8 pad03[0x6c - 0x3];
};

struct SfxCharacterSys {
    i32 character_count; // 0x0
    u8 pad04[0x10 - 0x4];
    i32 loaded_model_count; // 0x10
    u8 pad14[0x18 - 0x14];
    SfxCharacterModel *models; // 0x18
    i16 *playermodelids;       // 0x1c
};

struct GameObject_s;
struct MISSIONSYS_s;
struct MISSIONDATA_s;
i32 GameAudio_GetSfxId(i32 sfx);
void AddSfxIdUnique(i32 sfx, i32 *list, i32 *count, i32 max);
extern "C" void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void AddLevelSfxGizmoSys(struct GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void FUN_005d42a0(i32 unused, i32 *ids, i32 *count, i32 maximum);
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
i32 GCData_GetSfxId(i32 index);
void Pulses_AddSfx(struct level_sfx_pulse_prefix_s *system, i32 *ids, i32 *count, i32 capacity);
extern "C" void SetSpecialSfxBits(i32 *ids, i32 *count, void *world);
void Move_BEAST(GameObject_s *object);
extern "C" void SetSfxBitOnByIndex(i32 index);
extern "C" void SfxBitsCopyFromGlobal(u16 *bits);
extern "C" void TerrainForEachSoundId(i32 *list, void (*cb)(i32));

extern "C" SfxCharacterSys *apicharsys;
extern "C" SfxCharacter *CDataList;
extern struct LEVELDATA_s *g_unk009c38a0;
extern struct LEVELDATA_s *g_unk009c38bc;
extern i32 Arcade;
extern i32 VehicleArea;

// from lb1 batman/unk_004e3870.cpp
void FUN_004ea1b0(WORLDINFO_s *level_world) {
    SfxWorld *world = (SfxWorld *)level_world;
    i32 i;
    i32 j;
    i32 character_id;
    i32 double_score;
    i32 sfx_ids[1024];
    i32 sfx_count = 0;

    for (i = 0; i < world->level_sfx_count; i++) {
        AddLevelSfxFromId(world->level_sfx[i].id, sfx_ids, &sfx_count, 0x400);
    }
    if (world->spinner_count > 0) {
        AddLevelSfxFromName("fly_paddle_rotate_lp", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("fly_paddle_stuck", sfx_ids, &sfx_count, 0x400);
    }
    if (world->teleport_count > 0) {
        AddLevelSfxFromName("env_door_flap", sfx_ids, &sfx_count, 0x400);
    }
    AddSfxIdUnique(0x61, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique(0x62, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique(0x63, sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Grv_GuardWeaponLp", sfx_ids, &sfx_count, 0x400);
    if (world->grabber_sys != NULL) {
        AddLevelSfxFromId(world->grabber_sys->sfx[0], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[1], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[2], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[3], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[4], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[5], sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(world->grabber_sys->sfx[6], sfx_ids, &sfx_count, 0x400);
    }
    if (world->cutscene_sys != NULL) {
        for (i = 0; i < world->cutscene_sys->count; i++) {
            for (j = 0; j < 6; j++) {
                AddLevelSfxFromId(world->cutscene_sys->records[i]->sfx[j].id, sfx_ids, &sfx_count, 0x400);
            }
        }
    }
    Pulses_AddSfx(world->pulses_sys, sfx_ids, &sfx_count, 0x400);
    if (world->area != NULL && (world->area->flags & 1) != 0) {
        AddLevelSfxFromName("XWing_Torpedo", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("imp_proton_torp", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("XWing_LoopDeLoop", sfx_ids, &sfx_count, 0x400);
    } else {
        if (world->pushblock_count > 0) {
            AddLevelSfxFromName("Block_Shove", sfx_ids, &sfx_count, 0x400);
            AddLevelSfxFromName("Block_Push_Lp", sfx_ids, &sfx_count, 0x400);
        }
        AddLevelSfxFromName("exp_thermalDet", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("imp_thermalDet_attach", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromId(GameAudio_GetSfxId(0x78), sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x7c, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x80, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x7f, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x83, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x84, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x88, sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("swim_splash_water", sfx_ids, &sfx_count, 0x400);
    }
    if (world->teleport_count > 0) {
        AddSfxIdUnique(0x81, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x82, sfx_ids, &sfx_count, 0x400);
    }
    if (world->securitydoor_sys != NULL && world->securitydoor_sys->count > 0) {
        AddSfxIdUnique(0x8f, sfx_ids, &sfx_count, 0x400);
    }
    AddSfxIdUnique(0x70, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique(0x47, sfx_ids, &sfx_count, 0x400);
    if (world->signal_count > 0) {
        AddLevelSfxFromName("SuitChange", sfx_ids, &sfx_count, 0x400);
        for (i = 0; i < world->signal_count; i++) {
            switch (world->signals[i].name[0]) {
                case 'r':
                    if (world->signals[i].name[1] == 'm' && GetSfxId("FS_Magnetic_Normal") < 0) {
                        AddLevelSfxFromName("FS_Magnetic_Normal", sfx_ids, &sfx_count, 0x400);
                        AddLevelSfxFromName("FS_Magnetic_Surface", sfx_ids, &sfx_count, 0x400);
                    }
                    break;
                case 'b':
                    if (world->signals[i].name[1] == 'c' && GetSfxId("Demo_BombBeep") < 0) {
                        AddLevelSfxFromName("Demo_BombBeep", sfx_ids, &sfx_count, 0x400);
                    }
                    break;
            }
        }
    }
    if (((SfxLevel *)world->current_level)->sfx_ambient != -1) {
        AddLevelSfxFromId(((SfxLevel *)world->current_level)->sfx_ambient, sfx_ids, &sfx_count, 0x400);
    }
    if (world->current_level == STATUS_LDATA || (((SfxLevel *)world->current_level)->flags & 0x400) != 0) {
        AddLevelSfxFromName("Status_GoldBarDec", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TrueJedi_NOT", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("MK-Panel", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Char_Icon_App", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Char_Icon_Slide", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("LegoClicks", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Jp_Ana_Jump", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("PickupCoin", sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x34, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x35, sfx_ids, &sfx_count, 0x400);
    } else if (world->area != NULL && (world->area->flags & 4) != 0) {
        AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("exp_debris", sfx_ids, &sfx_count, 0x400);
    } else if (world->current_level == CREDITS_LDATA) {
        AddSfxIdUnique(0x34, sfx_ids, &sfx_count, 0x400);
    }
    if (world->area != NULL) {
        if (world->area->super_counter_count != 0) {
            AddSfxIdUnique(0x64, sfx_ids, &sfx_count, 0x400);
        }
        if ((world->area->flags & 0x40) != 0) {
            AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
            AddLevelSfxFromName("Shop_NotEnufMuny", sfx_ids, &sfx_count, 0x400);
            AddLevelSfxFromName("ui_ZoomIn", sfx_ids, &sfx_count, 0x400);
            AddLevelSfxFromName("ui_ZoomOut", sfx_ids, &sfx_count, 0x400);
            AddLevelSfxFromName("ui_hover_lp", sfx_ids, &sfx_count, 0x400);
        }
    }
    if (world->current_level == (LEVELDATA *)g_unk009c38a0) {
        AddLevelSfxFromName("Puzzle_Simon_Light", sfx_ids, &sfx_count, 0x400);
    }
    if (Mission_Active(NULL) != NULL) {
        AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
    }
    if (Arcade != 0) {
        AddLevelSfxFromName("env_padLight_on", sfx_ids, &sfx_count, 0x400);
    }
    if (apicharsys->loaded_model_count > 0 && (((SfxLevel *)world->current_level)->flags & 2) != 0 && VehicleArea == 0) {
        AddSfxIdUnique(0x1c, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique(0x1d, sfx_ids, &sfx_count, 0x400);
    }
    for (character_id = 0; character_id < apicharsys->character_count; character_id++) {
        if (apicharsys->playermodelids[character_id] != -1 &&
            (apicharsys->models[apicharsys->playermodelids[character_id]].flags & 1) != 0) {
            SfxCharacter *character = &CDataList[character_id];
            SfxCharacterConfig *config = character->game_character;
            if (config->f150 != -1) {
                AddLevelSfxFromId(config->f150, sfx_ids, &sfx_count, 0x400);
            } else if ((character->model_flags & 0x44002010) == 0) {
                AddSfxIdUnique((config->flagsf0 & 0x20000) ? 0x23 : 0x24, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f152 != -1) {
                AddLevelSfxFromId(config->f152, sfx_ids, &sfx_count, 0x400);
            } else if ((character->model_flags & 0x44002010) == 0) {
                AddSfxIdUnique((config->flagsf0 & 0x20000) ? 0x1e : 0x1f, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f154 != -1) {
                AddLevelSfxFromId(config->f154, sfx_ids, &sfx_count, 0x400);
            } else if ((character->model_flags & 0x44002010) == 0) {
                AddSfxIdUnique((config->flagsf0 & 0x20000) ? 0x1c : 0x1d, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f156 != -1) {
                AddLevelSfxFromId(config->f156, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f158 != -1) {
                AddLevelSfxFromId(config->f158, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f15a != -1) {
                AddLevelSfxFromId(config->f15a, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f15c != -1) {
                AddLevelSfxFromId(config->f15c, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f15e != -1) {
                AddLevelSfxFromId(config->f15e, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f160 != -1) {
                AddLevelSfxFromId(config->f160, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f162 != -1) {
                AddLevelSfxFromId(config->f162, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f164 != -1) {
                AddLevelSfxFromId(config->f164, sfx_ids, &sfx_count, 0x400);
            }
            if (config->f166 != -1) {
                AddLevelSfxFromId(config->f166, sfx_ids, &sfx_count, 0x400);
            }
            for (i = 0; i < 6 && config->sfx_misc[i] != -1; i++) {
                AddLevelSfxFromId(config->sfx_misc[i], sfx_ids, &sfx_count, 0x400);
            }
            if (GCData_GetSfxId(character_id) != 0) {
                AddSfxIdUnique(0x5c, sfx_ids, &sfx_count, 0x400);
            }
            if (character->move_fn == Move_BEAST) {
                AddLevelSfxFromName("Lego_Poo", sfx_ids, &sfx_count, 0x400);
                AddLevelSfxFromName("Lego_PLOP", sfx_ids, &sfx_count, 0x400);
                AddLevelSfxFromName("FliesLp", sfx_ids, &sfx_count, 0x400);
            }
            if ((config->flagsf8 & 0x80000000) != 0) {
                AddSfxIdUnique(0x5d, sfx_ids, &sfx_count, 0x400);
                AddSfxIdUnique(0x5e, sfx_ids, &sfx_count, 0x400);
                AddSfxIdUnique(0x5f, sfx_ids, &sfx_count, 0x400);
            }
            if ((config->flagsfc & 0x2000) != 0) {
                AddSfxIdUnique(0x85, sfx_ids, &sfx_count, 0x400);
            }
            if ((config->flagsfc & 0x8000000) != 0) {
                AddSfxIdUnique(0x89, sfx_ids, &sfx_count, 0x400);
            }
            SfxCharacterEffect *effect = character->effects;
            if (effect != NULL) {
                while (effect->character_id != -1) {
                    if (effect->sound_id != -1) {
                        AddLevelSfxFromId(effect->sound_id, sfx_ids, &sfx_count, 0x400);
                    }
                    effect++;
                }
            }
        }
    }
    if (world->puzzle_sys != NULL && world->puzzle_sys->count > 0) {
        AddLevelSfxFromName("Puzzle_Simon_Light", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Puzzle_Select_Good", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Puzzle_Select_Bad", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Puzzle_Complete", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Puzzle_Cursor", sfx_ids, &sfx_count, 0x400);
    }
    if (Arcade != 0 || (((SfxLevel *)world->current_level)->flags & 0x800) != 0) {
        double_score = 1;
    } else {
        double_score = 0;
        for (i = 0x13; !double_score && i <= 0x17;) {
            if (world->camera_splines[i] != NULL) {
                double_score = 1;
            } else {
                i++;
            }
        }
    }
    if (double_score) {
        AddLevelSfxFromName("ui_DoubleScoreEntry", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("ui_DoubleScoreText", sfx_ids, &sfx_count, 0x400);
    }
    if (world->current_level == (LEVELDATA *)g_unk009c38bc) {
        AddLevelSfxFromName("Lady_Scream", sfx_ids, &sfx_count, 0x400);
    }
    AddLevelSfxFromName("BlackSheepOfKaliFalling", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("BlackSheepOfKaliComingOut", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxGizmoSys(world->gizmo_sys, world, sfx_ids, &sfx_count, 0x400);
    FUN_005d42a0((i32)world, sfx_ids, &sfx_count, 0x400);
    SetSpecialSfxBits(sfx_ids, &sfx_count, world);
    for (i = 0; i < 0x640; i++) {
        u32 bits = 16;
        if ((world->sfx_bits[(u32)i / bits] & (1 << ((u32)i % bits))) != 0) {
            AddLevelSfxFromId(i, sfx_ids, &sfx_count, 0x400);
        }
    }
    sfx_ids[sfx_count] = -1;
    if (sfx_count > 0) {
        TerrainForEachSoundId(sfx_ids, SetSfxBitOnByIndex);
    }
    SfxBitsCopyFromGlobal((u16 *)&CurrentSFXTAB);
}
