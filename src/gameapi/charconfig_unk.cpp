// gameapi/charconfig_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

typedef struct CCLAYER_s {
    char name[0x18];           // 0x00
    i16 mask_bit;              // 0x18
    i16 hierarchy_layer_index; // 0x1a
} CCLAYER;

typedef struct CHARCONFIG_RUNTIME_s {
    void *layer_fn;  // 0x00
    CCLAYER *layers; // 0x04
    unsigned char pad8[0x20 - 8];
    f32 wheel_front_x;     // 0x20
    f32 wheel_front_z;     // 0x24
    f32 wheel_back_x;      // 0x28
    f32 wheel_back_z;      // 0x2c
    i8 awkward_locator[4]; // 0x30
    u8 awkward_type[4];    // 0x34
    f32 awkward_radius[4]; // 0x38
    f32 stop_speed;        // 0x48
    f32 idle_speed;        // 0x4c
    f32 tiptoe_speed;      // 0x50
    f32 walk_speed;        // 0x54
    f32 run_speed;         // 0x58
    f32 backwards_factor;  // 0x5c
    f32 air_gravity;       // 0x60
    f32 hover_height;      // 0x64
    f32 jump_speed;        // 0x68
    unsigned char pad6c[0x74 - 0x6c];
    f32 jump_2_speed; // 0x74
    unsigned char pad78[0x80 - 0x78];
    f32 acceleration; // 0x80
    f32 hover_time;   // 0x84
    unsigned char pad88[0x8c - 0x88];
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
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 turbo;                 // 0xd8
    f32 headlight_colour[3];   // 0xdc
    f32 headlight_angle;       // 0xe8
    i32 headlight_xang;        // 0xec
    u32 gcdata_flags;          // 0xf0
    unsigned char padf4[0xf8 - 0xf4];
    u32 flagsf8;               // 0xf8
    u32 flagsfc;               // 0xfc
    u32 flags100;              // 0x100
    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_grunt;             // 0x154
    i16 sfx_engine;            // 0x156
    i16 sfx_shoot;             // 0x158
    i16 sfx_footstep;          // 0x15a
    i16 sfx_chatter;           // 0x15c
    i16 sfx_sabre;             // 0x15e
    i16 sfx_punch;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    unsigned char pad168[0x16c - 0x168];
    i16 weapon_model;     // 0x16c
    i16 default_items[5]; // 0x16e
    i16 rider_action;     // 0x178
    i16 coin_value;       // 0x17a
    u8 hit_points;        // 0x17c
    u8 shield_hit_points; // 0x17d
    u8 blobshadow_alpha;  // 0x17e
    unsigned char pad17f[0x180 - 0x17f];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_locators[4][2];   // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 rocket_locator;          // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 hair_layer;              // 0x19e
    i8 hat_layer;               // 0x19f
    unsigned char pad1a0[0x1a1 - 0x1a0];
    i8 streak_col;              // 0x1a1
    i8 head_joint;              // 0x1a2
    i8 cloak_joint;             // 0x1a3
    i8 cloak_joint_2;           // 0x1a4
    i8 place_locator;           // 0x1a5
    i8 cape_layer;              // 0x1a6
    i8 extra_character_locator; // 0x1a7
    i8 pivot_locator_1;         // 0x1a8
    i8 pivot_locator_2;         // 0x1a9
    i8 headlight_locator[2];    // 0x1aa
    i8 backpack_locators[2];    // 0x1ac
    i8 hose_locators[4];        // 0x1ae
    i8 defined_locators[0x10];  // 0x1b2
    i8 charplatform_locator;    // 0x1c2
    i8 tether_locator;          // 0x1c3
    u8 wheel_pivot;             // 0x1c4
    unsigned char pad1c5[0x1c6 - 0x1c5];
    u8 phobias;       // 0x1c6
    u8 chatter_delay; // 0x1c7
    unsigned char pad1c8[0x1ca - 0x1c8];
    u8 detonator_type; // 0x1ca
    u8 layer_count;    // 0x1cb
} CHARCONFIG_RUNTIME_s;

typedef struct CHARCONFIG_s {
    CHARCONFIG_RUNTIME_s *runtime;
    unsigned char pad4[4];
    u8 named_layers; // 0x08
    unsigned char pad9[0x10 - 9];

    union {
        u32 flags10; // 0x10, 4/8: turn rate 1/2 set

        struct {
            u32 flags10_low : 7;
            u32 default_items_set : 1;
        };
    };
} CHARCONFIG_s;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern CHARCONFIG_s charconfig;

struct FlagTarget {
    int pad0;
    u32 flags;
};

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

#include <stdlib.h>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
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

extern CCTab00621e10 *g_unk00917eb8;
struct CCCharacter_s;
extern CCCharacter_s *g_unk00ace9b8;
extern CCEntry00602ff0 *g_unk00ace9c8;
extern u32 g_unk00ace9cc;
extern i32 g_unk00ace9d4;
extern u16 g_unk00ace9e0;
extern i32 *g_unk00ace9e4;
extern char g_unk00ace9ec[][32];

#define CCL ((CCList00602ff0 *)g_unk00ace9b8)

static __inline CCEntry00602ff0 *CCEntries00602ff0() {
    if (CCL != 0) {
        return CCL->entries;
    }
    return 0;
}

