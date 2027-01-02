// legoapi/pulses.cpp: ported from saga-pc.
#include <new>
#include "legoapi/items/fx/pulses.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct PULSE {    // size 0x34
    nuhspecial_s special; // 0x00
    f32 on_time;          // 0x0c
    f32 off_time;         // 0x10
    f32 timer;            // 0x14
    f32 start_wait;       // 0x18
    u16 active;           // 0x1c
    u16 disabled;         // 0x1e
    char gizmo_name[16];  // 0x20
    void *gizmo;          // 0x30
} PULSE;

struct level_sfx_pulse_prefix_s {    // size 0x20
    PULSE *pulses;                   // 0x00
    u16 pulse_count;                 // 0x04
    i16 sfx_turn_on;                 // 0x06
    i16 sfx_turn_off;                // 0x08
    i16 sfx_on_loop;                 // 0x0a
    i16 sfx_off_loop;                // 0x0c
    i16 sfx_hit_player;              // 0x0e
    f32 collide_radius;              // 0x10
    f32 hit_direction_line;          // 0x14
    f32 hit_direction_radius_origin; // 0x18
    i16 debris_hit_player;           // 0x1c
    u8 radial_hit_direction;         // 0x1e
    u8 unknown_1f;                   // 0x1f
};

void Pulses_Configure(WORLDINFO *world, char *config) {
    NUFPAR *parser;
    LEVEL_SFX_PULSE pulse_sys;
    PULSE *pulse;
    i32 done;
    world->pulses_sys = NULL;
    if (world->current_gscn == NULL) {
        return;
    }

    parser = NuFParCreateMem("pulses", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->giz_buffer.addr = (world->giz_buffer.addr + 3U) & ~3U;
    memset(&pulse_sys, 0, sizeof(pulse_sys));

    pulse_sys.pulses = (PULSE *)world->giz_buffer.addr;
    pulse_sys.sfx_turn_on = -1;
    pulse_sys.sfx_turn_off = -1;
    pulse_sys.sfx_on_loop = -1;
    pulse_sys.sfx_off_loop = -1;
    pulse_sys.sfx_hit_player = -1;
    pulse_sys.collide_radius = 1.0f;
    pulse_sys.radial_hit_direction = 1;
    pulse_sys.debris_hit_player = -1;
    pulse = pulse_sys.pulses;

    done = 0;
    while (!done && NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buffer_ptr, "pulses_start") == 0) {
            while (!done && NuFParGetLine(parser) != 0) {
                memset(pulse, 0, sizeof(*pulse));
                if (NuFParGetWord(parser) == 0) {
                    continue;
                }

                if (NuStrICmp(parser->word_buffer_ptr, "pulses_end") == 0) {
                    done = 1;
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_onloop") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.sfx_on_loop = (i16)GetSfxId(parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_offloop") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.sfx_off_loop = (i16)GetSfxId(parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_turnon") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.sfx_turn_on = (i16)GetSfxId(parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_turnoff") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.sfx_turn_off = (i16)GetSfxId(parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_hitplayer") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.sfx_hit_player = (i16)GetSfxId(parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "collide_radius") == 0) {
                    pulse_sys.collide_radius = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "hit_direction_line") == 0) {
                    pulse_sys.hit_direction_line = NuFParGetFloat(parser);
                    pulse_sys.hit_direction_radius_origin = NuFParGetFloat(parser);
                    pulse_sys.radial_hit_direction = 0;
                } else if (NuStrICmp(parser->word_buffer_ptr, "hit_direction_radius_origin") == 0) {
                    pulse_sys.hit_direction_line = NuFParGetFloat(parser);
                    pulse_sys.hit_direction_radius_origin = NuFParGetFloat(parser);
                    pulse_sys.radial_hit_direction = 1;
                } else if (NuStrICmp(parser->word_buffer_ptr, "debris_hitplayer") == 0 && NuFParGetWord(parser) != 0) {
                    pulse_sys.debris_hit_player = (i16)FindGameDebris(world->game_debris_sys, parser->word_buffer_ptr);
                } else if (NuStrICmp(parser->word_buffer_ptr, "pulse") == 0 && NuFParGetWord(parser) != 0 &&
                           NuSpecialFind(world->current_gscn, &pulse->special, parser->word_buffer_ptr, 1) != 0) {
                    while (NuFParGetWord(parser) != 0) {
                        if (NuStrICmp(parser->word_buffer_ptr, "gizmo") == 0) {
                            if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < (i32)sizeof(pulse->gizmo_name)) {
                                NuStrCpy(pulse->gizmo_name, parser->word_buffer_ptr);
                            }
                        } else if (NuStrICmp(parser->word_buffer_ptr, "on_time") == 0) {
                            pulse->on_time = NuFParGetFloat(parser);
                        } else if (NuStrICmp(parser->word_buffer_ptr, "off_time") == 0) {
                            pulse->off_time = NuFParGetFloat(parser);
                        } else if (NuStrICmp(parser->word_buffer_ptr, "start_wait") == 0) {
                            pulse->start_wait = NuFParGetFloat(parser);
                        }
                    }

                    if (NuSpecialExistsFn(&pulse->special) != 0) {
                        if (pulse->on_time < 0.1f) {
                            pulse->on_time = 0.1f;
                        }
                        if (pulse->off_time < 0.1f) {
                            pulse->off_time = 0.1f;
                        }
                        if (pulse->start_wait < 0.0f) {
                            pulse->start_wait = 0.0f;
                        }
                        if (pulse_sys.collide_radius < 0.1f) {
                            pulse_sys.collide_radius = 0.1f;
                        }
                        ++pulse_sys.pulse_count;
                        ++pulse;
                    }
                }
            }
        }
    }

    NuFParDestroy(parser);
    if (pulse_sys.pulse_count <= 0) {
        return;
    }

    world->giz_buffer.addr = (u32)pulse;
    world->pulses_sys = (LEVEL_SFX_PULSE *)world->giz_buffer.addr;
    *world->pulses_sys = pulse_sys;
    world->giz_buffer.addr = (world->giz_buffer.addr + sizeof(LEVEL_SFX_PULSE) + 3U) & ~3U;
}

