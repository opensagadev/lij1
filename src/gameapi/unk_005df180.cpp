// gameapi/unk_005df180.cpp: ported from lb1.
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u32 g_unk00935634 = 32;

f32 Unk_InlineUser_005deb70(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_005deb90(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_005dec30(i32 angle) {
    return NuCosApprox(angle);
}

void SurfaceMaskOn(u32 *surface_mask) {
    *surface_mask = 0x20;
}

void SurfaceMaskOff(u32 *surface_mask) {
    *surface_mask = 0;
}

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkacc30c;
extern u32 g_unkacc310;

extern u32 ClimbTypes[][7];

void FUN_005dec80() {
    u32 i;
    LAYER_HOVERIGNORE = 0x10;
    g_unkacc30c = 0;
    g_unkacc310 = 0;
    for (i = 0; i < 32; ++i) {
        i32 surface_bit = 1 << i;
        if (ClimbTypes[i][0] & 4) {
            g_unkacc30c |= surface_bit;
        } else {
            g_unkacc310 |= surface_bit;
        }
    }
}

struct SurfaceObjView {
    u8 pad0[0x54 - 0x0];
    char *character_data;
    u8 pad58[0x5c - 0x58];
    nuvec_s position;
    u8 pad68[0x21c - 0x68];
    f32 floor_height;
    f32 water_height;
    f32 roof_height;
    u8 pad228[0x24f - 0x228];
    i8 ground_layer;
    i8 roof_surface_id;
    u8 jump_animation_state;
    u8 in_water;
    u8 water_intersects;
    u8 pad254[0x12a8 - 0x254];
    u8 raw_surface_id;
    u8 pad12a9[0x1394 - 0x12a9];
    u32 flags1418_0 : 28;
    u32 flag_surface6 : 1;
    u32 flags1418_29 : 3;
    u8 pad1398[0x13b0 - 0x1398];
    nuvec_s surface_normal;
    nuvec_s water_normal;
    u8 pad13c8[0x14ac - 0x13c8];
    f32 reflection_height;
    u8 pad14b0[0x1500 - 0x14b0];
    i16 shadow_pitch;
    i16 tilt_target_pitch;
    i16 tilt_target_roll;
    u8 pad1506[0x1514 - 0x1506];
    i16 terrain_platform_id;
    u8 pad1516[0x151f - 0x1516];
    u8 reflection_enabled;
};

extern "C" i32 ShadowInfo(void);

extern "C" i32 NewShadowOnPlatform(void);
extern "C" nuvec_s v010;
extern "C" nuvec_s ShadNorm;
extern "C" f32 EShadY;
extern "C" i32 EShadowInfo(void);
extern "C" i32 VehicleArea;
extern u32 g_unk00acc314;
extern u32 g_unk00935634;
extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" nuvec_s EShadNorm;
extern u16 temp_xrot;
extern i16 temp_zrot;
extern "C" f32 ShadRoofY;
extern "C" i32 ShadowRoofInfo(void);
extern void *g_unk00acc318;

// from lb1 gameapi/unk_005f8a40.cpp
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height) {
    SurfaceObjView *object = (SurfaceObjView *)game_object;
    i32 raw_surface;
    i32 surface_index;

    if (floor_height != 2000000.0) {
        surface_index = ShadowInfo();
        raw_surface = surface_index;
        if (surface_index < 0 || surface_index >= 32) {
            surface_index = 0;
        }
        object->reflection_enabled = 2;
        if ((*(u32 *)(*(char **)(object->character_data + 0x24) + 0xf0) & 0x8000) == 0 && (ClimbTypes[surface_index][0] & 2) != 0) {
            object->reflection_height = floor_height;
        } else {
            object->reflection_height = 2000000.0f;
        }
        object->terrain_platform_id = (i16)NewShadowOnPlatform();
    } else {
        surface_index = 0;
        raw_surface = 0;
        object->reflection_height = 2000000.0f;
        object->reflection_enabled = 0;
        object->terrain_platform_id = -1;
    }

    if (update_fields != 0) {
        object->raw_surface_id = (u8)raw_surface;
        if (object->floor_height == 2000000.0) {
            object->jump_animation_state = (u8)surface_index;
            object->surface_normal = v010;
        } else {
            object->jump_animation_state = (u8)surface_index;
            object->surface_normal = ShadNorm;
        }
    }

    object->water_height = EShadY;
    if (object->water_height != 2000000.0) {
        object->ground_layer = (i8)EShadowInfo();
        if (VehicleArea != 0 && BonusArea != 0 && (object->ground_layer == 7 || object->ground_layer == 16)) {
            object->water_height = 2000000.0f;
            object->ground_layer = -1;
            object->water_normal = v010;
            object->tilt_target_pitch = 0;
            object->tilt_target_roll = 0;
        } else {
            if (object->ground_layer < 0 || object->ground_layer >= 17) {
                object->ground_layer = 0;
            }
            object->ground_layer &= ~((u8)g_unk00acc314 | (u8)g_unk00935634 | 0x40);
            FindAnglesZX(&EShadNorm, 0, 0);
            object->water_normal = EShadNorm;
            FindAnglesZX(&object->water_normal, 0, 0);
            object->tilt_target_pitch = temp_xrot;
            object->tilt_target_roll = temp_zrot;
        }
    } else {
        object->ground_layer = -1;
        object->water_normal = v010;
        object->tilt_target_pitch = 0;
        object->tilt_target_roll = 0;
    }

    object->roof_height = ShadRoofY;
    if (object->roof_height != 2000000.0) {
        object->roof_surface_id = (i8)ShadowRoofInfo();
        if (object->roof_surface_id < 0 || object->roof_surface_id >= 32) {
            object->roof_surface_id = 0;
        }
    } else {
        object->roof_surface_id = -1;
    }

    if ((*(void (*(*))(GameObject_s *obj)) & g_unk00acc318) != 0) {
        (*(void (*(*))(GameObject_s *obj)) & g_unk00acc318)(game_object);
    }
}

struct WORLDINFO_s;
struct gameobject_s;

struct WorldBelt {
    u8 pad0[0x12c];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x5288 - 0x130];
    u32 belt_active; // 0x5288
};

extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);

extern "C" i32 SetObjOnSurface(GameObject_s *object, i32 mode) {
    f32 y;
    i32 placed = 0;
    if (object->f21c != 2000000.0 && (((WorldBelt *)WorldInfo_CurrentlyActive())->current_level->flags & 0x40000) == 0) {
        if (mode == 2) {
            y = (f64)object->collision_min.y - (f64)object->bottom1524 * object->scale + 0.10000000149011612;
            object->position.y = y;
            object->v98.y = y;
            object->v80.y = y;
        }
        if (mode == 0 || !((f64)object->position.y + (f64)object->bottom1524 * object->scale > (f64)object->f21c + 0.10000000149011612)) {
            y = (f64)object->f21c - (f64)object->bottom1524 * object->scale + 0.10000000149011612;
            object->position.y = y;
            object->v98.y = y;
            object->v80.y = y;
            placed = 1;
        }
        object->velocity.y = -1.0f;
    }
    return placed;
}

i32 Conveyor_AdjustSpeed(NUVEC *velocity) {
    WorldBelt *world = (WorldBelt *)WorldInfo_CurrentlyActive();
    if (world != NULL && world->belt_active != 0) {
        velocity->x += world->current_level->conveyor_x_speed;
        velocity->z += world->current_level->conveyor_z_speed;
    }
    return 0;
}

i32 UnderWater(gameobject_s *object_) {
    GameObject_s *object = (GameObject_s *)object_;
    return (object->b24f == 1 || object->b24f == 9) && object->v80.y <= object->f220;
}

i32 IntersectWater(gameobject_s *object_) {
    GameObject_s *object = (GameObject_s *)object_;
    if (object->b24f != 1 && object->b24f != 9) {
        return 0;
    }
    if (object->collision_max.y < object->f220) {
        return 0;
    }
    if (object->collision_min.y > object->f220) {
        return 0;
    }
    return 1;
}