static void FUN_00602ff0(CCEntry00602ff0 *src, char *name) {
    g_unk00917eb8[*(i16 *)((char *)src + 8)].flags |= 0x40000;
    if (g_unk00ace9cc & 0x20) {
        g_unk00ace9d4 += NuStrLen(name) + 1;
        NuStrCpy(g_unk00ace9ec[g_unk00ace9e0], name);
        CCEntry00602ff0 *dst;
        if (CCL != 0) {
            dst = CCL->entries + g_unk00ace9e0;
        } else {
            dst = g_unk00ace9c8 + g_unk00ace9e0;
        }
        *dst = *src;
        g_unk00ace9e0++;
        *g_unk00ace9e4 += 0x28;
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

static i32 g_unk00ace9b0;
extern i16 g_unk00ace9de;
static void *g_unk00ad08b8;

i32 CC_ReadNumericLayerMask(u32 *mask, NUFPAR *parser);

// from lb1 gameapi/charconfig_unk.cpp

// from lb1 gameapi/charconfig_unk.cpp
i32 CC_ReadNumericLayerMask(u32 *mask, NUFPAR *parser);

void CC_bsa_default(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
            charconfig.flags10 |= 1;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
            charconfig.flags10 &= ~1;
        }
    }
}

static void ParseFlagOnOff(FlagTarget *t, u32 mask, NUFPAR *parser) {
    t->flags |= mask;
    if (NuFParGetWord(parser)) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            t->flags &= ~mask;
        }
    }
}

struct CCEntry00621e10 {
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

struct CCEffect00602650 {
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

i32 NuFParGetLine(NUFPAR *parser);
extern APIDEBRISSYS_s *perm_debrissys;
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
extern "C" i32 NuFParGetInt(NUFPAR *parser);
extern "C" i32 GetSfxId(const char *name);
static f32 NuFabs(f32 f);
extern u32 g_unkaca1e8;

// from lb1 gameapi/charconfig_unk.cpp
static void CC_anim_start(NUFPAR *parser, CCEntry00621e10 *animation, i32 character_id, CCEffect00602650 *effects, i32 *effect_count) {
    CCEffect00602650 *effect;
    i16 action_id = *(i16 *)((char *)animation + 8);
    if (action_id == -1) {
        return;
    }
    effect = &effects[*effect_count];
    effect->character_id = character_id;
    effect->debris_id = -1;
    effect->action_id = *(i16 *)((char *)animation + 8);
    effect->rumble = 0;
    effect->buzz = 0;
    effect->judder = 0;
    effect->aim_up = 0;
    effect->if_not_blending = 0;
    effect->flags = 0x0;
    effect->locators = 0;
    effect->random = 0;
    effect->particle_count = 0;
    effect->sound_id = -1;
    effect->surfaces = 0xffffffff;
    effect->bits_on = 0;
    effect->bits_off = 0;
    effect->frame[0] = 1.0f;
    effect->frame[1] = 1.0f;
    effect->minimum = 0.0f;
    effect->maximum = 0.0f;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        if (NuStrICmp(parser->word_buf, "deb_name") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (perm_debrissys != 0) {
                    effect->debris_id = (i16)FindGameDebris((APIDEBRISSYS_s *)perm_debrissys, parser->word_buf);
                } else {
                    effect->debris_id = -1;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "condition") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "on_ground") == 0) {
                    effect->flags |= 0x10;
                } else if (NuStrICmp(parser->word_buf, "under_water") == 0) {
                    effect->flags |= 0x20;
                } else if (NuStrICmp(parser->word_buf, "above_water") == 0) {
                    effect->flags |= 0x40;
                } else if (NuStrICmp(parser->word_buf, "intersect_water") == 0) {
                    effect->flags |= 0x80;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "in_only") == 0) {
            effect->flags |= 0x100;
        } else if (NuStrICmp(parser->word_buf, "not_in") == 0) {
            effect->flags |= 0x200;
        } else if (NuStrICmp(parser->word_buf, "player_only") == 0) {
            effect->flags |= 0x400;
        } else if (NuStrICmp(parser->word_buf, "num_particles") == 0) {
            const i32 count = NuFParGetInt(parser);
            if (count > 0) {
                effect->flags |= 1;
                effect->particle_count = (u8)count;
            }
        } else if (NuStrICmp(parser->word_buf, "aim_particles") == 0 || NuStrICmp(parser->word_buf, "aim_particle") == 0) {
            effect->flags |= 0x8000000;
            if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "up") == 0) {
                effect->aim_up = 1;
            }
        } else if (NuStrICmp(parser->word_buf, "frame") == 0 || NuStrICmp(parser->word_buf, "frame1") == 0) {
            effect->frame[0] = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "frame2") == 0) {
            effect->frame[1] = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "random") == 0) {
            effect->random = (u8)(NuFParGetFloat(parser) * 255.0f);
        } else if (NuStrICmp(parser->word_buf, "rumble") == 0) {
            effect->rumble = 1;
        } else if (NuStrICmp(parser->word_buf, "buzz") == 0) {
            effect->buzz = 1;
        } else if (NuStrICmp(parser->word_buf, "judder") == 0) {
            effect->judder = 1;
        } else if (NuStrICmp(parser->word_buf, "timing") == 0) {
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "constant") == 0) {
                    effect->flags |= 4;
                } else if (NuStrICmp(parser->word_buf, "between") == 0) {
                    effect->flags |= 8;
                } else if (NuStrICmp(parser->word_buf, "if_not_blending") == 0) {
                    effect->if_not_blending = 1;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "particles_per_frame") == 0) {
            i32 rate = abs(NuFParGetInt(parser));
            if (rate > 255) {
                rate = 255;
            }
            effect->flags |= 1;
            effect->particle_rate = (u8)rate;
        } else if (NuStrICmp(parser->word_buf, "particles_per_second") == 0) {
            i32 rate = abs(NuFParGetInt(parser));
            if (rate > 255) {
                rate = 255;
            }
            effect->flags |= 0x800001;
            effect->particle_rate = (u8)rate;
        } else if (NuStrICmp(parser->word_buf, "locators") == 0) {
            while (NuFParGetWord(parser) != 0) {
                const u32 locator = NuAToI(parser->word_buf);
                if (locator <= 19) {
                    effect->locators |= 1u << locator;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "sfx") == 0) {
            if (NuFParGetWord(parser) != 0) {
                effect->sound_id = (i16)GetSfxId(parser->word_buf);
            }
        } else if (NuStrICmp(parser->word_buf, "sfx_2d") == 0) {
            effect->flags &= ~0x0;
        } else if (NuStrICmp(parser->word_buf, "volume") == 0) {
            effect->minimum = NuFabs(NuFParGetFloat(parser));
            effect->flags |= 0x10000;
        } else if (NuStrICmp(parser->word_buf, "surfaces") == 0) {
            if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "non_solid") == 0) {
                effect->surfaces = ~g_unkaca1e8;
            }
        } else if (NuStrICmp(parser->word_buf, "at_ter_surface") == 0) {
            effect->flags |= 0x2000;
        } else if (NuStrICmp(parser->word_buf, "at_obj_bottom") == 0) {
            effect->flags |= 0x1000;
        } else if (NuStrICmp(parser->word_buf, "at_locator_average") == 0) {
            effect->flags |= 0x800;
        } else if (NuStrICmp(parser->word_buf, "at_ter_layer") == 0) {
            effect->flags |= 0x4000;
        } else if (NuStrICmp(parser->word_buf, "min_mode") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "xz_speed") == 0) {
                    effect->flags |= 0x40000;
                } else if (NuStrICmp(parser->word_buf, "xyz_speed") == 0) {
                    effect->flags |= 0x100000;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "max_mode") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "xz_speed") == 0) {
                    effect->flags |= 0x80000;
                } else if (NuStrICmp(parser->word_buf, "xyz_speed") == 0) {
                    effect->flags |= 0x200000;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "min_val") == 0) {
            effect->minimum = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "max_val") == 0) {
            effect->maximum = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "at_obj_speed") == 0) {
            effect->flags |= 0x400000;
        } else if (NuStrICmp(parser->word_buf, "left_footprint") == 0 || NuStrICmp(parser->word_buf, "left_footstep") == 0 ||
                   NuStrICmp(parser->word_buf, "footstep") == 0) {
            effect->flags |= 0x1000000;
        } else if (NuStrICmp(parser->word_buf, "right_footprint") == 0 || NuStrICmp(parser->word_buf, "right_footstep") == 0) {
            effect->flags |= 0x2000000;
        } else if (NuStrICmp(parser->word_buf, "use_locator_matrix") == 0) {
            effect->flags |= 0x4000000;
        } else if (NuStrICmp(parser->word_buf, "bits_on") == 0) {
            while (NuFParGetWord(parser) != 0) {
                const u32 bit = NuAToI(parser->word_buf);
                if (bit <= 7) {
                    effect->bits_on |= 1 << bit;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "bits_off") == 0) {
            while (NuFParGetWord(parser) != 0) {
                const u32 bit = NuAToI(parser->word_buf);
                if (bit <= 7) {
                    effect->bits_off |= 1 << bit;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "hair_layer_on") == 0) {
            effect->flags |= 0x10000000;
        } else if (NuStrICmp(parser->word_buf, "hair_layer_off") == 0) {
            effect->flags |= 0x20000000;
        } else if (NuStrICmp(parser->word_buf, "hat_layer_off") == 0) {
            effect->flags |= 0x40000000;
        } else if (NuStrICmp(parser->word_buf, "effect_end") == 0) {
            ++*effect_count;
            break;
        }
    }
}

