// gameapi/charconfig_unk.cpp: ported from lb1 (tools/mapping/port.py).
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
    unsigned char pad8[0x20 - 8];
    f32 wheel_front_x;         // 0x20
    f32 wheel_front_z;         // 0x24
    f32 wheel_back_x;          // 0x28
    f32 wheel_back_z;          // 0x2c
    i8 awkward_locator[4];     // 0x30
    u8 awkward_type[4];        // 0x34
    f32 awkward_radius[3];     // 0x38, slot 3 overlaps headlights[0]
    HEADLIGHT_s headlights[2]; // 0x44
    unsigned char pad9c[0xa0 - 0x9c];
    f32 stop_speed;       // 0xa0
    f32 idle_speed;       // 0xa4
    f32 tiptoe_speed;     // 0xa8
    f32 walk_speed;       // 0xac
    f32 run_speed;        // 0xb0
    f32 backwards_factor; // 0xb4
    f32 air_gravity;      // 0xb8
    f32 hover_height;     // 0xbc
    f32 jump_speed;       // 0xc0
    unsigned char padc4[0xcc - 0xc4];
    f32 jump_2_speed; // 0xcc
    unsigned char padd0[0xd8 - 0xd0];
    f32 acceleration; // 0xd8
    f32 hover_time;   // 0xdc
    unsigned char pade0[0xe4 - 0xe0];
    f32 maxheadturn;           // 0xe4
    f32 maxheadtilt;           // 0xe8
    f32 headrotrate;           // 0xec
    f32 cloak_up_angle;        // 0xf0
    f32 cloak_down_angle;      // 0xf4
    f32 viewrange;             // 0xf8
    f32 heardistance;          // 0xfc
    f32 max_viewheight;        // 0x100
    f32 min_viewheight;        // 0x104
    f32 turn_rate_1;           // 0x108
    f32 turn_rate_2;           // 0x10c
    f32 speed_up_time;         // 0x110
    f32 slow_down_time;        // 0x114
    f32 jump_move_speed_scale; // 0x118
    f32 loop_height;           // 0x11c
    f32 blobshadow_size;       // 0x120
    f32 weight;                // 0x124
    f32 stun_die_chance;       // 0x128
    f32 die_air_punch_chance;  // 0x12c
    f32 banking;               // 0x130
    f32 banking2;              // 0x134
    f32 thrust_draw_scale;     // 0x138
    u32 gcdata_flags;          // 0x13c
    unsigned char pad140[0x144 - 0x140];
    u32 flags144;              // 0x144
    u32 flags148;              // 0x148
    u32 flags;                 // 0x14c
    u32 flags150;              // 0x150
    u32 layer_mask_special;    // 0x154
    u32 layer_mask;            // 0x158
    u32 layer_mask_medium;     // 0x15c
    u32 layer_mask_low;        // 0x160
    u32 layer_mask_dead;       // 0x164
    u32 ride_layers_off;       // 0x168
    f32 mediumres_swapdist;    // 0x16c
    f32 lowres_swapdist;       // 0x170
    u32 shadow_locators;       // 0x174, bit per locator
    u32 thrust_locators;       // 0x178
    u32 splat_locators;        // 0x17c
    f32 ai_update_distance[4]; // 0x180
    u8 ai_update_interval[4];  // 0x190
    i16 sfx_misc[6];           // 0x194
    i16 sfx_die;               // 0x1a0
    i16 sfx_hurt;              // 0x1a2
    i16 sfx_doomed;            // 0x1a4
    i16 sfx_grunt;             // 0x1a6
    i16 sfx_engine;            // 0x1a8
    i16 sfx_shoot;             // 0x1aa
    i16 sfx_footstep;          // 0x1ac
    i16 sfx_chatter;           // 0x1ae
    i16 sfx_sabre;             // 0x1b0
    i16 sfx_punch;             // 0x1b2
    i16 sfx_punch_hit;         // 0x1b4
    i16 sfx_beepbeep;          // 0x1b6
    i16 sfx_phobia;            // 0x1b8
    i16 sfx_land_normal;       // 0x1ba
    i16 sfx_land_lunge;        // 0x1bc
    i16 sfx_land_slam;         // 0x1be
    i16 sfx_land_combatroll;   // 0x1c0
    i16 sfx_siren;             // 0x1c2
    i16 bolt_type;             // 0x1c4
    i16 bolt_type_2;           // 0x1c6
    unsigned char pad1c8[0x1ca - 0x1c8];
    i16 weapon_model;           // 0x1ca
    i16 default_items[5];       // 0x1cc
    i16 rider_action;           // 0x1d6
    i16 coin_value;             // 0x1d8
    u8 blobshadow_alpha;        // 0x1da
    i8 grapple_gun_locator;     // 0x1db
    i8 defined_locators[0x10];  // 0x1dc
    i8 weapon_locator[4];       // 0x1ec
    i8 weapon_shoot_locator[4]; // 0x1f0
    i8 streak_col[4];           // 0x1f4
    i8 streak_joints[4][2];     // 0x1f8
    u8 streak_time[4];          // 0x200
    i8 hose_locators[4];        // 0x204
    i8 hand_locators[2];        // 0x208
    i8 grapple_locator[2];      // 0x20a
    i8 pivot_locator_1;         // 0x20c
    i8 pivot_locator_2;         // 0x20d
    i8 backpack_locators[2];    // 0x20e
    i8 debris_locators[2];      // 0x210
    i8 rocket_locator;          // 0x212
    i8 shield_locator;          // 0x213
    i8 head_locator;            // 0x214
    i8 collision_locator;       // 0x215
    i8 thingy_locator;          // 0x216
    i8 helmet_locator;          // 0x217
    i8 hat_locator;             // 0x218
    i8 throw_locator;           // 0x219
    i8 ride_locator;            // 0x21a
    i8 poo_locator;             // 0x21b
    i8 boost_locator;           // 0x21c
    i8 head_joint;              // 0x21d
    i8 cloak_joint;             // 0x21e
    i8 cloak_joint_2;           // 0x21f
    i8 place_locator;           // 0x220
    i8 extra_character_locator; // 0x221
    i8 charplatform_locator;    // 0x222
    i8 cable_locator;           // 0x223
    i8 attracto_count_locator;  // 0x224
    i8 attracto_suck_locator;   // 0x225
    u8 hit_points;              // 0x226
    u8 shield_hit_points;       // 0x227
    i8 hair_layer;              // 0x228
    i8 hat_layer;               // 0x229
    i8 cape_layer;              // 0x22a
    unsigned char pad22b[0x22c - 0x22b];
    i8 backpack_layers[4]; // 0x22c
    u8 wheel_pivot;        // 0x230
    u8 pad231;
    u8 phobias;       // 0x232
    u8 chatter_delay; // 0x233
    unsigned char pad234[0x236 - 0x234];
    u8 detonator_type; // 0x236
    u8 transformatron_type;
    i16 dance_action; // 0x238
    unsigned char pad23a[0x23c - 0x23a];
    u8 layer_count; // 0x23c
    unsigned char pad23d[0x240 - 0x23d];
} CHARCONFIG_RUNTIME_s;

