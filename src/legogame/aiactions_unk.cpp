// legogame/aiactions_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination, f32 stopping_distance, AIPATHINFO *path_info, i32 mode,
                                  f32 movement_parameter);

void Player_ClearContext(GameObject_s *obj, i32 mode);
// GLOBAL: LEGOINDY 0x009bbef0
extern u8 aicreature_sets_alive[16];

void AddMiscPickups(nuvec_s *pos, i32 player_id, i32 coins, i32 torpedoes, i32 a);

i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);

// Most actions inline this; some (Action_AddPartDebris) call the out-of-line
// GetNamedGameObject at 0x44c930 instead.
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

// Not paired with a LIJ1 address: the functions here need it.
static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

extern u8 (*g_unk00ad7848)(char *name);
extern i32 (*g_unk00ad7858)(i32 id);

// 0xa8-byte creature origins at AISYS_s +0x224 (GameObject_s::b3c8 indexes).

struct Unk_GameObject4 {
    u8 pad0[0x120];
    f32 radius; // 0x120, Action_BigJump jump_near_player
    u8 pad124[0x13a - 0x124];
    u16 route_mask; // 0x13a, bit per special route index
    u8 route;       // 0x13c, 0xff = none
};

struct APICHARDATA_s {
    u8 pad0[4];
    u32 model_flags; // 0x04, 0x200 = goody, 4 = baddy
    u8 pad8[0x24 - 8];
    Unk_GameObject54_24 *character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
    u8 pad34[0x48 - 0x34];
};

struct APICHARSYS_s {
    u8 pad0[0x1c];
    i16 *playermodelids;      // 0x1c
    APICHARDATA_s *char_data; // 0x20
};

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

int sprintf(char *buf, const char *fmt, ...);

i32 NuRand(void *seed);

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

// The game's own copy; the AI library's is in gameapi/ai/aisys/AIBugPit.cpp.
struct Object_450c60 {
    struct Player_450c60 *objptr;
    char pad4[0x5c - 4];
    nuvec_s position;
    char pad68[0x1b4 - 0x68];
    nuvec_s last_safe_position;
    char pad1c0[0xc];
    nuvec_s respawn_position;
};

struct Packet_450c60 {
    char pad0[0xd0];
    Object_450c60 *owner;
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x00450c60
extern "C" i32 Action_SetLastSafePathPos(AISYS_s *system, AISCRIPTPROCESS_s *processor, Packet_450c60 *packet, char **params,
                                         i32 param_count, i32 first_time, f32 elapsed) {
    i32 index;
    Object_450c60 *object;
    char *value;
    object = NULL;
    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL) {
            object = (Object_450c60 *)packet->owner;
        }
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "character");
            if (value != NULL) {
                if (GetNamedAPIObjectFn != NULL) {
                    object = (Object_450c60 *)GetNamedAPIObjectFn(system, value + 10);
                }
            } else {
                NuStrICmp("FALSE", params[index]);
            }
        }
        if (object != NULL) {
            object->respawn_position = object->position;
            object->last_safe_position = object->position;
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00451030
i32 Batman_Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                             f32 dt) {
    f32 best_dist = 1000000000.0f;
    char *name = NULL;
    i32 personal = 0;
    i32 indexed = 0;
    i32 nearest = 0;
    i32 random_count = 0;
    Unk_AIPacketObj *target = NULL;
    AILOCATOR_s *locator = NULL;
    AILOCATOR_s *best = NULL;
    char buf[64];
    nuvec_s d;
    if (!first_time) {
        return 1;
    }
    if (packet != NULL && packet->pd0 != NULL) {
        target = packet->pd0;
    }
    if (param_count == 0) {
        return 1;
    }
    for (i32 index = 0; index < param_count; index++) {
        char *value = NuStrIStr(params[index], "name=");
        if (value != NULL) {
            name = value + 5;
        } else if (NuStrICmp(params[index], "personal") == 0) {
            personal = 1;
        } else if (NuStrICmp(params[index], "indexed") == 0) {
            indexed = 1;
        } else if (NuStrICmp(params[index], "nearest") == 0) {
            nearest = 1;
        } else if ((value = NuStrIStr(params[index], "random=")) != NULL) {
            random_count = (i32)AIParamToFloat(process, value + 7);
        } else if ((value = NuStrIStr(params[index], "character=")) != NULL && GetNamedAPIObjectFn != NULL) {
            target = GetNamedAPIObjectFn(sys, value + 10);
        }
    }
    if (name != NULL) {
        if (nearest) {
            AILOCATOR_s *loc;
            i32 i = 0;
            do {
                sprintf(buf, "%s_%d", name, i++);
                loc = AIPathFindLocator(sys, buf);
                if (loc != NULL) {
                    f32 dist = NuVecDistSqr(&packet->pos14c, (nuvec_s *)((u8 *)loc + 0x10), &d);
                    if (dist < best_dist) {
                        best_dist = dist;
                        best = loc;
                    }
                }
            } while (loc != NULL);
            locator = best;
        } else if (packet != NULL) {
            if (indexed && packet->pd0->b24c != -1) {
                sprintf(buf, "%s_%d", name, (i8)packet->pd0->b24c);
            } else if (personal && packet->pd0->character != NULL) {
                sprintf(buf, "%s_%s", name, packet->pd0->character->file);
            } else if (random_count != 0) {
                sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
            } else {
                sprintf(buf, name);
            }
            locator = AIPathFindLocator(sys, buf);
        }
    }
    if (target != NULL) {
        ((AIPACKET_s *)target->ai)->locator = locator;
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

struct Unk_WorldApiObjSys {
    u8 pad0[8];
    unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
    u8 pad208[0x210 - 0x208];
    u32 flags210; // 0x210
};

i32 SuperCarry_Carrying(GameObject_s *object);
// GLOBAL: LEGOINDY 0x00aae210
extern GameObject_s *player;
// GLOBAL: LEGOINDY 0x00aae214
extern GameObject_s *player2;

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

i32 NuSpecialExistsFn(nuhspecial_s *special);

// Position on a sock (spline) as filled by SetSockPostion; same layout as the
// saga-pc SOCKPOSITION.
struct SnapSockPos_s {
    u8 unknown_00;
    i8 sock_index;           // 0x01
    i16 segment;             // 0x02
    f32 ratio;               // 0x04
    nuvec_s midpoint;        // 0x08
    nuvec_s camera_position; // 0x14
    u32 camera_rotation;     // 0x20
    u16 midpoint_pitch;      // 0x24
    u16 heading;             // 0x26
    u32 unknown_28;
    u32 unknown_2c;
    u32 unknown_30;
    u32 unknown_34;
};

struct SnapSock_s {
    u32 unknown_00[12];
    u16 length; // 0x30
    u16 unknown_32;
    u32 unknown_34[(0x184 - 0x34) / 4];
};

struct SnapSockSys_s {
    SnapSock_s *socks; // 0x00
};

i32 NuAngAdd(i32 a, i32 b);
// GLOBAL: LEGOINDY 0x009955f8
extern i32 MiniCutCam;

// FUNCTION: LEGOINDY 0x004564a0
i32 Action_DontAvoidCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 enabled = 1;
    GameObject_s *dont_avoid = 0;
    GameObject_s *obj = 0;
    Unk_AIPacketObj *api;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->pd0 && packet->pd0->obj) {
            obj = packet->pd0->obj;
        }
        for (i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "character=myself")) {
            } else if ((s = NuStrIStr(args[i], "character="))) {
                if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10))) {
                    obj = api->obj;
                } else {
                    obj = 0;
                }
            } else if (NuStrIStr(args[i], "dont_avoid=myself")) {
                dont_avoid = obj;
            } else if ((s = NuStrIStr(args[i], "dont_avoid="))) {
                if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 11))) {
                    dont_avoid = api->obj;
                } else {
                    dont_avoid = 0;
                }
            } else if (!NuStrICmp(args[i], "FALSE")) {
                enabled = 0;
            }
        }
        if (obj && dont_avoid) {
            *(GameObject_s **)(obj->process290 + 0xf4) = enabled ? dont_avoid : 0;
        }
    }
    return 1;
}

struct GIZAIMESSAGE_s {
    u8 pad0[0x28];
    f32 value; // 0x28
};

// GLOBAL: LEGOINDY 0x00ad25b4
extern GIZAIMESSAGESYS_s *gizaimessagesys;

struct Unklb1x0045c150Item {
    char pad0[0x80];
    char name[0x10];        // 0x80
    nuvec_s lower_position; // 0x90
    nuvec_s hook_origin;    // 0x9c
    nuvec_s upper_position; // 0xa8
    char padb4[0xe8 - 0xb4];
    u16 unknown_bits : 6;
    u16 active : 1; // 0xe8:6
    u16 visible : 1;
    u16 in_use : 1; // 0xe8:8
    char padea[0x104 - 0xea];
};

struct Unklb1x0045c150World {
    char pad0[0x4798];
    Unklb1x0045c150Item *items;
    i32 count;
};
struct WORLDINFO_s;
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;
i32 qrand(void);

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

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x00456d70
static ZIPUP *LocalGetRandomSpawnZipUp(ZIPUP **zipups, i32 count) {
    i32 index;
    i32 selection;
    ZIPUP *result;
    i32 eligible[32];
    i32 eligible_count;
    eligible_count = 0;
    result = NULL;
    if (count > 32) {
        count = 32;
    }
    for (index = 0; index < count; ++index) {
        if (zipups[index] != NULL && zipups[index]->active) {
            eligible[eligible_count++] = index;
        }
    }
    if (eligible_count != 0) {
        selection = qrand() / (65535 / eligible_count + 1);
        result = zipups[selection];
        zipups[selection] = NULL;
    }
    return result;
}