void Unk_InlineUser_00602650(NUFPAR *parser, CCEntry00621e10 *animation, i32 character_id, CCEffect00602650 *effects, i32 *effect_count) {
    CC_anim_start(parser, animation, character_id, effects, effect_count);
}

void Unk_InlineUser_00602610(FlagTarget *t, u32 mask, NUFPAR *parser) {
    ParseFlagOnOff(t, mask, parser);
}

static f32 CC_get_abs_byte_float(NUFPAR *parser) {
    f32 f = NuFParGetFloat(parser);
    f32 v;
    *(u32 *)&v = *(u32 *)&f & 0x7fffffff;
    if ((i32)v > 255) {
        v = 0.0f;
    }
    return v;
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

static void CharConfigLimitDiagnostic(...) {
}

extern i32 g_unk00acd758;
extern i32 g_unk00acd75c;

static void CharConfigWordDiagnostic(...) {
}

extern i32 g_unk00acd764;
void NuMemCpy(void *destination, const void *source, u32 count);
i32 ActionFromName(const char *name);
u32 ParseAnimStance(char *name, i32 alternate);

struct CCEffect006213c0 {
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

extern i32 g_unk00963fe8;
void FUN_00621e10(CCEntry00621e10 *src, char *name);

f32 Unk_InlineUser_00603170(NUFPAR *parser) {
    return CC_get_abs_byte_float(parser);
}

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

// from lb1 gameapi/charconfig_unk.cpp
static void CC_set_locator(NUFPAR *parser, i8 *locator) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= -1 && value < 20) {
            *locator = (i8)value;
        }
    }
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
extern CCCharacter_s *g_unk00ace9b8;
extern i32 g_unk00ace9b4;

extern "C" i32 LevelObject_AddExtra(char *name, i32 kind);

// One flag word of CHARCONFIG_RUNTIME_s seen as bits: the on/off keywords assign single bits.
struct CCBits {
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
    u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
    u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
};

extern "C" i32 NuFParGetInt(NUFPAR *parser);
i16 DefinedLocators_FindIX(char *name);
i32 ActionFromName(const char *name);
i16 PlayerItemType_FindIXFromName(char *name);
extern "C" i32 LevelObject_FindIndexFromName(char *name);

static f32 NuFabs(f32 f) {
    f32 r;
    *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
    return r;
}

extern "C" i32 GetSfxId(const char *name);

// The keyword handlers from here on are from lb1 gameapi/charconfig_unk.cpp. Each is named after the keyword that the
// exe's own table lists it under; field offsets, flags and bits are read from LIJ1's code.
void CC_collision_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->collision_locator);
}

