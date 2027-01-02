// gameapi/bolts_unk.cpp: ported from lb1.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct nufpar_s NUFPAR;

#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
i32 g_unk00934f14 = -1;
f32 BoltShootParameter = 0.1f;

// The keyword parsers' view of a bolt type (PC layout).
struct BoltTypeKw_s {
    char name[16];     // 0x00
    f32 speed;         // 0x10
    f32 duration;      // 0x14
    f32 gravity;       // 0x18
    f32 radius;        // 0x1c
    f32 scale;         // 0x20
    f32 scaletime;     // 0x24
    i16 debris_shoot;  // 0x28
    i16 debris_hit[3]; // 0x2a
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];           // 0x32
    u16 debris_moving_count[2];     // 0x36
    i16 part_hit;                   // 0x3a
    u8 damage;                      // 0x3c
    i8 reflect_type;                // 0x3d
    i32 rand_angle;                 // 0x40
    void (*fn[5])(struct bolt_s *); // 0x44, callbacks (BoltSys_FixUpBoltTypes)
    char *sfx_shoot_name;           // 0x58
    char *sfx_hit_name;             // 0x5c
    u64 flags;                      // 0x60
    i16 sfx_shoot;                  // 0x68
    i16 sfx_hit;                    // 0x6a
    nuhspecial_s obj;               // 0x6c
    nuhspecial_s glow_obj;          // 0x78
    nuhspecial_s ref_obj;           // 0x84
    nuhspecial_s ref_glow_obj;      // 0x90
    nuhspecial_s shadow_obj;        // 0x9c
};

struct BTSys_s {
    BoltTypeKw_s *types; // 0x00
    i32 count;           // 0x04
    void (*stop_targeting)(struct GameObject_s *, NUVEC *);
    void (*debris)(BOLT *, NUVEC *, i32, NUVEC *, i32);     // 0x0c
    void (*shoot_origin)(struct gameobject_s *, NUVEC *);   // 0x10
    u16 (*shoot_direction)(struct gameobject_s *, NUVEC *); // 0x14
    i32 (*hit_part)(struct bolt_s *, void *);               // 0x18
    i32 (*alternate_fire)(struct BoltObj_s *, i32);         // 0x1c
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

struct BoltTypeKw_s;
struct BoltObj_s;

typedef i32 NUANG;

struct BoltModel_s {
    u8 pad0[0x10 - 0x0];
    void *points_of_interest[1]; // 0x10
};

struct BoltGameChar_s {
    u8 pad0[0xf0 - 0x0];
    u32 flags_13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags_148; // 0xf8
    u8 padfc[0x15a - 0xfc];
    i16 sfx_shoot; // 0x15a
    u8 pad15c[0x19c - 0x15c];
    i8 weapon_joints[4];       // 0x19c
    i8 weapon_shoot_joints[4]; // 0x1a0
};

struct BoltCharData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    BoltGameChar_s *game_character; // 0x24
};

struct BoltObj_s {
    u8 pad0[0x50 - 0x0];
    BoltModel_s *model;        // 0x50
    BoltCharData_s *char_data; // 0x54
    u8 pad58[0x68 - 0x58];
    NUVEC velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xac - 0x8c];
    f32 collision_radius; // 0xac
    u8 padb0[0x178 - 0xb0];
    NUVEC bbox_min; // 0x178
    NUVEC bbox_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 bounds_radius;      // 0x1dc
    f32 bounds_half_height; // 0x1e0
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 floor_height; // 0x21c
    f32 f220;         // 0x220
    u8 pad224[0x246 - 0x224];
    u16 yaw; // 0x246
    u8 pad248[0x24c - 0x248];
    u8 player_index; // 0x24c
    u8 pad24d[0x254 - 0x24d];
    u8 model_draw_result; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 pad258[0x964 - 0x258];
    f32 f964; // 0x964
    u8 pad968[0x9ba - 0x968];
    u16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 character_context; // 0x9c5
    u8 pad9c6[0xb14 - 0x9c6];
    NUVEC hand_position; // 0xb14
    u8 padb20[0xb80 - 0xb20];
    NUMTX locator_matrices[16]; // 0xb80
    u8 padf80[0x10f0 - 0xf80];
    NUVEC attack_target_position; // 0x10f0
    NUVEC attack_target_velocity; // 0x10fc
    u8 pad1108[0x1140 - 0x1108];
    struct BoltObj_s *parent; // 0x1140
    u8 plb1x_ad1_15c[4];
    struct BoltObj_s *f1148; // 0x1148
    u8 plb1x_ad1_164[0x11f4 - 0x1164];
    f32 hit_cooldown[5]; // 0x11dc
    u8 pad11f0[0x1288 - 0x11f0];
    u32 flags_130c; // 0x1288
    u32 flags_1310; // 0x128c
    u8 pad1290[0x1297 - 0x1290];
    u8 shot_flags; // 0x1297
    u8 pad1298[0x12a5 - 0x1298];
    i8 item_ix; // 0x12a5
    u8 pad12a6[0x12e0 - 0x12a6];
    NUVEC script_target_position;          // 0x12e0
    NUVEC previous_script_target_position; // 0x12ec
    u8 pad12f8[0x1334 - 0x12f8];
    struct BoltObj_s *aim_target; // 0x1334
    u8 pad1338[0x136c - 0x1338];
    u32 portal_flags; // 0x136c
    u32 flags_1410;   // 0x1370
    u8 pad1374[0x1384 - 0x1374];
    u8 use_action; // 0x1384
    u8 pad1385[0x13c8 - 0x1385];
    NUVEC facing_direction; // 0x13c8
    u8 pad13d4[0x14ac - 0x13d4];
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x14fa - 0x14b0];
    u16 shadow_pitch; // 0x14fa
    u16 shadow_roll;  // 0x14fc
    u8 pad14fe[0x1518 - 0x14fe];
    i16 level_object_index; // 0x1518
    u8 pad151a[0x151e - 0x151a];
    u8 movement_mode;      // 0x151e
    u8 reflection_enabled; // 0x151f
    u8 pad1520[0x15b0 - 0x1520];
};

struct BoltSlotFind {
    u8 pad0[0x4 - 0x0];
    void *owner;
    u8 pad8[0x88 - 0x8];
    nuvec_s pos;
    u8 pad94[0x106 - 0x94];
    u8 active;
    u8 type;
    u8 pad108[0x140 - 0x108];
};