typedef struct CHARCONFIG_s {
    CHARCONFIG_RUNTIME_s *runtime;
    unsigned char pad4[4];
    u8 named_layers; // 0x08
    unsigned char pad9[0x10 - 9];
    u32 flags10; // 0x10, 8/0x10: turn rate 1/2 set
} CHARCONFIG_s;

i32 NuFParGetWord(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x00ace9bc
extern CHARCONFIG_s charconfig;

i32 NuFParGetInt(NUFPAR *parser);

int NuAToI(const char *s);

struct FlagTarget {
    int pad0;
    u32 flags;
};

f32 NuFParGetFloat(NUFPAR *parser);

#include <stdlib.h>

struct CCEffectlb1x006213c0 {
    i16 character_id;
    i16 debris_id;
    i16 action_id;
    u8 bits_on;
    u8 bits_off;
    f32 frame[2];
    u8 particle_rate;
    u8 rumble : 1;
    u8 buzz : 1;
    u8 judder : 1;
    u8 aim_up : 1;
    u8 if_not_blending : 1;
    u32 flags;
    u32 locators;
    u32 surfaces;
    u8 random;
    u8 particle_count;
    i16 sound_id;
    f32 minimum;
    f32 maximum;
};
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

struct CCTab00621e10 {
    i32 f0;
    u32 flags;
};

extern CCTab00621e10 *g_unklb1x00942cb0;
struct CCCharacter_s;
// GLOBAL: LEGOINDY 0x00ace9b8
extern CCCharacter_s *g_unk00ace9b8;
extern CCEntry00602ff0 *g_unklb1x00acb870;
extern u32 g_unk00ace9cc;
extern i32 g_unklb1x00acb87c;
extern u16 g_unklb1x00acb888;
extern i32 *g_unklb1x00acb88c;
extern char g_unklb1x00acb894[][32];

#define CCL ((CCList00602ff0 *)g_unk00ace9b8)

// Not paired with a LIJ1 address: the functions here need it.
static __inline CCEntry00602ff0 *CCEntries00602ff0() {
    if (CCL != 0) {
        return CCL->entries;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static void FUN_00602ff0(CCEntry00602ff0 *src, char *name) {
    g_unklb1x00942cb0[*(i16 *)((char *)src + 8)].flags |= 0x40000;
    if (g_unk00ace9cc & 0x40) {
        g_unklb1x00acb87c += NuStrLen(name) + 1;
        NuStrCpy(g_unklb1x00acb894[g_unklb1x00acb888], name);
        CCEntry00602ff0 *dst;
        if (CCL != 0) {
            dst = CCL->entries + g_unklb1x00acb888;
        } else {
            dst = g_unklb1x00acb870 + g_unklb1x00acb888;
        }
        *dst = *src;
        g_unklb1x00acb888++;
        *g_unklb1x00acb88c += 0x28;
    } else if (CCL != 0 && CCEntries00602ff0() != 0) {
        i32 i;
        for (i = 0; CCL->entries[i].name != 0; i++) {
            if (NuStrICmp(CCL->entries[i].name, name) == 0) {
                break;
            }
        }
        if (i < CCL->count && CCL->entries[i].name != 0) {
            CCEntry00602ff0 *d = &CCL->entries[i];
            d->f4 = src->f4;
            d->fc = src->fc;
            d->fd = src->fd;
            d->f10 = src->f10;
            d->f14 = src->f14;
            d->fe = src->fe;
            d->f18 = src->f18;
            d->ff = src->ff;
            d->f1c = src->f1c;
            d->f20 = src->f20;
            d->f24 = src->f24;
            d->f25 = src->f25;
            d->f26 = src->f26;
            d->f27 = src->f27;
            d->fb = src->fb;
            d->fa = src->fa;
        }
    }
}

#undef CCL
#define W (parser->word_buf)

struct AnimIncEntry {
    char name[0x20];
    void *data;
    i32 count;
};

// GLOBAL: LEGOINDY 0x00ace9b0
static i32 g_unk00ace9b0;
// GLOBAL: LEGOINDY 0x00ace9de
extern i16 g_unk00ace9de;
// GLOBAL: LEGOINDY 0x00ad08b8
static void *g_unk00ad08b8;

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x006020b0
static i32 CC_ReadOnOff(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        return 0;
    }
    return 1;
}

void Unk_InlineUser_006020b0(NUFPAR *parser, i32 *out) {
    out[0] = CC_ReadOnOff(parser);
    out[1] = CC_ReadOnOff(parser);
    out[2] = CC_ReadOnOff(parser);
}

i32 LayerFromName(CHARCONFIG_RUNTIME_s *character, char *name);

// from lb1 gameapi/charconfig_unk.cpp

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x006022d0
static i32 CC_ParseLayerNumbers(u32 *mask, NUFPAR *parser) {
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
    return CC_ParseLayerNumbers(mask, parser);
}

// FUNCTION: LEGOINDY 0x00602330
static i32 CC_ParseLayerNames(u32 *mask, NUFPAR *parser) {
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
    return CC_ParseLayerNames(mask, parser);
}

// from lb1 gameapi/charconfig_unk.cpp

// from lb1 gameapi/charconfig_unk.cpp
i32 CC_ParseLayerNumbers(u32 *mask, NUFPAR *parser);

i32 CC_ParseLayerNames(u32 *mask, NUFPAR *parser);

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x00602390
static i32 CC_ParseLayers(u32 *mask, NUFPAR *parser) {
    return charconfig.named_layers == 0 ? CC_ParseLayerNumbers(mask, parser) : CC_ParseLayerNames(mask, parser);
}

i32 Unk_InlineUser_00602390(u32 *mask, NUFPAR *parser) {
    return CC_ParseLayers(mask, parser);
}

// FUNCTION: LEGOINDY 0x00602610
static void ParseFlagOnOff(FlagTarget *t, u32 mask, NUFPAR *parser) {
    t->flags |= mask;
    if (NuFParGetWord(parser)) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            t->flags &= ~mask;
        }
    }
}

