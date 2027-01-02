// legoapi/gizbuildit.cpp: from saga-pc's file of that name.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/startup_dats.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuquat.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/audio/audio.h"
#include "legoapi/characters/core/playeritems.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/parts.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 GIZBUILDITWOBBLEJUMPHEIGHT = 0.05f;
i32 g_unk009383b8 = 7;
i16 g_unk009383bc[7] = {-1, -1, -1, -1, -1, -1, -1};

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

static f32 NuFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

f32 Unk_InlineUser_0060eb60(i32 angle) {
    return NuCosApprox(angle);
}

extern i32 g_unk00933c44; // the build-it special move

struct GameObject_s {
    u8 pad0[0x8];
    u8 anim_packet[0x50 - 0x8];      // 0x08
    struct BuildItGameObject50 *p50; // 0x50
    struct BuildItGameObject54 *p54; // 0x54
    u8 pad58[0x5a - 0x58];
    i16 facing_angle; // 0x5a
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s v80; // 0x80
    u8 pad8c[0x190 - 0x8c];
    nuvec_s upper_position; // 0x190
    nuvec_s lower_position; // 0x19c
    u8 pad1a8[0x1dc - 0x1a8];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1f8 - 0x1e0];
    u32 flags1f8; // 0x1f8
    u8 b1fc;      // 0x1fc, bit 7 = active player
    u8 pad1fd[0x24d - 0x1fd];
    u8 b24d; // 0x24d
    u8 pad24e[0x980 - 0x24e];
    f32 f98c; // 0x980
    u8 pad984[0x9a8 - 0x984];
    struct TECHNO_s *techno; // 0x9a8
    u8 pad9ac[0x9b0 - 0x9ac];
    void *p9b0; // 0x9b0
    u8 pad9b4[0x9ba - 0x9b4];
    i16 s9d0; // 0x9ba
    u8 pad9bc[0x9c4 - 0x9bc];
    u8 b9da;   // 0x9c4
    char b9db; // 0x9c5, the special move
    u8 pad9c6[0xb4c - 0x9c6];
    void *glow_object; // 0xb4c
    u8 padb50[0xb6a - 0xb50];
    u8 glow_kind; // 0xb6a
    u8 padb6b[0x1114 - 0xb6b];
    struct BuildItPad *p112c; // 0x1114
    u8 pad1118[0x1288 - 0x1118];
    u32 flags130c; // 0x1288
    u8 pad128c[0x15b0 - 0x128c];
};

struct BuildItPad {
    struct nupad_s *pad; // 0x00
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
};

struct BuildItGameObject54 {
    i32 name_id;
    u32 model_flags; // 0x04
};

struct BuildItGameObject50 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

// from lb1 gameapi/unk_005caa20.cpp
GIZBUILDIT *FUN_005cab70(WORLDINFO_s *obj, const char *name) {
    GIZBUILDITSYS_s *t = obj->giz_buildit_sys;
    if (t != NULL) {
        GIZBUILDIT *p = t->buildits;
        i32 i;
        for (i = 0; i < t->count; i++) {
            if (!NuStrICmp(p->name, name)) {
                return p;
            }
            t = obj->giz_buildit_sys;
            p++;
        }
    }
    return NULL;
}

static GameObject_s *BuildItFindActiveBuilder(GIZBUILDIT *buildit) {
    i32 index;
    if (g_unk00933c44 == -1) {
        return NULL;
    }
    for (index = 0; index < 8; ++index) {
        GameObject_s *player = (GameObject_s *)Player[index];
        if (player != NULL && (player->b1fc & 0x80) && player->b9db == g_unk00933c44 && player->techno == (TECHNO_s *)buildit) {
            return player;
        }
    }
    return NULL;
}

extern i32 g_unk009604c8;
extern "C" nuvec_s v010;

// from lb1 gameapi/unk_0060ec30.cpp
static f32 FUN_0060ec30(nuvec_s *axis) {
    nuvec_s normal;
    f32 vertical;
    NuVecNorm(&normal, axis);
    vertical = NuFabs(NuVecDot(&normal, &v010));
    f32 product = (1.0f - NuSinApprox(0x4000 - (i32)(vertical * -16384.0))) * vertical;
    f32 factor = 1.0f - product;
    return factor;
}

// from lb1 gameapi/unk_005caa40.cpp
// The nearest build-it in reach. mode 1: only ones nobody is building;
// mode 2: any.
GIZBUILDIT *FUN_0060eca0(WORLDINFO_s *world, GameObject_s *player, i32 mode, i32 arg3) {
    if (world->giz_buildit_sys == NULL || player == NULL) {
        return NULL;
    }
    nuvec_s position = player->v80;
    f32 lower_y = player->lower_position.y;
    f32 upper_y = player->upper_position.y;
    f32 nearest_distance = 1000000.0f;
    GIZBUILDIT *nearest = NULL;
    nuvec_s direction;
    NuVecRotateY(&direction, &v001, (u16)player->facing_angle);
    GIZBUILDIT *buildit = world->giz_buildit_sys->buildits;
    for (i32 i = 0; i < world->giz_buildit_sys->count; i++, buildit++) {
        if (mode != 2) {
            if (!buildit->availability.visible || !buildit->availability.active || ((u8 *)buildit->anim_set)[9] == 0 ||
                (((u8)buildit->state_flags & 0x80) && arg3 == 0)) {
                continue;
            }
            if (mode == 1) {
                if (buildit->build_state != 0 || g_unk009604c8 == -1) {
                    continue;
                }
                i32 p;
                for (p = 0; p < 8; p++) {
                    GameObject_s *object = (GameObject_s *)Player[p];
                    if (object != NULL && object->b9db == g_unk009604c8 && object->techno == (TECHNO_s *)buildit) {
                        break;
                    }
                }
                if (p < 8) {
                    continue;
                }
            }
        }
        f32 height = buildit->progress / 100.0 * buildit->bounds_radius;
        if (upper_y < buildit->start_position.y - height || lower_y > buildit->start_position.y + height) {
            continue;
        }
        f32 radius = buildit->bounds_radius + (f64)0.3f;
        nuvec_s delta;
        f32 distance = NuVecXZDistSqr(&buildit->start_position, &position, &delta);
        radius = radius * radius;
        if (distance < radius && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = buildit;
        }
    }
    return nearest;
}

typedef struct buildit_reset_progress_s { // size 0x60
    u32 completed[2];                     // 0x00
    u32 active[2];                        // 0x08
    u32 visible[2];                       // 0x10
    u32 reward_released[2];               // 0x18
    u8 built_object_count[64];            // 0x20
} BUILDIT_RESET_PROGRESS;

extern "C" {
    GIZBUILDIT *GizBuildIt_AnyReacting(WORLDINFO *world) {
        GIZBUILDITSYS_s *system = world->giz_buildit_sys;
        if (system != NULL) {
            GIZBUILDIT *buildit = system->buildits;
            i32 count = system->count;
            i32 index;
            for (index = 0; index < count; ++index, ++buildit) {
                u16 flags = buildit->availability_flags;
                if ((flags & 2) != 0 && (flags & 4) != 0 && buildit->builders_active == 0 && (flags & 1) != 0) {
                    return buildit;
                }
            }
        }
        return NULL;
    }

    i32 GizBuildIt_AtStart(GIZBUILDIT *buildit) {
        if (buildit != NULL && buildit->built_object_count == 0 && buildit->builders_active == 0) {
            return 1;
        }
        return 0;
    }

    i32 GizBuildIt_AtEnd(void *buildit_pointer) {
        GIZBUILDIT *buildit = (GIZBUILDIT *)buildit_pointer;
        if (buildit != NULL && buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    void GizBuildIt_TurnOff(GIZBUILDIT *buildit) {
        if (buildit != NULL) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= ~2;
        }
    }
}

extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player) {
    if (buildit->anim_object_count != 0) {
        i32 index = buildit->built_object_count;
        if (index >= buildit->anim_object_count) {
            index = buildit->anim_object_count - 1;
        }
        GIZBUILDITANIMDATA_s *data = buildit->anim_objects[index]->buildit_data;
        SetHeadTarget(player, &data->start_mtx.translation, 0, 2.0f, 1.0f, 2.0f);
    }
}

