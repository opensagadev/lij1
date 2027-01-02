// legogame/move.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/actions/character/tagging.h"
#include "legoapi/actions/combat/fighting.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/transport/ledge.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/thermaldetonators.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/fx/explosions.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/screens/arcade.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/tightrope.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/rtl.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
#include "legoapi/actions/character/snake.h"
#include "legoapi/actions/combat/whip.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00918108 = 25.0f;
f32 g_unk0091810c = 3.0f;
f32 g_unk00918110 = 0.4f;
f32 g_unk00918114 = 1.5f;
f32 g_unk00918118 = 2.0f;
i32 g_unk0091811c = 1;
f32 g_unk00918120 = 1.3f;
f32 g_unk00918124 = 0.7f;
f32 g_unk00918128 = 1.0f;
f32 g_unk0091812c = 1.5f;
f32 g_00918130 = 0.95f;
f32 g_unk009187bc = 0.6f;
i32 g_unk009187c0 = 45;
i32 g_unk009187c4 = 10;
f32 g_unk009187c8 = 40.0f;
i16 g_009187cc = 180;
i32 g_009187d0 = 200;

static f32 MoveFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

i16 id_DODGEM = -1;
i16 id_JAWA = -1;
i16 id_STAP = -1;
i16 id_STAP2 = -1;
i16 id_ZAMSSPEEDER = -1;
u8 TractorBeamEnabled = 0;

struct GameObject_s;
struct AREADATA_s;
extern i32 VehicleArea;
extern AREADATA_s *g_unk009c3c1c;

// from lb1 legogame/move_unk.cpp
static i32 FUN_004b8080(GameObject_s *object) {
    nuvec_s direction;
    f32 delta;
    f32 threshold;
    f32 delta_x;
    f32 delta_z;
    if (VehicleArea != 0 || (UAT(object, 0x1fc, u8) & 0x80) == 0) {
        return 0;
    }
    if (UAT(object, 0x9c5, u8) == 0 && UAT(object, 0x980, f32) < UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x6c, f32) * 0.5) {
        return 0;
    }
    if (!(UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) && UAT(object, 0x68, f32) == 0.0f && UAT(object, 0x70, f32) == 0.0f) {
        return 0;
    }
    if ((UAT(object, 0x24d, u8) & 2) != 0 || UAT(object, 0x151c, u8) == 0) {
        return 0;
    }
    if (!(UAT(object, 0x8b8, f32) > NuSinApprox(0x8000)) || !(UAT(object, 0x8b8, f32) < NuSinApprox(0x6000))) {
        return 0;
    }
    delta = UAT(object, 0x17c, f32) - UAT(object, 0x21c, f32);
    threshold = UAT(object, 0x1e0, f32) / (f64)0.21f;
    if (!(delta > threshold * (f64)0.035f)) {
        return 0;
    }
    if (UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) {
        NuVecRotateY(&direction, &v001, UAT(object, 0x5a, u16));
    } else {
        direction.x = UAT(object, 0x68, f32);
        direction.y = 0.0f;
        direction.z = UAT(object, 0x70, f32);
        NuVecNorm(&direction, &direction);
    }
    delta_x = UAT(object, 0x8b0, f32) - UAT(object, 0x64, f32);
    delta_z = UAT(object, 0x8a8, f32) - UAT(object, 0x5c, f32);
    return delta_x * direction.z + delta_z * direction.x > 0.0;
}

// from lb1 legogame/move_unk.cpp
i32 FUN_004b8270(GameObject_s *object) {
    if (UAT(object, 0x9c5, u8) == 0x42) {
        return 1;
    }
    if (UAT(object, 0x9c5, u8) == 0x1c) {
        GameObject_s *holder = UAT(object, 0x994, GameObject_s *);
        if (holder != NULL && (UAT(holder, 0x1288, u32) & 0x100) != 0) {
            return 1;
        }
    }
    return UAT(object, 0x9c5, u8) == 0x71;
}

// from lb1 legogame/move_unk.cpp
static i32 IsAFallAnim(i32 animation) {
    if (animation == ACTION_FALL) {
        return 1;
    }
    if (animation == ACTION_FALL2) {
        return 1;
    }
    if (animation == ACTION_FALL3) {
        return 1;
    }
    if (animation == ACTION_FALL4) {
        return 1;
    }
    return animation == ACTION_EXTRA_FALL;
}

i32 Unk_InlineUser_004b82c0(i32 animation) {
    return IsAFallAnim(animation);
}

f32 FUN_004b82f0(GameObject_s *object) {
    f32 t;
    if (UAT(object, 0x9c5, u8) == 0x2a) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        t = 1.0f - NuSinApprox(0x4000 - (i32)(t * -65536.0));
        t *= 0.5;
        return t * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32) * 0.5;
    }
    if (UAT(object, 0x9c5, u8) == 0x36) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        t = 1.0f - NuSinApprox(0x4000 - (i32)(t * -65536.0));
        t *= 0.5;
        return t * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32);
    }
    if (UAT(object, 0x9c5, u8) == 0x3a && UAT(object, 0x1fc, u8) & 0x80 && g_unk009c3c1c != 0 &&
        UAT(WORLD, 0x130, AREADATA_s *) == g_unk009c3c1c) {
        t = 1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32);
        return NuSinApprox((i32)(t * 32768.0)) * UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0xc4, f32);
    }
    return 0.0f;
}

f32 GetHoverPosY(GAMEOBJECT *object) {
    f32 offset;
    f32 height;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0 &&
        (WorldInfo_CurrentlyActive()->current_level->flags & LEVEL_IN_SPACE) == 0) {
        offset = VehicleTurnOrLoopOffset(object);
        if (object->ground_layer != 7 && object->ground_layer != 0x10) {
            height = object->floor_height;
            if (height != GameObjectNearFloorNoFloorHeight) {
                if (object->water_height != GameObjectNearFloorNoFloorHeight && object->water_height > height) {
                    height = object->water_height;
                }
                if (WORLD->current_level->hover_height != 0.0f) {
                    return height + WORLD->current_level->hover_height + offset;
                }
                return height + object->character_data->game_character->hover_height + offset;
            }
            return LevelConfigFarDistance;
        }
        return object->water_height + offset;
    }
    return LevelConfigFarDistance;
}

struct GameObject_s;
extern f32 g_unk0082c094;
extern f32 g_unk00ac9440;
extern i16 g_unk00934b74;
extern i16 g_unk009349c0;
extern i32 g_unk00933c18;
extern f32 g_unk00ac9444;

// from lb1 batman/move_unk.cpp
void FUN_004b89d0(GameObject_s *object, i32 reset) {
    nuvec_s delta;
    f32 speed = 0.4f;
    nuvec_s target = v000;
    char *suit = UAT(object, 0x112c, char *);
    if (suit != NULL && UAT(object, 0x9c5, u8) != 0x4e && UAT(object, 0x9c5, u8) != 0x5b && UAT(object, 0x9c5, u8) != 0x55) {
        if (UAT(suit, 0xc, u32) & 0x10) {
            target.y = 0.0076f;
        } else if (UAT(suit, 0xc, u32) & 0x40) {
            target.y = g_unk00ac9440;
            speed = 1.5f;
        }
    }
    if (UAT(object, 0x9c5, u8) == 0x44 && (g_unk00934b74 == -1 || UAT(object, 0x9ba, i16) != g_unk00934b74) &&
        (g_unk009349c0 == -1 || UAT(object, 0x9ba, i16) != g_unk009349c0)) {
        target = UAT(object, 0x964, nuvec_s);
    } else if (UAT(object, 0x9c5, u8) == 0x43 && UAT(object, 0x9c6, u8) == 5) {
        target = UAT(object, 0x964, nuvec_s);
    } else if (UAT(object, 0x9c5, i8) == g_unk00933c18 && suit != NULL && (UAT(suit, 0xc, u8) & 0x40) && UAT(object, 0x9c6, u8) == 5) {
        target.y = g_unk00ac9444;
        speed = 1.5f;
    }
    if (reset != 0) {
        UAT(object, 0x1314, nuvec_s) = target;
        return;
    }
    if (UAT(object, 0x1314, nuvec_s).x == target.x && UAT(object, 0x1314, nuvec_s).y == target.y &&
        UAT(object, 0x1314, nuvec_s).z == target.z) {
        return;
    }
    f32 distance = NuVecDist(&target, &UAT(object, 0x1314, nuvec_s), &delta);
    f32 step = FRAMETIME * speed;
    if (step >= distance) {
        UAT(object, 0x1314, nuvec_s) = target;
        return;
    }
    NuVecNorm(&delta, &delta);
    NuVecScale(&delta, &delta, step);
    NuVecAdd(&UAT(object, 0x1314, nuvec_s), &UAT(object, 0x1314, nuvec_s), &delta);
}

struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);
void GameObjectNearFloor(GameObject_s *o, f32 range, f32 *distance);
extern i32 g_unk00909b20;
extern u32 g_unk0093312c;
f32 FUN_004b8490(GameObject_s *object);

struct MoveFlags128c {
    u32 low : 23;
    u32 airborne : 1;
    u32 high : 8;
};

// from lb1 batman/move_unk.cpp
void FUN_004b8c70(GameObject_s *go) {
    GameObject_s *o = go;
    UAT(o, 0x1288, u32) &= 0xf07fffef;
    UAT(o, 0x128c, u32) &= 0xfefebf1f;
    UAT(o, 0x1378, u32) &= 0xdfffffff;
    UAT(o, 0x12a4, i8) = -1;
    UAT(o, 0x12a5, i8) = -1;
    UAT(o, 0x12a6, i8) = -1;
    UAT(o, 0x12a2, u8) = 0;
    UAT(o, 0x12a3, i8) = -1;
    FUN_004b89d0(go, 0);
    if ((UAT(o, 0x1378, u8) & 0x10) == 0) {
        return;
    }
    UAT(o, 0x1288, u32) &= 0xffefffff;
    UAT(o, 0x10cc, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x10d0, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x10d4, f32) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
    UAT(o, 0x1288, u32) &= 0xfffffffb;
    UAT(o, 0x1174, void *) = NULL;
    UAT(o, 0x116c, void *) = NULL;
    UAT(o, 0x1170, void *) = NULL;
    UAT(o, 0x1120, void *) = NULL;
    if (UAT(o, 0x9c5, u8) != 0xa) {
        UAT(o, 0x1288, u32) &= 0xfffff7ff;
    }
    UAT(o, 0x1288, u32) &= 0xfff7dfff;
    UAT(o, 0x11e4, f32) = 0.0f;
    UAT(o, 0x129a, u8) = 1;
    UAT(o, 0xb50, void *) = NULL;
    UAT(o, 0x12ad, i8) = -1;
    UAT(o, 0x12ac, i8) = -1;
    UAT(o, 0x12ab, i8) = -1;
    UAT(o, 0x12aa, i8) = -1;
    UAT(o, 0x4a, i16) = -1;
    if ((UAT(UAT(o, 0x54, char *), 4, u32) & 0x8040) == 0) {
        UAT(o, 0x1298, u8) = 0;
    }
    UAT(o, 0x128c, u32) &= 0xfffffffe;
    if (UAT(o, 0x1264, i32) != -1) {
        rtlDynamicEnable(UAT(o, 0x1264, i32), 0);
    }
    UAT(o, 0x128c, u32) &= 0xfffff6ff;
    UAT(o, 0x1521, u8) = 0;
    UAT(o, 0x128c, MoveFlags128c).airborne = UAT(o, 0x1240, f32) > 0.0f;
    if (UAT(o, 0x9c5, u8) == 0x33) {
        UAT(o, 0x118c, f32) = 0.0f;
    } else if (UAT(o, 0x24d, u8) != 0) {
        UAT(o, 0x118c, f32) = 0.2f;
    } else if (UAT(o, 0x118c, f32) > 0.0f) {
        UAT(o, 0x118c, f32) -= FRAMETIME;
    }
    if ((UAT(o, 0x1fc, u8) & 0x80) != 0 && FUN_004b8080(o) != 0) {
        UAT(o, 0x14d4, f32) = 0.1f;
    } else if (UAT(o, 0x14d4, f32) > 0.0f) {
        UAT(o, 0x14d4, f32) -= FRAMETIME;
    }
    GameObjectNearFloor(go, 1.0f, &UAT(o, 0x11f0, f32));
    UAT(o, 0x1208, f32) = FUN_004b8490(o);
    if (UAT(UAT(UAT(o, 0x54, char *), 0x24, char *), 0x1a1, i8) != -1) {
        if (UAT(o, 0x24c, i8) != -1 && Cheat_IsOn((i32)&g_unk00909b20)) {
            UAT(o, 0x12a9, u8) = 0;
        } else if (UAT(o, 0x24c, i8) != -1 && FUN_00422bb0((Unk426f80Obj *)go)) {
            UAT(o, 0x12a9, u8) = 3;
        } else {
            UAT(o, 0x12a9, i8) = UAT(UAT(UAT(o, 0x54, char *), 0x24, char *), 0x1a1, i8);
        }
    } else {
        UAT(o, 0x12a9, i8) = -1;
    }
    if ((UAT(UAT(o, 0x1114, char *), 4, u32) & g_unk0093312c) != 0) {
        UAT(o, 0x1234, f32) += FRAMETIME;
        UAT(o, 0x128c, u32) &= 0xfffd7fff;
    } else {
        if (UAT(o, 0x1234, f32) > 0.0f && UAT(o, 0x1234, f32) < 0.25f) {
            UAT(o, 0x128c, u32) |= 0x100;
        }
        UAT(o, 0x128c, u32) &= 0xfffd7fff;
        UAT(o, 0x1234, f32) = 0.0f;
    }
}

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x4a - 0xc];
    i16 overlay_animation;
    u8 pad4c[0x50 - 0x4c];
    struct CHARACTERMODEL_s *p50;
    struct characterdata_s *p54;
    u8 pad58[0x5a - 0x58];
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x1dc - 0x8c];
    f32 radius;
    u8 pad1e0[0x1f8 - 0x1e0];
    u8 b1f8;
    u8 pad1f9[0x1fc - 0x1f9];
    u32 flags1fc;
    u8 pad200[0x244 - 0x200];
    u16 pitch_angle;
    u16 movement_angle;
    u16 roll_angle;
    u8 pad24a[0x24c - 0x24a];
    char b24c;
    i8 ground_flags;
    u8 pad24e[0x257 - 0x24e];
    char b257;
    u8 b258;
    u8 pad259[0x870 - 0x259];
    u8 sock_position[0x38];
    u8 pad8a8[0x958 - 0x8a8];
    nuvec_s launch_origin;
    nuvec_s v964;
    u8 pad970[0x97c - 0x970];
    f32 f97c;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    struct GameObject_s *force_target;
    u8 pad998[0x9ba - 0x998];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context;
    u8 b9c6;
    u8 pad9c7[0x9cb - 0x9c7];
    i8 hit_variant;
    u8 b9cc;
    u8 pad9cd[0xb50 - 0x9cd];
    void *glow_pending;
    u8 padb54[0xb80 - 0xb54];
    numtx_s locator_matrices[20];
    u8 pad1080[0x10cc - 0x1080];
    nuvec_s weapon_shake;
    u8 pad10d8[0x1114 - 0x10d8];
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x1120 - 0x1118];
    struct PART_s *incoming_part;
    u8 pad1124[0x112c - 0x1124];
    struct SUIT_s *p112c;
    u8 pad1130[0x1140 - 0x1130];
    struct GameObject_s *p1140;
    u8 pad1144[0x116c - 0x1144];
    struct GameObject_s *incoming_melee;
    struct GameObject_s *incoming_special;
    struct bolt_s *incoming_bolt;
    u8 pad1178[0x118c - 0x1178];
    f32 ground_contact_grace_timer;
    u8 pad1190[0x11b0 - 0x1190];
    f32 delayed_turn_timer;
    u8 pad11b4[0x11e4 - 0x11b4];
    f32 terrain_origin_floor_offset;
    u8 pad11e8[0x11f0 - 0x11e8];
    f32 nearby_floor_distance;
    u8 pad11f4[0x1208 - 0x11f4];
    f32 f1208;
    u8 pad120c[0x1234 - 0x120c];
    f32 f1234;
    u8 pad1238[0x1240 - 0x1238];
    f32 f1240;
    u8 pad1244[0x1258 - 0x1244];
    nuvec_s reset_velocity;
    i32 dynamic_light_id;
    u8 pad1268[0x1282 - 0x1268];
    i16 secondary_lean_angle;
    u8 pad1284[0x1288 - 0x1284];
    u32 flags1288;
    u32 flags128c;
    u8 pad1290[0x1298 - 0x1290];
    u8 jump_variant_state;
    u8 pad1299[0x129a - 0x1299];
    u8 sabre_flags;
    u8 pad129b[0x12a1 - 0x129b];
    u8 in_narrow_socket;
    u8 batarang_mode;
    u8 attack_locator;
    u8 b12a4;
    u8 b12a5;
    u8 slam_effect;
    u8 pad12a7[0x12aa - 0x12a7];
    i8 blade_states[4];
    u8 pad12ae[0x12e4 - 0x12ae];
    SPLINEPOS_s movement_spline_position;
    u8 pad1304[0x1314 - 0x1304];
    nuvec_s render_offset;
    u8 pad1320[0x1378 - 0x1320];
    u32 flags1378;
    u8 pad137c[0x14c8 - 0x137c];
    f32 terrain_impact_speed;
    u8 pad14cc[0x14d4 - 0x14cc];
    f32 fall_acceleration_timer;
    u8 pad14d8[0x150c - 0x14d8];
    i16 character_id;
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count;
    u8 pad151d[0x151e - 0x151d];
    u8 b151e;
    u8 pad151f[0x1521 - 0x151f];
    u8 b1521;
    u8 pad1522[0x1598 - 0x1522];
    i16 idle_anim;
    u8 pad159a[0x15b0 - 0x159a];
};

struct JCreature {
    u8 pad0[0xe4];
    u32 e4; // 0xe4
};

struct JModelData {
    u32 pad0[26];
    void *anim68; // 0x68
    void *anim6c; // 0x6c
    void *anim70; // 0x70
    u32 pad74[36];
    void *anim104; // 0x104
    u32 pad108[7];
    void *anim124; // 0x124
};

struct JModel {
    u32 pad0[3];
    JModelData *model_data_b; // 0xc
    u32 pad10[1];
    void *poi[0x40]; // 0x14
};

struct JGameChar {
    u32 pad0[19];
    f32 idle_speed;   // 0x4c
    f32 tiptoe_speed; // 0xa8
    f32 walk_speed;   // 0xac
    f32 run_speed;    // 0xb0
    u32 padb4[2];
    f32 unknown_bc;    // 0xbc
    f32 jump_speed;    // 0xc0
    f32 jump_duration; // 0xc4
    u32 padc8[1];
    f32 second_jump_speed; // 0xcc
    u32 padd0[2];
    f32 velocity_seek_rate; // 0xd8
    u32 paddc[11];
    f32 turn_rate;            // 0x108
    f32 high_speed_turn_rate; // 0x10c
    f32 acceleration_time;    // 0x110
    f32 deceleration_time;    // 0x114
    u32 pad118[6];
    f32 lean_factor;        // 0x130
    f32 second_lean_factor; // 0x134
    u32 pad138[4];
    u32 flags_13c; // 0x13c
    u32 pad140[1];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    u32 flags_14c; // 0x14c
    u32 pad150[33];
    i8 streak_joints[0x20][2]; // 0x1f8
};

