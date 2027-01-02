// legogame/unk_004b5ce0.cpp: ported from lb1.

#include <new>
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

struct gameobject_s;

struct Unk004b5e10CharacterStats {
    u8 unk_000[0xfc];
    u32 flags_fc; // 0xfc
    u8 unk_100[0x196 - 0x100];
    i8 head_locator; // 0x196
};

struct Unk004b5e10Character {
    u8 unk_00[0x24];
    Unk004b5e10CharacterStats *stats; // 0x24
};

struct Unk004b5e10Object { // the glow fields of a GameObject_s
    u8 unk_000[0xb4c];
    GameObject_s *glow_object;  // 0xb4c
    GameObject_s *glow_pending; // 0xb50
    u8 unk_b54[0xb6b - 0xb54];
    u8 glow_pending_kind; // 0xb6b
};

extern i32 g_unk00933cf0;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i32 g_unk009c4494;
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 mode);
extern "C" i32 ObjLandReady(GameObject_s *obj);
extern "C" void SetHeadTarget(GameObject_s *obj, nuvec_s *target, i32 a, f32 b, f32 c, f32 d);
extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *dist);
extern "C" void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);
i32 rtlDynamicEnable(i32 id, i32 enabled);
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
i32 rtlDynamicSetColours(i32 id, nuvec_s *colour, nuvec_s *secondary);
i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
i32 qrand(void);

// from lb1 batman/unk_004b5e80.cpp
void FUN_004b5e10(gameobject_s *obj_, i32 flag) {
    GameObject_s *obj = (GameObject_s *)obj_;
    GameObject_s *best_target = 0;
    GameObject_s *target;
    GameObject_s *candidate;
    f32 best = 5.0f;
    f32 dist;
    i32 index;
    if (obj == 0) {
        return;
    }
    if (obj->flags1418 & 0x200) {
        target = obj->p1158;
        if (target == 0 || target->b9db != 0x6a || (target->flags1fc & 0x1000) == 0 || (u8)target->b257 != 0) {
            obj->flags1418 &= ~0x200;
        }
        return;
    }
    if (obj->b9db == 0x6a) {
        target = obj->p1158;
        if (target != 0 && (target->flags1418 & 0x200) && (target->flags1fc & 0x1000) && (u8)target->b257 == 0) {
            dist = NuVecDist(&obj->v80, &target->v80, 0);
            if (dist > 5.0f) {
                ReleaseTakeOver(obj, 1);
                target->flags1418 &= ~0x200;
            }
            if (obj->dynamic_light_id != -1) {
                nuvec_s delta;
                nuvec_s colour;
                nuvec_s position;
                f32 radius;
                i8 slot;
                nuvec_s own;
                nuvec_s other;
                slot = ((Unk004b5e10Character *)obj->p54)->stats->head_locator;
                if (slot != -1) {
                    nuvec_s *head = (nuvec_s *)((u8 *)&obj->locator_mtx[slot] + 0x30);
                    *(i32 *)&own.x = *(i32 *)&head->x;
                    *(i32 *)&own.y = *(i32 *)&head->y;
                    *(i32 *)&own.z = *(i32 *)&head->z;
                } else {
                    own = obj->upper_position;
                }
                slot = ((Unk004b5e10Character *)target->p54)->stats->head_locator;
                if (slot != -1) {
                    nuvec_s *head = (nuvec_s *)((u8 *)&target->locator_mtx[slot] + 0x30);
                    *(i32 *)&other.x = *(i32 *)&head->x;
                    *(i32 *)&other.y = *(i32 *)&head->y;
                    *(i32 *)&other.z = *(i32 *)&head->z;
                } else {
                    other = target->upper_position;
                }
                rtlDynamicEnable(obj->dynamic_light_id, 1);
                radius = NuVecDist(&other, &obj->upper_position, &delta) * 0.5;
                rtlDynamicSetRadii(obj->dynamic_light_id, radius, radius + 0.5);
                colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
                colour.z = colour.x = 0.0f;
                rtlDynamicSetColours(obj->dynamic_light_id, &colour, 0);
                position.x = delta.x * 0.5 + obj->v80.x;
                position.y = delta.y * 0.5 + obj->v80.y;
                position.z = 0.5 * delta.z + obj->v80.z;
                rtlDynamicSetPos(obj->dynamic_light_id, &position);
                if (dist < 2.5f) {
                    NuLgtLaser(g_unk009c4494, g_unk00916464, g_unk00916468, g_unk0091646c, &own, &delta, 0xff00f000, g_unk00916470, radius);
                } else if ((f64)qrand() > (dist - 2.5) / 2.5 * 52428.8f) {
                    NuLgtLaser(g_unk009c4494, g_unk00916464, g_unk00916468, g_unk0091646c, &own, &delta, 0xff00f000, g_unk00916470, radius);
                }
            }
            return;
        }
        obj->b9db = 0xff;
        return;
    }
    if ((((Unk004b5e10Character *)obj->p54)->stats->flags_fc & 0x40000) == 0) {
        return;
    }
    if ((obj->flags1fc & 0x80) == 0) {
        return;
    }
    if (ObjLandReady(obj) == 0) {
        return;
    }
    candidate = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; index++, candidate++) {
        if ((candidate->flags1fc & 0x1000) && (u8)candidate->b257 == 0 && (candidate->flags1418 & 0x800) && (u8)candidate->b24c == 0xff &&
            (candidate->flags1418 & 0x200) == 0 && candidate->b9db != 0x6a && (candidate->flags1418 & 0x1000) == 0 &&
            (g_unk00933cf0 == -1 || candidate->b9db != g_unk00933cf0)) {
            f32 d = NuVecDist(&obj->v80, &candidate->v80, 0);
            if (d < best) {
                // Filler: both branches are the same and are merged; the read of best_target is what decides its
                // register. The original test isn't known.
                if (best_target != 0) {
                    best = d;
                } else {
                    best = d;
                }
                best_target = candidate;
            }
        }
    }
    if (best_target == 0) {
        return;
    }
    ((Unk004b5e10Object *)obj)->glow_pending = best_target;
    ((Unk004b5e10Object *)obj)->glow_pending_kind = 2;
    SetHeadTarget(obj, &best_target->v80, 2, 2.0f, 5.0f, 10.0f);
    if (flag == 0) {
        return;
    }
    if (((Unk004b5e10Object *)obj)->glow_pending != ((Unk004b5e10Object *)obj)->glow_object) {
        return;
    }
    if (((i32(*)(GameObject_s *, GameObject_s *, i32, i32))FUN_004b5d40)(obj, best_target, 1, 1) == 2) {
        *((u8 *)obj + 0x9d5) |= 0xc;
        obj->f9e8 = 1.0f;
        obj->pending_tag_target = best_target;
    }
}
