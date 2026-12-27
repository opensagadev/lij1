// gameapi/bolts_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lb1/gameapi/gameapi_types.h"

typedef struct nufpar_s NUFPAR;

#include "lb1/nu2api/nu3d/nuhspecial.h"

// The keyword parsers' view of a bolt type (PC layout).
struct BoltTypeKw_s {
    char name[16];                  // 0x00
    f32 speed;                      // 0x10
    f32 duration;                   // 0x14
    f32 gravity;                    // 0x18
    f32 radius;                     // 0x1c
    f32 scale;                      // 0x20
    f32 scaletime;                  // 0x24
    i16 debris_shoot;               // 0x28
    i16 debris_hit[3];              // 0x2a
    i16 debris_moving[2];           // 0x30
    u16 debris_moving_count[2];     // 0x34
    i16 part_hit;                   // 0x38
    u8 damage;                      // 0x3a
    i8 reflect_type;                // 0x3b
    i32 rand_angle;                 // 0x3c
    void (*fn[5])(struct bolt_s *); // 0x40, callbacks (BoltSys_FixUpBoltTypes)
    u8 pad54[0x58 - 0x54];
    unsigned __int64 flags; // 0x58
    i16 sfx_shoot;          // 0x60
    i16 sfx_hit;            // 0x62
    f32 target_dist_near;   // 0x64, squared
    f32 target_dist_mid;    // 0x68, squared
    u16 target_deg_near;    // 0x6c
    u16 target_deg_mid;     // 0x6e
    u16 target_deg_far;     // 0x70
    u8 pad72[0x74 - 0x72];
    nuhspecial_s obj;          // 0x74
    nuhspecial_s glow_obj;     // 0x80
    nuhspecial_s ref_obj;      // 0x8c
    nuhspecial_s ref_glow_obj; // 0x98
    nuhspecial_s shadow_obj;   // 0xa4
};
struct BoltTypeKw_s;
struct BoltObj_s;

typedef i32 NUANG;

struct BoltModel_s {
    u8 pad0[0x14];
    void *points_of_interest[1]; // 0x14
};

struct BoltGameChar_s {
    u8 pad0[0x13c];
    u32 flags_13c; // 0x13c
    u8 pad140[0x148 - 0x140];
    u32 flags_148; // 0x148
    u8 pad14c[0x1aa - 0x14c];
    i16 sfx_shoot; // 0x1aa
    u8 pad1ac[0x1ec - 0x1ac];
    i8 weapon_joints[4];       // 0x1ec
    i8 weapon_shoot_joints[4]; // 0x1f0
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
    u8 pad968[0x9d0 - 0x968];
    u16 context_animation; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    u8 character_context; // 0x9db
    u8 pad9dc[0xb2c - 0x9dc];
    NUVEC hand_position; // 0xb2c
    u8 padb38[0xb98 - 0xb38];
    NUMTX locator_matrices[16]; // 0xb98
    u8 padf98[0x1108 - 0xf98];
    NUVEC attack_target_position; // 0x1108
    NUVEC attack_target_velocity; // 0x1114
    u8 pad1120[0x1158 - 0x1120];
    struct BoltObj_s *parent; // 0x1158
    u8 plb1x_ad1_15c[4];
    struct BoltObj_s *f1160; // 0x1160
    u8 plb1x_ad1_164[0x11f4 - 0x1164];
    f32 hit_cooldown[5]; // 0x11f4
    u8 pad1208[0x130c - 0x1208];
    u32 flags_130c; // 0x130c
    u32 flags_1310; // 0x1310
    u8 pad1314[0x131b - 0x1314];
    u8 shot_flags; // 0x131b
    u8 pad131c[0x1329 - 0x131c];
    i8 item_ix; // 0x1329
    u8 pad132a[0x1364 - 0x132a];
    NUVEC script_target_position;          // 0x1364
    NUVEC previous_script_target_position; // 0x1370
    u8 pad137c[0x13b8 - 0x137c];
    struct BoltObj_s *aim_target; // 0x13b8
    u8 pad13bc[0x140c - 0x13bc];
    u32 portal_flags; // 0x140c
    u32 flags_1410;   // 0x1410
    u8 pad1414[0x1420 - 0x1414];
    u8 use_action; // 0x1420
    u8 pad1421[0x1464 - 0x1421];
    NUVEC facing_direction; // 0x1464
    u8 pad1470[0x1548 - 0x1470];
    f32 reflection_height; // 0x1548
    u8 pad154c[0x159e - 0x154c];
    u16 shadow_pitch; // 0x159e
    u16 shadow_roll;  // 0x15a0
    u8 pad15a2[0x15bc - 0x15a2];
    i16 level_object_index; // 0x15bc
    u8 pad15be[0x15c2 - 0x15be];
    u8 movement_mode;      // 0x15c2
    u8 reflection_enabled; // 0x15c3
    u8 pad15c4[0x1648 - 0x15c4];
};

