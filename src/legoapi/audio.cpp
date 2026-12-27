// legoapi/audio.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/text_tables.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void (*ExtraDieSfxFn)(GAMEOBJECT *);
extern "C" {
    // FUNCTION: LEGOINDY 0x00594e70
    void GameAudio_PlaySfxById(i32 sfx_id, NUVEC *position, i32 flags, i32 volume) {
        if (flags != 0) {
            if (flags == 1 || flags == 3) {
                nusound_special_positions[1] = *position;
                PlaySfxById(sfx_id, &nusound_special_positions[1]);
            }
            if (flags == 2 || flags == 3) {
                nusound_special_positions[2] = *position;
                PlaySfxById(sfx_id, &nusound_special_positions[2]);
            }
        } else {
            PlaySfxById(sfx_id, position);
        }
    }

    // GLOBAL: LEGOINDY 0x00932e94
    f32 ActionMusicStickyTimeout[2] = {1.0f, 6.0f};

    // FUNCTION: LEGOINDY 0x00595000
    void GameAudio_SetActionMusicTimes(f32 initial_delay, f32 hold_time) {
        ActionMusicStickyTimeout[0] = initial_delay;
        ActionMusicStickyTimeout[1] = hold_time;
    }
}

// FUNCTION: LEGOINDY 0x00595020
void legoSetMusicVolume(f32 volume) {
    music_man.SetClassVolume(0x23, volume);
}

// FUNCTION: LEGOINDY 0x00595040
void legoSetCutVolume(f32 volume) {
    music_man.SetClassVolume(0x10, volume);
}

// FUNCTION: LEGOINDY 0x00595060
f32 GameGetMusicVolume(OPTIONSSAVE *options) {
    f32 volume = (f32)options->music_volume / 10.0;
    return (f32)(volume * ((f64)options->master_volume / 10.0));
}

// FUNCTION: LEGOINDY 0x00595110
f32 GameSetSoundVolume(OPTIONSSAVE *options) {
    f32 volume = (f32)options->sound_volume / 10.0;
    f32 cut_volume;
    volume = (f32)(volume * ((f64)options->master_volume / 10.0));
    SetSoundVolume(volume);
    cut_volume = 0.85f * (f64)options->master_volume / 10.0;
    music_man.SetClassVolume(0x10, cut_volume);
    return volume;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00595360
    void LevChatterSfx(char *name, NUVEC *position) {
        if (TerrainChatterWait <= 0.0f && qrand() < 0x400) {
            PlaySfx(name, position);
            TerrainChatterWait = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + NuTimeBarColumnStep);
        }
    }
}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x00595dd0
    void AddLevelSfxFromName(char *name, i32 *ids, i32 *count, i32 capacity) {
        i32 id;
        i32 i;
        if (ids == NULL || count == NULL || *count >= capacity) {
            return;
        }
        id = GetSfxId(name);
        if (id == -1) {
            return;
        }
        for (i = 0; i < *count; ++i) {
            if (ids[i] == id) {
                return;
            }
        }
        ids[*count] = id;
        ++*count;
    }
}
extern "C" { // GLOBAL: LEGOINDY 0x00a90350
    static i32 MusicPlrsUnderAttack = 0;
    // GLOBAL: LEGOINDY 0x00a90354
    i32 PlayersUnderAttack = 0;
    // GLOBAL: LEGOINDY 0x00a90358
    static PC_MUSIC_ACTION_PAIR *ActionPairTab = 0;
    // GLOBAL: LEGOINDY 0x00a9035c
    static f32 MusicSwapDelay = 0;
    // GLOBAL: LEGOINDY 0x00a90360
    static i32 MusicPlrsHoldAttack = 0;
    // GLOBAL: LEGOINDY 0x00a9036c
    static i32 MusicRestoreTrack = 0;
    // GLOBAL: LEGOINDY 0x00a906ec
    i32 RepeatSfxQueueHead = 0;
    // GLOBAL: LEGOINDY 0x00a906f0
    static i32 MusicFindCut = 0;
    // GLOBAL: LEGOINDY 0x00a906f8
    static i32 MusicSeekIndex = 0;
    // GLOBAL: LEGOINDY 0x00a906fc
    static i32 MusicActiveReset = 0;
    // GLOBAL: LEGOINDY 0x00a90700
    REPEAT_SFX_ENTRY RepeatSfxQueue[32] = {0};
    // GLOBAL: LEGOINDY 0x00a909cc
    static i16 *AmbientPairTab = 0;
    // GLOBAL: LEGOINDY 0x00a909e0
    static f32 sticky_attack_time = 0;
    // GLOBAL: LEGOINDY 0x00a909e8
    f32 TerrainChatterWait = 0;
}
extern "C" { // GLOBAL: LEGOINDY 0x00a909f8
    i32 BeenAttacked = 0;
    // GLOBAL: LEGOINDY 0x00a909fc
    static i32 MusicInside = 0;
} // GLOBAL: LEGOINDY 0x00a90a08
NuMusic music_man;