struct Unk5cd8f0Inner {
    char pad0[0x24c];
    u8 kind;
};

struct Unk5cd8f0Obj {
    u32 f0;
    Unk5cd8f0Inner *inner;
};

i32 Unk_005cd8f0(Unk5cd8f0Obj *o) {
    Unk5cd8f0Inner *p = o->inner;
    if (p) {
        u8 k = p->kind;
        if (k == 0) {
            return 4;
        }
        if (k == 1) {
            return 5;
        }
    }
    return 3;
}

extern "C" PART_s *Part;
extern i32 MAXPARTS;
struct BOLTSYS;
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
extern BOLTSYS *BoltSys;
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float scale_a, nuvec_s *position_b, float radius_b, float scale_b);
extern "C" void Bolt_PlayHitSfx(BOLT *bolt);
extern "C" void KillPart(PART_s *part, i32 reason);

// from lb1 gameapi/bolts_unk.cpp
PART_s *Bolt_HitParts(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, i32 reason) {
    PART_s *part = Part;
    i32 i;
    i32 point;

    for (i = 0; i < MAXPARTS; ++i, ++part) {
        if (!((*(u8 *)&part->flags148) & 1)) {
            continue;
        }
        if (!(part->flags10c & 0x08000000) && (part->flags10c & 0xa) != 0xa) {
            continue;
        }
        if (part->collision_max.x < minimum->x || part->collision_min.x > maximum->x || part->collision_max.z < minimum->z ||
            part->collision_min.z > maximum->z || part->collision_max.y < minimum->y || part->collision_min.y > maximum->y) {
            continue;
        }
        for (point = 2; point >= 0; --point) {
            if ((bolt->flags & 0x200) && point != 1) {
                continue;
            }
            if (SphereSphereOverlapScaleY(&part->pos, part->collision_radius, part->collision_radius, &points[point], radius, radius)) {
                ((BTSys_s *)BoltSys)->debris(bolt, points, point, &part->v80, 0);
                Bolt_PlayHitSfx(bolt);
                if (bolt->owner && (((GameObject_s *)bolt->owner)->flags1fc & 1)) {
                    NewRumble(*(nupad_s **)((GameObject_s *)bolt->owner)->p112c, 0.7f, 0);
                }
                bolt->active = 0;
                if (bolt->type) {
                    void (*end_callback)(BOLT *) = bolt->type->fn[2];
                    if (end_callback) {
                        end_callback(bolt);
                    }
                }
                if (((BTSys_s *)BoltSys)->hit_part && ((BTSys_s *)BoltSys)->hit_part(bolt, part) == 1) {
                    return part;
                }
                KillPart(part, reason);
                return part;
            }
        }
    }
    return NULL;
}

struct APIDEBRISSYS_s;
struct partdebrissys_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, NUVEC *position);
void AddPartDebris(partdebrissys_s *sys, i32 index, NUVEC *position);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

void Bolt_Debris_Default(BOLT *bolt, NUVEC *points, i32 point, NUVEC *unused_a, i32 unused_b) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < 3; i++) {
        if (bolt->flags & 0x40000200) {
            if (point == -1) {
                if (i != 1) {
                    continue;
                }
            } else if (point != i) {
                continue;
            }
        } else if (point != -1 && point != i) {
            continue;
        }
        AddGameDebris((APIDEBRISSYS_s *)world->p138, bolt->debris_hit, &points[i]);
    }
    if (bolt->part_hit != -1) {
        AddPartDebris(*(partdebrissys_s **)((u8 *)world + 0x13c), bolt->part_hit, &bolt->position);
    }
}

struct BOLTSYS;
extern BOLTSYS *BoltSys;
i32 GetSfxId(char *name);
void Bolt_Debris_Default(BOLT *bolt, NUVEC *points, i32 point, NUVEC *unused_a, i32 unused_b);
extern "C" void Bolt_GetShootOrigin_Default(struct gameobject_s *object, NUVEC *position);
extern "C" u16 Bolt_GetShootDirection_Default(struct gameobject_s *shooter, NUVEC *direction);

// from lb1 gameapi/bolts_unk.cpp
void BoltSys_Init(BTSys_s *system) {
    for (i32 i = 0; i < system->count; i++) {
        system->types[i].sfx_shoot = -1;
        if (system->types[i].sfx_shoot_name != 0) {
            system->types[i].sfx_shoot = GetSfxId(system->types[i].sfx_shoot_name);
        }
        system->types[i].sfx_hit = -1;
        if (system->types[i].sfx_hit_name != 0) {
            system->types[i].sfx_hit = GetSfxId(system->types[i].sfx_hit_name);
        }
    }
    BoltSys = (BOLTSYS *)system;
    if (((BTSys_s *)BoltSys)->debris == 0) {
        ((BTSys_s *)BoltSys)->debris = Bolt_Debris_Default;
    }
    if (((BTSys_s *)BoltSys)->shoot_origin == 0) {
        ((BTSys_s *)BoltSys)->shoot_origin = Bolt_GetShootOrigin_Default;
    }
    if (((BTSys_s *)BoltSys)->shoot_direction == 0) {
        ((BTSys_s *)BoltSys)->shoot_direction = Bolt_GetShootDirection_Default;
    }
}

struct Unk5e95a0Data {
    u8 pad0[0x2a];
    i16 effects[3];
    u8 pad30[0x38 - 0x30];
    u16 part;
};

struct Unklb1x_5e9_5a0 {
    Unk5e95a0Data *data;
    u8 pad4[0x88 - 4];
    nuvec_s partpos;
    u8 pad94[0xf0 - 0x94];
    u64 flags;
};

struct BoltFlagName_s {
    char *name;
    u32 pad4;
    u64 flag;
};

struct BTWorld_s {
    u8 pad0[0x138];
    i32 i138; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2ad8 - 0x144];
    struct GIZMOSYS_s *gizmo_sys_2ad8;
    u8 pad2adc[0x2b0c - 0x2adc];
    struct GIZMOSYS_s *gizmo_sys; // 0x2b0c

    union {
        struct {
            u8 pad2b10[0x4c28 - 0x2b10];
            BoltTypeKw_s bolt_types[8];
        };

        struct {
            u8 pad2b10_4bf8[0x20e8];
            BoltTypeKw_s bolt_types_4bf8[8];
        };
    }; // 0x4c28
};

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
    char *name;                     // 0x00
    i32 *id;                        // 0x04, receives the type id
    void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

