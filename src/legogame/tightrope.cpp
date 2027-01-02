// legogame/tightrope.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig.h"

#include "lb1/legogame/leveldata_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 g_unk00939784 = -1;
i32 g_unk00939788 = -1;
i32 g_unk0096772c = -1;
i32 g_unk00939790 = -1;
i32 g_unk00939794 = -1;
i32 g_unk00939798 = -1;
i32 g_unk0093979c = -1;
i32 g_unk009397a0 = -1;

static u16 g_unk00939854[2] = {0xffff, 0xffff};

u16 *g_unk00939858 = g_unk00939854;
f32 g_unk0093985c = 0.004f;

typedef struct TIGHTROPE_s {
    nuvec_s position; // 0x00
    nuvec_s end;      // 0x0c
    nuvec_s v18;      // 0x18
    nuvec_s v24;      // 0x24
    nuvec_s dir;      // 0x30
    char name[0x10];  // 0x3c
    u16 s4c;          // 0x4c
    u16 s4e;          // 0x4e
    u16 s50;          // 0x50
    u16 s52;          // 0x52
    u8 b54;           // 0x54
    u8 b55;           // 0x55
    i8 b56;           // 0x56
    u8 pad57;
    f32 length;     // 0x58
    u16 angle;      // 0x5c
    u8 visible : 1; // 0x5e
    u8 active : 1;  // 0x5e bit 1
    u8 steep : 1;   // 0x5e bit 2
    u8 users;       // 0x5f
    f32 appear;     // 0x60
} TIGHTROPE;

typedef struct TIGHTROPEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

extern i32 g_unk00933c68;
extern i32 g_unk00933c6c;
extern i32 g_unk00933c70;

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" char EdFileReadChar(void);

// from lb1 gameapi/unk_00649750.cpp
extern "C" i32 TightRopes_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->tightrope_count == 0) {
        i32 version = EdFileReadInt();
        world->tightrope_count = EdFileReadInt();
        for (i32 i = 0; i < world->tightrope_count; i++) {
            EdFileRead(world->tightropes[i].name, 0x10);
            EdFileReadNuVec(&world->tightropes[i].position);
            EdFileReadNuVec(&world->tightropes[i].end);
            if (version >= 4) {
                EdFileReadNuVec(&world->tightropes[i].v18);
                EdFileReadNuVec(&world->tightropes[i].v24);
            } else {
                NuVecZeroInline(&world->tightropes[i].v18.x);
                NuVecZeroInline(&world->tightropes[i].v24.x);
            }
            if (version >= 2) {
                world->tightropes[i].s4c = EdFileReadUnsignedShort();
                world->tightropes[i].s4e = EdFileReadUnsignedShort();
                world->tightropes[i].s50 = EdFileReadUnsignedShort();
                world->tightropes[i].s52 = EdFileReadUnsignedShort();
                world->tightropes[i].b54 = EdFileReadUnsignedChar();
                world->tightropes[i].b55 = EdFileReadUnsignedChar();
                if (version >= 3) {
                    world->tightropes[i].b56 = EdFileReadChar();
                }
            }
        }
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_00649750.cpp
extern "C" void *TightRopes_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->tightropes = NULL;
    world->tightrope_count = 0;
    if (((struct LEVELDATA_s *)world->current_level)->max_tightropes > 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
        world->tightropes = (TIGHTROPE *)world->giz_buffer.void_ptr;
        world->giz_buffer.addr += ((struct LEVELDATA_s *)world->current_level)->max_tightropes * sizeof(TIGHTROPE);
    }
    return world->tightropes;
}

extern "C" {
    // from lb1 gameapi/unk_00649750.cpp
    static void TightRope_Reset(TIGHTROPE *rope) {
        NuVecSub(&rope->dir, &rope->end, &rope->position);
        rope->angle = NuAtan2D(rope->dir.x, rope->dir.z);
        f32 len = NuVecMag(&rope->dir);
        rope->length = len;
        NuVecScale(&rope->dir, &rope->dir, 1.0f / len);
        rope->visible = 1;
        rope->active = 1;
        rope->appear = 0.0f;
        rope->users = 0;
        if (NuFabs(rope->dir.y) > 0.3f) {
            rope->steep = 1;
        }
    }
}

extern "C" void TightRope_Release(GameObject_s *obj) {
    if ((g_unk00933c68 != -1 || g_unk00933c6c != -1 || g_unk00933c70 != -1) &&
        ((i8)obj->b9db == g_unk00933c68 || (i8)obj->b9db == g_unk00933c6c || (i8)obj->b9db == g_unk00933c70) && obj->techno != NULL) {
        ((TIGHTROPE *)obj->techno)->users--;
    }
}

// from lb1 gameapi/unk_00649750.cpp
extern "C" void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    TIGHTROPE *rope = world->tightropes;
    if (rope == NULL) {
        return;
    }
    TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        TightRope_Reset(rope);
        if (progress != NULL && i < 32) {
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            rope->visible = (progress->visible[word] & bit) != 0;
            rope->active = (progress->active[word] & bit) != 0;
        }
    }
}