// Named entries; the code that only needs friction and flags addresses the tables from there on (TERRSURFACE_s).
struct TERRSURFACENAMED {
    char name[16]; // 0x00
    f32 friction;  // 0x10
    u32 flags;     // 0x14
    i16 sfx;       // 0x18
    i16 pad1a;
};

TERRSURFACENAMED SurfaceTypes[32] = {{"default", 1.0f, 0, -1},
                                     {"kill", 1.0f, 65, -1},
                                     {"reflect", 1.0f, 2, -1},
                                     {"shadow", 1.0f, 8, -1},
                                     {"climb", 1.0f, 0x10000, -1},
                                     {"magnet", 1.0f, 0x10400, -1},
                                     {"hack", 1.0f, 0, -1},
                                     {"deflecto", 1.0f, 2048, -1},
                                     {"alwaysterrain", 1.0f, 0, -1},
                                     {"trampoline", 1.0f, 0x40000, -1},
                                     {"shadowreflect", 1.0f, 10, -1},
                                     {"killreflect", 1.0f, 67, -1},
                                     {"spark", 1.0f, 16, -1},
                                     {"spark2", 1.0f, 16, -1},
                                     {"misc1", 1.0f, 0, -1},
                                     {"phobiakill", 1.0f, 0x80040, -1},
                                     {"slippy", 0.1f, 1088, -1},
                                     {"pushslippy", 0.2f, 0x20002, -1},
                                     {"shield", 1.0f, 81, -1},
                                     {"grabber", 1.0f, 512, -1},
                                     {"nowallshuffle", 1.0f, 0x800000, -1},
                                     {"grabberreflect", 1.0f, 514, -1},
                                     {"unsafe", 1.0f, 64, -1},
                                     {"damage", 1.0f, 192, -1},
                                     {"misc3", 1.0f, 0, -1},
                                     {"detonator", 1.0f, 4160, -1},
                                     {"endhover", 1.0f, 0, -1},
                                     {"detonatorslippy", 1.0f, 5184, -1},
                                     {"conveyor", 1.0f, 256, -1},
                                     {"unsafeconveyor", 1.0f, 320, -1},
                                     {"spinforwards", 1.0f, 64, -1},
                                     {"spinbackwards", 1.0f, 64, -1}};
TERRSURFACENAMED g_unk009359b8[17] = {{"default", 1.0f, 0, -1},        {"water", 2.0f, 0, -1},          {"ignoreweapons", 2.0f, 0, -1},
                                      {"kill", 1.0f, 1, -1},           {"snow", 1.0f, 0, -1},           {"upkill", 1.0f, 32, -1},
                                      {"mudkill", 1.0f, 1, -1},        {"hover", 1.0f, 0, -1},          {"push", 1.0f, 0, -1},
                                      {"swamp", 1.0f, 0, -1},          {"misc1", 1.0f, 0, -1},          {"misc2", 1.0f, 0, -1},
                                      {"misc3", 1.0f, 0, -1},          {"phobia1", 1.0f, 0x100000, -1}, {"phobia2", 1.0f, 0x200000, -1},
                                      {"phobia3", 1.0f, 0x400000, -1}, {"hover2", 1.0f, 0, -1}};
i32 g_unk00935b94 = 0;

static u8 *g_unk00acc31c = 0;
static u8 *g_unk00acc320 = 0;

extern "C" f32 FRAMETIME;

void Surface_Deflect(NUVEC *normal, NUVEC *movement, NUVEC *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}

