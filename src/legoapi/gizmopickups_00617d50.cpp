// legoapi/gizmopickups_00617d50.cpp: ported from saga-pc.
#include <new>
#include "batman.h"
#include "gameapi/edptl.h"
#include "gameapi/edtools/edfile.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 gizmopickup_typeid = -1;
static PICKUP_TYPE_SYSTEM *GizmoPickupSys = &GizmoPickupSys_Game;

extern "C" void MiniKitDetector(NUVEC *position);

extern f32 FRAMETIME;

struct nuvec_s;

struct Unk00617d50Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 s13e;
};

struct nuvec_s;

struct nuvec_s;

void PartUpdate_Heart(Unk00617d50Obj *o) {
    nuvec_s pos = o->pos;
    o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
    NuMtxSetRotationY((numtx_s *)o, o->s13e);
    NuMtxTranslate((numtx_s *)o, &pos);
}

void SpecialMiniKits_Configure(WORLDINFO *world, char *config) {
    SPECIALMINIKIT_s *cursor;
    SPECIALMINIKITSYS_s *system;
    SPECIALMINIKITSYS_s temporary;
    NUFPAR *parser;
    world->special_minikits = NULL;
    if (world->current_gscn == NULL) {
        return;
    }
    parser = NuFParCreateMem("specialminikits", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    world->giz_buffer.addr = (world->giz_buffer.addr + 3U) & ~3U;
    memset(&temporary, 0, sizeof(temporary));
    temporary.items = (SPECIALMINIKIT_s *)world->giz_buffer.addr;
    cursor = temporary.items;
    while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buffer_ptr, "specialminikit") != 0) {
            continue;
        }
        memset(cursor, 0, sizeof(*cursor));
        cursor->flags |= SPECIAL_MINIKIT_DRAW_ALWAYS;
        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buffer_ptr, "pickup") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < (i32)sizeof(cursor->pickup_name)) {
                    NuStrCpy(cursor->pickup_name, parser->word_buffer_ptr);
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "at_object") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuSpecialFind(world->current_gscn, &cursor->special, parser->word_buffer_ptr, 1);
                    cursor->flags &= ~SPECIAL_MINIKIT_AT_GIZMO;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "at_gizmo") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buffer_ptr) < (i32)sizeof(cursor->special_name)) {
                    NuStrCpy(cursor->special_name, parser->word_buffer_ptr);
                    cursor->flags |= SPECIAL_MINIKIT_AT_GIZMO;
                }
            } else if (NuStrICmp(parser->word_buffer_ptr, "draw_at_start") == 0) {
                cursor->flags = (cursor->flags & ~SPECIAL_MINIKIT_DRAW_ALWAYS) | SPECIAL_MINIKIT_DRAW_AT_START;
            } else if (NuStrICmp(parser->word_buffer_ptr, "draw_while_animating") == 0) {
                cursor->flags = (cursor->flags & ~SPECIAL_MINIKIT_DRAW_ALWAYS) | SPECIAL_MINIKIT_DRAW_WHILE_ANIMATING;
            } else if (NuStrICmp(parser->word_buffer_ptr, "draw_at_end") == 0) {
                cursor->flags = (cursor->flags & ~SPECIAL_MINIKIT_DRAW_ALWAYS) | SPECIAL_MINIKIT_DRAW_AT_END;
            } else if (NuStrICmp(parser->word_buffer_ptr, "orientate") == 0) {
                cursor->flags |= SPECIAL_MINIKIT_ORIENTATE;
            }
        }
        if (cursor->pickup_name[0] == '\0') {
            continue;
        }
        if ((cursor->flags & SPECIAL_MINIKIT_AT_GIZMO) == 0 && NuSpecialExistsFn(&cursor->special) != 0) {
        } else if ((cursor->flags & SPECIAL_MINIKIT_AT_GIZMO) == 0 || cursor->special_name[0] == '\0') {
            continue;
        }
        if (NuSpecialExistsFn(&cursor->special) != 0) {
            cursor->instance_animation = (NUINSTANIM *)NuSpecialGetInstAnim(&cursor->special);
            if (cursor->instance_animation != NULL) {
                cursor->animation_data = cursor->special.scene->instance_animation_data[cursor->instance_animation->animation_index];
                cursor->end_frame = NuAnimEndFrameOld(cursor->animation_data);
            }
        }
        ++temporary.count;
        ++cursor;
    }
    NuFParDestroy(parser);
    if (temporary.count <= 0) {
        return;
    }
    world->giz_buffer.addr = (u32)cursor;
    world->special_minikits = system = (SPECIALMINIKITSYS_s *)world->giz_buffer.addr;
    *system = temporary;
    world->giz_buffer.addr = (world->giz_buffer.addr + sizeof(*system) + 3U) & ~3U;
}