// Raw view of the per-character runtime data (0x240 bytes).
struct BTCharData_s {
    u8 pad000[0x1c4];
    i16 bolt_type;        // 0x1c4, resolved id
    i16 bolt_type_config; // 0x1c6
    u8 pad1c8[0x240 - 0x1c8];
};

struct BTVec_s {
    i32 x, y, z;
};

// Raw view of GameObject_s for the default shoot origin.
struct BTObject_s {
    u8 pad00[0x5a];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    BTVec_s collision_position; // 0x80
    u8 pad8c[0xb0 - 0x8c];
    f32 collision_height; // 0xb0
};

extern "C" void EdFileSwapEndianess16(void *data);

// PCByteCopy is known not to throw here: the original keeps the write offset in
// registers across the copies.
extern "C" void PCByteCopy(void *destination, const void *source, u32 count) throw();

extern "C" void EdFileSwapEndianess32(void *data);

struct Unk_lb1x005e9af0_s {
    Unk_lb1x005e9af0_s *Get();
};

// One pooled network message buffer; `references` is the use count that
// NETMESSAGE's constructor claims and destructor drops.
struct NETMESSAGE_DATA {
    u8 bytes[0x4b0];
    u32 references; // 0x4b0

    i32 IsReferenced() const;
    void ResetReferences();
    ~NETMESSAGE_DATA();

    u8 *GetBytes();
    NETMESSAGE_DATA *AcquireFirstReference();
    void DropReference();
};

struct NETMESSAGE_POOL {
    NETMESSAGE_DATA items[4];

    NETMESSAGE_DATA *Allocate();
};

extern NETMESSAGE_POOL g_unk00acd560;

struct NETMESSAGE {
    NETMESSAGE_DATA *data; // 0x0
    u32 read;              // 0x4
    u32 write;             // 0x8

    NETMESSAGE(u32 offset);
    ~NETMESSAGE();
    void Write16(const u16 &value);
    void Write32(const i32 &value);
    void Read16(u16 &value);
    void Read32(i32 &value);
    void ReadS16(i16 &value);
    void Write(const void *src, i32 size, i32 count);
    void Read(void *dst, i32 size, i32 count);
};

u8 *NETMESSAGE_DATA::GetBytes() {
    return bytes;
}

struct BoltPart_s {
    u8 pad0[0x30 - 0x0];
    NUVEC position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    NUVEC velocity;      // 0x80
    NUVEC collision_min; // 0x8c
    NUVEC collision_max; // 0x98
    u8 pada4[0xe4 - 0xa4];
    f32 collision_radius; // 0xe4
    u8 pade8[0x110 - 0xe8];
    u32 flags; // 0x110
    u8 pad114[0x14c - 0x114];
    u8 active; // 0x14c
    u8 pad14d[0x250 - 0x14d];
};
struct nupad_s;

struct BoltPad_s {
    nupad_s *pad; // 0x00
};

struct BoltPlayerRef_s {
    u8 pad0[0x1114 - 0x0];
    BoltPad_s *pad1114; // 0x1114
};

struct BoltTerSurface_s {
    u32 pad0;
    u32 flags; // 0x4
    u32 pad8[5];
};

struct BoltBlowup_s {
    u8 pad0[0xa4];
    u32 flags; // 0xa4
    i16 f0a8;  // 0xa8
};

struct BoltOwner_s {
    u8 pad0[0x1114 - 0x0];
    BoltPad_s *pad1114; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    struct GAMEPAD_s *pad112c;
    u8 pad1130[0x1140 - 0x1130];
    i32 f1140; // 0x1140
};

struct BoltLevel_s {
    u8 pad0[0xd0];
    f32 reflection_y; // 0xd0
};

struct BoltWorld_s {
    u8 pad0[0x12c];
    BoltLevel_s *level; // 0x12c
};

struct BoltCInfo_s {
    u8 pad0[8];
    u64 flags; // 0x08
};
struct nupad_s;

// View of the struck object.
struct BoltHitChar_s {
    u8 pad0[0x54 - 0x0];
    f32 walk_speed; // 0x54
    u8 pad58[0xf8 - 0x58];
    u8 flags_148; // 0xf8
    u8 padf9[0xfc - 0xf9];
};

struct BoltHitData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    BoltHitChar_s *game_character; // 0x24
};

struct BoltHitModel_s {
    u8 pad0[0xc];
    void **model_data_b; // 0x0c
};

struct BoltHitObj_s {
    u8 pad0[0x50 - 0x0];
    BoltHitModel_s *model;    // 0x50
    BoltHitData_s *char_data; // 0x54
    u8 pad58[0x68 - 0x58];
    NUVEC velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    f32 scaled_radius; // 0xa4
    u8 pada8[0x1f8 - 0xa8];
    u32 flags_1f8; // 0x1f8
    u32 flags_1fc; // 0x1fc
    u8 pad200[0x257 - 0x200];
    u8 dead; // 0x257
    u8 pad258[0x9c5 - 0x258];
    i8 character_context; // 0x9c5
    u8 pad9c6[0x9d0 - 0x9c6];
    u8 jump_flags; // 0x9d0
    u8 pad9d1[0x1114 - 0x9d1];
    nupad_s **pad; // 0x1114
    u8 pad1118[0x1140 - 0x1118];
    void *rider; // 0x1140
    u8 plb1x_ad1_15c[0x1160 - 0x115c];
    BoltObj_s *ignored_owner; // 0x1148
    u8 plb1x_ad1_164[0x11cc - 0x1164];
    f32 shield_scale; // 0x11b4
    u8 plb1x_ad1_1d0[0x1418 - 0x11d0];
    u32 flags_1418; // 0x1400
    u8 pad1404[0x1568 - 0x1404];
    u8 flags_1580; // 0x1568
    u8 pad1569[0x15af - 0x1569];
    u8 current_hp; // 0x15af
};

struct BoltCtxEntry_s {
    u32 id;
    u32 flags; // 0x4
};
struct GIZMOSYS_s;

