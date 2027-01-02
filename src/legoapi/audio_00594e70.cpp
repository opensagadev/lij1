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
#include "nu2api/numath/nufloat.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
GAMEAUDIO *GameAudio = &GameAudioStorage;
extern "C" {
    f32 g_unk00932ea4 = 3.0f;
}
i32 g_unk00932ea8 = -1;
i32 g_unk00932eac = -1;
i32 g_unk00932eb0 = -1;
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

// from lb1 gameapi/unk_0059f120.cpp
void AddSfxIdUnique(i32 sfx, i32 *list, i32 *count, i32 max) {
    i32 id;
    i32 i;
    if (list != 0 && count != 0 && *count < max) {
        id = GameAudio_GetSfxId(sfx);
        if (id != -1) {
            for (i = 0; i < *count; i++) {
                if (list[i] == id) {
                    return;
                }
            }
            list[*count] = id;
            (*count)++;
        }
    }
}

// from lb1 gameapi/unk_0066e460.cpp
char *GameAudio_GetSfxName(i32 sfx) {
    if ((u32)sfx <= 146) {
        return GameAudio->sfx_names[sfx];
    }
    return NULL;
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

    struct Unk_GameObject54_24 {
        u8 pad0[0x58 - 0x0];
        f32 f58;
        u8 pad5c[0xf0 - 0x5c];
        u32 flags13c; // 0xf0
        u8 padf4[0xfc - 0xf4];
        u32 flagsfc;
        u32 flags14c; // 0x100
        u8 pad104[0x150 - 0x104];
        i16 sfx_die;   // 0x150
        i16 sfx_hurt;  // 0x152
        i16 sfx_grunt; // 0x154
        i16 sfx_move;  // 0x156
        u8 pad158[0x15a - 0x158];
        i16 sfx_footstep; // 0x15a
        u8 pad15c[0x15e - 0x15c];
        i16 sfx_sabre; // 0x15e
        i16 s160;
        u8 pad162[0x19c - 0x162];
    };

    struct Unk_GameObject54 {
        u8 pad0[0x4 - 0x0];
        u32 model_flags; // 0x4
        u8 pad8[0x24 - 0x8];
        Unk_GameObject54_24 *p24; // 0x24
        u8 pad28[0x3c - 0x28];
    };

    struct Unk_GameObject50 {
        u8 pad0[0x8 - 0x0];

        struct Unk_GameObject50_8 {
            u8 pad0[0x4 - 0x0];
            u32 flags; // 0x4
        } **anims;     // 0x8
    };

    struct GameObject_s {
        u8 gap0[0x39 - 0x0];
        u8 b39;
        u8 gap3a[0x3e - 0x3a];
        i16 animation; // 0x3e
        u8 gap40[0x50 - 0x40];
        Unk_GameObject50 *p50;
        struct Unk_GameObject54 *p54;
        u8 gap58[0x80 - 0x58];
        nuvec_s v80;
        u8 pad8c[0x19c - 0x8c];
        nuvec_s lower_position; // 0x19c
        u8 gap1a8[0x1fc - 0x1a8];
        u32 flags1fc;
        u8 pad200[0x228 - 0x200];
        f32 f228;
        f32 f22c;
        u8 pad230[0x24a - 0x230];
        i16 s24a;
        i8 player_index; // 0x24c
        u8 pad24d[0x24f - 0x24d];
        u8 b24f;
        u8 pad250[0x251 - 0x250];
        i8 surface;          // 0x251
        u8 is_underwater;    // 0x252
        u8 intersects_water; // 0x253
        u8 b254;
        u8 pad255[0x259 - 0x255];
        u8 b259;
        u8 pad25a[0x9ba - 0x25a];
        i16 s9ba;
        u8 pad9bc[0x9c5 - 0x9bc];
        i8 b9c5;
        u8 pad9c6[0x112c - 0x9c6];

        struct Unk_GameObject112c {
            u8 pad0[0xc - 0x0];
            u8 flags; // 0xc
        } *p112c;

        u8 pad1130[0x11e8 - 0x1130];
        f32 f11e8;
        u8 pad11ec[0x1218 - 0x11ec];
        f32 f1218;
        u8 pad121c[0x1370 - 0x121c];
        u32 flags140c;
        u8 gap1374[0x1378 - 0x1374];
        u32 flags1414;
        u8 pad137c[0x1512 - 0x137c];
        i16 s1512;
        i16 s1514;
        u8 pad1516[0x15b0 - 0x1516];
    };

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

    extern i32 g_unk00933d00;
    extern "C" f32 SeekLinearF(f32 value, f32 target, f32 rate);

    static f32 NuFabs(f32 f) {
        f32 rv;
        *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
        return rv;
    }

    extern "C" void PlayMoveSfx(struct gameobject_s *object_, i32 running) {
        GameObject_s *object = (GameObject_s *)object_;
        Unk_GameObject54_24 *game_character = object->p54->p24;
        i32 sfx = game_character->sfx_move;
        if (sfx == -1) {
            return;
        }
        f32 target = 0.0f;
        f32 base;
        f32 rate;
        if (game_character->flagsfc & 0x20000000) {
            target = object->f22c / game_character->f58;
            base = 0.0f;
            rate = 2.0f;
        } else {
            base = 0.5f;
            rate = 1.0f;
            if (running == 0) {
                if (object->flags1fc & 0x80) {
                    target = NuFabs(object->f1218);
                } else {
                    target = object->f228 / game_character->f58;
                }
            }
        }
        if (target > 1.0f) {
            target = 1.0f;
        }
        target = SeekLinearF(object->f11e8, target, rate * FRAMETIME);
        object->f11e8 = target;
        f32 volume = (1.0f - base) * target + base;
        if (!(object->flags1fc & 0x80)) {
            volume *= 0.6f;
        }
        f32 pitch = (f32)(0.6f + target * 0.4f) + (object->b259 / 63.0 * 0.05f - 0.025f);

        pitch *= qrand() * (1.0f / 65535.0f) * 0.03f + 0.985f;
        if (g_unk00933d00 != -1 && object->b9c5 == g_unk00933d00) {
            pitch *= g_unk00932ea4;
        }
        PlaySfxByIdAndSetVolumeAndPitch(sfx, &object->v80, volume, pitch);
    }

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

    // from lb1 gameapi/unk_0059f120.cpp
    extern "C" void PlayLandSfx(struct gameobject_s *object_, i32 type, i32 ignored) {
        GameObject_s *object = (GameObject_s *)object_;
        i32 sfx;
        if (type == -1) {
            return;
        }
        if (type == 1) {
            if ((object->p54->model_flags & 8) == 0) {
                return;
            }
            sfx = GameAudio->sfx_ids[11];
        } else if (type == 2) {
            sfx = GameAudio->sfx_ids[12];
        } else if (type == 3) {
            sfx = GameAudio->sfx_ids[13];
        } else if (type == 4) {
            sfx = GameAudio->sfx_ids[14];
        } else {
            if (object->is_underwater != 0 || object->intersects_water != 0) {
                return;
            }
            i32 alternate = WorldInfo_CurrentlyActive()->current_level->flags & 0x1000;
            if (object->p54->model_flags & 0x10) {
                if (alternate != 0) {
                    sfx = GameAudio->sfx_ids[10];
                } else {
                    sfx = GameAudio->sfx_ids[9];
                }
            } else {
                if (type != 0) {
                    return;
                }
                if (alternate != 0) {
                    sfx = GameAudio->sfx_ids[8];
                } else {
                    sfx = GameAudio->sfx_ids[7];
                }
            }
        }
        if (sfx != -1) {
            if ((object->flags1fc & 0x80) || (object->flags140c & 0x20000000)) {
                PlaySfxById(sfx, &object->lower_position);
            } else {
                PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
            }
        }
    }

    extern i32 g_unk00933c14;

    struct TERRSURFACE_s {
        u8 pad0[0x4 - 0x0];
        u32 flags; // 0x4
        u8 pad8[0x1c - 0x8];
    };

    extern TERRSURFACE_s TerSurface[32];
    extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);
    extern "C" void GameCam_NewShake(GAMECAMERA *camera, f32 amount, f32 duration, f32 speed);

    extern "C" void PlayFootStepSfx(struct gameobject_s *object_) {
        GameObject_s *object = (GameObject_s *)object_;
        i32 wet;
        i32 sfx;
        if (object->s1514 == -1 && object->s24a == -1 && (object->surface == -1 || !(TerSurface[object->surface].flags & 2))) {
            wet = 0;
        } else {
            wet = 1;
        }
        if (g_unk00933c14 != -1 && object->b9c5 == g_unk00933c14 && GameAudio->sfx_ids[27] != -1) {
            sfx = GameAudio->sfx_ids[27];
        } else if (GameAudio->sfx_ids[26] != -1 && object->b24f == 6) {
            sfx = GameAudio->sfx_ids[26];
        } else if (object->p54->p24->sfx_footstep != -1) {
            sfx = object->p54->p24->sfx_footstep;
        } else {
            sfx = -1;
            i32 (*override_fn)(struct gameobject_s *, i32) = GameAudio->override_footstep_fn;
            if (override_fn != NULL) {
                sfx = override_fn(object_, wet);
            }
            if (sfx == -1) {
                if (object->is_underwater != 0 || object->intersects_water != 0) {
                    sfx = GameAudio->sfx_ids[19];
                } else {
                    i32 alternate = WorldInfo_CurrentlyActive()->current_level->flags & 0x1000;
                    if (object->p112c != NULL && (object->p112c->flags & 0x40)) {
                        if (alternate != 0) {
                            sfx = GameAudio->sfx_ids[25];
                        } else {
                            sfx = GameAudio->sfx_ids[24];
                        }
                    } else if (object->p54->model_flags & 0x10) {
                        if (alternate != 0) {
                            sfx = GameAudio->sfx_ids[18];
                        } else {
                            sfx = GameAudio->sfx_ids[17];
                        }
                    } else if (object->p54->model_flags & 0x40000000) {
                        sfx = GameAudio->sfx_ids[21];
                    } else if (alternate != 0) {
                        sfx = GameAudio->sfx_ids[16];
                    } else {
                        sfx = GameAudio->sfx_ids[15];
                    }
                }
            }
        }
        if (sfx != -1) {
            if (!(object->flags1fc & 0x80) && !(object->flags140c & 0x20000000)) {
                PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
            } else {
                PlaySfxById(sfx, &object->lower_position);
            }
        }
        if (object->b39 == 0 && object->animation != -1) {
            Unk_GameObject50::Unk_GameObject50_8 *anim = object->p50->anims[object->animation];
            if (anim != NULL) {
                if (anim->flags & 0x1000) {
                    GameCam_Judder(GameCam, -0.25f, 0, &object->v80);
                    NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
                } else if ((anim->flags & 0x2000) && VehicleArea == 0) {
                    GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
                    NewRumbleAllPlayers(0.5f, 0.0f, 0, 0);
                }
            }
        }
    }

    extern "C" void PlaySabreSfx(char *name, struct gameobject_s *object_, NUVEC *position, i32 ignored) {
        GameObject_s *object = (GameObject_s *)object_;
        i32 bits = 0;
        if (object->player_index == -1 && WORLD->rooms_visible_ptr[object->s1512] == 0) {
            return;
        }
        if (object->flags1fc & 0x80) {
            bits = 1 << object->player_index;
        }
        if (name != NULL) {
            i32 sfx = GetSfxId(name);
            if (position == NULL) {
                position = &object->v80;
            }
            PlaySfxById(sfx, position);
        } else if (object->p54->p24->sfx_sabre != -1) {
            GameAudio_PlaySfxById(object->p54->p24->sfx_sabre, &object->v80, bits, 1);
        } else {
            PlaySfxById(GameAudio->sfx_ids[75], &object->v80);
        }
    }

    // from lb1 gameapi/unk_0059f120.cpp
    extern "C" void PlayDieSfx(struct gameobject_s *object_) {
        GameObject_s *object = (GameObject_s *)object_;
        if ((object->flags1fc & 0x80) || (object->flags140c & 0x20000000) || object->b254) {
            Unk_GameObject54 *character = object->p54;
            Unk_GameObject54_24 *game_character = character->p24;
            i16 configured_sfx = game_character->sfx_die;
            i32 sfx;
            if (configured_sfx != -1) {
                sfx = configured_sfx;
            } else if (game_character->flags13c & 0x800) {
                sfx = GameAudio->sfx_ids[32];
            } else if (character->model_flags & 0x2000) {
                sfx = GameAudio->sfx_ids[32];
            } else if (character->model_flags & 0x4000000) {
                sfx = GameAudio->sfx_ids[33];
            } else if (character->model_flags & 0x10) {
                sfx = GameAudio->sfx_ids[34];
            } else {
                if ((character->model_flags & 0x40000000) || (game_character->flags14c & 4)) {
                    goto extra;
                }
                if (object->flags1414 & 0x1000) {
                    sfx = GameAudio->sfx_ids[35];
                } else {
                    sfx = GameAudio->sfx_ids[36];
                }
            }
            if (sfx != -1) {
                PlaySfxById(sfx, &object->v80);
            }
        extra:
            if (ExtraDieSfxFn != 0) {
                ExtraDieSfxFn(object_);
            }
        }
    }

    // from lb1 gameapi/unk_0059f120.cpp
    extern "C" void PlayHurtSfx(struct gameobject_s *object_) {
        GameObject_s *object = (GameObject_s *)object_;
        if ((object->flags1fc & 0x80) || (object->flags140c & 0x20000000) || object->b254) {
            Unk_GameObject54 *character = object->p54;
            Unk_GameObject54_24 *game_character = character->p24;
            i16 configured_sfx = game_character->sfx_hurt;
            i32 sfx;
            if (configured_sfx != -1) {
                sfx = configured_sfx;
            } else {
                if ((character->model_flags & 0x44002010) || (game_character->flags14c & 4)) {
                    goto extra;
                }
                if (object->flags1414 & 0x1000) {
                    sfx = GameAudio->sfx_ids[30];
                } else {
                    sfx = GameAudio->sfx_ids[31];
                }
            }
            if (sfx != -1) {
                PlaySfxById(sfx, &object->v80);
            }
        extra:
            if (ExtraHurtSfxFn != 0) {
                ExtraHurtSfxFn(object_);
            }
        }
    }

    // from lb1 gameapi/unk_0059f120.cpp
    extern "C" void PlayGruntSfx(struct gameobject_s *object_) {
        GameObject_s *object = (GameObject_s *)object_;
        if ((object->flags1fc & 0x80) || (object->flags140c & 0x20000000) || object->b254) {
            Unk_GameObject54 *character = object->p54;
            Unk_GameObject54_24 *game_character = character->p24;
            i16 configured_sfx = game_character->sfx_grunt;
            i32 sfx;
            if (configured_sfx != -1) {
                sfx = configured_sfx;
            } else {
                if ((character->model_flags & 0x44002010) || (game_character->flags14c & 4)) {
                    return;
                }
                if (object->flags1414 & 0x1000) {
                    sfx = GameAudio->sfx_ids[28];
                } else {
                    sfx = GameAudio->sfx_ids[29];
                }
            }
            if (sfx != -1) {
                PlaySfxById(sfx, &object->v80);
            }
        }
    }

    extern i32 g_unk00933c2c;
    u32 AnimFlags(void *animset, i32 animation);

    void FUN_00595c80(GameObject_s *object) {
        if (g_unk00933c2c != -1 && object->b9c5 == g_unk00933c2c && (AnimFlags(object->p50, object->s9ba) & 0x1000000)) {
            PlaySfxById(GameAudio->sfx_ids[93], &object->v80);
        } else if (object->p54->p24->s160 != -1) {
            PlaySfxById(object->p54->p24->s160, &object->v80);
        } else {
            PlaySfxById(GameAudio->sfx_ids[90], &object->v80);
        }
    }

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
