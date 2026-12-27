// legoapi/audio_00594e70.cpp: ported from saga-pc (tools/mapping/port.py).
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

    extern f32 ActionMusicStickyTimeout[2];

    void GameAudio_SetActionMusicTimes(f32 initial_delay, f32 hold_time) {
        ActionMusicStickyTimeout[0] = initial_delay;
        ActionMusicStickyTimeout[1] = hold_time;
    }
}

void legoSetMusicVolume(f32 volume) {
    music_man.SetClassVolume(0x23, volume);
}

void legoSetCutVolume(f32 volume) {
    music_man.SetClassVolume(0x10, volume);
}

f32 GameGetMusicVolume(OPTIONSSAVE *options) {
    f32 volume = (f32)options->music_volume / 10.0;
    return (f32)(volume * ((f64)options->master_volume / 10.0));
}

f32 GameSetMusicVolume(OPTIONSSAVE *options) {
    f32 volume = GameGetMusicVolume(options);
    if (options->music_enabled == 0 && WORLD->current_level == TITLES_LDATA) {
        volume = 0.0f;
    }
    music_man.SetClassVolume(0x23, volume);
    return volume;
}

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
    void AddLevSfx(WORLDINFO *world, NUVEC *position, char *name, i32 sfx_id) {
        i32 index;

        if (sfx_id == -1 && name != NULL) {
            sfx_id = GetSfxId(name);
        }
        if (sfx_id == -1) {
            return;
        }

        for (index = 0; index < world->level_sfx_count; index++) {
            if (world->level_sfx[index].id == sfx_id) {
                break;
            }
        }
        if (index < world->level_sfx_count) {
            if (world->level_sfx[index].references < 0xff) {
                world->level_sfx[index].references++;
            }
            return;
        }
        if (world->level_sfx_count >= 64) {
            return;
        }
        if (position != NULL) {
            world->level_sfx[world->level_sfx_count].position = *position;
        } else {
            world->level_sfx[world->level_sfx_count].position = APIObjectZeroMomentumPC;
        }
        world->level_sfx[world->level_sfx_count].id = (i16)sfx_id;
        world->level_sfx[world->level_sfx_count].references = 1;
        world->level_sfx_count++;
    }

    i32 TerrainLastChatterSfx = -1;

    void ChatterSfx(GAMEOBJECT *object, i32 sound, f32 interval) {
        if (TerrainChatterWait <= 0.0f && ParticlesPerSecond(2.0f, FRAMETIME) > 0 && object->dead == 0 &&
            object->player.character_context == CHARACTER_CONTEXT_NONE) {
            if (sound != TerrainLastChatterSfx || !(interval > 0.0f)) {
                PlaySfxById(sound, &object->collision_position);
                TerrainChatterWait = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 2.0 + 3.0);
                TerrainLastChatterSfx = sound;
            } else {
                TerrainChatterWait = interval;
                TerrainLastChatterSfx = -1;
            }
        }
    }

    void LevChatterSfx(char *name, NUVEC *position) {
        if (TerrainChatterWait <= 0.0f && qrand() < 0x400) {
            PlaySfx(name, position);
            TerrainChatterWait = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + NuTimeBarColumnStep);
        }
    }
}
extern "C" {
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
extern "C" {
    f32 TerrainChatterWait = 0;
}
extern NuMusic music_man;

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