void Unk_InlineUser_00602610(FlagTarget *t, u32 mask, NUFPAR *parser) {
    ParseFlagOnOff(t, mask, parser);
}

// FUNCTION: LEGOINDY 0x00603170
static f32 CC_get_abs_byte_float(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    f32 v;
    *(u32 *)&v = *(u32 *)&f & 0x7fffffff;
    if ((i32)v > 255) {
        v = 0.0f;
    }
    return v;
}

f32 Unk_InlineUser_00603170(NUFPAR *parser) {
    return CC_get_abs_byte_float(parser);
}

// FUNCTION: LEGOINDY 0x00604020
void FUN_00604020(NUFPAR *parser) {
    if (g_unk00ace9de == -1 && g_unk00ad08b8 != 0 && NuFParGetWord(parser) != 0) {
        AnimIncEntry *set = 0;
        i32 i = 0;
        while (i < g_unk00ace9b0 && set == 0) {
            if (NuStrICmp(parser->word_buf, ((AnimIncEntry **)g_unk00ad08b8)[i]->name) == 0) {
                set = ((AnimIncEntry **)g_unk00ad08b8)[i];
            } else {
                i++;
            }
        }
        if (set != 0) {
            for (i32 j = 0; j < set->count; j++) {
                FUN_00602ff0(&((CCEntry00602ff0 *)set->data)[j], ((CCEntry00602ff0 *)set->data)[j].name);
            }
        }
    }
}