ZIPUP *Unk_InlineUser_00456d70(ZIPUP **zipups, i32 count) {
    return LocalGetRandomSpawnZipUp(zipups, count);
}

// FUNCTION: LEGOINDY 0x00458d10
extern "C" i32 Action_SetMessage(AISYS_s *unused0, AISCRIPTPROCESS_s *processor, Packet_450c60 *unused2, char **params, i32 count,
                                 i32 first_time, f32 unused6) {
    char *name = NULL;
    i32 operation = 0;
    f32 amount = 0.0f;
    i32 index;
    char *value;
    GIZAIMESSAGE_s *message;
    if (first_time != 0 && gizaimessagesys != NULL && count > 0) {
        for (index = 0; index < count; ++index) {
            value = NuStrIStr(params[index], "name=");
            if (value != NULL) {
                name = value + 5;
            } else if ((value = NuStrIStr(params[index], "value=")) != NULL) {
                amount = AIParamToFloat(processor, value + 6);
            } else if ((value = NuStrIStr(params[index], "increment=")) != NULL) {
                amount = AIParamToFloat(processor, value + 10);
                operation = 1;
            } else if ((value = NuStrIStr(params[index], "decrement=")) != NULL) {
                amount = AIParamToFloat(processor, value + 10);
                operation = -1;
            }
        }
        if (name != NULL) {
            message = CheckGizAIMessage(gizaimessagesys, name, NULL);
            if (message != NULL) {
                switch (operation) {
                    case -1:
                        message->value -= amount;
                        break;
                    case 0:
                        message->value = amount;
                        break;
                    case 1:
                        message->value = message->value + amount;
                        break;
                }
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00458eb0
i32 Action_SetScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 amount = 0.0f;
    i32 operation = 0;
    i32 index = -1;
    if (flags && argc != 0 && process->script != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *value = NuStrIStr(args[i], "name=");
            if (value != 0) {
                value += 5;
                for (i32 j = 0; j < 4; j++) {
                    if (NuStrICmp(process->script->params[j].name, value) == 0) {
                        index = j;
                        break;
                    }
                }
            } else if ((value = NuStrIStr(args[i], "ix=")) != 0) {
                index = (i32)AIParamToFloat(process, value + 3);
                if (index >= 4) {
                    index = -1;
                }
            } else if ((value = NuStrIStr(args[i], "value=")) != 0) {
                amount = AIParamToFloat(process, value + 6);
            } else if ((value = NuStrIStr(args[i], "increment=")) != 0) {
                amount = AIParamToFloat(process, value + 10);
                operation = 1;
            } else if ((value = NuStrIStr(args[i], "decrement=")) != 0) {
                amount = AIParamToFloat(process, value + 10);
                operation = -1;
            }
        }
        if (index >= 0) {
            switch (operation) {
                case 0:
                    process->params[index] = amount;
                    break;
                case 1:
                    process->params[index] = process->params[index] + amount;
                    break;
                case -1:
                    process->params[index] -= amount;
                    break;
            }
        }
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00995710
extern f32 DEFAULT_MOVE_RANGE;

i32 PARTLookupType(char *name);

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

// FUNCTION: LEGOINDY 0x00459470
i32 Action_AddPartDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                         f32 dt) {
    nuvec_s offset;
    nuvec_s pos;
    i32 type = -1;
    GameObject_s *obj = NULL;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (first_time) {
        for (i32 i = 0; i < param_count; i++) {
            char *value;
            if ((value = NuStrIStr(params[i], "name")) != NULL) {
                type = PARTLookupType(value + 5);
            } else if ((value = NuStrIStr(params[i], "dx=")) != NULL) {
                offset.x = AIParamToFloat(process, value + 3);
            } else if ((value = NuStrIStr(params[i], "dy=")) != NULL) {
                offset.y = AIParamToFloat(process, value + 3);
            } else if ((value = NuStrIStr(params[i], "dz=")) != NULL) {
                offset.z = AIParamToFloat(process, value + 3);
            } else if ((value = NuStrIStr(params[i], "x=")) != NULL) {
                pos.x = AIParamToFloat(process, value + 2);
            } else if ((value = NuStrIStr(params[i], "y=")) != NULL) {
                pos.y = AIParamToFloat(process, value + 2);
            } else if ((value = NuStrIStr(params[i], "z=")) != NULL) {
                pos.z = AIParamToFloat(process, value + 2);
            } else if ((value = NuStrIStr(params[i], "character=")) != NULL) {
                obj = GetNamedGameObject(sys, value + 10);
                if (obj != NULL) {
                    pos = obj->v80;
                }
            } else if (NuStrIStr(params[i], "me") != NULL) {
                if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
                    obj = packet->pd0->obj;
                }
                pos = obj->v80;
            } else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
                AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
                if (loc != NULL) {
                    pos = *(nuvec_s *)((u8 *)loc + 0x10);
                }
            }
        }
        if (type != -1) {
            NuVecAdd(&pos, &pos, &offset);
            AddFiniteShotPART(type, &pos, 1);
        }
    }
    return 1;
}

struct Unklb1x0045ef10Part {
    nuvec_s mtx_rows[3]; // 0x00, transform rows
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xd8 - 0x8c];
    GameObject_s *recipient; // 0xd8
    u8 padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    u8 padec[0xfc - 0xec];
    f32 scale_time; // 0xfc
    u8 pad100[0x10c - 0x100];
    u32 flags; // 0x10c
    u8 pad110[0x134 - 0x110];
    i32 spin_rate; // 0x134
    u8 pad138[0x13c - 0x138];
    u16 rot_x; // 0x13c
    u16 rot_y; // 0x13e
    u16 rot_z; // 0x140
    u8 pad142[0x148 - 0x142];
    u32 active; // 0x148
};

i32 NuAngAdd(i32 a, i32 b);

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

struct ADDPART_s {
    numtx_s *matrix; // 0x00
    u32 pad4;
    nuvec_s *velocity; // 0x08
    u32 padc;
    GameObject_s *recipient; // 0x10
    f32 f14;                 // 0x14, start radius
    f32 f18;                 // 0x18, end radius
    f32 gravity;             // 0x1c
    u32 pad20;
    nuhspecial_s *special; // 0x24
    i32 part_id;           // 0x28
    u32 flags;             // 0x2c
    u32 pad30;
    void (*move)(Unklb1x0045ef10Part *part, f32 time); // 0x34
    void (*deflect)(Unklb1x0045ef10Part *part);        // 0x38
    u32 pad3c;
    void (*collide)(PART_s *part);                    // 0x40
    void (*kill)(Unklb1x0045ef10Part *part, i32 why); // 0x44
    u32 pad48[(0x9c - 0x48) / 4];
    f32 time_step; // 0x9c
    u32 pada0[(0xd0 - 0xa0) / 4];
    f32 model_scale; // 0xd0
    u32 padd4;
};

void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOINDY 0x00459cf0
void FUN_00459cf0(Unklb1x0045ef10Part *part) {
    part->flags = (part->flags & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk((char *)part);
}
struct PART_s;

void FUN_00459cf0(Unklb1x0045ef10Part *part);

struct SetPathAIPath_s {
    char name[1];
};

struct SetPathAIPathSys_s {
    u8 path_count;                // 0x00
    SetPathAIPath_s **paths;      // 0x04
    SetPathAIPath_s *active_path; // 0x08
};

struct SetPathAISys_s {
    u8 pad0[0x21c];
    SetPathAIPathSys_s *path_sys; // 0x21c
};

void AISysCharacterSetPath(void *ai, SetPathAIPath_s *path);

struct AIPATHCNXHELPER_s {
    u8 pad0[0x10];
    f32 jump_off_dy; // 0x10
};

struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);

struct AIPathCnxType_s {
    i32 type;
    char pad[0x44];
    char name[0x24];
};

struct Ai447fb0Controller {
    u8 pad0[0xc];
    f32 xz_range; // 0x0c
    u8 pad10[0x1c - 0x10];
    u32 on_flags;  // 0x1c
    u32 off_flags; // 0x20
    u8 pad24[0xa6 - 0x24];
    u16 flags_word; // 0xa6
};

struct Unk00461f70Cnx {
    u8 pad00[0x10];
    u8 node_a; // 0x10
    u8 node_b; // 0x11
    u8 pad12[0x18 - 0x12];
    f32 length; // 0x18
};

struct Unk0045c920Node { // size 0x5c
    u8 pad00[0x2b];
    u8 flags; // 0x2b
    u16 goal; // 0x2c
    u8 pad2e[0x34 - 0x2e];
    Unk00461f70Cnx **cnx; // 0x34
    u8 pad38[0x5c - 0x38];
};

struct Unk0045c920Path {
    u8 pad00[0x7c];
    Unk0045c920Node *nodes; // 0x7c
    u8 pad80[4];
    u8 **routes; // 0x84
};

i32 NuRand(void *seed);