struct BoltItemType_s {
    u8 pad0[0xea];
    i16 sfx_shoot; // 0xea
};
struct GIZMOSYS_s;

struct Unk_005cdc80_s {
    Unk_005cdc80_s *Get();
};

Unk_005cdc80_s *Unk_005cdc80_s::Get() {
    return this;
}

void NETMESSAGE::Write16(const u16 &value) {
    if (data != 0) {
        PCByteCopy(data->GetBytes() + write, &value, 2);
        EdFileSwapEndianess16(data->GetBytes() + write);
        write += 2;
    }
}

void NETMESSAGE::Write32(const i32 &value) {
    if (data != 0) {
        PCByteCopy(data->GetBytes() + write, &value, 4);
        EdFileSwapEndianess32(data->GetBytes() + write);
        write += 4;
    }
}

void NETMESSAGE::Read16(u16 &value) {
    if (data != 0) {
        PCByteCopy(&value, data->GetBytes() + read, 2);
        EdFileSwapEndianess16(&value);
        read += 2;
    }
}

void NETMESSAGE::Read32(i32 &value) {
    if (data != 0) {
        PCByteCopy(&value, data->GetBytes() + read, 4);
        EdFileSwapEndianess32(&value);
        read += 4;
    }
}

void NETMESSAGE::ReadS16(i16 &value) {
    if (data != 0) {
        PCByteCopy(&value, data->GetBytes() + read, 2);
        EdFileSwapEndianess16(&value);
        read += 2;
    }
}

struct Unk_005cdda0_s {
    Unk_005cdda0_s *Get();
};

Unk_005cdda0_s *Unk_005cdda0_s::Get() {
    return this;
}

struct Unk_005cddb0_s {
    u8 unk_00[0x12d0];
    i32 value; // 0x12d0
    i32 *Get();
};

i32 *Unk_005cddb0_s::Get() {
    return &value;
}

i32 NETMESSAGE_DATA::IsReferenced() const {
    return references > 0;
}

struct Unk_005cddd0_s {
    Unk_005cddd0_s *Get();
};

Unk_005cddd0_s *Unk_005cddd0_s::Get() {
    return this;
}

NETMESSAGE_DATA::~NETMESSAGE_DATA() {
}

void NETMESSAGE::Write(const void *src, i32 size, i32 count) {
    if (data == 0) {
        return;
    }
    i32 total = size * count;
    PCByteCopy(data->GetBytes() + write, src, total);
    if (size > 1) {
        u8 *p = data->GetBytes() + write;
        for (i32 i = 0; i < count; i++) {
            switch (size) {
                case 2:
                    EdFileSwapEndianess16(p);
                    break;
                case 4:
                    EdFileSwapEndianess32(p);
                    break;
            }
            p += size;
        }
    }
    write += total;
}

void NETMESSAGE::Read(void *dst, i32 size, i32 count) {
    if (data == 0) {
        return;
    }
    i32 total = size * count;
    PCByteCopy(dst, data->GetBytes() + read, total);
    if (size > 1) {
        u8 *p = (u8 *)dst;
        for (i32 i = 0; i < count; i++) {
            switch (size) {
                case 2:
                    EdFileSwapEndianess16(p);
                    break;
                case 4:
                    EdFileSwapEndianess32(p);
                    break;
            }
            p += size;
        }
    }
    read += total;
}

i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, bolt_s *bolt_, unsigned char *hit);
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
extern i32 g_unk00ac7390;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *obj, i32 flag);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
extern TERRSURFACE_s TerSurface[32];
void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal, u8 *processed);
void GameCam_HitJudder(void);

extern "C" i32 StartupGameFlag0;

// from lb1 gameapi/bolts_unk.cpp
static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed) {
    BoltBlowup_s *blowup;
    BoltOwner_s *owner;
    i32 found = 0;
    u32 tflags;
    i16 sfx = bolt->type->sfx_hit;

    if (sfx != -1) {
        GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
    } else {
        GameAudio_PlaySfx(0x31, &bolt->position, 0, 0);
    }
    if ((bolt->hit_flags & 0x800) != 0 &&
        GizmoSys_BoltHitPlat((GIZMOSYS_s *)(*(void **)((u8 *)WORLD + 0x2ad8)), ((BTWorld_s *)WORLD), (bolt_s *)bolt, processed) != 0) {
        return 1;
    }
    blowup = (BoltBlowup_s *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, bolt->hit_platform);
    if (blowup != 0) {
        if (g_unk00ac7390 == 0 && blowup->f0a8 != 0) {
            return 0;
        }
        tflags = blowup->flags;
        if ((tflags & 0x8000) != 0 || ((tflags & 0x40) != 0 && bolt->type_id == g_unk00934f14)) {
            owner = (BoltOwner_s *)bolt->owner;
            if (owner != 0 && (tflags & 0x80000) != 0 && owner->f1140 == 0) {
                return 0;
            }
            if (StartupGameFlag0 != 0 && (tflags & 0x42) != 0 && (bolt->type->flags & 0x200000000ULL) == 0) {
                return 0;
            }
            if ((bolt->type->flags & 0x400000000ULL) != 0) {
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 0xe, bolt->type->damage, 0, 1);
            } else if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 3, bolt->type->damage, 0, 1) == 0) {
                return 1;
            }
            if (bolt->owner != 0) {
                NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad1114, 0.4f, 0);
            }
            return 1;
        }
        found = 1;
    }
    if ((bolt->impact_surface != -1 && (TerSurface[bolt->impact_surface].flags & 0x1800) != 0 && (bolt->flags & 0x200000000ULL) == 0) ||
        found != 0) {
        GameAudio_PlaySfx(0x32, &bolt->position, 0, 0);
        Bolt_AddDeflectedBolt(bolt, &bolt->direction, &bolt->hit_normal, processed);
        owner = (BoltOwner_s *)bolt->owner;
        if (owner != 0 && (((GameObject_s *)owner)->flags1fc & 0x80) != 0) {
            NewRumble(*(nupad_s **)owner->pad1114, 0.4f, 0);
            GameCam_HitJudder();
        }
    }
    return 0;
}

struct BOLTSYS;
extern BOLTSYS *BoltSys;
i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

static inline void Bolt_Finish(BOLT *bolt) {
    bolt->active = 0;
    if (bolt->type != 0) {
        void (*callback)(BOLT *) = bolt->type->fn[2];
        if (callback != 0) {
            callback(bolt);
        }
    }
}