struct BoltSlotFind {
    char pad0[4];
    void *owner;
    char pad8[0x88 - 8];
    nuvec_s pos;
    char pad94[0x102 - 0x94];
    u8 active;
    u8 type;
    char pad104[0x138 - 0x104];
};

struct Unk5cd8f0Inner {
    char pad0[0x24c];
    u8 kind;
};

struct Unk5cd8f0Obj {
    u32 f0;
    Unk5cd8f0Inner *inner;
};

// FUNCTION: LEGOINDY 0x005cd8f0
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
    unsigned __int64 flags;
};

struct BoltFlagName_s {
    char *name;
    u32 pad4;
    unsigned __int64 flag;
};

struct BTWorld_s {
    u8 pad0[0x138];
    i32 i138; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2b0c - 0x144];
    struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
    u8 pad2b10[0x4c28 - 0x2b10];
    BoltTypeKw_s bolt_types[8]; // 0x4c28
};

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
    char *name;                     // 0x00
    i32 *id;                        // 0x04, receives the type id
    void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

struct BTSys_s {
    BoltTypeKw_s *types;                                         // 0x0
    BTFixUp_s *fixups;                                           // 0x4
    i32 count;                                                   // 0x8
    void (*stop_targeting)(struct BoltObj_s *, NUVEC *, i32);    // 0xc
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
    void (*shoot_origin)(struct BoltObj_s *, NUVEC *);           // 0x14
    i32 (*shoot_direction)(struct BoltObj_s *, NUVEC *,
                           struct BoltTypeKw_s *);  // 0x18
    i32 (*hit_part)(struct bolt_s *, void *);       // 0x1c
    i32 (*alternate_fire)(struct BoltObj_s *, i32); // 0x20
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

// NuMemCpy is known not to throw here: the original keeps the write offset in
// registers across the copies.
void NuMemCpy(void *destination, const void *source, u32 count) throw();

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

// FUNCTION: LEGOINDY 0x005cdc70
u8 *NETMESSAGE_DATA::GetBytes() {
    return bytes;
}

struct BoltPart_s {
    u8 pad0[0x30];
    NUVEC position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    NUVEC velocity;      // 0x80
    NUVEC collision_min; // 0x8c
    NUVEC collision_max; // 0x98
    u8 padA4[0xe4 - 0xa4];
    f32 collision_radius; // 0xe4
    u8 pade8[0x10c - 0xe8];
    u32 flags; // 0x10c
    u8 pad110[0x148 - 0x110];
    u8 active; // 0x148
    u8 pad149[0x250 - 0x149];
};
struct nupad_s;

struct BoltPad_s {
    nupad_s *pad; // 0x00
};

struct BoltPlayerRef_s {
    u8 pad0[0x112c];
    BoltPad_s *pad112c; // 0x112c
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
    u8 pad0[0x112c];
    BoltPad_s *pad112c; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    i32 f1158; // 0x1158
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
    unsigned __int64 flags; // 0x08
};
struct nupad_s;

// View of the struck object.
struct BoltHitChar_s {
    u8 pad0[0xac];
    f32 walk_speed; // 0xac
    u8 padb0[0x148 - 0xb0];
    u8 flags_148; // 0x148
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
    u8 pad0[0x50];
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
    u8 pad258[0x9db - 0x258];
    i8 character_context; // 0x9db
    u8 pad9dc[0x9e6 - 0x9dc];
    u8 jump_flags; // 0x9e6
    u8 pad9e7[0x112c - 0x9e7];
    nupad_s **pad; // 0x112c
    u8 pad1130[0x1158 - 0x1130];
    void *rider; // 0x1158
    u8 plb1x_ad1_15c[0x1160 - 0x115c];
    BoltObj_s *ignored_owner; // 0x1160
    u8 plb1x_ad1_164[0x11cc - 0x1164];
    f32 shield_scale; // 0x11cc
    u8 plb1x_ad1_1d0[0x1418 - 0x11d0];
    u32 flags_1418; // 0x1418
    u8 pad141c[0x1580 - 0x141c];
    u8 flags_1580; // 0x1580
    u8 pad1581[0x15c7 - 0x1581];
    u8 current_hp; // 0x15c7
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

// FUNCTION: LEGOINDY 0x005cdc80
Unk_005cdc80_s *Unk_005cdc80_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x005cdc90
void NETMESSAGE::Write16(const u16 &value) {
    if (data != 0) {
        NuMemCpy(data->GetBytes() + write, &value, 2);
        EdFileSwapEndianess16(data->GetBytes() + write);
        write += 2;
    }
}

// FUNCTION: LEGOINDY 0x005cdcd0
void NETMESSAGE::Write32(const i32 &value) {
    if (data != 0) {
        NuMemCpy(data->GetBytes() + write, &value, 4);
        EdFileSwapEndianess32(data->GetBytes() + write);
        write += 4;
    }
}

// FUNCTION: LEGOINDY 0x005cdd10
void NETMESSAGE::Read16(u16 &value) {
    if (data != 0) {
        NuMemCpy(&value, data->GetBytes() + read, 2);
        EdFileSwapEndianess16(&value);
        read += 2;
    }
}

// FUNCTION: LEGOINDY 0x005cdd40
void NETMESSAGE::Read32(i32 &value) {
    if (data != 0) {
        NuMemCpy(&value, data->GetBytes() + read, 4);
        EdFileSwapEndianess32(&value);
        read += 4;
    }
}

// FUNCTION: LEGOINDY 0x005cdd70
void NETMESSAGE::ReadS16(i16 &value) {
    if (data != 0) {
        NuMemCpy(&value, data->GetBytes() + read, 2);
        EdFileSwapEndianess16(&value);
        read += 2;
    }
}

// FUNCTION: LEGOINDY 0x005cddc0
i32 NETMESSAGE_DATA::IsReferenced() const {
    return references > 0;
}

// FUNCTION: LEGOINDY 0x005cdde0
NETMESSAGE_DATA::~NETMESSAGE_DATA() {
}

// FUNCTION: LEGOINDY 0x005cddf0
void NETMESSAGE::Write(const void *src, i32 size, i32 count) {
    if (data == 0) {
        return;
    }
    i32 total = size * count;
    NuMemCpy(data->GetBytes() + write, src, total);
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

// FUNCTION: LEGOINDY 0x005cde80
void NETMESSAGE::Read(void *dst, i32 size, i32 count) {
    if (data == 0) {
        return;
    }
    i32 total = size * count;
    NuMemCpy(dst, data->GetBytes() + read, total);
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

// FUNCTION: LEGOINDY 0x005cf060
NETMESSAGE_DATA *NETMESSAGE_DATA::AcquireFirstReference() {
    references = 1;
    return this;
}

// SYNTHETIC: LEGOINDY 0x005cf070 NETMESSAGE_DATA::`scalar deleting dtor'
void Unk_InlineUser_005cf070(NETMESSAGE_DATA *p) {
    p->~NETMESSAGE_DATA();
}

// FUNCTION: LEGOINDY 0x005cf090
NETMESSAGE_DATA *NETMESSAGE_POOL::Allocate() {
    for (NETMESSAGE_DATA *p = items; p != items + 4; p++) {
        if (!(p->references > 0u)) {
            return p->AcquireFirstReference();
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005cf0c0
void NETMESSAGE_DATA::ResetReferences() {
    references = 0;
}

// FUNCTION: LEGOINDY 0x005cf0d0
NETMESSAGE::NETMESSAGE(u32 offset) {
    data = g_unk00acd560.Allocate();
    read = offset;
    write = offset;
}

// FUNCTION: LEGOINDY 0x005cf120
void NETMESSAGE_DATA::DropReference() {
    if (references > 1) {
        references = references - 1;
    } else {
        references = 0;
    }
}

// FUNCTION: LEGOINDY 0x005cf140
NETMESSAGE::~NETMESSAGE() {
    if (data != 0) {
        data->DropReference();
    }
}
