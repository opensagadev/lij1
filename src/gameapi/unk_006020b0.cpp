// gameapi/unk_006020b0.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

typedef struct HEADLIGHT_s {
    unsigned char pad0[8];
    f32 colour[3];      // 0x08
    f32 angle;          // 0x14
    f32 flash_on_time;  // 0x18
    f32 flash_off_time; // 0x1c
    unsigned char pad20[4];
    i32 yrot_speed; // 0x24
    u16 xang;       // 0x28
    i8 locator;     // 0x2a
    unsigned char pad2b[1];
} HEADLIGHT_s;

typedef struct CCLAYER_s {
    char name[0x18];           // 0x00
    i16 mask_bit;              // 0x18
    i16 hierarchy_layer_index; // 0x1a
} CCLAYER;

typedef struct CHARCONFIG_RUNTIME_s {
    void *layer_fn;  // 0x00
    CCLAYER *layers; // 0x04
    u8 pad8[0x20 - 0x8];
    f32 wheel_front_x;     // 0x20
    f32 wheel_front_z;     // 0x24
    f32 wheel_back_x;      // 0x28
    f32 wheel_back_z;      // 0x2c
    i8 awkward_locator[4]; // 0x30
    u8 awkward_type[4];    // 0x34
    f32 awkward_radius[3]; // 0x38, slot 3 overlaps headlights[0]
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;       // 0x48
    f32 idle_speed;       // 0x4c
    f32 tiptoe_speed;     // 0x50
    f32 walk_speed;       // 0x54
    f32 run_speed;        // 0x58
    f32 backwards_factor; // 0x5c
    f32 air_gravity;      // 0x60
    f32 hover_height;     // 0x64
    f32 jump_speed;       // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 jump_2_speed; // 0x74
    u8 pad78[0x80 - 0x78];
    f32 acceleration; // 0x80
    f32 hover_time;   // 0x84
    u8 pad88[0x8c - 0x88];
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate_1;           // 0xb0
    f32 turn_rate_2;           // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    u8 padc8[0xcc - 0xc8];
    f32 blobshadow_size;   // 0xcc
    f32 weight;            // 0xd0
    f32 banking2;          // 0xd4
    f32 thrust_draw_scale; // 0xd8
    u8 paddc[0xf0 - 0xdc];
    u32 gcdata_flags; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags144;              // 0xf8
    u32 flags148;              // 0xfc
    u32 flags;                 // 0x100
    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124, bit per locator
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    u8 pad156[0x158 - 0x156];
    i16 sfx_grunt;        // 0x158
    i16 sfx_shoot;        // 0x15a
    i16 sfx_footstep;     // 0x15c
    i16 sfx_chatter;      // 0x15e
    i16 sfx_sabre;        // 0x160
    i16 sfx_punch;        // 0x162
    i16 sfx_punch_hit;    // 0x164
    i16 sfx_beepbeep;     // 0x166
    i16 sfx_phobia;       // 0x168
    i16 sfx_land_normal;  // 0x16a
    i16 sfx_land_lunge;   // 0x16c
    i16 default_items[5]; // 0x16e
    i16 rider_action;     // 0x178
    i16 coin_value;       // 0x17a
    u8 pad17c[0x17e - 0x17c];
    u8 blobshadow_alpha;        // 0x17e
    i8 grapple_gun_locator;     // 0x17f
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_col[4];           // 0x188
    u8 streak_time[4];          // 0x18c
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    u8 pad195[0x196 - 0x195];
    i8 pivot_locator_2;      // 0x196
    i8 backpack_locators[2]; // 0x197
    u8 pad199[0x19a - 0x199];
    i8 rocket_locator;        // 0x19a
    i8 throw_locator;         // 0x19b
    i8 attracto_suck_locator; // 0x19c
    u8 hit_points;            // 0x19d
    i8 hair_layer;            // 0x19e
    i8 hat_layer;             // 0x19f
    u8 pad1a0[0x1a6 - 0x1a0];
    i8 cape_layer; // 0x1a6
    u8 pad1a7[0x1a8 - 0x1a7];
    i8 backpack_layers[4]; // 0x1a8
    u8 pad1ac[0x1c4 - 0x1ac];
    u8 wheel_pivot; // 0x1c4
    u8 pad1c5[0x1c6 - 0x1c5];
    u8 phobias;       // 0x1c6
    u8 chatter_delay; // 0x1c7
    u8 pad1c8[0x1ca - 0x1c8];
    u8 detonator_type; // 0x1ca
    u8 layer_count;    // 0x1cb
} CHARCONFIG_RUNTIME_s;