int sprintf(char *buf, const char *fmt, ...);
struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
    u8 pad0[0x20];
    GAMEANIMSET_s *anim_set; // 0x20
};

void SetForceBack(GameObject_s *obj, nuvec_s *position, f32 radius, i32 type);

void ResetForceBack(void);

struct GIZFORCE_s {
    u8 pad0[0x1c];
    nuvec_s position; // 0x1c
    u8 pad28[0xa0 - 0x28];
    u32 flags; // 0xa0, bit 0 = enabled, bit 1 = visible, bit 15 = pending
};

i32 GizmoBlowupTypeGetIndexFromName(WORLDINFO_s *world, char *name);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

// from lb1 legogame/aiactions_unk.cpp
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;

extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;

u32 AIPathParseIndyFlag(char *name);

u32 AIPathParseStarWarsFlag(char *name);

u32 AIPathParseBatmanFlag(char *name);

extern i32 StartupGameFlag0;

extern i32 StartupGameFlag1;

extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0045bbb0
static u32 ParseAIPathCnxFlag(char *name) {
    u32 flag;
    if (StartupGameFlag0 != 0) {
        flag = AIPathParseIndyFlag(name);
    } else if (StartupGameFlag1 != 0) {
        flag = AIPathParseStarWarsFlag(name);
    } else {
        flag = AIPathParseBatmanFlag(name);
    }
    if (flag != 0) {
        return flag;
    }
    if (NuStrICmp(name, "BLOCK") == 0) {
        return 0x80000000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return LEGO_AIPATHCNX_BIGJUMP;
    }
    if (NuStrICmp(name, "REQUIRESPERMISSION") == 0) {
        return LEGO_AIPATHCNX_REQUIRESPERMISSION;
    }
    if (NuStrICmp(name, "NO_DESTINATION_CHECK") == 0) {
        return LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
    }
    return 0;
}

u32 Unk_InlineUser_0045bbb0(char *name) {
    return ParseAIPathCnxFlag(name);
}

// FUNCTION: LEGOINDY 0x0045c920
static Unk0045c920Node *Unk_0045c920(Unk0045c920Path *path, i32 index, f32 *distance) {
    *distance = 0.0f;
    Unk0045c920Node *node = &path->nodes[index];
    while (node != NULL && !(node->flags & 1)) {
        Unk00461f70Cnx *cnx = node->cnx[path->routes[index][node->goal]];
        if (index == cnx->node_a) {
            index = cnx->node_b;
        } else {
            index = cnx->node_a;
        }
        *distance += cnx->length;
        node = &path->nodes[index];
    }
    if (node != NULL && (node->flags & 1)) {
        return node;
    }
    *distance = 1e9f;
    return NULL;
}

i32 Unk_InlineUser_0045c920(Unk0045c920Path *a, Unk0045c920Path *b, i32 i, i32 j) {
    f32 first;
    f32 second;
    Unk0045c920Node *m = Unk_0045c920(a, i, &first);
    Unk0045c920Node *n = Unk_0045c920(b, j, &second);
    return m != n && first < second;
}

// FUNCTION: LEGOINDY 0x00461870
i32 Action_SetForceBack(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 enabled = 1;
    i32 type = 0;
    nuvec_s *position = 0;
    f32 radius = 1.5f;
    char *s;
    i32 i;
    if (flags) {
        if (packet && packet->pd0 && packet->pd0->obj) {
            obj = packet->pd0->obj;
        }
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "character="))) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if ((s = NuStrIStr(args[i], "locator="))) {
                u8 *locator = (u8 *)AIPathFindLocator(sys, s + 8);
                if (locator) {
                    position = (nuvec_s *)(locator + 0x10);
                }
            } else if ((s = NuStrIStr(args[i], "radius="))) {
                radius = AIParamToFloat(process, s + 7);
            } else if (!NuStrICmp(args[i], "FALSE")) {
                enabled = 0;
            } else if (!NuStrICmp(args[i], "type=CHOKE")) {
                type = 1;
            } else if (!NuStrICmp(args[i], "type=DROID")) {
                type = 2;
            } else if (!NuStrICmp(args[i], "type=ComboOpponent")) {
                type = 3;
            }
        }
        if (enabled) {
            if (obj || position) {
                SetForceBack(obj, position, radius, type);
            }
        } else {
            ResetForceBack();
        }
    }
    return 1;
}

struct AILOCATOR_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 angle;        // 0x1c
    u8 pad1e[2];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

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

struct GFPPad {
    u8 pad0[4];
    u32 b4;
    u32 b8;
};

struct GFPObj {
    u8 pad0[0x112c];
    GFPPad *pad;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

i32 NuAngAdd(i32 a, i32 b);

// FUNCTION: LEGOINDY 0x00462900
i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor, AIPACKET_s *packet, char **params, i32 count, i32 first_time,
                       f32 elapsed) {
    GameObject_s *object;
    i32 random_direction = 0;
    i32 minimum_turn = 0;
    i32 maximum_turn = 0;
    i32 turn;
    i32 index;
    char *value;
    nuvec_s destination;
    if ((player != NULL) && (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)) {
        object = packet->pd0->obj;
        if (first_time != 0) {
            *(f32 *)((u8 *)processor + 0x70) = (f32) * (u16 *)((u8 *)object + 0x246);
            turn = 0;
            for (index = 0; index < count; index++) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(params[index], "min_turn");
                if (value != NULL) {
                    minimum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                value = NuStrIStr(params[index], "max_turn");
                if (value != NULL) {
                    maximum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) * (f64)(65536.0f / 360.0f));
                    continue;
                }
                if (NuStrIStr(params[index], "rand_turn_dir") != NULL) {
                    random_direction = 1;
                    continue;
                }
                value = NuStrIStr(params[index], "turn");
                if (value != NULL) {
                    turn = (i32)((i32)AIParamToFloat(processor, value + 5) * (f64)(65536.0f / 360.0f));
                }
            }
            if (maximum_turn != 0) {
                turn = (i32)((f32)(maximum_turn - minimum_turn) * NuRandFloat()) + minimum_turn;
            }
            if (turn != 0) {
                if (random_direction != 0 && (NuRand(NULL) & 1) != 0) {
                    turn = -turn;
                }
                *(f32 *)((u8 *)processor + 0x70) = (f32)NuAngAdd((i32) * (f32 *)((u8 *)processor + 0x70), turn);
            }
        }
        if ((*((u8 *)packet + 0x166) & 1) != 0) {
            destination.x = 0.0f;
            destination.y = 0.0f;
            destination.z = 10.0f;
            NuVecRotateY(&destination, &destination, (i32) * (f32 *)((u8 *)processor + 0x70));
            NuVecAdd(&destination, &destination, (nuvec_s *)((u8 *)object + 0x5c));
            AIMoveInstruction(packet, &destination, 0.0f, (AIPATHINFO *)((u8 *)packet + 0x158), 1, 0.01f);
        }
    }
    return 0;
}

extern Unk_AIPacketObj *(*GetNamedAPIObjectFn)(AISYS_s *sys, char *name);

// AILOCATOR view for Action_ProbeDroid.
struct Unklb1x0046c380Locator {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x20 - 0x1c];
    AIPATHINFO path_info; // 0x20
};

struct CABLE_s {
    GameObject_s *source; // 0x00
    GameObject_s *target; // 0x04
};

struct Player_450c60 {
    char pad0[0x80];
    nuvec_s collision_position;
};

void AlertSurroundingCreatures(Player_450c60 *, nuvec_s *);

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x00465680
i32 Action_AlertCreatures(AISYS_s *system, AISCRIPTPROCESS_s *processor, Packet_450c60 *packet, char **params, i32 count, i32 first_time,
                          f32 delta) {
    Player_450c60 *object;
    Unk_AIPacketObj *found;
    char *value;
    i32 index;
    object = NULL;
    if (!first_time) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < count; ++index) {
        value = NuStrIStr(params[index], "character=");
        if (value != NULL) {
            found = GetNamedAPIObjectFn != NULL ? GetNamedAPIObjectFn(system, value + 10) : NULL;
            object = found != NULL ? (Player_450c60 *)found->obj : NULL;
        }
    }
    if (object != NULL) {
        AlertSurroundingCreatures(object, &object->collision_position);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00466730
i32 Action_AddMiscPickups(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 value = 0;
    i32 torpedo = 0;
    Unk_AIPacketObj *api;
    char *s;
    i32 i;
    if (!flags) {
        return 1;
    }
    if (packet && packet->pd0 && packet->pd0->obj) {
        obj = packet->pd0->obj;
    }
    for (i = 0; i < argc; i++) {
        if ((s = NuStrIStr(args[i], "character="))) {
            if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10))) {
                obj = api->obj;
            } else {
                obj = 0;
            }
        } else if ((s = NuStrIStr(args[i], "value="))) {
            value = (i32)AIParamToFloat(process, s + 6);
        } else if ((s = NuStrIStr(args[i], "torpedo="))) {
            torpedo = (i32)AIParamToFloat(process, s + 8);
        }
    }
    if (obj && &obj->v80 && (value || torpedo)) {
        AddMiscPickups(&obj->v80, -1, value, torpedo, 1);
    }
    return 1;
}