void Pulses_Reset(LEVEL_SFX_PULSE *system) {
    i32 i;
    if (system == NULL) {
        return;
    }
    for (i = 0; i < system->pulse_count; ++i) {
        NuSpecialSetVisibility(&system->pulses[i].special, 0);
        system->pulses[i].disabled = 0;
        system->pulses[i].active = 0;
        system->pulses[i].timer = system->pulses[i].start_wait;
        if (system->pulses[i].gizmo_name[0] != '\0') {
            system->pulses[i].gizmo = GizmoFindByName(WorldInfo_CurrentlyActive()->gizmo_sys, -1, system->pulses[i].gizmo_name);
        }
    }
}

struct PulseDebrisEntry {
    i32 effect;
    char pad4[0x14 - 4];
};

struct PulseDebrisSys {
    char pad0[8];
    PulseDebrisEntry *entries; // 0x08
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct PulseWorld {
    u8 gap0[0x104 - 0x0];
    u32 giz_buffer_addr;
    u8 gap108[0x138 - 0x108];
    PulseDebrisSys *game_debris_sys;
    u8 gap13c[0x140 - 0x13c];
    nugscn_s *current_gscn;
    u8 gap144[0x2ad8 - 0x144];
    GIZMOSYS *gizmo_sys;
    u8 pad2adc[0x5154 - 0x2adc];
    LEVEL_SFX_PULSE *pulses_sys;
};

extern "C" f32 FRAMETIME;
extern "C" i32 netclient;

struct GameObject_s {
    u8 pad0[0x5c - 0x0];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    u8 pad8c[0x1fc - 0x8c];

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

    u8 pad200[0x257 - 0x200];
    char b257; // 0x257
    u8 pad258[0x9c5 - 0x258];
    char b9db; // 0x9c5
    u8 pad9c6[0x128c - 0x9c6];
    u32 : 18;
    u32 take_hit_type : 3; // 0x128c bits 18-20
    u32 : 11;
    u8 pad1290[0x1374 - 0x1290];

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
    }; // 0x1374

    u8 pad1378[0x1498 - 0x1378];
    f32 f1498; // 0x1498
    u8 pad149c[0x14b0 - 0x149c];
    f32 flicker_time; // 0x14b0
    u8 pad14b4[0x1534 - 0x14b4];
    u8 pad1538[0x15b0 - 0x1538];
};

extern "C" GameObject_s *Player[8];
extern i32 g_unk00933c08;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, int damage, int a, int b, int c);
void KillRumble(GameObject_s *object);
extern "C" void TakeHitRumble(GameObject_s *object, f32 strength);