extern "C" {
    void NuMtxGetXAxis(numtx_s *m, nuvec_s *axis);

    void NuMtxGetYAxis(numtx_s *m, nuvec_s *axis);

    void NuMtxGetZAxis(numtx_s *m, nuvec_s *axis);
}

void FUN_0060efc0(GIZBUILDIT *buildit, GAMEANIMOBJ *piece) {
    GIZBUILDITANIMDATA_s *data = piece->buildit_data;
    f32 progress = 1.0f - buildit->step_timer / buildit->step_duration;
    NUMTX *draw;
    NUMTX result;
    NUMTX from;
    NUMTX to;
    NUQUAT rotation;
    NUQUAT from_rotation;
    NUQUAT to_rotation;
    nuvec_s from_position;
    nuvec_s to_position;
    draw = NuSpecialGetDrawMtx(&piece->special);
    if (progress > 0.0f) {
        from = *draw;
        from.m30 = from.m31 = from.m32 = 0.0f;
        to = data->end_mtx;
        to.m30 = to.m31 = to.m32 = 0.0f;
        NuMtxToQuat(&from, &from_rotation);
        NuMtxToQuat(&to, &to_rotation);
        NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
        NuQuatToMtx(&rotation, &result);
        from_position = *(nuvec_s *)&draw->m30;
        to_position = *(nuvec_s *)&data->end_mtx.m30;
        result.m30 = (to_position.x - from_position.x) * progress + from_position.x;
        result.m31 = (to_position.y - from_position.y) * progress + from_position.y + NuSinApprox((i32)(progress * 32768.0)) * (f64)0.1f;
        result.m32 = (to_position.z - from_position.z) * progress + from_position.z;
        *draw = result;
    }
    if (buildit->linked_buildit != NULL) {
        data->draw_mtx = *draw;
    } else {
        NuSpecialSetDrawMtx(&piece->special, draw);
    }
}

#define BUILDIT_OF(o) ((GIZBUILDIT *)(o)->techno)