struct TECHNO_s {
    u8 pad0[0x50];
    nuvec_s position;        // 0x50
    nuvec_s ground_position; // 0x5c
    u8 pad68[0x8b - 0x68];
    u8 active : 1;  // 0x8b bit 0
    u8 visible : 1; // 0x8b bit 1
    u8 flags8b_b2 : 1;
    u8 complete : 1; // 0x8b bit 3
    u8 flags8b_hi : 4;
};

// GLOBAL: LEGOINDY 0x009c464c
extern i32 lightning_type;
// GLOBAL: LEGOINDY 0x009180a0
extern f32 lightning_sizew[2];
// GLOBAL: LEGOINDY 0x009180a8
extern f32 lightning_sizel[2];
// GLOBAL: LEGOINDY 0x009180b0
extern f32 lightning_sizewab[2];
// GLOBAL: LEGOINDY 0x009180b8
extern f32 lightning_endw[2];
// GLOBAL: LEGOINDY 0x009180c0
extern i32 lightning_col[2];

void ForceLightning_Origin(GameObject_s *obj, nuvec_s *primary, nuvec_s *secondary);

void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);

void PlaySfx(char *name, nuvec_s *pos);

// FUNCTION: LEGOINDY 0x004675f0
i32 Action_ForceLightning(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                          f32 dt) {
    GameObject_s *obj = NULL;
    nuvec_s target;
    nuvec_s dir;
    nuvec_s origin[2];
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        obj = packet->pd0->obj;
    }
    if (first_time && param_count > 0) {
        for (i32 i = 0; i < param_count; i++) {
            char *value = NuStrIStr(params[i], "locator=");
            if (value != NULL) {
                AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
                if (loc != NULL) {
                    process->action_pos = *(nuvec_s *)((u8 *)loc + 0x10);
                    process->action_data_1 = 1;
                }
            } else if ((value = NuStrIStr(params[i], "randxz=")) != NULL) {
                process->action_data_4 = AIParamToFloat(process, value + 7);
            }
        }
    }
    if (obj == NULL || process->action_data_1 == 0) {
        return 0;
    }
    ForceLightning_Origin(obj, &origin[0], &origin[1]);
    target = process->action_pos;
    if (process->action_data_4 > 0.0f) {
        target.x += process->action_data_4 - NuRandFloat() * (process->action_data_4 + process->action_data_4);
        target.z += process->action_data_4 - NuRandFloat() * (process->action_data_4 + process->action_data_4);
    }
    for (i32 i = 0; i < 2; i++) {
        if (origin[i].y != 1000000000.0) {
            f32 dist = NuVecDist(&target, &origin[i], &dir);
            NuLgtLaser(lightning_type, lightning_sizew[0], lightning_sizel[0], lightning_sizewab[0], &origin[i], &dir, lightning_col[0],
                       lightning_endw[0], dist);
            PlaySfx("ForceLightningLp", &process->action_pos);
        }
    }
    packet->look_target = &process->action_pos;
    return 0;
}

struct TORPEDOPACKET_s {
    u8 count;  // 0x00
    u8 flags1; // 0x01
    u8 pad2;
    u8 field_03; // 0x03
    u8 field_04; // 0x04
    u8 pad5[3];
    f32 field_08; // 0x08
    u8 padc[0x3c - 0xc];
    nuvec_s pickup_positions[6]; // 0x3c
    i32 field_84;                // 0x84
};

struct Unk00469060Info {
    char pad0[4];
    i32 type;
};

struct Unk00469060Node {
    char pad0[8];
    char **args;
    i32 argc;
    Unk00469060Info *info;
    NULISTHDR inner;
};

void AddLevSfx(WORLDINFO_s *a, nuvec_s *b, char *s, i32 c);

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

// FUNCTION: LEGOINDY 0x00469060
void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list) {
    if (list == NULL) {
        return;
    }
    NULISTLNK *outer = NuListGetHead(list);
    while (outer != NULL) {
        NULISTLNK *mid = NuListGetHead((NULISTHDR *)((char *)outer + 0x14));
        while (mid != NULL) {
            NULISTHDR *h = (NULISTHDR *)((char *)mid + 0x10);
            Unk00469060Node *n = (Unk00469060Node *)NuListGetHead(h);
            while (n != NULL) {
                if (n->info != NULL && n->info->type == (i32)Action_PlaySfx) {
                    for (i32 i = 0; i < n->argc; i++) {
                        char *s = NuStrIStr(n->args[i], "name=");
                        if (s != NULL) {
                            AddLevSfx((WORLDINFO_s *)a, 0, s + 5, -1);
                        }
                    }
                }
                n = (Unk00469060Node *)NuListGetNext(h, (NULISTLNK *)n);
            }
            mid = NuListGetNext((NULISTHDR *)((char *)outer + 0x14), mid);
        }
        outer = NuListGetNext(list, outer);
    }
}

// FUNCTION: LEGOINDY 0x00469d40
i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 stun_flags = 0;
    f32 stun_time = 5.0f;
    GameObject_s *self = packet->pd0->obj;
    GameObject_s *target = packet->pe4->obj;
    char *s;
    i32 i;
    if (argc > 0) {
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "stun_time")) != NULL) {
                s += NuStrLen("stun_time") + 1;
                stun_time = AIParamToFloatEx(packet, process, s);
            } else if (NuStrIStr(args[i], "stun_player")) {
                stun_flags |= 0x80000;
            } else if (NuStrIStr(args[i], "nearest")) {
                target = packet->pd4->obj;
            }
        }
    }
    StunGameObject(target, self, stun_time, stun_flags);
    return 1;
}

void Hint_CancelCurrent(void);

// FUNCTION: LEGOINDY 0x0045bb50
i32 Action_CancelHint(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    Hint_CancelCurrent();
    return 1;
}

void GameCam_Reset(GAMECAMERA_s *camera);

// FUNCTION: LEGOINDY 0x0045b850
i32 Action_ResetGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        GameCam_Reset(g_unk00933024);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x004568b0
i32 Action_AddToSet(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj;
    i32 i;
    if (flags == 0 || packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    obj = packet->pd0->obj;
    if (obj != NULL) {
        for (i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "Reset") == 0) {
                obj->process290[0xb4] = 0;
                continue;
            }
            i32 set = (i32)AIParamToFloat(process, args[i]);
            if ((u32)(set - 1) <= 15) {
                obj->process290[0xb4] = (u8)set;
                aicreature_sets_alive[set - 1]++;
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00456c40
i32 Action_BreakFormation(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    // 0x144: the packet's formation; +0x50 bit 3: moving.
    if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0) {
        *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) &= ~8;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00456c70
i32 Action_FormationMove(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0) {
        *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) |= 8;
    }
    return 1;
}

void LetGoOfBalloon(GameObject_s *object);

void EatVictim(GameObject_s *object);

void ReleaseEat(GameObject_s *object);

void StartLaunch(GameObject_s *object);

// FUNCTION: LEGOINDY 0x00467df0
i32 Action_LetGoOfBalloon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->pd0 != 0) {
        LetGoOfBalloon(packet->pd0->obj);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00455670
i32 Action_EatVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        EatVictim(packet->pd0->obj);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x004556b0
i32 Action_ReleaseVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        ReleaseEat(packet->pd0->obj);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x004571f0
i32 Action_Launch(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0 && packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        StartLaunch(packet->pd0->obj);
    }
    return 1;
}

extern "C" void SetAnimTimeRandom(void *anim, void *time);

// FUNCTION: LEGOINDY 0x0045d3f0
i32 Action_AnimTimeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        GameObject_s *object = packet->pd0->obj;
        SetAnimTimeRandom(object->p50, (u8 *)object + 8);
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00a90fac
extern i32 g_unk00a90fac;

// FUNCTION: LEGOINDY 0x0045bb60
i32 Action_DisableNarrowSocks(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (args != 0 && argc != 0 && args[0] != 0 && NuStrICmp("FALSE", args[0]) == 0) {
        g_unk00a90fac = 0;
        return 1;
    }
    g_unk00a90fac = 1;
    return 1;
}

// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

i32 SuperCarry_Carrying(GameObject_s *object);

void SuperCarry_Release(GameObject_s *object);

// FUNCTION: LEGOINDY 0x0046a1a0
i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                    f32 time) {
    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (((u8 *)Player[i])[0x1fc] & 0x80) && SuperCarry_Carrying(Player[i]) != 0) {
            SuperCarry_Release(Player[i]);
        }
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00a30c20
extern PART_s *Part;
// GLOBAL: LEGOINDY 0x00932268
extern i32 MAXPARTS;

void KillPart(PART_s *part, i32 reason);

void PartKill_ForceThrow(PART_s *part, i32 reason);

// FUNCTION: LEGOINDY 0x00456d10
i32 Action_RemoveThrownForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                    f32 time) {
    PART_s *part = Part;
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
        if ((part->flags148 & 1) != 0 && part->kill_callback == PartKill_ForceThrow) {
            KillPart(part, 0);
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x0045a5a0
i32 Action_SetDefaultMovementRange(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                   f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            DEFAULT_MOVE_RANGE = AIParamToFloat(process, args[i]);
        }
    }
    return 1;
}

void Hint_SetComplete(i32 id);

// FUNCTION: LEGOINDY 0x0045bad0
i32 Action_SetHintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 id = -1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "id");
            if (s != 0) {
                id = (i32)AIParamToFloat(process, s + 3);
            }
        }
        Hint_SetComplete(id);
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x009bc374
extern i32 party_cant_be_under_cover;

