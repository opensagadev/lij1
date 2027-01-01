// legoapi/audio_00594e70.cpp: ported from saga-pc.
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

extern GAMEAUDIO *GameAudio;

// from lb1 gameapi/unk_0059f140.cpp
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume) {
    if ((u32)sfx <= 146) {
        GameAudio_PlaySfxById(GameAudio->sfx_ids[sfx], position, flags, volume);
    }
}

// from lb1 gameapi/unk_0059f140.cpp
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume) {
    if ((u32)sfx <= 146) {
        PlaySfxByIdAndSetVolume(GameAudio->sfx_ids[sfx], position, volume);
    }
}

// from lb1 gameapi/unk_0059f140.cpp
i32 GameAudio_GetSfxId(i32 sfx) {
    if ((u32)sfx <= 146) {
        return GameAudio->sfx_ids[sfx];
    }
    return -1;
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

// from lb1 gameapi/unk_0059f140.cpp
void ResetLevSfx(WORLDINFO_s *world) {
    for (i32 i = 0; i < 0x40; i++) {
        world->level_sfx[i].id = -1;
    }
    world->level_sfx_count = 0;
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

    struct GameObject_s {
        u8 gap0[0x54 - 0x0];
        struct Unk_GameObject54 *p54;
        u8 gap58[0x80 - 0x58];
        nuvec_s v80;
        u8 pad8c[0x19c - 0x8c];
        nuvec_s lower_position; // 0x19c
        u8 gap1a8[0x1fc - 0x1a8];
        u32 flags1fc;
        u8 pad200[0x254 - 0x200];
        u8 b254;
        u8 pad255[0x1370 - 0x255];
        u32 flags140c;
        u8 gap1374[0x1378 - 0x1374];
        u32 flags1414;
        u8 pad137c[0x15b0 - 0x137c];
    };

    struct PlayJumpObj {
        u8 pad0[0x54 - 0];

        struct {
            u8 p[4];
            u32 model_flags;
        } *character_data;

        u8 pad58[0x19c - 0x58];
        nuvec_s lower_position;
    };

    // from lb1 gameapi/unk_0059f140.cpp
    void PlayJumpSfx(struct gameobject_s *object__, i32 type) {
        GameObject_s *object_ = (GameObject_s *)object__;
        PlayJumpObj *object = (PlayJumpObj *)object_;
        i32 sfx;
        const u32 flags = object->character_data->model_flags;
        if ((flags & 0x40) != 0) {
            sfx = GameAudio->sfx_ids[1];
        } else if ((flags & 8) != 0) {
            switch (type) {
                case 0:
                    sfx = GameAudio->sfx_ids[2];
                    break;
                case 1:
                    sfx = GameAudio->sfx_ids[3];
                    break;
                case 3:
                    sfx = GameAudio->sfx_ids[4];
                    break;
                case 4:
                    sfx = GameAudio->sfx_ids[5];
                    break;
                case 2:
                    sfx = GameAudio->sfx_ids[6];
                    break;
                default:
                    return;
            }
        } else {
            sfx = GameAudio->sfx_ids[0];
        }
        if (sfx != -1) {
            if ((((u8 *)object)[0x1fc] & 0x80) == 0 && (*(u32 *)((u8 *)object + 0x1370) & 0x20000000) == 0) {
                PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
            } else {
                PlaySfxById(sfx, &object->lower_position);
            }
        }
    }

    struct Unk_GameObject54_24 {
        u8 pad0[0xf0 - 0x0];
        u32 flags13c; // 0xf0
        u8 padf4[0x100 - 0xf4];
        u32 flags14c; // 0x100
        u8 pad104[0x19c - 0x104];
    };

    struct Unk_GameObject54 {
        u8 pad0[0x4 - 0x0];
        u32 model_flags; // 0x4
        u8 pad8[0x24 - 0x8];
        Unk_GameObject54_24 *p24; // 0x24
        u8 pad28[0x3c - 0x28];
    };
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
