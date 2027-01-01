// legogame/unk_00458eb0.cpp: ported from lb1.

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/addpart_unk.h"

// Most actions inline this; some (Action_AddPartDebris) call the out-of-line
// GetNamedGameObject at 0x44c930 instead.
extern "C" GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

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

struct GIZAIMESSAGE_s {
    u8 pad0[0x28];
    f32 value; // 0x28
};

extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;
struct WORLDINFO_s;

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

i32 PARTLookupType(char *name);

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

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

i32 GizmoBlowupTypeGetIndexFromName(WORLDINFO_s *world, char *name);

void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

struct AILOCATOR_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 angle;        // 0x1c
    u8 pad1e[2];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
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

i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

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

int NuSpecialExistsFn(nuhspecial_s *sp);
void Jump_CalcLaunchVel(nuvec_s *out, nuvec_s *from, nuvec_s *to, nuvec_s *vel, f32 speed, f32 gravity);
extern "C" GameObject_s *player;
extern f32 ForceThrowSpeed;
extern "C" f32 GameDeflectPartGravity;

// PART view for GuidedMissile_Move (LB1 PART_s is 0x250 bytes; offsets from
// the disassembly).
struct Unk0045ef10Part {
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
    void (*move)(Unk0045ef10Part *part, f32 time); // 0x34
    void (*deflect)(Unk0045ef10Part *part);        // 0x38
    u32 pad3c;
    void (*collide)(PART_s *part);                // 0x40
    void (*kill)(Unk0045ef10Part *part, i32 why); // 0x44
    u32 pad48[(0x9c - 0x48) / 4];
    f32 time_step; // 0x9c
    u32 pada0[(0xd0 - 0xa0) / 4];
    f32 model_scale; // 0xd0
    u32 padd4;
};

extern "C" AddPartParams Default_ADDPART;
extern "C" f32 FRAMETIME;
extern "C" void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *part);
extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_AddPart(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        nuhspecial_s special;
        nuvec_s pos;
        memset(&special, 0, sizeof(special));
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name");
            if (s != 0) {
                NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
            } else if ((s = NuStrIStr(args[i], "x")) != 0) {
                pos.x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y")) != 0) {
                pos.y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z")) != 0) {
                pos.z = AIParamToFloat(process, s + 2);
            }
        }
        if (NuSpecialExistsFn(&special) != 0) {
            nuvec_s vel;
            numtx_s mtx;
            Jump_CalcLaunchVel(&vel, &pos, &player->v80, &player->velocity, ForceThrowSpeed, GameDeflectPartGravity);
            NuMtxSetTranslation(&mtx, &pos);
            ADDPART_s part = (*(ADDPART_s *)&Default_ADDPART);
            part.f14 = 0.1f;
            part.f18 = 0.1f;
            part.gravity = GameDeflectPartGravity;
            part.time_step = FRAMETIME;
            part.matrix = &mtx;
            part.velocity = &vel;
            part.special = &special;
            part.flags = 0x29b;
            part.collide = PartCollide_3D;
            AddPart((AddPartParams *)&part);
            NewRumble(player->p112c->pad, 0.5f, 0);
        }
    }
    return 1;
}

int NuSpecialExistsFn(nuhspecial_s *sp);
void Jump_CalcLaunchVel(nuvec_s *out, nuvec_s *from, nuvec_s *to, nuvec_s *vel, f32 speed, f32 gravity);
extern "C" GameObject_s *player;
extern f32 ForceThrowSpeed;
extern "C" f32 GameDeflectPartGravity;

extern "C" AddPartParams Default_ADDPART;
extern "C" f32 FRAMETIME;
void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *part);
extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);