// FUNCTION: LEGOINDY 0x00595e20
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    if (sfx_id != -1 && sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx) {
        for (i32 index = 0; index < *sfx_count; ++index) {
            if (sfx_ids[index] == sfx_id) {
                return;
            }
        }
        sfx_ids[*sfx_count] = sfx_id;
        ++*sfx_count;
    }
}

struct GameObject_s;
struct TECHNO_s;
struct GAMEAUDIO_595e70;
extern GAMEAUDIO_595e70 *GameAudio;

void PlaySfxById(i32 sfx_id, nuvec_s *position);

struct GAMEAUDIO_595e70 {
    i32 (*override_footstep_fn)(GameObject_s *, i32);
    i32 (*check_reverb_fn)(void);
    i16 sfx_ids[201];
};

static void GameAudio_PlaySfxById_595e70(i32 sfx_id, nuvec_s *position, i32 flags, i32) {
    if (flags != 0) {
        if (flags == 1 || flags == 3) {
            ((nuvec_s *)nusound_special_positions)[1] = *position;
            PlaySfxById(sfx_id, &((nuvec_s *)nusound_special_positions)[1]);
        }
        if (flags == 2 || flags == 3) {
            ((nuvec_s *)nusound_special_positions)[2] = *position;
            PlaySfxById(sfx_id, &((nuvec_s *)nusound_special_positions)[2]);
        }
    } else {
        PlaySfxById(sfx_id, position);
    }
}

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