// from lb1 gameapi/unk_005caa40.cpp
void GizDrawBuildItPiece(GameObject_s *object, i32 draw_reflection) {
    GIZBUILDIT *buildit;
    GAMEANIMOBJ *piece;
    GIZBUILDITANIMDATA_s *data;
    f32 progress;
    NUMTX matrix;
    NUMTX from;
    NUMTX to;
    NUMTX result;
    NUMTX reflected;
    NUQUAT from_rotation;
    NUQUAT to_rotation;
    NUQUAT rotation;
    nuvec_s to_position;
    if (BUILDIT_OF(object) == NULL || BUILDIT_OF(object)->builders_active == 0 || BUILDIT_OF(object)->build_state != 0 ||
        BUILDIT_OF(object)->anim_object_count == 0) {
        return;
    }
    progress = 1.0f - BUILDIT_OF(object)->step_timer / BUILDIT_OF(object)->step_duration;
    piece = BUILDIT_OF(object)->anim_objects[BUILDIT_OF(object)->built_object_count];
    buildit = BUILDIT_OF(object);
    data = piece->buildit_data;
    matrix = data->start_mtx;
    if (progress > 0.0f) {
        from = matrix;
        from.m30 = from.m31 = from.m32 = 0.0f;
        to = data->end_mtx;
        to.m30 = to.m31 = to.m32 = 0.0f;
        NuMtxToQuat(&from, &from_rotation);
        NuMtxToQuat(&to, &to_rotation);
        NuQuatSlerp(&rotation, &from_rotation, &to_rotation, progress);
        NuQuatToMtx(&rotation, &result);
        to_position = *(nuvec_s *)&data->end_mtx.m30;
        result.m30 = (to_position.x - matrix.m30) * progress + matrix.m30;
        result.m31 = (to_position.y - matrix.m31) * progress + matrix.m31 + NuSinApprox((i32)(progress * 32768.0)) * 0.1f;
        result.m32 = (to_position.z - matrix.m32) * progress + matrix.m32;
        matrix = result;
    }
    if (buildit->linked_buildit != NULL) {
        data->draw_mtx = matrix;
        return;
    }
    NuSpecialDrawAt(&piece->special, &matrix);
    if (draw_reflection != 0) {
        if (MatrixReflection(&matrix, *(u8 *)((char *)object + 0x151f), (*(f32 *)((u8 *)(object) + 0x14ac)),
                             WORLD->current_level->reflection_y, &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt(&piece->special, &reflected);
            NuRndrEndReflectionRender();
        }
    }
}

#define BUILDIT_DATA(o, i) (BUILDIT_OF(o)->anim_objects[i]->buildit_data)

// from lb1 gameapi/unk_005caa40.cpp
void GizGetBuildItPlayerPos(GameObject_s *player, nuvec_s *position, nuvec_s *target) {
    GIZBUILDITANIMDATA_s *data;
    i32 count;
    i32 index;
    i32 batch_count;
    i32 end;
    nuvec_s total;
    nuvec_s *end_position;
    f32 dx;
    f32 dz;
    f32 inverse_distance;
    if (BUILDIT_OF(player) == NULL || BUILDIT_OF(player)->anim_set == NULL || BUILDIT_OF(player)->anim_object_count == 0) {
        return;
    }
    count = BUILDIT_OF(player)->anim_object_count;
    index = BUILDIT_OF(player)->built_object_count;
    if (index >= count) {
        index = count - 1;
    }
    if (position != NULL) {
        index = (index / BUILDIT_OF(player)->batch_size) * BUILDIT_OF(player)->batch_size;
        batch_count = 0;
        end = index;
        while (batch_count < BUILDIT_OF(player)->batch_size && end < count) {
            ++batch_count;
            ++end;
        }
        total = v000;
        for (; index < end; ++index) {
            data = BUILDIT_DATA(player, index);
            NuVecAdd(&total, &total, (nuvec_s *)&data->start_mtx.m30);
        }
        if (batch_count > 1) {
            NuVecScale(position, &total, 1.0f / batch_count);
        } else {
            *position = total;
        }
        position->x = (BUILDIT_OF(player)->start_position.x + position->x) * 0.5;
        position->z = (BUILDIT_OF(player)->start_position.z + position->z) * 0.5;
        batch_count = BUILDIT_OF(player)->built_object_count;
        if (batch_count >= BUILDIT_OF(player)->anim_object_count) {
            batch_count = BUILDIT_OF(player)->anim_object_count - 1;
        }
        data = BUILDIT_DATA(player, batch_count);
        end_position = (nuvec_s *)&data->end_mtx.m30;
        dx = position->x - end_position->x;
        dz = position->z - end_position->z;
        inverse_distance = 1.0f / NuFsqrt(dx * dx + dz * dz);
        position->x += inverse_distance * dx * player->radius;
        position->z += inverse_distance * dz * player->radius;
    }
    if (target != NULL) {
        data = BUILDIT_DATA(player, index);
        *target = *(nuvec_s *)&data->end_mtx.m30;
    }
}

extern "C" {
    void GizBuildItPushAwayFromStart(GAMEOBJECT *player, GIZBUILDIT *buildit) {
        GIZBUILDITANIMDATA_s *data;
        GAMEANIMOBJ *object;
        NUVEC maximum = v000;
        NUVEC minimum = v000;
        NUVEC start_position;
        NUVEC centre;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        f32 radius;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 nearest = 0;
        i32 i;
        if (player == NULL || buildit == NULL || buildit->anim_set == NULL || buildit->anim_object_count == 0) {
            return;
        }
        minimum.x = 1.0e9f;
        minimum.z = 1.0e9f;
        player_position = player->collision_position;
        maximum.x = -1.0e9f;
        maximum.z = -1.0e9f;
        start_position = buildit->start_position;
        if (buildit->state_flags & 0x10) {
            nearest_distance = 1.0e9f;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - player_position.x;
                dz = position.z - player_position.z;
                distance = dz * dz + dx * dx;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    centre = position;
                    nearest = i;
                }
            }
            object = buildit->anim_objects[nearest];
            NuSpecialGetBounds(&object->special, &minimum, &maximum);
            NuSpecialGetRadius(&object->special, &radius_centre, &radius);
        } else {
            centre = start_position;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - start_position.x;
                dz = position.z - start_position.z;
                if (!(maximum.x > dx)) {
                    maximum.x = dx;
                }
                if (!(maximum.z > dz)) {
                    maximum.z = dz;
                }
                if (!(minimum.x < dx)) {
                    minimum.x = dx;
                }
                if (!(minimum.z < dz)) {
                    minimum.z = dz;
                }
            }
            radius = maximum.z * maximum.z + maximum.x * maximum.x;
            radius = NuFsqrt(radius);
        }
        maximum.x += centre.x;
        maximum.z += centre.z;
        minimum.x += centre.x;
        minimum.z += centre.z;
        PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
    }

    void GizBuildItPushAwayFromEnd(GAMEOBJECT *player) {
        GIZBUILDIT *buildit;
        GIZBUILDITANIMDATA_s *data;
        NUVEC centre;
        NUVEC end_position;
        NUVEC minimum;
        NUVEC maximum;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        GAMEANIMOBJ *object;
        f32 radius;
        f32 radius_squared = -1.0e9f;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 i;
        i32 j;
        i32 nearest = 0;
        if (WORLD->giz_buildit_sys == NULL) {
            return;
        }
        player_position = player->collision_position;
        buildit = WORLD->giz_buildit_sys->buildits;
        for (i = 0; i < WORLD->giz_buildit_sys->count; ++i, ++buildit) {
            centre = v000;
            if ((buildit->state_flags & 8) == 0 || (buildit->availability_flags & 2) == 0 || buildit->built_object_count <= 0) {
                continue;
            }
            end_position = buildit->position;
            minimum.x = 1.0e9f;
            minimum.z = 1.0e9f;
            maximum.x = -1.0e9f;
            maximum.z = -1.0e9f;
            if ((buildit->state_flags & 0x10) != 0) {
                nearest_distance = 1.0e9f;
                for (j = 0; j < buildit->built_object_count; ++j) {
                    data = buildit->anim_objects[j]->buildit_data;
                    position = data->end_mtx.translation;
                    dx = position.x - player_position.x;
                    dz = position.z - player_position.z;
                    distance = dz * dz + dx * dx;
                    if (distance < nearest_distance) {
                        nearest_distance = distance;
                        centre = position;
                        nearest = j;
                    }
                }
                object = buildit->anim_objects[nearest];
                NuSpecialGetBounds(&object->special, &minimum, &maximum);
                NuSpecialGetRadius(&object->special, &radius_centre, &radius);
            } else {
                centre.y = end_position.y;
                for (j = 0; j < buildit->built_object_count; ++j) {
                    data = buildit->anim_objects[j]->buildit_data;
                    position = data->end_mtx.translation;
                    centre.x += position.x;
                    centre.z += position.z;
                    dx = position.x - end_position.x;
                    dz = position.z - end_position.z;
                    if (!(maximum.x > dx)) {
                        maximum.x = dx;
                    }
                    if (!(maximum.z > dz)) {
                        maximum.z = dz;
                    }
                    if (!(minimum.x < dx)) {
                        minimum.x = dx;
                    }
                    if (!(minimum.z < dz)) {
                        minimum.z = dz;
                    }
                    distance = dx * dx + dz * dz;
                    if (distance > radius_squared) {
                        radius_squared = distance;
                    }
                }
                centre.x /= buildit->built_object_count;
                centre.z /= buildit->built_object_count;
                radius = NuFsqrt(radius_squared);
            }
            maximum.x += centre.x;
            maximum.y = centre.y + 0.01f;
            maximum.z += centre.z;
            minimum.x += centre.x;
            minimum.y = centre.y;
            minimum.z += centre.z;
            PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
        }
    }

    f32 GizBuildItMul(GAMEOBJECT *player) {
        GIZBUILDIT *buildit;
        i32 amount;
        i32 completed;
        i32 total;
        if ((player->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Player_HasFastBuild(player)) {
            return 3.0f;
        }
        amount = player->player.big_jump_animation;
        buildit = player->player.buildit;
        completed = buildit->built_object_count - amount;
        total = buildit->anim_object_count;
        if (completed + amount >= (total + completed) / 2) {
            amount = total - completed - amount;
        }
        if (amount > 10) {
            amount = 10;
        } else if (amount < 0) {
            amount = 0;
        }
        return (f64)amount / 10.0 + 1.0;
    }

    void ReleaseBuildIt(GAMEOBJECT *player, i32 completed) {
        f32 completion_blend;
        if (LEGOCONTEXT_BUILDIT == -1 || player->player.character_context != LEGOCONTEXT_BUILDIT) {
            return;
        }
        player->player.character_context = CHARACTER_CONTEXT_NONE;
        completion_blend = completed != 0 ? 0.6f : 0.0f;
        GameCam_Blend(GameCam, 0.5f, completion_blend, 1);
    }

    void GizBuildIts_PostLoad(void *world_pointer, void *pointer) {
        WORLDINFO *world = (WORLDINFO *)world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            if (buildit->availability_flags & 0x80) {
                i32 type_id = GizmoBlowupGetTypeFromNameTableId(world, buildit->blowup_type);
                buildit->availability_flags &= ~0x80;
                buildit->blowup_type = (i16)type_id;
            }
        }
    }

    void *GizBuildIts_ReserveBufferSpace(void *pointer) {
        WORLDINFO *world = (WORLDINFO *)pointer;
        GIZBUILDITSYS_s *system;
        i32 i;
        system = (GIZBUILDITSYS_s *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, sizeof(*system));
        system->capacity = world->current_level->max_buildits;
        system->max_animation_objects = (u16)world->current_level->max_buildit_objects;
        system->buildits =
            (GIZBUILDIT *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, system->capacity * sizeof(*system->buildits));
        system->anim_pool = GameAnimSet_CreateObjectPool(&world->giz_buffer, &world->buffer_end, 200, system->max_animation_objects);
        system->anim_objects =
            (GAMEANIMOBJ **)GameBufferAlloc(&world->giz_buffer, &world->buffer_end, system->max_animation_objects * sizeof(void *));
        for (i = 0; i < system->capacity; ++i) {
            system->buildits[i].anim_set =
                GameAnimSet_Create(&world->giz_buffer, &world->buffer_end, system->anim_pool, world->game_anim_sys);
        }
        world->giz_buildit_sys = system;
        return system;
    }

    void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
        if (buildit != NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, visible);
            buildit->availability.visible = visible != 0;
        }
    }

    void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
        GIZBUILDIT *buildit;
        if (gizmo == NULL) {
            return;
        }
        buildit = gizmo->buildit;
        if (buildit == NULL) {
            return;
        }
        GameAnimSet_SetVisibility(buildit->anim_set, visible);
        buildit->availability.visible = visible != 0;
    }

    NUVEC *GizmoBuildit_GetPos(GIZMO *gizmo) {
        if (gizmo == NULL || gizmo->object == NULL) {
            return NULL;
        }
        return &gizmo->buildit->position;
    }

    void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);

    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world) {
        buildit->availability.active = 1;
        buildit->availability.visible = 1;
        buildit->availability.reward_released = 0;
        buildit->start_position = buildit->position = buildit->file_position;
        buildit->bounds_radius = NuSinApprox(0x6000);
        if (buildit->anim_set != NULL && buildit->anim_set->objects != NULL) {
            GAMEANIMOBJ *object;
            f32 span;
            f32 span_z;

            struct {
                nuvec_s start_max;
                nuvec_s start_min;
                nuvec_s end_max;
                nuvec_s end_min;
            } box;

            box.start_min.x = box.end_min.x = 1000000000.0f;
            box.start_max.x = box.end_max.x = -1000000000.0f;
            box.start_min.y = box.end_min.y = 1000000000.0f;
            box.start_max.y = box.end_max.y = -1000000000.0f;
            box.start_min.z = box.end_min.z = 1000000000.0f;
            box.start_max.z = box.end_max.z = -1000000000.0f;
            for (object = buildit->anim_set->objects; object != NULL; object = object->next) {
                NUMTX evaluated;
                GIZBUILDITANIMDATA_s *data = object->buildit_data;
                memset(data, 0, 0xc8);
                EvalAnim(&object->special, object->start_frame, &evaluated, 1);
                data->start_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->start_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->start_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->start_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->start_mtx, (u16)buildit->linked_rotation);
                    data->start_mtx.m30 = buildit->file_position.x + data->start_mtx.m30;
                    data->start_mtx.m31 = buildit->file_position.y + data->start_mtx.m31;
                    data->start_mtx.m32 = buildit->file_position.z + data->start_mtx.m32;
                    data->draw_mtx = data->start_mtx;
                }
                EvalAnim(&object->special, object->end_frame, &evaluated, 1);
                data->end_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->end_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->end_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->end_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->end_mtx, (u16)buildit->linked_rotation);
                    data->end_mtx.m30 = buildit->file_position.x + data->end_mtx.m30;
                    data->end_mtx.m31 = buildit->file_position.y + data->end_mtx.m31;
                    data->end_mtx.m32 = buildit->file_position.z + data->end_mtx.m32;
                }
                if (data->start_mtx.m30 < box.start_min.x) {
                    box.start_min.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m30 > box.start_max.x) {
                    box.start_max.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m31 < box.start_min.y) {
                    box.start_min.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m31 > box.start_max.y) {
                    box.start_max.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m32 < box.start_min.z) {
                    box.start_min.z = data->start_mtx.m32;
                }
                if (data->start_mtx.m32 > box.start_max.z) {
                    box.start_max.z = data->start_mtx.m32;
                }
                if (data->end_mtx.m30 < box.end_min.x) {
                    box.end_min.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m30 > box.end_max.x) {
                    box.end_max.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m31 < box.end_min.y) {
                    box.end_min.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m31 > box.end_max.y) {
                    box.end_max.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m32 < box.end_min.z) {
                    box.end_min.z = data->end_mtx.m32;
                }
                if (data->end_mtx.m32 > box.end_max.z) {
                    box.end_max.z = data->end_mtx.m32;
                }
                data->wobble_time = 0.2f;
            }
            buildit->start_position.x = (box.start_max.x + box.start_min.x) * 0.5;
            buildit->start_position.y = (box.start_min.y + box.start_max.y) * 0.5;
            buildit->start_position.z = (box.start_min.z + box.start_max.z) * 0.5;
            span = box.start_max.x - box.start_min.x;
            span_z = box.start_max.z - box.start_min.z;
            if (span > span_z) {
                buildit->bounds_radius = span;
            } else {
                buildit->bounds_radius = span_z;
            }
            buildit->bounds_radius *= NuSinApprox(0x6000);
            buildit->position.x = (box.end_max.x + box.end_min.x) * 0.5;
            buildit->position.y = (box.end_min.y + box.end_max.y) * 0.5;
            buildit->position.z = (box.end_min.z + box.end_max.z) * 0.5;
        }
        if (buildit->wobble_parameter != 0) {
            buildit->state_flags |= 1;
        } else {
            buildit->state_flags &= 0xfffe;
        }
        buildit->build_state = 0;
        buildit->built_object_count = 0;
        if (world != NULL) {
            buildit->room_index = world->current_gscn != NULL ? NuPortalWhichRoom(world->current_gscn, &buildit->file_position) : -1;
        }
    }

    void GizBuildIts_Reset(void *world_pointer, void *system_pointer, void *progress_pointer) {
        WORLDINFO *world = (WORLDINFO *)world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        BUILDIT_RESET_PROGRESS *progress = (BUILDIT_RESET_PROGRESS *)progress_pointer;
        GIZBUILDIT *buildit = system->buildits;
        i32 index;
        for (index = 0; index < system->count; ++index, ++buildit) {
            GizBuildit_Reset(buildit, world);
            if (progress != NULL && index < 64) {
                i32 word = index / 32;
                u32 bit = 1u << (index & 31);
                buildit->build_state = (progress->completed[word] & bit) != 0 ? GIZBUILDIT_BUILD_BUILT : GIZBUILDIT_BUILD_IDLE;
                buildit->availability.visible = (progress->visible[word] & bit) != 0;
                buildit->availability.active = (progress->active[word] & bit) != 0;
                buildit->availability.reward_released = (progress->reward_released[word] & bit) != 0;
                buildit->built_object_count = progress->built_object_count[index];
            }
        }
    }

    void GizBuildIts_EarlyUpdate(void *world, void *pointer, f32 delta_time) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            buildit->availability_flags &= ~4;
            buildit->builders_active = 0;
        }
    }
}

