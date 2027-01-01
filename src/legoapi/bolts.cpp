// legoapi/bolts.cpp: ported from saga-pc.
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/lib/camera.h"
#include "legoapi/misc/buffers.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

f32 Unk_InlineUser_005cc3c0(f32 a, f32 b) {
    return NuFdiv(a, b);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

/* Bolts unit: bolts.c and the bolt runtime are one translation unit, so
   private helpers inline into their callers. C entry points keep C linkage
   via extern "C". */

extern "C" {
    typedef i32 (*BOLT_HIT_PART_FN)(BOLT *, PART *);
}
extern "C" {
    static void BT_canonlyhitplayers(NUFPAR *parser);

    static void BT_converge(NUFPAR *parser);

    static void BT_damage(NUFPAR *parser);

    static void BT_debris(NUFPAR *parser);

    static void BT_debris_moving(NUFPAR *parser);

    static void BT_duration(NUFPAR *parser);

    static void BT_glow_obj(NUFPAR *parser);

    static void BT_name(NUFPAR *parser);

    static void BT_no_collide(NUFPAR *parser);

    static void BT_no_terrain(NUFPAR *parser);

    static void BT_nodeflect(NUFPAR *parser);

    static void BT_obj(NUFPAR *parser);

    static void BT_part_hit(NUFPAR *parser);

    static void BT_radius(NUFPAR *parser);

    static void BT_rand_angle(NUFPAR *parser);

    static void BT_ref_glow_obj(NUFPAR *parser);

    static void BT_ref_obj(NUFPAR *parser);

    static void BT_scale(NUFPAR *parser);

    static void BT_sceneconfig(NUFPAR *parser);

    static void BT_sfx_hit(NUFPAR *parser);

    static void BT_sfx_shoot(NUFPAR *parser);

    static void BT_shadow_obj(NUFPAR *parser);

    static void BT_single_debris(NUFPAR *parser);

    static void BT_speed(NUFPAR *parser);

    static void BT_trooper_bolt(NUFPAR *parser);
}
extern "C" {
    static void BT_debris_shoot(NUFPAR *parser);

    static void BT_bolt_water(NUFPAR *parser);

    BOLTTYPE GlobalBoltType_Default = {
        "null", 4.0f, 2.0f,   0.0f,   0.125f, 1.0f, 0.1f, {{{-1, -1, -1}, -1, -1, {-1, -1}, {0, 0}, -1}}, 1, -1, 0, 0, NULL, NULL, NULL,
        NULL,   NULL, {NULL}, {NULL}, 0,      {-1}, {-1},
    };

    static NUFPCOMJMP BoltType_ConfigKeywords[] = {
        {("name"), BT_name},
        {("speed"), BT_speed},
        {("duration"), BT_duration},
        {("radius"), BT_radius},
        {("scale"), BT_scale},
        {("rand_angle"), BT_rand_angle},
        {("scene"), BT_sceneconfig},
        {("obj"), BT_obj},
        {("ref_obj"), BT_ref_obj},
        {("glow_obj"), BT_glow_obj},
        {("ref_glow_obj"), BT_ref_glow_obj},
        {("shadow_obj"), BT_shadow_obj},
        {("debris_shoot"), BT_debris_shoot},
        {("debris"), BT_debris},
        {("debris_hit"), BT_debris},
        {("debris_moving"), BT_debris_moving},
        {("part_hit"), BT_part_hit},
        {("sfx"), BT_sfx_shoot},
        {("sfx_shoot"), BT_sfx_shoot},
        {("sfx_hit"), BT_sfx_hit},
        {("damage"), BT_damage},
        {("nodeflect"), BT_nodeflect},
        {("converge"), BT_converge},
        {("canonlyhitplayers"), BT_canonlyhitplayers},
        {("no_terrain"), BT_no_terrain},
        {("no_collide"), BT_no_collide},
        {("trooper_bolt"), BT_trooper_bolt},
        {("single_debris"), BT_single_debris},
        {("bolt_water"), BT_bolt_water},
        {NULL, NULL},
    };

    BOLTSYS GlobalBoltSystem_Default = {
        &GlobalBoltType_Default, 1, NULL, Bolt_Debris_Default, Bolt_GetShootOrigin_Default, Bolt_GetShootDirection_Default, NULL, NULL,
    };
}

extern "C" {
    BOLT Bolt[32] = {0};
}

extern i32 g_unk00acbd80;

void Unk_InlineUser_005cc4d0(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_005cc4f0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

i32 Unk_005cc750(i32 a, i32 b) {
    return b;
}

void Unk_005cc760(void) {
}

extern f32 BoltOverridePlayerSpeed;
extern f32 BoltOverridePlayerDuration;
extern i32 g_unk00acbd78;

// from lb1 gameapi/bolts_unk.cpp
extern "C" void Bolts_Reset() {
    memset(Bolt, 0, sizeof(Bolt));
    BoltOverridePlayerSpeed = 0.0f;
    BoltOverridePlayerDuration = 0.0f;
    g_unk00acbd78 = 0;
}

extern "C" nuvec_s ShadNorm;
extern "C" i32 IgnoreWallSplines;

struct BoltOwner_s {
    u8 pad0[0x1518];
    i16 platform_id; // 0x1518
};

// from lb1 gameapi/bolts_unk.cpp
static i32 Bolt_RayCastPrivate(BOLT *bolt, NUVEC *start, NUVEC *movement) {
    NUVEC end;
    NuVecAdd(&end, start, movement);
    BoltOwner_s *owner = (BoltOwner_s *)bolt->owner;
    i32 platform = -1;
    if (owner && owner->platform_id != -1) {
        platform = owner->platform_id;
        PlatOnOff(platform, 0);
    }
    i32 hit;
    if (NewRayCastScaleYMask(start, movement, 0.0f, 1.0f, 0, 0) != 0) {
        bolt->hit_platform = TerrainPlatId();
        bolt->impact_surface = NewRayCastGetImpactTerrainType();
        NuVecAdd(&bolt->dogfight_hit_position, start, movement);
        bolt->hit_normal = ShadNorm;
        hit = 1;
    } else {
        bolt->hit_platform = -1;
        bolt->impact_surface = -1;
        hit = 0;
    }
    if (platform != -1) {
        PlatOnOff(platform, 1);
    }
    bolt->ray_end = end;
    IgnoreWallSplines = 0;
    return hit;
}

i32 Unk_InlineUser_005cc7a0(BOLT *bolt, NUVEC *start, NUVEC *movement) {
    return Bolt_RayCastPrivate(bolt, start, movement);
}

// from lb1 gameapi/bolts_unk.cpp
static void Bolt_GeneratePointsPrivate(BOLT *bolt, NUVEC *points) {
    points[1] = bolt->position;
    if (!(bolt->flags & 0x200)) {
        NUVEC offset = {0, 0, bolt->collision_radius + bolt->collision_radius};
        NuVecMtxRotate(&offset, &offset, &bolt->orientation);
        NuVecSub(&points[0], &bolt->position, &offset);
        NuVecAdd(&points[2], &bolt->position, &offset);
    }
}

void Unk_InlineUser_005cc8b0(BOLT *bolt, NUVEC *points) {
    Bolt_GeneratePointsPrivate(bolt, points);
}

// from lb1 gameapi/bolts_unk.cpp
static void Bolt_OrientationPrivate(BOLT *bolt) {
    u16 x;
    u16 y;
    FindAnglesXY(&bolt->direction, &x, &y);
    NuMtxSetRotationX(&bolt->effect_orientation, x + 0x4000);
    NuMtxRotateY(&bolt->effect_orientation, y);
    NuMtxSetRotationX(&bolt->orientation, x);
    NuMtxRotateY(&bolt->orientation, y);
}

extern i32 g_unk00acbd78;

// from lb1 gameapi/bolts_unk.cpp
BOLT *Bolt_Alloc() {
    BOLT *bolt = NULL;
    i32 attempts = 0;
    while (Bolt[g_unk00acbd78].active != 0 && (Bolt[g_unk00acbd78].flags & 8) != 0 && attempts < 32) {
        if (++g_unk00acbd78 == 32) {
            g_unk00acbd78 = 0;
        }
        ++attempts;
    }
    if (attempts <= 32) {
        bolt = &Bolt[g_unk00acbd78];
        g_unk00acbd78 = (g_unk00acbd78 + 1) % 32;
    }
    return bolt;
}

void Unk_InlineUser_005cc930(BOLT *bolt) {
    Bolt_OrientationPrivate(bolt);
}

// from lb1 gameapi/bolts_unk.cpp
BOLT *Unk_005cca20() {
    BOLT *bolt = NULL;
    if (g_unk00acbd80 < 32) {
        bolt = &Bolt[g_unk00acbd80];
        if (g_unk00acbd80 == 31) {
            g_unk00acbd80 = 0;
        } else {
            g_unk00acbd80 = (g_unk00acbd80 + 1) % 32;
        }
    }
    return bolt;
}

// from lb1 gameapi/bolts_unk.cpp
void Unk_005cca60(BOLT *bolt) {
    bolt->active = 0;
}

extern "C" void Bolt_Reflect(NUVEC *normal, NUVEC *incoming, NUVEC *out) {
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    out->x = incoming->x - normal->x * twice_dot;
    out->y = incoming->y - normal->y * twice_dot;
    out->z = incoming->z - normal->z * twice_dot;
}

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

struct TERRSURFACE_s {
    char name[16]; // 0x00
    f32 f0;        // 0x10
    u32 flags;     // 0x14
    i16 sfx;       // 0x18
    i16 padA;      // 0x1a
};

extern TERRSURFACE_s SurfaceTypes[32];

// from lb1 gameapi/bolts_unk.cpp
static inline void BoltsMtxSetRotationXY(NUMTX *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    NuMtxSetRotationXYVU0(m, (struct NUANGVEC *)a);
}

struct BTFixUp_s;
struct GameObject_s;

struct GizForceBoltSys {
    BoltTypeKw_s *types; // 0x00
    BTFixUp_s *fixups;   // 0x04
    i32 count;           // 0x08
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                           i32 flag);                                                            // 0x0c
    void (*debris)(struct bolt_s *bolt, nuvec_s *points, i32 point, nuvec_s *normal, i32 count); // 0x10
    void (*shoot_origin)(GameObject_s *object, nuvec_s *origin);                                 // 0x14
    i32 (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                           BoltTypeKw_s *bolt);            // 0x18
    i32 (*hit_part)(struct bolt_s *bolt, void *part);      // 0x1c
    i32 (*alternate_fire)(GameObject_s *object, i32 flag); // 0x20
};

extern i32 g_unk00acbd84;

// from lb1 gameapi/bolts_unk.cpp
extern "C" void Bolt_AddDeflectedBolt(BOLT *bolt, NUVEC *incoming, NUVEC *normal, u8 *processed) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuVec4Copy(0, 0);
    }
    BoltTypeKw_s *type = (struct BoltTypeKw_s *)bolt->type;
    NUVEC reflected;
    NUVEC position;
    NUMTX matrix;
    i32 type_id;
    f64 offset;
    if (type->flags & 0x100000) {
        return;
    }
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    reflected.x = incoming->x - normal->x * twice_dot;
    reflected.y = incoming->y - normal->y * twice_dot;
    reflected.z = incoming->z - normal->z * twice_dot;
    NuVecNorm(&reflected, &reflected);
    FindAnglesXY(&reflected, NULL, NULL);
    if (bolt->impact_surface < 0 || bolt->impact_surface >= 32 || !(SurfaceTypes[bolt->impact_surface].flags & 0x800)) {
        i_temp_xrot += (i32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
        temp_yrot += (i16)(u16)((f64)qrand() * (f64)(1.0f / 65535.0f) * 10922.0 - 5461.0);
    }
    BoltsMtxSetRotationXY(&matrix, i_temp_xrot, temp_yrot);
    if (type->reflect_type < 0 || type->reflect_type >= BoltSys->count) {
        type_id = bolt->type_id;
    } else {
        type_id = type->reflect_type;
    }
    offset = (f64)1.01f * bolt->ray_radius;
    position = bolt->position;
    position.x = (f32)(position.x + reflected.x * offset);
    position.y = (f32)(position.y + reflected.y * offset);
    position.z = (f32)(position.z + reflected.z * offset);
    g_unk00acbd84 = 1;
    BOLT *created = Bolt_Add((struct gameobject_s *)NULL, &position, &matrix, type_id, (*(u32 *)&bolt->hit_flags));
    if (created) {
        created->flags |= 0x10000000;
        if (processed) {
            processed[created->index] = 1;
        }
    }
}