struct JCharData {
    u32 pad0[1];
    u32 model_flags; // 0x4
    u32 pad8[7];
    JGameChar *game_character; // 0x24
    u32 pad28[2];
    f32 collision_radius; // 0x30
    u32 pad34[2];
    f32 model_scale; // 0x3c
};
struct JObj;

struct JNearest {
    JObj *owner; // 0x0
};

struct JTube {
    u8 pad0[0x28];
    f32 angle; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 momentum_y; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags; // 0x44
};

struct JPad {
    u32 pad0[1];
    u32 buttons_held; // 0x4
    u32 pad8[8];
    f32 input_magnitude; // 0x28
    u32 pad2c[4];
    f32 waggle_magnitude; // 0x3c
    u32 pad40[5];
    nuvec_s *operator_data; // 0x54
};

struct JHeld {
    u32 pad0[5];
    u32 flags_14; // 0x14
};

struct JBolt {
    u32 pad0[1];
    void *owner; // 0x4
    u32 pad8[32];
    nuvec_s position; // 0x88
    u32 pad94[6];
    nuvec_s direction; // 0xac
};

// A round zone that turns or pulls a vehicle.
struct JPull {
    nuvec_s position; // 0x00
    f32 radius;       // 0x0c
    f32 pull_scale;   // 0x10
    f32 turn_rate;    // 0x14
    u16 angle;        // 0x18
    u8 flags;         // 0x1a, bit 0: pull, bit 1: turn
};

struct JObj {
    u32 pad0[1];
    JCreature *creature; // 0x4
    u32 anim_packet[1];  // 0x8
    u32 padc[17];
    JModel *character_model;   // 0x50
    JCharData *character_data; // 0x54
    u16 movement_facing_angle; // 0x58
    u16 facing_angle;          // 0x5a
    nuvec_s position;          // 0x5c
    f32 velocity_x;            // 0x68
    f32 velocity_y;            // 0x6c
    f32 velocity_z;            // 0x70
    u32 pad74[3];
    nuvec_s collision_position; // 0x80
    nuvec_s start_position;     // 0x8c
    nuvec_s initial_position;   // 0x98
    u32 pada4[54];
    f32 unknown_17c; // 0x17c
    u32 pad180[2];
    f32 collision_max_y; // 0x188
    u32 pad18c[20];
    f32 unknown_1dc; // 0x1dc
    f32 unknown_1e0; // 0x1e0
    u32 pad1e4[5];
    u32 flags_1f8;            // 0x1f8
    u32 flags_1fc;            // 0x1fc
    f32 movement_direction_x; // 0x200
    u32 pad204[1];
    f32 movement_direction_z; // 0x208
    u32 pad20c[4];
    f32 unknown_21c;  // 0x21c
    f32 water_height; // 0x220
    u32 pad224[8];
    u8 pad244[0x246 - 0x244];
    u16 movement_angle; // 0x246
    u32 pad248[1];
    u8 player_index; // 0x24c
    u8 b24d;         // 0x24d
    u8 pad24e[0x24f - 0x24e];
    u8 floor_surface; // 0x24f
    u8 pad250[0x253 - 0x250];
    u8 water_intersects; // 0x253
    u8 pad254[0x257 - 0x254];
    u8 dead;               // 0x257
    u8 origin_joint_ready; // 0x258
    u8 pad259[0x25c - 0x259];
    u32 pad25c[66];
    JNearest *nearest_opponent;  // 0x364
    f32 nearest_opponent_metric; // 0x368
    u32 pad36c[2];
    JNearest *ai_opponent; // 0x374
    u32 pad378[318];
    u8 pad870[0x871 - 0x870];
    i8 sock_index; // 0x871
    u8 pad872[0x874 - 0x872];
    u32 pad874[1];
    nuvec_s sock_midpoint; // 0x878
    u32 pad884[4];
    u16 sock_pitch;   // 0x894
    u16 sock_heading; // 0x896
    u8 pad898[0x89a - 0x898];
    u8 candidate_count; // 0x89a
    u8 pad89b[0x89c - 0x89b];
    u32 pad89c[3];
    f32 unknown_8a8; // 0x8a8
    u32 pad8ac[1];
    f32 unknown_8b0;      // 0x8b0
    f32 contact_normal_x; // 0x8b4
    f32 unknown_8b8;      // 0x8b8
    f32 contact_normal_z; // 0x8bc
    u32 pad8c0[38];
    nuvec_s ai_update_position; // 0x958
    u32 pad964[1];
    f32 f968; // 0x968
    u32 pad96c[3];
    f32 f978; // 0x978
    u8 gap97c[0x980 - 0x97c];
    f32 context_timer; // 0x980
    u32 pad990[2];
    f32 context_duration; // 0x98c
    u8 gap990[0x994 - 0x990];
    JObj *force_target; // 0x994
    u32 blowup_target;  // 0x998
    u32 b9b0;           // 0x99c
    u32 pad9b4[2];
    JTube *attached_tube; // 0x9a8
    u32 pad9c0[2];
    u8 gap9b4[0x9b6 - 0x9b4];
    u16 start_angle;       // 0x9b6
    u16 w9cc;              // 0x9b8
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9bf - 0x9bc];
    u8 turn_direction; // 0x9bf
    u8 gap9c0[0x9c1 - 0x9c0];
    u8 landing_followup; // 0x9c1
    u8 combo_stage;      // 0x9c2
    u8 context_phase;    // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 b9dd; // 0x9c7
    u8 b9df; // 0x9c8
    u8 b9e0; // 0x9c9
    u8 pad9ca[0x9cc - 0x9ca];
    u32 context_flags; // 0x9cc
    u32 pad9e8[96];
    u32 glow_pending; // 0xb50
    u32 padb6c[3];
    f32 glow_radius; // 0xb60
    u32 padb7c[1];
    u8 padb68[0xb6b - 0xb68];
    u8 glow_pending_kind; // 0xb6b
    u32 padb84[325];
    u8 vehicle_orientation[0x40]; // 0x1080
    f32 current_speed_mul;        // 0x10c0
    f32 current_speed_bias;       // 0x10c4
    u32 plb1x_ad1_0e0[19];
    JPad *pad; // 0x1114
    u32 pad1130[2];
    void *incoming_part; // 0x1120
    void *blocked_part;  // 0x1124
    u32 pad1140[1];
    struct JHeld *held; // 0x112c
    u32 pad1148[4];
    JObj *takeover_source; // 0x1140
    u8 pad1144[0x1168 - 0x1144];
    JObj *block_attacker;   // 0x1168
    JObj *incoming_melee;   // 0x116c
    JObj *incoming_special; // 0x1170
    JBolt *incoming_bolt;   // 0x1174
    void *blocked_bolt;     // 0x1178
    u32 plb1x_ad1_1b0[2];
    u32 p11b8; // 0x1184
    u32 plb1x_ad1_1bc[3];
    f32 f11c8; // 0x1194
    u32 pad1da4[6];
    f32 f11e4; // 0x11b0
    u32 pad11e8[27];
    f32 speed_boost;         // 0x1220
    f32 thrust_effect_scale; // 0x1224
    u32 plb1x_ad1_25c[3];
    f32 boundary_turn_timer; // 0x1234
    u8 gap1238[0x1274 - 0x1238];
    u16 current_input_angle;
    u8 pad1276[0x127a - 0x1276];
    u16 alternate_animation; // 0x127a
    u32 pad1300[1];
    u16 lean_angle_1304; // 0x1280
    i16 lean_angle_1306; // 0x1282
    u16 lean_angle_1308; // 0x1284
    u8 pad1286[0x1288 - 0x1286];
    u32 flags_130c;          // 0x1288
    u32 flags_1310;          // 0x128c
    u8 effect_noise[4];      // 0x1290
    u8 blocked_attack_stage; // 0x1294
    u8 block_latch;          // 0x1295
    u8 b131a;                // 0x1296
    u8 pad1297[0x1298 - 0x1297];
    u8 b131c; // 0x1298
    u8 pad1299[0x129c - 0x1299];
    u32 pad1320[1];
    u8 pad12a0[0x12a1 - 0x12a0];
    u8 in_narrow_socket; // 0x12a1
    u8 pad12a2[0x12a4 - 0x12a2];
    u8 b1328; // 0x12a4
    u8 b1329; // 0x12a5
    u8 pad12a6[0x12aa - 0x12a6];
    u16 lean_angle_132e; // 0x12aa
    u32 pad1330[4];
    f32 turn_seek; // 0x12bc
    u32 pad1344[42];
    f32 run_speed_override; // 0x1368
    u8 pad136c[0x1370 - 0x136c];
    u32 flags_140c; // 0x1370
    u32 flags_1410; // 0x1374
    u32 flags_1414; // 0x1378
    u32 flags_1418; // 0x137c
    u32 pad141c[1];
    u8 use_action; // 0x1384
    u8 pad1385[0x1388 - 0x1385];
    u32 pad1424[7];
    nuvec_s target_velocity; // 0x13a4
    u32 pad144c[68];
    f32 hover_height_override; // 0x14c0
    u8 pad14c4[0x14f8 - 0x14c4];
    u16 w159c; // 0x14f8
    u8 pad14fa[0x14fc - 0x14fa];
    u32 pad15a0[2];
    u8 pad1504[0x1506 - 0x1504];
    u16 previous_movement_angle; // 0x1506
    u32 plb1x_ad1_5ac[1];
    i16 id; // 0x150c
    u8 pad150e[0x1510 - 0x150e];
    u32 pad15b4[3];
    u8 pad151c[0x151e - 0x151c];
    u8 movement_mode; // 0x151e
    u8 pad151f[0x1520 - 0x151f];
    u32 pad15c4[14];
    JPull *pull; // 0x1558
    u32 pad1600[2];
    nuvec_s launch_origin; // 0x1564
    u32 pad1614[11];
    u16 jump_anim; // 0x159c
    u8 pad159e[0x15b0 - 0x159e];
};

struct Unk4c3920World {
    char pad0[0x12c];
    char *p12c;
    u8 *p130;
    char pad134[0x138 - 0x134];
    void *p138;
};

extern i32 g_unk00aca584;

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
    f32 low = a - b;
    if (low < b) {
        return b - low;
    }
    return 0.0f;
}

extern i32 g_unk009cb0c0;

struct Unk4b8c10Suit {
    u32 pad0[5];
    u32 flags; // 0x14
};

extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern i16 g_unk00934b74;
extern i16 g_unk009349c0;
void FUN_006302c0(char *obj, f32 *out);
extern i32 g_unk00960498;
extern f32 g_unk00ac74f8;

void FUN_004b8c10(GameObject_s *go, i32 reset);

struct Unk4b8eb0Bits {
    u32 low : 25;
    u32 airborne : 1;
    u32 high : 6;
};

struct JObj;

i32 FUN_004b8420(JObj *object);
f32 FUN_004b8490(GameObject_s *object);

typedef struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
} CHEAT_s;

extern CHEAT_s g_unk009099e8[53];

enum { CHEAT_DARKSIDE = 26 };
struct Unk426f80Obj;
i32 FUN_00422bb0(Unk426f80Obj *obj);
extern u32 g_unk0093312c;

f32 ForceTowardsMid(GAMEOBJECT *object) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    SOCK *sock;
    f32 inner;
    f32 outer;
    f32 amount;
    i32 planar;
    i32 index;
    f32 ratio;
    if (world->sock_sys == NULL) {
        return 0.0f;
    }
    index = object->sock_position.sock_index;
    if (index == -1) {
        return 0.0f;
    }
    sock = &world->sock_sys->socks[index];
    if ((u8)object->sock_position.candidate_count > 1) {
        return 0.0f;
    }
    inner = sock->mid_force_inner_radius;
    outer = sock->mid_force_outer_radius;
    amount = 0.0f;
    if (sock->flags & SOCK_FLAG_MID_FORCE_Y) {
        f32 dy;
        if (object->movement_mode == 4) {
            return 0.0f;
        }
        if (inner > 0.0f && outer > 0.0f) {
            dy = object->sock_position.midpoint.y - object->position.y;
            if (dy * dy >= inner * inner) {
                ratio = (MoveFabs(dy) - inner) / (outer - inner);
                object->target_velocity.y += (dy * object->character_data->game_character->run_speed) * ratio;
                amount = ratio;
            }
        }
    } else {
        planar = sock->flags & SOCK_FLAG_MID_FORCE_XZ;
        if (inner > 0.0f && outer > 0.0f) {
            NUVEC delta;
            f32 distance_squared;
            f32 inner_squared = inner * inner;
            if (planar != 0) {
                delta.x = object->sock_position.midpoint.x - object->position.x;
                delta.y = 0.0f;
                delta.z = object->sock_position.midpoint.z - object->position.z;
                distance_squared = delta.x * delta.x + delta.z * delta.z;
            } else {
                NuVecSub(&delta, &object->sock_position.midpoint, &object->position);
                distance_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            }
            if (distance_squared >= inner_squared) {
                f32 inverse;
                f32 speed;
                ratio = (NuFsqrt(distance_squared) - inner) / (outer - inner);
                if (ratio > 3.0f) {
                    ratio = 3.0f;
                }
                if (ratio >= 0.0f) {
                    if (planar == 0 && sock->vertical_scale != 1.0f) {
                        if (object->movement_mode == 4) {
                            NuVecInvMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecMtxRotate(&delta, &delta, &object->player.vehicle_orientation);
                        } else {
                            i32 pitch = RotDiff(0, object->sock_position.midpoint_pitch);
                            i32 yaw = RotDiff(0, object->sock_heading);
                            NuVecRotateY(&delta, &delta, -yaw);
                            NuVecRotateX(&delta, &delta, -pitch);
                            delta.y *= 1.0f / sock->vertical_scale;
                            NuVecRotateX(&delta, &delta, pitch);
                            NuVecRotateY(&delta, &delta, yaw);
                        }
                    }
                    inverse = 1.0f / NuFsqrt(distance_squared);
                    delta.x *= inverse;
                    if (planar == 0) {
                        delta.y *= inverse;
                    }
                    delta.z *= inverse;
                    speed = object->character_data->game_character->run_speed * ratio;
                    object->target_velocity.x += delta.x * speed;
                    if (planar == 0) {
                        object->target_velocity.y += delta.y * speed;
                    }
                    object->target_velocity.z += delta.z * speed;
                    amount = ratio;
                }
            }
            if (planar == 0) {
                goto done; // MATCH-EXCEPTION: leaves through the function's single return here, not its own
                           // epilogue
            }
        }
        if ((sock->flags & SOCK_FLAG_MID_FORCE_DOWN) != 0 && object->position.y >= object->sock_position.midpoint.y) {
            CHARACTERDATA *data = object->character_data;
            f32 ceiling = data->model_scale * data->collision_radius * 3.0 + object->sock_position.midpoint.y;
            if (object->position.y < ceiling) {
                ratio = (object->position.y - object->sock_position.midpoint.y) / (ceiling - object->sock_position.midpoint.y);
            } else {
                ratio = 1.0f;
            }
            object->target_velocity.y -= ratio * data->game_character->run_speed;
        }
    }
done:
    return amount;
}

void MoveInactiveVehicle(GAMEOBJECT *object, i32 mode, GAMEOBJECT **followed_object) {
    GAMEOBJECT *other;
    NUVEC position;
    f32 count;

    object->target_velocity.x = object->target_velocity.y = object->target_velocity.z = 0.0f;
    if (object == Player[0]) {
        other = Player[1];
        position = other->position;
    } else if (object == Player[1]) {
        other = Player[0];
        position = other->position;
    } else {
        position = v000;
        count = 0.0f;
        if (Player[0] != NULL) {
            NuVecAdd(&position, &position, &Player[0]->position);
            count += 1.0f;
        }
        if (Player[1] != NULL) {
            NuVecAdd(&position, &position, &Player[1]->position);
            count += 1.0f;
        }
        if (count > 0.0f) {
            NuVecScale(&position, &position, 1.0f / count);
        }
        other = NULL;
    }
    SeekVec(&object->position, &object->position, &position, 10.0f);
    object->velocity = object->target_velocity;
    if (other != NULL) {
        object->facing_angle = object->movement_facing_angle = object->movement_angle = other->movement_angle;
    }
    if (followed_object != NULL) {
        *followed_object = other;
    }
    object->player.delayed_turn_timer = 0.0f;
    object->player.boundary_turn_timer = 0.0f;
}

extern "C" void KeepVehicleOnScreen(GAMEOBJECT *object, i32 sides, i32 top, i32 bottom) {
    f32 margin;
    f32 distance;
    object->flags_ef4 |= 0x10000000;
    if (GamePlayTimer.time_elapsed < 1.0f) {
        return;
    }
    margin = WORLD->area == DOGFIGHT_ADATA ? 0.5f : 1.0f;
    if (sides != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[1].point, &PlayPlane[1].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.x += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        } else {
            OnOrInsidePlane(&object->collision_position, &PlayPlane[2].point, &PlayPlane[2].normal, NULL, 0.0f, &distance);
            if (distance < margin) {
                object->target_velocity.x +=
                    ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
            }
        }
    }
    if (top != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[3].point, &PlayPlane[3].normal, NULL, 0.0f, &distance);
    } else {
        distance = 1000000000.0f;
    }
    if (distance != 1000000000.0 && distance < margin) {
        object->target_velocity.y += ((distance - margin) / margin * -2.0) * (-object->character_data->game_character->run_speed * 2.0f);
        return;
    }
    if (bottom != 0) {
        OnOrInsidePlane(&object->collision_position, &PlayPlane[4].point, &PlayPlane[4].normal, NULL, 0.0f, &distance);
        if (distance < margin) {
            object->target_velocity.y += ((distance - margin) / margin * -2.0) * (object->character_data->game_character->run_speed * 2.0f);
        }
    }
}

// from lb1 legogame/move_unk.cpp
static f32 MovementWalkingSpeedPC(JObj *object, f32 scale) {
    f32 speed = (object->character_data->game_character->run_speed * scale) / 3.0;
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->tiptoe_speed + object->character_data->game_character->walk_speed) * 0.5) {
        return speed;
    }
    if (object->pad->input_magnitude <=
        (object->character_data->game_character->walk_speed + object->character_data->game_character->run_speed) * 0.5) {
        speed += speed;
    } else {
        speed *= 3.0;
    }
    return speed;
}

struct AREADATA_s;
extern AREADATA_s *g_unk009c3b3c;
extern i16 g_unk0090887c;
extern i16 g_unk009088a4;
extern i16 g_unk00908950;
extern f32 g_unk009c46b8;
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
struct APIDEBRISSYS_s;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);

i16 FUN_004b7b00(f32 cosine);