extern "C" TIGHTROPE_s *TightRope_FindNearest(NUVEC *position, WORLDINFO *world, i32 *endpoint, f32 *distance_squared) {
    TIGHTROPE_s *rope = world->tightropes;
    TIGHTROPE_s *nearest = NULL;
    i32 nearest_endpoint = -1;
    f32 nearest_distance = 1000000000.0f;
    f32 distance;
    NUVEC *point;
    i32 index;
    i32 end;
    for (index = 0; index < world->tightrope_count; ++index, ++rope) {
        // The start and end positions are adjacent; the original walks them as two endpoints.
        for (end = 0, point = &rope->position; end < 2; ++end, ++point) {
            distance = NuVecDistSqr(position, point, NULL);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = rope;
                nearest_endpoint = end;
            }
        }
    }
    if (endpoint != NULL) {
        *endpoint = nearest_endpoint;
    }
    if (distance_squared != NULL) {
        *distance_squared = nearest_distance;
    }
    return nearest;
}

// from lb1 gameapi/unk_00649780.cpp
TIGHTROPE *FUN_0062f7c0(char *o, WORLDINFO_s *world, nuvec_s *position) {
    TIGHTROPE *rope = world->tightropes;
    f32 width = (f32)(*(f32 *)(o + 0x1dc) * 3.0);
    nuvec_s origin = *(nuvec_s *)(o + 0x80);
    nuvec_s offset;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (!rope->visible || !rope->active) {
            continue;
        }
        if (rope->appear > 0.0f) {
            continue;
        }
        offset.x = origin.x - rope->position.x;
        offset.z = origin.z - rope->position.z;
        NuVecRotateY(&offset, &offset, -rope->angle);
        if (offset.z >= -0.04f && offset.z <= rope->length + (f64)0.04f && offset.x >= -width && width >= offset.x) {
            offset.x = 0.0f;
            offset.y = (rope->end.y - rope->position.y) * (offset.z / rope->length) + rope->position.y;
            f32 delta = offset.y - origin.y;
            f32 distance;
            *(i32 *)&distance = *(i32 *)&delta & 0x7fffffff;
            if (distance < *(f32 *)(o + 0x1e0)) {
                if (position != NULL) {
                    f32 margin = (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0 ? *(f32 *)(o + 0x1e0)
                                                                                                              : *(f32 *)(o + 0x1dc);
                    if (offset.z > rope->length - margin) {
                        offset.z = rope->length - margin;
                    } else if (margin > offset.z) {
                        offset.z = margin;
                    }
                    NuVecRotateY(position, &offset, rope->angle);
                    position->x += rope->position.x;
                    position->z += rope->position.z;
                }
                return rope;
            }
        }
    }
    return NULL;
}

struct Unk649e40Mtl {
    char pad0[0x40];
    u32 attrib;
    char pad44[0x70 - 0x44];
    f32 f70;
    u16 tex_id;
};

static Unk649e40Mtl *g_unk00ad2920;
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

extern "C" f32 FRAMETIME;

// from lb1 gameapi/unk_00649780.cpp
void FUN_0062f9b0(void *a, u32 *cursor, i32 *c) {
    g_unk00ad2920 = 0;
    if (a != 0) {
        *cursor = (*cursor + 15) & ~15;
        i32 tex = ((i32(*)(void *, u32 *, i32))NuTexRead)(a, cursor, *c);
        if (tex == 0) {
            g_unk00ad2920 = 0;
            return;
        }
        g_unk00ad2920 = (Unk649e40Mtl *)NuMtlCreate3D(1);
        g_unk00ad2920->f70 = 1.0f;
        g_unk00ad2920->attrib = (g_unk00ad2920->attrib & 0xfffe20d0) | 0x22010;
        g_unk00ad2920->tex_id = (u16)tex;
        NuMtlUpdate((numtl_s *)g_unk00ad2920);
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TIGHTROPE *rope = world->tightropes;
    if (rope == NULL) {
        return;
    }
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (rope->active && rope->appear > 0.0f) {
            rope->appear = rope->appear - FRAMETIME * 1.5;
            if (rope->appear < 0.0f) {
                rope->appear = 0.0f;
            }
        }
    }
}

struct Unk64a100Vtx {
    nuvec_s p; // 0x00
    nuvec_s n; // 0x0c
    u32 col;   // 0x18
    f32 u;     // 0x1c
    f32 v;     // 0x20
};

extern u16 *g_unk00939858;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 padf;              // 0x0f
};

