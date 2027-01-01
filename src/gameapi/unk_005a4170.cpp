// gameapi/unk_005a4170.cpp: ported from lb1.
// gameapi/unk_lb1x005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct SPINNERARM_s {
    numtx_s mtx;     // 0x00
    i16 platform_id; // 0x40
    u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
    u8 pad0[0x37];
    u8 flags37; // 0x37
};

typedef struct SPINNER_s {
    numtx_s mtx;           // 0x00
    char name[0x10];       // 0x40
    nuhspecial_s special;  // 0x50
    nuvec_s position;      // 0x5c
    void *parts;           // 0x68
    GAMEANIMOBJ *anim_obj; // 0x6c
    f32 f70;               // 0x70
    u8 pad74[0x78 - 0x74];
    f32 f78;     // 0x78
    u16 s7c;     // 0x7c
    u16 s7e;     // 0x7e
    u16 s80;     // 0x80
    u16 s82;     // 0x82
    u32 flags84; // 0x84
    u8 pad88[0x89 - 0x88];
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[0x90 - 0x8e];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9[0xaa - 0xa9];

    union {
        struct {
            u16 add_gizmo : 1;
            u16 paused : 1;
            u16 baa_2 : 1;
            u16 baa_3 : 2;
            u16 baa_5 : 1;
            u16 baa_6 : 1;
            u16 baa_7 : 1;
            u16 baa_8 : 1;
            u16 baa_9 : 1;
        };

        i16 flagsaa;
        u16 uflagsaa;
    };

    i16 platform_id; // 0xac
    u8 padae[0xb0 - 0xae];
    SPINNERARM arms[8]; // 0xb0
    f32 f2d0;           // 0x2d0
    f32 f2d4;           // 0x2d4
    f32 f2d8;           // 0x2d8, spring-back speed

    union {
        struct {
            f32 output_frames[8]; // 0x2dc
            struct SpinnerAntiNode *antinode;
        };

        struct {
            u8 pad2dc_2e0[0x4];
            f32 output_frames_2e0[8];
        };
    }; // 0x2fc

    nuhspecial_s special308; // 0x300
} SPINNER;

struct Unk5a4460Obj {
    char pad0[0x50];
    nuhspecial_s special;
    char pad_after[0x78 - 0x50 - sizeof(nuhspecial_s)];
    f32 f78;
    u16 s7c;
    char pad7e[4];
    u16 s82;
    u32 f84;
    char pad88[3];
    u8 b8b;
    u16 s8c;
    char pad8e[6];
    f32 f94;
    f32 f98;
    f32 f9c;
    char pada0[8];
    u8 ba8;
    char pada9[0x2d8 - 0xa9];
    f32 f2d8;
};

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" void *things_scene;