// FUNCTION: LEGOINDY 0x00468d40
i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        party_cant_be_under_cover = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                party_cant_be_under_cover = 1;
            }
        }
    }
    return 1;
}

struct GIZMOBLOWUPTYPE_s {
    u8 pad0[0x106];
    i8 b106; // 0x106
};

struct ForcePushFlags {
    u32 pad0 : 10;
    u32 highlight_only : 1; // 0x400
};

void UnkSetClampedF32B(f32 dist);

// WORLDINFO_s+0x2c00 entry.
struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x00

    union {
        AISCRIPTPROCESS_s processor; // 0x10
        u8 pad10[0xcc];
    };
};

// FUNCTION: LEGOINDY 0x00468270
i32 Action_CircleLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    u8 *locator;
    i32 index;
    char *value;
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL || packet->path_set == NULL || packet->path_node == NULL) {
        return 1;
    }
    if (flags != 0) {
        process->action_data_1 = 0;
        process->action_data_3 = process->locator;
        if (argc != 0) {
            for (index = 0; index < argc; ++index) {
                if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(args[index], &packet->goal_speed_mode) != 0) {
                    continue;
                }
                value = NuStrIStr(args[index], "name=");
                if (value != NULL || (value = NuStrIStr(args[index], "teleport")) != NULL) {
                    value += NuStrLen("name=");
                    process->action_data_3 = AIPathFindLocator(sys, value);
                } else if ((value = NuStrIStr(args[index], "goalrange")) != NULL) {
                    value += NuStrLen("goalrange") + 1;
                    packet->movement_param = AIParamToFloatEx(packet, process, value);
                } else if (NuStrICmp(args[index], "reverse") == 0) {
                    packet->circle_clockwise = !packet->circle_clockwise;
                } else if (NuStrICmp(args[index], "anticlockwise") == 0) {
                    packet->circle_clockwise = 0;
                } else if (NuStrICmp(args[index], "clockwise") == 0) {
                    packet->circle_clockwise = 1;
                } else {
                    packet->movement_param = AIParamToFloatEx(packet, process, args[index]);
                }
            }
        }
    }
    locator = (u8 *)process->action_data_3;
    if (locator == NULL) {
        return 1;
    }
    AIMoveInstruction(packet, (nuvec_s *)(locator + 0x10), packet->movement_param, (AIPATHINFO *)(locator + 0x20), 3,
                      packet->movement_param);
    return 0;
}

// FUNCTION: LEGOINDY 0x00467b80
i32 Action_SetAO_InitRowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "Dist");
            if (s != 0) {
                UnkSetClampedF32B(AIParamToFloat(process, s + 5));
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00462080
i32 Action_PlayOverlay(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *name = 0;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                name = s + NuStrLen("name") + 1;
            }
        }
        if (name != 0) {
            i32 handle = music_man.GetTrackHandle(8, name);
            if (handle != -1) {
                music_man.SelectTrackByHandle(8, handle);
                music_man.PlayTrack(8);
            }
        }
    }
    return 1;
}

void RegisterTakeOverObject(GameObject_s *obj);

// FUNCTION: LEGOINDY 0x00465d20
i32 Action_RegisterTakeOverObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    GameObject_s *obj = 0;
    if (flags == 0) {
        return 1;
    }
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
        RegisterTakeOverObject(obj);
    }
    return 1;
}

i32 PlayerItems_DropCurrentItem(GameObject_s *obj, i32 can_pickup_again, nuvec_s *vel);

// FUNCTION: LEGOINDY 0x0044eb00
i32 Action_DropCurrentItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    nuvec_s vel;
    vel.x = vel.y = vel.z = 0.0f;
    i32 can_pickup_again = 0;
    if (flags != 0) {
        GameObject_s *obj = packet->pd0->obj;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "can_pickup_again") == 0) {
                can_pickup_again = 1;
            }
        }
        PlayerItems_DropCurrentItem(obj, can_pickup_again, &vel);
    }
    return 1;
}

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

// FUNCTION: LEGOINDY 0x00464ae0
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
struct sGizFlockAntinode;

sGizFlockAntinode *GizFlock_FindAntinodeByName(const char *name);

void GizFlock_ActivateAntinode(sGizFlockAntinode *antinode, u32 active);

// FUNCTION: LEGOINDY 0x0046a6c0
i32 Action_SetFlockAntinodeActive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    if (argc != 0) {
        sGizFlockAntinode *antinode = 0;
        u32 active = 1;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                antinode = GizFlock_FindAntinodeByName(s);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                active = 0;
            }
        }
        if (antinode != 0) {
            GizFlock_ActivateAntinode(antinode, active);
        }
    }
    return 1;
}

void Player_ResetContexts(GameObject_s *obj);

// FUNCTION: LEGOINDY 0x0045df40
i32 Action_ResetContext(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0) {
            obj = packet->pd0->obj;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                }
            }
        }
        if (obj != 0) {
            Player_ClearContext(obj, 1);
            Player_ResetContexts(obj);
        }
    }
    return 1;
}
struct Unk_WorldInfo5220Entry;

Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);

void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on);

// FUNCTION: LEGOINDY 0x004686e0
i32 Action_TurnOnPickup(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    Unk_WorldInfo5220Entry *pickup = 0;
    i32 on = 1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                pickup = GizmoPickup_FindByName(WORLD, s);
            } else if (NuStrICmp(args[i], "OFF") == 0) {
                on = 0;
            }
        }
        if (pickup != 0) {
            GizmoPickup_TurnOnPickup(pickup, on);
        }
    }
    return 1;
}

void GrabVictim(GameObject_s *obj, GameObject_s *victim);

// FUNCTION: LEGOINDY 0x00455590
i32 Action_GrabVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *victim = 0;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        Unk_AIPacketObj *opponent = *(Unk_AIPacketObj **)(obj->process290 + 0xe4);
        if (opponent != 0) {
            victim = opponent->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "victim=");
            if (s != 0) {
                victim = GetNamedGameObjectInl(sys, s + 7);
            }
        }
        if (victim != 0) {
            GrabVictim(obj, victim);
        }
    }
    return 1;
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);

// FUNCTION: LEGOINDY 0x0045b770
i32 Action_CameraShake(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        f32 amount = 1.0f;
        f32 duration = 1.0f;
        f32 speed = 1.0f;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "mul=");
            if (s != 0) {
                amount = AIParamToFloat(process, s + 4);
            } else if ((s = NuStrIStr(args[i], "time=")) != 0) {
                duration = AIParamToFloat(process, s + 5);
            } else if ((s = NuStrIStr(args[i], "speed=")) != 0) {
                speed = AIParamToFloat(process, s + 6);
            }
        }
        // the parsed values are dead: the shake always uses 1, 1, 1
        GameCam_NewShake(g_unk00933024, 1.0f, 1.0f, 1.0f);
    }
    return 1;
}

// GLOBAL: LEGOINDY 0x00acced0
extern f32 ObstacleCamEnd;
// GLOBAL: LEGOINDY 0x00acced4
extern f32 ObstacleCamBlendOutTime;
// GLOBAL: LEGOINDY 0x00acd304
extern f32 ObstacleCamTime;
// GLOBAL: LEGOINDY 0x009955f8
extern i32 MiniCutCam;

struct CameraCutPickup_s {
    u8 pad0[8];
    nuvec_s position; // 0x8
};

struct CameraCutMtx_s {
    u8 pad0[0x30];
    nuvec_s translation; // 0x30
};

// FUNCTION: LEGOINDY 0x004616f0
i32 Action_EndCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0 && MiniCutCam != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "end_time=");
            if (s != 0) {
                ObstacleCamEnd = AIParamToFloat(process, s + 9);
                ObstacleCamEnd += ObstacleCamTime;
            } else {
                s = NuStrIStr(args[i], "blend_out_time=");
                if (s != 0) {
                    ObstacleCamBlendOutTime = AIParamToFloat(process, s + 15);
                }
            }
        }
    }
    return 1;
}

struct MINICAM_ADDSUBTITLE_s {
    i16 id;        // 0x00
    u8 r;          // 0x02
    u8 g;          // 0x03
    u8 b;          // 0x04
    u8 a;          // 0x05
    u8 align;      // 0x06, 0 centre, 1 top, 2 left, 4 bottom, 8 right
    u8 flags;      // 0x07, 1/2: start/end times are relative
    f32 start;     // 0x08
    f32 end;       // 0x0c
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 scale_x;   // 0x18
    f32 scale_y;   // 0x1c
    f32 fit_width; // 0x20
    f32 fade_time; // 0x24
};
struct GIZMOBLOWUP_s;

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

void SuperCarry_BlowUp(GIZMOBLOWUP_s *blowup, i32 flags);

// FUNCTION: LEGOINDY 0x0046a240
i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GIZMOBLOWUP_s *blowup = 0;
    i32 blowup_flags = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "blowup_name=");
            if (s != 0) {
                s += NuStrLen("blowup_name=");
                blowup = GizmoBlowUp_FindByName(WORLD, s);
            } else if (NuStrIStr(args[i], "debris") != 0) {
                blowup_flags |= 1;
            } else if (NuStrIStr(args[i], "parts") != 0) {
                blowup_flags |= 2;
            }
        }
        if (blowup != 0) {
            SuperCarry_BlowUp(blowup, blowup_flags);
        }
    }
    return 1;
}