// MATCH-EXCEPTION: the original inlines this reader into both callers with no
// out-of-line copy and without rotating the loop; a static inline function
// leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator) (NuFParGetWord(parser) == 0 ? 0 : (*(locator) = NuAToI((parser)->word_buf), 1))

f32 NuFParGetFloat(NUFPAR *parser);

typedef struct nufpcomjmp_s NUFPCOMJMP;

// One flag word of CHARCONFIG_RUNTIME_s seen as bits (CC_hero and friends
// assign single bits from an on/off keyword).
struct CCBits {
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
    u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
    u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
};

f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x006040d0
static void CC_set_locator(NUFPAR *parser, i8 *locator) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= -1 && value < 20) {
            *locator = (i8)value;
        }
    }
}

void Unk_InlineUser_006040d0(NUFPAR *parser, i8 *locator) {
    CC_set_locator(parser, locator);
}

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x00604ba0
static void CC_set_joint(NUFPAR *parser, i8 *joint) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= 0) {
            *joint = (i8)value;
        }
    }
}

void Unk_InlineUser_00604ba0(NUFPAR *parser, i8 *joint) {
    CC_set_joint(parser, joint);
}

extern "C" i32 GetSfxId(const char *name);

// from lb1 gameapi/charconfig_unk.cpp
// FUNCTION: LEGOINDY 0x00604c90
static void CC_set_sfx(NUFPAR *parser, i16 *sfx) {
    if (NuFParGetWord(parser) != 0) {
        *sfx = (i16)GetSfxId(parser->word_buf);
    }
}

