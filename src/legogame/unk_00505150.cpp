// legogame/unk_00505150.cpp: the electric floor level, and the levels where a
// helicopter lifts the police cars away.
#include <new>
#include <string.h>
#include "legogame/levels_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern "C" void AISysGetPathPos2(AISYS_s *sys, nuvec_s *position, AIPATHINFO *info, nuvec_s *out, i32 a, i32 b);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
extern "C" void NuMtxSetIdentity(numtx_s *m);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);
extern "C" i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void DestroyCable(CABLE_s *cable);
void FUN_004e10a0(i16 *targets, char *defeated, f32 *values, i32 count, f32 y_offset);

extern GameObject_s *Obj;
extern i16 g_unk00908748;
extern i16 g_unk00908774;
extern i16 g_unk00908778;
extern i16 g_unk00908780;

struct CABLE_s {
    u8 pad0[4];
    GameObject_s *target; // 0x04
    u8 pad8[0x1d4 - 8];
    f32 f1d4; // 0x1d4
};

// A police car, and whether the helicopter has taken it.
struct PoliceCar_s {
    GameObject_s *object; // 0x00
    u8 taken;             // 0x04
};

static GameObject_s *g_unk009c68b0;
static nuhspecial_s g_unk009c68b4;
static GameObject_s *g_unk009c68c0;
GIZAIMESSAGE_s *g_unk009c68c4;
static PoliceCar_s g_unk009c68c8[10];
static nuhspecial_s g_unk009c6918;
static nuvec_s g_unk009c6924;
static nuvec_s g_unk009c6930;
static i32 g_unk009c693c;
i32 g_unk009c6940;
static i32 g_unk009c6944;
static nuhspecial_s g_unk009c6948;
static f32 g_unk009c6954;
static nuhspecial_s g_unk009c6958;
static nuhspecial_s g_unk009c6964;
static numtx_s g_unk009c6970;
static nuvec_s g_unk009c69b0;
static i32 g_unk009c69bc;
static numtx_s g_unk009c69c0;
static nuhspecial_s g_unk009c6a00;
static nuhspecial_s g_unk009c6a0c;
static u32 g_unk009c6a18;
static AILOCATOR_s *g_unk009c6a1c;
static AILOCATOR_s *g_unk009c6a20;
static AILOCATOR_s *g_unk009c6a24;
static AILOCATOR_s *g_unk009c6a28;

// Which way each level's helicopter flies off.
static const f32 g_unk0082da14[4] = {20.0f, 0.0f, 0.0f, 20.0f};
static const f32 g_unk0082da24[4] = {0.0f, 20.0f, 20.0f, 0.0f};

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

f32 Unk_InlineUser_00505150(i32 angle) {
    return NuSinApprox(angle);
}