struct GRAPPLE_s {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x1d - 0x1c];
    u8 b1d; // 0x1d
    u8 pad1e[0x54 - 0x1e];
    void *p54; // 0x54
};

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

struct AIGROUP_s {
    u8 pad0[7];
    u8 member_count; // 0x07
    u8 count_across; // 0x08
};

// FUNCTION: LEGOINDY 0x00456ca0
i32 Action_SetFormationCommander(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0 || packet->group == 0) {
        return 1;
    }
    AIGROUP_s *group = packet->group;
    if (packet->group_member_index != group->member_count - 1) {
        return 1;
    }
    if (group->count_across != 1 && group->member_count % group->count_across != 1) {
        return 1;
    }
    packet->movement_event_flags |= 0x1000000;
    return 1;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

// FUNCTION: LEGOINDY 0x0045af80
i32 Action_SetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 visible = 1;
    if (flags != 0) {
        nuhspecial_s special;
        memset(&special, 0, sizeof(special));
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
            } else if (NuStrIStr(args[i], "FALSE") != 0) {
                visible = 0;
            }
        }
        if (NuSpecialExistsFn(&special) != 0) {
            NuSpecialSetVisibility(&special, visible);
        }
    }
    return 1;
}

struct RIDEOBJECT_s {
    struct TECHNO_s *techno; // 0x00
    u8 pad4[8 - 4];
    GameObject_s *rider; // 0x08
    u8 padc[0x10 - 0xc];
    f32 radius_sqr;        // 0x10
    nuhspecial_s *special; // 0x14
    u8 pad18[0x2c - 0x18];
    nuvec_s offset; // 0x2c
};

// GLOBAL: LEGOINDY 0x0090d674
extern i32 g_unk0090d674;
// GLOBAL: LEGOINDY 0x0090d678
extern i32 g_unk0090d678;

// FUNCTION: LEGOINDY 0x0046a0a0
i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 type = -1;
    i32 no_gun = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "type=");
            if (s != 0) {
                s += NuStrLen("type=");
                if (g_unk00ad7848 != 0 && g_unk00ad7858 != 0) {
                    type = g_unk00ad7848(s);
                    if (type != 0xff) {
                        type = g_unk00ad7858(type);
                    }
                }
            } else if (NuStrICmp(args[i], "no_gun") == 0) {
                no_gun = 1;
            }
        }
        if (no_gun != 0) {
            g_unk0090d678 = type;
        } else {
            g_unk0090d674 = type;
        }
    }
    return 1;
}

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
};

struct Unklb1x_473_da0Inner {
    char pad0[0x14];
    u8 count;
    char pad15[0x88 - 0x15];
    char *entries;
};

struct Unklb1x_473_da0Mid {
    char pad0[8];
    Unklb1x_473_da0Inner *inner;
};

struct Unklb1x_473_da0Obj {
    char pad0[0x21c];
    Unklb1x_473_da0Mid *mid;
};

// FUNCTION: LEGOINDY 0x00461cf0
i32 Action_FaceCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
            } else {
                process->action_timer = AIParamToFloat(process, args[i]);
            }
        }
    }
    if (packet != 0 && process->action_data_3 != 0) {
        packet->look_target = &((GameObject_s *)process->action_data_3)->position;
    }
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00456b30
i32 Action_SetZeroAcceleration(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 on = 1;
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "player1") != 0 || NuStrIStr(args[i], "player") != 0) {
                obj = player;
            } else if (NuStrIStr(args[i], "player2") != 0) {
                obj = player2;
            } else if (NuStrIStr(args[i], "FALSE") != 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->zero_acceleration = on;
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x004597a0
i32 Action_AddExplosion(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 type = -1;
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                type = GizmoBlowupTypeGetIndexFromName(WORLD, s + 5);
            } else if ((s = NuStrIStr(args[i], "character=")) != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            }
        }
        if (type != -1 && obj != 0) {
            GizmoBlowUpTypeBlowUp(WORLD, type, &obj->v80);
        }
    }
    return 1;
}

i32 TagCharacter(GameObject_s *obj, GameObject_s *target, i32 a);

void SetPlayer(void);

// FUNCTION: LEGOINDY 0x0045f250
i32 Action_TagCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *target = 0;
    GameObject_s *obj = 0;
    if (flags == 0) {
        return 1;
    }
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        obj = packet->pd0->obj;
    }
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else {
                s = NuStrIStr(args[i], "tag_to=");
                if (s != 0) {
                    target = GetNamedGameObjectInl(sys, s + 7);
                }
            }
        }
        if (obj != 0) {
            TagCharacter(obj, target, 0);
            SetPlayer();
        }
    }
    return 1;
}

void UnkSetClampedF32(f32 dist);

// FUNCTION: LEGOINDY 0x00467af0
i32 Action_SetAO_RowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "Dist");
            if (s != 0) {
                UnkSetClampedF32(AIParamToFloat(process, s + 5));
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x0046a330
i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 duration = 1000000000.0f;
    GameObject_s *obj = 0;
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 && flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "time=");
            if (s != 0) {
                s += NuStrLen("time=");
                duration = AIParamToFloatEx(packet, process, s);
            } else if (NuStrICmp(args[i], "false") == 0) {
                duration = 0.0f;
            }
        }
        if (packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        if (duration == 0.0f) {
            GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
        } else {
            GameObjectSetCanUse(obj, 0, 8, 0, duration);
        }
    }
    return 1;
}

// View of a TECHNO_s record as used by ChangeTechnoTarget.
struct TechnoTgtView_s {
    u8 pad0[0x82];
    u8 movement;    // 0x82
    u8 target_mode; // 0x83
    u8 pad84[0x8b - 0x84];
    u8 active : 1;  // 0x8b bit 0
    u8 visible : 1; // 0x8b bit 1
    u8 flags8b_b2 : 1;
    u8 complete : 1; // 0x8b bit 3
    u8 flags8b_hi : 4;
    char target_name[16]; // 0x8c
    u8 pad9c[0xb8 - 0x9c];
    void *controlled_object; // 0xb8
};

struct SOCK_s {
    u8 pad0[0x184];
};

struct SOCKSYS_s {
    SOCK_s *sock; // 0x00
};

void Hint_SetHintFromId(i32 id, i32 a, i32 ignore_done_flag);

// FUNCTION: LEGOINDY 0x0045ba10
i32 Action_SetHint(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 ignore_done_flag = 0;
    i32 id = -1;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "id");
            if (s != 0) {
                id = (i32)AIParamToFloat(process, s + 3);
            } else if (NuStrIStr(args[i], "ignore_done_flag") != 0) {
                ignore_done_flag = 1;
            }
        }
        Hint_SetHintFromId(id, 0, ignore_done_flag);
    }
    return 1;
}

struct HeadlightCfg {
    u8 pad0[4];
    f32 red;      // 0x04
    f32 green;    // 0x08
    f32 blue;     // 0x0c
    f32 arc;      // 0x10
    f32 flash_on; // 0x14
    u8 pad18[0x24 - 0x18];
    i16 x_ang; // 0x24
    u8 pad26[0x2c - 0x26];
};

f32 NuRandFloat(void);

GameObject_s *GetNamedGameObject(AISYS_s *aisys, char *name);

f32 NuRandFloat(void);

// Locator record (AIPathFindLocator): position at +0x10, rotation at +0x1c,
// route info at +0x20.
struct GoToLocatorLoc_s {
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    i32 rotation;     // 0x1c
    u8 path_info[4];  // 0x20
};

struct GIZTURRET_s {
    u8 pad0[0xe8];
    GameObject_s *controller; // 0xe8
};

struct AIPATHNODE_s {
    char *name;  // 0x00
    nuvec_s pos; // 0x04
    u8 pad10[0x2a - 0x10];
    u8 on_platform; // 0x2a
    u8 pad2b[0x40 - 0x2b];
    nuhspecial_s platform; // 0x40
    nuvec_s platform_pos;  // 0x4c, pos in the platform's space
    u8 pad58[0x5c - 0x58];
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *path, char *name);

void AIPathNodeBeenMoved(AISYS_s *sys, AIPATH_s *path, AIPATHNODE_s *node);

// FUNCTION: LEGOINDY 0x00468dc0
i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 x = 1000000000.0f;
    f32 y = 1000000000.0f;
    f32 z = 1000000000.0f;
    AIPATHNODE_s *node = 0;
    if (flags != 0) {
        AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node=");
            if (s != 0) {
                node = AIPathFindNode(sys, ai->path_sys->active_path, s + 5);
            } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
                x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
                y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
                z = AIParamToFloat(process, s + 2);
            }
        }
        if (node != 0) {
            if (x != 1000000000.0) {
                node->pos.x = x;
            }
            if (y != 1000000000.0) {
                node->pos.y = y;
            }
            if (z != 1000000000.0) {
                node->pos.z = z;
            }
            AIPathNodeBeenMoved(sys, ai->path_sys->active_path, node);
        }
    }
    return 1;
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct SPLINEPOS_s {
    struct nugspline_s *spline; // 0x00
    i16 segment;                // 0x04
    i8 looping;                 // 0x06
    u8 finished;                // 0x07
    f32 distance;               // 0x08
    f32 segment_length;         // 0x0c
    nuvec_s position;           // 0x10
    f32 along;                  // 0x1c
};