void SpecialMiniKits_Reset(WORLDINFO *world) {
    SPECIALMINIKIT_s *item;
    i32 index;
    if (world->special_minikits == NULL || GizmoPickupSys->gizmo_type_id == -1) {
        return;
    }
    item = world->special_minikits->items;
    for (index = 0; index < world->special_minikits->count; ++index, ++item) {
        item->pickup = GizmoFindByName(world->gizmo_sys, gizmopickup_typeid, item->pickup_name);
        if ((item->flags & SPECIAL_MINIKIT_AT_GIZMO) != 0) {
            item->at_gizmo = GizmoFindByName(world->gizmo_sys, -1, item->special_name);
        }
    }
}

struct MiniKitScene {
    char pad0[0x54];
    void **anim_data;
};

struct MiniKitSpecial {
    MiniKitScene *scene;
    i32 pad4;
    i32 pad8;
};

struct MiniKitInstAnim {
    char pad0[0x5c];
    u16 anim_index;
};

struct MiniKit {
    MiniKitSpecial special;
    MiniKitInstAnim *inst_anim;
    void *anim_data;
    f32 end_frame;
    char special_name[16];
    char pickup_name[8];
    void *at_gizmo;
    void *pickup;
    u32 flags;
};

struct MiniKitSys {
    MiniKit *items;
    i32 count;
};

struct MiniKitWorld {
    u8 gap0[0x104 - 0x0];
    u32 buf;
    u8 gap108[0x140 - 0x108];
    void *current_gscn;
    u8 gap144[0x5158 - 0x144];
    MiniKitSys *minikits;
};

f32 NuSinApprox(i32 angle);

struct GIZMOPICKUPTYPE_s {
    u8 pad0[0xe - 0x0];
    u8 flags; // 0xe
    u8 padf[0x3c - 0xf];
};

typedef void (*GIZMOADDGIZMOSFN)(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *data);