static void FUN_004b9ac0(GameObject_s *object, i32 hurt) {
    i32 damage = 0;
    i32 hit = 0;
    if (UAT(object, 0x9c5, i8) != -1 && UAT(object, 0x9c5, i8) != 0x3a) {
        return;
    }
    if (GamePlayTimer.time_elapsed < 1.0f) {
        return;
    }
    i32 race = UAT(WORLD, 0x12c, AREADATA_s *) == g_unk009c3b3c;
    if (UAT(object, 0x24c, i8) == -1 || (UAT(object, 0x1fc, u8) & 0x80) == 0 || UAT(object, 0x151c, u8) == 0) {
        return;
    }
    nuvec_s *normal = &UAT(object, 0x8b4, nuvec_s);
    nuvec_s position = UAT(object, 0x8a8, nuvec_s);
    nuvec_s *point = &UAT(object, 0x8a8, nuvec_s);
    i32 trail;
    i32 burst;
    f32 height = qrand() * (UAT(object, 0x1e0, f32) / 65535.0);
    position.y = UAT(object, 0x8ac, f32) - UAT(object, 0x1e0, f32) * 0.5 + height;
    if (UAT(object, 0x150c, i16) == g_unk0090887c) {
        trail = 0x6f;
        burst = 0x68;
    } else if (UAT(object, 0x150c, i16) == g_unk009088a4 || UAT(object, 0x150c, i16) == g_unk00908950) {
        trail = 0x67;
        burst = 0x68;
    } else {
        trail = -1;
        burst = -1;
    }
    if (trail != -1) {
        if (UAT(object, 0x150c, i16) == g_unk0090887c) {
            qrand();
            qrand();
        }
        AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), trail * 20, i32), &position, 0x34, FRAMETIME, 0, 0,
                                          0);
    }
    if (normal->y <= 0.574f && normal->y >= -0.574f &&
        UAT(object, 0x22c, f32) > UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x4c, f32)) {
        nuvec_s wall;
        nuvec_s heading;
        NuVecNorm(&wall, normal);
        heading = UAT(object, 0x1258, nuvec_s);
        NuVecNorm(&heading, &heading);
        heading.x = -heading.x;
        heading.z = -heading.z;
        f32 cosine = wall.x * heading.x + wall.z * heading.z;
        i32 angle = FUN_004b7b00(cosine);
        if (race && angle < (g_unk009187c4 << 16) / 360 &&
            UAT(object, 0x22c, f32) > (UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x54, f32) +
                                       UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x50, f32)) *
                                          0.5) {
            hit = 1;
            damage = UAT(object, 0x1522, u8);
            NewBuzzFrames(UAT(UAT(object, 0x1114, char *), 0, nupad_s *), 2, 0);
        } else if (angle < (g_unk009187c0 << 16) / 360) {
            g_unk009c46b8 = (UAT(object, 0x1250, f32) - UAT(object, 0x1254, f32)) *
                            (1.0f / UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x58, f32));
            if (g_unk009c46b8 > g_unk009187bc) {
                damage = 1;
                hit = 1;
                NewBuzzFrames(UAT(UAT(object, 0x1114, char *), 0, nupad_s *), 1, 0);
            }
        }
        if (hurt && hit > 0) {
            ObjHitObj(NULL, object, damage, 0, 0, 1);
            if (burst != -1) {
                AddGameDebris(UAT(WORLD, 0x138, APIDEBRISSYS *), burst, point);
            }
        }
    }
}

void Unk_InlineUser_004b9ac0(GameObject_s *object, i32 hurt) {
    FUN_004b9ac0(object, hurt);
    FUN_004b9ac0(object, 1);
}

f32 Unk_InlineUser_004b9a20(JObj *object, f32 scale) {
    return MovementWalkingSpeedPC(object, scale);
}

f32 GetVehicleAreaRememberSpeed(void) {
    f32 speed = 0.0f;
    f32 count;
    GAMEOBJECT *first;
    GAMEOBJECT *second;
    if (VehicleArea != 0) {
        count = 0.0f;
        first = Player[0];
        if (first != NULL && (first->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += first->player.speed_boost;
            count += 1.0f;
        }
        second = Player[1];
        if (second != NULL && (second->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            speed += second->player.speed_boost;
            count += 1.0f;
        }
        if (count > 1.0f) {
            speed /= count;
        }
        if (speed < 0.25f) {
            speed = 0.25f;
        }
    }
    return speed;
}

i32 Unk_004ba1a0(void) {
    return 0;
}

void AveragePlayerCurrentSpeedMul(void) {
    i32 count = 0;
    avg_currentspeed_mul = 0.0f;
    if (Player[0] != NULL && (Player[0]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[0]->player.current_speed_mul + 0.0);
        count = 1;
    }
    if (Player[1] != NULL && (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        avg_currentspeed_mul = (f32)((f64)Player[1]->player.current_speed_mul + (f64)avg_currentspeed_mul);
        ++count;
    }
    if (count > 1) {
        avg_currentspeed_mul = (f32)((1.0 / (f64)count) * (f64)avg_currentspeed_mul);
    }
}

extern "C" f32 ForceAlongSock(GAMEOBJECT *object) {
    NUVEC force;
    f32 speed = 0.0f;
    if (object->sock_index != -1 && CurrentSpeed != 0.0f) {
        speed = CurrentSpeed * avg_currentspeed_mul;
        speed = (f32)((1.0 + object->player.current_speed_bias) * speed);
        force.x = force.y = 0.0f;
        force.z = speed;
        NuVecRotateX(&force, &force, object->sock_position.midpoint_pitch);
        NuVecRotateY(&force, &force, object->sock_heading);
        NuVecAdd(&object->target_velocity, &object->target_velocity, &force);
    }
    return speed;
}

struct GameObject_s;

struct Unk4bc530Obj {
    u8 pad0[0x68 - 0x0];
    nuvec_s v68;
    u8 pad74[0x246 - 0x74];
    u16 s246;
    u8 pad248[0x480 - 0x248];
    u32 f480;
    u8 pad484[0x871 - 0x484];
    i8 b871;
    u8 pad872[0x894 - 0x872];
    u16 s894;
    u16 s896;
    u8 pad898[0x10c0 - 0x898];
    f32 f10c0;
    u8 pad10c4[0x10c8 - 0x10c4];
    f32 f10c8;
    u8 pad10cc[0x1348 - 0x10cc];
    f32 f1348;
    u8 pad134c[0x1378 - 0x134c];
    u32 f1378;
    u8 pad137c[0x13a4 - 0x137c];
    nuvec_s pos;
};

struct Unk4bc530Ent {
    char pad0[0x70];
    f32 f70;
    char pad74[0x184 - 0x74];
};

struct Unk4bc530Tab {
    Unk4bc530Ent *ents;
};

struct Unk4bc530World {
    u8 pad0[0x299c - 0x0];
    Unk4bc530Tab *p299c;
};

// from lb1 legogame/move_unk.cpp
void CurrentStart(GameObject_s *o_, i32 a, i32 b) {
    Unk4bc530Obj *o = (Unk4bc530Obj *)o_;
    void *w = (void *)WorldInfo_CurrentlyActive();
    f32 zero = 0.0f;
    o->f10c8 = zero;
    i32 idx = o->b871;
    if (idx != -1) {
        Unk4bc530Tab *tab = ((Unk4bc530World *)w)->p299c;
        if (tab != 0) {
            if (tab->ents[idx].f70 != zero && a != 0) {
                nuvec_s v;
                o->f10c8 = tab->ents[o->b871].f70;
                v.y = zero;
                v.x = zero;
                v.z = (f32)((o->f1378 & 0x200000 ? (f64)o->f1348 : (f64)o->f10c0) * o->f10c8);
                if (b != 0) {
                    NuVecRotateX(&o->v68, &v, o->s894);
                    NuVecRotateY(&o->v68, &o->v68, o->s896);
                } else {
                    NuVecRotateY(&o->v68, &o->v68, o->s246);
                }
                o->f480 &= 0xfffbffff;
                o->pos = o->v68;
            }
        }
    }
}

i32 VehicleGunshipAngleADefault = 8;
i32 VehicleGunshipAngleAPlayer1 = 10;
i32 VehicleGunshipAngleAPlayer2 = 5;
i32 VehicleGunshipAngleBDefault = 3;
i32 VehicleGunshipAngleBPlayer1 = 4;

struct V3_004baf10 {
    u32 x, y, z;
};

struct EntryPos004baf10 {
    V3_004baf10 cur;
    V3_004baf10 prev;
    char pad[0xa84 - 0x18];
};

struct EntryList004baf10 {
    EntryPos004baf10 *entries;
    char pad0[2];
    i16 count;
};

i32 Unk_004ba480(void) {
    return 0;
}

i32 Unk_004ba490(void) {
    return 0;
}

i32 Unk_004ba4a0(void) {
    return 0;
}

i32 FUN_004ba4b0(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

i32 FUN_004ba4c0(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

i32 FUN_004ba880(GameObject_s *) {
    WorldInfo_CurrentlyActive();
    return 0;
}

struct Unk5e5a20Obj;
int FUN_005e5a20(Unk5e5a20Obj *o);
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;
extern i16 id_DRAGBOMBAIR;
i32 FUN_005de070(WORLDINFO_s *w, GameObject_s *o);

void FUN_004ba4d0(GameObject_s *go);

struct FUN_004ba890_sys {
    char *forces;
    i16 count;
    i16 pad6;
};

struct FUN_004ba890_ctx {
    u8 pad0[0x104 - 0x0];
    char buffer_ptr[4];
    char buf108[4];
    u8 pad10c[0x12c - 0x10c];
    char *info;
    u8 pad130[0x521c - 0x130];
    FUN_004ba890_sys *sys;
};

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// from lb1 gameapi/unk_006320d0.cpp
void FUN_004ba890(FUN_004ba890_ctx *w) {
    w->sys = 0;
    if ((u8)w->info[0x11b] > 0) {
        w->sys = (FUN_004ba890_sys *)GameBufferAlloc((variptr_u *)w->buffer_ptr, (variptr_u *)w->buf108, 8);
        w->sys->pad6 = 0;
        w->sys->count = (u8)w->info[0x11b];
        w->sys->forces = (char *)GameBufferAlloc((variptr_u *)w->buffer_ptr, (variptr_u *)w->buf108, w->sys->count * 0xa84);
        for (i32 i = 0; i < w->sys->count; i++) {
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
            *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
        }
    }
}

struct RailSys004ba9f0 {
    char *entries;
    u16 count;
    i16 used;
};
struct Rail004ba9f0World;

extern i16 g_unk00908a44;

// from lb1 gameapi/unk_006320d0.cpp
i32 RailSys_CreateRailCreature(RailSys004ba9f0 *sys, char *obj, i32 arg) {
    char name[32];
    Rail004ba9f0World *world = (Rail004ba9f0World *)WorldInfo_CurrentlyActive();
    if (sys != 0 && sys->count != 0 && obj != 0) {
        i32 i;
        char *e = 0;
        for (i = 0; i < (i16)sys->count; i++) {
            if (!(sys->entries[i * 0xa84 + 0xa80] & 1)) {
                e = sys->entries + i * 0xa84;
                if (i >= sys->used) {
                    sys->used = (i16)(i + 1);
                }
                break;
            }
        }
        if (e == 0) {
            return -1;
        }
        memset(e, 0, 0xa84);
        *(u32 *)(e + 0xa80) |= 1;
        *(i32 *)(e + 0xa64) = -1;
        *(i32 *)(e + 0xa68) = -1;
        *(i32 *)(e + 0xa6c) = -1;
        *(i32 *)(e + 0xa64) = (obj - (char *)Obj) / 0x15b0;
        *(i32 *)(e + 0xa68) = *(i16 *)(obj + 0x150c);
        if (arg != -1) {
            *(i32 *)(e + 0xa6c) = arg;
        }
        NewPlayerCharacter((GAMEOBJECT *)obj, g_unk00908a44, *(i16 *)(obj + 0x150c), 1);
        NuSPrintf(name, "rail_%d", i + 1);
        *(void **)(e + 0xa60) = edSpline_SplineFind((NUGSCN_s *)world, name);
        *(u8 *)(obj + 0x1523) = *((u8 *)GCDataList + g_unk00908a44 * 0x1cc + 0x17c);
        return i;
    }
    return -1;
}

struct Entry004babe0 {
    char pad0[0xa60];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    i32 flag : 1;
};

struct List004babe0 {
    Entry004babe0 *entries;
    char pad4[2];
    i16 count;
};

struct Entry004babe0_4babe0 {
    char pad0[0xa60];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    char pad70[0x10];
    i32 flag : 1;
};

struct List004babe0_4babe0 {
    Entry004babe0_4babe0 *entries;
    char pad4[2];
    i16 count;
};

// from lb1 gameapi/unk_006320d0.cpp
void Rail_Reset(List004babe0_4babe0 *list) {
    i32 i;
    if (list == 0) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        u32 cd[2];
        u32 a;
        u32 b;
        i8 flag;
        cd[0] = list->entries[i].c;
        cd[1] = list->entries[i].d;
        b = list->entries[i].b;
        a = list->entries[i].a;
        flag = list->entries[i].flag;
        memset(&list->entries[i], 0, sizeof(Entry004babe0_4babe0));
        list->entries[i].c = cd[0];
        list->entries[i].d = cd[1];
        list->entries[i].b = b;
        list->entries[i].a = a;
        list->entries[i].flag = flag;
    }
}

struct List004bad00 {
    char *entries;
    char pad4[2];
    i16 count;
};

struct Entry004bad00 {
    char pad0[0x18];
    char pk1[0x24];
    char pk2[0xa64 - 0x3c];
    i32 obj;
    i32 chr;
    char pad[0xa80 - 0xa6c];
    u32 flags;
};

struct Obj004bad00 {
    u8 gap0[0x1fc - 0x0];
    u32 flags;
    u8 gap200[0x257 - 0x200];
    u8 b257;
    u8 gap258[0x15b0 - 0x258];
};
extern struct TIMER_s g_unk00a90ca8;

struct CharSys004bad00 {
    char pad0[0x18];
    char *models;
    u16 *map;
};

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags; // 0x2
    u8 pad3[0x8 - 0x3];
    struct CHARACTERANIM_s **animation_configs;
    void **animations;
    u8 pad10[0x14 - 0x10];
    void *points_of_interest[20];
    u8 pad64[0x6c - 0x64];
};

struct MINIANIMPACKET_s {
    u8 pad0[0x18 - 0x0];
    u8 flags; // 0x18
    u8 pad19[0x24 - 0x19];
};

// from lb1 gameapi/unk_006320d0.cpp
void RailSys_Update(List004bad00 *list, f32 blend) {
    i32 i;
    if (list == 0) {
        return;
    }
    Entry004bad00 *e = (Entry004bad00 *)list->entries;
    for (i = 0; i < list->count; i++, e++) {
        if (e->flags & 1) {
            u32 flags = e->flags;
            Obj004bad00 *o;
            i32 oi = e->obj;
            if (oi != -1 && oi < HIGHGAMEOBJECT) {
                o = &((Obj004bad00 *)Obj)[oi];
            } else {
                o = 0;
            }
            if (g_unk00a90ca8.time_elapsed > 0.0f) {
                if (o && (o->flags & 0x1000)) {
                    if ((flags & 4) && o->b257) {
                        e->flags = flags & ~4;
                    } else {
                        i32 c = e->chr;
                        u16 m = ((CharSys004bad00 *)apicharsys)->map[c];
                        if (m != 0xffff) {
                            UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)(((CharSys004bad00 *)apicharsys)->models + (i16)m * 0x6c),
                                                 (MINIANIMPACKET *)e->pk1, FRAMETIME * 30.0, 1.0f, blend);
                            UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)(((CharSys004bad00 *)apicharsys)->models +
                                                                            (i16)((CharSys004bad00 *)apicharsys)->map[c] * 0x6c),
                                                 (MINIANIMPACKET *)e->pk2, FRAMETIME * 30.0, 1.0f, blend);
                        }
                    }
                } else {
                    e->flags = flags & ~1;
                }
            }
        }
    }
}

void Rail_ClearRailSpecials(EntryList004baf10 *list, i32 index) {
    if (list && index > 0 && index < list->count) {
        memset(&list->entries[index].prev, 0, sizeof(V3_004baf10));
        memset(&list->entries[index].cur, 0, sizeof(V3_004baf10));
    }
}

void Rail_SetRailSpecial(EntryList004baf10 *list, i32 index, u32 *pos) {
    if (list && index >= 0 && index <= list->count) {
        if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
            list->entries[index].prev = list->entries[index].cur;
            list->entries[index].cur = *(V3_004baf10 *)pos;
        }
    }
}

struct ListEntry004baf90 {
    char pad0[0xa80];
    u32 bit0 : 1;
    u32 bit1 : 1;
    char pad1[0xa84 - 0xa84 + 0];
};

struct List004baf90 {
    char *entries;
    char pad0[2];
    i16 count;
};

void Rail_SetJump(List004baf90 *list, i32 index, i32 on) {
    if (list && index >= 0 && index <= list->count) {
        ((ListEntry004baf90 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
    }
}

struct List006326a0 {
    char *entries;
    char pad0[2];
    i16 count;
};

struct Big004bafe0 {
    char pad0[0x15b0];
};

struct Entry004bafe0 {
    char pad0[0xa64];
    i32 key;
    char pad1[0xa84 - 0xa68];
};

// from lb1 gameapi/unk_006320d0.cpp
i32 Rail_GetRailId(List006326a0 *list, Big004bafe0 *e) {
    if (list != 0 && e != 0) {
        i32 key = e - ((Big004bafe0 *)Obj);
        i32 i = 0;
        i32 count = list->count;
        if (count > 0) {
            Entry004bafe0 *p = (Entry004bafe0 *)list->entries;
            do {
                if (p->key == key) {
                    return i;
                }
                i++;
                p++;
            } while (i < count);
        }
    }
    return -1;
}

struct Entry004bb050 {
    char pad0[0x18];
    char anim[2][0x24];
    char poi[2][0x500];
    char padA60[0xa68 - 0xa60];
    i32 object[2];
    char padA70[0xa84 - 0xa70];
};

struct List004bb050 {
    Entry004bb050 *entries;
    char pad4[2];
    i16 count;
};

i32 Rail_GetObjectId(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].object[side != 0];
    }
    return -1;
}

char *Rail_GetMiniAnim(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].anim[side != 0];
    }
    return 0;
}

char *Rail_GetPoiMtx(List004bb050 *list, i32 index, i32 side) {
    if (list && index >= 0 && index < list->count) {
        return list->entries[index].poi[side != 0];
    }
    return 0;
}

void ConstantRumble(GameObject_s *object, f32 strength, f32 phase);

struct RailSparkEntry {
    u8 pad0[0xa70];
    f32 lean; // 0xa70
    u8 pada74[0xa7c - 0xa74];
    f32 braking; // 0xa7c
    u32 flags;   // 0xa80
};

struct RailSparkList {
    RailSparkEntry *entries; // 0x00
};

