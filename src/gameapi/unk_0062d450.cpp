// gameapi/unk_0062d450.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

#include "lb1/nu2api/nu3d/nuhspecial.h"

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
struct nuhspecial_s;

extern "C" TrafficLink *NuLinkedListGetHead(NULISTHDR *list);

extern "C" TrafficLink *NuLinkedListGetNext(NULISTHDR *list, TrafficLink *node);

extern "C" void NuLinkedListRemove(NULISTHDR *list, TrafficLink *node);

extern "C" void NuLinkedListAppend(NULISTHDR *list, TrafficLink *node);
extern "C" f32 FRAMETIME;

static TrafficLink *TrafficAnimSys_Spawn(TRAFFICANIMSYS_s *system, TRAFFICANIM_s *animation, i32 vehicle_index, f32 frame) {
    TrafficLink *instance = NULL;
    if (system != NULL && animation != NULL && animation->vehicle_count != 0) {
        instance = NuLinkedListGetHead(&system->free_instances);
        if (instance != NULL) {
            NuLinkedListRemove(&system->free_instances, instance);
            NuLinkedListAppend(&system->active_instances, instance);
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

static TrafficLink *TrafficAnimSys_Free(TRAFFICANIMSYS_s *system, TrafficLink *instance) {
    if (system != NULL && instance != NULL) {
        NuLinkedListRemove(&system->active_instances, instance);
        instance->f0 = 0;
        NuLinkedListAppend(&system->free_instances, instance);
    }
    return instance;
}

void Unk_InlineUser_0062d6a0(TRAFFICANIMSYS_s *system) {
    TrafficLink *instance;
    TRAFFICANIM_s *animation;
    i32 animation_index;
    if (system == NULL) {
        return;
    }

    instance = NuLinkedListGetHead(&system->active_instances);
    while (instance != NULL) {
        TrafficLink *next = NuLinkedListGetNext(&system->active_instances, instance);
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
