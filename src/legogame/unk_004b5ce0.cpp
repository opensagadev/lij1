// legogame/unk_004b5ce0.cpp: ported from lb1.

#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00916464 = 0.03f;
f32 g_unk00916468 = 0.2f;
f32 g_unk0091646c = 0.01f;
f32 g_unk00916470 = 0.1f;

void Unk_InlineUser_004b5ce0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

struct TakeOverFlags {
    u8 unk_0000[0x1fc];
    u32 flag_1fc_0 : 1; // 0x1fc
    u32 flag_1fc_1 : 1;
    u32 flags_1fc_2 : 30;
    u8 unk_0200[0x1144 - 0x200];
    i32 i1144; // 0x1144
    u8 unk_1148[0x137c - 0x1148];
    u32 flags_137c_0 : 9; // 0x137c
    u32 flag_137c_9 : 1;
    u32 flag_137c_10 : 1;
    u32 flags_137c_11 : 21;
};

void FUN_004b5d10(GameObject_s *object) {
    ((TakeOverFlags *)object)->flag_1fc_1 = ((TakeOverFlags *)object)->flag_137c_10;
    ((TakeOverFlags *)object)->i1144 = 0;
}

void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate);

i32 FUN_004b5d40(GameObject_s *rider, GameObject_s *vehicle) {
    char *a = (char *)rider;
    char *b = (char *)vehicle;
    TakeOverGameObject(rider, vehicle, 1, 1);
    ((TakeOverFlags *)a)->flag_137c_10 = ((TakeOverFlags *)a)->flag_1fc_1;
    ((TakeOverFlags *)a)->flag_1fc_1 = 1;
    *(u8 *)(a + 0x9c5) = 0x6a;
    *(i16 *)(a + 0x9ba) = 0x172;
    ((TakeOverFlags *)b)->flag_137c_9 = 1;
    *(i8 *)(a + 0x150a) = *(u32 *)(a + 0x1f8) & 5;
    *(u32 *)(a + 0x1f8) = (*(u32 *)(a + 0x1f8) & ~*(i8 *)(a + 0x150a)) | 4;
    *(i8 *)(b + 0x150a) = *(u32 *)(b + 0x1f8) & 5;
    *(u32 *)(b + 0x1f8) = (*(u32 *)(b + 0x1f8) & ~*(i8 *)(b + 0x150a)) | 4;
    return 1;
}
