// gameapi/traffic_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

#include "lb1/nu2api/nu3d/nuhspecial.h"

i32 NuFParGetWord(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct TRAFFICANIM_s {
    nuhspecial_s special; // 0x00
    void *animation;      // 0x0c
    f32 lifetime;         // 0x10
    f32 tfactor;          // 0x14
    f32 frame_interval;   // 0x18
    f32 rand_interval;    // 0x1c
    u8 pad20[0x24 - 0x20];
    f32 y_offset;             // 0x24
    i8 vehicle_indices[0x10]; // 0x28
    u8 pad38[0x138 - 0x38];
    i8 vehicle_count; // 0x138
    u8 pad139[0x13c - 0x139];
    f32 spawn_timer; // 0x13c
};

struct NULISTHDR {
    void *head;
    void *tail;
};

struct TrafficLink {
    i32 f0;
    i32 f4;
    TRAFFICANIM_s *anim;
    f32 time;
    u8 index;
};

struct TRAFFICANIMSYS_s {
    TRAFFICANIM_s animations[64]; // 0x0000
    nuhspecial_s vehicles[0x10];  // 0x5000
    TrafficLink instances[500];   // 0x50c0
    NULISTHDR free_instances;     // 0x77d0
    NULISTHDR active_instances;   // 0x77d8
    i8 animation_count;           // 0x77e0
    i8 vehicle_count;             // 0x77e1
};

struct TRAFFICWORLD_s {
    u8 pad0[0x140];
    nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOINDY 0x00ad27d0
static TRAFFICANIMSYS_s *parse_trafficanimsys;
// GLOBAL: LEGOINDY 0x00ad27d4
static TRAFFICANIM_s *parse_trafficanim;
// GLOBAL: LEGOINDY 0x00ad27d8
static TRAFFICANIM_s reference_trafficanim;
// GLOBAL: LEGOINDY 0x00ad2918
extern TRAFFICWORLD_s *parse_worldinfo;

// FUNCTION: LEGOINDY 0x0062cf10
void TrafficAnim_yoffset(NUFPAR *parser) {
    if (parse_trafficanim != 0) {
        parse_trafficanim->y_offset = NuFParGetFloat(parser);
    }
}

struct TRAFFICINSTANIM_s {
    u8 pad0[0x40];
    f32 tfactor; // 0x40
    u8 pad44[0x5c - 0x44];
    u16 anim_ix; // 0x5c
};

struct TRAFFICSCENE_s {
    u8 pad0[0x54];
    void **instance_animation_data; // 0x54
};
struct nuinstanim_s;
struct nuhspecial_s;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

i32 NuFParPushCom(NUFPAR *parser, void *commands);

i32 NuFParInterpretWord(NUFPAR *parser);

void NuFParPopCom(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x009395e8
extern u8 TrafficAnim_ConfigKeywords[];

// The parse globals are file statics (Mac: local bss); as externs the count
// byte was compared in memory and reloaded.
// FUNCTION: LEGOINDY 0x0062cf30
void Traffic_animobj(NUFPAR *parser) {
    if (NuFParGetWord(parser) == 0) {
        return;
    }
    nuhspecial_s special;
    if (NuSpecialFind(parse_worldinfo->current_gscn, &special, parser->word_buf, 1) == 0) {
        return;
    }
    TRAFFICINSTANIM_s *instance_animation = (TRAFFICINSTANIM_s *)NuSpecialGetInstAnim(&special);
    if (!(instance_animation == 0 || parse_trafficanimsys->animation_count >= 64)) {
        TRAFFICANIM_s *animation = &parse_trafficanimsys->animations[parse_trafficanimsys->animation_count++];
        *animation = reference_trafficanim;
        animation->special = special;
        animation->tfactor = instance_animation->tfactor;
        animation->animation = ((TRAFFICSCENE_s *)animation->special.scene)->instance_animation_data[instance_animation->anim_ix];
        parse_trafficanim = animation;
        NuFParPushCom(parser, TrafficAnim_ConfigKeywords);
        while (NuFParGetWord(parser) != 0) {
            NuFParInterpretWord(parser);
        }
        NuFParPopCom(parser);
    }
}

// FUNCTION: LEGOINDY 0x0062d040
void Traffic_frame_interval(NUFPAR *parser) {
    reference_trafficanim.frame_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0062d060
void Traffic_rand_interval(NUFPAR *parser) {
    reference_trafficanim.rand_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0062d080
void Traffic_tfactor(NUFPAR *parser) {
    reference_trafficanim.tfactor = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0062d0a0
i32 TrafficFindVehicleUnk0062d0a0(char *name) {
    i32 i;
    if (name != 0 && parse_worldinfo != 0 && parse_trafficanimsys != 0) {
        for (i = 0; i < parse_trafficanimsys->vehicle_count; i++) {
            if (NuStrICmp(name, NuSpecialGetName(&parse_trafficanimsys->vehicles[i])) == 0) {
                return i;
            }
        }
        if (parse_trafficanimsys->vehicle_count < 0x10) {
            if (NuSpecialFind(parse_worldinfo->current_gscn, &parse_trafficanimsys->vehicles[parse_trafficanimsys->vehicle_count], name,
                              1) != 0) {
                TRAFFICANIMSYS_s *sys = parse_trafficanimsys;
                sys->vehicle_count++;
                return sys->vehicle_count - 1;
            }
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0062d170
void Traffic_vehicle(NUFPAR *parser) {
    if (NuFParGetWord(parser) && parse_trafficanimsys != 0 && reference_trafficanim.vehicle_count < 0x10) {
        i32 index = TrafficFindVehicleUnk0062d0a0(parser->word_buf);
        if (index >= 0) {
            reference_trafficanim.vehicle_indices[reference_trafficanim.vehicle_count++] = index;
        }
    }
}

struct TWorldView {
    char pad0[0x104];
    VARIPTR giz_buffer; // 0x104
    VARIPTR buffer_end; // 0x108
    char pad10c[0x140 - 0x10c];
    nugscn_s *current_gscn; // 0x140
    char pad144[0x52f0 - 0x144];
    TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
};

struct TMtx {
    f32 m[4][4];
};

TrafficLink *NuListGetHead(NULISTHDR *list);

TrafficLink *NuListGetNext(NULISTHDR *list, TrafficLink *node);

void NuListRemove(NULISTHDR *list, TrafficLink *node);

void NuListAppend(NULISTHDR *list, TrafficLink *node);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x0062d450
static TrafficLink *TrafficAnimSys_Spawn(TRAFFICANIMSYS_s *system, TRAFFICANIM_s *animation, i32 vehicle_index, f32 frame) {
    TrafficLink *instance = NULL;
    if (system != NULL && animation != NULL && animation->vehicle_count != 0) {
        instance = NuListGetHead(&system->free_instances);
        if (instance != NULL) {
            NuListRemove(&system->free_instances, instance);
            NuListAppend(&system->active_instances, instance);
            instance->time = frame;
            if (vehicle_index < 0 || vehicle_index >= 0x10) {
                vehicle_index = qrand() / (0xffff / animation->vehicle_count + 1);
            }
            instance->anim = animation;
            instance->index = vehicle_index;
        }
    }
    return instance;
}

// FUNCTION: LEGOINDY 0x0062d530
void TrafficAnimSys_Reset(char *sys) {
    i32 i;
    TRAFFICANIM_s *animation;
    i32 animation_index;
    NULISTHDR *free_list;
    NULISTHDR *active_list;
    TRAFFICANIMSYS_s *system = (TRAFFICANIMSYS_s *)sys;
    if (system == NULL) {
        return;
    }
    free_list = &system->free_instances;
    memset(free_list, 0, sizeof(*free_list));
    active_list = &system->active_instances;
    memset(active_list, 0, sizeof(*active_list));
    memset(system->instances, 0, sizeof(system->instances));

    for (i = 0; i < 500; ++i) {
        NuListAppend(free_list, &system->instances[i]);
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        f32 frame = 0.0f;
        while (frame < animation->lifetime) {
            if (TrafficAnimSys_Spawn(system, animation, -1, frame) == NULL) {
                break;
            }
            frame += animation->frame_interval - animation->rand_interval + animation->rand_interval * 2.0f * NuRandFloat();
        }

        animation->spawn_timer = animation->frame_interval - animation->rand_interval + animation->rand_interval * 2.0f * NuRandFloat();
    }
}

// FUNCTION: LEGOINDY 0x0062d4f0
static TrafficLink *TrafficAnimSys_Free(TRAFFICANIMSYS_s *system, TrafficLink *instance) {
    if (system != NULL && instance != NULL) {
        NuListRemove(&system->active_instances, instance);
        instance->f0 = 0;
        NuListAppend(&system->free_instances, instance);
    }
    return instance;
}

// FUNCTION: LEGOINDY 0x0062d6a0
void TrafficAnimSys_Update(TRAFFICANIMSYS_s *system) {
    TrafficLink *instance;
    TRAFFICANIM_s *animation;
    i32 animation_index;
    if (system == NULL) {
        return;
    }

    instance = NuListGetHead(&system->active_instances);
    while (instance != NULL) {
        TrafficLink *next = NuListGetNext(&system->active_instances, instance);
        TRAFFICANIM_s *animation = instance->anim;
        instance->time += animation->tfactor * FRAMETIME * 60.0f;
        if (instance->time > animation->lifetime) {
            TrafficAnimSys_Free(system, instance);
        }
        instance = next;
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        animation->spawn_timer -= animation->tfactor * FRAMETIME * 60.0f;
        if (animation->spawn_timer <= 0.0f) {
            TrafficAnimSys_Spawn(system, animation, -1, 0.0f);

            animation->spawn_timer = animation->frame_interval - animation->rand_interval + animation->rand_interval * 2.0f * NuRandFloat();
        }
    }
}

struct TrafficGScene {
    u8 pad0[0x74];
    i32 num_rooms; // 0x74
};

struct TrafficRoomWorld {
    u8 pad0[0x140];
    TrafficGScene *current_gscn; // 0x140
    u8 pad144[0x2ad8 - 0x144];
    u8 *rooms_visible; // 0x2ad8
};

struct TrafficDrawAnim {
    nuhspecial_s special; // 0x00
    u8 padc[0x20 - 0xc];
    f32 room_frame_interval; // 0x20
    f32 y_offset;            // 0x24
    u8 pad28[0x38 - 0x28];
    u8 rooms[0x101]; // 0x38
    u8 disabled;     // 0x139
};

struct TrafficDrawLink {
    i32 f0;
    i32 f4;
    TrafficDrawAnim *anim;
    f32 frame;
    i8 vehicle_index;
};