// The hint about a build-it that nobody builds.
struct Unk6108a0Obj {
    char pad0[0x16];
    u8 b16;
};

extern "C" i32 FUN_006108a0(Unk6108a0Obj *obj) {
    if (obj->b16 != 0) {
        return 0;
    }
    if (WORLD->area != NULL && (WORLD->area->flags & 0x40)) {
        return 0;
    }
    return GizBuildIt_AnyReacting(WorldInfo_CurrentlyActive()) != NULL;
}

struct KPAddPart {
    numtx_s *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc[2];
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    void *special;
    u32 pad28;
    u32 flags;
    u32 pad30[3];
    void *impact_fn;
    u32 pad40[(0x50 - 0x40) / 4];
    void *stop_fn;
    u32 pad54;
    void *draw_fn;
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;
    u32 pada0[(0xd4 - 0xa0) / 4];
    u8 flicker_flags;
    u8 padd5a;
    u8 padd5b;
    u8 padd5c;
};

struct KPPart {
    char pad0[0x100];
    f32 time_remaining;
};

// from lb1 gameapi/unk_0060ec30.cpp
extern "C" void GizBuildIt_KillParts(GIZBUILDIT *buildit) {
    nuvec_s velocity;
    GAMEANIMOBJ *object;
    if (buildit == NULL) {
        return;
    }
    velocity = v000;
    if (buildit->anim_set == NULL) {
        return;
    }
    object = buildit->anim_set->objects;
    while (object != NULL) {
        KPPart *part;
        numtx_s matrix;
        KPAddPart params = *(KPAddPart *)&Default_ADDPART;
        GIZBUILDITANIMDATA_s *data = object->buildit_data;
        matrix = data->end_mtx;
        params.matrix = &matrix;
        params.velocity = &velocity;
        params.special = &object->special;
        params.start_radius = 0.2f;
        params.end_radius = 0.2f;
        params.gravity = -4.0f;
        params.flags = 0x90;
        params.flicker_flags = 1;
        params.stop_fn = (void *)PartStop_Flickerer;
        params.draw_fn = (void *)PartDraw_Flickerer;
        params.impact_fn = (void *)PartImpact_Brick;
        params.time_step = FRAMETIME;
        part = (KPPart *)AddPart((ADDPART *)&params);
        if (part != NULL) {
            part->time_remaining = qrand() * 1.5259021893143654e-05 * 2.0 + 7.0;
        }
        object = object->next;
    }
}

extern "C" {
    void GizBuildIts_Draw(void *world_pointer, void *system_pointer, f32 unused) {
        WORLDINFO *world = (WORLDINFO *)world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        GIZBUILDIT *buildit;
        GAMEANIMOBJ *object;
        GIZBUILDITANIMDATA_s *data;
        NUMTX matrix;
        f32 reflection_height;
        i32 index;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (index = 0; index < system->count; ++index, ++buildit) {
            if (!(buildit->availability_flags & 2) || (buildit->room_index >= 0 && world->rooms_visible_ptr[buildit->room_index] == 0)) {
                continue;
            }
            if (!(buildit->state_flags & 0x400)) {
                ResetShadowMapRendering();
            } else {
                EnableShadowMapRendering(0);
            }
            if (buildit->linked_buildit != NULL) {
                GAMEANIMSET *set = buildit->anim_set;
                if (set == NULL) {
                    continue;
                }
                reflection_height = 0.0f;
                if ((buildit->state_flags & 0x100) && set->objects != NULL && set->objects->object_data != NULL) {
                    data = set->objects->buildit_data;
                    reflection_height = buildit->reflection_height + data->start_mtx.m31;
                }
                for (object = set->objects; object != NULL; object = object->next) {
                    data = object->buildit_data;
                    matrix = data->draw_mtx;
                    data->was_drawn = (u8)NuSpecialDrawAt(&object->special, &matrix);
                    if ((buildit->state_flags & 0x100) && !(object->flags & 2) &&
                        MatrixReflection(&data->draw_mtx, 2, reflection_height, WORLD->current_level->reflection_y, &matrix)) {
                        NuSpecialDrawAt(&object->special, &matrix);
                    }
                }
            } else {
                ResetShadowMapRendering();
                if (buildit->state_flags & 0x100) {
                    GameAnimSet_DrawReflection(buildit->anim_set, 2, buildit->reflection_height, NULL);
                }
            }
        }
        ResetShadowMapRendering();
    }
}