// from lb1 gameapi/unk_006573a0.cpp
void Pulses_Update(LEVEL_SFX_PULSE *system) {
    PulseWorld *world;
    nuvec_s hit_direction;
    i32 i;
    i32 handle;
    if (system == NULL) {
        return;
    }
    world = (PulseWorld *)WorldInfo_CurrentlyActive();
    if (system->pulse_count == 0) {
        return;
    }
    hit_direction.x = system->hit_direction_line;
    hit_direction.y = 0.0f;
    hit_direction.z = system->hit_direction_radius_origin;
    NuVecRotateY(&hit_direction, &hit_direction, 0x4000);
    for (i = 0; i < system->pulse_count; ++i) {
        nuvec_s *position;
        nuvec_s direction;
        f32 collide_radius;
        i32 player_index;
        if (system->pulses[i].gizmo != NULL) {
            i32 visible = GizmoGetVisibility(world->gizmo_sys, (GIZMO *)system->pulses[i].gizmo);
            if (visible == 0) {
                system->pulses[i].disabled = 1;
                NuSpecialSetVisibility(&system->pulses[i].special, 0);
            }
        }
        if (system->pulses[i].disabled != 0) {
            continue;
        }
        position = NuSpecialGetDrawPos(&system->pulses[i].special);
        system->pulses[i].timer -= FRAMETIME;
        if (system->pulses[i].timer <= 0.0f && netclient == 0) {
            if (system->pulses[i].active != 0) {
                system->pulses[i].active = 0;
                system->pulses[i].timer = system->pulses[i].off_time;
                GameAudio_PlaySfxById(system->sfx_turn_off, position, 0, 0);
            } else {
                system->pulses[i].active = 1;
                system->pulses[i].timer = system->pulses[i].on_time;
                GameAudio_PlaySfxById(system->sfx_turn_on, position, 0, 0);
            }
            NuSpecialSetVisibility(&system->pulses[i].special, system->pulses[i].active);
            if (system->pulses[i].active != 0) {
                GameAudio_PlaySfxById(system->sfx_on_loop, position, 0, 0);
            } else {
                GameAudio_PlaySfxById(system->sfx_off_loop, position, 0, 0);
            }
        }
        if (system->pulses[i].active == 0) {
            continue;
        }
        collide_radius = system->collide_radius;
        if (system->radial_hit_direction == 0) {
            direction.x = hit_direction.x;
            direction.y = 0.0f;
            direction.z = hit_direction.z;
        } else {
            direction.x = position->x - hit_direction.x;
            direction.y = 0.0f;
            direction.z = position->z - hit_direction.z;
            NuVecNorm(&direction, &direction);
        }
        for (player_index = 0; player_index < 2; ++player_index) {
            GameObject_s *player = (GameObject_s *)Player[player_index];
            nuvec_s offset;
            f32 distance;
            if (player == NULL || (player->flags1fc & 0x80) == 0 || player->b257 != 0 ||
                (g_unk00933c08 != -1 && player->b9db == g_unk00933c08) || !(player->flicker_time <= 0.0f) || player->f1498 > 0.0f ||
                player->invulnerable) {
                continue;
            }
            NuVecSub(&offset, &player->v80, position);
            distance = direction.x * offset.x + direction.z * offset.z;
            if (system->radial_hit_direction == 1) {
                if (distance < 0.0f) {
                    continue;
                }
                NuVecRotateY(&offset, &offset, 0x4000);
                distance = direction.x * offset.x + direction.z * offset.z;
            }
            f32 positive = NuFabs(distance);
            if (!(positive < collide_radius)) {
                continue;
            }
            if (system->radial_hit_direction == 0) {
                f32 side = offset.x * system->hit_direction_line + offset.z * system->hit_direction_radius_origin;
                if (side < 0.0f) {
                    continue;
                }
            }
            GameAudio_PlaySfxById(system->sfx_hit_player, &player->v80, 0, 0);
            if (ObjHitObj(NULL, (GameObject_s *)player, 1, 0, 0, 1) == 2) {
                KillRumble((GameObject_s *)player);
                continue;
            }
            TakeHitRumble((GameObject_s *)player, 0.7f);
            player->take_hit_type = distance < 0.0f ? 3 : 4;
            player->velocity.x = 0.0f;
            player->velocity.z = 0.0f;
            handle = -1;
            AddFiniteShotDebrisEffect(&handle, world->game_debris_sys->entries[system->debris_hit_player].effect, &player->v80, 1);
        }
    }
}
