// legoapi/bolts.cpp: ported from saga-pc (tools/mapping/port.py).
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
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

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
    BOLTSYS GlobalBoltSystem_Default = {
        &GlobalBoltType_Default, 1, NULL, Bolt_Debris_Default, Bolt_GetShootOrigin_Default, Bolt_GetShootDirection_Default, NULL, NULL,
    };
}
extern "C" {
    BOLT Bolt[32] = {0};
}

extern "C" void Bolt_Reflect(NUVEC *normal, NUVEC *incoming, NUVEC *out) {
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    out->x = incoming->x - normal->x * twice_dot;
    out->y = incoming->y - normal->y * twice_dot;
    out->z = incoming->z - normal->z * twice_dot;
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

    void Bolt_GetShootOrigin_Default(GAMEOBJECT *object, NUVEC *position) {
        *position = object->collision_position;
    }
}
extern "C" {
    extern BOLTTYPE GlobalBoltType_Default;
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

// Private rotation leaves take the matrix in EAX and angle in ECX (VC8 internal ABI).