extern "C" {
    i32 GizBuildIts_GetMaxGizmos(void *world_ptr) {
        WORLDINFO *world = (WORLDINFO *)world_ptr;
        if (world != NULL) {
            return world->current_level->max_buildits;
        }
        return 0;
    }

    void GizBuildIts_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
        GIZBUILDITSYS_s *s = (GIZBUILDITSYS_s *)data;
        i32 i;
        if (s == NULL) {
            return;
        }
        for (i = 0; i < s->count; ++i) {
            if (NuStrLen(s->buildits[i].name) != 0) {
                AddGizmo(giz, type, NULL, &s->buildits[i]);
            }
        }
    }

    char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
        return gizmo != NULL ? (char *)gizmo->object : NULL;
    }

    i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 output_index, i32 force_read) {
        GIZBUILDIT *buildit = gizmo->buildit;
        if (((buildit->availability.visible && buildit->availability.active) || force_read != 0) &&
            buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
        return "Finished";
    }

    i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) {
        return 1;
    }
}

extern "C" {
    f32 GizBuildItMul(GAMEOBJECT *player);

    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world_ptr);

    void *GizBuildIts_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x60);
    }

    void GizBuildIts_ClearProgress(void *owner, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));
    }

    void GizBuildIts_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        BUILD_PROGRESS_SYSTEM *system = (BUILD_PROGRESS_SYSTEM *)data;
        BUILD_PROGRESS_RECORD *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));

        record = system->records;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (record->build_state != 0) {
                progress->built[word] |= bit;
            }
            if (!(record->flags & 2)) {
                progress->visible[word] &= ~bit;
            }
            if (!(record->flags & 1)) {
                progress->enabled[word] &= ~bit;
            }
            if (record->flags & 0x200) {
                progress->completed[word] |= bit;
            }
            progress->object_count[index] = record->built_object_count;
        }
    }

    void GizBuildIt_Finish(GIZBUILDIT *buildit) {
        buildit->build_state = GIZBUILDIT_BUILD_BUILT;
        if ((buildit->state_flags & 2) != 0) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= (u16)~2u;
        }
        if (GizBuildIt_FinishFn != NULL) {
            GizBuildIt_FinishFn(buildit);
        }
    }

    void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GAMEOBJECT *player) {
        buildit->step_duration = 0.3f;
        if (player != NULL) {
            buildit->step_duration = (f64)0.3f / GizBuildItMul(player);
        }
        buildit->step_timer = buildit->step_duration;
    }
}

struct Unk5ccee0InstAnim {
    u8 pad0[0x4c];
    f32 ltime; // 0x4c
    u32 flags; // 0x50, 1 playing
};

struct Unk5ccee0Part {
    u8 pad0[0x10];
    Unk5ccee0InstAnim *instance_animation; // 0x10
    u8 pad14[4];
    f32 start_frame; // 0x18
    u8 pad1c[0x24 - 0x1c];
    GIZBUILDITANIMDATA_s *data; // 0x24
};

struct Unk5ccee0Obj {
    u8 pad0[0x10 - 0x0];
    void *set;
    Unk5ccee0Part **parts;
    u32 p18;
    u8 pad1c[0x44 - 0x1c];
    f32 f44;
    f32 f48;
    u8 pad4c[0x6c - 0x4c];
    u8 count;
    u8 b6d;
    u8 b6e;
    u8 cur;
    u8 pad70[0x7a - 0x70];
    u16 flags;
};

struct GizBuildItScore_00610db0 {
    u8 pad0[0x56];
    u16 score; // 0x56
    u8 pad58[0x7c - 0x58];
};

struct GizBuildItSys_00610db0 {
    GizBuildItScore_00610db0 *items; // 0x00
    u16 count;                       // 0x04
};

// from lb1 gameapi/gizdig_unk.cpp
u32 GizBuildIts_TotalScore(void *world) {
    u32 total = 0;
    GizBuildItSys_00610db0 *sys = *(GizBuildItSys_00610db0 **)((char *)world + 0x4784);
    if (sys != NULL) {
        GizBuildItScore_00610db0 *dig = sys->items;
        if (dig != NULL) {
            for (i32 i = 0; i < sys->count; i++, dig++) {
                total += dig->score;
            }
        }
    }
    return total;
}

// from lb1 gameapi/unk_005caa40.cpp
void GizBuildIt_SetToStart(Unk5ccee0Obj *obj, i32 a, i32 b) {
    i32 restored_count;
    i32 i;
    f32 progress;
    if (obj == NULL || obj->set == NULL) {
        return;
    }
    if (b && obj->count != 0) {
        progress = (f32)obj->cur / obj->count;
        if (progress < 0.25f) {
            restored_count = 0;
        } else if (progress < 0.5f) {
            restored_count = obj->count >> 2;
        } else if (progress < 0.75f) {
            restored_count = obj->count * 2 / 4;
        } else {
            restored_count = obj->count * 3 / 4;
        }
    } else {
        restored_count = 0;
    }
    obj->flags |= 2;
    for (i = 0; i < obj->count; ++i) {
        GIZBUILDITANIMDATA_s *data = obj->parts[i]->data;
        if (a && i < obj->cur) {
            AddGameDebris(WORLD->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], (nuvec_s *)&data->end_mtx.m30);
        }
    }
    if (obj->p18 != 0) {
        for (i = restored_count; i < obj->count; ++i) {
            GIZBUILDITANIMDATA_s *data = obj->parts[i]->data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility((GAMEANIMSET *)obj->set, 1);
        for (i = restored_count; i < obj->count; ++i) {
            obj->parts[i]->instance_animation->flags &= ~1;
            obj->parts[i]->instance_animation->ltime = obj->parts[i]->start_frame;
        }
        obj->f44 = obj->f48 = 0.3f;
    }
    obj->flags &= ~4;
    obj->cur = (u8)restored_count;
    obj->b6e = 0;
    obj->b6d = 0;
}