extern i32 g_unk00933c68;
extern i16 g_unk00934b74;
extern "C" i32 LEGOACT_FALL;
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
    u8 pade0[0x138 - 0xe0];
    f32 thrust_draw_scale; // 0x138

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
    }; // 0x13c

    u32 abilities; // 0x140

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
    }; // 0x144

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0x148

    u32 layer_mask_special;     // 0x14c
    u32 layer_mask;             // 0x150
    u32 layer_mask_medium;      // 0x154
    u32 layer_mask_low;         // 0x158
    u32 layer_mask_dead;        // 0x15c
    u32 ride_layers_off;        // 0x160
    f32 mediumres_swapdist;     // 0x164
    f32 lowres_swapdist;        // 0x168
    u32 shadow_locators;        // 0x16c
    u32 thrust_locators;        // 0x170
    u32 splat_locators;         // 0x174
    f32 ai_update_distance[4];  // 0x178
    u8 ai_update_interval[4];   // 0x188
    i16 sfx_misc[6];            // 0x18c
    i16 sfx_punch_hit;          // 0x198
    i16 sfx_beepbeep;           // 0x19a
    i16 sfx_phobia;             // 0x19c
    i16 s19e;                   // 0x19e
    i16 weapon_model;           // 0x1a0
    i16 default_items[5];       // 0x1a2
    i16 rider_action;           // 0x1ac
    u16 coin_value;             // 0x1ae
    i8 weapon_locator[4];       // 0x1b0
    i8 weapon_shoot_locator[4]; // 0x1b4
    i8 streak_joints[4][2];     // 0x1b8
    i8 hand_locators[2];        // 0x1c0
    i8 grapple_locator[2];      // 0x1c2
    i8 shield_locator;          // 0x1c4
    i8 head_locator;            // 0x1c5
    i8 collision_locator;       // 0x1c6
    i8 thingy_locator;          // 0x1c7
    i8 helmet_locator;          // 0x1c8
    i8 hat_locator;             // 0x1c9
    i8 throw_locator;           // 0x1ca
    i8 ride_locator;            // 0x1cb
    i8 poo_locator;             // 0x1cc

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1cd

    u8 wheel_pivot;    // 0x1ce
    u8 pad1cf;         // 0x1cf
    u8 phobias;        // 0x1d0
    u8 chatter_delay;  // 0x1d1
    i8 security_guard; // 0x1d2
    u8 layer_count;    // 0x1d3
};
struct CHARACTERANIM_s;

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
};

void MtxCalcCheapFaceY(f32 *m, f32 *pos);
extern nuvec_s g_unk0093b7a4;
extern f32 g_unk0093985c;

struct APIDEBRISENTRY_s {
    i32 effect;      // 0x00
    char name[0x10]; // 0x04
};

struct APIDEBRISSYS_s {
    i32 named_count;           // 0x00
    i32 capacity;              // 0x04
    APIDEBRISENTRY_s *entries; // 0x08
};

extern i32 g_unk00939944;
struct RndrVtx3d_s;
extern "C" i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);
struct Unk649e10Mtl;
extern "C" i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix, void *material);

extern i32 g_unk00933c6c;
extern i32 g_unk00933c70;
extern i16 g_unk009349c0;