f32 Unk_InlineUser_005a4210(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_005a4220(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

// from lb1 gameapi/unk_005a4410.cpp
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name) {
    NuSpecialFind(world->scn140, special, name, 0);
    if (NuSpecialExistsFn(special) != 0) {
        return 1;
    }
    NuSpecialFind((nugscn_s *)things_scene, special, name, 0);
    return NuSpecialExistsFn(special) != 0;
}

void Unk_InlineUser_005a4410(WORLDINFO_s *world, nuhspecial_s *special, char *name, i32 *out) {
    out[0] = SpinnerFindSpecial(world, special, name);
    out[1] = SpinnerFindSpecial(world, special + 1, name);
    out[2] = SpinnerFindSpecial(world, special + 2, name);
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern nuhspecial_s g_unk00aaafd8;

extern nuhspecial_s thingsSceneBase;

extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 gameapi/unk_005a4410.cpp
static void FUN_005a4460(Unk5a4460Obj *o) {
    nuvec_s min;
    nuvec_s max;
    nuvec_s min2;
    nuvec_s max2;
    f32 a;
    f32 b;
    NuSpecialGetBounds(&o->special, &min, &max);
    if (NuSpecialCompare(&thingsSceneBase, &o->special) != 0) {
        NuSpecialGetBounds(&g_unk00aaafd8, &min2, &max2);
        NuVecAdd(&min, &min, &min2);
        NuVecAdd(&max, &max, &max2);
    }
    a = max.x - min.x;
    b = max.z - min.z;
    if (a > b) {
        o->f94 = a;
    } else {
        o->f94 = b;
    }
    o->f84 |= 8;
    o->f78 = 1.0f;
    o->b8b = 4;
    o->f2d8 = 1.0f;
    o->s8c = 0;
    o->s7c = o->s82;
    o->ba8 = 1;
    o->f9c = o->f94 * 0.5;
    o->f94 = o->f94 * 0.4f;
    o->f98 = 0.0f;
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
void GameAnimSet_RemoveAllObjects(GAMEANIMSET_s *set);
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world, void (*read_data)(GAMEANIMOBJ *, u8), u8 version, char *prefix, char *suffix);
GAMEANIMOBJ *GameAnimSet_AddObject(GAMEANIMSET_s *set, nuhspecial_s *sp, f32 start, f32 end, i32 append, i32 update_range);
void Unk_005a4140(char *name, char *special_name);

// from lb1 gameapi/unk_005b2cc0.cpp
i32 GizSpinner_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    f32 longest = 0.0f;
    if (world->spinners != NULL) {
        NuSpecialFind(((struct nugscn_s *)things_scene), &thingsSceneBase, "Spinner_default_Base", 0);
        NuSpecialFind(((struct nugscn_s *)things_scene), &g_unk00aaafd8, "Spinner_default_Arm", 0);
        if (world->spinner_count == 0) {
            i32 version = EdFileReadInt();
            world->spinner_count = EdFileReadInt();
            for (i32 index = 0; index < world->spinner_count; ++index) {
                nuhspecial_s special;
                GAMEANIMOBJ *object;
                i32 length;
                i32 point;
                f32 anim_speed = 1.0f;
                i32 special_missing = 0;
                i32 type = 4;
                u32 state_flags = 0;
                i32 flags = 0;
                char special_name[128] = {0};
                void *parts = world->spinners[index].parts;
                memset(&world->spinners[index], 0, sizeof(SPINNER));
                world->spinners[index].parts = parts;
                length = EdFileReadChar();
                EdFileRead(world->spinners[index].name, length);
                EdFileReadNuVec(&world->spinners[index].position);
                world->spinners[index].s82 = EdFileReadShort();
                memset(special_name, 0, sizeof(special_name));
                length = EdFileReadChar();
                EdFileRead(special_name, length);
                NuSpecialFind(world->scn140, &special, special_name, 0);
                if (NuSpecialExistsFn(&special) == 0) {
                    NuSpecialFind(((struct nugscn_s *)things_scene), &special, special_name, 0);
                    if (NuSpecialExistsFn(&special) == 0) {
                        special_missing = 1;
                    }
                }
                world->spinners[index].special = special;
                i32 num_outputs = EdFileReadChar();
                if (version >= 2) {
                    type = EdFileReadChar();
                    if (version >= 3) {
                        state_flags = (u32)EdFileReadInt() & ~0x360u;
                        world->spinners[index].f2d4 = EdFileReadFloat();
                        if (version >= 4) {
                            anim_speed = EdFileReadFloat();
                            if (version >= 11) {
                                flags = EdFileReadShort();
                            } else if (version >= 6) {
                                flags = EdFileReadChar();
                            }
                        }
                    }
                }
                GameAnimSet_RemoveAllObjects((GAMEANIMSET_s *)world->spinners[index].parts);
                if (version >= 5) {
                    GizmoFileReadGameAnimSet((GAMEANIMSET_s *)world->spinners[index].parts, (char *)world, NULL, (u8)version, "Spinner",
                                             world->spinners[index].name);
                    for (object = ((GAMEANIMSET_s *)world->spinners[index].parts)->objects; object != NULL; object = object->next) {
                        if (world->spinners[index].anim_obj == NULL) {
                            if (object != NULL && object->animation != NULL) {
                                world->spinners[index].anim_obj = object;
                                longest = NuFabs(object->end_frame - object->start_frame);
                            }
                        } else if (object != NULL && object->animation != NULL) {
                            f32 duration = NuFabs(object->end_frame - object->start_frame);
                            if (duration > longest) {
                                longest = duration;
                                world->spinners[index].anim_obj = object;
                            }
                        }
                    }
                } else {
                    i32 object_count = EdFileReadChar();
                    for (i32 i = 0; i < object_count; ++i) {
                        f32 start = 1.0f;
                        f32 end = 1.0e9f;
                        length = EdFileReadChar();
                        memset(special_name, 0, sizeof(special_name));
                        EdFileRead(special_name, length);
                        SpinnerFindSpecial(world, &special, special_name);
                        if (version >= 3) {
                            start = EdFileReadFloat();
                            end = EdFileReadFloat();
                        }
                        object = GameAnimSet_AddObject((GAMEANIMSET_s *)world->spinners[index].parts, &special, start, end, 0, 1);
                        if (world->spinners[index].anim_obj == NULL) {
                            if (object != NULL && object->animation != NULL) {
                                world->spinners[index].anim_obj = object;
                                longest = NuFabs(object->end_frame - object->start_frame);
                            }
                        } else if (object != NULL && object->animation != NULL) {
                            f32 duration = NuFabs(object->end_frame - object->start_frame);
                            if (duration > longest) {
                                longest = duration;
                                world->spinners[index].anim_obj = object;
                            }
                        }
                    }
                }
                if (version >= 7) {
                    for (point = 0; point < num_outputs; ++point) {
                        world->spinners[index].output_frames[point] = EdFileReadFloat();
                    }
                    for (point = num_outputs; point < 8; ++point) {
                        world->spinners[index].output_frames[point] = -1.0f;
                    }
                } else if (world->spinners[index].parts != NULL && world->spinners[index].anim_obj != NULL) {
                    object = world->spinners[index].anim_obj;
                    f32 start = object->start_frame;
                    f32 duration = object->end_frame - start;
                    for (point = 0; point < num_outputs; ++point) {
                        f32 frame = (i32)(point * (duration / (num_outputs - 1))) + object->start_frame;
                        world->spinners[index].output_frames[point] = frame;
                    }
                    for (point = num_outputs; point < 8; ++point) {
                        world->spinners[index].output_frames[point] = -1.0f;
                    }
                }
                f32 height = version >= 8 ? EdFileReadFloat() : 0.0f;
                f32 return_speed = version >= 9 ? EdFileReadFloat() : anim_speed;
                if (version >= 10) {
                    length = EdFileReadChar();
                    if (length != 0) {
                        memset(special_name, 0, sizeof(special_name));
                        EdFileRead(special_name, length);
                        NuSpecialFind(world->scn140, &world->spinners[index].special308, special_name, 0);
                        if (NuSpecialExistsFn(&world->spinners[index].special308) == 0) {
                            memset(&world->spinners[index].special308, 0, sizeof(nuhspecial_s));
                        }
                    }
                }
                if (special_missing) {
                    world->spinners[index].flagsaa &= ~1; // add_gizmo
                    Unk_005a4140(world->spinners[index].name, special_name);
                    --world->spinner_count;
                    --index;
                    continue;
                }
                FUN_005a4460((struct Unk5a4460Obj *)&world->spinners[index]);
                world->spinners[index].type = (u8)type;
                world->spinners[index].f78 = anim_speed;
                world->spinners[index].f2d8 = return_speed;
                world->spinners[index].num_outputs = (u8)num_outputs;
                world->spinners[index].flags84 = state_flags;
                world->spinners[index].flagsaa = (i16)flags;
                world->spinners[index].f98 = height;
                world->spinners[index].add_gizmo = 1;
                world->spinners[index].flagsaa &= ~0x22; // paused, baa_5
            }
            return 1;
        }
    }
    return 0;
}

extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

// from lb1 gameapi/unk_005b2ce0.cpp
void *GizSpinner_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->spinners = NULL;
    world->spinner_count = 0;
    if (world->current_level->max_spinners != 0) {
        world->spinner_pool =
            GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, world->current_level->max_spinneranim_objs);
        world->spinners =
            (SPINNER *)GameBufferAlloc(&world->buf104, &world->bufEnd108, world->current_level->max_spinners * sizeof(SPINNER));
        for (i32 i = 0; i < world->current_level->max_spinners; i++) {
            world->spinners[i].parts =
                GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)world->spinner_pool, world->game_anim_sys);
        }
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
    }
    return world->spinners;
}