typedef struct CHARCONFIG_s {
    CHARCONFIG_RUNTIME_s *runtime;
    unsigned char pad4[4];
    u8 named_layers; // 0x08
    unsigned char pad9[0x10 - 9];
    u32 flags10; // 0x10, 8/0x10: turn rate 1/2 set
} CHARCONFIG_s;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern CHARCONFIG_s charconfig;

#include <stdlib.h>
struct CCEntry00602ff0;

struct CCEntry00602ff0 {
    char *name;
    i32 f4;
    i16 f8;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
};

struct CCList00602ff0 {
    char pad0[0x10];
    CCEntry00602ff0 *entries;
    u16 count;
};
struct CCCharacter_s;
extern CCCharacter_s *g_unk00ace9b8;

#define CCL ((CCList00602ff0 *)g_unk00ace9b8)

#undef CCL
#define W (parser->word_buf)

// from lb1 gameapi/charconfig_unk.cpp
static i32 CC_ReadOnOff(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        return 0;
    }
    return 1;
}

// One flag word of CHARCONFIG_RUNTIME_s seen as bits (CC_hero and friends
// assign single bits from an on/off keyword).
struct CCBits {
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
    u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
    u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
};

struct CCAnimlb1x00628a70 {
    char *name; // 0x00
    u8 pad4[4];
    i16 action_id; // 0x08
    u8 pada[0x28 - 0xa];
};

// No byte arrays here: /GS would move the array of these up beside the cookie.
struct CCEffectlb1x00628a70 {
    i16 character_id; // 0x00
    i16 f2;
    i32 f4[10];
};

struct CCData00628a70 {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x10 - 8];
    CCAnimlb1x00628a70 *animations; // 0x10
    u16 animation_count;            // 0x14
    u8 pad16[0x24 - 0x16];
    CHARCONFIG_RUNTIME_s *runtime; // 0x24
    CCEffectlb1x00628a70 *effects; // 0x28
    u8 pad2c[0x48 - 0x2c];
};

struct CCState00628a70 {
    CCData00628a70 *character;     // 0x00
    CHARCONFIG_RUNTIME_s *runtime; // 0x04
    CCLAYER *layer_scratch;        // 0x08
    u8 named_layers;               // 0x0c
    u8 padd[3];
    CCAnimlb1x00628a70 *animations; // 0x10

    union {
        u32 flags;

        struct {
            u32 flags_low : 7;
            u32 permanent : 1;
        };
    }; // 0x14

    i32 effect_count; // 0x18
    i32 f1c;
    CCEffectlb1x00628a70 *effect_scratch; // 0x20
    i16 character_id;                     // 0x24
    i16 source_id;                        // 0x26
    u16 animation_count;                  // 0x28
    u8 pad2a[2];
    VARIPTR *arena;                // 0x2c
    VARIPTR *arena_end;            // 0x30
    char animation_names[246][32]; // 0x34
};

#define CCS (*(CCState00628a70 *)&g_unk00ace9b8)

// from lb1 gameapi/charconfig_unk.cpp
void CC_fixed_layers(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b5 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// from lb1 gameapi/charconfig_unk.cpp
void CC_crowd_character(NUFPAR *parser) {
    ((CCBits *)&CCS.runtime->flags144)->b6 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

#define CCS (*(CCState00628a70 *)&g_unk00ace9b8)

// from lb1 gameapi/charconfig_unk.cpp
void CC_hair_layer_index(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->hair_layer = NuAToI(parser->word_buf);
    }
}

// from lb1 gameapi/charconfig_unk.cpp
void CC_hat_layer_index(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->hat_layer = NuAToI(parser->word_buf);
    }
}

// from lb1 gameapi/charconfig_unk.cpp
void CC_cape_layer_index(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->cape_layer = NuAToI(parser->word_buf);
    }
}