typedef struct LEVELDATA_s {
    char dir[0x40];                  // 0x00
    char name[0x20];                 // 0x40
    i16 name_id;                     // 0x60
    i16 index;                       // 0x62
    u32 flags;                       // 0x64
    void (*fns[10])(void);           // 0x68; per-level callbacks set by Levels_FixUp
    f32 farclip_hack;                // 0x90
    f32 nearclip;                    // 0x94
    i16 farclip;                     // 0x98
    u8 backr_top;                    // 0x9a
    u8 backr_bottom;                 // 0x9b
    u8 backg_top;                    // 0x9c
    u8 backg_bottom;                 // 0x9d
    u8 backb_top;                    // 0x9e
    u8 backb_bottom;                 // 0x9f
    i16 sfx_ambient;                 // 0xa0
    u16 max_ter_platforms;           // 0xa2
    u16 max_ter_groups;              // 0xa4
    i16 music_other_index;           // 0xa6
    u8 mipmapmode;                   // 0xa8
    u8 blobshadow_alpha;             // 0xa9
    char dfs_mode;                   // 0xaa
    i8 area_index;                   // 0xab
    f32 cam_tilt;                    // 0xac
    f32 hover_height;                // 0xb0
    u8 waterripple_startcol_r;       // 0xb4
    u8 waterripple_startcol_g;       // 0xb5
    u8 waterripple_startcol_b;       // 0xb6
    u8 waterripple_startcol_a;       // 0xb7
    u8 waterripple_endcol_r;         // 0xb8
    u8 waterripple_endcol_g;         // 0xb9
    u8 waterripple_endcol_b;         // 0xba
    u8 waterripple_endcol_a;         // 0xbb
    f32 waterripple_life;            // 0xbc
    f32 cam_pullback_dist;           // 0xc0
    f32 cam_lateral_dist;            // 0xc4
    f32 cam_look_rot_mul_x;          // 0xc8
    f32 cam_look_rot_mul_y;          // 0xcc
    f32 reflect_y;                   // 0xd0
    i32 shadowtype;                  // 0xd4
    i8 area_level_index;             // 0xd8
    u8 blob_shadow_fade_near;        // 0xd9
    u8 blob_shadow_fade_far;         // 0xda
    u8 campos_seek;                  // 0xdb
    u8 camang_seek;                  // 0xdc
    u8 reflect_range;                // 0xdd
    u8 raycaststep;                  // 0xde
    u8 plat_scan_dist;               // 0xdf
    f32 conveyor_x_speed;            // 0xe0
    f32 conveyor_z_speed;            // 0xe4
    f32 char_clip_dist;              // 0xe8
    i16 max_gameantinodes;           // 0xec
    u16 max_gizmoblowups;            // 0xee
    u16 max_gizmoblowuptypes;        // 0xf0
    i16 max_pickups;                 // 0xf2
    i16 max_obstacle_objects;        // 0xf4
    i16 max_buildit_objects;         // 0xf6
    i16 max_force_objects;           // 0xf8
    i16 max_bombgen_objects;         // 0xfa
    u8 max_tightropes;               // 0xfc
    u8 max_timers;                   // 0xfd
    u8 max_signals;                  // 0xfe
    u8 max_levers;                   // 0xff
    u8 max_technos;                  // 0x100
    u8 max_zipups;                   // 0x101
    u8 max_grapples;                 // 0x102
    u8 max_obstacles;                // 0x103
    u8 max_buildits;                 // 0x104
    u8 max_shards;                   // 0x105
    u8 max_spinners;                 // 0x106
    u8 max_minicuts;                 // 0x107
    u8 max_minicutParts;             // 0x108
    u8 max_gizspecials;              // 0x109
    u8 max_attractos;                // 0x10a
    u8 max_climb_objects;            // 0x10b
    u8 max_ledges;                   // 0x10c
    u8 max_securitydoors;            // 0x10d
    u8 max_tubes;                    // 0x10e
    u8 max_gizpanels;                // 0x10f
    u8 max_force;                    // 0x110
    u8 max_pushblocks;               // 0x111
    u8 max_pushblock_endpos;         // 0x112
    u8 max_doors;                    // 0x113
    u8 max_teleports;                // 0x114
    u8 max_gizrandoms;               // 0x115
    u8 max_torpmachines;             // 0x116
    u8 max_spinneranim_objs;         // 0x117
    u8 max_turrets;                  // 0x118
    u8 max_bombgens;                 // 0x119
    u8 max_plugs;                    // 0x11a
    u8 max_railcreatures;            // 0x11b
    i16 max_flock_creatures;         // 0x11c
    u8 max_flocks;                   // 0x11e
    u8 max_flock_antinodes;          // 0x11f
    i16 max_dynamic_flock_creatures; // 0x120
    u8 max_dynamic_flocks;           // 0x122
    u8 max_dynamic_flock_antinodes;  // 0x123
    u8 max_whippers;                 // 0x124
    u8 maxdig_objects;               // 0x125
    u8 maxdig;                       // 0x126
    u8 max_puzzles;                  // 0x127
    f32 wind_speed;                  // 0x128
    f32 wind_size;                   // 0x12c
    i32 music_tracks[3][2];          // 0x130
    f32 slide_speed;                 // 0x148
    f32 lateral_slide_speed;         // 0x14c
} LEVELDATA;