// from lb1 gameapi/unk_006334f0.cpp
void SpecialMiniKits_Draw(MiniKitWorld *world) {
    MiniKit *item;
    nuvec_s scale;
    nuvec_s *position;
    numtx_s matrix;
    scale.x = AreaPickupScale;
    scale.y = AreaPickupScale;
    scale.z = AreaPickupScale;
    if (world->minikits == NULL || (*(i8 *)((u8 *)(GizmoPickupSys) + 0xb)) == -1 ||
        ((u8 *)&GizmoPickupSys->types[(*(i8 *)((u8 *)(GizmoPickupSys) + 0xb))])[0xf] != 0) {
        return;
    }
    u16 spin = (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    u16 tilt = (u16)(i32)((f64)NuSinApprox(spin * 2) * 1820.0);
    item = world->minikits->items;
    for (i32 index = 0; index < world->minikits->count; ++index, ++item) {
        if ((item->flags & 0x20) != 0) {
            if (item->at_gizmo == NULL) {
                continue;
            }
            if (GizmoGetVisibility(*(GIZMOSYS_s **)((u8 *)world + 0x2ad8), (GIZMO *)item->at_gizmo) == 0) {
                continue;
            }
            position = (nuvec_s *)GizmoGetPos((gizmosys_s *)*(GIZMOSYS_s **)((u8 *)world + 0x2ad8), (GIZMO *)item->at_gizmo);
            if (position == NULL) {
                continue;
            }
            NuMtxSetScale(&matrix, &scale);
            NuMtxTranslate(&matrix, position);
        } else {
            if (NuSpecialGetVisibilityFn((nuhspecial_s *)item) == 0) {
                continue;
            }
            if ((item->flags & 1) == 0 && item->inst_anim != NULL && item->anim_data != NULL) {
                nuinstanim_s *animation = (nuinstanim_s *)item->inst_anim;
                if (!(((item->flags & 2) != 0 && (animation->flags & 8) == 0 && animation->ltime <= 1.0f) ||
                      ((item->flags & 8) != 0 && (animation->flags & 8) == 0 && animation->ltime >= item->end_frame) ||
                      ((item->flags & 4) != 0 && (animation->flags & 1) != 0))) {
                    continue;
                }
            }
            position = NuSpecialGetDrawPos((nuhspecial_s *)item);
            matrix = *NuSpecialGetDrawMtx((nuhspecial_s *)item);
            NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
            NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
            NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
            NuMtxPreScale(&matrix, &scale);
        }
        if (item->pickup == NULL) {
            continue;
        }
        u8 *pickup = *(u8 **)item->pickup;
        GIZMOPICKUPTYPE_s *type;
        if ((pickup[0x17] & 0x40) != 0 && (*(i8 *)((u8 *)(GizmoPickupSys) + 0xc)) != -1) {
            type = (GIZMOPICKUPTYPE_s *)&GizmoPickupSys->types[(*(i8 *)((u8 *)(GizmoPickupSys) + 0xc))];
        } else {
            type = (GIZMOPICKUPTYPE_s *)&GizmoPickupSys->types[pickup[0x25]];
        }
        if (type == NULL) {
            continue;
        }
        if ((item->flags & 0x10) == 0) {
            NuMtxSetScale(&matrix, &scale);
            NuMtxRotateY(&matrix, spin);
            NuMtxRotateX(&matrix, tilt);
            NuMtxTranslate(&matrix, position);
        }
        NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)world + 0x2ad0) + *(i16 *)((u8 *)type + 0x10) * 0x10), &matrix);
    }
}

f32 NuFsqrt(f32 value);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