// from lb1 gameapi/unk_00649750.cpp
void FUN_0062faa0(void *world_ptr, void *unused0, f32 unused1) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    Unk64a100Vtx strip[132];
    Unk64a100Vtx line[66];
    nuvec_s *pos[64];
    f32 dist[64];
    numtx_s mtx;

    nuvec_s d;
    nuvec_s h;
    i32 k;
    i32 idx;
    i32 draw_line = 0;
    TIGHTROPE *rope = world->tightropes;
    if (rope == NULL) {
        return;
    }
    for (idx = 0; idx < 66; idx++) {
        line[idx].col = 0xffffffff;
    }
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        for (k = 0; k < 2; k++) {
            if (rope->visible || (rope->b56 != 0 && k < 1)) {
                i32 id = (i16)((&rope->b54)[k] != 0 ? g_unk00939858[1] : g_unk00939858[0]);
                if (id != -1) {
                    if (((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[id].active != 0) {
                        NuMtxSetRotationX(&mtx, (&rope->s4c)[k]);
                        NuMtxRotateY(&mtx, (&rope->s50)[k]);
                        NuMtxTranslate(&mtx, &(&rope->position)[k]);
                        NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[id].special, &mtx);
                    }
                }
            }
        }
        if (!(rope->active && rope->visible)) {
            continue;
        }
        i32 n = 0;
        if (g_unk00933c68 != -1 && g_unk00933c6c != -1 && g_unk00933c70 != -1) {
            GameObject_s *o = Obj;
            for (idx = 0; idx < HIGHGAMEOBJECT; idx++, o++) {
                if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) &&
                    (o->b9db == g_unk00933c68 || o->b9db == g_unk00933c6c || o->b9db == g_unk00933c70) &&
                    (g_unk00934b74 == -1 || o->s9d0 != g_unk00934b74) && (g_unk009349c0 == -1 || o->s9d0 != g_unk009349c0) &&
                    ((struct TIGHTROPE_s *)o->techno) == rope) {
                    pos[n] = (o->p54->p24->flags13c & 0x80000) ? &o->lower_position : &o->upper_position;
                    dist[n] = NuVecDist(pos[n], &rope->position, NULL);
                    n++;
                    if (n == 64) {
                        break;
                    }
                }
            }
        }
        if (n > 1) {
            for (i32 pass = 0; pass < n - 1; pass++) {
                for (i32 k = 0; k < n - 1; k++) {
                    if (dist[k] > dist[k + 1]) {
                        nuvec_s *tp = pos[k];
                        f32 td = dist[k];
                        pos[k] = pos[k + 1];
                        pos[k + 1] = tp;
                        dist[k] = dist[k + 1];
                        dist[k + 1] = td;
                    }
                }
            }
        }
        NuVecSub(&d, &rope->end, &rope->position);
        f32 u = 0.0f;
        f32 step = NuVecMag(&d) / 0.1f;
        NuVecScale(&h, &d, 0.5f);
        NuVecNorm(&h, &h);
        MtxCalcCheapFaceY(&mtx.m00, &h.x);
        NuVecMtxTransform(&h, &g_unk0093b7a4, &mtx);
        NuVecNorm(&h, &h);
        NuVecScale(&d, &h, g_unk0093985c);

        NuVecAdd(&strip->p, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
        strip->n.x = 0.0f;
        strip->n.y = 0.0f;
        strip->n.z = -1.0f;
        strip->col = 0xffffffff;
        strip->u = strip->v = 0.0f;
        NuVecSub(&strip[1].p, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
        strip[1].n.x = 0.0f;
        strip[1].n.y = 0.0f;
        strip[1].n.z = -1.0f;
        strip[1].col = 0xffffffff;
        strip[1].u = 0.0f;
        strip[1].v = 1.0f;
        idx = 2;
        for (k = 0; k < n; k++) {
            u += step;
            NuVecAdd(&strip[idx].p, pos[k], &d);
            strip[idx].n.x = 0.0f;
            strip[idx].n.y = 0.0f;
            strip[idx].n.z = -1.0f;
            strip[idx].u = u;
            strip[idx].v = 0.0f;
            strip[idx].col = 0xffffffff;
            idx++;
            NuVecSub(&strip[idx].p, pos[k], &d);
            strip[idx].n.x = 0.0f;
            strip[idx].n.y = 0.0f;
            strip[idx].n.z = -1.0f;
            strip[idx].u = u;
            strip[idx].v = 1.0f;
            strip[idx].col = 0xffffffff;
            idx++;
        }
        u += step;
        if (rope->appear > 0.0) {
            NuVecSub(&h, &rope->position, &rope->end);
            step = 1.0f - rope->appear;
            NuVecAddScale(&h, &rope->end, &h, step);

            NuVecAdd(&strip[idx].p, &h, &d);
            NuVecSub(&strip[idx + 1].p, &h, &d);
            AddVariableShotDebrisEffect(((struct APIDEBRISSYS_s *)WORLD->game_debris_sys)->entries[g_unk00939944].effect, &h, 8, 0, 0);
        } else {
            NuVecAdd(&strip[idx].p, &rope->end, &d);
            NuVecSub(&strip[idx + 1].p, &rope->end, &d);
        }
        strip[idx].n.x = 0.0f;
        strip[idx].n.y = 0.0f;
        strip[idx].n.z = -1.0f;
        strip[idx].col = 0xffffffff;
        strip[idx].u = u;
        strip[idx].v = 0.0f;
        idx++;
        strip[idx].n.x = 0.0f;
        strip[idx].n.y = 0.0f;
        strip[idx].n.z = -1.0f;
        strip[idx].col = 0xffffffff;
        strip[idx].u = u;
        strip[idx].v = 1.0f;
        // The line rope of older games is switched off here, which leaves its colour
        // loop above and the stack space of `line`.
        if (draw_line) {
            line->p = rope->position;
            for (k = 0; k < n; k++) {
                line[k + 1].p = *pos[k];
            }
            line[n + 1].p = rope->end;
            for (k = 0; k <= n; k++) {
                NuRndrLine3d((struct RndrVtx3d_s *)&line[k], (struct Unk649e10Mtl *)g_unk00ad2920, NULL);
            }
        }
        NuRndrTriStrip3dClip(strip, n * 2 + 4, &numtx_identity, (struct Unk649e10Mtl *)g_unk00ad2920);
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
        rope->active = active != 0;
        if (active) {
            rope->appear = 1.0f;
            PlaySfx("TightRope_App", &rope->position);
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
    }
}

// from lb1 gameapi/unk_00649750.cpp
i32 TightRopes_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return ((struct LEVELDATA_s *)world->current_level)->max_tightropes;
    }
    return 0;
}

i32 NuStrLen(const char *str);

// from lb1 gameapi/gizmoblowups_unk.cpp
struct TightRope00630390 { // size 0x64
    u8 pad00[0x3c];
    char name[0x28]; // 0x3c
};

struct World00630390 {
    u8 pad0000[0x515c];
    TightRope00630390 *tight_ropes; // 0x515c
    i32 tight_rope_count;           // 0x5160
};

