// legogame/unk_00464ae0.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

extern GameObject_s *player;
extern GameObject_s *player2;

static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;

typedef struct zipup_s ZIPUP;

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

i32 Action_ReleaseLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            }
        }
        if (obj != 0) {
            *(void **)(obj->process290 + 0xa8) = 0;
        }
    }
    return 1;
}

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);

struct AISysPathSys_s {
    u8 pad0[8];
    AIPATH_s *active_path; // 0x08
};

struct AssignLocatorAISys_s {
    u8 pad0[0x21c];
    AISysPathSys_s *path_sys; // 0x21c
    u8 pad220[0x234 - 0x220];
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
};

// from lb1 legogame/aiactions_unk.cpp
i32 Action_AssignLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 assignment = -1;
    GameObject_s *obj = 0;
    AILOCATOR_s *locator = 0;
    AILOCATORSET_s *locator_set = 0;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->pd0) {
            obj = packet->pd0->obj;
            assignment = obj->b259;
        }
        for (i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "locator=mylocator") == 0) {
                if (obj) {
                    locator = *(AILOCATOR_s **)(obj->process290 + 0xa8);
                }
            } else if ((s = NuStrIStr(args[i], "locator"))) {
                s = s + NuStrLen("locator") + 1;
                locator = AIPathFindLocator(sys, s);
            } else if ((s = NuStrIStr(args[i], "character"))) {
                s = s + NuStrLen("character") + 1;
                obj = GetNamedGameObjectInl(sys, s);
                assignment = obj->b259;
            } else if ((s = NuStrIStr(args[i], "set"))) {
                s = s + NuStrLen("set") + 1;
                locator_set = AIPathFindLocatorSet(sys, s);
            } else if (NuStrICmp(args[i], "reserve") == 0) {
                assignment = 0x80;
            }
        }
        if (locator_set && locator) {
            i32 count = locator_set->locator_count;
            for (i = 0; i < count; i++) {
                if (&((AssignLocatorAISys_s *)sys)->locators[locator_set->locator_entries[i]] == locator) {
                    break;
                }
            }
            locator_set->assigned[i] = assignment;
        }
    }
    return 1;
}

void AILocatorSet_CheckLocatorsStillAssigned(AISYS_s *obj, AILOCATORSET_s *arg);

// from lb1 batman/aiactions_unk.cpp
static void GizActionNextLocator(GameObject_s *object, AISYS_s *sys, AILOCATORSET_s *set, i32 looping, i32 finish_at_end,
                                 i32 ignore_assigned) {
    i32 passed_start = 0;
    i32 current;
    i32 direction;
    i32 candidate;
    AILOCATOR_s *locator;
    if (set == NULL || set->locator_count <= 1 || object == NULL) {
        return;
    }
    if (ignore_assigned != 0) {
        AILocatorSet_CheckLocatorsStillAssigned(sys, set);
    }
    locator = (*(struct AISCRIPTPROCESS_s *)((u8 *)((struct AIPACKET_s *)object->p4) + 0x0)).unknown_a4;
    direction = (object->flags1fc & 0x100000) == 0 ? 1 : -1;
    current = set->locator_count;
    if (locator != NULL) {
        i32 index;
        for (index = 0; index < set->locator_count; ++index) {
            if (&(*(struct AILOCATOR_s **)((u8 *)sys + 0x234))[set->locator_entries[index]] == locator) {
                set->assigned[index] = 0xff;
                current = index;
                break;
            }
        }
    }
    if (current == set->locator_count) {
        current = qrand() / (0xffff / set->locator_count + 1);
    }
    candidate = current;
    for (;;) {
        i32 count = set->locator_count;
        candidate += direction;
        if (candidate >= count) {
            if (finish_at_end != 0) {
                (*(struct AISCRIPTPROCESS_s *)((u8 *)((struct AIPACKET_s *)object->p4) + 0x0)).unknown_a4 = NULL;
                return;
            }
            if (looping != 0) {
                candidate = 0;
            } else {
                direction = -1;
                object->flags1fc |= 0x100000;
                candidate = count - 2;
            }
        } else if (candidate < 0) {
            if (looping != 0) {
                candidate = count - 1;
            } else {
                object->flags1fc &= ~0x100000;
                candidate = 1;
                direction = 1;
            }
        }
        if (candidate == current) {
            if (looping != 0 || ++passed_start > 1) {
                break;
            }
        } else if (ignore_assigned == 0 || set->assigned[candidate] == 0xff) {
            break;
        }
    }
    (*(struct AISCRIPTPROCESS_s *)((u8 *)((struct AIPACKET_s *)object->p4) + 0x0)).unknown_a4 =
        &(*(struct AILOCATOR_s **)((u8 *)sys + 0x234))[set->locator_entries[candidate]];
    set->assigned[candidate] = object->b259;
}