i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(SurfaceTypes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(g_unk009359b8[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// from lb1 gameapi/unk_005f8a40.cpp
u32 SurfaceBit_FindByName(char *name) {
    if (NuStrICmp(name, "kill") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "reflect") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "dust") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "shadow") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "ripple") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "upkill") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "unsafe") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "damage") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "conveyor") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "grabber") == 0) {
        return 0x200;
    }
    if (NuStrICmp(name, "slippy") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "deflecto") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "detonator") == 0) {
        return 0x1000;
    }
    if (NuStrICmp(name, "instantpush") == 0) {
        return 0x2000;
    }
    if (NuStrICmp(name, "killnondroids") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "killnonparty") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "climb") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "pushslippy") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "trampoline") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "phobiakill") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "phobia1") == 0) {
        return 0x100000;
    }
    if (NuStrICmp(name, "phobia2") == 0) {
        return 0x200000;
    }
    if (NuStrICmp(name, "phobia3") == 0) {
        return 0x400000;
    }
    if (NuStrICmp(name, "nowallshuffle") == 0) {
        return 0x800000;
    }
    if (NuStrICmp(name, "shop") == 0) {
        return 0x1000000;
    }
    if (NuStrICmp(name, "customiser") == 0) {
        return 0x2000000;
    }
    if (NuStrICmp(name, "missions") == 0) {
        return 0x4000000;
    }
    if (NuStrICmp(name, "levels") == 0) {
        return 0x8000000;
    }
    if (NuStrICmp(name, "characters") == 0) {
        return 0x10000000;
    }
    if (NuStrICmp(name, "cutscenes") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "extras") == 0) {
        return 0x40000000;
    }
    return NuStrICmp(name, "codes") == 0 ? 0x80000000 : 0;
}

void CopyTables_005df5c0(u8 **cursor) {
    u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
    *cursor = p;
    g_unk00acc31c = p;
    PCByteCopy(p, SurfaceTypes, 0x380);
    p = (u8 *)(((u32)*cursor + 0x383) & ~3);
    *cursor = p;
    g_unk00acc320 = p;
    PCByteCopy(p, g_unk009359b8, 0x1dc);
    *cursor += 0x1dc;
}

extern u8 *g_unk00acc31c;
extern u8 *g_unk00acc320;

struct Fpar005df610 {
    char pad0[0x910];
    char *word; // 0x910
};

nufpar_s *NuFParCreateMem(char *name, char *buffer, i32 size);
int NuFParGetLine(nufpar_s *parser);
int NuFParGetWord(nufpar_s *parser);
void NuMemCpy(void *destination, const void *source, u32 count);
f32 NuFParGetFloat(nufpar_s *parser);
i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
void NuFParDestroy(nufpar_s *parser);

// from lb1 gameapi/unk_005f8a40.cpp
void Surfaces_ConfigureOverrides(char *world, char *buffer) {
    bool have_tables = g_unk00acc31c != 0;
    *(char **)(world + 0x5314) = 0;
    *(char **)(world + 0x5318) = 0;
    if (!have_tables || g_unk00acc320 == 0) {
        return;
    }
    Fpar005df610 *fp = (Fpar005df610 *)NuFParCreateMem("terrain", buffer, 0xffff);
    if (fp == 0) {
        return;
    }
    for (i32 line = NuFParGetLine((nufpar_s *)fp); line != 0; line = NuFParGetLine((nufpar_s *)fp)) {
        if (NuFParGetWord((nufpar_s *)fp) == 0) {
            continue;
        }
        char *ent = 0;
        if (NuStrICmp(fp->word, "surface") == 0) {
            if (NuFParGetWord((nufpar_s *)fp) == 0) {
                continue;
            }
            i32 idx = FindNameInTable(fp->word);
            u8 *tbl = g_unk00acc31c;
            if (idx == -1) {
                continue;
            }
            if (*(char **)(world + 0x5314) == 0) {
                u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
                *(u32 *)(world + 0x104) = p;
                *(u32 *)(world + 0x5314) = p;
                NuMemCpy((void *)p, tbl, 0x380);
                *(i32 *)(world + 0x104) += 0x380;
            }
            ent = *(char **)(world + 0x5314) + idx * 0x1c;
        } else {
            if (NuStrICmp(fp->word, "layer") != 0 || NuFParGetWord((nufpar_s *)fp) == 0) {
                continue;
            }
            i32 idx = FindNameInTable2(fp->word);
            u8 *tbl = g_unk00acc320;
            if (idx == -1) {
                continue;
            }
            if (*(char **)(world + 0x5318) == 0) {
                u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
                *(u32 *)(world + 0x104) = p;
                *(u32 *)(world + 0x5318) = p;
                NuMemCpy((void *)p, tbl, 0x1dc);
                *(i32 *)(world + 0x104) += 0x1dc;
            }
            ent = *(char **)(world + 0x5318) + idx * 0x1c;
        }
        if (ent == 0) {
            continue;
        }
        for (i32 more = NuFParGetWord((nufpar_s *)fp); more != 0; more = NuFParGetWord((nufpar_s *)fp)) {
            if (NuStrICmp(fp->word, "turn_on") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    u32 bit = SurfaceBit_FindByName(fp->word);
                    if (bit != 0) {
                        *(u32 *)(ent + 0x14) |= bit;
                    }
                }
            } else if (NuStrICmp(fp->word, "turn_off") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    u32 bit = SurfaceBit_FindByName(fp->word);
                    if (bit != 0) {
                        *(u32 *)(ent + 0x14) &= ~bit;
                    }
                }
            } else if (NuStrICmp(fp->word, "friction") == 0) {
                f32 f = NuFParGetFloat((nufpar_s *)fp);
                f32 friction;
                *(i32 *)&friction = *(i32 *)&f & 0x7fffffff;
                *(f32 *)(ent + 0x10) = friction;
            } else if (NuStrICmp(fp->word, "debris") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    *(i16 *)(ent + 0x18) = FindGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)), fp->word);
                }
            }
        }
    }
    NuFParDestroy((nufpar_s *)fp);
}