void Unk_InlineUser_005a4460(Unk5a4460Obj *o) {
    FUN_005a4460(o);
}

i32 Unk_InlineUser_005a5d80(SPINNER_s *obj_, nuvec_s *out_, nuvec_s *out2_) {
    char *obj = (char *)obj_;
    f32 *out = (f32 *)out_;
    f32 *out2 = (f32 *)out2_;
    if (obj == NULL) {
        return 0;
    }
    i32 mode = *(u32 *)(obj + 0x84) & 6;
    if (*(u8 *)(obj + 0x8b) == 0) {
        return 0;
    }
    f32 h = *(f32 *)(obj + 0x98) + *(f32 *)(obj + 0x60);
    i32 step = 0x10000 / *(u8 *)(obj + 0x8b);
    u16 a = *(u16 *)(obj + 0x8c) + *(u16 *)(obj + 0x82) + *(u16 *)(obj + 0x7c) + 0x8000;
    i32 ang = a;
    i32 ang2;
    if (mode != 0 && mode != 6) {
        ang2 = (u16)(ang - 0x4000);
    } else {
        ang2 = (u16)(ang + 0x4000);
    }
    i32 i;
    for (i = 0; i < *(u8 *)(obj + 0x8b); i++, ang += step) {
        if (out2 != NULL) {
            out2[i * 3] = NuSinApprox((u16)ang2);
            out2[i * 3 + 1] = 0.0f;
            out2[i * 3 + 2] = NuSinApprox((u16)ang2 + 0x4000);
        }
        if (out != NULL) {
            out[i * 3] = NuSinApprox((u16)ang) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x5c);
            out[i * 3 + 1] = h;
            out[i * 3 + 2] = NuSinApprox((u16)ang + 0x4000) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x64);
        }
        ang2 += step;
    }
    return i;
}

// The bolt-type fields the spinners' bolt hit and auto-aim read.
struct BoltTypeKw_s {
    u8 pad0[0x58];
    u64 flags58; // 0x58
    u8 pad60[0x64 - 0x60];
    f32 near_distance_squared; // 0x64
    f32 mid_distance_squared;  // 0x68
    u16 near_angle;            // 0x6c
    u16 mid_angle;             // 0x6e
    u16 far_angle;             // 0x70
};

struct BOLT_s {
    BoltTypeKw_s *type;
    GameObject_s *owner; // 0x04
    u8 pad8[0x88 - 0x8];
    nuvec_s position; // 0x88
    u8 pad94[0xa0 - 0x94];
    nuvec_s velocity; // 0xa0
    u8 padac[0x100 - 0xac];
    u16 platform_id; // 0x100
    u8 pad102[0x10a - 0x102];
    i8 b10a; // 0x10a
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal; // 0x124
};
struct nuvec_s;
struct BOLT_s;