void CC_weapon_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_locator[0]);
}

void CC_weapon_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_locator[1]);
}

void CC_weapon_locator_3(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_locator[2]);
}

void CC_weapon_locator_4(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_locator[3]);
}

void CC_weapon_shoot_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[0]);
}

void CC_weapon_shoot_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[1]);
}

void CC_weapon_shoot_locator_3(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[2]);
}

void CC_weapon_shoot_locator_4(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[3]);
}

void CC_shield_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->shield_locator);
}

void CC_throw_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->throw_locator);
}

void CC_place_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->place_locator);
}

void CC_grapple_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->grapple_locator[0]);
    CC_set_locator(parser, &charconfig.runtime->grapple_locator[1]);
}

void CC_extra_character_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->extra_character_locator);
}

void CC_charplatform_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->charplatform_locator);
}

void CC_tether_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->tether_locator);
}

void CC_pivot_locator_1(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->pivot_locator_1);
}

void CC_pivot_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->pivot_locator_2);
}

void CC_ride_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->ride_locator);
}

void CC_poo_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->poo_locator);
}

void CC_head_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->head_locator);
}

void CC_rocket_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->rocket_locator);
}

void CC_thingy_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->thingy_locator);
}

void CC_helmet_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->helmet_locator);
}

void CC_hat_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->hat_locator);
}

void CC_shadow_locators(NUFPAR *parser) {
    u32 locator;
    charconfig.runtime->shadow_locators = 0;
    while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
        if (locator <= 19) {
            charconfig.runtime->shadow_locators |= 1u << locator;
        }
    }
}

void CC_thrust_locators(NUFPAR *parser) {
    u32 locator;
    charconfig.runtime->thrust_locators = 0;
    while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
        if (locator <= 19) {
            charconfig.runtime->thrust_locators |= 1u << locator;
        }
    }
}

void CC_hand_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 2; i++) {
        charconfig.runtime->hand_locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 19) {
                charconfig.runtime->hand_locators[i] = (i8)locator;
            }
        }
    }
}

void CC_backpack_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 2; i++) {
        charconfig.runtime->backpack_locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 19) {
                charconfig.runtime->backpack_locators[i] = (i8)locator;
            }
        }
    }
}

static void CC_set_streak_locators(NUFPAR *parser, i8 *locators) {
    for (i32 i = 0; i < 2; i++) {
        locators[i] = -1;
        if (NuFParGetWord(parser) != 0) {
            u32 locator = NuAToI(parser->word_buf);
            if (locator <= 19) {
                locators[i] = (i8)locator;
            }
        }
    }
}

void CC_streak_1_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, charconfig.runtime->streak_locators[0]);
}

void CC_streak_2_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, charconfig.runtime->streak_locators[1]);
}

void CC_streak_3_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, charconfig.runtime->streak_locators[2]);
}

void CC_streak_4_locators(NUFPAR *parser) {
    CC_set_streak_locators(parser, charconfig.runtime->streak_locators[3]);
}

void CC_headlight_locator(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->headlight_locator[0]);
}

void CC_headlight_locator_2(NUFPAR *parser) {
    CC_set_locator(parser, &charconfig.runtime->headlight_locator[1]);
}

void CC_headlight_colour(NUFPAR *parser) {
    charconfig.runtime->headlight_colour[0] = NuFParGetFloat(parser);
    charconfig.runtime->headlight_colour[1] = NuFParGetFloat(parser);
    charconfig.runtime->headlight_colour[2] = NuFParGetFloat(parser);
}

extern i32 g_unk00963fec;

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

// from lb1 gameapi/charconfig_unk.cpp
void CC_headlight_angle(NUFPAR *parser) {
    f32 angle = NuSinApprox(0x4000 - (i32)((NuFParGetFloat(parser) * 65536.0f) / -360.0f));
    *(f32 *)((u8 *)(CCS.runtime) + 0xe8) = angle;
}

void CC_headlight_xang(NUFPAR *parser) {
    f32 angle = NuFParGetFloat(parser);
    charconfig.runtime->headlight_xang = (i32)(angle * 65536.0f / 360.0f);
}

void CC_splat_locators(NUFPAR *parser) {
    charconfig.runtime->splat_locators = 0;
    while (NuFParGetWord(parser) != 0) {
        u32 locator = NuAToI(parser->word_buf);
        if (locator <= 19) {
            charconfig.runtime->splat_locators |= 1 << locator;
        }
    }
}

void CC_define_locator(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        i32 index = DefinedLocators_FindIX(parser->word_buf);
        if (index >= 0 && index < 0x10) {
            charconfig.runtime->defined_locators[index] = (i8)NuFParGetInt(parser);
        }
    }
}

// from lb1 gameapi/charconfig_unk.cpp
static void CC_set_joint(NUFPAR *parser, i8 *joint) {
    if (NuFParGetWord(parser) != 0) {
        i32 value = NuAToI(parser->word_buf);
        if (value >= 0) {
            *joint = (i8)value;
        }
    }
}

void CC_head_joint(NUFPAR *parser) {
    CC_set_joint(parser, &charconfig.runtime->head_joint);
}

void CC_cloak_joint(NUFPAR *parser) {
    CC_set_joint(parser, &charconfig.runtime->cloak_joint);
}

void CC_cloak_joint2(NUFPAR *parser) {
    CC_set_joint(parser, &charconfig.runtime->cloak_joint_2);
}

// from lb1 gameapi/charconfig_unk.cpp
static void CC_set_sfx(NUFPAR *parser, i16 *sfx) {
    if (NuFParGetWord(parser) != 0) {
        *sfx = (i16)GetSfxId(parser->word_buf);
    }
}

void CC_sfx_die(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_die);
}

void CC_sfx_hurt(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_hurt);
}

void CC_sfx_grunt(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_grunt);
}