void DrawRailSparks(List006326a0 *list, i32 index, char *obj) {
    i32 flags = 0;
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    if (list != NULL && index >= 0 && index <= list->count && obj != NULL) {
        if (((RailSparkList *)list)->entries[index].lean > 0.4f) {
            flags = 0xc;
        } else if (((RailSparkList *)list)->entries[index].lean < -0.4f) {
            flags = 3;
        }
        if (((RailSparkList *)list)->entries[index].braking > 4.0f) {
            flags |= 6;
        }
        if (flags & 1 && UAT(UAT(obj, 0x50, char *), 0x1c, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xc30, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 2 && UAT(UAT(obj, 0x50, char *), 0x20, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xc70, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 4 && UAT(UAT(obj, 0x50, char *), 0x24, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xcb0, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags & 8 && UAT(UAT(obj, 0x50, char *), 0x28, i32) != 0) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(world, 0x138, char *), 8, char *), 0x5b4, i32), &UAT(obj, 0xcf0, nuvec_s), 0x28,
                                              FRAMETIME, 0, 0, 0);
        }
        if (flags != 0) {
            ConstantRumble((GameObject_s *)obj, 0.25f, 0.0f);
            PlaySfxById(GetSfxId("sparks"), &UAT(obj, 0x5c, nuvec_s));
            PlaySfxById(GetSfxId("minecart_wheels_squeal"), &UAT(obj, 0x5c, nuvec_s));
        }
    }
}

struct DrawRailSparksWorld {
    char pad0[0x138];
    char *p138;
};

struct Rail00632800Ent {
    char pad[0xa7c];
    f32 f7c;
};

extern i32 g_unk00966644;

struct Unk632a00Rd {
    char pad[0x2c];
    f32 fa;
    f32 fb;
};

struct Unk632a00Ent {
    char pad[0xa70];
    f32 f;
    f32 g;
    f32 h;
    f32 i;
    u32 flags;
};

struct Unk632a00List {
    Unk632a00Ent *entries;
    char pad4[2];
    i16 count;
};

struct Big006326e0 {
    char pad0[0x1648];
};

void DrawRailSparks(List006326a0 *list, i32 index, char *obj);
i32 FUN_005c3fb0(WORLDINFO_s *a, GameObject_s *b);

// from lb1 gameapi/unk_006320d0.cpp
i32 MovePlayer_Rails(GameObject_s *object) {
    i32 idx = -1;
    nuhspecial_s *sp = 0;
    f32 fa = 0.0f;
    f32 fb;
    f32 step;
    char *world = (char *)WorldInfo_CurrentlyActive();
    Unk632a00Rd *rd = *(Unk632a00Rd **)((char *)object + 0x1114);
    Unk632a00List *sys = *(Unk632a00List **)(world + 0x521c);
    nuvec_s v1 = v001;
    if (sys != 0) {
        fa = rd->fa;
        fb = rd->fb;
        if (*(u32 *)(*(char **)(*(char **)((char *)object + 0x54) + 0x24) + 0xfc) & 0x200000) {
            idx = Rail_GetRailId((List006326a0 *)sys, (Big004bafe0 *)object);
            if (idx != -1) {
                nuvec_s v2 = v001;
                nuvec_s neg;
                sp = (nuhspecial_s *)&sys->entries[idx];
                if (*(u8 *)((char *)object + 0x1fc) & 0x80) {
                    f32 f_old = ((Unk632a00Ent *)sp)->f;
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, fa, FRAMETIME * g_unk00918108 * NuFabs(fa));
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 0.0f, g_unk0091810c * FRAMETIME);
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    if (f_old != 0.0f && sys->entries[idx].f < 0.0005f && sys->entries[idx].f > (-0.0005f)) {
                        PlaySfxById(GetSfxId("minecart_rail_clunk"), (nuvec_s *)((char *)object + 0x5c));
                        sys->entries[idx].f = 0.0f;
                    }
                    if (!(sys->entries[idx].flags & 2)) {
                        step = NuFabs(fb) * g_unk00918110;
                        sys->entries[idx].i = fb * -g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 4.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    }
                } else if (*(u8 *)((char *)object + 0x24c) != 0xff) {
                    nuvec_s d;
                    NuVecDist((nuvec_s *)((char *)object + 0x80), (nuvec_s *)((char *)Player[0] + 0x80), &d);
                    NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
                    step = g_unk00918108 * FRAMETIME;
                    sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 0.0f, step);
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    sys->entries[idx].i = 6.0f;
                    sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                    sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                    if (sys->entries[idx].h < 0.0f) {
                        sys->entries[idx].h = 0.0f;
                    }
                } else {
                    nuvec_s d;
                    NuVecDist((nuvec_s *)((char *)object + 0x80), (nuvec_s *)((char *)Player[0] + 0x80), &d);
                    NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
                    if (d.z < 0.0f) {
                        step = g_unk00918108 * FRAMETIME;
                        sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 1.0f, step);
                    } else {
                        step = g_unk00918108 * FRAMETIME;
                        sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, (-1.0f), step);
                    }
                    sys->entries[idx].f = SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
                    if (d.x < 0.0f) {
                        sys->entries[idx].i = g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 12.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    } else {
                        sys->entries[idx].i = -g_unk009187c8;
                        sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f, g_unk00918114 * FRAMETIME);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
                        sys->entries[idx].h = SeekValF(sys->entries[idx].h, 9.0f, g_unk00918114);
                        if (sys->entries[idx].h < 0.0f) {
                            sys->entries[idx].h = 0.0f;
                        }
                    }
                }
                if (!(sys->entries[idx].flags & 4) && (sys->entries[idx].flags & 2) && sys->entries[idx].h > 10.0f) {
                    sys->entries[idx].flags |= 4;
                }
                *(u32 *)((char *)object + 0x1fc) |= 0x20;
                *(u8 *)((char *)object + 0x151e) = 5;
                if (NuSpecialExistsFn(sp)) {
                    f32 x;
                    nuinstanim_s *ia = (nuinstanim_s *)NuSpecialGetInstAnim((nuhspecial_s *)&sys->entries[idx]);
                    if (ia != 0) {
                        x = *(f32 *)((char *)ia + 0x4c) - sys->entries[idx].h;
                        if (x < 1.0f) {
                            if (NuSpecialExistsFn((nuhspecial_s *)((char *)&sys->entries[idx] + 0xc))) {
                                sp = (nuhspecial_s *)((char *)&sys->entries[idx] + 0xc);
                                x = (f32)(NuSpecialGetAnimEndFrame(sp) + (x - 2.0));
                            } else {
                                x = 1.0f;
                            }
                        }
                    } else {
                        x = 1.0f;
                    }
                    if (NuSpecialGetVisibilityFn(sp)) {
                        f32 y0 = *(f32 *)((char *)object + 0x10b4);
                        EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1080), 1);
                        NuMtxPreRotateY((numtx_s *)((char *)object + 0x1080), 0x8000);
                        *(nuvec_s *)((char *)object + 0x1c0) = *(nuvec_s *)((char *)object + 0x10b0);
                        if (sys->entries[idx].flags & 4) {
                            *(f32 *)((char *)object + 0x10b4) = *(f32 *)((char *)object + 0x6c) * FRAMETIME + y0;
                        }
                    } else {
                        EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1080), 1);
                        NuMtxPreRotateY((numtx_s *)((char *)object + 0x1080), 0x8000);
                    }
                    nuvec_s *position = (nuvec_s *)((char *)object + 0x10b0);
                    numtx_s mtx = *(numtx_s *)((char *)object + 0x1080);
                    NuVecDist(position, (nuvec_s *)((char *)object + 0x5c), (nuvec_s *)((char *)object + 0x13a4));
                    NuVecScale((nuvec_s *)((char *)object + 0x13a4), (nuvec_s *)((char *)object + 0x13a4), 1.0f / FRAMETIME);
                    *(nuvec_s *)((char *)object + 0x8c) = *position;
                    *(nuvec_s *)((char *)object + 0x5c) = *position;
                    *(nuvec_s *)((char *)object + 0x1b4) = *position;
                    NuVecRotateY(&v1, &v1, *(u16 *)((char *)object + 0x246) + 0x4000);
                    NuVecScale(&v1, &v1, (f32)(sys->entries[idx].f * 0.3330000042915344));
                    NuVecAdd((nuvec_s *)((char *)object + 0x5c), (nuvec_s *)((char *)object + 0x5c), &v1);
                    NuVecNeg(&neg, position);
                    NuMtxPreTranslate(&mtx, &neg);
                    NuVecMtxRotate(&v2, &v2, &mtx);
                    {
                        i32 ang = NuAtan2D(v2.x, v2.z);
                        *(u16 *)((char *)object + 0x246) = (u16)ang;
                        *(u16 *)((char *)object + 0x5a) = (u16)ang;
                        *(u16 *)((char *)object + 0x58) = (u16)ang;
                    }
                    DrawRailSparks((List006326a0 *)sys, idx, (char *)object);
                } else if (NuSpecialExistsFn((nuhspecial_s *)&sys->entries[idx])) {
                    NuSpecialGetVisibilityFn((nuhspecial_s *)&sys->entries[idx]);
                }
            }
            FUN_005c3fb0((WORLDINFO_s *)WORLD, (GameObject_s *)object);
            return 1;
        }
    }
    return 0;
}

extern f32 g_unk009c45f4;

// from lb1 gameapi/unk_006320a0.cpp
void FUN_004bbf50(List006326a0 *list, nuvec_s *target, nuvec_s *pos, GameObject_s **objects, i32 count) {
    nuvec_s delta;
    WorldInfo_CurrentlyActive();
    if (g_unk0091811c != 0 && objects != 0) {
        i32 sum = 0;
        i32 i;
        i32 riders = 0;
        NuVecDist(pos, target, &delta);
        for (i = 0; i < count; i++) {
            GameObject_s *object = objects[i];
            if (object != 0 && UAT(object, 0x1fc, u8) & 0x80) {
                i32 index = Rail_GetRailId(list, (Big004bafe0 *)object);
                if (index != -1) {
                    sum += ((Unk632a00List *)list)->entries[index].h;
                    riders++;
                }
            }
        }
        if (riders != 0) {
            f32 speed;
            sum /= riders;
            if (sum >= 15) {
                speed = g_unk00918120;
            } else if (sum < 7) {
                speed = g_unk00918124;
            } else {
                speed = 1.0f;
            }
            g_unk009c45f4 = SeekLinearF(g_unk009c45f4, speed, FRAMETIME);
            NuVecScale(&delta, &delta, g_unk009c45f4);
            NuVecAdd(&delta, &delta, target);
            f32 y = pos->y;
            *pos = delta;
            pos->y = y;
            GameShadow(0, pos, 5.0f, -1);
        }
    }
}

extern "C" void StartTurn(GAMEOBJECT *object) {
    UAT(object, 0x9c5, u8) = 0x2a;
    UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
    UAT(object, 0x988, f32) = g_unk00918128;
    UAT(object, 0x980, f32) = g_unk00918128;
    UAT(object, 0x984, f32) = UAT(object, 0x980, f32);
    PlaySfx("XWing_LoopDeLoop", &UAT(object, 0x80, nuvec_s));
}

extern "C" void Hint_SetComplete(i32 hint);

// from lb1 batman/move_unk.cpp
void FUN_004bc180(GameObject_s *go, i32 jump_pressed, i32 unused, GAMEPAD_s *pad, i32 allow_loop) {
    GameObject_s *o = go;
    f32 timer;
    if ((u8)o->character_context == 0x3a) {
        timer = o->context_timer - FRAMETIME;
        o->context_timer = timer;
        if (timer <= 0.0f) {
            o->character_context = -1;
        }
        return;
    }
    if ((u8)o->character_context == 0x36) {
        timer = o->context_timer - FRAMETIME;
        o->context_timer = timer;
        if (timer <= 0.0f) {
            o->character_context = -1;
            o->secondary_lean_angle = 0;
            o->delayed_turn_timer = 0.3f;
        } else {
            o->secondary_lean_angle =
                (u16)((1.0 - (NuSinApprox(0x4000 - (i32)((1.0f - timer / o->context_duration) * -32768.0)) + 1.0f) * 0.5) * 65536.0);
        }
        return;
    }
    if (UAT(UAT(o, 0x54, CHARACTERDATA *)->game_character, 0xc4, f32) > 0.0f && (u8)o->character_context == 0xff) {
        GameObject_s *other = (GameObject_s *)GetOtherActivePlayer((struct gameobject_s *)o);
        i32 loop_request = 0;
        i32 roll_request = 0;
        i32 turn_request = 0;
        if (allow_loop != 0 && o->in_narrow_socket != 0 && other != 0 && other->in_narrow_socket != 0 &&
            (u8)other->character_context == 0x36 && other->context_timer < other->context_duration - (f64)0.2f &&
            other->context_timer > 0.3f &&
            GoingForwardsAlongNarrowSock((struct gameobject_s *)other) == GoingForwardsAlongNarrowSock((struct gameobject_s *)go)) {
            loop_request = 2;
            jump_pressed = 1;
        } else if (o->delayed_turn_timer <= 0.0f) {
            i32 difference = RotDiff(UAT(o, 0x246, u16), GamePad_InputAngle((struct gameobject_s *)go, (struct GAMEPAD *)pad));
            if (UAT(o, 0x12e4, i32) == 0 && UAT(pad, 0x28, f32) > 0.0f) {
                roll_request = 0;
                if ((u32)(difference + 0x5fff) <= 0x58e2) {
                    roll_request = 2;
                } else if ((u32)(difference - 0x71d) <= 0x58e2) {
                    roll_request = 1;
                } else if (abs(difference) >= 0x4000) {
                    turn_request = 1;
                } else {
                    loop_request = 1;
                }
            } else {
                loop_request = 1;
            }
        }
        if ((loop_request != 0 || turn_request != 0) && allow_loop == 0) {
            loop_request = 0;
            turn_request = 0;
        }
        if (jump_pressed == 0) {
            return;
        }
        if (loop_request != 0) {
            if (loop_request != 2 && o->in_narrow_socket != 0 && other != 0 &&
                ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36 || (u8)other->character_context == 0x3a)) {
                return;
            }
            o->character_context = 0x36;
            o->context_animation = o->idle_anim;
            o->context_duration = g_unk0091812c;
            o->context_timer = g_unk0091812c;
            PlaySfx("XWing_LoopDeLoop", &o->collision_position);
            Hint_SetComplete(0x287);
        } else if (roll_request != 0) {
            if (o->in_narrow_socket != 0 && other != 0 && ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36)) {
                return;
            }
            o->character_context = 0x3a;
            o->context_animation = o->idle_anim;
            o->context_timer = o->context_duration = 0.75f;
            o->context_phase = (u8)(roll_request - 1);
            PlaySfx("XWing_LoopDeLoop", &o->collision_position);
        } else if (turn_request != 0) {
            if (o->in_narrow_socket != 0 && other != 0 &&
                ((u8)other->character_context == 0x2a || (u8)other->character_context == 0x36 || (u8)other->character_context == 0x3a)) {
                return;
            }
            StartTurn((struct gameobject_s *)o);
        }
    }
}

extern i32 g_unk009651f8;
extern f32 g_unk009651fc;
extern f32 g_unk00965200;
extern f32 g_unk00acd99c;
extern f32 g_unk0081dfe4;

f32 NuSinApprox(i32 angle);
i32 FUN_00419f90(GameObject_s *object);

struct GAMEPAD_s {
    u8 pad0[0x4 - 0x0];
    u32 buttons_held;
    u8 pad8[0x28 - 0x8];
    f32 input_magnitude;
    u8 pad2c[0x60 - 0x2c];
};

extern f32 g_942e44;

struct Unk4bd420Bits {
    u32 bits0 : 9;
    u32 bit9 : 1;
    u32 bits10 : 22;
};

extern i32 g_unk00960e60;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void Jump_StartSfx(GameObject_s *o);

extern u16 g_009c46bc;

// from lb1 legogame/move_unk.cpp
void Jump_ContextSway(JObj *o, numtx_s *m) {
    f32 timer;
    f32 pitch_duration;
    f32 turn_duration;
    timer = o->context_timer;
    g_009187d0 = 200;
    g_009c46bc = 0x14;
    pitch_duration = (f32)(*(f32 *)((u8 *)o + 0x988) * 0.5) * 0.5f;
    turn_duration = g_00918130 * *(f32 *)((u8 *)o + 0x988);
    if (!(timer < turn_duration)) {
        return;
    }
    if (pitch_duration > timer) {
        f32 s = NuCosApprox((i32)((1.0f - timer * (1.0f / pitch_duration)) * 16384.0 + 32768.0));
        NuMtxPreRotateX(m, (i16)(i32)((s + 1.0) * -3640.0));
    }
    f32 s = NuSinApprox(0x4000 - (i32)((1.0f - timer * (1.0f / turn_duration)) * -32768.0));
    NuMtxPreRotateZ(m, (i16)(i32)((1.0f - (s + 1.0f) * 0.5f) * (((i32)g_009187cc << 16) / 360)));
}

static void IsTurnRequested(GAMEOBJECT *object, u16 input_angle, i32 *turn, i32 finish_turn) {
    if (object == Player[0] || object == Player[1]) {
        f32 waggle = object->player.pad->waggle_magnitude;
        f32 magnitude;
        *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
        if (magnitude > 0.25f) {
            return;
        }
    }
    if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
        return;
    }
    *turn = 1;
    if (object->player.character_context == CHARACTER_CONTEXT_LOOP) {
        if (!finish_turn) {
            *turn = 0;
        }
        object->player.flags_e24 |= APIOBJECT_LOOP_TURN;
    }
}

struct LEVELSPLINES_s {
    struct nugspline_s *start;           // 0x00
    struct nugspline_s *start_cam;       // 0x04
    struct nugspline_s *point_cam;       // 0x08
    struct nugspline_s *finish_line;     // 0x0c
    struct nugspline_s *cam_start;       // 0x10
    struct nugspline_s *split;           // 0x14
    struct nugspline_s *map_cam;         // 0x18
    struct nugspline_s *map_look;        // 0x1c
    struct nugspline_s *e_entrances[6];  // 0x20
    struct nugspline_s *jabba_entrance1; // 0x38
    struct nugspline_s *custom_cam;      // 0x3c
    struct nugspline_s *turn_around_1;   // 0x40
    struct nugspline_s *turn_around_2;   // 0x44
    struct nugspline_s *custard;         // 0x48
    struct nugspline_s *bonus_zones[5];  // 0x4c
    struct nugspline_s *mission_cam;     // 0x60
};

void FUN_lb1x00631c40(GameObject_s *obj);
struct CHARLAYER_s;