static void NuVecZeroInline(f32 *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

void Unk_InlineUser_00505210(f32 *v) {
    NuVecZeroInline(v);
}

static void VuVecSet_00505220(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00505220(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00505220(v, x, y, z, w);
}

void FUN_00505250(WORLDINFO_s *world) {
    g_unk009c6a1c = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_1");
    g_unk009c6a20 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_2");
    g_unk009c6a24 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_3");
    g_unk009c6a28 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_4");
    NuSpecialFind(world->scn140, &g_unk009c6964, "dummy_elec_cube", 0);
    NuSpecialFind(world->scn140, &g_unk009c6a00, "dummy_elec_cube1", 0);
    NuSpecialFind(world->scn140, &g_unk009c68b4, "dummy_elec_cube2", 0);
    NuSpecialFind(world->scn140, &g_unk009c6918, "dummy_elec_cube3", 0);
}

// With one player in, the electric floors' locators follow their cubes.
void FUN_00505350(WORLDINFO_s *world) {
    GameObject_s *found = NULL;
    i32 count = 0;
    i32 i;
    if (g_unk009c6a1c == NULL || g_unk009c6a20 == NULL || g_unk009c6a24 == NULL || g_unk009c6a28 == NULL) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (Player[i] != NULL && (Player[i]->flags1fc & 0x1000) && Player[i]->b257 == 0 && (Player[i]->flags1fc & 0x80)) {
            count++;
            if (count >= 2) {
                return;
            }
            found = Player[i];
        }
    }
    if (found == NULL) {
        return;
    }
    if (NuSpecialExistsFn(&g_unk009c6964)) {
        g_unk009c6a1c->position = *NuSpecialGetDrawPos(&g_unk009c6964);
        g_unk009c6a1c->position.z -= 1.0;
        g_unk009c6a1c->position.y = GameShadow(NULL, &g_unk009c6a1c->position, 0.2f, -1);
        AISysGetPathPos2(world->aiSys2bf8, &g_unk009c6a1c->position, &g_unk009c6a1c->path_info, &g_unk009c6a1c->position, 0, 0xff);
    }
    if (NuSpecialExistsFn(&g_unk009c6a00)) {
        g_unk009c6a20->position = *NuSpecialGetDrawPos(&g_unk009c6a00);
        g_unk009c6a20->position.z -= 1.0;
        g_unk009c6a20->position.y = GameShadow(NULL, &g_unk009c6a20->position, 0.2f, -1);
        AISysGetPathPos2(world->aiSys2bf8, &g_unk009c6a20->position, &g_unk009c6a20->path_info, &g_unk009c6a20->position, 0, 0xff);
    }
    if (NuSpecialExistsFn(&g_unk009c68b4)) {
        g_unk009c6a24->position = *NuSpecialGetDrawPos(&g_unk009c68b4);
        g_unk009c6a24->position.z -= 1.0;
        g_unk009c6a24->position.y = GameShadow(NULL, &g_unk009c6a24->position, 0.2f, -1);
        AISysGetPathPos2(world->aiSys2bf8, &g_unk009c6a24->position, &g_unk009c6a24->path_info, &g_unk009c6a24->position, 0, 0xff);
    }
    if (NuSpecialExistsFn(&g_unk009c6918)) {
        g_unk009c6a28->position = *NuSpecialGetDrawPos(&g_unk009c6918);
        g_unk009c6a28->position.z -= 1.0;
        g_unk009c6a28->position.y = GameShadow(NULL, &g_unk009c6a28->position, 0.2f, -1);
        AISysGetPathPos2(world->aiSys2bf8, &g_unk009c6a28->position, &g_unk009c6a28->path_info, &g_unk009c6a28->position, 0, 0xff);
    }
}

void FUN_00505680(WORLDINFO_s *world) {
    g_unk009c6a1c = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_1");
    g_unk009c6a20 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_2");
    g_unk009c6a24 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_3");
    g_unk009c6a28 = AIPathFindLocator(world->aiSys2bf8, "ElectricFloor_4");
    NuSpecialFind(world->scn140, &g_unk009c6964, "dummy_elec_cube", 0);
    NuSpecialFind(world->scn140, &g_unk009c6a00, "dummy_elec_cube1", 0);
    NuSpecialFind(world->scn140, &g_unk009c68b4, "dummy_elec_cube2", 0);
    NuSpecialFind(world->scn140, &g_unk009c6918, "dummy_elec_cube3", 0);
}

static void FUN_00505780(WORLDINFO_s *world) {
    GameObject_s *obj;
    i32 i;
    g_unk009c68c4 = CheckGizAIMessage(gizaimessagesys, "msgOpenRoadblock", NULL);
    NuSpecialFind(world->scn140, &g_unk009c6958, "helicopter_locator", 0);
    NuSpecialFind(world->scn140, &g_unk009c6948, "helicopter_spotlight", 0);
    NuSpecialFind(world->scn140, &g_unk009c6a0c, "exit_terr_dummy", 0);
    if (NuSpecialExistsFn(&g_unk009c6958)) {
        g_unk009c69c0 = *NuSpecialGetDrawMtx(&g_unk009c6958);
    } else {
        NuMtxSetIdentity(&g_unk009c69c0);
    }
    if (NuSpecialExistsFn(&g_unk009c6948)) {
        g_unk009c6970 = *NuSpecialGetDrawMtx(&g_unk009c6948);
    } else {
        NuMtxSetIdentity(&g_unk009c6970);
    }
    NuMtxGetTranslation(&g_unk009c69c0, &g_unk009c69b0);
    g_unk009c6940 = 0;
    g_unk009c6954 = 0.0f;
    g_unk009c6924.x = g_unk009c6924.y = g_unk009c6924.z = 0.0f;
    g_unk009c6a18 = 0;
    g_unk009c6944 = 0;
    memset(g_unk009c68c8, 0, sizeof(g_unk009c68c8));
    g_unk009c693c = -1;
    obj = Obj;
    for (i = 0; i < 64; i++, obj++) {
        if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
            if (obj->type15b0 == g_unk00908774) {
                g_unk009c68c0 = obj;
            } else if (obj->type15b0 == g_unk00908780) {
                obj->flags140c |= 0x100000;
                g_unk009c68b0 = obj;
            }
            if (NuStrICmp(obj->p54->name, "PoliceCar") == 0) {
                obj->p54->model_flags &= ~0x20000000;
            }
        }
    }
}