void TightRopes_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    World00630390 *world = (World00630390 *)world_ptr;
    for (i32 index = 0; index < world->tight_rope_count; index++) {
        if (NuStrLen(world->tight_ropes[index].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->tight_ropes[index]);
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    if (rope->visible && rope->active) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// from lb1 gameapi/unk_00649780.cpp
void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_ClearProgress(void *world, void *progress_ptr) {
    TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

typedef struct ZIPUPPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} ZIPUPPROGRESS;

void ZipUps_ClearProgress(void *world, void *progress_ptr);

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

struct ZipUpState_006304a0 {
    u8 pad0[0x5e];
    u8 active : 1;  // 0x5e bit 0
    u8 visible : 1; // 0x5e bit 1
    u8 pad5f[0x64 - 0x5f];
};

struct ZipUpWorld_006304a0 {
    u8 pad0[0x515c];
    ZipUpState_006304a0 *zipups; // 0x515c
    i32 zipup_count;             // 0x5160
};

struct ZipUpProgress_006304a0 {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
};

// from lb1 gameapi/unk_005f3920.cpp
void TightRopes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    ZipUpWorld_006304a0 *world = (ZipUpWorld_006304a0 *)world_ptr;
    ZipUpProgress_006304a0 *progress = (ZipUpProgress_006304a0 *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    if (world != NULL && world->zipups != NULL) {
        ZipUpState_006304a0 *zipup = world->zipups;
        for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!zipup->active) {
                progress->active[word] &= ~bit;
            }
            if (!zipup->visible) {
                progress->visible[word] &= ~bit;
            }
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->tightrope_count != 0) {
        AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
    }
}

void FUN_0062faa0(void *world_ptr, void *unused, f32 dt);
char *g_unk00939900 = "TightRope";

// from lb1 gameapi/unk_00649750.cpp
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;
    static char *name = "TightRope";

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.fns.options = sizeof(TIGHTROPEPROGRESS);
    addtype.fns.get_max_gizmos_fn = TightRopes_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = (void *)TightRopes_AddGizmos;
    addtype.fns.early_update_fn = TightRopes_EarlyUpdate;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = FUN_0062faa0;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = TightRope_GetGizmoName;
    addtype.fns.get_output_fn = TightRope_GetOutput;
    addtype.fns.get_output_name_fn = TightRope_GetOutputName;
    addtype.fns.get_num_outputs_fn = (void *)TightRope_GetNumOutputs;
    addtype.fns.activate_fn = TightRope_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = TightRope_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = TightRopes_AllocateProgressData;
    addtype.fns.clear_progress_fn = TightRopes_ClearProgress;
    addtype.fns.store_progress_fn = TightRopes_StoreProgress;
    addtype.fns.reset_fn = TightRopes_Reset;
    addtype.fns.reserve_buffer_space_fn = TightRopes_ReserveBufferSpace;
    addtype.fns.load_fn = TightRopes_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = TightRopes_AddLevelSfx;
    return &addtype;
}

// from lb1 gameapi/unk_00649780.cpp
// Keeps the player's position on the rope: moves pos onto the rope line, clamps
// the distance along it to [lim, length - lim] (a is the walk direction) and
// reports whether the clamped position is out of range. The original takes pos
// in esi and the rope in edi (registers the caller sets up).
static i32 FUN_00630670(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope) {
    nuvec_s tmp;
    f32 d;
    f32 lim;

    NuVecSub(pos, pos, &rope->position);
    d = NuVecDot(pos, &rope->dir);
    if (obj != NULL) {
        if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0) {
            lim = *(f32 *)(obj + 0x1e0);
        } else {
            lim = *(f32 *)(obj + 0x1dc);
        }
    } else {
        lim = 0.1f;
    }
    if (a > 0.0f && d > rope->length - lim) {
        d = (f32)((rope->length - lim) + 0.1f);
    } else if (a < 0.0f && lim > d) {
        d = (f32)(lim - 0.1f);
    }
    NuVecScale(pos, &rope->dir, d);
    NuVecAdd(pos, pos, &rope->position);
    NuVecSub(&tmp, origin, &rope->position);
    d = NuVecDot(&tmp, &rope->dir);
    if (a < 0.0f && lim >= d || a > 0.0f && rope->length - lim <= d) {
        return 0;
    }
    return 1;
}

extern i16 g_unk00961a7c;
extern i16 g_unk00961a80;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);

struct GAMEPAD_s {
    u8 pad0[0x60 - 0x0];
};

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
extern i32 g_unk00966a80;
extern i16 g_unk00961a84;

