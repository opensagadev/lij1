// legoapi/pulses.cpp: ported from saga-pc (tools/mapping/port.py).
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