struct HEADLIGHT_s {
    u8 pad0[0x8 - 0x0];
    f32 colour[3];      // 0x08
    f32 angle;          // 0x14
    f32 flash_on_time;  // 0x18
    f32 flash_off_time; // 0x1c
    u8 pad20[0x24 - 0x20];
    i32 yrot_speed; // 0x24
    u16 xang;       // 0x28
    i8 locator;     // 0x2a
};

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
    HEADLIGHT_s headlights[2];        // 0x44
    f32 tiptoe_speed;                 // 0x9c
    f32 walk_speed;                   // 0xa0
    f32 run_speed;                    // 0xa4
    f32 backwards_factor;             // 0xa8
    f32 air_gravity;                  // 0xac
    f32 hover_height;                 // 0xb0
    f32 jump_speed;                   // 0xb4
    f32 jump_duration;                // 0xb8
    f32 jump_height;                  // 0xbc
    f32 jump_2_speed;                 // 0xc0
    f32 jump_2_duration;              // 0xc4
    f32 jump_2_height;                // 0xc8
    f32 acceleration;                 // 0xcc
    f32 hover_time;                   // 0xd0
    f32 collision_radius;             // 0xd4
    f32 maxheadturn;                  // 0xd8
    f32 maxheadtilt;                  // 0xdc
    f32 headrotrate;                  // 0xe0
    f32 cloak_up_angle;               // 0xe4
    f32 cloak_down_angle;             // 0xe8
    f32 viewrange;                    // 0xec
    f32 heardistance;                 // 0xf0
    f32 max_viewheight;               // 0xf4
    f32 min_viewheight;               // 0xf8
    f32 turn_rate;                    // 0xfc
    f32 high_speed_turn_rate;         // 0x100
    f32 speed_up_time;                // 0x104
    f32 slow_down_time;               // 0x108
    f32 jump_move_speed_scale;        // 0x10c
    f32 loop_height;                  // 0x110
    f32 blobshadow_size;              // 0x114
    f32 weight;                       // 0x118
    f32 stun_die_chance;              // 0x11c
    f32 die_air_punch_chance;         // 0x120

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
    }; // 0x124

    u32 abilities; // 0x128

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
    }; // 0x12c

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0x130

    u32 layer_mask_special;     // 0x134
    u32 layer_mask;             // 0x138
    u32 layer_mask_medium;      // 0x13c
    u32 layer_mask_low;         // 0x140
    u32 layer_mask_dead;        // 0x144
    u32 ride_layers_off;        // 0x148
    f32 mediumres_swapdist;     // 0x14c
    f32 lowres_swapdist;        // 0x150
    u32 shadow_locators;        // 0x154
    u32 thrust_locators;        // 0x158
    u32 splat_locators;         // 0x15c
    f32 ai_update_distance[4];  // 0x160
    u8 ai_update_interval[4];   // 0x170
    i16 sfx_misc[6];            // 0x174
    i16 sfx_punch_hit;          // 0x180
    i16 sfx_beepbeep;           // 0x182
    i16 sfx_phobia;             // 0x184
    i16 s186;                   // 0x186
    i16 weapon_model;           // 0x188
    i16 default_items[5];       // 0x18a
    i16 rider_action;           // 0x194
    u16 coin_value;             // 0x196
    i8 weapon_locator[4];       // 0x198
    i8 weapon_shoot_locator[4]; // 0x19c
    i8 streak_joints[4][2];     // 0x1a0
    i8 hand_locators[2];        // 0x1a8
    i8 grapple_locator[2];      // 0x1aa
    i8 shield_locator;          // 0x1ac
    i8 head_locator;            // 0x1ad
    i8 collision_locator;       // 0x1ae
    i8 thingy_locator;          // 0x1af
    i8 helmet_locator;          // 0x1b0
    i8 hat_locator;             // 0x1b1
    i8 throw_locator;           // 0x1b2
    i8 ride_locator;            // 0x1b3
    i8 poo_locator;             // 0x1b4

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1b5

    u8 pad1b6[0x1c0 - 0x1b6];
    i8 backpack_layers[4]; // 0x1c0
    u8 wheel_pivot;        // 0x1c4
    u8 pad1c5;             // 0x1c5
    u8 phobias;            // 0x1c6
    u8 chatter_delay;      // 0x1c7
    i8 security_guard;     // 0x1c8
    i8 security_access;    // 0x1c9
    i8 detonator_type;     // 0x1ca
    u8 layer_count;        // 0x1cb
};

i32 Unk_lb1x0065c4d0(GameObject_s *obj);
i32 TakeOver_SetAction(GameObject_s *o);
extern i32 g_unklb1x00acc80c;
struct Objlb1x0065c500;

struct Unk_GameObject1134 {
    u8 count; // 0x00
    u8 pad1[0x14 - 1];
    i32 yaw[5];  // 0x14
    i32 roll[5]; // 0x28
};

// from lb1 batman/move_unk.cpp
void FUN_004bc7f0(GameObject_s *object, i32 mode, GAMEPAD_s *pad) {
    if (object->character_context == 0x2a) {
        f32 half = object->context_duration * 0.5f;
        f32 quarter = half * 0.5f;
        f32 three_quarter = half + quarter;
        if (object->flags128c & 0x8) {
            f32 lean = object->secondary_lean_angle * (1.0 / 16384.0);
            object->context_timer = object->context_duration - lean * quarter;
            object->flags128c &= ~0x8;
        }
        object->context_timer -= FRAMETIME;
        if (object->context_timer <= 0.0f) {
            i32 i;
            i32 outside =
                OutSideSplineArea(&object->collision_position, ((struct LEVELSPLINES_s *)WORLD->camera_splines)->turn_around_1, 0, 0, 0);
            i32 inside =
                OutSideSplineArea(&object->collision_position, ((struct LEVELSPLINES_s *)WORLD->camera_splines)->turn_around_2, 0, 0, 1);
            if (outside != 0 || inside != 0) {
                object->context_timer = FRAMETIME;
                return;
            }
            UAT(object, 0x128c, u32) &= ~4;
            UAT(object, 0x58, u16) = UAT(object, 0x5a, u16) = UAT(object, 0x246, u16) = UAT(object, 0x58, u16) + 0x8000;
            object->character_context = -1;
            if (UAT(object, 0x1134, Unk_GameObject1134 *) != NULL) {
                for (i = 0; i < UAT(object, 0x1134, Unk_GameObject1134 *)->count; i++) {
                    UAT(object, 0x1134, Unk_GameObject1134 *)->yaw[i] += 0x8000;
                    UAT(object, 0x1134, Unk_GameObject1134 *)->roll[i] = 0x8000 - UAT(object, 0x1134, Unk_GameObject1134 *)->roll[i];
                }
            }
            UAT(object, 0x128c, u32) &= ~8;
            UAT(object, 0x1218, f32) = 1.0f;
            UAT(object, 0x1282, i16) = 0;
            UAT(object, 0x1280, i16) = 0;
            UAT(object, 0x1284, i16) = 0;
            return;
        }
        if (object->context_timer >= three_quarter) {
            f32 phase = object->context_timer - three_quarter;
            object->secondary_lean_angle = (i32)((1.0f - (1.0f / quarter) * phase) * 16384.0);
            return;
        }
        if (object->context_timer >= half) {
            f32 phase = object->context_timer - half;
            object->secondary_lean_angle =
                (i32)(NuCosApprox((i32)((1.0f - (1.0f / quarter) * phase) * 16384.0 + 49152.0)) * 20024.0 + 16384.0);
        }
    } else {
        if (object->character_context != -1 && object->character_context != 0x36) {
            return;
        }
        GameObject_s *other;
        if (object->flags1fc & 0x80) {
            other = (GameObject_s *)GetOtherActivePlayer((struct gameobject_s *)object);
        } else {
            other = 0;
        }
        i32 finish_turn = object->character_context == 0x36 && object->secondary_lean_angle >= 0 && object->secondary_lean_angle <= 0x4000;
        if ((object->flags1fc & 0x80) && object->delayed_turn_timer <= 0.0f && object->in_narrow_socket) {
            if ((object->character_context != 0x36 || finish_turn) && other != 0 && other->in_narrow_socket) {
                if (GoingForwardsAlongNarrowSock((struct gameobject_s *)object) !=
                    GoingForwardsAlongNarrowSock((struct gameobject_s *)other)) {
                    if (other->character_context == 0x2a && other->context_timer >= other->context_duration * 0.75f) {
                        return;
                    }
                    StartTurn((struct gameobject_s *)object);
                    return;
                }
            }
        }
        if (object->in_narrow_socket && other != 0 &&
            (other->character_context == 0x2a || other->character_context == 0x36 || other->character_context == 0x3a)) {
            return;
        }
        i32 turn = 0;
        if ((object->flags128c & 4) == 0 && (mode == 0 || object->character_context != -1)) {
            if ((UAT(object, 0x1374, u32) & 0x80000000) == 0 && UnderPlayerControl((struct gameobject_s *)object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }
            u16 input_angle = GamePad_InputAngle((struct gameobject_s *)object, (struct GAMEPAD *)pad);
            if (object->in_narrow_socket) {
                if (object->delayed_turn_timer <= 0.0f) {
                    u16 heading = (*(struct sockrot_s *)&(*(struct sockposition_s *)&object->sock_position).midpoint_rotation).y;
                    if (abs(RotDiff(heading, object->movement_facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested((struct gameobject_s *)object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested((struct gameobject_s *)object, input_angle, &turn, finish_turn);
            }
            if (turn == 0) {
                return;
            }
        }
        StartTurn((struct gameobject_s *)object);
    }
}

void Jump_ContextSway(JObj *object, numtx_s *mtx);

void FUN_004bcd90(GameObject_s *object, numtx_s *mtx) {
    i32 angle;
    switch (UAT(object, 0x9c5, i8)) {
        case 0x3a:
            Jump_ContextSway((JObj *)object, mtx);
            break;
        case 0x2a:
            angle =
                (i32)((1.0 -
                       (1.0f + NuSinApprox(0x4000 - (i32)((1.0f - UAT(object, 0x980, f32) / UAT(object, 0x988, f32)) * -32768.0))) * 0.5) *
                      65536.0);
            if (UAT(object, 0x9c3, u8) == 0) {
                NuMtxPreRotateZ(mtx, angle);
            } else {
                NuMtxPreRotateZ(mtx, -angle);
            }
            break;
        case 0x4e:
            if (UAT(object, 0x112c, char *) != NULL && UAT(UAT(object, 0x112c, char *), 0xc, u8) & 0x40 && UAT(object, 0x9c5, i8) == 0x4e &&
                UAT(object, 0x9c6, u8) == 5) {
                NuMtxPreRotateY(mtx, 0x8000);
            }
            break;
        case 0x45:
            NuMtxPreRotateY(mtx, UAT(object, 0x9b8, u16));
            break;
    }
}

struct TurnAreaSplines {
    char pad0[0x40];
    nugspline_s *outside; // 0x40
    nugspline_s *inside;  // 0x44
};

struct TurnWorldView {
    u8 gap0[0x2ad4 - 0x0];
    TurnAreaSplines *splines;
};
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
i32 Unk_0065c500(char *obj);
extern i32 g_unk00acd80c;
struct Obj0065c530;
void FUN_0065c530(Obj0065c530 *obj);

void TurnCode(GAMEOBJECT *object, i32 mode, GAMEPAD *pad) {
    if (WORLD->area != NULL && (WORLD->area == BATTLEOVERCORUSCANT_ADATA || WORLD->area == PODSPRINT_ADATA)) {
        return;
    }

    if (object->player.character_context == CHARACTER_CONTEXT_TURN) {
        f32 half_duration = object->player.context_duration * 0.5f;
        f32 quarter_duration = half_duration * 0.5f;
        f32 three_quarter_duration = half_duration + quarter_duration;
        f32 phase;
        i32 outside;
        i32 inside;
        i32 i;
        i32 index;

        if ((object->player.flags_e24 & APIOBJECT_LOOP_TURN) != 0) {
            f32 lean = (f32)object->player.secondary_lean_angle * (1.0f / 16384.0f);
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            object->player.context_timer = object->player.context_duration - lean * quarter_duration;
        }

        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            outside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[16], NULL, NULL, 0);
            inside = OutSideSplineArea(&object->collision_position, WORLD->camera_splines[17], NULL, NULL, 1);
            if (outside != 0 || inside != 0) {
                object->player.context_timer = FRAMETIME;
                return;
            }

            object->player.flags_e24 &= ~APIOBJECT_BOUNDARY_TURN;
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            object->facing_angle = object->movement_facing_angle = object->movement_angle = object->facing_angle + 0x8000;

            if (object->player.torpedo != NULL) {
                for (i = 0; i < object->player.torpedo->count; ++i) {
                    object->player.torpedo->pickup_data[i] += 0x8000;
                    object->player.torpedo->pickup_flags[i] = 0x8000 - object->player.torpedo->pickup_flags[i];
                }
            }

            object->player.secondary_lean_angle = 0;
            object->player.movement_lean_angle = 0;
            object->player.speed_boost = 1.0f;
            object->player.tertiary_lean_angle = 0;
            object->player.flags_e24 &= ~APIOBJECT_LOOP_TURN;
            return;
        }

        if (object->player.context_timer >= three_quarter_duration) {
            phase = object->player.context_timer - three_quarter_duration;
            object->player.secondary_lean_angle = (i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f);
            return;
        }
        if (!(object->player.context_timer >= half_duration)) {
            return;
        }
        phase = object->player.context_timer - half_duration;
        index = ((i32)((1.0f - (1.0f / quarter_duration) * phase) * 16384.0f + 49152.0f + 16384.0f) >> 1) & 0x7fff;
        object->player.secondary_lean_angle = (i32)(20024.0f * NuTrigTable[index] + 16384.0f);
    } else {
        GAMEOBJECT *other;
        i32 finish_turn;
        i32 turn;
        u16 input_angle;
        u16 heading;

        if (object->player.character_context != CHARACTER_CONTEXT_NONE && object->player.character_context != CHARACTER_CONTEXT_LOOP) {
            return;
        }

        other = (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 ? GetOtherActivePlayer(object) : NULL;
        finish_turn = object->player.character_context == CHARACTER_CONTEXT_LOOP && object->player.secondary_lean_angle >= 0 &&
                      object->player.secondary_lean_angle <= 0x4000;

        if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.delayed_turn_timer <= 0.0f &&
            object->player.in_narrow_socket) {
            if ((object->player.character_context != CHARACTER_CONTEXT_LOOP || finish_turn) && other != NULL &&
                other->player.in_narrow_socket) {
                if (GoingForwardsAlongNarrowSock(object) != GoingForwardsAlongNarrowSock(other)) {
                    if (other->player.character_context == CHARACTER_CONTEXT_TURN &&
                        other->player.context_timer >= 0.75f * other->player.context_duration) {
                        return;
                    }
                    StartTurn(object);
                    return;
                }
            }
        }
        if (object->player.in_narrow_socket && other != NULL &&
            (other->player.character_context == CHARACTER_CONTEXT_TURN || other->player.character_context == CHARACTER_CONTEXT_LOOP ||
             other->player.character_context == CHARACTER_CONTEXT_BARREL_ROLL)) {
            return;
        }

        turn = 0;
        if ((object->player.flags_e24 & APIOBJECT_BOUNDARY_TURN) == 0 &&
            (mode == 0 || object->player.character_context != CHARACTER_CONTEXT_NONE)) {
            if ((object->flags_ef0 & APIOBJECT_CAN_TURN) == 0 && UnderPlayerControl(object) == 0) {
                return;
            }
            if (!(pad->input_magnitude > 0.0f)) {
                return;
            }

            input_angle = GamePad_InputAngle(object, pad);
            if (object->player.in_narrow_socket) {
                if (object->player.delayed_turn_timer <= 0.0f) {
                    heading = object->sock_heading;
                    if (abs(RotDiff(heading, object->movement_facing_angle)) <= 0x4000) {
                        if (abs(RotDiff(heading, input_angle)) > 0x6000) {
                            turn = 1;
                        }
                    } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
                        turn = 1;
                    }
                }
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            } else {
                IsTurnRequested(object, input_angle, &turn, finish_turn);
            }
            if (!turn) {
                return;
            }
        }

        StartTurn(object);
    }
}

static void VehicleThrust(GAMEOBJECT *object) {
    f32 speed = GetVehicleSpeedMul(object, object->player.pad->input_magnitude);
    f32 target;
    i32 i;
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    target = speed * 0.75 + 0.75;
    object->player.thrust_effect_scale =
        SeekValF(object->player.thrust_effect_scale, target, object->player.thrust_effect_scale < target ? 8.0f : 3.0f);
    for (i = 0; i < 4; ++i) {
        object->player.effect_noise[i] = (u8)(qrand() >> 8);
    }
}

struct JObj_4bcff0 {
    u8 pad0[0x5c];
    nuvec_s position; // 0x5c
    u8 pad68[0x958 - 0x68];
    nuvec_s ai_update_position; // 0x958
    u8 pad964[0x9c3 - 0x964];
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 character_context; // 0x9c5
    u8 pad9c6[0x1560 - 0x9c6];
    nuvec_s launch_origin; // 0x1560
};

// from lb1 legogame/move_unk.cpp
void StartLaunch(GameObject_s *go) {
    JObj_4bcff0 *object = (JObj_4bcff0 *)go;
    if (object->character_context == 0x2c) {
        return;
    }
    Player_ClearContext((GAMEOBJECT *)go, 1);
    Player_ResetContexts((PLAYERPACKET *)go);
    object->character_context = 0x2c;
    object->context_phase = 0;
    object->launch_origin = object->ai_update_position = object->position;
}

extern void *g_unk009c3c70;
extern void *g_unk009c3cd8;
extern f32 g_unk009c4674;

// from lb1 legogame/move_unk.cpp
static void FUN_004bd070(GameObject_s *go) {
    JObj *object = (JObj *)go;
    f32 hover;
    if (UAT(go, 0x9c5, u8) != 0x2c) {
        return;
    }
    if (g_unk009c3c70 != NULL && UAT(WORLD, 0x130, void *) == g_unk009c3c70) {
        hover = -1.5f;
    } else if (g_unk009c3cd8 != NULL && UAT(WORLD, 0x130, void *) == g_unk009c3cd8 && UAT(go, 0x338, void *) != NULL) {
        hover = UAT(UAT(go, 0x338, void *), 0x14, f32) + g_unk009c4674;
    } else {
        hover = FUN_004b8490((GameObject_s *)go);
        if (hover == 2000000.0) {
            hover = 0.0f;
        }
    }
    UAT(go, 0x151e, u8) = 0;
    switch (UAT(go, 0x9c3, u8)) {
        case 0:
            if (object->position.y >= hover) {
                UAT(go, 0x9c3, u8) = 1;
            } else {
                *(u16 *)&object->pad244 = 0xc000;
                *(u16 *)&object->pad248[0] = 0;
                object->velocity_x = object->velocity_y = 0.0f;
                object->velocity_z = (f32)(UAT(object->character_data->game_character, 0x58, f32) * 0.5);
                break;
            }
        case 1:
            *(u16 *)&object->pad244 = TurnRot(*(u16 *)&object->pad244, 0, 0x10000, 0);
            *(u16 *)&object->pad248[0] = 0;
            object->velocity_x = object->velocity_y = 0.0f;
            object->velocity_z = (f32)(UAT(object->character_data->game_character, 0x58, f32) * 0.5);
            if (*(u16 *)&object->pad244 == 0) {
                UAT(go, 0x9c3, u8) = 2;
                UAT(go, 0x95c, f32) = object->position.y;
                UAT(go, 0x980, f32) = 0.0f;
            }
            break;
        case 2: {
            f32 time;
            UAT(go, 0x980, f32) += FRAMETIME;
            time = UAT(go, 0x980, f32);
            if (time >= 1.0f) {
                UAT(go, 0x9c5, u8) = 0xff;
                time = 1.0f;
            }
            object->velocity_y = object->velocity_x = 0.0f;
            *(u16 *)&object->pad248[0] = *(u16 *)&object->pad244 = 0;
            object->velocity_z = (f32)((1.0 - time) * ((UAT(object->character_data->game_character, 0x58, f32) * 0.5)) +
                                       (f64)time * UAT(object->character_data->game_character, 0x58, f32));
            time = (f32)(1.0 - (1.0 + (f64)NuSinApprox(0x4000 - (i32)(time * -32768.0))) * 0.5);
            object->position.y = (1.0f - time) * UAT(go, 0x95c, f32) + time * hover;
            break;
        }
        default:
            UAT(go, 0x9c5, u8) = 0xff;
            break;
    }
    NuVecRotateX((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, *(u16 *)&object->pad244);
    NuVecRotateY((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x, object->movement_angle);
}

struct HitReaction {
    u8 unk_00[4];
    u8 flags; // 0x04
    u8 unk_05[3];
};

extern HitReaction *g_unk00917eb8;
extern CHEAT_s g_unk00909ab4[];
extern i32 BonusArea;
i32 ReleaseHearts(void);

// from lb1 batman/move_unk.cpp
extern "C" void TakeHitCode(GAMEOBJECT *object) {
    i32 active = 0;
    i32 mode = 0;
    i32 coins;
    i32 hearts;
    f32 timer;
    if (UAT(object, 0x9ba, i16) != -1) {
        if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) == 0 ||
            AnimPlaying(&object->anim_packet, UAT(object, 0x9ba, i16), 1, 0) != 0) {
            active = 1;
        }
    }
    switch (UAT(object, 0x9c5, i8)) {
        case 0x5f:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) + FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (timer >= UAT(object, 0x988, f32)) {
                mode = 2;
            } else if (timer > 0.5f) {
                if (UAT(object, 0x125c, f32) < 0.0f && UAT(object, 0x24d, u8) != 0) {
                    mode = 2;
                } else if (UAT(object, 0x151c, u8) != 0 && UAT(object, 0x14c8, f32) > (timer / UAT(object, 0x988, f32) * -0.8f) + 0.8f) {
                    mode = 2;
                }
            }
            if (mode != 0 && Arcade != 0 && (UAT(object, 0x9cb, i8) == 0 || UAT(object, 0x9cb, i8) == 1)) {
                Arcade_Kill(UAT(object, 0x9cb, i8), UAT(object, 0x24c, i8));
            }
            break;
        case 0x5a:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) - FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (!(timer <= 0.0f)) {
                break;
            }
            switch (UAT(object, 0x9c3, u8)) {
                case 0:
                    UAT(object, 0x128c, u32) |= 0x20000;
                    if (g_unk00917eb8[UAT(object, 0x9ba, i16)].flags & 0x20) {
                        mode = 1;
                        break;
                    }
                    if (UAT(object, 0x9ba, i16) == 0x3d) {
                        UAT(object, 0x9c5, i8) = -1;
                        break;
                    }
                    if (UAT(object, 0x9ba, i16) == 0xa7) {
                        UAT(object, 0x9ba, i16) = 0xaa;
                    } else if (UAT(object, 0x9ba, i16) == 0xa8) {
                        UAT(object, 0x9ba, i16) = 0xab;
                    } else if (UAT(object, 0x9ba, i16) == 0xa9) {
                        UAT(object, 0x9ba, i16) = 0xac;
                    } else {
                        UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
                    }
                    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) == 0) {
                        UAT(object, 0x9c5, i8) = -1;
                        break;
                    }
                    UAT(object, 0x9c3, u8) = 1;
                    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), UAT(object, 0x9ba, i16) * 4, i32) != 0 &&
                        (UAT(UAT(UAT(UAT(object, 0x50, char *), 8, char *), UAT(object, 0x9ba, i16) * 4, char *), 4, u8) & 2) == 0) {
                        UAT(object, 0x980, f32) = AnimDuration(UAT(object, 0x150c, i16), UAT(object, 0x9ba, i16), 0.0f, 0.0f, 1);
                    } else {
                        UAT(object, 0x980, f32) = UAT(object, 0x97c, f32);
                    }
                    break;
                case 1:
                    UAT(object, 0x9c5, i8) = -1;
                    break;
            }
            break;
        case 0x15:
            if (!active) {
                break;
            }
            timer = UAT(object, 0x980, f32) - FRAMETIME;
            UAT(object, 0x980, f32) = timer;
            if (timer <= 0.0f) {
                UAT(object, 0x9c5, i8) = -1;
            }
            break;
    }
    if (mode == 0) {
        return;
    }
    KillParts(object, -1, -1, 1, 0.0f, mode == 2, 0, 0.0f);
    KillGameObject(object, 2, 0);
    coins = 0;
    if (UAT(object, 0x24c, i8) != -1) {
        return;
    }
    if (BonusArea != 0) {
        coins = UAT(UAT(UAT(object, 0x54, char *), 0x24, char *), 0x17a, u16);
    } else if (Cheat_IsOn((i32)g_unk00909ab4) != 0) {
        coins = 350;
    }
    hearts = ReleaseHearts();
    if (coins > 0 || hearts != 0) {
        AddPickups(coins, hearts, 0, 0, &UAT(object, 0x80, nuvec_s), 0, 2.0f, -1, 1.0f, 2000000.0f, 0, BonusArea == 0 && coins < 2500,
                   BonusArea != 0);
    }
}