typedef struct WORLDINFO_s_595e70 {
    u8 pad0[0x12c];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x29cc - 0x130];
    struct SOCKSYS *sock_sys; // 0x29cc
    u8 pad29d0[0x4824 - 0x29d0];
    LEVELSFXENTRY_s level_sfx[64]; // 0x4824
    i32 level_sfx_count;           // 0x4c24
    u8 pad4c28[0x51ec - 0x4c28];
    struct TECHNO_s *technos; // 0x51ec
    i32 ntechnos;             // 0x51f0
} WORLDINFO_595e70;

void SfxBitsRestore(void *tab);

i32 NuSound3SetReverb(i32 on);

extern u8 CurrentSFXTAB[];

// from lb1 gameapi/gamepads_unk.cpp
// FUNCTION: LEGOINDY 0x00595e70
void UpdateLevelSfx(WORLDINFO_s_595e70 *world, i32 paused) {
    i32 (*check_reverb)(void);
    SfxBitsRestore(CurrentSFXTAB);
    if (paused == 0 && (check_reverb = GameAudio->check_reverb_fn) != 0 && check_reverb() != 0) {
        NuSound3SetReverb(1);
    } else {
        NuSound3SetReverb(0);
        if (paused != 0) {
            return;
        }
    }
    if (CUTSTOPGAME == 0 && world->current_level->sfx_ambient != -1) {
        GameAudio_PlaySfxById_595e70(world->current_level->sfx_ambient, 0, 0, 0);
    }
}

// FUNCTION: LEGOINDY 0x00595f40
static void RepeatSfxClear(REPEAT_SFX_ENTRY *entry) {
    memset(entry, 0, sizeof(REPEAT_SFX_ENTRY));
    entry->state = 0;
}

// FUNCTION: LEGOINDY 0x00595f60
extern "C" void ResetRepeatSfx(void) {
    i32 i;
    memset(RepeatSfxQueue, 0, sizeof(RepeatSfxQueue));
    RepeatSfxQueueHead = 0;
    for (i = 0; i < 32; ++i) {
        RepeatSfxQueue[0].sfx_id = -1;
    }
}

// FUNCTION: LEGOINDY 0x00595fa0
void PlayRepeatSfx(char *name, i32 sfx_id, f32 start_delay, char play_count, f32 repeat_delay, NUVEC *position) {
    if (play_count == 1 && start_delay == 0.0f) {
        if (sfx_id != -1) {
            PlaySfxById(sfx_id, position);
        } else {
            PlaySfx(name, position);
        }
        return;
    }

    if (start_delay > 0.0f) {
        RepeatSfxQueue[RepeatSfxQueueHead].state = 1;
    } else {
        RepeatSfxQueue[RepeatSfxQueueHead].state = 2;
    }

    if (sfx_id == -1) {
        sfx_id = GetSfxId(name);
    }
    RepeatSfxQueue[RepeatSfxQueueHead].sfx_id = (i16)sfx_id;
    RepeatSfxQueue[RepeatSfxQueueHead].start_delay = start_delay;
    RepeatSfxQueue[RepeatSfxQueueHead].play_count = play_count;
    RepeatSfxQueue[RepeatSfxQueueHead].repeat_delay = repeat_delay;
    RepeatSfxQueue[RepeatSfxQueueHead].position = position;
    RepeatSfxQueueHead = (RepeatSfxQueueHead + 1) & 0x1f;
}

// FUNCTION: LEGOINDY 0x00596080
void UpdateRepeatSfx(void) {
    REPEAT_SFX_ENTRY *entry = RepeatSfxQueue;
    i32 index;
    for (index = 0; index < 32; ++index, ++entry) {
        switch (entry->state) {
            case 1:
                if (entry->start_delay > 0.0f) {
                    entry->start_delay -= FRAMETIME;
                } else {
                    entry->state = 2;
                }
                break;
            case 3:
                if (entry->start_delay > 0.0f) {
                    entry->start_delay -= FRAMETIME;
                } else {
                    entry->state = 2;
                }
                break;
            case 2:
                PlaySfxById(entry->sfx_id, entry->position);
                --entry->play_count;
                if (entry->play_count > 0) {
                    entry->start_delay = entry->repeat_delay;
                    entry->state = 3;
                } else {
                    RepeatSfxClear(entry);
                }
                break;
        }
    }
}