struct CHARACTERMODEL_s {
    u8 pad0[0x6c - 0x0];
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
i32 FUN_0064ad30(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope);
void Unk005cf920(char *obj);

// from lb1 gameapi/unk_00649780.cpp
// Walks the player along a tightrope for one frame; flag != 0 is the
// non-input (auto-walk) variant that releases the rope when blocked.

i32 Unk_InlineUser_00630670(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope) {
    return FUN_00630670(origin, a, obj, pos, rope);
}

extern i16 g_unk00934b68;
extern i16 g_unk00934b6c;
extern i16 g_unk00934b70;

// from lb1 gameapi/unk_00649750.cpp
// Walks the player along a tightrope for one frame; flag != 0 is the
// non-input (auto-walk) variant that releases the rope when blocked.
static i32 FUN_006307c0(GameObject_s *o, i32 flag) {
    i32 ret = 1;
    TIGHTROPE *rope = (TIGHTROPE *)o->techno;
    if ((!(o->p112c->input_magnitude > 0.0f) && !rope->steep) || (g_unk00934b68 != -1 && o->s9d0 == g_unk00934b68)) {
        if (flag == 0) {
            o->s9d0 = g_unk00934b6c;
        }
    } else {
        nuvec_s *pos = &o->v958;
        nuvec_s old = *pos;
        nuvec_s step;
        f32 input;
        if (((TIGHTROPE *)o->techno)->steep) {
            step = ((TIGHTROPE *)o->techno)->dir;
            if (step.y > 0.0f) {
                input = -1.0f;
            } else {
                input = 1.0f;
            }
        } else {
            input = PushingTowardsAngle(GamePad_InputAngle(o, (GAMEPAD_s *)o->p112c), ((TIGHTROPE *)o->techno)->angle);
        }
        f32 sine = NuSinApprox(0x6000);
        f32 speed;
        i32 moving = 0;
        if (input > sine && g_unk00934b70 != -1) {
            input = 1.0f;
            if (flag == 0) {
                o->facing_angle = ((TIGHTROPE *)o->techno)->angle;
                o->s9d0 = g_unk00934b70;
                speed = AnimSpeedZ((CHARACTERMODEL_s *)o->p50, o->s9d0);
                if (((TIGHTROPE *)o->techno)->steep) {
                    speed = speed - step.y * 8.0;
                }
            } else {
                speed = 0.6f;
            }
            moving = 1;
        } else if (input < -sine && g_unk00934b70 != -1) {
            input = -1.0f;
            if (flag == 0) {
                o->facing_angle = ((TIGHTROPE *)o->techno)->angle + 0x8000;
                o->s9d0 = g_unk00934b70;
                speed = AnimSpeedZ((CHARACTERMODEL_s *)o->p50, o->s9d0);
                if (((TIGHTROPE *)o->techno)->steep) {
                    speed = step.y * 8.0 + speed;
                }
            } else {
                speed = 0.6f;
            }
            moving = 1;
        }
        if (!moving) {
            if (flag == 0) {
                o->s9d0 = g_unk00934b6c;
            }
        } else {
            nuvec_s move;
            NuVecScale(&move, &((TIGHTROPE *)o->techno)->dir, speed * input * FRAMETIME);
            NuVecAdd(pos, pos, &move);
            ret = FUN_00630670(&o->v80, input, (char *)o, pos, ((TIGHTROPE *)o->techno));
            if (flag == 0 && pos->x == old.x && o->v958.y == old.y && o->v958.z == old.z) {
                o->s9d0 = g_unk00934b6c;
            }
        }
    }
    return ret;
}

i32 Unk_InlineUser_006307c0(GameObject_s *o, i32 flag) {
    return FUN_006307c0(o, flag);
}

TIGHTROPE *FUN_0062f7c0(char *o, void *world, nuvec_s *pos);
extern i32 g_unk00933c68;
extern i32 g_unk00933c6c;
extern i32 g_unk00933c70;

struct Flags9e4_64b1f0 {
    u32 low : 11;
    u32 b11 : 1;
    u32 b12 : 1;
};

extern i16 g_unk00961ad4;
extern i16 g_unk00934b68;
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern i16 g_unk00934b6c;
extern i32 g_unk009604f0;
extern i16 g_unk00934b68, g_unk00934b6c, g_unk00961ad4, g_unk00961b1c;
i32 RotDiff(u16 current, u16 target);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern i32 g_unk00960dac;

// from lb1 gameapi/unk_00649780.cpp
static i32 FUN_00630a90(char *o, void *world) {
    nuvec_s pos;
    TIGHTROPE *rope = FUN_0062f7c0(o, (WORLDINFO_s *)world, &pos);
    if (rope != 0) {
        *(u8 *)(o + 0x9c5) = (u8)g_unk00933c68;
        *(TIGHTROPE **)(o + 0x9a8) = rope;
        ((Flags9e4_64b1f0 *)(o + 0x9cc))->b12 = ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) != 0);
        if (g_unk00934b68 != -1 && (*(void ***)(*(char **)(o + 0x50) + 0xc))[g_unk00934b68] != 0 &&
            ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) == 0 ||
             (*(f32 *)(o + 0x194) - *(f32 *)(o + 0x1a0)) * 0.25 + *(f32 *)(o + 0x1a0) < pos.y)) {
            *(i16 *)(o + 0x9ba) = g_unk00934b68;
            *(f32 *)(o + 0x980) = AnimDuration(*(i16 *)(o + 0x150c), *(i16 *)(o + 0x9ba), 0.0f, 0.0f, 1);
        } else {
            *(i16 *)(o + 0x9ba) = g_unk00934b6c;
        }
        *(nuvec_s *)(o + 0x958) = pos;
        TIGHTROPE *current;
        if (abs(RotDiff((*(TIGHTROPE **)(o + 0x9a8))->angle, *(u16 *)(o + 0x5a))) <= 0x4000) {
            current = *(TIGHTROPE **)(o + 0x9a8);
            *(u16 *)(o + 0x5a) = current->angle;
        } else {
            current = *(TIGHTROPE **)(o + 0x9a8);
            *(u16 *)(o + 0x5a) = current->angle + 0x8000;
        }
        *(f32 *)(o + 0x97c) = NuVecXZDist(&pos, &current->position, 0);
        current = *(TIGHTROPE **)(o + 0x9a8);
        f32 square = current->dir.x * current->dir.x + current->dir.z * current->dir.z;
        i32 slope = NuAtan2D((*(TIGHTROPE **)(o + 0x9a8))->dir.y, NuFsqrt(square));
        NuVecRotateX(&pos, &v010, -slope);
        current = *(TIGHTROPE **)(o + 0x9a8);
        NuVecRotateY(&pos, &pos, current->angle);
        FindAnglesZX(&pos, (u16 *)(o + 0x9b4), (u16 *)(o + 0x9b8));
        if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0) {
            pos.x = pos.z = 0.0f;
            pos.y = *(f32 *)(o + 0x194) - *(f32 *)(o + 0x1a0);
            NuVecRotateZ((nuvec_s *)(o + 0x964), &pos, *(u16 *)(o + 0x9b8));
            NuVecRotateX((nuvec_s *)(o + 0x964), (nuvec_s *)(o + 0x964), *(u16 *)(o + 0x9b4));
            NuVecSub((nuvec_s *)(o + 0x964), &pos, (nuvec_s *)(o + 0x964));
        } else {
            *(nuvec_s *)(o + 0x964) = v000;
        }
        rope->users++;
        return 1;
    }
    return 0;
}