// Where a new police car goes, or -1 for one that is already in.
static i32 FindFreeCar_005059a0(GameObject_s *obj) {
    u32 i;
    for (i = 0; i < g_unk009c6a18; i++) {
        if (g_unk009c68c8[i].object == obj) {
            return -1;
        }
    }
    return i;
}

static void FUN_005059a0(void) {
    GameObject_s *obj = Obj;
    numtx_s matrix;
    u32 i;
    for (i = 0; i < 64; i++, obj++) {
        if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) && obj->b257 == 0 && obj->type15b0 == g_unk00908778 &&
            FindFreeCar_005059a0(obj) >= 0) {
            g_unk009c68c8[g_unk009c6a18].object = obj;
            obj->flags1418 |= 0x80;
            g_unk009c6a18++;
        }
    }
    if (g_unk009c68b0 == NULL) {
        return;
    }
    g_unk009c6924.x = 0.0f;
    g_unk009c6924.y = 0.0f;
    g_unk009c6924.z = 0.0f;
    if (g_unk009c6940 == 0 && g_unk009c693c < 0) {
        for (i = 0; i < g_unk009c6a18; i++) {
            if (g_unk009c68c8[i].object != NULL && g_unk009c68c8[i].object->b9db == 0x17) {
                f32 x = g_unk009c68c8[i].object->v80.x - g_unk009c69b0.x;
                f32 z = g_unk009c68c8[i].object->v80.z - g_unk009c69b0.z;
                f32 reach = g_unk009c68c8[i].object->radius * g_unk009c68c8[i].object->radius + 1.4f * 1.4f;
                if (x * x + z * z < reach) {
                    g_unk009c6940++;
                    g_unk009c6954 = 0.0f;
                    g_unk009c693c = i;
                    DestroyCable(g_unk009c68c0->cable157c);
                    g_unk009c68c8[g_unk009c693c].object->flags1418 &= ~0x80;
                }
            }
        }
    }
    if (g_unk009c68c0 != NULL && g_unk009c68c0->cable157c != NULL && g_unk009c68c0->cable157c->f1d4 > 0.05f) {
        for (i = 0; i < g_unk009c6a18; i++) {
            nuvec_s hook;
            if (g_unk009c68c0->cable157c->target != g_unk009c68c8[i].object) {
                continue;
            }
            hook.x = -g_unk009c68c8[i].object->p54->p24->f20;
            hook.y = 0.0f;
            hook.z = g_unk009c68c8[i].object->p54->p24->f24;
            NuVecMtxRotate(&hook, &hook, (numtx_s *)&g_unk009c68c8[i].object->mtxb8);
            NuVecAdd(&hook, &hook, &g_unk009c68c8[i].object->position);
            AddVariableShotDebrisEffect(((i32 **)WORLD->p138)[2][0x708 / 4], &hook, 2, 0, 0);
            hook.x = g_unk009c68c8[i].object->p54->p24->f28;
            hook.y = 0.0f;
            hook.z = g_unk009c68c8[i].object->p54->p24->f2c;
            NuVecMtxRotate(&hook, &hook, (numtx_s *)&g_unk009c68c8[i].object->mtxb8);
            NuVecAdd(&hook, &hook, &g_unk009c68c8[i].object->position);
            AddVariableShotDebrisEffect(((i32 **)WORLD->p138)[2][0x708 / 4], &hook, 2, 0, 0);
            hook.x = g_unk009c68c0->p54->p24->f20;
            hook.y = 0.0f;
            hook.z = g_unk009c68c0->p54->p24->f24;
            NuVecMtxRotate(&hook, &hook, (numtx_s *)&g_unk009c68c0->mtxb8);
            NuVecAdd(&hook, &hook, &g_unk009c68c0->position);
            AddVariableShotDebrisEffect(((i32 **)WORLD->p138)[2][0x76c / 4], &hook, 2, 0, 0);
            hook.x = -g_unk009c68c0->p54->p24->f20;
            hook.y = 0.0f;
            hook.z = g_unk009c68c0->p54->p24->f24;
            NuVecMtxRotate(&hook, &hook, (numtx_s *)&g_unk009c68c0->mtxb8);
            NuVecAdd(&hook, &hook, &g_unk009c68c0->position);
            AddVariableShotDebrisEffect(((i32 **)WORLD->p138)[2][0x76c / 4], &hook, 2, 0, 0);
        }
    }
    switch (g_unk009c6940) {
        case 1:
            g_unk009c6954 += FRAMETIME;
            g_unk009c6924.y = g_unk009c6954 / 2.5f * -4.0f;
            if (g_unk009c6954 >= 2.5f) {
                g_unk009c6940++;
                g_unk009c6954 = 0.0f;
                g_unk009c6924.y = -4.0f;
                if (g_unk009c693c >= 0) {
                    g_unk009c68c8[g_unk009c693c].object->flags140c |= 0x100000;
                    g_unk009c68c8[g_unk009c693c].object->flags1410 |= 2;
                    NuMtxGetTranslation(&g_unk009c69c0, &g_unk009c6930);
                    NuVecAdd(&g_unk009c6930, &g_unk009c6930, &g_unk009c6924);
                    NuVecSub(&g_unk009c6930, &g_unk009c68c8[g_unk009c693c].object->position, &g_unk009c6930);
                    g_unk009c6930.y -= -3.7f;
                }
            }
            break;
        case 2:
            g_unk009c6954 += FRAMETIME;
            g_unk009c6924.y = -4.0f - g_unk009c6954 / 2.5f * -4.0f;
            if (g_unk009c6954 >= 2.5f) {
                g_unk009c6940++;
                g_unk009c6954 = 0.0f;
                g_unk009c6924.y = 0.0f;
            }
            break;
        case 3:
            g_unk009c6954 += FRAMETIME;
            g_unk009c6924.x = g_unk0082da14[g_unk009c69bc] * (g_unk009c6954 / 5.0f);
            g_unk009c6924.z = g_unk0082da24[g_unk009c69bc] * (g_unk009c6954 / 5.0f);
            if (g_unk009c6954 >= 5.0f) {
                g_unk009c6940++;
                g_unk009c6954 = 0.0f;
                g_unk009c6924.x = g_unk0082da14[g_unk009c69bc];
                g_unk009c6924.z = g_unk0082da24[g_unk009c69bc];
                if (g_unk009c693c >= 0) {
                    KillGameObject(g_unk009c68c8[g_unk009c693c].object, 2, 0);
                    g_unk009c68c8[g_unk009c693c].taken = 1;
                    g_unk009c693c = -1;
                    g_unk009c6944++;
                    if (g_unk009c6944 == g_unk009c6a18) {
                        NuSpecialSetVisibility(&g_unk009c6a0c, 0);
                        if (g_unk009c68c4 != NULL) {
                            g_unk009c68c4->value = 1.0f;
                        }
                    }
                }
            }
            break;
        case 4:
            g_unk009c6954 += FRAMETIME;
            g_unk009c6924.x = g_unk0082da14[g_unk009c69bc] - g_unk0082da14[g_unk009c69bc] * (g_unk009c6954 / 5.0f);
            g_unk009c6924.z = g_unk0082da24[g_unk009c69bc] - g_unk0082da24[g_unk009c69bc] * (g_unk009c6954 / 5.0f);
            if (g_unk009c6954 >= 5.0f) {
                g_unk009c6940 = 0;
                g_unk009c6954 = 0.0f;
                g_unk009c6924.x = 0.0f;
                g_unk009c6924.z = 0.0f;
            }
            break;
    }
    matrix = g_unk009c69c0;
    NuMtxTranslate(&matrix, &g_unk009c6924);
    NuSpecialSetDrawMtx(&g_unk009c6958, &matrix);
    NuMtxGetTranslation(&matrix, &g_unk009c68b0->position);
    g_unk009c68b0->v80 = g_unk009c68b0->position;
    matrix = g_unk009c6970;
    matrix.m30 = g_unk009c69c0.m30;
    matrix.m31 = g_unk009c69c0.m31 + -3.7f;
    matrix.m32 = g_unk009c69c0.m32;
    NuMtxTranslate(&matrix, &g_unk009c6924);
    NuSpecialSetDrawMtx(&g_unk009c6948, &matrix);
    if (g_unk009c693c >= 0 && g_unk009c6940 >= 2) {
        f32 angle;
        NuMtxTranslate(&matrix, &g_unk009c6930);
        NuMtxGetTranslation(&matrix, &g_unk009c68c8[g_unk009c693c].object->position);
        angle = g_unk009c6954 * (0.4f * 2.0f * 3.1415927f);
        g_unk009c68c8[g_unk009c693c].object->position.x += NuSinApprox((i32)(angle * 10430.378f));
        g_unk009c6930.x *= 1.0 - FRAMETIME * 0.2f;
        g_unk009c68c8[g_unk009c693c].object->v80 = g_unk009c68c8[g_unk009c693c].object->position;
    }
}