// from lb1 gameapi/bolts_unk.cpp
static i32 Bolt_HitBlowupPrivate(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    NUVEC *hit_points;
    i32 count;
    if (bolt->flags & 0x200) {
        hit_points = &points[1];
        count = 1;
    } else {
        hit_points = points;
        count = 3;
    }
    if (GizmoBlowUp_Hit((GameObject_s *)bolt->owner, hit_points, count, radius, minimum, maximum, bolt, 1, hit_flags)) {
        ((BTSys_s *)BoltSys)->debris(bolt, points, -1, NULL, 0);
        if (bolt->owner) {
            NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad1114, 0.6f, 0);
        }
        Bolt_Finish(bolt);
        if (bolt->type->sfx_hit != -1) {
            GameAudio_PlaySfxById(bolt->type->sfx_hit, &bolt->position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x31, &bolt->position, 0, 0);
        }
        return 1;
    }
    return 0;
}

extern bolt_s Bolt[32];

struct GizForceBoltSys {
    BoltTypeKw_s *types;                                                                         // 0x00
    i32 count;                                                                                   // 0x04
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points);                               // 0x08
    void (*debris)(struct bolt_s *bolt, nuvec_s *points, i32 point, nuvec_s *normal, i32 count); // 0x0c
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin);                                 // 0x10
    i32 (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                           BoltTypeKw_s *bolt);            // 0x14
    i32 (*hit_part)(struct bolt_s *bolt, void *part);      // 0x18
    i32 (*alternate_fire)(GameObject_s *object, i32 flag); // 0x1c
};

i32 FUN_005b3290(GameObject_s *object);
i32 Cheats_CheckFlags(u32 flags);
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u8 pad58[0x64 - 0x58];
    u16 previous_input_angle; // 0x64

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x66

    u16 animation_input_angle; // 0x68
};

extern i32 g_unk00960564;
u32 ObjBlocking(GameObject_s *object);
extern CHARCONTEXTINFO_s *CInfo;
struct Objlb1x005dfb30;
i32 CannotKill(Objlb1x005dfb30 *obj);
extern i32 LEGOCONTEXT_HOLD;
i32 NewBlockAction(GameObject_s *obj);
extern i32 g_unk00acbd84;
extern i32 g_unk00933bfc;
extern "C" void CalculateInterceptVector(NUVEC *origin, NUVEC *target, NUVEC *velocity, f32 speed, NUVEC *out, NUVEC *extra);
extern "C" void FindAnglesXY(NUVEC *, u16 *, u16 *);
struct CHARACTERANIM_s;
struct GAMECHARACTERDATA_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
    u8 pad48[0x4c - 0x48];
};

extern "C" u16 temp_yrot;
i32 qrand();
extern "C" i32 i_temp_xrot;
extern u16 temp_xrot;
void NewBuzz(nupad_s *pad, float duration, i32 unused);

// from lb1 gameapi/bolts_unk.cpp
static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    NuMtxSetRotationXYVU0(m, (struct NUANGVEC *)a);
}

BOLT *Bolt_Add(struct BoltObj_s *owner, NUVEC *position, NUMTX *matrix, i32 type_id, u32 hit_flags);
struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special; // 0x104
    u32 layer_mask;         // 0x108
    u32 layer_mask_medium;  // 0x10c
    u32 layer_mask_low;     // 0x110
    u32 layer_mask_dead;    // 0x114
    u32 ride_layers_off;    // 0x118
    f32 mediumres_swapdist; // 0x11c
    f32 lowres_swapdist;    // 0x120
    u32 shadow_locators;    // 0x124
    u32 thrust_locators;    // 0x128
    u8 pad12c[0x17c - 0x12c];
    u32 splat_locators;         // 0x17c
    f32 ai_update_distance[4];  // 0x180
    u8 ai_update_interval[4];   // 0x190
    i16 sfx_misc[6];            // 0x194
    i16 sfx_punch_hit;          // 0x1a0
    i16 sfx_beepbeep;           // 0x1a2
    i16 sfx_phobia;             // 0x1a4
    i16 s1a6;                   // 0x1a6
    i16 weapon_model;           // 0x1a8
    i16 default_items[5];       // 0x1aa
    i16 rider_action;           // 0x1b4
    u16 coin_value;             // 0x1b6
    i8 weapon_locator[4];       // 0x1b8
    i8 weapon_shoot_locator[4]; // 0x1bc
    i8 streak_joints[4][2];     // 0x1c0
    i8 hand_locators[2];        // 0x1c8
    i8 grapple_locator[2];      // 0x1ca
    i8 shield_locator;          // 0x1cc
    i8 head_locator;            // 0x1cd
    i8 collision_locator;       // 0x1ce
    i8 thingy_locator;          // 0x1cf
    i8 helmet_locator;          // 0x1d0
    i8 hat_locator;             // 0x1d1
    i8 throw_locator;           // 0x1d2
    i8 ride_locator;            // 0x1d3
    i8 poo_locator;             // 0x1d4

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1d5

    u8 wheel_pivot;    // 0x1d6
    u8 pad1d7;         // 0x1d7
    u8 phobias;        // 0x1d8
    u8 chatter_delay;  // 0x1d9
    i8 security_guard; // 0x1da
    u8 layer_count;    // 0x1db
};

extern i32 VehicleArea;
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage, bolt_s *bolt);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
i32 Player_HasDoubleBoltDamage_FromBolt(bolt_s *bolt);
extern BOLT *g_unk00acc2c4;
i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker);
extern f32 Unk009354c4;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);
extern i16 g_unk009349cc;
struct NUHGOBJ_EVAL;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);