extern "C" void GizBuildIt_SetToEnd(GIZBUILDIT *buildit) {
    if (buildit == NULL) {
        return;
    }
    buildit->availability_flags |= 2;
    if (buildit->linked_buildit != NULL) {
        for (i32 i = 0; i < buildit->anim_object_count; ++i) {
            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility(buildit->anim_set, 1);
        GameAnimSet_JumpToEnd(buildit->anim_set);
        buildit->step_duration = 0.3f;
        buildit->step_timer = 0.3f;
    }
    buildit->built_object_count = 0;
    if (buildit->anim_set != NULL) {
        buildit->built_object_count = buildit->anim_object_count;
    }
    buildit->availability_flags &= ~4U;
    buildit->builders_active = 0;
    buildit->build_state = 2;
    if ((buildit->state_flags & 2) != 0) {
        if (buildit->linked_buildit == NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, 0);
        }
        buildit->availability_flags &= ~2U;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}

extern "C" {
    i32 GizBuildIts_Load(void *world_pointer, void *system_pointer) {
        WORLDINFO *world = (WORLDINFO *)world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        GIZBUILDIT *buildit;
        GAMEANIMOBJ *object;
        u8 version;
        i32 index;
        i32 linked_index;
        i32 animation_index = 0;
        i32 length;
        char linked_name[16];
        char blowup_name[32];
        version = (u8)EdFileReadChar();
        system->count = (u16)EdFileReadShort();
        if (system->count != 0) {
            buildit = system->buildits;
            for (index = 0; index < system->count; ++index, ++buildit) {
                EdFileRead(buildit->name, 16);
                EdFileReadNuVec(&buildit->file_position);
                GizmoFileReadGameAnimSet(buildit->anim_set, world, NULL, version, "GizBuildit", buildit->name);
                buildit->interaction_radius = EdFileReadFloat();
                if (version <= 6) {
                    EdFileReadFloat();
                }
                buildit->completion_score = EdFileReadShort();
                buildit->wobble_parameter = EdFileReadShort();
                buildit->batch_size = (u8)EdFileReadChar();
                buildit->progress = (u8)EdFileReadChar();
                if (version >= 6) {
                    buildit->reflection_height = EdFileReadFloat();
                }
                buildit->blowup_type = -1;
                if (version >= 7) {
                    if (version >= 8) {
                        length = EdFileReadChar();
                        if (length != 0) {
                            EdFileRead(blowup_name, length);
                            buildit->blowup_type = (i16)GizmoBlowupGetNameTableId(blowup_name);
                            if (buildit->blowup_type != -1) {
                                buildit->availability_flags |= 0x80;
                            }
                        }
                    } else {
                        buildit->blowup_type = EdFileReadShort();
                    }
                    buildit->reward_pitch = EdFileReadShort();
                    buildit->reward_yaw = EdFileReadShort();
                    EdFileReadNuVec(&buildit->effect_position);
                }
                if (version >= 9) {
                    buildit->activation_radius = EdFileReadFloat();
                } else if (world->area != NULL && (world->area->flags & AREAFLAG_VEHICLE_AREA)) {
                    buildit->activation_radius = 12.0f;
                } else {
                    buildit->activation_radius = 1.75f;
                }
                if (version < 4) {
                    buildit->state_flags = EdFileReadChar();
                    if (version >= 2) {
                        if (EdFileReadChar() != 0) {
                            buildit->state_flags |= 0x40;
                        }
                        if (version >= 3 && EdFileReadChar() != 0) {
                            buildit->state_flags |= 0x80;
                        }
                    }
                } else {
                    buildit->state_flags = (u16)EdFileReadShort();
                }
                if (version > 4) {
                    buildit->linked_rotation = (u16)EdFileReadShort();
                    if (EdFileReadChar() != 0) {
                        EdFileRead(linked_name, 16);
                        for (linked_index = 0; linked_index < system->count; ++linked_index) {
                            if (NuStrICmp(system->buildits[linked_index].name, linked_name) == 0) {
                                buildit->linked_buildit = &system->buildits[linked_index];
                                buildit->availability_flags |= 3;
                                break;
                            }
                        }
                    }
                }
                buildit->anim_object_count = 0;
                buildit->anim_objects = &system->anim_objects[animation_index];
                for (object = buildit->anim_set->objects; object != NULL; object = object->next) {
                    if ((object->animation != NULL && object->instance_animation != NULL) || (buildit->state_flags & 0x40)) {
                        buildit->anim_objects[buildit->anim_object_count] = object;
                        ++buildit->anim_object_count;
                        ++animation_index;
                    }
                }
                GizBuildit_Reset(buildit, world);
            }
        }
        return 1;
    }

    void (*GizBuildIt_FinishFn)(struct GIZBUILDIT *input) = NULL;
}

void GizmoBuildit_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    GIZBUILDIT *buildit = gizmo->buildit;
    buildit->availability.active = active != 0;
    if (!buildit->availability.active) {
        return;
    }
    if (buildit->state_flags & 0x200) {
        buildit->availability.reward_released = 0;
    }
    if (buildit->linked_buildit == NULL) {
        GameAnimSet_JumpToStart(buildit->anim_set);
    }
    i32 reward_released = buildit->availability.reward_released;
    GizBuildit_Reset(buildit, NULL);
    buildit->availability.reward_released = reward_released != 0;
    if (!(buildit->state_flags & 0x40) || GizBuildit_AutoBuildPosFn == NULL) {
        return;
    }
    nuvec_s position;
    if (!GizBuildit_AutoBuildPosFn(NULL, &buildit->start_position, &position, NULL)) {
        return;
    }
    buildit->step_timer = 5.0f;
    for (i32 i = 0; i < buildit->anim_object_count; i++) {
        position.x += NuFloatRand(&GAMERAND) / 5.0 - 0.1f;
        position.y += NuFloatRand(&GAMERAND) / 5.0 - 0.1f;
        position.z += NuFloatRand(&GAMERAND) / 5.0 - 0.1f;
        if (buildit->linked_buildit != NULL) {
            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
            *(nuvec_s *)&data->draw_mtx.m30 = position;
        } else {
            NuSpecialSetDrawPos(&buildit->anim_objects[i]->special, &position);
        }
        AddGameDebris(WORLD->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], &position);
    }
}

extern i32 g_unk00936954; // the build-it hint
extern i32 g_unk009c48d4;