void CC_sfx_engine(NUFPAR *parser) {
    i16 *engine = &charconfig.runtime->sfx_engine;
    if (NuFParGetWord(parser) != 0) {
        *engine = (i16)GetSfxId(parser->word_buf);
    }
    charconfig.runtime->flagsfc &= ~0x20000000;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "move_only") == 0) {
        charconfig.runtime->flagsfc |= 0x20000000;
    }
}

void CC_sfx_shoot(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_shoot);
}

void CC_sfx_footstep(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_footstep);
}

void CC_sfx_chatter(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_chatter);
}

void CC_chatter_delay(NUFPAR *parser) {
    charconfig.runtime->chatter_delay = NuFParGetInt(parser);
}

void CC_sfx_sabre(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_sabre);
}

void CC_sfx_punch(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_punch);
}

void CC_sfx_punch_hit(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_punch_hit);
}

void CC_sfx_beepbeep(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_beepbeep);
}

void CC_sfx_phobia(NUFPAR *parser) {
    CC_set_sfx(parser, &charconfig.runtime->sfx_phobia);
}

void CC_sfx_misc(NUFPAR *parser) {
    i32 index;
    for (index = 0; index < 6; index++) {
        if (charconfig.runtime->sfx_misc[index] == -1) {
            break;
        }
    }
    if (index < 6 && NuFParGetWord(parser) != 0) {
        charconfig.runtime->sfx_misc[index] = (i16)GetSfxId(parser->word_buf);
    }
    index++;
    if (index < 6) {
        charconfig.runtime->sfx_misc[index] = -1;
    }
}

void CC_clear_sfx_misc(NUFPAR *parser) {
    charconfig.runtime->sfx_misc[0] = -1;
}

void CC_hero(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b10 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_villain(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b10 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_cloak_up_angle(NUFPAR *parser) {
    charconfig.runtime->cloak_up_angle = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_cloak_down_angle(NUFPAR *parser) {
    charconfig.runtime->cloak_down_angle = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_viewrange(NUFPAR *parser) {
    charconfig.runtime->viewrange = NuFParGetFloat(parser);
}

void CC_heardistance(NUFPAR *parser) {
    charconfig.runtime->heardistance = NuFParGetFloat(parser);
}

void CC_max_viewheight(NUFPAR *parser) {
    charconfig.runtime->max_viewheight = NuFParGetFloat(parser);
}

void CC_min_viewheight(NUFPAR *parser) {
    charconfig.runtime->min_viewheight = NuFParGetFloat(parser);
}

void CC_mediumres_swapdist(NUFPAR *parser) {
    charconfig.runtime->mediumres_swapdist = NuFParGetFloat(parser);
}

void CC_lowres_swapdist(NUFPAR *parser) {
    charconfig.runtime->lowres_swapdist = NuFParGetFloat(parser);
}

void CC_turn_rate_1(NUFPAR *parser) {
    f32 rate = NuFParGetFloat(parser);
    if (rate > 0.0f) {
        charconfig.runtime->turn_rate_1 = rate;
        charconfig.flags10 |= 4;
    }
}

void CC_turn_rate_2(NUFPAR *parser) {
    f32 rate = NuFParGetFloat(parser);
    if (rate > 0.0f) {
        charconfig.runtime->turn_rate_2 = rate;
        charconfig.flags10 |= 8;
    }
}

static void CC_SetGCDataFlagsj(NUFPAR *parser, u32 flags) {
    charconfig.runtime->gcdata_flags |= flags;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        charconfig.runtime->gcdata_flags &= ~flags;
    }
}

void CC_banking(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x1);
}

void CC_choke(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x2);
}

void CC_lightning(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x4);
}

void CC_resist_zap(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x4000);
}

void CC_has_no_turn(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10000);
}

void CC_ghost(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8000);
}

void CC_speed_up_time(NUFPAR *parser) {
    charconfig.runtime->speed_up_time = NuFParGetFloat(parser);
}

void CC_slow_down_time(NUFPAR *parser) {
    charconfig.runtime->slow_down_time = NuFParGetFloat(parser);
}

void CC_jump_move_speed_scale(NUFPAR *parser) {
    charconfig.runtime->jump_move_speed_scale = NuFParGetFloat(parser);
}

void CC_loop_height(NUFPAR *parser) {
    charconfig.runtime->loop_height = NuFParGetFloat(parser);
}

void CC_no_tiptoe(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8);
}

void CC_already_got_hat(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10);
}

void CC_not_got_hat(NUFPAR *parser) {
    charconfig.runtime->gcdata_flags &= ~0x10;
}

void CC_punch_weapon_out(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x20);
}

void CC_can_take_over(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x40);
}

void CC_turning_circle(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x100);
}

void CC_slide_orientation(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x200);
}

void CC_can_use_cable(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x400);
}

void CC_extra_toggle(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80000000);
}

void CC_can_flatten(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x1000);
}

void CC_tightrope_walk(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80000);
}

void CC_car_wheels(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x100000);
}

void CC_is_a_girl(NUFPAR *parser) {
    charconfig.runtime->gcdata_flags |= 0x20000;
}

void CC_is_a_boy(NUFPAR *parser) {
    charconfig.runtime->gcdata_flags &= ~0x20000;
}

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

void CC_weapon(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        charconfig.runtime->weapon_model = LevelObject_FindIndexFromName(parser->word_buf);
    }
}

void CC_default_item(NUFPAR *parser) {
    if (!charconfig.default_items_set) {
        charconfig.default_items_set = 1;
        for (i32 i = 0; i < 5; i++) {
            charconfig.runtime->default_items[i] = -1;
        }
    }
    if (NuFParGetWord(parser) != 0) {
        i32 i;
        for (i = 0; i < 5; i++) {
            if (charconfig.runtime->default_items[i] == -1) {
                break;
            }
        }
        if (i < 5) {
            charconfig.runtime->default_items[i] = PlayerItemType_FindIXFromName(parser->word_buf);
        }
    }
}