// from lb1 gameapi/bolts_unk.cpp
void Bolt_HitGameObjectRC(NETMESSAGE &message) {
    u16 bolt_index;
    u16 object_index;
    NUVEC points[3];
    i32 hit;
    i32 client;
    NUVEC direction;
    NETMESSAGE &message_local = message;
    message_local.Read16(bolt_index);
    message_local.Read16(object_index);
    message_local.Read(&points[0], 4, 3);
    message_local.Read(&points[1], 4, 3);
    message_local.Read(&points[2], 4, 3);
    message_local.Read32(hit);
    message_local.Read32(client);
    BOLT *bolt = &Bolt[bolt_index];
    GameObject_s *object = &Obj[object_index];
    BoltTypeKw_s *type = bolt->type;
    if (((struct GizForceBoltSys *)BoltSys)->stop_targeting != NULL && ((GameObject_s *)bolt->owner) != NULL &&
        (((GameObject_s *)bolt->owner)->flags1fc & 0x80) != 0) {
        ((struct GizForceBoltSys *)BoltSys)->stop_targeting(((GameObject_s *)bolt->owner), &bolt->position);
    }
    i32 deflect;
    if ((object->flags1fc & 0x80) != 0 && FUN_005b3290(object) != 0) {
        deflect = 1;
    } else {
        deflect = 0;
    }
    i32 cheat_deflect;
    if (Cheats_CheckFlags(0x100000) != 0 && (object->flags1fc & 0x80) != 0) {
        cheat_deflect = 1;
    } else {
        cheat_deflect = 0;
    }
    NewRumble((nupad_s *)((struct GAMEPAD_s *)object->p112c)->bound_pad, 0.5f, 0);
    if (g_unk00960564 != -1 && object->b9db == g_unk00960564) {
        if (bolt->type->sfx_hit != -1) {
            GameAudio_PlaySfxById(bolt->type->sfx_hit, &bolt->position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x31, &bolt->position, 0, 0);
        }
    } else if (((bolt->flags & 0x100) == 0 || deflect) &&
               (ObjBlocking(object) || deflect || (CInfo[object->b9db].flags & 0x800000) != 0 ||
                ((CInfo[object->b9db].flags & 0x1000000) != 0 && (object->flags9e4 & 0x20000) != 0) || (object->flags1418 & 0x100) != 0 ||
                CannotKill((Objlb1x005dfb30 *)object))) {
        ((struct GizForceBoltSys *)BoltSys)->debris(bolt, points, hit, &object->velocity, 1);
        if (LEGOCONTEXT_HOLD != -1 && object->b9db == LEGOCONTEXT_HOLD) {
            NewBlockAction(object);
        }
        GameAudio_PlaySfx(0x33, &points[hit], 0, 0);
        g_unk00acbd84 = 1;
        if ((g_unk00933bfc != -1 && object->b9db == g_unk00933bfc) || deflect || bolt->time >= (f64)0.1f) {
            if (((GameObject_s *)bolt->owner) != NULL && (((GameObject_s *)bolt->owner)->flags1fc & 1) != 0) {
                CalculateInterceptVector(&points[hit], &((GameObject_s *)bolt->owner)->v80, &((GameObject_s *)bolt->owner)->velocity,
                                         bolt->speed, &direction, NULL);
            } else {
                NuVecSub(&direction, &bolt->previous_position, &points[hit]);
            }
            FindAnglesXY(&direction, NULL, NULL);
            if (((bolt->flags & 0x40) == 0 || deflect) && (object->flags1fc & 0x80) != 0 &&
                ((g_unk00933bfc != -1 && object->b9db == g_unk00933bfc) || cheat_deflect) &&
                (((struct CHARACTERDATA *)object->p54)->model_flags & 8) != 0 &&
                (((GameObject_s *)bolt->owner) == NULL || (((GameObject_s *)bolt->owner)->flags1fc & 1) == 0 ||
                 ((((GameObject_s *)bolt->owner)->flags1fc & 1) != 0 && (((GameObject_s *)bolt->owner)->flags1fc & 0x1000) != 0 &&
                  (u8)((GameObject_s *)bolt->owner)->b257 == 0))) {
            } else {
                temp_yrot += (u16)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 8192.0);
                i_temp_xrot += (i32)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 5461.0);
                if (i_temp_xrot < -0x2000) {
                    i_temp_xrot = -0x2000;
                } else if (i_temp_xrot > 0x2000) {
                    i_temp_xrot = 0x2000;
                }
                temp_xrot = (u16)i_temp_xrot;
            }
            NewBuzz((nupad_s *)((struct GAMEPAD_s *)object->p112c)->bound_pad, 0.1f, 0);
            NUMTX matrix;
            BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
            BOLT *reflected = Bolt_Add((struct BoltObj_s *)object, &points[hit], &matrix, bolt->type_id, 0);
            if (reflected != NULL) {
                reflected->flags |= 0x10000000;
            }
        }
    } else if (object->f11cc == 1.0f ||
               ((((struct CHARACTERDATA *)object->p54)->game_character->flags144 & 0x10000000) != 0 && VehicleArea != 0 &&
                BonusArea != 0) ||
               (object->current_hp == 0 && (((struct CHARACTERDATA *)object->p54)->model_flags & 0x2000) != 0) ||
               ((((struct CHARACTERDATA *)object->p54)->model_flags & 0x20000000) != 0 && object->p1158 == NULL)) {
        if ((bolt->flags & 0x4000000) != 0) {
            ((struct GizForceBoltSys *)BoltSys)->debris(bolt, points, hit, &object->velocity, 0);
            ObjHitShield(((GameObject_s *)bolt->owner), object, type->damage, bolt);
        } else {
            ((struct GizForceBoltSys *)BoltSys)->debris(bolt, points, hit, &object->velocity, 1);
            ObjHitShield(((GameObject_s *)bolt->owner), object, 0, bolt);
            GameAudio_PlaySfx(0x32, &bolt->position, 0, 0);
            NewBuzz((nupad_s *)((struct GAMEPAD_s *)object->p112c)->bound_pad, 0.1f, 0);
            if ((bolt->flags & 0x100000) == 0) {
                temp_yrot = NuAtan2D(bolt->position.x - object->v80.x, bolt->position.z - object->v80.z);
                temp_yrot += (u16)(qrand() * (f64)(1.0f / 65535.0f) * 16384.0 - 5461.0);
                temp_xrot = (u16)(-1820.0 - qrand() * (f64)(1.0f / 65535.0f) * 6371.0);
                NUMTX matrix;
                BoltsMtxSetRotationXY(&matrix, temp_xrot, temp_yrot);
                g_unk00acbd84 = 1;
                BOLT *reflected = Bolt_Add((struct BoltObj_s *)object, &points[hit], &matrix, bolt->type_id, 0);
                if (reflected != NULL) {
                    reflected->flags |= 0x10000000;
                }
            }
        }
    } else {
        ((struct GizForceBoltSys *)BoltSys)->debris(bolt, points, hit, &object->velocity, 0);
        i32 damage;
        if ((bolt->flags & 0x800000) != 0) {
            damage = 0;
        } else {
            damage = BoltType_FindByID(bolt->type_id, (BTWorld_s *)WORLD)->damage;
            if (Player_HasDoubleBoltDamage_FromBolt(bolt)) {
                damage += damage;
            }
        }
        Bolt_PlayHitSfx(bolt);
        GameObject_s *owner = ((GameObject_s *)bolt->owner);
        if (!(owner != NULL && (owner->flags1fc & 1) != 0 && (owner->flags1fc & 0x80) == 0 && (owner->flags1f8 & 1) != 0 &&
              (owner->flags1f8 & 1) == (object->flags1f8 & 1))) {
            g_unk00acc2c4 = bolt;
            if ((type->flags & 0x100000000ULL) != 0 && (CInfo[object->b9db].flags & 0x8000) == 0) {
                FreezePlayer(object, Unk009354c4, NULL);
                if (((GameObject_s *)bolt->owner) != NULL) {
                    NewBuzz((nupad_s *)((struct GAMEPAD_s *)((GameObject_s *)bolt->owner)->p112c)->bound_pad, 0.1f, 0);
                }
            } else {
                ObjHitObj(owner, object, damage, bolt->hit_flags, 0, 0);
            }
            if ((bolt->flags & 0x800000) != 0 && (CInfo[object->b9db].flags & 0x10000000) == 0 &&
                (CInfo[object->b9db].flags & 0x8000) == 0 && (((struct CHARACTERDATA *)object->p54)->model_flags & 0x10) != 0 &&
                g_unk009349cc != -1 && ((struct CHARACTERMODEL_s *)object->p50)->animations[g_unk009349cc] != NULL) {
                DeactivatePlayer(object, Unk009354c4, NULL);
                if (((GameObject_s *)bolt->owner) != NULL) {
                    NewBuzz((nupad_s *)((struct GAMEPAD_s *)((GameObject_s *)bolt->owner)->p112c)->bound_pad, 0.1f, 0);
                }
            }
        }
        if (((GameObject_s *)bolt->owner) != NULL && ((struct GAMEPAD_s *)((GameObject_s *)bolt->owner)->p112c) != NULL) {
            NewRumble((nupad_s *)((struct GAMEPAD_s *)((GameObject_s *)bolt->owner)->p112c)->bound_pad, 0.7f, 0);
        }
    }
    if (object->b257 == 0 && (object->flags1fc & 2) == 0) {
        f32 amount = ((struct CHARACTERDATA *)object->p54)->game_character->walk_speed;
        if (object->scaled_radius > 1.0f) {
            amount /= object->scaled_radius;
        }
        object->velocity.x += bolt->direction.x * amount;
        object->velocity.z += bolt->direction.z * amount;
    }
    if ((object->flags1fc & 0x80) != 0) {
        GameCam_HitJudder();
    }
    Bolt_Finish(bolt);
}