// FUNCTION: LEGOINDY 0x00596110
extern "C" void SetSoundFadeDist(WORLDINFO *world, OPTIONSSAVE *options) {
    options->sound_volume = 8;
    options->music_volume = 6;
    if (SetSoundFadeDistCallBackFn == NULL || SetSoundFadeDistCallBackFn(world) == 0) {
        if (VehicleArea != 0) {
            nusound_fade_start = 10.0f;
            nusound_fade_end = 80.0f;
        } else {
            nusound_fade_start = 2.0f;
            nusound_fade_end = 15.0f;
        }
    }
    GameSetSoundVolume(options);
    GameSetMusicVolume(options);
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00596180
    void NewAreaMusicChanges(void) {
        BeenAttacked = 0;
    }

    // FUNCTION: LEGOINDY 0x00596190
    i32 ActionFromQuiet(i32 quiet_index) {
        i32 index;
        if (quiet_index == -1) {
            return -1;
        }
        for (index = 0; ActionPairTab[index].quiet_id != -1; ++index) {
            if (ActionPairTab[index].quiet_id == quiet_index) {
                return ActionPairTab[index].action_id;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005961f0
    i32 AmbientFromQuiet(i32 quiet_index) {
        i32 pair_index;

        if (quiet_index == -1) {
            return -1;
        }

        for (pair_index = 0; AmbientPairTab[pair_index * 2] != -1; pair_index++) {
            if (AmbientPairTab[pair_index * 2] == quiet_index) {
                return AmbientPairTab[pair_index * 2 + 1];
            }
        }
        return -1;
    }
}

// FUNCTION: LEGOINDY 0x00596240
extern "C" nusound_filename_info_s *ConfigureMusic(char *ignored_file, VARIPTR *cursor, VARIPTR *end) {
    nusound_filename_info_s *files;
    VARIPTR buffer;
    music_man.Initialise("audio\\music.cfg", NULL, cursor, *end);
    music_man.GetSoundFiles(&files, NULL);
    SfxMusicExtension = ".mib";
    buffer.addr = (cursor->addr + 3) & ~3u;
    *buffer.i32_ptr = 0;
    buffer.addr += offsetof(MUSIC_PAIR_ARENA, action_first);
    *buffer.i16_ptr = -1;
    ActionPairTab = (PC_MUSIC_ACTION_PAIR *)buffer.void_ptr;
    buffer.addr += offsetof(MUSIC_PAIR_ARENA, ambient_first) - offsetof(MUSIC_PAIR_ARENA, action_first);
    *buffer.i16_ptr = -1;
    AmbientPairTab = buffer.i16_ptr;
    buffer.addr += sizeof(MUSIC_PAIR_ARENA) - offsetof(MUSIC_PAIR_ARENA, ambient_first);
    *cursor = buffer;
    return files;
}

extern "C" { // GLOBAL: LEGOINDY 0x00932ebc
    static i32 CurrentMusicPair_Quiet = -1;
}

// FUNCTION: LEGOINDY 0x00596400
extern "C" i32 fun_00548c30() {
    return 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x00932eb4
    static i32 MusicActive = -1;
    // GLOBAL: LEGOINDY 0x00932eb8
    static i32 MusicOnFlag = 1;
}

// FUNCTION: LEGOINDY 0x00596660
extern "C" void MusicClearAll() {
    MusicPlrsUnderAttack = 0;
    MusicActiveReset = 0;
    MusicActive = -1;
    sticky_attack_time = 0.0f;
    MusicSwapDelay = 0.0f;
    MusicSeekIndex = 0;
    PlayersUnderAttack = 0;
    MusicInside = 0;
    MusicFindCut = 0;
    MusicRestoreTrack = 0;
    MusicOnFlag = 1;
    MusicPlrsHoldAttack = 0;
    CurrentMusicPair_Quiet = -1;
}

extern "C" {}