extern TERRSURFACE_s TerSurface[32];
extern TERRSURFACE_s LayerTypes[17];

// from lb1 gameapi/unk_005f8a40.cpp
void FUN_005df910(char *obj) {
    if (g_unk00acc31c != 0 && g_unk00acc320 != 0) {
        NuMemCpy(SurfaceTypes, g_unk00acc31c, 0x380);
        if (*(char **)(obj + 0x5314) != 0) {
            NuMemCpy(SurfaceTypes, *(char **)(obj + 0x5314), 0x380);
        }
        NuMemCpy(g_unk009359b8, g_unk00acc320, 0x1dc);
        if (*(char **)(obj + 0x5318) != 0) {
            NuMemCpy(g_unk009359b8, *(char **)(obj + 0x5318), 0x1dc);
        }
    }
}

extern u32 ClimbTypes[][7];

extern i32 (*ClimbCheckFn)(void *obj);

// from lb1 gameapi/unk_005dec80.cpp
static i32 ClimbTypeAllowed(u32 type, void *obj) {
    if (type <= 0x1f && (ClimbTypes[type][0] & 0x400)) {
        if (type == 5 && ClimbCheckFn != 0 && ClimbCheckFn(obj) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

extern i32 g_unk00933c74;
extern "C" i32 VehicleArea;
extern i32 g_unk00933c08;
extern i32 g_unk00933c20;
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern i16 g_unk00934bc0;
struct NUHGOBJ_EVAL;
struct CHARACTERANIM_s;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

extern "C" i16 LEGOACT_FALL;

// from lb1 gameapi/unk_005f8a10.cpp
i32 FUN_005df9d0(GameObject_s *obj, i32 flag) {
    if (g_unk00933c74 == -1) {
        return 0;
    }
    i32 ret = 0;
    if ((VehicleArea != 0) || (obj->flags1414 & 0x800) != 0 || (g_unk00933c08 != -1 && obj->b9db == g_unk00933c08) ||
        (g_unk00933c20 != -1 && obj->b9db == g_unk00933c20)) {
        return 0;
    }
    f32 lim = (obj->collision_max.y - obj->collision_min.y) * 0.3330000042915344;
    f32 base = obj->bottom1524 * obj->scale + obj->position.y;
    f32 sum = base + lim;
    if ((flag == 0 || ((u8)obj->b24d & 2)) && ClimbTypeAllowed(obj->surface, obj)) {
        ret = 1;
    } else if (obj->contact_count != 0 && sum > obj->contact_position.y && ClimbTypeAllowed(obj->contact_material[0], obj) &&
               (!(((u8)obj->b24d & 2) || (obj->f21c != 2000000.0 && base - obj->f21c < lim)) || ClimbTypeAllowed(obj->surface, obj))) {
        ret = 1;
    }
    if (ret) {
        Player_ClearContext(obj, 0);
        obj->b9db = (u8)g_unk00933c74;
        i16 s;
        if (g_unk00934bc0 != -1 && ((struct CHARACTERMODEL_s *)obj->p50)->animations[g_unk00934bc0] != 0) {
            s = g_unk00934bc0;
        } else {
            s = LEGOACT_FALL;
        }
        obj->f998 = 0.25f;
        obj->s9d0 = s;
        obj->b131c = 0;
    }
    return ret;
}

extern i32 g_unk00933c74;
extern i32 VehicleArea;
extern i32 g_unk00aca588;
extern i32 g_unk00933c08;
extern i32 g_unk00933c20;
struct Unk4b63e0View;
void FUN_004b63e0(Unk4b63e0View *p);
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern i16 g_unk00961ad4;
extern i16 g_unk009349c0;

i32 FUN_005df9d0(char *obj, i32 flag);

// from lb1 gameapi/unk_005f8a40.cpp
// Per-frame climb/ledge grab update for a player object.
void FUN_005dfb80(char *obj) {
    if (g_unk00933c74 == -1 || *(i8 *)(obj + 0x9c5) != g_unk00933c74) {
        FUN_005df9d0(obj, 1);
        return;
    }
    if (*(u8 *)(obj + 0x24d) != 0 && ClimbTypeAllowed(*(i8 *)(obj + 0x251), obj)) {
        *(f32 *)(obj + 0x988) = 0.25f;
    } else if (*(u8 *)(obj + 0x151c) != 0 && *(f32 *)(obj + 0x84) > *(f32 *)(obj + 0x8ac) && ClimbTypeAllowed(*(i8 *)(obj + 0x8c0), obj)) {
        *(f32 *)(obj + 0x988) = 0.25f;
    } else if (*(f32 *)(obj + 0x988) > 0.0f) {
        f32 t = *(f32 *)(obj + 0x988) - FRAMETIME;
        *(f32 *)(obj + 0x988) = t;
        if (t <= 0.0f) {
            *(i8 *)(obj + 0x9c5) = -1;
        }
    }
    if (*(u8 *)(obj + 0x24d) != 0) {
        GameAudio_PlaySfx(0x80, (nuvec_s *)(obj + 0x19c), 0, 0);
    }
}

struct Obj005dfc80;
extern "C" i32 NuAtan2D(f32 x, f32 z);

// moves the surface velocity sideways
i32 FUN_005dfc80(Obj005dfc80 *object_, u16 angle, f32 amount) {
    GameObject_s *object = (GameObject_s *)object_;
    nuvec_s side;
    u16 rotation;
    u16 facing;
    if (object->b24d != 0 && (NuFabs(object->surface_normal.x) > 0.001f || NuFabs(object->surface_normal.z) > 0.001f)) {
        facing = NuAtan2D(object->surface_normal.x, object->surface_normal.z);
    } else {
        facing = object->facing_angle;
    }
    rotation = facing;
    object->v13a4.x = NuSinApprox(rotation) * 1.2f;
    object->v13a4.z = NuCosApprox(rotation) * 1.2f;
    if (object->b24d != 0 && amount > 0.0f) {
        side.x = NuSinApprox(angle) * amount;
        side.z = NuCosApprox(angle) * amount;
        NuVecRotateY(&side, &side, -rotation);
        side.z = 0.0f;
        NuVecRotateY(&side, &side, rotation);
        object->v13a4.x += side.x;
        object->v13a4.z += side.z;
    }
    return 0;
}

extern u32 Cheats_CheckFlags(u32 flags);
extern f32 g_unk009353fc;

// from lb1 gameapi/unk_005f8a40.cpp
void FUN_005dfdd0(struct JObj *object, f32 *vec) {
    char *obj = (char *)object;
    if (*(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x251) != 0xff) {
        f32 s;
        if (Cheats_CheckFlags(0x20000000) != 0) {
            s = g_unk009353fc;
        } else {
            s = TerSurface[*(i8 *)(obj + 0x251)].f0;
        }
        if (s != 1.0f) {
            vec[0] *= s;
            vec[2] *= s;
        }
    }
}

extern f32 g_unk0081dfe4;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern "C" f32 _real;
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern f32 g_unk0081dfe4;
extern u16 temp_xrot;
extern i16 temp_zrot;
i32 FUN_lb1x005f9030(GameObject_s *o);
struct CHARACTERMODEL_s;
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
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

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
    }; // 0xf0

    u32 abilities; // 0xf4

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
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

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
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    u8 pad19e[0x21c - 0x19e];
    i8 boost_locator; // 0x21c
    u8 pad21d[0x220 - 0x21d];
    i8 place_locator; // 0x220
    u8 pad221[0x224 - 0x221];
    i8 attracto_count_locator; // 0x224

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x225

    u8 wheel_pivot;    // 0x226
    u8 pad227;         // 0x227
    u8 phobias;        // 0x228
    u8 chatter_delay;  // 0x229
    i8 security_guard; // 0x22a
    u8 layer_count;    // 0x22b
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

f32 FindReflectionNoPlatforms(nuvec_s *position);
extern void *g_unk00acc318;

// from lb1 gameapi/unk_005f8a10.cpp
static inline i32 Obj_CheckSurfaceHeight(GameObject_s *obj) {
    if ((obj->b24f == 1 || obj->b24f == 9) && obj->v80.y <= obj->f220) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005f8a10.cpp
static inline i32 Unk_005dfe50_IntersectsWater(GameObject_s *obj) {
    if (obj->b24f == 1 || obj->b24f == 9) {
        if (obj->collision_max.y < obj->f220) {
            return 0;
        }
        if (obj->collision_min.y > obj->f220) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_005f8a10.cpp
void InitSurfaceInfo(GameObject_s *game_object) {
    GameObject_s *object = game_object;

    object->f21c = GameShadow(game_object, &object->position, g_unk0081dfe4, -1);
    if (object->f21c != 2000000.0) {
        GetSurfaceInfo(game_object, 1, object->f21c);
        if (ClimbTypes[object->surface][0] & 8) {
            object->f11d4_11d4 = 1.0f;
        } else {
            object->f11d4_11d4 = 0.0f;
        }
        FindAnglesZX(&object->surface_normal, 0, 0);
        (*(u16 *)((u8 *)object + 0x14fe)) = temp_xrot;
        object->shadow_pitch = temp_xrot;
        (*(u16 *)((u8 *)object + 0x1500)) = temp_zrot;
        object->shadow_roll = temp_zrot;
    } else {
        GetSurfaceInfo(game_object, 0, object->f21c);
        object->f11d4_11d4 = 0.0f;
        object->surface = 0;
        object->b12a8 = 0;
        object->surface_normal = v010;
    }

    object->is_underwater = Obj_CheckSurfaceHeight(object);
    object->intersects_water = Unk_005dfe50_IntersectsWater(object);

    object->f220 = 2000000.0f;
    object->f224 = 2000000.0f;
    object->b24f = -1;
    object->b250 = -1;
    GetSurfaceInfo(game_object, 1, object->f21c);

    if ((((struct CHARACTERDATA *)object->p54)->game_character->flags13c & 0x8000) == 0 && object->f1548 == 2000000.0 &&
        object->s15b8 != -1) {
        f32 reflection = FindReflectionNoPlatforms(&object->position);
        if (reflection != 2000000.0) {
            object->f1548 = reflection;
            object->reflection_enabled = 2;
        }
    }

    if ((*(void (*(*))(GameObject_s *obj)) & g_unk00acc318) != 0) {
        (*(void (*(*))(GameObject_s *obj)) & g_unk00acc318)(game_object);
    }
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk_005e0080(void) {
}

i32 Unk_InlineUser_005df990(u32 type, void *obj) {
    return ClimbTypeAllowed(type, obj);
}