// GameObject_s fields that Action_CreateSplineCreatures sets.
struct SplineCreature_s {
    u8 pad0[0x58];
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x244 - 0x1c0];
    u16 pitch_angle;    // 0x244
    u16 movement_angle; // 0x246
    u8 pad248[0x137c - 0x248];
    SPLINEPOS_s movement_spline_position; // 0x137c
    nuvec_s movement_spline_offset;       // 0x139c
    u8 pad13a8[0x1608 - 0x13a8];
    nuvec_s ai_update_position; // 0x1608
};

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

void NuSpecialSetDrawPos(nuhspecial_s *special, nuvec_s *pos);

// FUNCTION: LEGOINDY 0x0045b070
i32 Action_SpecialObjSetPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    nuvec_s pos;
    pos.x = 1000000000.0f;
    pos.y = 1000000000.0f;
    pos.z = 1000000000.0f;
    if (flags != 0) {
        nuhspecial_s special;
        memset(&special, 0, sizeof(special));
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
            } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
                pos.x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
                pos.y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
                pos.z = AIParamToFloat(process, s + 2);
            }
        }
        if (NuSpecialExistsFn(&special) != 0) {
            nuvec_s *cur = NuSpecialGetDrawPos(&special);
            if (cur != 0) {
                if (pos.x == 1000000000.0) {
                    pos.x = cur->x;
                }
                if (pos.y == 1000000000.0) {
                    pos.y = cur->y;
                }
                if (pos.z == 1000000000.0) {
                    pos.z = cur->z;
                }
                NuSpecialSetDrawPos(&special, &pos);
            }
        }
    }
    return 1;
}

AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);

numtx_s *NuSpecialGetMtx(nuhspecial_s *special);

// FUNCTION: LEGOINDY 0x0046a780
i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *node_name = 0;
    char *path_name = 0;
    char *platform_name = 0;
    AIPATH_s *path = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuhspecial_s special;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node");
            if (s != 0) {
                node_name = s + NuStrLen("node") + 1;
            } else if ((s = NuStrIStr(args[i], "path")) != 0) {
                path_name = s + NuStrLen("path") + 1;
            } else if ((s = NuStrIStr(args[i], "platform")) != 0) {
                platform_name = s + NuStrLen("platform") + 1;
            }
        }
        if (path_name != 0) {
            path = AISysFindPath(sys, path_name);
        }
        if (node_name != 0) {
            AIPATHNODE_s *node = AIPathFindNode(sys, path, node_name);
            if (node != 0) {
                NuSpecialFind(world->scn140, &special, platform_name, 0);
                if (NuSpecialExistsFn(&special) != 0) {
                    node->platform = special;
                    node->on_platform = 1;
                    NuVecInvMtxTransform(&node->platform_pos, &node->pos, NuSpecialGetMtx(&special));
                } else {
                    memset(&node->platform, 0, sizeof(node->platform));
                    node->on_platform = 0;
                }
            }
        }
    }
    return 1;
}

struct PLAYERITEMTYPE_s {
    u8 pad0[0x40];
    f32 f40; // 0x40
};

struct GoToLevelPathCnx_s {
    u8 pad0[0x28];
};

struct GoToLevelPathPath_s {
    u8 pad0[0x80];
    GoToLevelPathCnx_s *connections; // 0x80
};

struct GoToLevelPathNode_s {
    char *name;  // 0x00
    nuvec_s pos; // 0x04
    u8 pad10[0x14 - 0x10];
    f32 radius_sqr; // 0x14
    u8 pad18[0x2b - 0x18];
    u8 runtime_flags; // 0x2b
    u16 connection;   // 0x2c
};

void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *pos, GoToLevelPathCnx_s *cnx, i32 a);

struct GoOrigNode_s {
    u8 pad0[4];
    nuvec_s pos; // 0x04
    u8 pad10[0x14 - 0x10];
    f32 radius_sqr; // 0x14
    u8 pad18[0x2b - 0x18];
    u8 runtime_flags; // 0x2b
    u16 connection;   // 0x2c
    u8 pad2e[0x5c - 0x2e];
};

struct GoOrigCnx_s {
    u8 pad0[0x10];
    u8 node_index0; // 0x10
    u8 pad11;
    i16 rotation; // 0x12
    u8 pad14[0x1c - 0x14];
    f32 horizontal_distance; // 0x1c
    u8 pad20[0x28 - 0x20];
};

struct GoOrigPath_s {
    u8 pad0[0x10];
    u8 node_count; // 0x10
    u8 flags;      // 0x11
    u8 pad12[0x7c - 0x12];
    GoOrigNode_s *nodes;      // 0x7c
    GoOrigCnx_s *connections; // 0x80
};

struct GoOrigSysPathSys_s {
    u8 pad0[8];
    GoOrigPath_s *active_path; // 0x08
};

struct GoOrigSys_s {
    u8 pad0[0x21c];
    GoOrigSysPathSys_s *path_sys; // 0x21c
    u8 pad220[0x224 - 0x220];
    u8 *creatures; // 0x224
};

// FUNCTION: LEGOINDY 0x0045ced0
i32 Action_GoToOriginalPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    nuvec_s difference;
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    GoOrigSys_s *gsys = (GoOrigSys_s *)sys;
    if (gsys == NULL || gsys->path_sys == NULL || !(obj->flags1f8 & 0x400) || obj->b3c8 == 0xff) {
        return 0;
    }
    GoOrigPath_s *original_path = *(GoOrigPath_s **)(gsys->creatures + packet->origin_index * 0xa8 + 0x30);
    GoOrigPath_s *current_path = (GoOrigPath_s *)packet->path_set;
    if (flags != 0) {
        if (current_path == original_path) {
            return 1;
        }
        for (i32 i = 0; i < argc; i++) {
            if (AIActionParseSpeedFn != NULL) {
                AIActionParseSpeedFn(args[i], &packet->goal_speed_mode);
            }
        }
        current_path = (GoOrigPath_s *)packet->path_set;
        *(void **)((u8 *)packet + 0x180) = NULL;
        if (current_path == NULL) {
            return 0;
        }
        if (current_path != gsys->path_sys->active_path || packet->path_node == NULL || (original_path->flags & 2) == 0) {
            return 0;
        }
        for (i32 n = 0; n < original_path->node_count; n++) {
            GoOrigNode_s *node = &original_path->nodes[n];
            if (node->runtime_flags & 1) {
                process->action_data_3 = node;
                AISysCharacterSetPath(packet, (SetPathAIPath_s *)packet->path_set);
                process->path_info.connection = (AIPATHCNX_s *)&gsys->path_sys->active_path->connections[node->connection];
                *(u16 *)((u8 *)process + 0x92) |= 1;
                process->path_info.direction = 0;
                GoOrigCnx_s *cnx = (GoOrigCnx_s *)process->path_info.connection;
                GoOrigNode_s *target = &((GoOrigPath_s *)process->path_info.path)->nodes[cnx->node_index0];
                difference.x = node->pos.x - target->pos.x;
                difference.z = node->pos.z - target->pos.z;
                NuVecRotateY(&difference, &difference, -cnx->rotation);
                process->path_info.dist = difference.z / ((GoOrigCnx_s *)process->path_info.connection)->horizontal_distance;
                process->path_info.width = difference.x;
                AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1, packet->movement_param);
                return 0;
            }
        }
        return 1;
    }
    GoOrigNode_s *node = (GoOrigNode_s *)process->action_data_3;
    if (node == NULL) {
        return 0;
    }
    f32 distance = NuVecXZDistSqr(&packet->pd0->pos5c, &node->pos, &difference);
    if (distance < node->radius_sqr) {
        memset(&packet->path_set, 0, 0x1c);
        AISysCharacterSetPath(packet, (SetPathAIPath_s *)original_path);
        AISysCharacterSetPathCnx(packet, &packet->pd0->pos5c, *(GoToLevelPathCnx_s **)((u8 *)packet + 0x1d4), 0);
        return 1;
    }
    AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1, packet->movement_param);
    return 0;
}

void oneAtOnce_SetAttackersPerRow(i32 count);

// FUNCTION: LEGOINDY 0x00467a50
i32 Action_SetAO_AttackersPerRow(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "num");
                if (s != 0) {
                    oneAtOnce_SetAttackersPerRow((i32)AIParamToFloat(process, s + 4));
                }
            }
        }
    }
    return 1;
}

void oneAtOnce_SetNumAttackers(i32 count);

// FUNCTION: LEGOINDY 0x004679b0
i32 Action_SetAO_MaxAttackers(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "max");
                if (s != 0) {
                    oneAtOnce_SetNumAttackers((i32)AIParamToFloat(process, s + 4));
                }
            }
        }
    }
    return 1;
}

numtx_s *NuCameraGetMtx(void);

void SetHeadTarget(GameObject_s *obj, nuvec_s *target, i32 a, f32 b, f32 c, f32 d);

