// gameapi/bolts_unk.cpp: ported from lb1.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lb1/gameapi/gameapi_types.h"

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

    union {
        struct {
            i16 debris_moving[2];       // 0x30
            u16 debris_moving_count[2]; // 0x34
            i16 part_hit;
        };

        struct {
            u8 pad30_32[0x2];
            i16 debris_moving_32[2];
            u16 debris_moving_count_36[2];
        };
    }; // 0x38

    u8 damage;                      // 0x3a
    i8 reflect_type;                // 0x3b
    i32 rand_angle;                 // 0x3c
    void (*fn[5])(struct bolt_s *); // 0x40, callbacks (BoltSys_FixUpBoltTypes)
    u8 pad54[0x58 - 0x54];
    u64 flags;            // 0x58
    i16 sfx_shoot;        // 0x60
    i16 sfx_hit;          // 0x62
    f32 target_dist_near; // 0x64, squared

    union {
        f32 target_dist_mid;

        struct {
            u8 pad68_6a[0x2];
            i16 sfx_hit_6a;
        };
    }; // 0x68, squared

    u16 target_deg_near; // 0x6c
    u16 target_deg_mid;  // 0x6e
    u16 target_deg_far;  // 0x70
    u8 pad72[0x74 - 0x72];

    union {
        struct {
            nuhspecial_s obj;          // 0x74
            nuhspecial_s glow_obj;     // 0x80
            nuhspecial_s ref_obj;      // 0x8c
            nuhspecial_s ref_glow_obj; // 0x98
            nuhspecial_s shadow_obj;
        };

        struct {
            u8 pad74_78[0x4];
            nuhspecial_s glow_obj_78;
            nuhspecial_s ref_obj_84;
            nuhspecial_s ref_glow_obj_90;
            nuhspecial_s shadow_obj_9c;
        };
    }; // 0xa4
};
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
extern TERRSURFACE_s SurfaceTypes[32];
void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal, u8 *processed);
void GameCam_HitJudder(void);

// from lb1 gameapi/bolts_unk.cpp
static i32 Bolt_HitPlatformPrivate(BOLT *bolt, u8 *processed) {
    BoltBlowup_s *blowup;
    BoltOwner_s *owner;
    i32 found = 0;
    BoltTypeKw_s *type;
    i32 dmg;
    u32 tflags;
    i16 sfx = bolt->type->sfx_hit;

    if (sfx != (i16)0xfffe) {
        if (sfx != (i16)0xffff) {
            GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
        } else {
            GameAudio_PlaySfx(0x31, &bolt->position, 0, 0);
        }
    }
    if ((bolt->hit_flags & 0x800) != 0 &&
        GizmoSys_BoltHitPlat((GIZMOSYS_s *)(*(void **)((u8 *)WORLD + 0x2b0c)), ((BTWorld_s *)WORLD), (bolt_s *)bolt, processed) != 0) {
        return 1;
    }
    blowup = (BoltBlowup_s *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, bolt->hit_platform);
    if (blowup != 0) {
        if (g_unk00ac7390 == 0 && blowup->f0a8 != 0) {
            return 0;
        }
        tflags = blowup->flags;
        if ((tflags & 0x8000) != 0 || ((tflags & 1) != 0 && (bolt->type->flags & 0x100000000ULL) != 0)) {
            owner = (BoltOwner_s *)bolt->owner;
            if (owner != 0 && (tflags & 0x80000) != 0 && owner->f1140 == 0) {
                return 0;
            }
            if ((tflags & 1) != 0 && (bolt->type->flags & 0x100000000ULL) == 0) {
                return 0;
            }
            type = bolt->type;
            if ((type->flags & 0x200000000ULL) != 0) {
                dmg = type->damage;
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 0xe, dmg, 0, 1);
            } else if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 3, dmg = type->damage, 0, 1) == 0) {
                return 1;
            }
            if (bolt->owner != 0) {
                NewRumble(*(nupad_s **)((BoltOwner_s *)bolt->owner)->pad1114, 0.4f, 0);
            }
            return 1;
        }
        found = 1;
    }
    if (((bolt->impact_surface != -1 && (SurfaceTypes[bolt->impact_surface].flags & 0x1800) != 0 && (bolt->flags & 0x100000100ULL) == 0) ||
         found != 0) &&
        (bolt->flags & 0x100) == 0) {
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

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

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

BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
BOLT *Bolt_Alloc();
void Bolt_Init(BOLT *bolt, NETMESSAGE &message);

i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a, float scale_a, nuvec_s *position_b, float radius_b, float scale_b);
void Bolt_HitGameObjectRC(NETMESSAGE &message);

i32 Bolt_HitGameObject(BOLT *bolt, struct BoltObj_s *object, NUVEC *points, NUVEC *minimum, NUVEC *maximum, f32 radius, u8 *hit_flags);
