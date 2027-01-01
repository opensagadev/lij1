// gameapi/unk_005dec80.cpp: ported from lb1.
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gameapi_types.h"

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkacc30c;
extern u32 g_unkacc310;

struct Ent005dec80 {
    u8 flags;
    char pad[0x1b];
};

extern Ent005dec80 ClimbTypes[];

void FUN_005dec80() {
    u32 i;
    LAYER_HOVERIGNORE = 0x10;
    g_unkacc30c = 0;
    g_unkacc310 = 0;
    for (i = 0; i < 32; ++i) {
        i32 surface_bit = 1 << i;
        if (ClimbTypes[i].flags & 4) {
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

struct Ent005f8b30 {
    u8 flags;
    char pad[0x1b];
};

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
        if ((*(u32 *)(*(char **)(object->character_data + 0x24) + 0xf0) & 0x8000) == 0 &&
            (((Ent005f8b30 *)ClimbTypes)[surface_index].flags & 2) != 0) {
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

#pragma intrinsic(fabs)