static void GizmoPickups_UpdateList(WORLDINFO *world, GIZMOPICKUP *pickup, i32 count, i32 play_nearby) {
    i32 detectors;
    i32 index;
    i32 eligible;
    i32 complete;
    f32 nearest_distance;
    NUVEC *nearest;
    GIZMO_PICKUP_TYPE *type;
    AREA_SUPERCOUNTER *counter;
    AREA_SUPERCOUNTER_PICKUP *counter_pickup;
    GIZMO *gizmo;
    i32 effect_flags;
    NUVEC position;
    f32 distance;
    f32 timer;
    f32 volume;
    if (pickup == NULL || Missions_PickupsOff(MissionSys)) {
        return;
    }
    nearest_distance = 10000.0f;
    nearest = NULL;
    detectors = 0;
    if (play_nearby && FadeSys.fade == 0.0f && NuFmod(GameTimer.time_elapsed_mod_seconds, 0.2f) < (f64)0.1f) {
        if (Cheats_CheckFlags(0x200)) {
            detectors = 1;
        }
        if (Cheats_CheckFlags(0x40000)) {
            detectors |= 2;
        }
    }
    SuperCounters_ResetProcessed(world);
    for (index = 0; index < count; ++index, ++pickup) {
        if (!(pickup->flags & GIZMOPICKUP_STATE_ACTIVE)) {
            continue;
        }
        pickup->rotation += FRAMETIME * 16384.0;
        pickup->flags |= GIZMOPICKUP_STATE_DRAW_VISIBLE;
        if ((pickup->flags & GIZMOPICKUP_STATE_ALTERNATE_TYPE) && GizmoPickupSys->alternate_type != -1) {
            type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
        } else {
            type = &GizmoPickupSys->types[pickup->type_index];
        }
        if (!(pickup->flags & GIZMOPICKUP_STATE_COLLECTED) && type->disabled == 0) {
            effect_flags = type->flags;
            if (effect_flags & 0x2c) {
                eligible = 1;
                counter = SuperCounter_FindFromNameAndLevel(pickup->name, world, &counter_pickup);
                if (counter != NULL) {
                    complete = 0;
                    if ((!pickup->state_enabled || !pickup->state_visible) && !(counter->processed_flags & 1) &&
                        counter_pickup->position_gizmo != NULL) {
                        gizmo = (GIZMO *)counter_pickup->position_gizmo;
                        if (gizmo->type_id == turret_gizmotype_id) {
                            if (gizmo->turret->flags & 0x20) {
                                complete = 1;
                            }
                        } else if (gizmo->type_id == blowup_gizmotype_id) {
                            if (gizmo->blowup->blown_up) {
                                complete = 1;
                            }
                        } else if (gizmo->type_id == gizbuildit_gizmotype_id) {
                            if (gizmo->buildit->build_state == 2) {
                                complete = 1;
                            }
                        }
                    }
                    if (complete || SuperCounter_AnyCollected(counter, world) ||
                        ((counter->processed_flags & 1) && (counter->processed_flags & 2))) {
                        eligible = 0;
                    }
                    counter->processed_flags |= 2;
                }
                if (eligible) {
                    if ((detectors & 1) && (effect_flags & 4)) {
                        position.x = pickup->position.x;
                        position.y = pickup->position.y + 0.2f;
                        position.z = pickup->position.z;
                        MiniKitDetector(&position);
                    }
                    if (play_nearby) {
                        distance = NuVecDistSqr(&pickup->position, &GameCam->position, NULL);
                        if (distance < nearest_distance) {
                            nearest_distance = distance;
                            nearest = &pickup->position;
                        }
                    }
                }
            }
        }
        if (pickup->timer > 0.0f) {
            if (pickup->timer <= 2.0f) {
                if (pickup->timer <= 0.0f) {
                    pickup->flags &= ~GIZMOPICKUP_STATE_ENABLED;
                } else if (GameTimer.update_count % 6 >= 3) {
                    pickup->flags &= ~GIZMOPICKUP_STATE_DRAW_VISIBLE;
                }
            }
            if (MiniCutCam != 2) {
                timer = pickup->timer - FRAMETIME;
                pickup->timer = timer;
                if (timer < 0.0f) {
                    pickup->flags &= ~GIZMOPICKUP_STATE_ACTIVE;
                }
            }
        }
        if (type->disabled == 0 && !(pickup->flags & GIZMOPICKUP_STATE_COLLECTED) && (pickup->flags & GIZMOPICKUP_STATE_ENABLED) &&
            (pickup->flags & GIZMOPICKUP_STATE_VISIBLE) && type->update_fn != NULL) {
            type->update_fn(world, pickup);
        }
    }
    if (nearest != NULL) {
        volume = 1.0f - NuFsqrt(nearest_distance) / 10.0;
        if (volume < (f64)0.1f) {
            volume = 0.1f;
        }
        GameAudio_PlaySfxAndSetVolume(0x2e, nearest, volume);
    }
}

extern "C" void GizmoPickups_Update(void *world_pointer, void *unused_system, f32 unused_time) {
    WORLDINFO *world = (WORLDINFO *)world_pointer;
    struct GIZMOPICKUPRUNTIMESYS_s *system;
    if (world == NULL) {
        return;
    }
    system = world->pickup_runtime_sys;
    GizmoPickups_UpdateList(world, system->pickups, system->pickup_count, 1);
    system = world->pickup_runtime_sys;
    GizmoPickups_UpdateList(world, system->temporary_pickups, 64, 0);
}