// Runs the finish hop, the building itself and the wobble of loose pieces.
static void GizBuildIts_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    GIZBUILDITSYS_s *sys = (GIZBUILDITSYS_s *)sys_ptr;
    GIZBUILDIT *buildit;
    nuvec_s displacement;
    nuvec_s reward_direction;
    nuvec_s finish_position;
    nuvec_s axis;
    nuvec_s centre;
    NUMTX matrix;
    i32 index;
    if (sys == NULL) {
        return;
    }
    if (BuilditHopSfxWait > 0.0f) {
        BuilditHopSfxWait -= FRAMETIME;
    }
    buildit = sys->buildits;
    for (index = 0; index < sys->count; ++index, ++buildit) {
        if (!buildit->availability.visible || !buildit->availability.active || buildit->anim_set == NULL ||
            buildit->anim_object_count == 0) {
            continue;
        }
        f32 progress;
        f32 amount;
        if (buildit->build_state == 1) {
            f32 timer = buildit->step_timer + FRAMETIME;
            i32 i;
            buildit->step_timer = timer;
            if (timer >= 0.6f) {
                i32 hearts;
                Hint_SetComplete(g_unk00936954);
                GizBuildIt_Finish(buildit);
                NuVecAdd(&finish_position, &buildit->position, &buildit->effect_position);
                GameAudio_PlaySfx(0x43, &finish_position, 0, 0);
                NewRumbleAllPlayers(0.75f, 0.1f, 0, 0);
                GameCam_Judder(GameCam, -0.4f, 0, NULL);
                if (!buildit->availability.reward_released) {
                    buildit->availability.reward_released = 1;
                    hearts = ReleaseHearts();
                    if (buildit->completion_score > 0 || hearts != 0) {
                        NuVecRotateX(&reward_direction, &v010, (u16)buildit->reward_pitch);
                        NuVecRotateY(&reward_direction, &reward_direction, (u16)buildit->reward_yaw);
                        AddPickups(buildit->completion_score, hearts, 0, 0, &finish_position, &reward_direction, 2.0f, -1, 1.75f,
                                   2000000.0f, NULL, 1, 0);
                    }
                }
                if (buildit->blowup_type != -1) {
                    GizmoBlowUpTypeBlowUp(world, buildit->blowup_type, &buildit->position);
                    GameAnimSet_SetVisibility(buildit->anim_set, 0);
                }
                progress = 1.0f;
            } else {
                f32 ratio = (f64)timer / (f64)0.6f;
                progress = ratio;
            }
            for (i = 0; i < buildit->anim_object_count; ++i) {
                GAMEANIMOBJ *piece = buildit->anim_objects[i];
                GIZBUILDITANIMDATA_s *data = piece->buildit_data;
                if (buildit->linked_buildit != NULL) {
                    finish_position = *(nuvec_s *)&data->end_mtx.m30;
                } else {
                    finish_position = *NuSpecialGetPos(&piece->special);
                }
                amount = NuSinApprox((i32)(progress * 32768.0)) * (f64)0.2f;
                if (buildit->state_flags & 1) {
                    displacement.x = displacement.y = 0.0f;
                    displacement.z = amount;
                    NuVecRotateY(&displacement, &displacement, (i32)((u32)(u16)buildit->wobble_parameter << 16) / 360);
                } else {
                    displacement.x = displacement.z = 0.0f;
                    displacement.y = amount;
                }
                NuVecAdd(&finish_position, &finish_position, &displacement);
                if (buildit->linked_buildit != NULL) {
                    *(nuvec_s *)&data->draw_mtx.m30 = finish_position;
                } else {
                    NuSpecialSetDrawPos(&piece->special, &finish_position);
                }
            }
        } else if (buildit->build_state == 0) {
            f32 buzz_time = 0.0f;
            i32 buzz_frames = 0;
            f32 previous_timer;
            f32 timer;
            if (buildit->state_flags & 0x40) {
                if (GizBuildit_AutoBuildPosFn != NULL) {
                    u16 facing;
                    if (GizBuildit_AutoBuildPosFn(world, &buildit->start_position, &centre, &facing) != 0) {
                        f32 radius;
                        u16 angle;
                        u16 step;
                        i32 i;
                        angle = facing - 0x4000;
                        if (buildit->step_timer > 4.5f) {
                            step = NuFdiv(65536.0f, buildit->anim_object_count);
                            radius = 0.5f;
                        } else {
                            f32 ratio = (4.5 - buildit->step_timer) / 4.5;
                            f64 swing = NuCosApprox((i32)(ratio * 16384.0 + 32768.0)) + 1.0;
                            f32 turn = swing * 5.0;
                            angle = (f32)(facing - 0x4000) + turn * 360.0 * 65536.0 / 360.0;
                            step = NuFdiv(65536.0f, buildit->anim_object_count);
                            radius = 0.5 - swing * (f64)0.3f;
                        }
                        for (i = buildit->anim_object_count - 1; i >= buildit->built_object_count; --i) {
                            nuvec_s position = centre;
                            nuvec_s *draw_position;
                            angle += step;
                            position.x += NuCosApprox(angle) * radius;
                            position.z += NuSinApprox(angle) * radius;
                            draw_position = NuSpecialGetDrawPos(&buildit->anim_objects[i]->special);
                            position.x = SeekValF(draw_position->x, position.x, 6.0f);
                            position.y = SeekValF(draw_position->y, position.y, 6.0f);
                            position.z = SeekValF(draw_position->z, position.z, 6.0f);
                            if (buildit->linked_buildit != NULL) {
                                buildit->anim_objects[i]->buildit_data->draw_mtx.translation = position;
                            } else {
                                NuSpecialSetDrawPos(&buildit->anim_objects[i]->special, &position);
                                NuSpecialUpdate(&buildit->anim_objects[i]->special);
                            }
                        }
                    }
                }
                previous_timer = buildit->step_timer;
                timer = buildit->step_timer - FRAMETIME;
                buildit->step_timer = timer;
                if (timer <= 0.0f) {
                    GAMEANIMOBJ *piece = buildit->anim_objects[buildit->built_object_count];
                    if (buildit->linked_buildit != NULL) {
                        GIZBUILDITANIMDATA_s *data = piece->buildit_data;
                        data->draw_mtx = data->end_mtx;
                        GameAudio_PlaySfx(0x44, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
                    } else {
                        NuSpecialSetVisibility(&piece->special, 1);
                        if (piece->instance_animation != NULL) {
                            piece->instance_animation->flags &= ~1;
                            piece->instance_animation->ltime = piece->end_frame;
                            EvalAnim2(&piece->special, piece->instance_animation->ltime);
                        }
                        GameAudio_PlaySfx(0x44, NuSpecialGetDrawPos(&piece->special), 0, 0);
                        NuSpecialSetDrawPos(&piece->special, NuSpecialGetPos(&piece->special));
                    }
                    ++buildit->built_object_count;
                    if (buildit->built_object_count == buildit->anim_object_count) {
                        i32 i;
                        buildit->step_timer = 0.0f;
                        buildit->build_state = 1;
                        for (i = 0; i < buildit->anim_object_count; ++i) {
                            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
                            AddGameDebris(world->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                          (nuvec_s *)&data->end_mtx.m30);
                        }
                    } else {
                        buildit->step_timer = buildit->step_duration = 0.3f;
                    }
                } else {
                    GAMEANIMOBJ *piece = buildit->anim_objects[buildit->built_object_count];
                    if (previous_timer == buildit->step_duration) {
                        AddGameDebris(world->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                      NuSpecialGetDrawPos(&piece->special));
                    }
                    FUN_0060efc0(buildit, piece);
                }
            } else if (buildit->builders_active != 0) {
                GameObject_s *builder = BuildItFindActiveBuilder(buildit);
                previous_timer = buildit->step_timer;
                timer = buildit->step_timer - FRAMETIME;
                buildit->step_timer = timer;
                if (timer <= 0.0f) {
                    GAMEANIMOBJ *piece = buildit->anim_objects[buildit->built_object_count];
                    if (buildit->linked_buildit != NULL) {
                        GIZBUILDITANIMDATA_s *data = piece->buildit_data;
                        data->draw_mtx = data->end_mtx;
                        GameAudio_PlaySfx(0x44, (nuvec_s *)&data->draw_mtx.m30, 0, 0);
                    } else {
                        NuSpecialSetVisibility(&piece->special, 1);
                        piece->instance_animation->flags &= ~1;
                        piece->instance_animation->ltime = piece->end_frame;
                        EvalAnim2(&piece->special, piece->instance_animation->ltime);
                        GameAudio_PlaySfx(0x44, NuSpecialGetDrawPos(&piece->special), 0, 0);
                    }
                    ++buildit->built_object_count;
                    if (buildit->built_object_count == buildit->anim_object_count) {
                        i32 i;
                        buildit->step_timer = 0.0f;
                        buildit->build_state = 1;
                        for (i = 0; i < buildit->anim_object_count; ++i) {
                            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
                            AddGameDebris(world->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                          (nuvec_s *)&data->end_mtx.m30);
                        }
                        buzz_time = 0.1f;
                    } else {
                        GizBuildIt_SetStepTime(buildit, (GAMEOBJECT *)builder);
                        buzz_frames = 1;
                    }
                    if (builder != NULL) {
                        if (buzz_time > 0.0f) {
                            NewBuzz(builder->p112c->pad, buzz_time, 0);
                        } else if (buzz_frames != 0) {
                            NewBuzzFrames(builder->p112c->pad, buzz_frames, 0);
                        }
                        if (buildit->build_state == 0 &&
                            ((builder->p112c->buttons_held & GAMEPAD_SPECIAL) || (builder->flags1f8 & 0x40000))) {
                            builder->flags130c = ((~builder->flags130c ^ builder->flags130c) & 0x4000) ^ builder->flags130c;
                            if (builder->b9da < 10) {
                                ++builder->b9da;
                            }
                        } else {
                            ReleaseBuildIt((GAMEOBJECT *)builder, buildit->build_state);
                        }
                    }
                } else {
                    GAMEANIMOBJ *piece = buildit->anim_objects[buildit->built_object_count];
                    if (previous_timer == buildit->step_duration) {
                        AddGameDebris(world->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                                      NuSpecialGetDrawPos(&piece->special));
                    }
                    if (buildit->linked_buildit == NULL) {
                        NuSpecialSetVisibility(&piece->special, 0);
                    }
                }
            } else {
                buildit->step_timer = buildit->step_duration = 0.3f;
                if (buildit->linked_buildit == NULL) {
                    NuSpecialSetVisibility(&buildit->anim_objects[buildit->built_object_count]->special, 1);
                }
            }
        }
        if (buildit->build_state != 0 || (buildit->state_flags & 0x40)) {
            continue;
        }
        if ((buildit->state_flags & 0x80) && g_unk009c48d4 == 0) {
            continue;
        }
        {
            amount = (f64)0.1f - (buildit->anim_object_count - buildit->built_object_count) * (f64)0.002f;
            i32 i;
            if (amount < 0.01f) {
                amount = 0.01f;
            }
            if (!buildit->availability.flag_04) {
                amount = (f64)amount * (f64)0.1f;
            }
            for (i = 0; i < buildit->anim_object_count; ++i) {
                GAMEANIMOBJ *piece;
                GIZBUILDITANIMDATA_s *data;
                if (buildit->linked_buildit != NULL && i < buildit->built_object_count) {
                    continue;
                }
                piece = buildit->anim_objects[i];
                data = piece->buildit_data;
                if (buildit->linked_buildit != NULL) {
                    matrix = data->start_mtx;
                } else {
                    matrix = *NuSpecialGetMtx(&piece->special);
                }
                if (data->wobble_time > 0.0f) {
                    f32 wobble_time = data->wobble_time - FRAMETIME;
                    data->wobble_time = wobble_time;
                    if (wobble_time <= 0.0f && BuilditHopSfxWait <= 0.0f && (buildit->availability.flag_04 || qrand() < 0x8000)) {
                        GameAudio_PlaySfx(0x45, &buildit->start_position, 0, 0);
                        BuilditHopSfxWait = (f64)qrand() * 1.5259021893143654e-05 * (f64)0.2f + (f64)0.1f;
                    }
                } else if (i >= buildit->built_object_count &&
                           ((buildit->linked_buildit != NULL && data->was_drawn != 0) ||
                            (buildit->linked_buildit == NULL && NuSpecialGetOnScreenFn(&piece->special) != 0))) {
                    if (qrand() * 1.5259021893143654e-05 < amount) {
                        data->wobble_time = 0.2f;
                        data->wobble_axis = (u8)(qrand() / 0x2aab);
                    }
                }
                if (data->wobble_time > 0.0f) {
                    progress = (f64)data->wobble_time / (f64)0.2f;
                    i32 angle = (i32)(NuSinApprox((i32)((1.0f - progress) * 65536.0)) * 3640.0);
                    if (data->wobble_axis & 1) {
                        angle = -angle;
                    }
                    if (data->wobble_axis == 0 || data->wobble_axis == 1) {
                        NuMtxGetXAxis(&matrix, &axis);
                        NuMtxPreRotateX(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    } else if (data->wobble_axis == 2 || data->wobble_axis == 3) {
                        NuMtxGetYAxis(&matrix, &axis);
                        NuMtxPreRotateY(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    } else {
                        NuMtxGetZAxis(&matrix, &axis);
                        NuMtxPreRotateZ(&matrix, (i32)(angle * FUN_0060ec30(&axis)));
                    }
                    matrix.m31 += NuSinApprox((i32)(progress * 32768.0)) * GIZBUILDITWOBBLEJUMPHEIGHT * buildit->interaction_radius;
                }
                if (buildit->linked_buildit != NULL) {
                    data->draw_mtx = matrix;
                } else {
                    NuSpecialSetDrawMtx(&piece->special, &matrix);
                    NuSpecialUpdate(&piece->special);
                }
            }
        }
    }
}

void Unk_InlineUser_00611580(void *world_ptr, void *sys_ptr, f32 dt) {
    GizBuildIts_LateUpdate(world_ptr, sys_ptr, dt);
}

i32 buildit_gizmotype_id = -1;

extern "C" ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id) {
    static char *name = "GizBuildit";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.fns.options = sizeof(BUILDIT_RESET_PROGRESS);
    addtype.fns.get_max_gizmos_fn = GizBuildIts_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = (void *)GizBuildIts_AddGizmos;
    addtype.fns.early_update_fn = GizBuildIts_EarlyUpdate;
    addtype.fns.late_update_fn = GizBuildIts_LateUpdate;
    addtype.fns.draw_fn = GizBuildIts_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = GizmoBuildit_GetGizmoName;
    addtype.fns.get_output_fn = GizmoBuildit_GetOutput;
    addtype.fns.get_output_name_fn = GizmoBuildit_GetOutputName;
    addtype.fns.get_num_outputs_fn = (void *)GizmoBuildit_GetNumOutputs;
    addtype.fns.activate_fn = GizmoBuildit_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = GizmoBuildit_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = (void *)GizmoBuildit_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = GizBuildIts_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizBuildIts_ClearProgress;
    addtype.fns.store_progress_fn = GizBuildIts_StoreProgress;
    addtype.fns.reset_fn = GizBuildIts_Reset;
    addtype.fns.reserve_buffer_space_fn = GizBuildIts_ReserveBufferSpace;
    addtype.fns.load_fn = GizBuildIts_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = GizBuildIts_PostLoad;
    addtype.fns.add_level_sfx_fn = NULL;
    buildit_gizmotype_id = type_id;
    return &addtype;
}

struct Unk006098d0Obj;
struct GIZBUILDIT_s;
struct NetCharView;
struct Unk0062bf50;
extern i16 g_unk00934a34;
extern "C" i32 ShadowMode;
extern i32 (*g_unk00ad10ac)(GIZBUILDIT *buildit, GameObject_s *player);
i32 NetCharMatches(NetCharView *p, i32 v);
i32 IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_00609ef0(GameObject_s *obj, i32 item, i32 flag);
GIZBUILDIT_s *FUN_006098d0(Unk006098d0Obj *obj);

// from lb1 gameapi/unk_005caa20.cpp
void BuildIt_MoveCode(GameObject_s *player) {
    GIZBUILDIT *buildit;
    f32 timer;
    if (g_unk00933c44 == -1) {
        return;
    }
    if (player->p54->model_flags & 0x2010) {
        return;
    }
    if (player->b9db == g_unk00933c44) {
        if (BoltSys->stop_targeting != NULL) {
            BoltSys->stop_targeting((GAMEOBJECT *)player, &player->v80);
        }
        if (player->techno == NULL) {
            return;
        }
        GizBuildIt_SetHeadTarget((GIZBUILDIT *)player->techno, (GAMEOBJECT *)player);
        if ((((GIZBUILDIT *)player->techno)->state_flags & 0x80) && ShadowMode == 0) {
            player->b9db = -1;
            ((GIZBUILDIT *)player->techno)->builders_active = 1;
            ((GIZBUILDIT *)player->techno)->availability.flag_04 = 1;
        }
        if (player->p50->animations[player->s9d0] != NULL && AnimPlaying((ANIMPACKET *)player->anim_packet, player->s9d0, 1, 0) == NULL) {
            return;
        }
        buildit = (GIZBUILDIT *)player->techno;
        if (buildit->build_state == 0 && (player->p112c->buttons_held & GAMEPAD_SPECIAL) && player->f98c < (f64)0.2f) {
            player->f98c = 0.2f;
        } else {
            timer = player->f98c - FRAMETIME;
            player->f98c = timer;
            if (timer <= 0.0f) {
                player->b9db = -1;
            }
        }
        if (player->b9db != -1) {
            buildit->builders_active = 1;
            ((GIZBUILDIT *)player->techno)->availability.flag_04 = 1;
        }
        return;
    }
    if (g_unk00934a34 == -1 || player->p50->animations[g_unk00934a34] == NULL) {
        return;
    }
    if (AnimPlaying((ANIMPACKET *)player->anim_packet, g_unk00934a34, 1, 1) != NULL) {
        return;
    }
    if (player->b24d == 0) {
        return;
    }
    if (ObjLandReady((GAMEOBJECT *)player) == 0 && NetCharMatches((NetCharView *)player, g_unk00933c44) == 0) {
        return;
    }
    if (IsUnk0062bf50Clear((Unk0062bf50 *)player, 0x1a)) {
        buildit = FUN_0060eca0(WORLD, player, 1, ShadowMode);
        if (buildit != NULL) {
            FUN_00609ef0(player, (i32)buildit, 0x1a);
        }
    }
    buildit = NULL;
    if (player->glow_object != NULL && player->glow_kind == 0x1a) {
        buildit = (GIZBUILDIT *)FUN_006098d0((Unk006098d0Obj *)player);
    }
    if (NetCharMatches((NetCharView *)player, g_unk00933c44) != 0) {
        timer = player->f98c - FRAMETIME;
        player->f98c = timer;
        if (timer <= 0.0f) {
            player->b9db = -1;
            player->p9b0 = NULL;
        }
    }
    if (buildit == NULL || buildit->anim_object_count == 0 || !(player->b1fc & 0x80)) {
        return;
    }
    if (player->b24d != 0 && (buildit->state_flags & 4)) {
        GizBuildItPushAwayFromStart((GAMEOBJECT *)player, buildit);
    }
    GizBuildIt_SetHeadTarget(buildit, (GAMEOBJECT *)player);
    buildit->availability.flag_04 = 1;
    if ((player->p112c->buttons_pressed & GAMEPAD_SPECIAL) ||
        (NetCharMatches((NetCharView *)player, g_unk00933c44) != 0 && (player->p112c->buttons_held & GAMEPAD_SPECIAL))) {
        if (g_unk00ad10ac != NULL && g_unk00ad10ac(buildit, player) == 0) {
            return;
        }
        player->b9db = (i8)g_unk00933c44;
        player->s9d0 = g_unk00934a34;
        player->f98c = 0.4f;
        player->flags130c &= ~0x4000;
        player->techno = (TECHNO_s *)buildit;
        player->b9da = 0;
        GizBuildIt_SetStepTime(buildit, (GAMEOBJECT *)player);
        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        Hint_SetComplete(g_unk00936954);
    }
    if ((player->b1fc & 0x80) && player->b24d != 0) {
        GizBuildItPushAwayFromEnd((GAMEOBJECT *)player);
    }
}

void Unk_00612890(void) {
}