extern i32 g_unk00933cf0;

static void FUN_004bd7c0(GameObject_s *object, f32 amount) {
    if (object == 0) {
        return;
    }
    if (UAT(object, 0x137c, u32) & 0x1000 || (g_unk00933cf0 != -1 && UAT(object, 0x9c5, i8) == g_unk00933cf0)) {
        if (UAT(UAT(object, 0x1114, char *), 0x5a, u8) & 8) {
            UAT(object, 0x97c, f32) = UAT(object, 0x97c, f32) - amount * 4.0;
        } else {
            UAT(object, 0x97c, f32) = UAT(object, 0x97c, f32) - amount;
        }
        AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xca8, i32), &UAT(object, 0x80, nuvec_s), 0x39,
                                          FRAMETIME, 0, 0, 0);
        if (UAT(object, 0x97c, f32) < 2.0f) {
            AddVariableShotDebrisEffectTimed1(UAT(UAT(UAT(WORLD, 0x138, char *), 8, char *), 0xc94, i32), &UAT(object, 0x80, nuvec_s), 0x43,
                                              FRAMETIME, 0, 0, 0);
        }
        if (UAT(object, 0x97c, f32) < 0.0f) {
            if (UAT(object, 0x9c5, u8) == 0x1e) {
                UAT(object, 0x9c5, u8) = 0xff;
            }
            UAT(object, 0x137c, u32) &= ~0x1000;
        }
    }
}

void Unk_InlineUser_004bd7c0(GameObject_s *object, f32 amount) {
    FUN_004bd7c0(object, amount);
    FUN_004bd7c0(object, 1.0f);
}

extern i32 g_unk00960578;

struct Slot00430f60 {
    u8 pad0[0x40];
    f32 f40;
    char active : 1;
    char sfx_played : 1;
    u8 pad45[0x48 - 0x45];
};

struct List00430f60 {
    u8 pad0[0x5150 - 0x0];
    i32 count;
    Slot00430f60 *items;
};

struct Src00430f60 {
    f32 m[12];
    f32 pos[3];
    f32 pad3c;
};

i32 List00430f60Add(List00430f60 *l, Src00430f60 *src);

void Unk_InlineUser_004bd070(GameObject_s *go) {
    FUN_004bd070(go);
}

struct Obj005dfb50;

struct CInfoEntry {
    char pad0[8];
    u64 flags;
};

// from lb1 legogame/move_unk.cpp
static u32 FUN_004bd910(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    JGameChar *data;
    if ((target->flags_1fc & 1) == 0 || (target->flags_1fc & 0x1000) == 0 || target->dead != 0 || target->b24d == 0 ||
        (owner != NULL && go == owner) || target->player_index != 0xff || (target->flags_140c & 0x20000000) != 0 ||
        CannotKill((GAMEOBJECT *)target) != 0 || target->character_model->model_data_b->anim104 == NULL) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x39 || context == 0x3c || context == 0x3b || context == 0x17 || context == 0x41 || context == 0xf || context == 0x68 ||
        context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c || (target->character_data->model_flags & 0x10) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_13c & 0x8000) != 0 || (((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_144 & 0x800) == 0;
}

u32 Unk_InlineUser_004bd910(GameObject_s *go, GameObject_s *owner) {
    return FUN_004bd910(go, owner);
}

struct Unk0042f410Obj;
i32 FUN_0042b090(Unk0042f410Obj *o);

// from lb1 legogame/move_unk.cpp
static i32 Unk_004bda50(GameObject_s *go, GameObject_s *owner) {
    JObj *target = (JObj *)go;
    i8 context;
    u32 flags;
    if (!FUN_0042b090((Unk0042f410Obj *)target) || (owner != NULL && go == owner) || target->player_index != 0xff ||
        (target->flags_140c & 0x20000000) != 0 || CannotKill((GAMEOBJECT *)target) != 0) {
        return 0;
    }
    flags = target->character_data->game_character->flags_13c;
    if ((flags & 0x40) != 0) {
        return 0;
    }
    context = target->character_context;
    if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 || context == 0x46 || context == 0x6b || context == 0x6c) {
        return 0;
    }
    return (flags & 0x8000) == 0;
}

i32 Unk_InlineUser_004bda50(GameObject_s *go, GameObject_s *owner) {
    return Unk_004bda50(go, owner);
}

static void VehicleLaunch(GAMEOBJECT *object) {
    f32 hover;
    f32 time;
    f64 speed;
    f32 blend;
    i32 phase;
    if (object->player.character_context != CHARACTER_CONTEXT_LAUNCH) {
        return;
    }
    if (DEATHSTARBATTLE_ADATA != NULL && WORLD->area == DEATHSTARBATTLE_ADATA) {
        hover = -1.5f;
    } else if (ANAKINSFLIGHT_ADATA != NULL && WORLD->area == ANAKINSFLIGHT_ADATA && object->ai_packet.locator != NULL) {
        hover = object->ai_packet.locator->position.y + VehicleLaunchHoverOffset;
    } else {
        hover = GetHoverPosY(object);
        if (hover == 2000000.0) {
            hover = 0.0f;
        }
    }
    object->movement_mode = 0;
    switch (object->player.context_phase) {
        case 0:
            if (object->position.y >= hover) {
                object->player.context_phase = 1;
            } else {
                object->pitch_angle = 0xc000;
                object->roll_angle = 0;
                object->velocity.x = object->velocity.y = 0.0f;
                object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
                break;
            }
        case 1:
            object->pitch_angle = TurnRot(object->pitch_angle, 0, 0x10000, NULL);
            object->roll_angle = 0;
            object->velocity.x = object->velocity.y = 0.0f;
            object->velocity.z = (f32)(object->character_data->game_character->run_speed * 0.5);
            if (object->pitch_angle == 0) {
                object->player.context_phase = 2;
                object->player.launch_origin.y = object->position.y;
                object->player.context_timer = 0.0f;
            }
            break;
        case 2:
            object->player.context_timer += FRAMETIME;
            time = object->player.context_timer;
            if (time >= 1.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                time = 1.0f;
            }
            object->velocity.y = object->velocity.x = 0.0f;
            object->roll_angle = object->pitch_angle = 0;
            speed = object->character_data->game_character->run_speed * 0.5;
            speed *= 1.0 - time;
            speed += time * object->character_data->game_character->run_speed;
            object->velocity.z = (f32)speed;
            phase = ((i32)((f64)time * 32768.0 + 16384.0) >> 1) & 0x7fff;
            blend = (f32)(1.0 - (1.0 + (f64)NuTrigTable[phase]) * 0.5);
            object->position.y = (1.0f - blend) * object->player.launch_origin.y + blend * hover;
            break;
        default:
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            break;
    }
    NuVecRotateX(&object->velocity, &object->velocity, object->pitch_angle);
    NuVecRotateY(&object->velocity, &object->velocity, object->movement_angle);
}

static i32 DeactivatedMindTrickFilter(GAMEOBJECT *target, GAMEOBJECT *owner) {
    i8 context;
    PLAYERCHARACTERCONFIG *data;
    if ((target->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (target->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        target->dead != 0 || target->ground_flags == 0 || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target) || target->character_model->model_data_b[0x41] == NULL) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_EATEN || context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_BEEN_TAKEN_OVER ||
        context == CHARACTER_CONTEXT_DEACTIVATED || context == CHARACTER_CONTEXT_ACTIVATE || context == CHARACTER_CONTEXT_TELEPORT ||
        context == CHARACTER_CONTEXT_ZIP_UP || context == CHARACTER_CONTEXT_GRAPPLE ||
        (target->character_data->model_flags & CHARACTER_MODEL_DROID) != 0) {
        return 0;
    }
    data = target->character_data->game_character;
    if ((data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0 || (CInfo[context].flags & 0x8000) != 0) {
        return 0;
    }
    return (data->flags_094 & CHARACTER_OPTION_IMMUNE_TO_FORCEPUSH) == 0;
}

void ReleaseEat(GAMEOBJECT *object) {
    GAMEOBJECT *eaten = object->player.force_target;
    if (eaten != NULL && (object->player.flags_e24 & APIOBJECT_GOT_VICTIM) != 0) {
        KillGameObject(eaten, KILL_REASON_KILLED, 0);
        object->player.force_target = NULL;
    }
    if (object->player.character_context == CHARACTER_CONTEXT_EATEN || object->player.character_context == CHARACTER_CONTEXT_GRAB) {
        object->player.force_target = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    object->player.flags_e24 &= ~APIOBJECT_GOT_VICTIM;
}

extern i16 g_unk009087b8;

void GrabVictim(GameObject_s *victim, GameObject_s *object) {
    if (UAT(victim, 0x9c5, i8) == -1) {
        UAT(victim, 0x9c5, u8) = 0x38;
        if (UAT(object, 0x150c, i16) == g_unk009087b8 && UAT(object, 0x24c, i8) == -1) {
            UAT(victim, 0x9ba, i16) = 0x1f;
        } else {
            UAT(victim, 0x9ba, i16) = 0x64;
        }
        if (UAT(UAT(UAT(victim, 0x50, char *), 0xc, char *), UAT(victim, 0x9ba, i16) * 4, i32) != 0) {
            UAT(victim, 0x988, f32) = AnimDuration(UAT(victim, 0x150c, i16), UAT(victim, 0x9ba, i16), 0.0f, 0.0f, 1);
        } else {
            UAT(victim, 0x988, f32) = 2.0f;
        }
        UAT(victim, 0x128c, u32) &= ~2;
        UAT(victim, 0x980, f32) = 0.0f;
        UAT(victim, 0x9cc, u32) &= ~0x40;
        UAT(victim, 0x994, GameObject_s *) = object;
        UAT(victim, 0x998, i32) = 0;
        UAT(victim, 0x99c, i32) = 0;
        UAT(victim, 0x1180, i32) = 0;
    }
}

struct ANIMPACKET_s {
    u8 pad0[0x42 - 0x0];

    union {
        i16 overlay_animation;
        u16 frame;
    }; // 0x42

    u8 pad44[0x48 - 0x44];
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern i32 g_unk00ac7454;

extern i16 g_unk009087b8;
extern i32 g_unk00acc2cc;
void FUN_00595b80(GameObject_s *object);

// from lb1 legogame/move_unk.cpp
static void FUN_004bdc70(GameObject_s *go) {
    char *o = (char *)go;
    f32 previous;
    f32 time;
    char *target;
    i16 animation;
    if (*(u8 *)(o + 0x9c5) != 0x38) {
        return;
    }
    previous = *(f32 *)(o + 0x980);
    time = *(f32 *)(o + 0x980);
    time += FRAMETIME;
    *(f32 *)(o + 0x980) = time;
    if (*(f32 *)(o + 0x988) <= time || ((animation = *(i16 *)(o + 0x9ba)) != 0x1f && *(char **)(o + 0x994) == NULL)) {
        goto clear;
    }
    target = *(char **)(o + 0x994);
    if (target == NULL || (*(u8 *)(o + 0x9cc) & 0x40) != 0) {
        return;
    }
    if (((void **)*(char **)(*(char **)(o + 0x50) + 0xc))[animation] != NULL) {
        f32 *frame = AnimPlaying((ANIMPACKET *)(o + 8), animation, 1, 0);
        f32 start;
        f32 end;
        if (frame == NULL) {
            return;
        }
        start = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba), 1);
        if (!(start >= 1.0f)) {
            return;
        }
        if (!(*frame >= start)) {
            return;
        }
        end = AnimListFrame((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba), 2);
        if (!(end >= 1.0f)) {
            return;
        }
        if (!(*frame <= end)) {
            return;
        }
    } else {
        f32 halfway = (f32)(*(f32 *)(o + 0x988) * 0.5);
        if (!(previous < halfway)) {
            return;
        }
        if (!(halfway <= time)) {
            return;
        }
    }
    i32 joint = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x180);
    if (*(u8 *)(o + 0x258) != 0 && joint != -1 && *(void **)(*(char **)(o + 0x50) + 0x14 + joint * 4) != NULL &&
        NuVecDistSqr((nuvec_s *)(o + 0xbb0 + joint * 0x40), (nuvec_s *)(target + 0x80), NULL) > (f64)(0.7f * 0.7f)) {
        return;
    }
    if (*(i16 *)(target + 0x150c) == g_unk009087b8 && *(i16 *)(o + 0x9ba) == 0x1f) {
        *(u32 *)(o + 0x9cc) |= 0x40;
        if (*(u8 *)(target + 0x9c5) == 0x1c && *(char **)(target + 0x994) != NULL) {
            *(char **)(*(char **)(target + 0x994) + 0x994) = NULL;
        }
        Player_ClearContext((GAMEOBJECT *)target, 1);
        Player_ResetContexts((PLAYERPACKET *)target);
        *(u8 *)(target + 0x9c5) = 0x39;
        *(i16 *)(target + 0x9ba) = 5;
        *(char **)(target + 0x994) = target;
        *(i32 *)(target + 0x1180) = 0;
        FUN_00595b80((GameObject_s *)target);
        *(u32 *)(o + 0x128c) |= 2;
        return;
    }
    if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xf0) & 0x8000) == 0) {
        *(u32 *)(o + 0x9cc) |= 0x40;
        GameAudio_PlaySfx(0x5b, (nuvec_s *)(target + 0x80), 0, 0);
        g_unk00acc2cc = 1;
        ObjHitObj((GAMEOBJECT *)go, (GAMEOBJECT *)target, 2, 0, 0, 1);
        u16 angle = (u16)NuAtan2D(*(f32 *)(target + 0x80) - *(f32 *)(o + 0x80), *(f32 *)(target + 0x88) - *(f32 *)(o + 0x88));
        nuvec_s direction;
        time = *(f32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x54);
        direction.x = NuSinApprox(angle);
        direction.z = NuCosApprox(angle);
        *(f32 *)(target + 0x68) = direction.x * time + *(f32 *)(target + 0x68);
        *(f32 *)(target + 0x70) = time * direction.z + *(f32 *)(target + 0x70);
    }
    return;
clear:
    *(u8 *)(o + 0x9c5) = 0xff;
}

void Unk_InlineUser_004bdc70(GameObject_s *go) {
    FUN_004bdc70(go);
}

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

