// legoapi/audio.cpp: ported from saga-pc (tools/mapping/port.py).
#include "batman.h"
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    f32 ActionMusicStickyTimeout[2] = {1.0f, 6.0f};
}
f32 GameSetMusicVolume(OPTIONSSAVE *options);

f32 GameSetSoundVolume(OPTIONSSAVE *options);

extern "C" {
    static i32 MusicPlrsUnderAttack = 0;
    i32 PlayersUnderAttack = 0;
    static PC_MUSIC_ACTION_PAIR *ActionPairTab = 0;
    static f32 MusicSwapDelay = 0;
    static i32 MusicPlrsHoldAttack = 0;
    static i32 MusicRestoreTrack = 0;
    i32 RepeatSfxQueueHead = 0;
    static i32 MusicFindCut = 0;
    i32 MusicOther = 0;
    static i32 MusicSeekIndex = 0;
    static i32 MusicActiveReset = 0;
    REPEAT_SFX_ENTRY RepeatSfxQueue[32] = {0};
    static i16 *AmbientPairTab = 0;
    i32 (*SetSoundFadeDistCallBackFn)(WORLDINFO *) = NULL;
    static i32 sticky_attack = 0;
    static f32 sticky_attack_time = 0;
    i32 (*GameAudio_ActionMusicFn)(void) = NULL;
    i32 BeenAttacked = 0;
    static i32 MusicInside = 0;
    i32 (*CheckMusicOtherFn)(void) = NULL;
}
NuMusic music_man;

static void RepeatSfxClear(REPEAT_SFX_ENTRY *entry) {
    memset(entry, 0, sizeof(REPEAT_SFX_ENTRY));
    entry->state = 0;
}

extern "C" void ResetRepeatSfx(void) {
    i32 i;
    memset(RepeatSfxQueue, 0, sizeof(RepeatSfxQueue));
    RepeatSfxQueueHead = 0;
    for (i = 0; i < 32; ++i) {
        RepeatSfxQueue[0].sfx_id = -1;
    }
}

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

void NewAreaMusicChanges(void) {
    BeenAttacked = 0;
}

extern "C" {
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

extern "C" {
    static i32 CurrentMusicPair_Quiet = -1;
    static i32 last_currentmusicpair_quiet = -1;
}

extern "C" void GamePlayMusic(LEVELDATA *level, i32 check, OPTIONSSAVE *options) {
    i32 other = MusicOther;
    i32 music_other;

    last_currentmusicpair_quiet = CurrentMusicPair_Quiet;
    MusicOther = 0;
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return;
    }
    if (CheckMusicOtherFn != NULL) {
        music_other = CheckMusicOtherFn();
    } else {
        music_other = 0;
    }
    MusicOther = music_other;
    if (check != 0) {
        if (music_other == other) {
            return;
        }
    } else {
        sticky_attack_time = 0.0f;
        sticky_attack = MusicActiveReset;
    }

    music_man.SelectTrackByHandle(1, level->music_tracks[0][music_other]);
    music_man.SelectTrackByHandle(2, level->music_tracks[1][MusicOther]);
    music_man.SelectTrackByHandle(0x20, level->music_tracks[2][MusicOther]);

    if (options->music_enabled == 0) {
        music_man.PlayTrack(0x20);
        return;
    }
    if (sticky_attack != 0) {
        if (music_man.GetTrackHandle(2, NULL) != -1) {
            music_man.PlayTrack(2);
        } else if (music_man.GetTrackHandle(1, NULL) != -1) {
            music_man.PlayTrack(1);
        } else {
            music_man.PlayTrack(0x20);
        }
    } else {
        if (music_man.GetTrackHandle(1, NULL) != -1) {
            music_man.PlayTrack(1);
        } else if (music_man.GetTrackHandle(2, NULL) != -1) {
            music_man.PlayTrack(2);
        } else {
            music_man.PlayTrack(0x20);
        }
    }
}

extern "C" i32 fun_00548c30() {
    return 0;
}

extern "C" void ProcessMusicChanges(LEVELDATA *level, OPTIONSSAVE *options) {
    if (GameAudio_ActionMusicFn != NULL) {
        MusicActiveReset = GameAudio_ActionMusicFn();
    } else {
        if (DoubleScore != 0) {
            MusicActiveReset = 1;
        } else if (Cheat_PowerUpActive(-1) != 0) {
            MusicActiveReset = 1;
        } else if (Player[0] != NULL && (Player[0]->ai_packet.opponent != NULL || (Player[0]->ai_packet.nearest_opponent != NULL &&
                                                                                   Player[0]->ai_packet.nearest_opponent->dead == 0 &&
                                                                                   Player[0]->ai_packet.nearest_opponent_metric < 3.0f))) {
            MusicActiveReset = 1;
        } else if (Player[1] != NULL && (Player[1]->ai_packet.opponent != NULL || (Player[1]->ai_packet.nearest_opponent != NULL &&
                                                                                   Player[1]->ai_packet.nearest_opponent->dead == 0 &&
                                                                                   Player[1]->ai_packet.nearest_opponent_metric < 3.0f))) {
            MusicActiveReset = 1;
        } else {
            MusicActiveReset = 0;
        }
    }
    if (CheckMusicOtherFn != NULL) {
        MusicOther = CheckMusicOtherFn();
    } else {
        MusicOther = 0;
    }
    if (Paused == 0 && sticky_attack_time > 0.0f) {
        sticky_attack_time -= FRAMETIME;
    }
    if (sticky_attack != MusicActiveReset && sticky_attack_time <= 0.0f) {
        sticky_attack = MusicActiveReset;
        sticky_attack_time = ActionMusicStickyTimeout[MusicActiveReset];
    }
    if (CutStopInfo != NULL) {
        CUTINFO *cut = CutStopInfo;
        if (cut->skip_level != -1 && (LDataList[cut->skip_level].flags & LEVEL_CONFIG_LOADED) != 0) {
            level = &LDataList[cut->skip_level];
        }
    }
    music_man.SelectTrackByHandle(1, level->music_tracks[0][MusicOther]);
    music_man.SelectTrackByHandle(2, level->music_tracks[1][MusicOther]);
    music_man.SelectTrackByHandle(0x20, level->music_tracks[2][MusicOther]);
    if (options->music_enabled == 0) {
        music_man.PlayTrack(0x20);
    } else if (sticky_attack != 0) {
        if (music_man.GetTrackHandle(2, NULL) != -1) {
            music_man.PlayTrack(2);
        } else if (music_man.GetTrackHandle(1, NULL) != -1) {
            music_man.PlayTrack(1);
        } else {
            music_man.PlayTrack(0x20);
        }
    } else {
        if (music_man.GetTrackHandle(1, NULL) != -1) {
            music_man.PlayTrack(1);
        } else if (music_man.GetTrackHandle(2, NULL) != -1) {
            music_man.PlayTrack(2);
        } else {
            music_man.PlayTrack(0x20);
        }
    }
    music_man.Process(FRAMETIME);
}

extern "C" {
    static i32 MusicActive = -1;
    static i32 MusicOnFlag = 1;
}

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