// FUNCTION: LEGOINDY 0x00461ab0
i32 Action_FaceCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if (NuStrICmp("look_at_camera", args[i]) == 0) {
                process->hold_special_button = 1;
            } else if ((s = NuStrIStr(args[i], "mintime")) != 0) {
                min_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "maxtime")) != 0) {
                max_time = AIParamToFloatEx(packet, process, s + 8);
            } else {
                process->action_timer = AIParamToFloat(process, args[i]);
            }
        }
        if (process->action_timer == 0.0f && max_time > min_time) {
            process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
    }
    numtx_s *cam = NuCameraGetMtx();
    if (cam != 0) {
        packet->look_target = (nuvec_s *)&cam->m30;
        if (process->hold_special_button != 0) {
            SetHeadTarget(obj, obj->look_target, 7, 1.0f, 0.0f, 0.0f);
        }
    }
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

// FUNCTION: LEGOINDY 0x0045b630
i32 Action_JudderGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 amount = 0.1f;
    i32 axis = 0;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if (NuStrIStr(args[i], "axis=x") != 0) {
                axis = 0;
            } else if (NuStrIStr(args[i], "axis=y") != 0) {
                axis = 1;
            } else if (NuStrIStr(args[i], "axis=z") != 0) {
                axis = 2;
            } else if ((s = NuStrIStr(args[i], "time")) != 0) {
                amount = AIParamToFloat(process, s + 5);
            }
        }
        if (axis == 2 && qrand() < 0x8000) {
            amount = -amount;
        }
        GameCam_Judder(g_unk00933024, amount, axis, 0);
    }
    return 1;
}

struct SPECIALROUTE_s {
    u8 pad0[0x18];
    unsigned __int64 users;       // 0x18
    unsigned __int64 saved_users; // 0x20
};

struct Unklb1x0045bd40SplinePos {
    char pad0[0x20];
};

void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count, f32 repeat_delay, nuvec_s *pos);

// FUNCTION: LEGOINDY 0x0045fbb0
i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 start_delay = 0.0f;
    f32 repeat_delay = 0.0f;
    nuvec_s pos;
    pos.x = 1000000000.0f;
    pos.y = 1000000000.0f;
    pos.z = 1000000000.0f;
    char play_count = 1;
    char *name = 0;
    nuvec_s *pos_ptr = 0;
    if (flags == 0) {
        return 1;
    }
    for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
            name = s + 5;
        } else if ((s = NuStrIStr(args[i], "playcount=")) != 0) {
            play_count = (char)AIParamToFloat(process, s + 10);
        } else if ((s = NuStrIStr(args[i], "repdelay=")) != 0) {
            repeat_delay = AIParamToFloat(process, s + 9);
        } else if ((s = NuStrIStr(args[i], "startdelay=")) != 0) {
            start_delay = AIParamToFloat(process, s + 11);
        } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
            pos.x = AIParamToFloat(process, s + 2);
        } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
            pos.y = AIParamToFloat(process, s + 2);
        } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
            pos.z = AIParamToFloat(process, s + 2);
        } else if ((s = NuStrIStr(args[i], "character_pos=")) != 0) {
            pos_ptr = &GetNamedGameObject(sys, s + 14)->v80;
        }
    }
    if (pos_ptr == 0 && pos.x != 1000000000.0 && pos.y != 1000000000.0 && pos.z != 1000000000.0) {
        pos_ptr = &pos;
    }
    if (name != 0) {
        PlayRepeatSfx(name, -1, start_delay, play_count, repeat_delay, pos_ptr);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00462130
i32 Action_SpinOnSpot(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 min_time = 0.0f;
    f32 max_time = 0.0f;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "mintime=");
            if (s != 0) {
                min_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "maxtime=")) != 0) {
                max_time = AIParamToFloatEx(packet, process, s + 8);
            } else if ((s = NuStrIStr(args[i], "time=")) != 0) {
                process->action_timer = AIParamToFloatEx(packet, process, s + 5);
            } else if ((s = NuStrIStr(args[i], "rot_rate=")) != 0) {
                process->action_data_4 = (f32)(i32)(AIParamToFloatEx(packet, process, s + 9) * 182.04444885253906);
            }
        }
        if (min_time != max_time) {
            process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
        }
        process->action_data_6 = obj->u246;
    }
    process->action_data_6 += (i16)(process->action_data_4 * time);
    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    NuVecRotateY(&process->action_pos, &process->action_pos, process->action_data_6);
    NuVecAdd(&process->action_pos, &process->action_pos, &obj->v80);
    packet->look_target = &process->action_pos;
    if (process->action_timer > 0.0f) {
        process->action_timer -= time;
        if (process->action_timer <= 0.0f) {
            process->action_timer = 0.0f;
            return 1;
        }
    }
    return 0;
}

struct AITRIGGERTARGET_s {
    u8 pad0[0x10];
    nuvec_s position; // 0x10
    u8 pad1c[4];
    AIPATHINFO path; // 0x20
    u8 padpath[0x44 - 0x20 - sizeof(AIPATHINFO)];
};

// 0x254-byte trigger sets at WORLDINFO_s::ai_trigger_set_sys.
struct AITRIGGERSET_s {
    u8 pad0[4];
    GIZMO_s *triggers[8];         // 0x04
    AITRIGGERTARGET_s targets[8]; // 0x24
    u8 pad244[0x24c - 0x244];
    u8 trigger_count; // 0x24c
    u8 pad24d[0x250 - 0x24d];
    u16 flags; // 0x250
    u8 pad252[0x254 - 0x252];
};

struct AITRIGGERSETSYS_s {
    AITRIGGERSET_s sets[32];
    i8 assigned_set[64];     // 0x4a80, by object index
    i8 assigned_trigger[64]; // 0x4ac0
};

struct Unk00ad1c60 {
    u8 unk0;
    u8 busy; // 0x01
    u8 pad2[0x10 - 2];
    GIZMOBLOWUP_s *blowup; // 0x10
    nuvec_s position;      // 0x14
};

// GIZLEVER view for Action_PullLever.
struct Unklb1x0046a0b0Lever {
    u8 pad0[0x40];
    nuvec_s floor_position; // 0x40
    u8 pad4c[0x68 - 0x4c];
    nuvec_s position; // 0x68
    u8 pad74[0x78 - 0x74];
    f32 pull_progress; // 0x78
    u8 pad7c[0x8e - 0x7c];
    u16 animation_frame; // 0x8e
    u8 pad90[0x94 - 0x90];
    u16 flags94; // 0x94
};

// GIZPANEL view for Action_UsePanel.
struct Unklb1x0046a3c0Panel {
    u8 pad0[0x50];
    nuvec_s position; // 0x50
    u8 pad5c[0x62 - 0x5c];
    u8 flags62; // 0x62, bit 1: output (used)
    u8 pad63;
    nuvec_s floor_position; // 0x64
};

void AddGameMsgCount(nuvec_s *pos, i32 count, i32 total, u8 red, u8 green, u8 blue, f32 scale);

// FUNCTION: LEGOINDY 0x00465dd0
i32 Action_AddGameMsgCount(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 count = 0;
    i32 total = 0;
    u8 red = 0;
    u8 green = 0;
    u8 blue = 0;
    nuvec_s *pos = 0;
    GameObject_s *obj = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if (NuStrICmp("mypos", args[i]) == 0 && obj != 0) {
                pos = &obj->v80;
            } else if ((s = NuStrIStr(args[i], "total=")) != 0) {
                total = (i32)AIParamToFloat(process, s + 6);
            } else if ((s = NuStrIStr(args[i], "count=")) != 0) {
                count = (i32)AIParamToFloat(process, s + 6);
            } else if ((s = NuStrIStr(args[i], "messageval=")) != 0) {
                GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, s + 11, 0);
                if (msg != 0) {
                    count = (i32)msg->value;
                }
            } else if ((s = NuStrIStr(args[i], "Red=")) != 0) {
                red = (u8)AIParamToFloat(process, s + 4);
            } else if ((s = NuStrIStr(args[i], "Green=")) != 0) {
                green = (u8)AIParamToFloat(process, s + 6);
            } else if ((s = NuStrIStr(args[i], "Blue=")) != 0) {
                blue = (u8)AIParamToFloat(process, s + 5);
            }
        }
        if (count != 0 && count <= total) {
            AddGameMsgCount(pos, count, total, red, green, blue, 0.75f);
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00456970
i32 Action_SetControlSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        obj->control_rotational = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "rotational") == 0) {
                obj->control_rotational = 1;
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x004590f0
i32 Action_CopyMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *from = 0;
    char *to = 0;
    if (flags != 0 && gizaimessagesys != 0 && argc > 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "from=");
            if (s != 0) {
                from = s + 5;
            } else if ((s = NuStrIStr(args[i], "to=")) != 0) {
                to = s + 3;
            }
        }
        if (from != 0 && to != 0) {
            GIZAIMESSAGE_s *src = CheckGizAIMessage(gizaimessagesys, from, 0);
            GIZAIMESSAGE_s *dst = CheckGizAIMessage(gizaimessagesys, to, 0);
            if (src != 0 && dst != 0) {
                dst->value = src->value;
            }
        }
    }
    return 1;
}

struct DOOR_s {
    u8 pad0[0xfb];
    u8 locked; // 0xfb, Action_ActivateDoor: set from "FALSE"
};

struct CreateCreaturesLedge_s {
    u8 pad0[8];
    nuvec_s position; // 0x08
    u8 pad14[0x44 - 0x14];
    u16 angle; // 0x44
};