void Unk_InlineUser_00604c90(NUFPAR *parser, i16 *sfx) {
    CC_set_sfx(parser, sfx);
}

// FUNCTION: LEGOINDY 0x00605230
void CC_loop_height(NUFPAR *parser) {
    charconfig.runtime->loop_height = NuFParGetFloat(parser);
}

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
// GLOBAL: LEGOINDY 0x00ace9b8
extern CCCharacter_s *g_unk00ace9b8;
// GLOBAL: LEGOINDY 0x00ace9b4
extern i32 g_unk00ace9b4;

i32 LevelObject_FindIndexFromName(char *name);

i32 LevelObject_AddExtra(char *name, i32 kind);

// FUNCTION: LEGOINDY 0x00605940
void CC_icon(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk00ace9b8->icon = LevelObject_FindIndexFromName(parser->word_buf);
        if (g_unk00ace9b8->icon == -1 && g_unk00ace9b4 != 0 && LevelObject_AddExtra(parser->word_buf, 3) != 0) {
            g_unk00ace9b8->icon = LevelObject_FindIndexFromName(parser->word_buf);
            NuStrCat(parser->word_buf, "1");
            LevelObject_AddExtra(parser->word_buf, 3);
        }
    }
}

struct CharacterRuntime_605bc0 {
    char pad0[0x68];
    f32 heardistance;
    char pad6c[0x80 - 0x6c];
    f32 slow_down_time;
};

// from saga-pc legoapi/charconfig.cpp
// FUNCTION: LEGOINDY 0x00605bc0
void CC_heardistance(NUFPAR *parser) {
    ((CharacterRuntime_605bc0 *)charconfig.runtime)->heardistance = NuFParGetFloat(parser);
}

// from saga-pc legoapi/charconfig.cpp
// FUNCTION: LEGOINDY 0x00605c00
void CC_slow_down_time(NUFPAR *parser) {
    ((CharacterRuntime_605bc0 *)charconfig.runtime)->slow_down_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00605cf0
static void CC_SetCDataFlagsj(NUFPAR *parser, u32 flags) {
    g_unk00ace9b8->model_flags |= flags;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        g_unk00ace9b8->model_flags &= ~flags;
    }
}

// FUNCTION: LEGOINDY 0x00605d30
void CC_baddie(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4);
}

// FUNCTION: LEGOINDY 0x00605d70
void CC_jedi(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8);
}

// FUNCTION: LEGOINDY 0x00605db0
void CC_droid(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10);
}

// FUNCTION: LEGOINDY 0x00605df0
void CC_protocol(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x30);
}

// FUNCTION: LEGOINDY 0x00605e30
void CC_astromech(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x50);
}

// FUNCTION: LEGOINDY 0x00605ec0
void CC_bounty_hunter(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000000);
}

// FUNCTION: LEGOINDY 0x00605f10
void CC_blaster(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000080);
}

// FUNCTION: LEGOINDY 0x00605f60
void CC_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000);
}

// FUNCTION: LEGOINDY 0x00605fb0
void CC_zipup(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100000);
}

// FUNCTION: LEGOINDY 0x00606000
void CC_untargetable(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000);
}

// FUNCTION: LEGOINDY 0x00606050
void CC_orientate(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100);
}

// FUNCTION: LEGOINDY 0x006060a0
void CC_neutral(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200);
}

// FUNCTION: LEGOINDY 0x006060f0
void CC_complex_shadow(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000);
}

// FUNCTION: LEGOINDY 0x00606190
void CC_can_open_doors(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400);
}

// FUNCTION: LEGOINDY 0x006061e0
void CC_non_stick(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x800);
}

// FUNCTION: LEGOINDY 0x00606230
void CC_can_shoot_offscreen(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000);
}

// FUNCTION: LEGOINDY 0x00606280
void CC_can_fire(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000000);
}

// FUNCTION: LEGOINDY 0x006062e0
void CC_minikit(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000000);
}