// from lb1 legogame/move_unk.cpp
static void BeastCrushCode(JObj *object) {
    f32 *frame;
    f32 event;
    if (object->character_context != 0x3f) {
        return;
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
        object->character_context = 0xff;
        if ((object->context_flags & 0x40) != 0) {
            return;
        }
    } else {
        frame = AnimPlaying((ANIMPACKET *)((u8 *)object + 8), object->context_animation, 1, 0);
        if (frame == NULL) {
            return;
        }
        event = AnimListFrame((CHARACTERMODEL_s *)object->character_model, object->context_animation, 0);
        if (!(event >= 1.0f && *frame >= event)) {
            return;
        }
    }
    if (object->force_target != NULL) {
        KillGameObject((gameobject_s *)object->force_target, 2, 0);
    }
    object->flags_1310 &= ~2;
    object->context_flags |= 0x40;
}

void Unk_InlineUser_004be050(JObj *object) {
    BeastCrushCode(object);
}

struct Unk4bfe50Cls {
    char pad0[0x138];
    i32 f138;
};

struct Unk4bfe50Mid {
    char pad0[0xc];
    Unk4bfe50Cls *p0c;
};

struct Unk4bfe50Obj {
    u8 pad0[0x50 - 0x0];
    Unk4bfe50Mid *p50;
    u8 pad54[0x980 - 0x54];
    f32 f980;
    u8 pad984[0x994 - 0x984];
    void *f994;
    u8 pad998[0x9ba - 0x998];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 f9cc;
    u8 pad9d0[0x128c - 0x9d0];
    u32 f128c;
    u8 pad1290[0x150c - 0x1290];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

// from lb1 legogame/move_unk.cpp
void EatVictim(GameObject_s *o_) {
    Unk4bfe50Obj *o = (Unk4bfe50Obj *)o_;
    o->b9c5 = 0xff;
    if (o->f994 && (o->f128c & 2)) {
        o->s9ba = 0x4e;
        if (o->p50->p0c->f138) {
            o->b9c5 = 0x3f;
            o->f980 = AnimDuration(o->s150c, 0x4e, 0.0f, 0.0f, 1);
            o->f9cc &= ~0x40;
        }
    }
}

extern i32 g_unk00935584;
extern f32 g_unk009c45fc;
extern i16 g_unk009087b8;
extern nuvec_s g_unk009334bc;
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);

// from lb1 batman/move_unk.cpp
JObj *FUN_004be840(JObj *object, f32 range, i32 arc) {
    f32 range2 = range * range;
    nuvec_s forward;
    nuvec_s delta;
    f32 nearest_distance;
    JObj *nearest;
    JObj *target;
    i32 i;
    if (UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f) {
        NuVecRotateY(&forward, &v001, GamePad_InputAngle((GameObject_s *)object, UAT(object, 0x1114, struct GAMEPAD_s *)));
    }
    nearest_distance = 1.0e8f;
    nearest = NULL;
    target = (JObj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, target = (JObj *)((char *)target + 0x15b0)) {
        if (target == object || (UAT(target, 0x1fc, u32) & 1) == 0 || (UAT(target, 0x1fc, u32) & 0x1000) == 0 ||
            UAT(target, 0x257, u8) != 0 || (UAT(target, 0x1f8, u8) & 1) != 0 || UAT(target, 0x9c5, i8) == 0x3b ||
            UAT(target, 0x9c5, i8) == 0x39 || UAT(target, 0x9c5, i8) == 0x3c ||
            (UAT(UAT(UAT(target, 0x54, char *), 0x24, char *), 0xf0, u32) & 0x8000) != 0 ||
            (CInfo[UAT(target, 0x9c5, i8)].flags & 0x8000) != 0 ||
            (UAT(object, 0x1140, JObj *) != NULL && target == UAT(object, 0x1140, JObj *))) {
            continue;
        }
        if (g_unk00935584 == 0 && (UAT(object, 0x1378, u32) & 0x1000) == 0 && (UAT(target, 0x1378, u32) & 0x1000) != 0 &&
            UAT(object, 0x150c, i16) != g_unk009087b8) {
            continue;
        }
        range = NuVecDistSqr(&UAT(target, 0x5c, nuvec_s), &UAT(object, 0x5c, nuvec_s), &delta);
        if (range < range2 && !(UAT(UAT(object, 0x1114, char *), 0x28, f32) > 0.0f && forward.x * delta.x + forward.z * delta.z < 0.0f)) {
            if (arc != 0) {
                u16 angle = NuAtan2D(UAT(target, 0x5c, nuvec_s).x - UAT(object, 0x5c, nuvec_s).x,
                                     UAT(target, 0x5c, nuvec_s).z - UAT(object, 0x5c, nuvec_s).z);
                i32 difference = RotDiff(UAT(object, 0x5a, u16), angle);
                if (difference < -arc || difference > arc) {
                    continue;
                }
            }
            if (range < nearest_distance) {
                nearest = target;
                nearest_distance = range;
            }
        }
    }
    g_unk009c45fc = nearest_distance;
    return nearest;
}

extern i32 g_unk00acc978;
extern f32 g_unk009c460c;
extern f32 g_unk00ac9384;
JObj *FUN_004be840(JObj *object, f32 range, i32 arc);
extern f32 g_unk009c45fc;

// from lb1 legogame/move_unk.cpp
static i32 FUN_004beb20(JObj *object, f32 range, i32 update_heading, i32 mode) {
    i32 searched = 0;
    i32 result = 0;
    object->force_target = NULL;
    object->blowup_target = 0;
    object->b9b0 = 0;
    if ((object->flags_1fc & 0x80) != 0 && mode == 0 && object->pad->input_magnitude > 0.0f) {
        object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
        if (object->force_target != NULL) {
            result = 1;
        }
        searched = 1;
    }
    if (g_unk00acc978 == 0 && object->force_target == NULL && object->nearest_opponent != NULL && object->nearest_opponent_metric < range) {
        object->force_target = object->nearest_opponent->owner;
        g_unk009c460c = object->nearest_opponent_metric;
        result = 1;
        goto finished;
    }
    if ((object->flags_1fc & 0x80) != 0) {
        if (!searched) {
            object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
        if (object->force_target == NULL) {
            object->blowup_target = (u32)GizmoBlowUpOpponent((GAMEOBJECT *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
            if (object->blowup_target != 0) {
                g_unk009c460c = g_unk00ac9384;
                result = 4;
                goto finished;
            }
            object->force_target = FUN_004be840(object, range, 0x2000);
            if (object->force_target != NULL) {
                g_unk009c460c = g_unk009c45fc;
                result = 2;
                goto finished;
            }
        }
        if (!result && !searched) {
            object->force_target = (JObj *)ObjOpponent((GAMEOBJECT *)object, range, 0.0f, 0, 0, 1);
            if (object->force_target != NULL) {
                result = 1;
            }
        }
    } else if ((object->flags_140c & 0x100) != 0 || object->use_action == 5) {
        object->blowup_target = (u32)GizmoBlowUpOpponent((GAMEOBJECT *)object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
        if (object->blowup_target != 0) {
            g_unk009c460c = g_unk00ac9384;
            result = 4;
        }
    }
finished:
    if (update_heading != 0 && object->force_target == NULL && object->pad->input_magnitude > 0.0f &&
        (object->flags_130c & 0x400000) != 0) {
        object->facing_angle = object->current_input_angle;
    }
    return result;
}

i32 Unk_InlineUser_004beb20(JObj *object, f32 range, i32 update_heading, i32 mode) {
    return FUN_004beb20(object, range, update_heading, mode);
}

extern i32 g_unk00acc978;
extern i32 g_unk009cb0d4;
extern i32 g_9cb06c;
extern i32 g_unk00942e54;
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_);
extern i32 DAT_00965618;
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
u32 FUN_0062f2e0(i32 idx, u32 mask);

extern i32 g_unk00965610;
extern f32 g_unk009c460c;

void PlayerItems_Consume(struct JObj *object, u8 amount);

// from lb1 legogame/move_unk.cpp
static void FUN_004bee00(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
        return;
    }
    if ((object->character_data->model_flags & 0x2000) != 0) {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 1, 0);
    } else {
        NewBuzzFrames((nupad_s *)object->pad->pad0[0], 2, 0);
    }
    object->b1328 = (u8)bolt_id;
    object->b131a = (u8)flags;
    object->flags_140c |= 0x2000;
    if (bolt != NULL) {
        object->b1329 = ((u8 *)bolt)[0xf2];
    }
    if (object->character_data->game_character->flags_148 & 0x10) {
        SetWeaponIn((gameobject_s *)object);
    }
    PlayerItems_Consume(object, 1);
}

i16 DefinedLocators_FindIX(char *name);

void FUN_004beed0(GameObject_s *object, u8 mode) {
    UAT(object, 0x9c5, u8) = 0x5d;
    UAT(object, 0x9c3, u8) = mode;
    if (UAT(UAT(UAT(object, 0x50, char *), 0xc, char *), 0x2c8, i32) != 0) {
        UAT(object, 0x9ba, i16) = 0xb2;
    } else {
        UAT(object, 0x9ba, i16) = UAT(object, 0x1598, i16);
    }
    UAT(object, 0x97c, f32) = 1e9f;
    UAT(object, 0x9c4, u8) = DefinedLocators_FindIX("right_backpack");
    if (UAT(object, 0x9c4, u8) != -1) {
        UAT(object, 0x9c4, u8) = UAT(UAT(object, 0x54, char *), 0x24, char *)[UAT(object, 0x9c4, u8) + 0x1b2];
    }
    UAT(object, 0x988, f32) = 1.0f;
    UAT(object, 0x9c3, u8) = 1;
    UAT(object, 0x9bc, i16) = StartupGameFlag0 != 0 ? 0x12d : 0x12b;
}

void Unk_InlineUser_004bee00(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
    FUN_004bee00(object, bolt, bolt_id, flags);
}

static void ShootThisFrame(GAMEOBJECT *object, i32 bolt_id, i32 flags) {
    if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != -1) {
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
        NewBuzzFrames(object->player.pad->bound_pad, 1, 0);
    } else {
        NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
    }
    object->portal_flags |= APIOBJECT_MADE_NOISE;
    object->player.quick_shoot_bolt_id = (i8)bolt_id;
    object->player.quick_shoot_flags = (u8)flags;
    if (object->character_data->game_character->put_weapon_away_on_shoot) {
        SetWeaponIn(object);
    }
    if (object->player.weapon.type != NULL && object->player.weapon.type->type == 2 && object->player.weapon.ammo > 0) {
        --object->player.weapon.ammo;
    }
}

// write it here

struct Unk4c1900Cfg {
    char pad0[0x68];
    i32 f68;
    i32 f6c;
    i32 f70;
};

struct Unk4c1900A {
    char pad0[0xc];
    Unk4c1900Cfg *c;
};

struct Unk4bfdf0 {
    char pad0[0x50];
    Unk4c1900A *a;
    char pad1[0x80 - 0x54];
    char f80[0x1dc - 0x80];
    f32 f1dc;
    f32 f1e0;
    char pad2[0x24c - 0x1e4];
    u8 f24c;
    i32 run();
};

extern "C" void FUN_005dbd90(void *, void *, f32, i32, f32);
AREA_DATA *PODSPRINT_ADATA = 0;
AREA_DATA *BOUNTYHUNTERPURSUIT_ADATA = 0;
AREA_DATA *DOGFIGHT_ADATA = 0;
AREA_DATA *BATTLEOVERCORUSCANT_ADATA = 0;
AREA_DATA *DEATHSTARBATTLE_ADATA = 0;
AREA_DATA *ANAKINSFLIGHT_ADATA = 0;
f32 avg_currentspeed_mul = 0;
void (*VehicleSlowdownCallback)(GAMEOBJECT *) = 0;

i32 SetObjTarget(GAMEOBJECT *object, GAMEOBJECT *target);

i32 SetPartTarget(GAMEOBJECT *object, PART *target);

static void FireCode(GAMEOBJECT *object, i32 pressed, i32 held, f32 fire_delay, i32 delay_pressed) {
    BOLTTYPE *bolt;
    GAMEOBJECT *target;
    GIZMOBLOWUP *blowup;
    PART *part;
    NUVEC origin;
    NUVEC direction;
    NUVEC lateral;
    NUVEC position;
    f32 range;
    f32 range_squared;
    f32 factor;
    f64 half_factor;
    i32 bolt_id;
    i32 target_mode;
    i32 angle;
    i32 player_index;
    i32 animation;
    i8 context;
    if (object->player.quick_shoot_timer > 0.0f) {
        object->player.quick_shoot_timer -= FRAMETIME;
    }
    if (BonusWinner != -1) {
        return;
    }
    context = object->player.character_context;
    if ((context != CHARACTER_CONTEXT_NONE && context != CHARACTER_CONTEXT_TURN && context != CHARACTER_CONTEXT_LOOP &&
         context != CHARACTER_CONTEXT_BARREL_ROLL) ||
        object->dead != 0) {
        return;
    }
    if (context == CHARACTER_CONTEXT_LOOP) {
        factor = 1.0f - object->player.context_timer / object->player.context_duration;
        if (factor > (f64)0.2f && factor < 0.666f) {
            return;
        }
    }
    if ((delay_pressed != 0 && object->player.quick_shoot_timer > 0.0f) ||
        (pressed == 0 && (held == 0 || !(object->player.quick_shoot_timer <= 0.0f)))) {
        return;
    }
    bolt_id = (object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) != 0 ? BoltType_FindIDByCreature(object, 0x15)
                                                                                   : BoltType_FindIDByCreature(object, 5);
    bolt = BoltType_FindByID(bolt_id, WORLD);
    target_mode = ((bolt->flags_60 >> 14) ^ 1) & 1;
    if ((object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        BoltSys->shoot_direction(object, &direction);
        range = BOLT_OVERRIDE_PLAYERBOLTSPEED != 0.0f && BOLT_OVERRIDE_PLAYERBOLTDURATION != 0.0f
                    ? BOLT_OVERRIDE_PLAYERBOLTSPEED * BOLT_OVERRIDE_PLAYERBOLTDURATION
                    : bolt->speed * bolt->lifetime;
        animation = object->player.context_animation;
        object->player.context_animation = ACTION_FIRE;
        range_squared = range * range;
        BoltSys->shoot_origin(object, &origin);
        if (WORLD->area != NULL && WORLD->area == BONUS_GUNSHIP_ADATA) {
            if (object->id == id_REPUBLICGUNSHIP || object->id == id_REPUBLICGUNSHIP_GREEN) {
                player_index = -1;
                if (player2 != NULL) {
                    if (object == player) {
                        player_index = 0;
                    } else if (object == player2) {
                        player_index = 1;
                    }
                }
                if (WORLD->current_level == BONUS_GUNSHIPB_LDATA) {
                    angle = player_index == 0   ? VehicleGunshipAngleBPlayer1
                            : player_index == 1 ? VehicleGunshipAngleBPlayer2
                                                : VehicleGunshipAngleBDefault;
                } else {
                    angle = player_index == 0   ? VehicleGunshipAngleAPlayer1
                            : player_index == 1 ? VehicleGunshipAngleAPlayer2
                                                : VehicleGunshipAngleADefault;
                }
                direction.y = direction.x = 0.0f;
                direction.z = 100.0f;
                NuVecRotateX(&direction, &direction, (angle << 16) / 360);
                NuVecRotateY(&direction, &direction, object->movement_facing_angle);
                NuVecAdd(&object->player.attack_target_position, &origin, &direction);
                object->player.attack_target_velocity = v000;
                object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
            }
        } else if ((bolt->flags_60 & 0x800) == 0 && (WORLD->area == NULL || WORLD->area != BATTLEOVERCORUSCANT_ADATA)) {
            target = TargetGameObject(object, &origin, &direction, range, range_squared, 0, target_mode, 0, bolt_id);
            if (target != NULL) {
                SetObjTarget(object, target);
                if (VehicleArea != 0 && (target->character_data->model_flags & CHARACTER_MODEL_VEHICLE) != 0) {
                    NuVecRotateY(&lateral, &v001, NuAtan2D(target->velocity.x, target->velocity.z) + 0x4000);
                    factor = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
                    half_factor = factor * 0.5;
                    factor = half_factor * bolt->lifetime;
                    position.x = target->collision_position.x + target->velocity.x * factor;
                    position.y = target->collision_position.y + target->velocity.y * factor;
                    position.z = target->collision_position.z + target->velocity.z * factor;
                    NuVecSub(&position, &position, &origin);
                    NuVecNorm(&position, &position);
                    NuVecScale(&position, &position, range);
                    NuVecAdd(&object->player.attack_target_position, &origin, &position);
                }
            } else if (!GizmoSys_SetBestBoltTarget(WORLD->gizmo_sys, WORLD, object, &origin, &direction, range, range_squared, target_mode,
                                                   0, bolt_id)) {
                blowup = GizmoBlowUp_Target(object, &origin, &direction, range, range_squared, target_mode, 0, bolt_id);
                if (blowup != NULL) {
                    SetGizmoBlowUpTarget(object, blowup);
                } else {
                    part = TargetPart(object, &origin, &direction, range, range_squared, target_mode, bolt_id);
                    if (part != NULL) {
                        SetPartTarget(object, part);
                    } else if ((bolt->flags_60 & BOLT_CONVERGE) != 0) {
                        object->player.attack_target_position.x = direction.x * range + origin.x + object->velocity.x * bolt->lifetime;
                        object->player.attack_target_position.z = direction.z * range + origin.z + object->velocity.z * bolt->lifetime;
                        object->player.attack_target_position.y =
                            object->movement_mode == 4 ? direction.y * range + origin.y + object->velocity.y * bolt->lifetime : origin.y;
                        object->player.attack_target_velocity = v000;
                        object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
                    }
                }
            }
        }
        object->player.context_animation = animation;
    }
    ShootThisFrame(object, bolt_id, 3);
    object->player.quick_shoot_timer = fire_delay;
    object->player.bolt_fire_phase = object->player.bolt_fire_phase == 0;
}

static void SmartBombCode(GAMEOBJECT *object) {
    i32 old_phase;
    f32 sign;
    GAMEOBJECT *self = object; /* the timer goes through this copy: read through object, VC8 swaps the fadd operands */
    if (!Cheat_IsOn(20) || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) == 0 ||
        (object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 || InCollectList_Index(object->id, NULL, 0) == -1) {
        self->player.combo_input_timer = 0.0f;
        return;
    }
    if (self->player.combo_input_timer == 0.0f) {
        if ((object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
            self->player.combo_input_timer += FRAMETIME;
        }
        return;
    }
    if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) == 0) {
        return;
    }
    old_phase = (i32)((f64)self->player.combo_input_timer / (f64)0.2f);
    self->player.combo_input_timer += FRAMETIME;
    if (self->player.combo_input_timer >= 2.0f) {
        self->player.combo_input_timer = 0.0f;
        AddExplosion(&object->collision_position, (f32)((f64)AreaPickupScale * 7.5), 1.0f, NULL, -1,
                     EXPLOSION_HITS_CHARACTERS | EXPLOSION_KILLS | EXPLOSION_SPARES_PLAYERS);
        NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
        sign = qrand() < 0x8000 ? -1.0f : 1.0f;
        GameCam_Judder(GameCam, (f32)((f64)sign * 1.5), 2, NULL);
        GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
        PlaySfx("Explode1", NULL);
    } else {
        PlaySfxAndSetVolume("JForceUse", NULL, (f32)((f64)self->player.combo_input_timer * 3.0 * 0.5));
        if ((i32)((f64)self->player.combo_input_timer / (f64)0.2f) != old_phase) {
            NewBuzzFrames(object->player.pad->bound_pad, 2, 0);
        }
    }
}

