// legogame/traffic_0062d1c0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Vehicle models a traffic system and one animation can name (TRAFFICANIMSYS_s.vehicles, TRAFFICANIM_s.vehicle_indices). */
enum traffic_limits { TRAFFIC_MAX_VEHICLES = 16 };

static TRAFFICANIM_s reference_trafficanim = {0};
static TRAFFICANIM_s *parse_trafficanim = 0;
static TRAFFICANIMSYS_s *parse_trafficanimsys = 0;
static WORLDINFO *parse_worldinfo = 0;

static void Traffic_tfactor(NUFPAR *parser) {
    reference_trafficanim.tfactor = NuFParGetFloat(parser);
}

static void Traffic_rand_interval(NUFPAR *parser) {
    reference_trafficanim.random_interval = NuFParGetFloat(parser);
}

static void Traffic_frame_interval(NUFPAR *parser) {
    reference_trafficanim.frame_interval = NuFParGetFloat(parser);
}

static void TrafficAnim_yoffset(NUFPAR *parser) {
    if (parse_trafficanim != NULL) {
        parse_trafficanim->y_offset = NuFParGetFloat(parser);
    }
}

static i32 Traffic_FindVehicle(char *name) {
    i32 i;
    if (name != NULL && parse_worldinfo != NULL && parse_trafficanimsys != NULL) {
        for (i = 0; i < parse_trafficanimsys->vehicle_count; ++i) {
            if (NuStrICmp(name, NuSpecialGetName(&parse_trafficanimsys->vehicles[i])) == 0) {
                return i;
            }
        }
        if (parse_trafficanimsys->vehicle_count >= TRAFFIC_MAX_VEHICLES) {
            return -1;
        }
        if (NuSpecialFind(parse_worldinfo->current_gscn, &parse_trafficanimsys->vehicles[parse_trafficanimsys->vehicle_count], name, 1) !=
            0) {
            parse_trafficanimsys->vehicle_count++;
            return parse_trafficanimsys->vehicle_count - 1;
        }
    }
    return -1;
}

static void Traffic_vehicle(NUFPAR *parser) {
    i32 index;
    if (NuFParGetWord(parser) == 0 || parse_trafficanimsys == NULL || reference_trafficanim.vehicle_count >= TRAFFIC_MAX_VEHICLES) {
        return;
    }
    index = Traffic_FindVehicle(parser->word_buffer_ptr);
    if (index >= 0) {
        reference_trafficanim.vehicle_indices[reference_trafficanim.vehicle_count++] = (i8)index;
    }
}

static NUFPCOMJMP TrafficAnim_ConfigKeywords[] = {{"yoffset", TrafficAnim_yoffset}, {NULL, NULL}};

static void Traffic_animobj(NUFPAR *parser) {
    nuhspecial_s special;
    NUINSTANIM *instance;
    TRAFFICANIM_s *animation;
    if (NuFParGetWord(parser) == 0) {
        return;
    }
    if (NuSpecialFind(parse_worldinfo->current_gscn, &special, parser->word_buffer_ptr, 1) == 0) {
        return;
    }
    instance = (NUINSTANIM *)NuSpecialGetInstAnim(&special);
    if (instance == NULL || parse_trafficanimsys->animation_count >= 64) {
        return;
    }
    animation = &parse_trafficanimsys->animations[parse_trafficanimsys->animation_count++];
    *animation = reference_trafficanim;
    animation->special = special;
    animation->tfactor = instance->tfactor;
    animation->animation = animation->special.scene->instance_animation_data[instance->animation_index];
    parse_trafficanim = animation;
    NuFParPushCom(parser, TrafficAnim_ConfigKeywords);
    while (NuFParGetWord(parser) != 0) {
        NuFParInterpretWord(parser);
    }
    NuFParPopCom(parser);
}

static NUFPCOMJMP Traffic_ConfigKeywords[] = {{"animobj", Traffic_animobj},
                                              {"frame_interval", Traffic_frame_interval},
                                              {"rand_interval", Traffic_rand_interval},
                                              {"tfactor", Traffic_tfactor},
                                              {"vehicle", Traffic_vehicle},
                                              {NULL, NULL}};

void TrafficAnimSys_Configure(WORLDINFO *world, char *config) {
    NUFPAR *parser;
    VARIPTR old_buffer;
    VARIPTR old_end;
    i32 parsing;
    i32 i;
    i32 frame;
    TRAFFICANIM_s *animation;
    NUMTX matrix;
    i16 room;
    f32 end_frame;
    world->trafficanim_sys = NULL;
    if (world->current_gscn == NULL) {
        return;
    }
    parser = NuFParCreateMem("Traffic", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    old_buffer = world->giz_buffer;
    old_end = world->buffer_end;
    world->trafficanim_sys = (TRAFFICANIMSYS_s *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, sizeof(TRAFFICANIMSYS_s));
    if (world->trafficanim_sys == NULL) {
        return;
    }
    parse_worldinfo = world;
    parse_trafficanimsys = world->trafficanim_sys;
    memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
    NuFParPushCom(parser, Traffic_ConfigKeywords);
    parsing = 0;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        if (parsing) {
            if (NuStrICmp(parser->word_buffer_ptr, "traffic_end") == 0) {
                parsing = 0;
            } else {
                NuFParInterpretWord(parser);
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "traffic_start") == 0) {
            parsing = 1;
            memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
            reference_trafficanim.frame_interval = 15.0f;
            reference_trafficanim.random_interval = 5.0f;
            reference_trafficanim.tfactor = 1.0f;
        }
    }
    NuFParPopCom(parser);
    NuFParDestroy(parser);
    if (parse_trafficanimsys->animation_count != 0) {
        animation = parse_trafficanimsys->animations;
        for (i = 0; i < parse_trafficanimsys->animation_count; ++i, ++animation) {
            if (animation->animation == NULL) {
                continue;
            }
            end_frame = NuAnimEndFrameOld(animation->animation);
            animation->end_frame = end_frame;
            animation->room_frame_interval = (f32)(((f64)end_frame - 1.0) * (1.0 / 256.0));
            for (frame = 0; frame < 256; ++frame) {
                EvalAnim(&animation->special, (f32)((f32)frame * animation->room_frame_interval + 1.0), &matrix, 1);
                matrix.m31 += animation->y_offset;
                animation->rooms[frame] = -1;
                room = NuPortalWhichRoom(world->current_gscn, &matrix.translation);
                if (room >= 64) {
                    room = -1;
                }
                if (room >= 0) {
                    animation->rooms[frame] = (i8)room;
                }
            }
        }
    } else {
        world->giz_buffer = old_buffer;
        world->buffer_end = old_end;
        world->trafficanim_sys = NULL;
    }
    parse_trafficanimsys = NULL;
    parse_worldinfo = NULL;
}