// FUNCTION: LEGOINDY 0x00606f80
void CC_respawn(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000000);
}

// FUNCTION: LEGOINDY 0x00607030
void CC_only_active_when_taken_over(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000000);
}

// FUNCTION: LEGOINDY 0x00607080
void CC_beast(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000000);
}

// FUNCTION: LEGOINDY 0x006070d0
void CC_prefers_brawling(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000000);
}

// FUNCTION: LEGOINDY 0x00607120
void CC_dontpush(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000);
}

// FUNCTION: LEGOINDY 0x00607210
void CC_jetpack(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000);
}

// FUNCTION: LEGOINDY 0x00607260
void CC_oldheadmovement(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000);
}

// FUNCTION: LEGOINDY 0x006072c0
void CC_cannotbigjump(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200000);
}

// FUNCTION: LEGOINDY 0x00607310
void CC_no_offpath_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400000);
}

// FUNCTION: LEGOINDY 0x00607360
void CC_no_kill_parts(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000000);
}

struct TRANSFORMATRONTYPE_s {
    char *name;
    u32 pad4;
};

float NuAToF(const char *s);

// Not paired with a LIJ1 address: the functions here need it.
static void CC_set_timebaseupdatei(NUFPAR *parser, i32 index) {
    if (NuFParGetWord(parser) != 0) {
        f32 distance = NuAToF(parser->word_buf);
        if (NuFParGetWord(parser) != 0) {
            i32 frames = NuAToI(parser->word_buf);
            charconfig.runtime->ai_update_distance[index] = distance;
            charconfig.runtime->ai_update_interval[index] = frames;
            charconfig.flags10 |= 0x20;
        }
    }
}

// All four pass slot 0 in the shipped code.
// FUNCTION: LEGOINDY 0x00607bb0
void CC_set_timebaseupdate1(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607bc0
void CC_set_timebaseupdate2(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607bd0
void CC_set_timebaseupdate3(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607be0
void CC_set_timebaseupdate4(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

struct AnimIncSlot {
    char *name;
    char pad4[0x24];
};

#pragma intrinsic(memcpy)

#include <stddef.h>

// Not paired with a LIJ1 address: the functions here need it.
static f32 CharConfigFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from saga-pc legoapi/charconfig.cpp
// FUNCTION: LEGOINDY 0x006087d0
void CharConfig_CalculateJumpStats(float jump_speed, float gravity, float *duration, float *height) {
    f32 ascent_time = CharConfigFdiv(0.0f - jump_speed, gravity);
    if (duration != NULL) {
        *duration = ascent_time * 2.0f;
    }
    if (height != NULL) {
        *height = jump_speed * ascent_time + gravity * 0.5 * ascent_time * ascent_time;
    }
}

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

struct CCRuntime00628a70 {
    u8 pad0[8];
    i8 *layer_lookup; // 0x08
    char *names;      // 0x0c
    i32 name_count;   // 0x10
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
struct CharData00629270;
#define CCDATA ((CCData00628a70 *)CDataList)

#undef CCDATA
#undef CCS

// FUNCTION: LEGOINDY 0x00601ee0
void CC_name_id(NUFPAR *parser) {
    g_unk00ace9b8->name_id = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x00601f00
void CC_mass(NUFPAR *parser) {
    g_unk00ace9b8->mass = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f20
void CC_radius(NUFPAR *parser) {
    g_unk00ace9b8->radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f40
void CC_miny(NUFPAR *parser) {
    g_unk00ace9b8->miny = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f60
void CC_maxy(NUFPAR *parser) {
    g_unk00ace9b8->maxy = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f80
void CC_scale(NUFPAR *parser) {
    g_unk00ace9b8->scale = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x006025b0
void CC_bsa_default(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            charconfig.flags10 |= 1;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            charconfig.flags10 &= ~1;
        }
    }
}

struct CharData00629270 {
    char pad0[8];
    char *dir;
    char *name;
    char pad10[0x48 - 0x10];
};

struct CharSyslb1x00629270 {
    char pad0[0x1c];
    i16 *playermodelids;
};