void AILocatorSet_AssignRandomLocator(AISYS_s *sys, AILOCATORSET_s *set, GameObject_s *target, f32 max_range, nuvec_s *reference_position,
                                      f32 off_screen_radius, i32 ignore_assigned);
void AILocatorSet_AssignFurthestLocator(AISYS_s *sys, AILOCATORSET_s *set, GameObject_s *target, f32 max_range, nuvec_s *reference_position,
                                        nuvec_s *second_position, f32 off_screen_radius, i32 ignore_assigned);
void AILocatorSet_AssignNearestLocator(AISYS_s *sys, AILOCATORSET_s *set, GameObject_s *target, f32 max_range, nuvec_s *reference_position,
                                       nuvec_s *second_position, f32 off_screen_radius, i32 ignore_assigned);

// from lb1 batman/aiactions_unk.cpp
i32 Action_GetLocatorFromSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 unused6) {
    Unk_AIPacketObj *named;
    AILOCATORSET_s *locator_set;
    i32 ignore_assigned;
    i32 next;
    char *set_name;
    i32 use_player;
    i32 use_opponent;
    i32 use_second_player;
    i32 first;
    i32 looping;
    i32 finish_at_end;
    i32 random;
    i32 furthest;
    f32 max_range;
    f32 off_screen_radius;
    i32 index;
    GameObject_s *target;
    nuvec_s *reference_position;
    nuvec_s *second_position;
    GameObject_s *object;
    max_range = 0.0f;
    off_screen_radius = 0.0f;
    object = NULL;
    random = 0;
    next = 0;
    use_player = 0;
    use_opponent = 0;
    furthest = 0;
    use_second_player = 0;
    looping = 0;
    finish_at_end = 0;
    ignore_assigned = -1;
    first = 0;
    set_name = NULL;
    second_position = NULL;
    if (first_time == 0) {
        return 1;
    }

    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        object = packet->pd0->obj;
    }
    locator_set = process->unknown_a8;

    for (index = 0; index < param_count; ++index) {
        WORLDINFO_s *value = (WORLDINFO_s *)NuStrIStr(params[index], "character=");
        if (value != NULL) {
            object = GetNamedAPIObjectFn != NULL && (named = GetNamedAPIObjectFn(sys, (char *)value + 10)) != NULL ? named->obj : NULL;
            continue;
        }
        value = (WORLDINFO_s *)NuStrIStr(params[index], "max_range=");
        if (value != NULL) {
            max_range = AIParamToFloat(process, (char *)value + 10);
            continue;
        }
        value = (WORLDINFO_s *)NuStrIStr(params[index], "max_player_range=");
        if (value != NULL) {
            max_range = AIParamToFloat(process, (char *)value + 17);
            use_player = 1;
            continue;
        }
        value = (WORLDINFO_s *)NuStrIStr(params[index], "max_opponent_range=");
        if (value != NULL) {
            max_range = AIParamToFloat(process, (char *)value + 19);
            use_opponent = 1;
            continue;
        }
        value = (WORLDINFO_s *)NuStrIStr(params[index], "off_screen_radius=");
        if (value != NULL) {
            off_screen_radius = AIParamToFloat(process, (char *)value + 18);
            continue;
        }
        value = (WORLDINFO_s *)NuStrIStr(params[index], "name=");
        if (value != NULL) {
            set_name = (char *)value + 5;
            continue;
        }

        if (NuStrICmp(params[index], "random") == 0) {
            random = 1;
        } else if (NuStrICmp(params[index], "next") == 0) {
            next = 1;
        } else if (NuStrICmp(params[index], "first") == 0) {
            first = 1;
        } else if (NuStrICmp(params[index], "looping") == 0) {
            looping = 1;
        } else if (NuStrICmp(params[index], "finish_at_end") == 0) {
            finish_at_end = 1;
        } else if (NuStrICmp(params[index], "ignore_assigned=TRUE") == 0) {
            ignore_assigned = 1;
        } else if (NuStrICmp(params[index], "ignore_assigned=FALSE") == 0) {
            ignore_assigned = 0;
        } else if (NuStrICmp(params[index], "furthest_from_opponent") == 0) {
            use_opponent = 1;
            furthest = 1;
        } else if (NuStrICmp(params[index], "furthest_from_either_player") == 0) {
            furthest = 1;
            use_player = use_second_player = 1;
        } else if (NuStrICmp(params[index], "nearest_either_player") == 0) {
            use_player = use_second_player = 1;
        }
    }

    if (ignore_assigned == -1) {
        if (next) {
            ignore_assigned = 0;
        } else {
            ignore_assigned = 1;
        }
    }
    if (object == NULL) {
        return 1;
    }
    if (set_name != NULL) {
        locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, set_name);
    }
    if (locator_set == NULL) {
        return 1;
    }

    target = object;
    if (use_player) {
        reference_position = &player->position;
    } else if (use_opponent && ((struct GameObject_s *)object->p374) != NULL) {
        reference_position = &((struct GameObject_s *)object->p374)->position;
    } else {
        reference_position = &target->position;
    }
    if (use_second_player && player2 != NULL) {
        second_position = &player2->position;
    }

    if (first) {
        if (locator_set->locator_count != 0) {
            (*(struct AISCRIPTPROCESS_s *)((u8 *)((struct AIPACKET_s *)object->p4) + 0x0)).unknown_a4 =
                &(*(struct AILOCATOR_s **)((u8 *)sys + 0x234))[locator_set->locator_entries[0]];
            locator_set->assigned[0] = target->b259;
        }
        return 1;
    }

    if (next) {
        GizActionNextLocator(object, sys, locator_set, looping, finish_at_end, ignore_assigned);
    } else {
        if (random) {
            AILocatorSet_AssignRandomLocator(sys, locator_set, target, max_range, reference_position, off_screen_radius, ignore_assigned);
        } else if (furthest) {
            AILocatorSet_AssignFurthestLocator(sys, locator_set, target, max_range, reference_position, second_position, off_screen_radius,
                                               ignore_assigned);
        } else {
            AILocatorSet_AssignNearestLocator(sys, locator_set, target, max_range, reference_position, second_position, off_screen_radius,
                                              ignore_assigned);
        }
    }
    return 1;
}

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
};

CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags);

struct Unk4653d0Locator {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x20 - 0x1c];
    AIPATHINFO_s path_info; // 0x20
};

extern "C" i32 AIMoveInstruction(AIPACKET_s *packet, nuvec_s *position, f32 height, AIPATHINFO_s *path_info, i32 mode, f32 param);
extern i16 g_unk00908850;
extern f32 g_unk00908388;
extern "C" i32 Action_EngageOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count,
                                     i32 first_time, f32 delta);

// from lb1 batman/aiactions_unk.cpp
i32 Action_ProbeDroid(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                      f32 delta) {
    GameObject_s *object;
    GameObject_s *bomb;
    GameObject_s *towing_player;
    nuvec_s difference;
    f32 distance;
    char *engage_params[3];
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    object = packet->pd0->obj;
    if (player->cable157c != NULL && player->cable157c->target != NULL && player->cable157c->target->type15b0 == g_unk00908850) {
        bomb = player->cable157c->target;
        towing_player = player;
    } else if (player2 != NULL && player2->cable157c != NULL && player2->cable157c->target != NULL &&
               player2->cable157c->target->type15b0 == g_unk00908850) {
        bomb = player2->cable157c->target;
        towing_player = player2;
    } else {
        bomb = NULL;
        towing_player = NULL;
    }
    if (bomb != NULL && towing_player != NULL) {
        if (object->cable157c != NULL && object->cable157c->target != bomb) {
            object->cable157c->source = NULL;
            object->cable157c = NULL;
        }
        if (object->cable157c == NULL) {
            distance = NuVecXZDistSqr(&object->v80, &bomb->v80, &difference);
            if (distance < g_unk00908388 * g_unk00908388 * 0.5) {
                object->cable157c = CreateCable(object, bomb, 1, 0);
            }
        }
        if (object->cable157c != NULL) {
            Unk4653d0Locator *locator = (Unk4653d0Locator *)object->ai_locator;
            if (locator != NULL) {
                AIMoveInstruction(packet, &locator->pos, 0.0f, &locator->path_info, 1, 0.0f);
            } else {
                AIPACKET_s *towing_packet = (AIPACKET_s *)&(*(u32 *)&towing_player->process290);
                AIMoveInstruction(packet, &towing_packet->last_path_position, towing_packet->mover_height, &towing_packet->path_info, 2,
                                  99.0f);
            }
        } else {
            AIPACKET_s *bomb_packet = (AIPACKET_s *)&(*(u32 *)&bomb->process290);
            AIMoveInstruction(packet, &bomb_packet->last_path_position, bomb_packet->mover_height, &bomb_packet->path_info, 1, 0.0f);
        }
    } else {
        if (object->cable157c != NULL) {
            object->cable157c->source = NULL;
            object->cable157c = NULL;
        }
        AIMoveInstruction(packet, NULL, 0.0f, NULL, 4, packet->movement_param);
    }
    engage_params[0] = "goalrange 10";
    engage_params[1] = "firerange 15";
    engage_params[2] = "fireinterval 1.5";
    Action_EngageOpponent(sys, processor, packet, engage_params, 3, first_time, delta);
    return 0;
}

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