extern "C" i32 LayerFromName(CHARCONFIG_RUNTIME_s *character, char *name);

// from lb1 gameapi/charconfig_unk.cpp
void CC_hair_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->hair_layer = (i8)LayerFromName((CHARCONFIG_RUNTIME_s *)((struct GCDATA_s *)CCS.runtime), parser->word_buf);
    }
}

// from lb1 gameapi/charconfig_unk.cpp
void CC_cape_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->cape_layer = (i8)LayerFromName((CHARCONFIG_RUNTIME_s *)((struct GCDATA_s *)CCS.runtime), parser->word_buf);
    }
}

// from lb1 gameapi/charconfig_unk.cpp
void CC_hat_layer(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        CCS.runtime->hat_layer = (i8)LayerFromName((CHARCONFIG_RUNTIME_s *)CCS.runtime, parser->word_buf);
    }
}

void Unk_InlineUser_006020b0(NUFPAR *parser, i32 *out) {
    out[0] = CC_ReadOnOff(parser);
    out[1] = CC_ReadOnOff(parser);
    out[2] = CC_ReadOnOff(parser);
}

extern "C" i32 LayerFromName(CHARCONFIG_RUNTIME_s *character, char *name);

// from lb1 gameapi/charconfig_unk.cpp

// from lb1 gameapi/charconfig_unk.cpp
static i32 CC_ReadNumericLayerMask(u32 *mask, NUFPAR *parser) {
    i32 count = 0;
    *mask = 0;
    while (NuFParGetWord(parser) != 0) {
        u32 layer = NuAToI(parser->word_buf);
        if (layer <= 31) {
            *mask |= 1u << layer;
            count++;
        }
    }
    return count;
}

i32 Unk_InlineUser_006022d0(u32 *mask, NUFPAR *parser) {
    return CC_ReadNumericLayerMask(mask, parser);
}

static i32 CC_ReadNamedLayerMask(u32 *mask, NUFPAR *parser) {
    i32 count = 0;
    *mask = 0;
    while (NuFParGetWord(parser) != 0) {
        i32 layer = LayerFromName(charconfig.runtime, parser->word_buf);
        if (layer != -1) {
            *mask |= 1u << layer;
            count++;
        }
    }
    return count;
}

i32 Unk_InlineUser_00602330(u32 *mask, NUFPAR *parser) {
    return CC_ReadNamedLayerMask(mask, parser);
}

// from lb1 gameapi/charconfig_unk.cpp

// from lb1 gameapi/charconfig_unk.cpp
i32 CC_ReadNumericLayerMask(u32 *mask, NUFPAR *parser);

// from lb1 gameapi/charconfig_unk.cpp
static i32 CC_ParseLayers(u32 *mask, NUFPAR *parser) {
    return charconfig.named_layers == 0 ? CC_ReadNumericLayerMask(mask, parser) : CC_ReadNamedLayerMask(mask, parser);
}

i32 Unk_InlineUser_00602390(u32 *mask, NUFPAR *parser) {
    return CC_ParseLayers(mask, parser);
}

// MATCH-EXCEPTION: the original inlines this reader into both callers with no
// out-of-line copy and without rotating the loop; a static inline function
// leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator) (NuFParGetWord(parser) == 0 ? 0 : (*(locator) = NuAToI((parser)->word_buf), 1))

struct CCCharacter_s {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
    u8 pad8[0x16 - 8];
    i16 icon; // 0x16
    u8 pad18[0x2c - 0x18];
    f32 mass;   // 0x2c
    f32 radius; // 0x30
    f32 miny;   // 0x34
    f32 maxy;   // 0x38
    f32 scale;  // 0x3c
};

// saga's charconfig.character; charconfig.runtime follows it.
extern CCCharacter_s *g_unk00ace9b8;

#include <stddef.h>

#define CCS (*(CCState00628a70 *)&g_unk00ace9b8)
struct CharData00629270;
#define CCDATA ((CCData00628a70 *)CDataList)

#undef CCDATA
#undef CCS

struct CharData00629270 {
    char pad0[8];
    char *dir;
    char *name;
    char pad10[0x48 - 0x10];
};