static void FUN_005063b0(void) {
    if (g_unk009c6a18 != 0) {
        f32 values[10];
        char defeated[10];
        i16 targets[10];
        i32 left = 0;
        u32 i;
        for (i = 0; i < g_unk009c6a18; i++) {
            targets[i] = g_unk00908748;
            defeated[i] = 1;
            values[i] = 1.0f;
            if (!g_unk009c68c8[i].taken) {
                left++;
            }
        }
        FUN_004e10a0(targets, defeated, values, left, -1.2f);
    }
}

void FUN_00506490(WORLDINFO_s *world) {
    g_unk009c69bc = 0;
    FUN_00505780(world);
}

void FUN_005064b0(WORLDINFO_s *world) {
    FUN_005059a0();
}

void FUN_005064c0(WORLDINFO_s *world) {
    FUN_005063b0();
}

void FUN_005064d0(WORLDINFO_s *world) {
    g_unk009c69bc = 1;
    FUN_00505780(world);
}

void FUN_005064f0(WORLDINFO_s *world) {
    FUN_005059a0();
}

void FUN_00506500(WORLDINFO_s *world) {
    FUN_005063b0();
}

void FUN_00506510(WORLDINFO_s *world) {
    g_unk009c69bc = 2;
    FUN_00505780(world);
}

void FUN_00506530(WORLDINFO_s *world) {
    FUN_005059a0();
}

void FUN_00506540(WORLDINFO_s *world) {
    FUN_005063b0();
}

void FUN_00506550(WORLDINFO_s *world) {
    g_unk009c69bc = 3;
    FUN_00505780(world);
}

void FUN_00506570(WORLDINFO_s *world) {
    FUN_005059a0();
}

void FUN_00506580(WORLDINFO_s *world) {
    FUN_005063b0();
}