void CC_clear_default_items(NUFPAR *parser) {
    charconfig.default_items_set = 1;
    for (i32 i = 0; i < 5; i++) {
        charconfig.runtime->default_items[i] = -1;
    }
}

void CC_shield_hit_points(NUFPAR *parser) {
    charconfig.runtime->shield_hit_points = NuFParGetInt(parser);
}

void CC_stop_speed(NUFPAR *parser) {
    charconfig.runtime->stop_speed = NuFParGetFloat(parser);
}

void CC_idle_speed(NUFPAR *parser) {
    charconfig.runtime->idle_speed = NuFParGetFloat(parser);
}

void CC_tiptoe_speed(NUFPAR *parser) {
    charconfig.runtime->tiptoe_speed = NuFParGetFloat(parser);
}

void CC_walk_speed(NUFPAR *parser) {
    charconfig.runtime->walk_speed = NuFParGetFloat(parser);
}

void CC_run_speed(NUFPAR *parser) {
    charconfig.runtime->run_speed = NuFParGetFloat(parser);
}

void CC_backwards_factor(NUFPAR *parser) {
    charconfig.runtime->backwards_factor = NuFParGetFloat(parser);
}

void CC_air_gravity(NUFPAR *parser) {
    charconfig.runtime->air_gravity = NuFParGetFloat(parser);
}

void CC_jump_speed(NUFPAR *parser) {
    charconfig.runtime->jump_speed = NuFParGetFloat(parser);
}

void CC_jump_2_speed(NUFPAR *parser) {
    charconfig.runtime->jump_2_speed = NuFParGetFloat(parser);
}

void CC_acceleration(NUFPAR *parser) {
    charconfig.runtime->acceleration = NuFParGetFloat(parser);
}

void CC_streak(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "red") == 0) {
            charconfig.runtime->streak_col = 0;
        } else if (NuStrICmp(parser->word_buf, "green") == 0) {
            charconfig.runtime->streak_col = 1;
        } else if (NuStrICmp(parser->word_buf, "blue") == 0) {
            charconfig.runtime->streak_col = 2;
        } else if (NuStrICmp(parser->word_buf, "purple") == 0) {
            charconfig.runtime->streak_col = 3;
        }
    }
}

void CC_hit_points(NUFPAR *parser) {
    charconfig.runtime->hit_points = NuFParGetInt(parser);
}

static void CC_SetCDataFlagsj(NUFPAR *parser, u32 flags) {
    g_unk00ace9b8->model_flags |= flags;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        g_unk00ace9b8->model_flags &= ~flags;
    }
}

void CC_baddie(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4);
}

void CC_jedi(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8);
}

void CC_droid(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10);
}

void CC_protocol(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x30);
}

void CC_astromech(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x50);
}

void CC_cannon(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x800);
}

void CC_bounty_hunter(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000000);
}

void CC_blaster(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000080);
}

void CC_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000);
}

void CC_zipup(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100000);
}

void CC_untargetable(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000);
}

void CC_orientate(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x100);
}

void CC_neutral(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200);
}

void CC_complex_shadow(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000);
}

void CC_shadow_orientation(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x200000);
}

void CC_can_open_doors(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400);
}

void CC_non_stick(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x800);
}

void CC_can_shoot_offscreen(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x1000);
}

void CC_can_fire(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x10000000);
}

void CC_not_using_item_sys(NUFPAR *parser) {
    charconfig.runtime->flagsfc |= 0x800000;
}

void CC_minikit(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000000);
}

void CC_minikit_with_scene(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000000);
    ((CCBits *)&charconfig.runtime->flagsf8)->b1 = g_unk00ace9b8->model_flags >> 26;
}