i32 Unk_InlineUser_00630a90(char *o, void *world) {
    return FUN_00630a90(o, world);
}

i32 FUN_0064b1f0(char *o, void *world, i32 check);
void GameObjectOrigin(GameObject_s *object);

struct Flags64b500 {
    u32 low : 4;
    u32 skip : 1;
};

// from lb1 gameapi/unk_00649780.cpp
i32 FUN_00630d10(GameObject_s *object, nuvec_s *position) {
    object->lower_position = *position;
    object->upper_position = *position;
    object->v80 = *position;
    object->upper_position.y += object->height;
    object->lower_position.y -= object->height;
    if (FUN_00630a90((char *)object, WORLD) != 0) {
        object->position.x = object->v80.x;
        object->position.z = object->v80.z;
        if ((object->p54->p24->flags13c & 0x80000) != 0) {
            object->position.y = object->v958.y - object->bottom1524 * object->scale;
        } else {
            object->position.y = object->v958.y - object->top1528 * object->scale;
        }
        u32 origin_flag = (object->flags1310 >> 4) & 1;
        object->flags1310 &= ~0x10;
        GameObjectOrigin(object);
        ((Flags64b500 *)&object->flags1310)->skip = origin_flag;
        return 1;
    }
    return 0;
}

extern i32 g_unk00933c1c;
extern void (*g_unk00aab27c)(GameObject_s *);
void FUN_005b60f0(void *object);
i32 FUN_005b6630(struct GameObject_s *obj_, i32 action);
i32 FUN_005b6590(char *obj);
void FUN_005b5f40(GameObject_s *obj, i32 type, i32 sfx);
struct ANIMPACKET_s;
extern i16 g_unk00934b74;
extern i16 g_unk009349c0;
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);