extern bolt_s Bolt[32];
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 reflect_y, NUMTX *out);

// from lb1 gameapi/bolts_unk.cpp
void Bolts_Draw(WORLDINFO_s *world) {
    NUVEC scale = {0.0f, 0.0f, 0.0f};
    for (BOLT *bolt = Bolt; bolt != Bolt + 32; ++bolt) {
        if (bolt->active == 0) {
            continue;
        }
        BoltTypeKw_s *type = bolt->type;
        f32 (*get_scale)(BOLT *) = (f32(*)(BOLT *))type->fn[4];
        f32 size = get_scale != 0 ? get_scale(bolt) : bolt->scale;
        NUMTX matrix = bolt->effect_orientation;
        if (bolt->time < type->scaletime) {
            if ((type->flags & 0x2000000) != 0) {
                scale.y = size;
            } else {
                scale.y = (bolt->time / type->scaletime) * size;
            }
            if ((bolt->flags & 0x200) != 0) {
                scale.x = scale.z = scale.y;
            } else {
                scale.x = scale.z = size;
            }
            NuMtxPreScale(&matrix, &scale);
        } else if (bolt->scale != 1.0f) {
            scale.x = scale.y = scale.z = size;
            NuMtxPreScale(&matrix, &scale);
        }
        NuMtxTranslate(&matrix, &bolt->position);
        i32 drawn[2];
        drawn[0] = NuSpecialExistsFn(&type->obj) ? NuSpecialDrawAt(&type->obj, &matrix) : 0;
        drawn[1] = NuSpecialExistsFn(&type->glow_obj) ? NuSpecialDrawAt(&type->glow_obj, &matrix) : 0;
        if ((f64)bolt->reflection_height != 2000000.0) {
            NUMTX reflection;
            if (MatrixReflectionVU0_AXISY(&matrix, bolt->reflection_height, *(f32 *)((u8 *)world->current_level + 0xd0), &reflection)) {
                if (NuSpecialExistsFn(&type->ref_obj)) {
                    NuSpecialDrawAt(&type->ref_obj, &reflection);
                }
                if (NuSpecialExistsFn(&type->ref_glow_obj)) {
                    NuSpecialDrawAt(&type->ref_glow_obj, &reflection);
                }
            }
        }
        if ((f64)bolt->floor_height != 2000000.0) {
            scale.x = scale.z = scale.y;
            NuMtxSetScale(&matrix, &scale);
            NuMtxRotateZInline(&matrix.m00, bolt->surface_z_rotation);
            NuMtxRotateXInline(&matrix.m00, bolt->surface_x_rotation);
            NUMTX *shadow_matrix = &matrix;
            matrix.m30 = bolt->position.x;
            matrix.m31 = (f32)((f64)bolt->floor_height + (f64)0.005f);
            matrix.m32 = bolt->position.z;
            NuSpecialDrawAt(&type->shadow_obj, shadow_matrix);
        }
        if (drawn[0] != 0 || drawn[1] != 0) {
            bolt->drawn = 1;
        } else if (Paused == 0 && bolt->drawn != 0 && (bolt->flags & 0x20) == 0) {
            bolt->active = 0;
        }
    }
}