void CC_minikit_noscenewhenplayable(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b12 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_lift_hover(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b7 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_flatten_die(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b28 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_blend_to_shoot(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b30 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_supercounter_character(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flags100)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_critter(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flags100)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_poo(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b1 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_super_carry(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_zap(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_put_weapon_away_on_shoot(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_always_stop_to_shoot(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b5 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_second_shot_only(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b6 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_start_punch_sfx(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b7 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_single_jump_slam(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b8 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_draw_rider(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b9 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_shoot_backwards(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b12 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_glide_anytime(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b8 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_communicate(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b9 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_immune_to_magnets(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b10 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_immune_to_forcepush(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b11 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_cannot_kill(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b13 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wait_for_weapon_in_out(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b14 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_double_jump_hover(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b15 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_category(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b16 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_force(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b17 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_white_flash(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b18 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_buck_rider(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b19 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_die_usecurrentlayers(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b20 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_weapon_draw(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b23 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_jump_fire(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b24 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_hover_over_mud(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b25 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_toggle_if_not_in_collection(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b26 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_toggle_if_in_minikit_bonus(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b27 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_deflect_bolts_in_minikit_bonus(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b28 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_has_grapple(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b29 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_hover_wings(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b30 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_has_whip(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b31 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_can_scream(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b13 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_respawn(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000000);
}

void CC_vehicle(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000);
    charconfig.runtime->flagsfc |= 0x800000;
}

void CC_only_active_when_taken_over(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000000);
}

void CC_beast(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x40000000);
}

void CC_prefers_brawling(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x80000000);
}

void CC_dontpush(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x4000);
}

void CC_dont_move_out_of_way(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x2000);
}

void CC_dontmove(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x80);
}

void CC_jetpack(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x8000);
}

void CC_oldheadmovement(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x20000);
}

void CC_atatheadmovement(NUFPAR *parser) {
    charconfig.runtime->flagsfc |= 0x1;
}

void CC_cannotbigjump(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x200000);
}

void CC_no_offpath_teleport(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x400000);
}

void CC_no_kill_parts(NUFPAR *parser) {
    CC_SetCDataFlagsj(parser, 0x2000000);
}

void CC_high_jump(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x400000);
}

void CC_super_strength(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x800000);
}

struct TRANSFORM_TYPE_s {
    char *name; // 0x00
    u8 *id;     // 0x04
};

extern TRANSFORM_TYPE_s *TransformTypes;

struct CCTransformBits {
    u32 low : 15;
    u32 transformatron_type : 2;
    u32 high : 15;
};

void CC_transformatron(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x1000000);
    ((CCTransformBits *)&charconfig.runtime->flagsfc)->transformatron_type = 0;
    if (TransformTypes != 0 && parser->word_buf[0] != 0) {
        for (i32 i = 0; TransformTypes[i].name != 0; i++) {
            if (NuStrICmp(parser->word_buf, TransformTypes[i].name) == 0) {
                ((CCTransformBits *)&charconfig.runtime->flagsfc)->transformatron_type = i + 1;
                return;
            }
        }
    }
}

void CC_bypass_security(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x2000000);
}

void CC_hazard_protection(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x4000000);
}

void CC_wall_jump(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x8000000);
}

void CC_swimmer(NUFPAR *parser) {
    charconfig.runtime->flagsfc |= 0x400000;
}

void CC_got_batarang(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x20000000);
}

void CC_tightrope_tilt(NUFPAR *parser) {
    CC_SetGCDataFlagsj(parser, 0x10000000);
}

void CC_combat_roll(NUFPAR *parser) {
    charconfig.runtime->gcdata_flags |= 0x40000000;
    charconfig.runtime->flagsf8 &= ~0x200000;
    charconfig.runtime->flagsf8 &= ~0x400000;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            charconfig.runtime->gcdata_flags &= ~0x40000000;
        } else if (NuStrICmp(parser->word_buf, "can_get_up") == 0) {
            charconfig.runtime->flagsf8 |= 0x200000;
        } else if (NuStrICmp(parser->word_buf, "can_direct_land") == 0) {
            charconfig.runtime->flagsf8 |= 0x400000;
        }
    }
}

void CC_has_scene_element(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b0 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_turn(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b2 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wheelie(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b27 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_jump(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_no_shoot(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsf8)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_blobshadow_size(NUFPAR *parser) {
    charconfig.runtime->blobshadow_size = NuFabs(NuFParGetFloat(parser));
}

void CC_blobshadow_alpha(NUFPAR *parser) {
    charconfig.runtime->blobshadow_alpha = NuFParGetInt(parser);
}

void CC_weight(NUFPAR *parser) {
    charconfig.runtime->weight = NuFabs(NuFParGetFloat(parser));
}

void CC_stun_die_chance(NUFPAR *parser) {
    charconfig.runtime->stun_die_chance = NuFabs(NuFParGetFloat(parser));
}

void CC_hover_height(NUFPAR *parser) {
    charconfig.runtime->hover_height = NuFParGetFloat(parser);
}

void CC_hover_time(NUFPAR *parser) {
    charconfig.runtime->hover_time = NuFabs(NuFParGetFloat(parser));
}

void CC_maxheadturn(NUFPAR *parser) {
    charconfig.runtime->maxheadturn = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_maxheadtilt(NUFPAR *parser) {
    charconfig.runtime->maxheadtilt = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_headrotrate(NUFPAR *parser) {
    charconfig.runtime->headrotrate = NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

void CC_coin_value(NUFPAR *parser) {
    i32 value = NuFParGetInt(parser);
    if (value > 10000) {
        value = 10000;
    } else if (value < 0) {
        value = 0;
    }
    charconfig.runtime->coin_value = (value / 10) * 10;
}

static void CC_set_timebaseupdatei(NUFPAR *parser, i32 index) {
    if (NuFParGetWord(parser) != 0) {
        f32 distance = NuAToF(parser->word_buf);
        if (NuFParGetWord(parser) != 0) {
            i32 frames = NuAToI(parser->word_buf);
            charconfig.runtime->ai_update_distance[index] = distance;
            charconfig.runtime->ai_update_interval[index] = frames;
            charconfig.flags10 |= 0x10;
        }
    }
}

// All four pass slot 0 in the shipped code.
void CC_set_timebaseupdate1(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate2(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate3(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_set_timebaseupdate4(NUFPAR *parser) {
    CC_set_timebaseupdatei(parser, 0);
}

void CC_rider_action(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        charconfig.runtime->rider_action = ActionFromName(parser->word_buf);
    }
}

extern u8 (*g_unk00ad08c8)(char *name);

void CC_phobia(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0 && g_unk00ad08c8 != 0) {
        u8 phobia = g_unk00ad08c8(parser->word_buf);
        if (phobia != 0) {
            if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
                charconfig.runtime->phobias &= ~phobia;
            } else {
                charconfig.runtime->phobias |= phobia;
            }
        }
    }
}

void CC_deflect_bolts(NUFPAR *parser) {
    charconfig.runtime->flagsfc |= 0x4000;
}

void CC_hose_locators(NUFPAR *parser) {
    for (i32 i = 0; i < 4; i++) {
        u32 locator = NuFParGetInt(parser);
        if (locator > 19) {
            return;
        }
        charconfig.runtime->hose_locators[i] = (i8)locator;
    }
}

void CC_DieAir_PunchChance(NUFPAR *parser) {
    charconfig.runtime->die_air_punch_chance = NuFParGetFloat(parser);
}

void CC_needs_paddling(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b17 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_mind_control(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b18 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_grabber_control(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b19 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_float_high(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b20 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_use_turnmul(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b24 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_dont_trigger_vehicle_proximity(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b25 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_wall_shuffle_face_wall(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b26 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// NuFabs through an f32 result, on the caller's locals.
#define CC_FABS(r, x) (f = (x), *(u32 *)&r = *(u32 *)&f & 0x7fffffff, r)

void CC_awkward_shape(NUFPAR *parser) {
    i32 i;
    f32 f;
    f32 r;
    for (i = 0; i < 4; i++) {
        if (charconfig.runtime->awkward_locator[i] == -1) {
            break;
        }
    }
    if (i >= 4) {
        return;
    }
    charconfig.runtime->awkward_locator[i] = -1;
    charconfig.runtime->awkward_type[i] = 0;
    charconfig.runtime->awkward_radius[i] = 0.0f;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "locator") == 0) {
            u32 locator = NuFParGetInt(parser);
            if (locator <= 19) {
                charconfig.runtime->awkward_locator[i] = locator;
            }
        } else if (NuStrICmp(parser->word_buf, "terrain") == 0) {
            charconfig.runtime->awkward_type[i] = 1;
        } else if (NuStrICmp(parser->word_buf, "terrain_xz") == 0) {
            charconfig.runtime->awkward_type[i] = 2;
        } else if (NuStrICmp(parser->word_buf, "radius") == 0) {
            charconfig.runtime->awkward_radius[i] = CC_FABS(r, NuFParGetFloat(parser));
        }
    }
}

void CC_wheel_base(NUFPAR *parser) {
    f32 f;
    f32 r;
    f32 back_r;
    charconfig.runtime->gcdata_flags |= 0x200000;
    charconfig.runtime->wheel_pivot = 0;
    charconfig.runtime->flags100 &= ~1;
    while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "off") == 0) {
            charconfig.runtime->gcdata_flags &= ~0x200000;
            return;
        }
        if (NuStrICmp(parser->word_buf, "front_x") == 0) {
            charconfig.runtime->wheel_front_x = CC_FABS(r, NuFParGetFloat(parser));
        } else if (NuStrICmp(parser->word_buf, "front_z") == 0) {
            charconfig.runtime->wheel_front_z = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "back_x") == 0) {
            charconfig.runtime->wheel_back_x = CC_FABS(back_r, NuFParGetFloat(parser));
        } else if (NuStrICmp(parser->word_buf, "back_z") == 0) {
            charconfig.runtime->wheel_back_z = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "pivot") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "centre") == 0) {
                    charconfig.runtime->wheel_pivot = 1;
                } else if (NuStrICmp(parser->word_buf, "back_only") == 0) {
                    charconfig.runtime->wheel_pivot = 2;
                } else if (NuStrICmp(parser->word_buf, "front_only") == 0) {
                    charconfig.runtime->wheel_pivot = 3;
                } else if (NuStrICmp(parser->word_buf, "back_to_front") == 0) {
                    charconfig.runtime->wheel_pivot = 4;
                } else if (NuStrICmp(parser->word_buf, "front_to_back") == 0) {
                    charconfig.runtime->wheel_pivot = 5;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "one_back_wheel") == 0) {
            charconfig.runtime->flags100 |= 1;
        }
    }
}

void CC_turbo(NUFPAR *parser) {
    charconfig.runtime->turbo = NuFParGetFloat(parser);
}

void CC_detonator_type(NUFPAR *parser) {
    charconfig.runtime->detonator_type = NuFParGetInt(parser);
}

void CC_move_on_rails(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flagsfc)->b21 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_deactivate_backtonormal(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flags100)->b3 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

void CC_ai_terrain_awkwardshape(NUFPAR *parser) {
    ((CCBits *)&charconfig.runtime->flags100)->b4 = NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// Inlined in every caller. The dead `from_end` arm and `align` are inferred:
// the arm is what makes AnimInclude_Init keep a /GS shadow copy of its last
// parameter.
#define AlignCharConfigBuffer(buf, buf_end, from_end)                                                                                      \
    do {                                                                                                                                   \
        i32 align = 4;                                                                                                                     \
        if ((from_end)) {                                                                                                                  \
            (buf_end)->addr = (buf_end)->addr & ~(align - 1);                                                                              \
        } else {                                                                                                                           \
            (buf)->addr = ((buf)->addr + align - 1) & ~(align - 1);                                                                        \
        }                                                                                                                                  \
    } while (0)
extern void *g_unk00acd760;
extern i32 g_unk00acb858;
NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);
extern "C" i32 NuFileLoadBuffer(char *filepath, void *buf, i32 buf_size);
extern char ConfigBuffer[];
i32 Text_StripComments(char *text, char *destination, i32 separators);

#define CCS (*(CCState00628a70 *)&g_unk00ace9b8)

struct CCAnim00628a70 {
    char *name; // 0x00
    u8 pad4[4];
    i16 action_id; // 0x08
    u8 pada[0x28 - 0xa];
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
void FUN_00621fd0(NUFPAR *parser);

struct AnimIncSlot {
    char *name;
    char pad4[0x24];
};

void NuMemCpy(void *destination, const void *source, u32 count);

extern "C" i32 CHARCOUNT;
extern "C" struct GAMECHARACTERDATA_s *GCDataList;

void CharConfig_SetGCDataFlagsOnAll(u32 flags) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        ((CHARCONFIG_RUNTIME_s *)GCDataList)[i].gcdata_flags |= flags;
    }
}

void CharConfig_ClearGCDataFlagsOnAll(u32 flags) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        ((CHARCONFIG_RUNTIME_s *)GCDataList)[i].gcdata_flags &= ~flags;
    }
}

#include <stddef.h>

static f32 CharConfigFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from saga-pc legoapi/charconfig.cpp
void CharConfig_CalculateJumpStats(float jump_speed, float gravity, float *duration, float *height) {
    f32 ascent_time = CharConfigFdiv(0.0f - jump_speed, gravity);
    if (duration != NULL) {
        *duration = ascent_time * 2.0f;
    }
    if (height != NULL) {
        *height = jump_speed * ascent_time + gravity * 0.5 * ascent_time * ascent_time;
    }
}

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