// Attaches to a rope when airborne over one, walks it, jumps off or falls off it.
// from lb1 gameapi/unk_00649750.cpp
void FUN_00630e20(GameObject_s *o, i32 jump) {
    if (g_unk00933c68 == -1 || g_unk00933c6c == -1 || g_unk00933c70 == -1) {
        return;
    }
    char context = o->b9db;
    i32 who = context;
    if (who != g_unk00933c68 && who != g_unk00933c6c && who != g_unk00933c70) {
        if (o->b24d != 0) {
            return;
        }
        if (!(o->velocity.y <= 0.0f)) {
            return;
        }
        if (g_unk00934b6c == -1 || ((void **)o->p50->p0c)[g_unk00934b6c] == 0) {
            return;
        }
        if (context != -1) {
            if (g_unk00933c1c == -1 || who != g_unk00933c1c) {
                return;
            }
            if (!(o->f98c >= (f64)0.1f)) {
                return;
            }
            u8 state = o->b9df;
            if (state == 3 || state == 4 || state == 8) {
                return;
            }
        }
        if (!(o->b1fc & 0x80) && !(o->flags1414 & 0x8000)) {
            return;
        }
        FUN_00630a90((char *)o, WORLD);
        o->external_force.z = 0.0f;
        o->b9da = 0;
        o->external_force.y = 0.0f;
        return;
    }
    o->b15c2 = 2;
    if (g_unk00934b68 == 0 || o->s9d0 != g_unk00934b68) {
        o->f950 = FRAMETIME + o->f950;
    }
    if (o->f1270 >= 0.25f && o->batarang && g_unk00aab27c && who == g_unk00933c68) {
        g_unk00aab27c(o);
    }
    if ((i8)o->b9db != g_unk00933c68) {
        return;
    }
    if ((g_unk00934b74 != -1 && o->s9d0 == g_unk00934b74) || (g_unk009349c0 != -1 && o->s9d0 == g_unk009349c0)) {
        TECHNO_s *rope = o->techno;
        o->f98c = FRAMETIME + o->f98c;
        if (g_unk009349c0 != -1 && o->s9d0 == g_unk009349c0) {
            if (o->f98c >= o->f998 + o->f998) {
                FUN_005b60f0(o);
            }
        } else if (g_unk00934b74 != -1 && o->s9d0 == g_unk00934b74) {
            if (o->f98c >= o->f998 && g_unk009349c0 != -1) {
                o->s9d0 = g_unk009349c0;
            }
        }
        if (o->velocity.y <= 0.0f && FUN_00630a90((char *)o, WORLD) == 0 && o->b24d != 0) {
            o->flags1310 |= 0x1000;
            if (!(g_unk009349c0 != -1 && o->s9d0 == g_unk009349c0) || FUN_005b6630(o, -1) == 0) {
                FUN_005b6590((char *)o);
            }
            o->flags1310 &= ~0x1000;
        }
        if ((i8)o->b9db == g_unk00933c68 && o->techno == rope) {
            FUN_006307c0(o, 1);
            o->f988 = NuVecXZDist(&o->v80, &((TIGHTROPE *)o->techno)->position, 0);
        }
    } else if (jump) {
        TightRope_Release(o);
        if ((o->b1fc & 0x80) && g_unk00934b74 != -1) {
            o->s9d0 = g_unk00934b74;
            o->velocity.y = 2.0f;
            o->f98c = 0.0f;
            f32 duration = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 0);
            o->f998 = duration;
            if (duration <= 0.0f) {
                o->f998 = 1.0f;
            }
            ResetAnimPacket((ANIMPACKET_s *)o->anim_packet, -1);
        } else {
            FUN_005b5f40(o, 0, -1);
            o->flags1310 |= 0x4000;
        }
    } else {
        if (g_unk00934b68 != -1 && o->s9d0 == g_unk00934b68) {
            f32 *playing = AnimPlaying((ANIMPACKET *)o->anim_packet, o->s9d0, 1, 0);
            if (playing) {
                f32 frame = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, 0);
                if (frame >= 1.0f && *playing >= frame && o->p112c->input_magnitude > 0.0f &&
                    NuFabs(PushingTowardsAngle(GamePad_InputAngle(o, (GAMEPAD_s *)o->p112c), ((TIGHTROPE *)o->techno)->angle)) >
                        NuSinApprox(0x6000)) {
                    FUN_006307c0(o, 0);
                } else {
                    f32 t = o->f98c - FRAMETIME;
                    o->f98c = t;
                    if (t <= 0.0f) {
                        o->s9d0 = g_unk00934b6c;
                    }
                }
            }
        } else if (FUN_006307c0(o, 0) == 0 && (g_unk00934b68 == -1 || o->s9d0 != g_unk00934b68) && o->f950 >= 0.5f) {
            TightRope_Release(o);
            TIGHTROPE *rope = (TIGHTROPE *)o->techno;
            if (rope->v18.x == 0.0f && rope->v18.y == 0.0f && rope->v18.z == 0.0f) {
                FUN_005b5f40(o, 0, -1);
                if (o->p54->p24->flags13c & 0x80000) {
                    o->velocity.y = 1.2f;
                } else {
                    o->velocity.y = 1.8f;
                }
            } else {
                StartBigJump(o, o->f988 < 0.5f ? &rope->v18 : &rope->v24, 0, 0.0f, 0.5f, 0, 0);
                if (o->p54->p24->flags13c & 0x80000) {
                    o->velocity.y = 1.2f;
                } else {
                    o->velocity.y = 1.8f;
                }
            }
        }
        if (o->techno) {
            o->f988 = NuVecXZDist(&o->v80, &((TIGHTROPE *)o->techno)->position, 0);
        }
    }
}

extern i16 g_unk00934b74;
extern i16 g_unk009349c0;

// from lb1 gameapi/unk_00649780.cpp
i32 FUN_00631430(char *o) {
    nuvec_s a;
    if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) != 0) {
        a = *(nuvec_s *)(o + 0x19c);
    } else {
        a = *(nuvec_s *)(o + 0x190);
    }
    TIGHTROPE *rope = *(TIGHTROPE **)(o + 0x9a8);
    *(f32 *)(o + 0x13a4) = (*(f32 *)(o + 0x958) - a.x) * 3.0;
    *(f32 *)(o + 0x13a8) = (*(f32 *)(o + 0x95c) - a.y) * 3.0;
    *(f32 *)(o + 0x13ac) = (*(f32 *)(o + 0x960) - a.z) * 3.0;
    u16 ang = rope->angle + 0x4000;
    f32 t = *(f32 *)(o + 0x97c) / rope->length;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t = NuFabs(t - 0.5);
    f32 &d = t;
    *(f32 *)(o + 0x13a4) += NuSinApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
    *(f32 *)(o + 0x13a8) -= (f64)qrand() * 1.5259021893143654e-05 * 0.5;
    *(f32 *)(o + 0x13ac) += NuCosApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
    *(f32 *)(o + 0x13a8) -= (f32)((f32)((f32)((f32)(0.5 - d) * 2.0f) * (f64)0.1f) * (f32)(*(TIGHTROPE **)(o + 0x9a8))->users);
    if ((g_unk00934b74 != -1 && *(i16 *)(o + 0x9ba) == g_unk00934b74) || (g_unk009349c0 != -1 && *(i16 *)(o + 0x9ba) == g_unk009349c0)) {
        return 0;
    }
    return 1;
}