// from lb1 gameapi/bolts_unk.cpp
extern "C" void Bolt_PlayHitSfx(BOLT *bolt) {
    i16 sfx = ((struct BoltTypeKw_s *)bolt->type)->sfx_hit;
    if (sfx != -1) {
        GameAudio_PlaySfxById(sfx, &bolt->position, 0, 0);
        return;
    }
    GameAudio_PlaySfx(0x31, &bolt->position, 0, 0);
}

extern "C" {
    BOLT *FindIncomingBolt(GAMEOBJECT *object, i32 check_owner, i32 mark_hit) {
        f32 radius;
        f32 nearest;
        BOLT *result;
        BOLT *bolt;
        f32 half_speed;
        f32 limit;
        f32 distance;
        i32 index;
        radius = object->bounds_half_height > object->bounds_radius ? object->bounds_half_height : object->bounds_radius;
        result = NULL;
        radius = radius * radius;
        nearest = 100000000.0f;
        bolt = Bolt;
        for (index = 0; index < 32; ++index, ++bolt) {
            if (bolt->active == 0) {
                continue;
            }
            if (check_owner != 0 && bolt->owner != NULL && (bolt->owner->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 &&
                (bolt->owner->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0 && bolt->owner->dead == 0 &&
                bolt->owner->player_index != -1) {
                continue;
            }
            half_speed = (f32)((f64)bolt->speed * 0.5);
            distance = NuVecDistSqr(&bolt->position, &object->collision_position, NULL);
            limit = half_speed * half_speed;
            if (distance < limit && LineIntersectSphere(&bolt->position, &bolt->direction, &object->collision_position, radius, NULL) &&
                distance < nearest) {
                nearest = distance;
                result = bolt;
            }
        }
        if (result != NULL && mark_hit != 0) {
            radius = (f32)((f64)object->bounds_radius * 0.75);
            radius = radius * radius;
            if (LineIntersectCircle(&result->position, &result->direction, &object->collision_position, radius)) {
                object->player.flags_e20 |= APIOBJECT_BOLT_ON_COURSE;
            }
        }
        return result;
    }

    BOLT *Bolt_Find(i32 type_id, NUVEC *position, GAMEOBJECT *owner) {
        f32 nearest_distance = 1000000.0f;
        BOLT *bolt = Bolt;
        BOLT *nearest = NULL;
        i32 index;
        for (index = 0; index < 32; ++index, ++bolt) {
            f32 distance;
            if (bolt->active == 0 || (type_id != -1 && bolt->type_id != type_id) || (owner != NULL && bolt->owner != owner)) {
                continue;
            }
            if (position == NULL) {
                return bolt;
            }
            distance = NuVecDistSqr(&bolt->position, position, NULL);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = bolt;
            }
        }
        return nearest;
    }

    // from lb1 gameapi/bolts_unk.cpp
    extern "C" void Bolt_End(BOLT *bolt, i32 run_callback) {
        bolt->active = 0;
        if (run_callback != 0 && (struct BoltTypeKw_s *)bolt->type != 0) {
            void (*end_callback)(BOLT *) = ((struct BoltTypeKw_s *)bolt->type)->fn[2];
            if (end_callback != 0) {
                end_callback(bolt);
            }
        }
    }
}
extern "C" {
    static void BoltTypeStoreConfigPrivate(BOLTTYPE *type, WORLDINFO *world) {
        i32 index;
        if (type == NULL) {
            return;
        }
        for (index = 0; index < 8; ++index) {
            if (NuStrLen(world->bolt_types[index].name) == 0) {
                memcpy(&world->bolt_types[index], type, sizeof(*type));
                return;
            }
        }
    }

    static BOLTTYPE *BT_bolttype = 0;

    static void BT_name(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < 15) {
            NuStrCpy(BT_bolttype->name, parser->word_buffer_ptr);
        }
    }

    static void BT_speed(NUFPAR *parser) {
        BT_bolttype->speed = NuFParGetFloat(parser);
    }

    static void BT_duration(NUFPAR *parser) {
        BT_bolttype->lifetime = NuFParGetFloat(parser);
    }

    static void BT_radius(NUFPAR *parser) {
        BT_bolttype->radius = NuFParGetFloat(parser);
    }

    static void BT_scale(NUFPAR *parser) {
        BT_bolttype->scale = NuFParGetFloat(parser);
    }

    static void BT_rand_angle(NUFPAR *parser) {
        BT_bolttype->spread = (i32)((f64)NuFParGetFloat(parser) * (f64)(65536.0f / 360.0f));
    }

    static WORLDINFO *BT_worldinfo = 0;
    static NUGSCN *BT_scene = 0;

    static void BT_sceneconfig(NUFPAR *parser) {
        if (NuFParGetWord(parser) == 0) {
            return;
        }
        if (NuStrICmp(parser->word_buffer_ptr, "level") == 0) {
            BT_scene = BT_worldinfo->current_gscn;
        } else if (NuStrICmp(parser->word_buffer_ptr, "area") == 0) {
            BT_scene = area_scene;
        } else if (NuStrICmp(parser->word_buffer_ptr, "vehicle") == 0) {
            BT_scene = vehicle_scene;
        } else {
            BT_scene = things_scene;
        }
    }

    static void BT_obj(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && BT_scene != NULL) {
            if (NuSpecialFind(BT_scene, &BT_bolttype->object_special, parser->word_buffer_ptr, 1) != 0) {
                BT_bolttype->reference_object_special = BT_bolttype->object_special;
            }
        }
    }

    static void BT_ref_obj(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && BT_scene != NULL) {
            NuSpecialFind(BT_scene, &BT_bolttype->reference_object_special, parser->word_buffer_ptr, 1);
        }
    }

    static void BT_glow_obj(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && BT_scene != NULL) {
            if (NuSpecialFind(BT_scene, &BT_bolttype->glow_special, parser->word_buffer_ptr, 1) != 0) {
                BT_bolttype->reference_glow_special = BT_bolttype->glow_special;
            }
        }
    }

    static void BT_ref_glow_obj(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && BT_scene != NULL) {
            NuSpecialFind(BT_scene, &BT_bolttype->reference_glow_special, parser->word_buffer_ptr, 1);
        }
    }

    static void BT_shadow_obj(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0 && BT_scene != NULL) {
            NuSpecialFind(BT_scene, &BT_bolttype->shadow_special, parser->word_buffer_ptr, 1);
        }
    }

    static void BT_debris_shoot(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0) {
            BT_bolttype->shoot_debris_id = (i16)(FindGameDebris(BT_worldinfo->game_debris_sys, parser->word_buffer_ptr));
        }
    }

    static void BT_debris(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0) {
            BT_bolttype->debris_id = (i16)(FindGameDebris(BT_worldinfo->game_debris_sys, parser->word_buffer_ptr));
        }
    }

    static i32 BT_gdeb_moving_count = 0;

    static void BT_debris_moving(NUFPAR *parser) {
        if (BT_gdeb_moving_count < 2 && NuFParGetWord(parser) != 0) {
            BT_bolttype->moving_debris[BT_gdeb_moving_count] = (i16)FindGameDebris(BT_worldinfo->game_debris_sys, parser->word_buffer_ptr);
            BT_bolttype->moving_debris_counts[BT_gdeb_moving_count] = (u16)abs((i32)NuFParGetFloat(parser));
            BT_gdeb_moving_count++;
        }
    }

    static void BT_part_hit(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0) {
            BT_bolttype->hit_part_debris = (i16)(FindPartDebris(BT_worldinfo->part_debris_sys, parser->word_buffer_ptr));
        }
    }

    static void BT_sfx_shoot(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0) {
            BT_bolttype->shoot_sound_id = (i16)(GetSfxId(parser->word_buffer_ptr));
        }
    }

    static void BT_sfx_hit(NUFPAR *parser) {
        if (NuFParGetWord(parser) != 0) {
            BT_bolttype->hit_sound_id = (i16)(GetSfxId(parser->word_buffer_ptr));
        }
    }

    static void BT_damage(NUFPAR *parser) {
        BT_bolttype->damage = (u8)(NuFParGetInt(parser));
    }

    static void BT_nodeflect(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_NO_DEFLECT;
    }

    static void BT_converge(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_CONVERGE;
    }

    static void BT_canonlyhitplayers(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_CAN_ONLY_HIT_PLAYERS;
    }

    static void BT_no_terrain(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_NO_TERRAIN;
    }

    static void BT_no_collide(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_NO_COLLIDE;
    }

    static void BT_trooper_bolt(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_TROOPER_BOLT;
    }

    static void BT_single_debris(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_SINGLE_DEBRIS;
    }

    static void BT_bolt_water(NUFPAR *parser) {
        BT_bolttype->flags_60 |= BOLT_WATER;
    }

    BOLTTYPE *BoltType_FindByID(i32 id, WORLDINFO *world) {
        BOLTSYS *system = BoltSys;
        if (id >= 0 && id < system->count) {
            return &system->types[id];
        }

        if (world != NULL && id >= system->count && id < system->count + 8) {
            return &world->bolt_types[id - system->count];
        }

        return NULL;
    }

    i32 BoltType_FindIDByName(const char *name, WORLDINFO *world) {
        i32 index;
        if (NuStrLen(name) != 0) {
            for (index = 7; index >= 0; --index) {
                if (NuStrICmp(name, world->bolt_types[index].name) == 0) {
                    return BoltSys->count + index;
                }
            }
            for (index = BoltSys->count + 7; index >= 0; --index) {
                if (NuStrICmp(name, BoltSys->types[index].name) == 0) {
                    return index;
                }
            }
        }
        return -1;
    }

    void BoltTypes_Init(WORLDINFO *world) {
        BOLTTYPE *type = BoltSys->types;
        i32 index;
        for (index = 0; index < BoltSys->count; ++index, ++type) {
            i32 reflected;
            memset(&type->object_special, 0, sizeof(nuhspecial_s));
            memset(&type->glow_special, 0, sizeof(nuhspecial_s));
            memset(&type->reference_object_special, 0, sizeof(nuhspecial_s));
            memset(&type->reference_glow_special, 0, sizeof(nuhspecial_s));
            if (type->object_ids[0] != -1) {
                type->object_special = world->level_objects[type->object_ids[0]].special;
                if (type->object_ids[1] != -1) {
                    type->glow_special = world->level_objects[type->object_ids[1]].special;
                }
                reflected = LevelObject_GetReflection(type->object_ids[0]);
                if (reflected != -1) {
                    type->reference_object_special = world->level_objects[reflected].special;
                    if (type->object_ids[1] != -1) {
                        reflected = LevelObject_GetReflection(type->object_ids[1]);
                        if (reflected != -1) {
                            type->reference_glow_special = world->level_objects[reflected].special;
                        }
                    }
                } else {
                    type->reference_object_special = type->object_special;
                    type->reference_glow_special = type->glow_special;
                }
            }
            if (type->object_ids[2] != -1) {
                type->shadow_special = world->level_objects[type->object_ids[2]].special;
            } else {
                memset(&type->shadow_special, 0, sizeof(nuhspecial_s));
            }
        }
    }

    struct nugscn_s {
        u8 pad0[0x114 - 0x0];
    };

    struct BTWorld_s {
        u8 gap0[0x138 - 0x0];
        i32 i138;
        u8 gap13c[0x140 - 0x13c];
        nugscn_s *current_gscn;
        u8 gap144[0x2ad8 - 0x144];
        GIZMOSYS *gizmo_sys;
        u8 pad2adc[0x4bf8 - 0x2adc];
        BoltTypeKw_s bolt_types[8];
    };

    // from lb1 gameapi/bolts_unk.cpp
    void FUN_005cd810(BTWorld_s *world) {
        memset(world->bolt_types, 0, sizeof(world->bolt_types));
    }

    void Bolt_GetShootOrigin_Default(GAMEOBJECT *object, NUVEC *position) {
        *position = object->collision_position;
    }
}
extern "C" {

    void Unk_InlineUser_005ceef0(WORLDINFO *world, char *config) {
        memset(world->bolt_types, 0, sizeof(world->bolt_types));
        NUFPAR *parser = NuFParCreateMem("bolttypes", config, 0xffff);
        if (parser == NULL) {
            return;
        }

        NuFParPushCom(parser, BoltType_ConfigKeywords);
        BOLTTYPE type;
        i32 reading_type = 0;
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) == 0) {
                continue;
            }

            if (reading_type != 0) {
                if (NuStrICmp(parser->word_buffer_ptr, ("bolttype_end")) == 0) {
                    reading_type = 0;
                    if (type.name[0] != '\0') {
                        BoltTypeStoreConfigPrivate(&type, world);
                    }
                } else {
                    NuFParInterpretWord(parser);
                }
                continue;
            }

            if (NuStrICmp(parser->word_buffer_ptr, ("bolttype_start")) == 0) {
                reading_type = 1;
                BT_worldinfo = world;
                BT_bolttype = &type;
                BT_scene = things_scene;
                memcpy(&type, &GlobalBoltType_Default, sizeof(type));
                type.name[0] = '\0';
                type.moving_debris[0] = -1;
                type.moving_debris[1] = -1;
                BT_gdeb_moving_count = 0;
            }
        }
        NuFParDestroy(parser);
    }
}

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

extern "C" u16 Bolt_GetShootDirection_Default(struct gameobject_s *shooter, nuvec_s *direction) {
    BTObject_s *object = (BTObject_s *)shooter;
    if (direction != NULL) {
        direction->x = NuSinApprox(object->facing_angle);
        direction->y = 0.0f;
        direction->z = NuSinApprox(object->facing_angle + 0x4000);
    }
    return object->facing_angle;
}

extern "C" {
    f32 Bolt_ObjTargetPosYAdjust(GAMEOBJECT *object) {
        f32 height = object->collision_half_height;
        f64 random = qrand();
        return (f32)(random * ((height * 2.0f) / 65535.0) - height);
    }
}