i32 Unk_InlineUser_005ce0e0(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    return Bolt_HitBlowupPrivate(bolt, points, minimum, maximum, radius, hit_flags);
}

i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius, nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);

struct BOLTTYPE_s {
    char name[16];
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;

    union {
        i32 field_28;
        i16 object_ids[2];
    };

    union {
        i32 field_2c;

        struct {
            i16 shadow_object_id;
            i16 debris_id;
        };
    };

    union {
        i32 field_30;
        i16 moving_debris[2];
    };

    union {
        i32 field_34;
        i16 moving_debris_counts[2];
    };

    i16 field_38;
    i16 field_3a;
    u8 field_3c;
    u8 field_3d;
    u16 field_3e;
    u32 field_40;
    void (*init_callback)(BOLT_s *);              // 0x44
    void (*update_callback)(BOLT_s *);            // 0x48
    void (*end_callback)(BOLT_s *);               // 0x4c
    void (*ricochet_callback)(BOLT_s *, NUVEC *); // 0x50
    f32 (*scale_callback)(BOLT_s *);              // 0x54
    char *shoot_sfx;
    char *hit_sfx;
    u32 field_60;
    i16 shoot_sfx_id;
    i16 hit_sfx_id;

    union {
        u8 pad_68[0x3c];

        struct {
            nuhspecial_s object_special;
            nuhspecial_s glow_special;
            nuhspecial_s reference_object_special;
            nuhspecial_s reference_glow_special;
            nuhspecial_s shadow_special;
        } specials;
    };
};

struct BOLTSYS {
    BOLTTYPE_s *types;
    i32 count;
    void (*stop_targeting)(GameObject_s *, NUVEC *);
    void (*debris)(BOLT_s *, NUVEC *, i32, NUVEC *, i32);
    i32 (*shoot_direction)(GameObject_s *, NUVEC *);
    u8 pad14[0x18 - 0x14];
    i32 (*hit_part)(BOLT_s *, PART_s *);
    i32 (*alternate_fire)(GameObject_s *, i32);
};

extern BOLTSYS *BoltSys;
void Bolt_End(BOLT *bolt, i32 run_callback);
void Bolt_PlayHitSfx(BOLT *bolt);

i32 Unk_InlineUser_005cdef0(BOLT *bolt, u8 *processed) {
    return Bolt_HitPlatformPrivate(bolt, processed);
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);

extern NUFPCOMJMP BoltType_ConfigKeywords[];
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void Unk005e8700(BoltTypeKw_s *type, BTWorld_s *world);
i32 NuFParInterpretWord(NUFPAR *parser);
extern BTWorld_s *BT_worldinfo;
extern BoltTypeKw_s *BT_bolttype;
extern nugscn_s *BT_scene;
extern nugscn_s *things_scene;
extern i32 g_unk00ac75ac;
extern BoltTypeKw_s GlobalBoltType_Default;
extern i32 BT_gdeb_moving_count;
void NuFParDestroy(NUFPAR *parser);

extern bolt_s Bolt[32];
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
i32 MatrixReflectionVU0_AXISY(NUMTX *matrix, f32 plane, f32 reflect_y, NUMTX *out);

void Bolts_Draw(BoltWorld_s *world);

NETMESSAGE_DATA *NETMESSAGE_DATA::AcquireFirstReference() {
    references = 1;
    return this;
}

void Unk_InlineUser_005cf070(NETMESSAGE_DATA *p) {
    p->~NETMESSAGE_DATA();
}

NETMESSAGE_DATA *NETMESSAGE_POOL::Allocate() {
    for (NETMESSAGE_DATA *p = items; p != items + 4; p++) {
        if (!(p->references > 0u)) {
            return p->AcquireFirstReference();
        }
    }
    return 0;
}

void NETMESSAGE_DATA::ResetReferences() {
    references = 0;
}

NETMESSAGE::NETMESSAGE(u32 offset) {
    data = g_unk00acd560.Allocate();
    read = offset;
    write = offset;
}

void NETMESSAGE_DATA::DropReference() {
    if (references > 1) {
        references = references - 1;
    } else {
        references = 0;
    }
}

NETMESSAGE::~NETMESSAGE() {
    if (data != 0) {
        data->DropReference();
    }
}

extern "C" i32 HIGHGAMEOBJECT;
extern "C" i32 BonusArea;
extern CHARCONTEXTINFO *CInfo;
i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);

i32 Bolt_HitGameObjects(BOLT *bolt, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags) {
    GameObject_s *obj = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj++) {
        if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) || obj->b257 != 0) {
            continue;
        }
        GameObject_s *owner = (GameObject_s *)bolt->owner;
        if (obj == owner || (*((u8 *)obj + 0x1288) & 0x20)) {
            continue;
        }
        if (owner != 0 && owner->p1158 != 0 && obj == (GameObject_s *)owner->p1158) {
            continue;
        }
        if ((bolt->flags & 0x80) && obj->b24c == -1) {
            GameObject_s *rider = (GameObject_s *)obj->p1158;
            if (rider == 0 || rider->b24c == -1) {
                continue;
            }
        }
        if (CInfo[obj->b9db].flags & 0x8080) {
            continue;
        }
        if (*(u32 *)((u8 *)obj + 0x128c) & 0x20000) {
            continue;
        }
        if (VehicleArea != 0 && BonusArea == 0 && owner != 0 && owner->b24c != -1 && obj->b24c != -1) {
            continue;
        }
        if (((BoltGameChar_s *)obj->p54->p24)->flags_13c & 0x8000) {
            continue;
        }
        if (obj->collision_max.x < minimum->x || obj->collision_min.x > maximum->x || obj->collision_max.z < minimum->z ||
            obj->collision_min.z > maximum->z) {
            continue;
        }
        if (!(bolt->flags & 0x8000000) && (obj->collision_max.y < minimum->y || obj->collision_min.y > maximum->y)) {
            continue;
        }
        if (Bolt_HitGameObject(bolt, (struct BoltObj_s *)obj, points, minimum, maximum, radius, hit_flags)) {
            return 1;
        }
    }
    return 0;
}

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
BOLT *Bolt_Alloc();
void Bolt_Init(BOLT *bolt, NETMESSAGE &message);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float scale_a, nuvec_s *position_b, float radius_b, float scale_b);
void Bolt_HitGameObjectRC(NETMESSAGE &message);

i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);