void DodgemCode(GAMEOBJECT *object);

void DisorientateCode(GAMEOBJECT *object, NUVEC *target, f32 distance);

static void ShieldCode(GAMEOBJECT *object) {
    f32 target = 0.0f;
    f32 previous;
    i32 animation;
    if (object->player.shield_hitpoints > 0) {
        if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
            target = VehicleShieldTarget;
        } else {
            animation = CurrentAnim(&object->anim_packet);
            if ((object->ground_flags != 0 || object->player.ground_contact_grace_timer > 0.0f) && animation != ACTION_NONE &&
                animation != ACTION_RUN && animation != ACTION_OPEN && animation != ACTION_FALL && animation != ACTION_SLIDE &&
                object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED &&
                object->player.character_context != CHARACTER_CONTEXT_FLATTEN) {
                target = 1.0f;
            }
        }
    }
    previous = object->player.shield_scale;
    object->player.shield_scale = SeekLinearF(object->player.shield_scale, target, FRAMETIME * 5.0);
    if ((previous == 0.0f && object->player.shield_scale > 0.0f) || (previous == 1.0f && object->player.shield_scale < 1.0f)) {
        PlaySfx("DDekaShOn", &object->collision_position);
    }
}

f32 CurrentSpeed = 10.0f;
extern CHARACTER_CONTEXT_INFO *CInfo;
CHARACTER_CONTEXT_INFO PCContextInfoTable[117] = {
    {"NoContext", -1, 0x1000},
    {"Jump", -1, 0x8001000000ULL},
    {"LandJump", -1, 0x15},
    {"LandJump2", -1, 0x15},
    {"LandFlip", -1, 0x15},
    {"LandComboJump", -1, 0x15},
    {"Combo", -1, 0x100800010ULL},
    {"WeaponIn", -1, 0x1013},
    {"WeaponOut", -1, 0x1013},
    {"Force", -1, 0x222},
    {"ComboRotate", -1, 0x11},
    {"Shoot", -1, 0x11},
    {"Interface", -1, 0x33},
    {"Block", -1, 0x4000010},
    {"LandLunge", -1, 0x800011},
    {"LandSlam", -1, 0x800011},
    {"Teleport", -1, 0xc000009b3ULL},
    {"Swipe", -1, 0x800010},
    {"Tube", -1, 0x408},
    {"ForceThrow", -1, 0x12},
    {"HoverUp", -1, 0x30},
    {"Rocket", -1, 0x11},
    {"TakeHit", -1, 0x10000031},
    {"Zap", -1, 0x11},
    {"Deactivated", -1, 0x10200031},
    {"Hold", -1, 0x4000010},
    {"LandSpecial", -1, 0x15},
    {"Communicate", -1, 0x33},
    {"ForcePush", -1, 0x2},
    {"ForcePushed", -1, 0x231},
    {"ForceDeflect", -1, 0x2},
    {"Frozen", -1, 0x10b},
    {"BigJump", -1, 0x2400111},
    {"BackFlip", -1, 0x91},
    {"Recoil", -1, 0x9},
    {"ForcedBack", -1, 0x8},
    {"DropIn", -1, 0x40113},
    {"DropOut", -1, 0x40113},
    {"Dodge", -1, 0x100000092ULL},
    {"Punch", -1, 0x100010032ULL},
    {"Push", -1, 0x2030},
    {"PushSpinner", -1, 0x3010},
    {"LandCombatRoll", -1, 0xb4},
    {"Turn", -1, 0x190},
    {"Doomed", -1, 0x400110},
    {"Launch", -1, 0x0},
    {"BuildIt", -1, 0x10},
    {"ThrowDetonator", -1, 0x33},
    {"Grabbed", -1, 0x13},
    {"SpecialMoveVictim", -1, 0x80000033},
    {"Roll", -1, 0x1000000010ULL},
    {"UnRoll", -1, 0x1000000013ULL},
    {"Slide", -1, 0x40000030},
    {"BeenDragged", -1, 0x0},
    {"ZipDown", -1, 0x30},
    {"Loop", -1, 0x190},
    {"Poo", -1, 0x33},
    {"Grab", -1, 0x33},
    {"Eaten", -1, 0x60020933},
    {"BarrelRoll", -1, 0x190},
    {"BeenTakenOver", -1, 0x600209b0},
    {"GetIn", -1, 0x60400130},
    {"Flatten", -1, 0x33},
    {"Buck", -1, 0x33},
    {"Eat", -1, 0x33},
    {"Disorientate", -1, 0x100},
    {"Activate", -1, 0x200033},
    {"ZappedByFloor", -1, 0x31},
    {"Climb", -1, 0x8000000431ULL},
    {"Tightrope", -1, 0x4000080431ULL},
    {"WallShuffle", -1, 0x8000003031ULL},
    {"Grapple", -1, 0x40000430},
    {"ZipUp", -1, 0x40000430},
    {"PlaceDetonator", -1, 0x33},
    {"PickUpDetonator", -1, 0x31},
    {"PullLever", -1, 0x131},
    {"Float", -1, 0x4200000030ULL},
    {"Signal", -1, 0x4000433},
    {"Batarang", -1, 0x8000033},
    {"Hang", -1, 0xc000080430ULL},
    {"Glide", -1, 0x430},
    {"Catch", -1, 0x13},
    {"Techno", -1, 0x80000031},
    {"AttractoTarget", -1, 0x4000033},
    {"AttractoDeposit", -1, 0x33},
    {"Sonar", -1, 0x33},
    {"LedgeTerrain", -1, 0x8000080431ULL},
    {"Transform", -1, 0x33},
    {"WallJumpWait", -1, 0x2431},
    {"SuperCarry", -1, 0x33},
    {"PushObstacle", -1, 0x3010},
    {"Stunned", -1, 0x10000031},
    {"Ledge", -1, 0xe000000431ULL},
    {"Security", -1, 0x133},
    {"Ballooning", -1, 0x100010},
    {"ThrowQuick", -1, 0x33},
    {"DieAir", -1, 0x80b1},
    {"DieGround", -1, 0x80b1},
    {"PickingUpHat", -1, 0x33},
    {"Whip", -1, 0x100000033ULL},
    {"NetWait", -1, 0x23},
    {"DigIt", -1, 0x10},
    {"RoofHang", -1, 0x0},
    {"ThrowPlayeritem", -1, 0x33},
    {"Phobia", -1, 0x10},
    {"DoorTeleport", -1, 0x10},
    {"Puzzle", -1, 0x84000831},
    {"MindControl", -1, 0x84000033},
    {"GrappleBatarang", -1, 0x8000433},
    {"GrappleCatch", -1, 0x8000433},
    {"InBarrel", -1, 0x1000000030ULL},
    {"TightropeBatarang", -1, 0x4000080433ULL},
    {"TightropeCatch", -1, 0x4000080433ULL},
    {"wheelie", -1, 0x10},
    {"ZappedByFloor", -1, 0x33},
    {"RideObject", -1, 0x402000933ULL},
    {"AIScriptAnimation", -1, 0x2000932},
};
i32 getvehiclehoverheight_hothbattlehack = 0;
f32 VehicleLaunchHoverOffset = 0;
i32 ForcePush_SuperMindTrick = 0;
i32 VehicleGunshipAngleBPlayer2 = 0;

static i32 DeactivatedZapFilter(GAMEOBJECT *owner, GAMEOBJECT *target) {
    i8 context;
    u32 flags;
    if (!ZapTarget(target) || (owner != NULL && target == owner) || target->player_index != -1 ||
        (target->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(target)) {
        return 0;
    }
    flags = target->character_data->game_character->flags_090;
    if ((flags & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    context = target->player.character_context;
    if (context == CHARACTER_CONTEXT_GET_IN || context == CHARACTER_CONTEXT_TELEPORT || context == CHARACTER_CONTEXT_ZIP_UP ||
        context == 0x68) {
        return 0;
    }
    return (flags & CHARACTER_RUNTIME_GHOST) == 0;
}

static void DeactivatedCode(GAMEOBJECT *object) {
    i32 controlled = 0;
    i32 i;
    i32 kind;
    i32 count;
    i32 selected;
    i32 valid;
    f32 duration;
    f32 range;
    f32 *playing;
    GAMEOBJECT *targets[10];
    GAMEOBJECT *candidate;
    GAMEOBJECT *target;
    GAMEOBJECT *player;
    if (object->player.character_context == CHARACTER_CONTEXT_ACTIVATE) {
        if (AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        object->player.context_duration += FRAMETIME;
        object->player.context_timer -= FRAMETIME;
        if (object->player.context_timer <= 0.0f) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
        return;
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_ONLY_ACTIVE_WHEN_TAKEN_OVER) != 0) {
        for (i = 0; i < 8; ++i) {
            player = Player[i];
            if (player != NULL && player->player.character_context == CHARACTER_CONTEXT_TECHNO && player->player.techno != NULL &&
                player->player.techno->controlled_object == object) {
                controlled = 1;
            }
        }
        if (controlled || object->player.takeover_source != NULL || (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                ActivatePlayer(object);
            }
        } else if (object->player.character_context != CHARACTER_CONTEXT_BUCK && object->player.character_context != 0x4b) {
            if (object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED) {
                object->player.context_timer = 1000000000.0f;
            } else {
                DeactivatePlayer(object, 1000000000.0f, NULL);
            }
        }
    }
    if (object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED) {
        return;
    }
    playing = NULL;
    if (object->character_model->model_data_b[object->player.context_animation] != NULL) {
        playing = AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0);
        if (playing == NULL) {
            return;
        }
    }
    object->player.context_duration = object->player.context_duration + FRAMETIME;
    if (playing != NULL) {
        if (object->player.context_animation == ACTION_DEACTIVATE) {
            if (object->player.context_duration >= AnimDuration(object->id, 0x81, 0.0f, 0.0f, 1)) {
                if (object->character_model->model_data_b[0x41] == NULL) {
                    ActivatePlayer(object);
                    return;
                }
                object->player.context_animation = ACTION_DEACTIVATED;
                if (object->player.context_timer != 1000000000.0) {
                    object->player.context_timer -= object->player.context_duration;
                }
                object->player.context_duration = 0.0f;
            }
        } else if ((object->character_model->animation_configs[object->player.context_animation]->flags & CHARANIM_CYCLE) == 0 &&
                   object->player.context_duration >= AnimDuration(object->id, object->player.context_animation, 0.0f, 0.0f, 1)) {
            ActivatePlayer(object);
            return;
        }
    }
    if (object->player.context_timer != 1000000000.0 && object->player.context_duration > object->player.context_timer) {
        ActivatePlayer(object);
    } else if ((object->character_data->model_flags & CHARACTER_MODEL_PROTOCOL) != 0) {
        SetProtocolDroidDeactivatedAction(object);
    }
    if (!(object->player.context_hover_target_y > 0.0f)) {
        return;
    }
    object->player.context_hover_target_y -= FRAMETIME;
    if (!(object->player.context_hover_target_y <= 0.0f)) {
        return;
    }
    if (object->player.action_movement_state == 2) {
        range = 3.0f;
        kind = 2;
        duration = DEACTIVATEDTIME;
    } else {
        if (!ForcePush_SuperMindTrick || object->player.action_movement_state != 1) {
            return;
        }
        range = 1.0f;
        kind = 1;
        duration = 5.0f;
    }
    range *= range;
    count = 0;
    candidate = Obj;
    for (i = 0; i < HIGHGAMEOBJECT && count < 10; ++i, ++candidate) {
        target = candidate;
        valid = 0;
        if (kind == 1) {
            valid = DeactivatedMindTrickFilter(target, object);
        } else if (kind == 2) {
            valid = DeactivatedZapFilter(object, target);
        }
        if (valid != 0 && NuVecDistSqr(&target->collision_position, &object->collision_position, NULL) < range) {
            targets[count++] = target;
        }
    }
    if (count > 1) {
        selected = qrand() / (0xffff / count + 1);
    } else if (count == 1) {
        selected = 0;
    } else {
        selected = -1;
    }
    if (selected == -1) {
        return;
    }
    target = targets[selected];
    if (DeactivatePlayer(target, duration, NULL)) {
        target->player.action_movement_state = (u8)kind;
        target->player.context_variant_flags =
            (target->player.context_variant_flags & ~0x100) | (object->player.context_variant_flags & 0x100);
        if (target->player.action_movement_state == 2) {
            PlaySfx("R2Zap", &object->collision_position);
            AddGameDebris(WORLD->game_debris_sys, ((target->player.context_variant_flags >> 8) & 1) != 0 ? 1 : 3,
                          &target->collision_position);
            GameCam_HitJudder();
        }
        target->player.context_hover_target_y = (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.3f + 0.2f);
        if (target->id == id_JAWA) {
            PlaySfx("Jawa_Dizzy", &target->collision_position);
        }
    }
}

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;
f32 VehicleZamSmokeRate = 10.0f;
f32 VehicleShieldTarget = 5.0f;

void Unk_InlineUser_004db430(GAMEOBJECT *object) {
    GAMEPAD *pad = object->player.pad;
    PLAYERCHARACTERCONFIG *character;
    NUVEC position;
    f32 hover;
    f32 random;
    i32 effect;
    i32 count;
    if (FreePlay != 0 && WORLD->area != NULL && WORLD->area == PODSPRINT_ADATA) {
        Move_POD(object);
        return;
    }
    KeepWeaponOut(object);
    DropInOutCode(object);
    if (object->player.flags_e20 & APIOBJECT_UPDATE_SKIPPED) {
        return;
    }
    character = object->character_data->game_character;
    if ((character->flags_094 & CHARACTER_OPTION_LIFT_HOVER) == 0) {
        if (character->variant == 0x15) {
            ApplyGravity(object, NULL, FindGunshipHoverHeight(object), 8.0f, NULL);
        } else {
            if (character->hover_height > 0.0f) {
                hover = GetVehicleHoverHeight(object, NULL);
                if (hover != 0.0f || getvehiclehoverheight_hothbattlehack != 0) {
                    ApplyGravity(object, NULL, hover, 10.0f, NULL);
                    goto gravity_done;
                }
            }
            hover = object->player.character_context != CHARACTER_CONTEXT_DEACTIVATED ? object->character_data->game_character->hover_height
                                                                                      : 0.0f;
            ApplyGravity(object, NULL, hover, 8.0f, NULL);
        }
    }
gravity_done:
    DeactivatedCode(object);
    if (object->id == id_SNOWMOB) {
        Buck_MoveCode(object, pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL));
    } else if (object->id == id_ZAMSSPEEDER && WORLD->current_level == BOUNTYHUNTERPURSUITE_LDATA &&
               object->current_hp < object->max_hitpoints) {
        effect = WORLD->game_debris_sys->entries[134].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(VehicleZamSmokeRate, FRAMETIME) * ((object->max_hitpoints - object->current_hp) / 2);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    character = object->character_data->game_character;
    if (character->hover_height > 0.0f && (character->flags_090 & CHARACTER_RUNTIME_HAS_NO_TURN) == 0) {
        LoopCode(object, pad->buttons_pressed & GAMEPAD_JUMP, pad->buttons_held & GAMEPAD_JUMP, pad, 1);
        TurnCode(object, 0, pad);
        DisorientateCode(object, NULL, 225.0f);
    }
    if ((object->character_data->model_flags & CHARACTER_MODEL_CAN_FIRE) &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_NO_SHOOT) == 0) {
        if (object->id != id_STAP && object->id != id_STAP2) {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.15f, 0);
        } else if (object->character_model->model_data_b[0x16] != NULL) {
            ShootCode(object, object->player.pad->buttons_pressed & GAMEPAD_ACTION, 0, 0, 0, 1);
        } else {
            FireCode(object, pad->buttons_pressed & GAMEPAD_ACTION, pad->buttons_held & GAMEPAD_ACTION, 0.25f, 1);
        }
    }
    if (WORLD->current_level == DOGFIGHTA_LDATA) {
        CatchUpCode(object, 0.01f, 2.0f, 0);
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_DRAG_BOMBS) {
        CableCode(object, pad->buttons_pressed & GAMEPAD_SPECIAL, 0.5f);
    }
    if (WORLD->area != NULL && (WORLD->area->flags & AREAFLAG_VEHICLE_AREA) && (object->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) &&
        (TractorBeamEnabled || object->player.powerup_time > 0.0f)) {
        TractorBeamCode(object);
    }
    VehicleThrust(object);
    VehicleLaunch(object);
    FloatCode(object);
    TorpedoCode(object, pad->buttons_held & GAMEPAD_SPECIAL, 0.5f);
    if (object->id == id_ZAMSSPEEDER && WORLD->area != NULL && WORLD->area == BOUNTYHUNTERPURSUIT_ADATA) {
        ShieldCode(object);
    }
    SmartBombCode(object);
    AwkwardShapeCode(object, 0);
    EngineNoiseCode(object, object->player.character_context == CHARACTER_CONTEXT_DEACTIVATED);
    if (((((object->flags_1fc_word >> 7) & 1) && object->current_hp == 1) ||
         (((object->flags_1fc_word >> 7) & 1) == 0 && object->current_hp < 2)) &&
        object->character_data->game_character->variant == CHARVARIANT_TIE &&
        (object->character_data->model_flags & CHARACTER_MODEL_MINIKIT) == 0) {
        effect = WORLD->game_debris_sys->entries[96].effect;
        if (effect != -1) {
            count = ParticlesPerSecond(50.0f, FRAMETIME);
            while (count > 0) {
                random = (f32)(qrand() * (f64)(1.0f / 65535.0f));
                position.x = object->collision_position.x + (object->initial_position.x - object->collision_position.x) * random;
                position.y = object->collision_position.y + (object->initial_position.y - object->collision_position.y) * random;
                position.z = object->collision_position.z + (object->initial_position.z - object->collision_position.z) * random;
                AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
                --count;
            }
        }
    }
    if (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAR_WHEELS) {
        if (Cheat_IsOn(7) && (pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL))) {
            GameAudio_PlaySfx(0x4b, &object->collision_position, 0, 0);
        }
        object->joint_overrides[0].rotation.x = 0.0f;
        object->joint_overrides[0].joint_index = 0;
        object->joint_overrides[0].flags = 1;
        object->joint_overrides[0].rotation.y =
            (f32)(-(f64)RotDiff(object->previous_movement_angle, object->movement_angle) * PCAtan2RadianScale / (6.0 * (f64)FRAMETIME));
        object->joint_overrides[0].rotation.z = 0.0f;
        object->joint_overrides[1] = object->joint_overrides[0];
        object->joint_overrides[1].joint_index = 1;
        object->joint_override_count = 2;
    }
    if (object->player_index == -1 && (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) &&
        object->character_model->model_data_b[0x2a] != NULL &&
        (object->character_data->game_character->flags_094 & CHARACTER_OPTION_HAS_GRAPPLE)) {
        Grapple_AddDynamic(object, 0);
    }
    if (object->id == id_DODGEM) {
        DodgemCode(object);
    }
    if (GizmoBlowupCheckProximity(WORLD, object) != 0 && VehicleSlowdownCallback != NULL) {
        VehicleSlowdownCallback(object);
    }
}
