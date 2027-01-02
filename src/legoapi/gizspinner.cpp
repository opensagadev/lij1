// legoapi/gizspinner.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern i32 editor_active;
extern nuhspecial_s g_unk00aaafd8;
char Spinner_OutputNameBuf[16] = "100% Complete";

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct nuspecial_s {
    u8 pad0[0x40 - 0x0];
    nuinstance_s *instance; // 0x40
    u8 pad44[0x50 - 0x44];
};

struct NUDISPLAYSPECIAL {
    u8 pad0[0xd0 - 0x0];
};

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
    SPINNERARM arms[8];               // 0xb0
    f32 f2d0;                         // 0x2d0
    f32 f2d4;                         // 0x2d4
    f32 f2d8;                         // 0x2d8, spring-back speed
    f32 output_frames[8];             // 0x2dc
    struct SpinnerAntiNode *antinode; // 0x2fc
    nuhspecial_s special308;          // 0x300
} SPINNER;

typedef struct nupad_s {
    u8 pad0[0xa4 - 0x0];
} NUPAD;

struct Unk_GameObject112c {
    nupad_s *pad; // 0x0
    u8 pad4[0x5c - 0x4];
};

struct GameObject_s {
    u8 pad0[0x54 - 0x0];
    struct CHARACTERDATA *p54;
    u16 facing_angle;
    u8 pad5a[0x5c - 0x5a];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x178 - 0x74];
    nuvec_s collision_min;
    nuvec_s collision_max;
    u8 pad190[0x1dc - 0x190];
    f32 radius;
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc;
    u8 pad200[0x257 - 0x200];
    char b257;
    u8 pad258[0x9a8 - 0x258];
    struct TECHNO_s *techno;
    u8 pad9ac[0x9c5 - 0x9ac];
    char character_context;
    u8 pad9c6[0x1114 - 0x9c6];
    struct Unk_GameObject112c *p112c; // 0x1114
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c_112c;
    u8 pad1130[0x1288 - 0x1130];
    u32 flags1288;
    u8 pad128c[0x15b0 - 0x128c];
};

/* One saved entry per spinner; the gizmo progress block holds eight of them. */
typedef struct SpinnerProgressEntry { // size 0x8
    f32 position;                     // 0x0
    u16 rotation;                     // 0x4
    u8 saved : 1;                     // 0x6:0
    u8 visible : 1;                   // 0x6:1
    u8 active : 1;                    // 0x6:2
    u8 : 5;                           // 0x6:3
    u8 unused;                        // 0x7
} SpinnerProgressEntry;

// from lb1 nu2api/numath/nuinline_scalar_unk.h
static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

// from lb1 nu2api/numath/nutrig_unk.h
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

// from lb1 nu2api/numath/nutrig_unk.h
static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

// from lb1 nu2api/numath/nuinline_unk.h
static void NuVec4Copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

extern struct numtx_s vumtx_identity;

// from lb1 nu2api/numath/numtx_inline_unk.h
static void NuMtxSetRotationYInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = id[4];
    m[5] = id[5];
    m[6] = id[6];
    m[7] = id[7];
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

// from lb1 nu2api/numath/numtx_inline_unk.h
static void NuMtxRotateYInline(f32 *m, i32 a) {
    f32 cosx = NuCosApprox(a);
    f32 sinx = NuSinApprox(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

f32 Unk_InlineUser_005a4210(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_005a4220(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_005a4300(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

static GAMEOBJECT *SpinnerOwner(GIZSPINNER_s *spinner) {
    if (LEGOCONTEXT_PUSHSPINNER == -1) {
        return NULL;
    }
    for (i32 index = 0; index < 8; ++index) {
        if (Player[index] != NULL && Player[index]->player.character_context == LEGOCONTEXT_PUSHSPINNER &&
            Player[index]->player.grapple == spinner) {
            return Player[index];
        }
    }
    return NULL;
}

GAMEOBJECT *Unk_InlineUser_005a43d0(GIZSPINNER_s *spinner) {
    return SpinnerOwner(spinner);
}

// from lb1 gameapi/unk_005a4410.cpp
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name) {
    NuSpecialFind(world->current_gscn, special, name, 0);
    if (NuSpecialExistsFn(special) != 0) {
        return 1;
    }
    NuSpecialFind(things_scene, special, name, 0);
    return NuSpecialExistsFn(special) != 0;
}

void Unk_InlineUser_005a4410(WORLDINFO_s *world, nuhspecial_s *special, char *name, i32 *out) {
    out[0] = SpinnerFindSpecial(world, special, name);
    out[1] = SpinnerFindSpecial(world, special + 1, name);
    out[2] = SpinnerFindSpecial(world, special + 2, name);
}

extern "C" {
    static nuhspecial_s thingsSceneBase = {0};
}
extern "C" {
    i32 LEGOTHINGSSCENE_TER_SPINBASE = -1;
    i32 LEGOTHINGSSCENE_TER_SPINARM = -1;
}

// from lb1 gameapi/unk_005a4410.cpp
static void FUN_005a4460(GIZSPINNER_s *o) {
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
        o->radius = a;
    } else {
        o->radius = b;
    }
    o->state_flags |= 8;
    o->animation_speed = 1.0f;
    o->type = 4;
    o->animation_points[0] = 1.0f;
    o->angle_offset = 0;
    o->rotation = o->initial_rotation;
    o->output_count = 1;
    o->half_extent = o->radius * 0.5;
    o->radius = o->radius * 0.4f;
    o->height_offset = 0.0f;
}

GAMEANIMOBJ *GameAnimSet_AddObject(GAMEANIMSET *set, nuhspecial_s *sp, f32 start, f32 end, i32 append, i32 update_range);
void Unk_005a4140(char *name, char *special_name);

// from lb1 gameapi/unk_005b2cc0.cpp
i32 GizSpinner_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    f32 longest = 0.0f;
    if (world->spinners != NULL) {
        NuSpecialFind(things_scene, &thingsSceneBase, "Spinner_default_Base", 0);
        NuSpecialFind(things_scene, &g_unk00aaafd8, "Spinner_default_Arm", 0);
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
                GAMEANIMSET *parts = world->spinners[index].anim_set;
                memset(&world->spinners[index], 0, sizeof(GIZSPINNER_s));
                world->spinners[index].anim_set = parts;
                length = EdFileReadChar();
                EdFileRead(world->spinners[index].name, length);
                EdFileReadNuVec(&world->spinners[index].position);
                world->spinners[index].initial_rotation = EdFileReadShort();
                memset(special_name, 0, sizeof(special_name));
                length = EdFileReadChar();
                EdFileRead(special_name, length);
                NuSpecialFind(world->current_gscn, &special, special_name, 0);
                if (NuSpecialExistsFn(&special) == 0) {
                    NuSpecialFind(things_scene, &special, special_name, 0);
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
                        world->spinners[index].output_pause_duration = EdFileReadFloat();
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
                GameAnimSet_RemoveAllObjects(world->spinners[index].anim_set);
                if (version >= 5) {
                    GizmoFileReadGameAnimSet(world->spinners[index].anim_set, (char *)world, NULL, (u8)version, "Spinner",
                                             world->spinners[index].name);
                    for (object = (world->spinners[index].anim_set)->objects; object != NULL; object = object->next) {
                        if (world->spinners[index].primary_anim_obj == NULL) {
                            if (object != NULL && object->animation != NULL) {
                                world->spinners[index].primary_anim_obj = object;
                                longest = NuFabs(object->end_frame - object->start_frame);
                            }
                        } else if (object != NULL && object->animation != NULL) {
                            f32 duration = NuFabs(object->end_frame - object->start_frame);
                            if (duration > longest) {
                                longest = duration;
                                world->spinners[index].primary_anim_obj = object;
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
                        object = GameAnimSet_AddObject(world->spinners[index].anim_set, &special, start, end, 0, 1);
                        if (world->spinners[index].primary_anim_obj == NULL) {
                            if (object != NULL && object->animation != NULL) {
                                world->spinners[index].primary_anim_obj = object;
                                longest = NuFabs(object->end_frame - object->start_frame);
                            }
                        } else if (object != NULL && object->animation != NULL) {
                            f32 duration = NuFabs(object->end_frame - object->start_frame);
                            if (duration > longest) {
                                longest = duration;
                                world->spinners[index].primary_anim_obj = object;
                            }
                        }
                    }
                }
                if (version >= 7) {
                    for (point = 0; point < num_outputs; ++point) {
                        world->spinners[index].animation_points[point + 1] = EdFileReadFloat();
                    }
                    for (point = num_outputs; point < 8; ++point) {
                        world->spinners[index].animation_points[point + 1] = -1.0f;
                    }
                } else if (world->spinners[index].anim_set != NULL && world->spinners[index].primary_anim_obj != NULL) {
                    object = world->spinners[index].primary_anim_obj;
                    f32 start = object->start_frame;
                    f32 duration = object->end_frame - start;
                    for (point = 0; point < num_outputs; ++point) {
                        f32 frame = (i32)(point * (duration / (num_outputs - 1))) + object->start_frame;
                        world->spinners[index].animation_points[point + 1] = frame;
                    }
                    for (point = num_outputs; point < 8; ++point) {
                        world->spinners[index].animation_points[point + 1] = -1.0f;
                    }
                }
                f32 height = version >= 8 ? EdFileReadFloat() : 0.0f;
                f32 return_speed = version >= 9 ? EdFileReadFloat() : anim_speed;
                if (version >= 10) {
                    length = EdFileReadChar();
                    if (length != 0) {
                        memset(special_name, 0, sizeof(special_name));
                        EdFileRead(special_name, length);
                        NuSpecialFind(world->current_gscn, &world->spinners[index].own_special, special_name, 0);
                        if (NuSpecialExistsFn(&world->spinners[index].own_special) == 0) {
                            memset(&world->spinners[index].own_special, 0, sizeof(nuhspecial_s));
                        }
                    }
                }
                if (special_missing) {
                    world->spinners[index].signed_flags &= ~1; // add_gizmo
                    Unk_005a4140(world->spinners[index].name, special_name);
                    --world->spinner_count;
                    --index;
                    continue;
                }
                FUN_005a4460(&world->spinners[index]);
                world->spinners[index].type = (u8)type;
                world->spinners[index].animation_speed = anim_speed;
                world->spinners[index].animation_points[0] = return_speed;
                world->spinners[index].output_count = (u8)num_outputs;
                world->spinners[index].state_flags = state_flags;
                world->spinners[index].signed_flags = (i16)flags;
                world->spinners[index].height_offset = height;
                world->spinners[index].flags |= GIZSPINNER_FLAG_VALID;
                world->spinners[index].signed_flags &= ~0x22; // paused, baa_5
            }
            return 1;
        }
    }
    return 0;
}

// from lb1 gameapi/unk_005b2ce0.cpp
extern "C" void *GameBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpinner_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->spinners = NULL;
    world->spinner_count = 0;
    if (world->current_level->max_spinners != 0) {
        world->spinner_anim_pool =
            GameAnimSet_CreateObjectPool(&world->giz_buffer, &world->buffer_end, 4, world->current_level->max_spinner_anim_objs);
        world->spinners = (GIZSPINNER_s *)GameBufferAlloc(&world->giz_buffer, &world->buffer_end,
                                                          world->current_level->max_spinners * sizeof(GIZSPINNER_s));
        for (i32 i = 0; i < world->current_level->max_spinners; i++) {
            world->spinners[i].anim_set =
                GameAnimSet_Create(&world->giz_buffer, &world->buffer_end, world->spinner_anim_pool, world->game_anim_sys);
        }
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
    }
    return world->spinners;
}

void Unk_InlineUser_005a4460(GIZSPINNER_s *o) {
    FUN_005a4460(o);
}

extern "C" void GizSpinners_InitTerrain(WORLDINFO *world) {
    i32 index;
    i32 use_default_terrain = 0;
    if (world->spinners == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) != 0) {
            NUMTX matrix;
            i32 instance = NuSpecialGetInstanceix(&world->spinners[index].special);
            FindPlatInst(instance);
            NuMtxSetIdentity(&matrix);
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, world->spinners[index].rotation);
            NuMtxTranslate(&matrix, &world->spinners[index].position);
            world->spinners[index].matrix = matrix;

            if (NuSpecialCompare(&world->spinners[index].special, &thingsSceneBase) != 0) {
                use_default_terrain = 1;
            }
            if (use_default_terrain != 0) {
                i32 arm;
                if (LEGOTHINGSSCENE_TER_SPINBASE != -1) {
                    world->spinners[index].platform_id = NewPlatPickupInst(&world->spinners[index].matrix, LEGOTHINGSSCENE_TER_SPINBASE);
                } else {
                    world->spinners[index].platform_id = -1;
                }
                for (arm = 0; arm < world->spinners[index].type; ++arm) {
                    if (LEGOTHINGSSCENE_TER_SPINARM != -1) {
                        world->spinners[index].arms[arm].platform_id =
                            NewPlatPickupInst(&world->spinners[index].arms[arm].matrix, LEGOTHINGSSCENE_TER_SPINARM);
                    } else {
                        world->spinners[index].arms[arm].platform_id = -1;
                    }
                    PlatInstRotate(world->spinners[index].arms[arm].platform_id, 1);
                }
            } else {
                i32 arm;
                world->spinners[index].platform_id = (i16)(NewPlatInst(&world->spinners[index].matrix, instance));
                for (arm = 0; arm < world->spinners[index].type; ++arm) {
                    world->spinners[index].arms[arm].platform_id = -1;
                }
            }
        }
    }
}

extern "C" GIZSPINNER_s *GizSpinner_FindBySpecialName(WORLDINFO *world_ptr, char *name) {
    WORLDINFO *world = world_ptr;
    if (world == NULL || name == NULL) {
        return NULL;
    }
    for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
        GIZSPINNER_s *spinner = &world->spinners[index];
        if (spinner != NULL && (spinner->flags & GIZSPINNER_FLAG_VALID) != 0 && NuStrCmp(NuSpecialGetName(&spinner->special), name) == 0) {
            return spinner;
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_005b2ce0.cpp
void GizSpinner_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    numtx_s reflection;
    if (world->spinners == NULL) {
        return;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        EnableShadowMapRendering(0);
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if (!spinner->add_gizmo || (spinner->baa_2 && editor_active == 0)) {
            continue;
        }
        numtx_s *mtx;
        if (NuSpecialExistsFn(&spinner->special308)) {
            mtx = NuSpecialGetDrawMtx(&spinner->special308);
        } else {
            mtx = &spinner->mtx;
        }
        if (NuSpecialExistsFn(&spinner->special)) {
            NuSpecialDrawAt(&spinner->special, mtx);
            if (spinner->type > 0 && NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 && NuSpecialExistsFn(&g_unk00aaafd8)) {
                for (i32 arm = 0; arm < spinner->type; arm++) {
                    NuSpecialDrawAt(&g_unk00aaafd8, &spinner->arms[arm].mtx);
                }
            }
        }
        ResetShadowMapRendering();
        if (!(spinner->flags84 & 0x800) || !NuSpecialExistsFn(&spinner->special) || !NuSpecialGetVisibilityFn(&spinner->special)) {
            continue;
        }
        f32 ground_height = spinner->fa0;
        if (!MatrixReflectionVU0_AXISY(mtx, ground_height, WORLD->current_level->reflection_y, &reflection)) {
            continue;
        }
        NuRndrStartReflectionRender(0);
        NuSpecialDrawAt(&spinner->special, &reflection);
        if (spinner->type > 0 && NuSpecialCompare(&spinner->special, &thingsSceneBase) != 0 && NuSpecialExistsFn(&g_unk00aaafd8)) {
            for (i32 arm = 0; arm < spinner->type; arm++) {
                NuSpecialDrawAt(&g_unk00aaafd8, &spinner->arms[arm].mtx);
            }
        }
        NuRndrEndReflectionRender();
    }
}

void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {
}

i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

extern "C" void GizSpinner_AddGizmos(GIZMOSYS *giz, i32 type, WORLDINFO *world_ptr, void *data) {
    WORLDINFO *w = world_ptr;
    i32 i;
    if (w->spinners == NULL) {
        return;
    }
    for (i = 0; i < w->current_level->max_spinners; ++i) {
        if ((w->spinners[i].flags & GIZSPINNER_FLAG_VALID) && NuStrLen(w->spinners[i].name) != 0) {
            AddGizmo(giz, type, NULL, &w->spinners[i]);
        }
    }
}

char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output) {
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (output < 0 || output > spinner->num_outputs) {
        return NULL;
    }
    if (spinner->num_outputs >= 2) {
        f32 pct = (f32)output / (spinner->num_outputs - 1);
        pct *= 100.0f;
        NuIToA((i32)pct, Spinner_OutputNameBuf, 10);
        NuStrCat(Spinner_OutputNameBuf, "%% Complete");
        return Spinner_OutputNameBuf;
    }
    if (spinner->num_outputs != 0) {
        NuStrCpy(Spinner_OutputNameBuf, "100%% Complete");
        return Spinner_OutputNameBuf;
    }
    NuStrCpy(Spinner_OutputNameBuf, "");
    return Spinner_OutputNameBuf;
}

i32 GizSpinner_GetNumOutputs(void *gizmo) {
    return ((SPINNER *)((GIZMO *)gizmo)->object)->num_outputs;
}

static i32 GizSpinner_WithinOutput(GIZSPINNER_s *spinner) {
    NUINSTANIM *instance;
    if (spinner != NULL && spinner->anim_set != NULL && spinner->primary_anim_obj != NULL &&
        (instance = spinner->primary_anim_obj->instance_animation) != NULL) {
        f32 length = (f64)spinner->primary_anim_obj->end_frame - spinner->primary_anim_obj->start_frame + 1.0;
        f32 margin = length / 40.0;
        for (i32 output = 0; output < spinner->output_count - 1; ++output) {
            f32 point = spinner->animation_points[output + 1];
            if (instance->ltime < (f64)point + margin && instance->ltime > (f64)point - margin) {
                return output;
            }
        }
        if (instance->ltime < (f64)length + margin && instance->ltime > (f64)length - margin) {
            return spinner->output_count - 1;
        }
    }
    return -1;
}

static void SpinnerSeekOutput(GIZSPINNER_s *spinner, i32 output) {
    GAMEANIMOBJ *object;
    NUINSTANIM *instance;
    if (spinner == NULL || spinner->anim_set == NULL || (object = spinner->primary_anim_obj) == NULL ||
        (instance = object->instance_animation) == NULL || output == -1 || (spinner->state_flags & SPINNER_STATE_PUSHED) != 0) {
        return;
    }
    f32 rate = instance->fparam1;
    u32 flags = spinner->state_flags;
    i32 direction = ((flags & SPINNER_STATE_POSITIVE) != 0 && (flags & SPINNER_STATE_REVERSED) == 0) ||
                            ((flags & SPINNER_STATE_POSITIVE) == 0 && (flags & SPINNER_STATE_REVERSED) != 0)
                        ? 1
                        : -1;
    f32 length = (f64)object->end_frame - object->start_frame + 1.0;
    f32 target;
    if (spinner->output_count == 1) {
        target = 1.0f;
    } else {
        target = ((f64)spinner->animation_points[output + 1] - object->start_frame) / ((f64)length - 1.0);
    }
    target = target < 0.0f ? 0.0f : (target > 100.0 ? 100.0f : target);
    f32 duration = NuFabs(length / ((f64)spinner->animation_speed * rate * 60.0));
    f32 frequency = NuFabs(60.0 * spinner->animation_speed * rate / length);
    f32 difference = NuFabs((f64)target - spinner->progress);
    if (difference < 0.001f) {
        GameAnimSet_Stop(spinner->anim_set);
        GameAnimSet_JumpToAnimPos(spinner->anim_set, target);
        f32 rotation = (f64)duration * 30.0;
        rotation = rotation / length;
        rotation = rotation * (length / 100.0);
        spinner->rotation = (u16)((i32)(direction * ((f64)target * 100.0 * rotation * 65536.0 / 360.0)) + spinner->initial_rotation);
    } else if (spinner->progress > target) {
        GameAnimSet_Play(spinner->anim_set, -0.25f, 1);
        spinner->rotation -= (i32)(direction * ((f64)frequency * difference * 5461.0));
    } else if (target > spinner->progress) {
        GameAnimSet_Play(spinner->anim_set, 0.25f, 1);
        spinner->rotation += (i32)(direction * ((f64)frequency * difference * 5461.0));
    }
}

i32 GizSpinner_GetState(SPINNER *spinner) {
    if (GameAnimSet_IsAnimationReset((GAMEANIMSET *)spinner->parts)) {
        return 0;
    }
    return (((GAMEANIMSET *)spinner->parts)->state == 2) + 1;
}

extern "C" {
    i16 GizSpinnerGDeb_Fail[3] = {-1, -1, -1};
}

// from lb1 gameapi/unk_005b2ce0.cpp
i32 FUN_005a5940(GameObject_s *object, nuvec_s *position) {
    if (object == NULL || position == NULL) {
        return 0;
    }
    if (object->character_context != LEGOCONTEXT_PUSHSPINNER) {
        return 0;
    }
    SPINNER *spinner = (SPINNER *)object->techno;
    if (spinner == NULL || !spinner->baa_7) {
        return 0;
    }
    return GameAnimSet_GetAveragePos((GAMEANIMSET *)spinner->parts, position, 2, 1, 1);
}

// from lb1 gameapi/unk_005b2ce0.cpp
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused) {
    nuvec_s position;
    NewBuzzFrames(object->p112c->pad, 1, 0);
    position.x = ((SPINNER *)object->techno)->position.x;
    position.y = ((SPINNER *)object->techno)->position.y + (qrand() * (1.0f / 65535.0f) * 0.25f + 0.15f);
    position.z = ((SPINNER *)object->techno)->position.z;
    AddGameDebris(WORLD->game_debris_sys, GizSpinnerGDeb_Fail[1], &position);
    AddGameDebris(WORLD->game_debris_sys, GizSpinnerGDeb_Fail[2], &position);
    GameAudio_PlaySfx(0x42, &position, 0, 0);
}

i32 FUN_005a5a50(SPINNER *spinner, i32 context) {
    f32 frame_time = FRAMETIME;
    i32 rotation_step = (i32)((f64)frame_time * 5461.0);
    i32 result = 0;
    if ((spinner->flags84 & 8) == 0) {
        return 0;
    }
    spinner->flags84 &= ~(0x100 | 0x200);

    if ((spinner->flags84 & 0x20) != 0) {
        spinner->flags84 &= ~0x20;
    } else {
        i32 at_start = GameAnimSet_IsAnimationReset((GAMEANIMSET *)spinner->parts);
        i32 at_end = ((GAMEANIMSET *)spinner->parts)->state == 2;
        u32 flags = spinner->flags84;
        i32 clear_context = 0;
        i32 stop = 0;
        i32 at_limit = 0;
        u32 end_flag = flags & 0x400;

        if (context == 0x1e) {
            if ((flags & 4) != 0) {
                if (at_start != 0) {
                    at_limit = 1;
                } else if (at_end && end_flag != 0) {
                    clear_context = 1;
                    stop = 1;
                }
            } else if (at_end) {
                at_limit = 1;
            }
            if (at_limit && ((GAMEANIMSET *)spinner->parts)->object_count != 0) {
                stop = 1;
            }
            if (!stop) {
                if ((flags & 2) != 0) {
                    spinner->s7c += rotation_step;
                } else {
                    spinner->s7c -= rotation_step;
                }
                spinner->flags84 = flags | 0x40;
                result = 1;
            } else {
                flags &= ~0x40;
                spinner->flags84 = flags;
                if ((flags & 2) != 0) {
                    flags |= 0x100;
                } else {
                    flags |= 0x200;
                }
                spinner->flags84 = flags;
                if (clear_context != 0) {
                    context = -1;
                }
            }
        } else {
            if ((flags & 4) != 0) {
                if (at_end) {
                    at_limit = 1;
                }
            } else if (at_start != 0) {
                at_limit = 1;
            } else if (at_end && end_flag != 0) {
                clear_context = 1;
                stop = 1;
            }
            if (at_limit && ((GAMEANIMSET *)spinner->parts)->object_count != 0) {
                stop = 1;
            }
            if (!stop) {
                if ((flags & 2) != 0) {
                    spinner->s7c -= rotation_step;
                } else {
                    spinner->s7c += rotation_step;
                }
                spinner->flags84 = flags | 0x40;
                result = 1;
            } else {
                flags &= ~0x40;
                spinner->flags84 = flags;
                if ((flags & 2) != 0) {
                    flags |= 0x200;
                } else {
                    flags |= 0x100;
                }
                spinner->flags84 = flags;
                if (clear_context != 0) {
                    context = -1;
                }
            }
        }
    }

    if (RotDiff(spinner->s7c, spinner->s80) >= 0) {
        spinner->flags84 &= ~1;
    } else {
        spinner->flags84 |= 1;
    }
    spinner->s7e = spinner->s7c;
    spinner->f90 = 0.0f;
    spinner->s80 = spinner->s7c;
    spinner->b89 = context;
    return result;
}

struct SpinnerAnimObj5a5c20 {
    char pad0[0x68];
    GAMEANIMSET *set;
    char pad6c[0x78 - 0x6c];
    f32 f78;

    i16 s7c;
    i16 s7e;
    i16 s80;
    char pad82[2];
    u32 flags;
    char pad88;
    u8 b89;
    char pad8a;
    u8 b8b;
    char pad8c[4];
    f32 f90;
};

i32 FUN_005a5c20(SpinnerAnimObj5a5c20 *p, i32 dir) {
    if ((p->flags & 0x4000) != 0 && dir != 0x1e) {
        return 2;
    }
    if ((p->flags & 0x8000) != 0 && dir != 0x1f) {
        return 2;
    }
    if (p->s7c != p->s7e || p->f90 > 0.0f || p->set == 0 || p->b89 != 0xff) {
        return 0;
    }
    if (GameAnimSet_GetVisibility(p->set) != 2) {
        return 1;
    }

    f32 speed;
    if ((dir == 0x1e && (p->flags & 4) == 0) || (dir != 0x1e && (p->flags & 4) != 0)) {
        if (p->set->state == 2) {
            return 2;
        }
        speed = p->f78;
        if (dir == 0x1e) {
            if ((p->flags & 2) != 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        } else {
            if ((p->flags & 2) == 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        }
    } else {
        if (GameAnimSet_IsAnimationReset(p->set) != 0) {
            return 2;
        }
        speed = -p->f78;
        if (dir == 0x1f) {
            if ((p->flags & 2) == 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        } else {
            if ((p->flags & 2) != 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        }
    }

    i32 step = 0x10000 / p->b8b;
    if (p->flags & 1) {
        p->s7e = p->s7c + step;
    } else {
        p->s7e = p->s7c - step;
    }
    GameAnimSet_Play(p->set, speed, 1);
    p->f90 = 0.25f;
    p->s80 = p->s7c;
    return 3;
}

extern "C" i32 GizSpinner_GetTargetPoints(GIZSPINNER_s *obj_, nuvec_s *out_, nuvec_s *out2_) {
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

typedef struct SPINNERSAVE_s {
    f32 anim_pos;  // 0x00
    u16 s7e;       // 0x04
    u8 stored : 1; // 0x06
    u8 b6_1 : 1;
    u8 b6_2 : 1;
    u8 b6_3 : 5;
    u8 pad7;
} SPINNERSAVE;

// from lb1 gameapi/unk_005b2ce0.cpp
void GizSpinner_StoreProgressData(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SPINNERSAVE *progress = (SPINNERSAVE *)progress_ptr;
    SPINNER *spinner;
    i32 index;
    if (progress == NULL) {
        return;
    }
    if (world->spinners == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if (world->spinners[index].signed_flags & 1) {
            spinner = (SPINNER *)&world->spinners[index];
            progress[index].stored = 1;
            progress[index].s7e = spinner->s7e;
            progress[index].b6_2 = (spinner->flagsaa & 2) == 0;
            progress[index].b6_1 = (spinner->flagsaa & 4) == 0;
            if (GameAnimSet_IsAnimationReset((GAMEANIMSET *)spinner->parts)) {
                progress[index].anim_pos = 0.0f;
            }
            if (((GAMEANIMSET *)spinner->parts)->state == 2) {
                progress[index].anim_pos = 1.0f;
            } else if (spinner->parts != NULL) {
                progress[index].anim_pos = GameAnimSet_GetAnimPos(spinner->anim_obj);
            }
        }
    }
}

typedef struct SPINNERPROGRESS_s {
    u8 data[0x100];
} SPINNERPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
    SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress, 0, sizeof(SPINNERPROGRESS));
    }
}

static void SpinnerResetEntry(GIZSPINNER_s *spinner, SpinnerProgressEntry *progress) {
    if (progress != NULL && progress->saved != 0) {
        spinner->rotation = progress->rotation;
        if (progress->position == 1.0f) {
            GameAnimSet_JumpToEnd(spinner->anim_set);
        } else {
            GameAnimSet_JumpToAnimPos(spinner->anim_set, progress->position);
        }
        if (progress->active != 0) {
            spinner->signed_flags &= ~GIZSPINNER_FLAG_INACTIVE;
        } else {
            spinner->signed_flags |= GIZSPINNER_FLAG_INACTIVE;
        }
        if (progress->visible != 0) {
            spinner->signed_flags &= ~GIZSPINNER_FLAG_HIDDEN;
        } else {
            spinner->signed_flags |= GIZSPINNER_FLAG_HIDDEN;
        }
    } else {
        spinner->rotation = spinner->initial_rotation;
        GameAnimSet_JumpToAnimPos(spinner->anim_set, 0.0f);
    }
    spinner->spin_timer = 0.0f;
    spinner->target_rotation = spinner->rotation;
    spinner->previous_rotation = spinner->rotation;
    spinner->room_index = -1;
    spinner->state = GameAnimSet_IsAnimationReset(spinner->anim_set) != 0 ? 0 : (spinner->anim_set->state == GAMEANIMSET_STATE_AT_END) + 1;
    spinner->state_flags =
        (spinner->state_flags & ~(SPINNER_STATE_NUDGE_POSITIVE | SPINNER_STATE_NUDGE_NEGATIVE)) | SPINNER_STATE_NO_JUDDER;
    NuMtxSetRotationY(&spinner->matrix, spinner->initial_rotation);
    NuMtxTranslate(&spinner->matrix, &spinner->position);
    NewTerrPlatformsOff();
    if (NuSpecialGetMtx(&spinner->special) != NULL) {
        spinner->ground_height = GameShadow(NULL, &NuSpecialGetMtx(&spinner->special)->translation, 5.0f, -1);
    } else {
        spinner->ground_height = LevelConfigFarDistance;
    }
    if ((f64)spinner->ground_height != GameObjectNearFloorNoFloorHeight && ShadowInfo() == 2) {
        spinner->state_flags |= SPINNER_STATE_SHADOW;
    }
}

void GizSpinner_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo == NULL) {
        return;
    }
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (active) {
        spinner->flagsaa &= ~0x22;
        spinner->flags84 &= ~0x20;
    } else {
        spinner->paused = 1;
    }
}

extern "C" NUVEC *GizSpinner_GetPos(GIZMO *gizmo_pointer) {
    GIZMO *gizmo = gizmo_pointer;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &gizmo->spinner->position;
}

void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration);
void GameAntinode_UnregisterAntiNode(void *system, void *node);

// from lb1 gameapi/unk_005b2ce0.cpp
static void SpinnerSetVisibilityUnk005a61d0(SPINNER *spinner, i32 visible) {
    numtx_s matrix;
    if (visible != 0) {
        spinner->flagsaa &= ~4;
        if (spinner->platform_id == -1) {
            i32 instance = NuSpecialGetInstanceix((nuhspecial_s *)&spinner->special);
            FindPlatInst(instance);
            NuMtxSetIdentity(&matrix);
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, spinner->s7c);
            NuMtxTranslate(&matrix, &spinner->position);
            spinner->mtx = matrix;
            if (NuSpecialCompare((nuhspecial_s *)&spinner->special, &thingsSceneBase) != 0) {
                if (LEGOTHINGSSCENE_TER_SPINBASE != -1) {
                    spinner->platform_id = NewPlatPickupInst(&spinner->mtx, LEGOTHINGSSCENE_TER_SPINBASE);
                } else {
                    spinner->platform_id = -1;
                }
                for (i32 arm = 0; arm < spinner->type; ++arm) {
                    if (LEGOTHINGSSCENE_TER_SPINARM != -1) {
                        spinner->arms[arm].platform_id = NewPlatPickupInst(&spinner->arms[arm].mtx, LEGOTHINGSSCENE_TER_SPINARM);
                    } else {
                        spinner->arms[arm].platform_id = -1;
                    }
                    PlatInstRotate(spinner->arms[arm].platform_id, 1);
                }
            } else {
                spinner->platform_id = (i16)NewPlatInst(&spinner->mtx, instance);
            }
        }
        if (spinner->antinode == NULL) {
            if (spinner->uflagsaa & 0x100) {
                spinner->antinode = (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.165f,
                                                                                     1.0f, 1.0f, spinner->s7c, 0, 0.0f);
            } else {
                spinner->antinode = (SpinnerAntiNode *)GameAntinode_RegisterAntiNode(WORLD->game_antinode_sys, &spinner->position, 0.66f,
                                                                                     1.0f, 1.0f, spinner->s7c, 0, 0.0f);
            }
        }
    } else {
        spinner->flagsaa |= 4;
        DeletePlatinst(spinner->platform_id);
        spinner->platform_id = -1;
        for (i32 arm = 0; arm < spinner->type; ++arm) {
            if (spinner->arms[arm].platform_id != -1) {
                DeletePlatinst(spinner->arms[arm].platform_id);
                spinner->arms[arm].platform_id = -1;
            }
        }
        if (spinner->antinode != NULL) {
            GameAntinode_UnregisterAntiNode(WORLD->game_antinode_sys, spinner->antinode);
            spinner->antinode = NULL;
        }
    }
}

struct nuspecial_s;

struct NUDISPLAYSPECIAL;

struct nugscn_s;

struct SpinnerAntiNode;

// from lb1 gameapi/unk_005a4410.cpp
void GizSpinner_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        SpinnerSetVisibilityUnk005a61d0((SPINNER *)gizmo->object, visible);
    }
}

extern "C" void GizSpinner_GetSpinnerPos(GIZSPINNER_s *spinner, NUVEC *position) {
    if (position != NULL && spinner != NULL) {
        *position = spinner->position;
    }
}

extern "C" i32 GizSpinner_UsingSpecial(void *results_ptr, WORLDINFO *world_ptr, i32 capacity, char *name) {
    GIZMO **results = (GIZMO **)results_ptr;
    WORLDINFO *world = world_ptr;
    i32 count = 0;
    i32 type_id = -1;
    i32 index;
    nuhspecial_s special;
    GIZSPINNER_s *cached_spinner;
    if (results == NULL || world == NULL || world->spinners == NULL) {
        return 0;
    }
    NuSpecialFind(world->current_gscn, &special, name, 0);
    if (NuSpecialExistsFn(&special) == 0) {
        return 0;
    }
    cached_spinner = world->spinners;
    for (index = 0; index < world->current_level->max_spinners; ++index, ++cached_spinner) {
        GAMEANIMOBJ *object;
        i32 searching;
        if (count >= capacity) {
            break;
        }
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) == 0) {
            continue;
        }
        object = cached_spinner->anim_set->objects;
        searching = 1;
        for (; object != NULL && searching != 0; object = object->next) {
            if (NuSpecialCompare(&special, &object->special) != 0) {
                GIZMO *gizmo = GizmoFindByName(world->gizmo_sys, type_id, name);
                if (gizmo != NULL) {
                    type_id = gizmo->type_id;
                    results[count++] = gizmo;
                    searching = 0;
                }
            }
        }
    }
    return count;
}

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;

    union {
        void (*fn[5])(struct bolt_s *);

        struct {
            u8 pad44_48[0x4];
            u16 target_deg_near;
        };
    };

    u8 pad58[0x60 - 0x58];

    union {
        u64 flags;

        struct {
            u8 pad60_64[0x4];
            f32 target_dist_near;
        };
    };

    i16 sfx_shoot;
    i16 sfx_hit;

    union {
        nuhspecial_s obj;

        struct {
            u8 pad6c_70[0x4];
            f32 target_dist_mid;
            u16 target_deg_near_74;
            u16 target_deg_mid;
        };
    };

    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

struct bolt {
    struct BoltTypeKw_s *type;
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xa0 - 0x94];
    nuvec_s velocity;
    u8 gapac[0x100 - 0xac];
    u16 platform_id;
    u8 gap102[0x10a - 0x102];
    i8 b10a;
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal;
};

struct SpinnerAnimObj5b4870 {
    char pad0[0x68];
    GAMEANIMSET *set;
    char pad6c[0x78 - 0x6c];
    f32 f78;

    i16 s7c;
    i16 s7e;
    i16 s80;
    char pad82[2];
    u32 flags;
    char pad88;
    u8 b89;
    char pad8a;
    u8 b8b;
    char pad8c[4];
    f32 f90;
};

i32 FUN_005a5c20(SpinnerAnimObj5b4870 *p, i32 dir);
void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal, u8 *flags);
void Bolt_PlayHitSfx(bolt_s *bolt);

// from lb1 gameapi/unk_005b2ce0.cpp
static void FUN_005a65d0(SPINNER *spinner, bolt *bolt, u8 *hit_flags) {
    GameObject_s *owner = bolt->owner;
    if (spinner == NULL || (spinner->flags84 & 8)) {
        return;
    }
    i32 state = FUN_005a5c20((SpinnerAnimObj5b4870 *)spinner, bolt->b10a);
    if ((state == 2 || state == 1) && hit_flags != NULL) {
        GameAudio_PlaySfx(0x32, &bolt->position, 0, 0);
        Bolt_AddDeflectedBolt((bolt_s *)bolt, &bolt->velocity, &bolt->normal, hit_flags);
    }
    NewRumble(owner->p112c->pad, 0.5f, 0);
    Bolt_PlayHitSfx((bolt_s *)bolt);
}

struct bolt_s {
    struct BoltTypeKw_s *type;  // 0x00
    struct GameObject_s *owner; // 0x04
    NUMTX orientation;          // 0x08
    NUMTX effect_orientation;   // 0x48
    NUVEC position;             // 0x88
    NUVEC previous_position;    // 0x94
    NUVEC velocity;             // 0xa0
    NUVEC direction;            // 0xac
    NUVEC ray_end;              // 0xb8
    f32 scale;                  // 0xc4
    f32 time;                   // 0xc8
    f32 speed;                  // 0xcc
    f32 lifetime;               // 0xd0
    f32 radius;                 // 0xd4
    f32 collision_radius;       // 0xd8
    f32 ray_time;               // 0xdc
    f32 ray_radius;             // 0xe0
    f32 floor_height;           // 0xe4
    f32 reflection_height;      // 0xe8
    f32 acceleration_y;         // 0xec
    u64 flags;                  // 0xf0
    u32 hit_flags;              // 0xf8
    u16 surface_x_rotation;     // 0xfc
    u16 surface_z_rotation;     // 0xfe
    i16 hit_platform;           // 0x100
    u8 pad102[0x106 - 0x102];
    u8 active;                   // 0x106
    u8 type_id;                  // 0x107
    u8 drawn;                    // 0x108
    u8 index;                    // 0x109
    i8 impact_surface;           // 0x10a
    i8 owner_surface;            // 0x10b
    NUVEC bounds_min;            // 0x10c
    NUVEC bounds_max;            // 0x118
    NUVEC hit_normal;            // 0x124
    NUVEC dogfight_hit_position; // 0x130
};

// from lb1 gameapi/unk_005b2cc0.cpp
i32 GizSpinner_BoltHitPlat(WORLDINFO_s *world, void *unused, bolt_s *bolt, u8 *hit_flags) {
    SPINNER *spinner = ((struct SPINNER_s *)world->spinners);
    i32 count = world->spinner_count;
    for (i32 i = 0; i < count; i++, spinner++) {
        if (spinner != NULL && spinner->add_gizmo && !spinner->baa_2) {
            if (spinner->paused || spinner->baa_5 || (spinner->baa_9 && !(bolt->type->flags & 0x400000000ULL))) {
                if ((u16)spinner->platform_id == (u16)bolt->hit_platform) {
                    return 1;
                }
            }
            if ((u16)spinner->platform_id == (u16)bolt->hit_platform) {
                FUN_005a65d0(spinner, (struct bolt *)bolt, hit_flags);
                return 1;
            }
            for (i32 arm = 0; arm < spinner->type; arm++) {
                if ((u16)spinner->arms[arm].platform_id == (u16)bolt->hit_platform) {
                    FUN_005a65d0(spinner, (struct bolt *)bolt, hit_flags);
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Unk_InlineUser_005a65d0(SPINNER *spinner, bolt *bolt, u8 *hit_flags) {
    FUN_005a65d0(spinner, bolt, hit_flags);
}

struct bolt_5a6660 {
    struct BoltTypeKw_s *type;
    struct GameObject_s *owner;
    u8 gap8[0x88 - 0x8];
    nuvec_s position;
    u8 gap94[0xa0 - 0x94];
    nuvec_s velocity;
    u8 gapac[0x100 - 0xac];
    u16 platform_id;
    u8 gap102[0x10a - 0x102];
    i8 b10a;
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal;
};

void FUN_005b5230(SPINNER *spinner, bolt_5a6660 *bolt_5a6660, u8 *hit_flags);

// from lb1 gameapi/unk_005b2ce0.cpp
struct GIZSPINNER_s *GizSpinner_Find(WORLDINFO *world_, NUVEC *position_, i32 include_pushed) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_;
    nuvec_s *position = (nuvec_s *)position_;
    f32 best = 1.5625f;
    SPINNER *found = NULL;
    nuvec_s spinner_pos;
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26) && (include_pushed || !(spinner->flags84 & 8))) {
            spinner_pos = spinner->position;
            f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
            if (distance < best) {
                best = distance;
                found = spinner;
            }
        }
    }
    return (GIZSPINNER_s *)found;
}

// from lb1 gameapi/unk_005b2ce0.cpp
SPINNER *GizSpinner_FindNearest(nuvec_s *position, WORLDINFO_s *world, f32 *distance_out) {
    f32 best = 1000000000.0f;
    SPINNER *found = NULL;
    nuvec_s spinner_pos;
    if (world->spinners == NULL) {
        return NULL;
    }
    for (i32 i = 0; i < world->current_level->max_spinners; i++) {
        SPINNER *spinner = (SPINNER *)&world->spinners[i];
        if ((spinner->uflagsaa & 1) && !(spinner->uflagsaa & 0x26)) {
            spinner_pos = spinner->position;
            f32 distance = NuVecDistSqr(position, &spinner_pos, NULL);
            if (distance < best) {
                best = distance;
                found = spinner;
            }
        }
    }
    if (distance_out != NULL) {
        *distance_out = best;
    }
    return found;
}

extern "C" i32 GizSpinner_GetOutput(GIZMO *gizmo_pointer, i32 output_index, i32 unused) {
    GIZSPINNER_s *spinner = gizmo_pointer->spinner;
    if (spinner != NULL) {
        return GizSpinner_WithinOutput(spinner) == output_index;
    }
    return 0;
}

struct CHARCONTEXTINFO_s {
    u8 pad0[0x8 - 0x0];
    u64 flags; // 0x08
};
typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;
extern CHARCONTEXTINFO *CInfo;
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
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1c4 - 0x1a5];
    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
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

void GameCam_Judder(struct gamecamera_s *camera, f32 amount, i32 axis, nuvec_s *source);

// from lb1 gameapi/unk_005b2cc0.cpp
extern "C" void GizSpinner_Update(struct GIZSPINNER_s *spinner_) {
    struct SPINNER_s *spinner = (struct SPINNER_s *)spinner_;
    u32 flags = spinner->flags84;
    i32 no_judder = flags & 0x10;
    flags &= ~0x10;
    i32 nudge_positive = flags & 0x100;
    i32 nudge_negative = flags & 0x200;
    flags &= ~0x300;
    spinner->flags84 = flags;
    i32 stopped = 0;
    if (flags & 0x20) {
        GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
        stopped = 1;
    }
    nuvec_s minimum;
    nuvec_s maximum;
    minimum.x = spinner->position.x - spinner->f9c;
    maximum.x = (f32)((f64)spinner->f9c + spinner->position.x);
    minimum.z = spinner->position.z - spinner->f9c;
    maximum.z = (f32)((f64)spinner->f9c + spinner->position.z);
    if (!(spinner->flags84 & 0xc)) {
        GameObject_s *object = ((struct GameObject_s *)Obj);
        for (i32 index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
            if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) || object->b257 != 0 || (object->flags1288 & 0x20) ||
                (CInfo[object->character_context].flags & 0x40000000) || (CInfo[object->character_context].flags & 0x8000) ||
                minimum.x > object->collision_max.x || maximum.x < object->collision_min.x || minimum.z > object->collision_max.z ||
                maximum.z < object->collision_min.z) {
                continue;
            }
            f32 radius = (f32)(object->radius + (spinner->f9c + 0.5));
            f32 dx = object->position.x - spinner->position.x;
            f32 dz = object->position.z - spinner->position.z;
            f32 radius_squared = radius * radius;
            if (!(dx * dx + dz * dz < radius_squared)) {
                continue;
            }
            u16 radial = dx != 0.0f || dz != 0.0f ? NuAtan2D(dx, dz) : qrand();
            u16 movement;
            f32 speed;
            if (object->velocity.x == 0.0f && object->velocity.z == 0.0f) {
                movement = object->facing_angle;
                speed = object->p54->game_character->tiptoe_speed;
            } else {
                movement = NuAtan2D(object->velocity.x, object->velocity.z);
                speed = NuFsqrt(object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z);
                if (speed < object->p54->game_character->tiptoe_speed) {
                    speed = object->p54->game_character->tiptoe_speed;
                } else if (speed < object->p54->game_character->run_speed) {
                    speed = object->p54->game_character->run_speed;
                }
            }
            if (RotDiff(radial, movement) < 0) {
                radial += 0xcaab;
            } else {
                radial += 0x3555;
            }
            object->velocity.x = NuSinApprox(radial) * speed;
            object->velocity.z = NuCosApprox(radial) * speed;
        }
    }
    if (stopped) {
        spinner->b89 = 0xff;
        spinner->f70 = GameAnimSet_GetCompletionRatio((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
        return;
    } else {
        i32 previous_state = spinner->b8a;
        f32 play_speed;
        if (spinner->f90 > 0.0f) {
            f32 remaining = spinner->f90 - FRAMETIME;
            spinner->f90 = remaining;
            if (remaining <= 0.0f) {
                spinner->s7c = spinner->s7e;
                GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
                spinner->f90 = 0.0f;
            } else {
                f32 phase = (f32)(1.0 - remaining * 4.0);
                f32 blend = NuSinApprox((i32)(phase * 16384.0));
                i32 difference = RotDiff(spinner->s80, spinner->s7e);
                if ((spinner->flags84 & 1) && difference < 0) {
                    difference += 0x10000;
                } else if (!(spinner->flags84 & 1) && difference > 0) {
                    difference -= 0x10000;
                }
                spinner->s7c = (u16)(difference * blend + spinner->s80);
            }
        } else if (spinner->b89 != 0xff) {
            if ((spinner->b89 == 0x1e && !(spinner->flags84 & 4)) || (spinner->b89 != 0x1e && (spinner->flags84 & 4))) {
                play_speed = ((gameanimset_s *)spinner->parts)->state == 2 ? 0.0f : spinner->f78;
            } else {
                play_speed = GameAnimSet_IsAnimationReset((struct gameanimset_s *)(gameanimset_s *)spinner->parts) ? 0.0f : -spinner->f78;
            }
            if (play_speed != 0.0f) {
                GameAnimSet_Play((struct gameanimset_s *)(gameanimset_s *)spinner->parts, play_speed, 1);
            } else {
                GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
            }
        } else if ((spinner->uflagsaa & 0x10) && (!(spinner->flags84 & 0x400) || ((gameanimset_s *)spinner->parts)->state != 2) &&
                   spinner->f90 <= 0.0f) {
            if (spinner->f90 > -0.0f) {
                spinner->f90 -= FRAMETIME;
                GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
            } else {
                if (GameAnimSet_IsAnimationReset((struct gameanimset_s *)(gameanimset_s *)spinner->parts)) {
                    play_speed = 0.0f;
                } else {
                    play_speed = -spinner->f2d8;
                    if ((spinner->flags84 & 6) != 0 && (spinner->flags84 & 6) != 6) {
                        spinner->s7c += (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * -5461.0));
                    } else {
                        spinner->s7c += (u16)(spinner->f2d8 / spinner->f78 * (FRAMETIME * 5461.0));
                    }
                }
                if (play_speed != 0.0f) {
                    GameAnimSet_Play((struct gameanimset_s *)(gameanimset_s *)spinner->parts, play_speed, 1);
                } else {
                    GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
                }
            }
        } else {
            GameAnimSet_Stop((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
            spinner->flags84 &= ~0x40;
        }
        numtx_s matrix;
        NuMtxSetRotationYInline(&matrix.m00, spinner->s7c);
        if (nudge_positive) {
            NuMtxRotateYInline(&matrix.m00, 0x222);
        } else if (nudge_negative) {
            NuMtxRotateYInline(&matrix.m00, -0x222);
        }
        NuMtxTranslate(&matrix, &spinner->position);
        spinner->b8a = GameAnimSet_IsAnimationReset((struct gameanimset_s *)(gameanimset_s *)spinner->parts)
                           ? 0
                           : (((gameanimset_s *)spinner->parts)->state == 2) + 1;
        if (!no_judder && previous_state == 1 && spinner->b8a != 1) {
            NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
            GameCam_Judder(((struct gamecamera_s *)GameCam), -0.2f, 0, NULL);
            GameAudio_PlaySfx(0x42, &spinner->position, 0, 0);
            spinner->flags84 |= 0x2000;
        }
    }
    spinner->b89 = 0xff;
    spinner->f70 = GameAnimSet_GetCompletionRatio((struct gameanimset_s *)(gameanimset_s *)spinner->parts);
}

extern "C" void GizSpinners_Update(WORLDINFO *world_pointer, void *unused, f32 unused_time) {
    NUVEC position;
    WORLDINFO *world = world_pointer;
    if (world == NULL || world->spinners == NULL) {
        return;
    }
    for (i32 index = 0; index < world->current_level->max_spinners; ++index) {
        GIZSPINNER_s *spinner = &world->spinners[index];
        if ((spinner->flags & GIZSPINNER_FLAG_VALID) == 0) {
            continue;
        }
        u16 step = spinner->type != 0 ? (u16)(0x10000 / spinner->type) : 0;
        if (NuSpecialExistsFn(&spinner->own_special)) {
            numtx_s *draw_matrix = NuSpecialGetDrawMtx(&spinner->own_special);
            spinner->position.x = draw_matrix->m30;
            spinner->position.y = draw_matrix->m31;
            spinner->position.z = draw_matrix->m32;
            if (NuSpecialGetVisibilityFn(&spinner->own_special) != ((spinner->flags & GIZSPINNER_FLAG_HIDDEN) == 0)) {
                SpinnerSetVisibilityUnk005a61d0((SPINNER *)spinner, NuSpecialGetVisibilityFn(&spinner->own_special));
            }
        }
        NUMTX matrix;
        NuMtxSetRotationY(&matrix, 0);
        NuMtxRotateY(&matrix, spinner->initial_rotation + spinner->rotation);
        NuMtxTranslate(&matrix, &spinner->position);
        spinner->matrix = matrix;
        for (i32 arm = 0; arm < spinner->type; ++arm) {
            NuMtxSetRotationY(&matrix, 0);
            NuMtxRotateY(&matrix, spinner->initial_rotation + spinner->rotation);
            NuMtxRotateY(&matrix, arm * step);
            NuMtxTranslate(&matrix, &spinner->position);
            spinner->arms[arm].matrix = matrix;
        }
        if (GameAnimSet_GetVisibility(spinner->anim_set) == 0) {
            spinner->signed_flags |= GIZSPINNER_FLAG_INVISIBLE;
        } else if ((spinner->flags & GIZSPINNER_FLAG_INVISIBLE) != 0) {
            spinner->signed_flags &= ~GIZSPINNER_FLAG_INVISIBLE;
        }
        if ((spinner->flags & (GIZSPINNER_FLAG_INACTIVE | GIZSPINNER_FLAG_INVISIBLE)) != 0) {
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if ((spinner->flags & GIZSPINNER_FLAG_HIDDEN) == 0 && qrand() < 0x800) {
                position = spinner->position;
                position.y = (f64)position.y + (f64)0.3f;
                if (GizSpinnerGDeb_Fail[0] != -1) {
                    AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[GizSpinnerGDeb_Fail[0]].effect, &position, 2, 0, 0);
                }
                if (GizSpinnerGDeb_Fail[2] != -1) {
                    AddVariableShotDebrisEffect(WORLD->game_debris_sys->entries[GizSpinnerGDeb_Fail[2]].effect, &position, 2, 0, 0);
                }
            }
        }
        if ((spinner->flags & GIZSPINNER_FLAG_SHADOW_MODE_ONLY) != 0 && ShadowMode == 0) {
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if (SpinnerOwner(spinner) != NULL) {
                Player[index]->player.character_context = CHARACTER_CONTEXT_NONE;
                Player[index]->player.grapple = NULL;
            }
        }
        if (spinner->output_pause_time > 0.0f) {
            spinner->output_pause_time -= FRAMETIME;
            spinner->state_flags = (spinner->state_flags & ~SPINNER_STATE_PUSHED) | SPINNER_STATE_HALTED;
            if (spinner->output_pause_time <= 0.0f) {
                spinner->output_pause_time = 0.0f;
                spinner->state_flags &= ~SPINNER_STATE_HALTED;
            }
        }
        GizSpinner_Update(spinner);
        i32 output = GizSpinner_WithinOutput(spinner);
        if ((spinner->flags & 0x40) == 0 && output != -1 && spinner->output_pause_duration > 0.0f) {
            spinner->output_pause_time = spinner->output_pause_duration;
            spinner->signed_flags |= 0x40;
            GAMEOBJECT *owner = SpinnerOwner(spinner);
            if (owner != NULL) {
                NewRumble(owner->player.pad->bound_pad, 0.8f, 0);
            }
        }
        if (output != -1) {
            if (spinner->spin_timer == 0.0f && (spinner->flags & GIZSPINNER_FLAG_INACTIVE) == 0 &&
                (spinner->flags & (GIZSPINNER_FLAG_SPRING_BACK | GIZSPINNER_FLAG_INVISIBLE)) == 0 &&
                (spinner->state_flags & SPINNER_STATE_PUSHABLE) != 0 &&
                ((spinner->state_flags & SPINNER_STATE_RELEASE_AT_END) == 0 || spinner->anim_set->state != GAMEANIMSET_STATE_AT_END)) {
                SpinnerSeekOutput(spinner, output);
            }
        } else {
            spinner->signed_flags &= ~0x40;
        }
    }
}

extern "C" f32 GizSpinner_GetNearestTargetPoint(GIZSPINNER_s *spinner, NUVEC *origin, NUVEC *position, NUVEC *direction,
                                                i32 check_direction) {
    NUVEC positions[8];
    NUVEC directions[8];
    f32 nearest_distance = 1000000000.0f;
    NUVEC *nearest_position = NULL;
    NUVEC *nearest_direction = NULL;
    i32 in_front = 0;
    i32 count = GizSpinner_GetTargetPoints(spinner, positions, directions);
    if (count == 0 || origin == NULL) {
        return -1.0f;
    }
    for (i32 i = 0; i < count; ++i) {
        f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
        if (check_direction != 0) {
            u16 angle = spinner->angle_offset - (0x10000 / spinner->type) * i - spinner->rotation - spinner->initial_rotation + 0x4000;
            NUVEC offset;
            in_front = 0;
            NuVecSub(&offset, origin, &spinner->position);
            NuVecRotateY(&offset, &offset, angle);
            if (offset.z >= 0.0f) {
                in_front = 1;
            }
        }
        if (distance < nearest_distance) {
            if (check_direction != 0) {
                if (in_front != 0) {
                    nearest_distance = distance;
                    nearest_position = &positions[i];
                    nearest_direction = &directions[i];
                }
            } else {
                nearest_distance = distance;
                nearest_position = &positions[i];
                nearest_direction = &directions[i];
            }
        }
    }
    if (nearest_position == NULL) {
        return -1.0f;
    }
    *position = *nearest_position;
    *direction = *nearest_direction;
    return nearest_distance;
}

extern "C" void GizSpinner_ResetAll(WORLDINFO *world, void *unused, SpinnerProgressEntry *progress) {
    i32 index;
    if (world == NULL || world->spinners == NULL || progress == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if ((world->spinners[index].flags & GIZSPINNER_FLAG_VALID) != 0) {
            SpinnerResetEntry(&world->spinners[index], &progress[index]);
        }
    }
    GizSpinners_Update(world, NULL, FRAMETIME);
}

extern f32 g_unk009c31e0;
extern u16 g_unk009c3214;
extern f32 g_unk009c3314;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;

// from lb1 gameapi/unk_005b2cc0.cpp
extern "C" i32 *GizSpinner_GetBestBoltTarget(struct gizmoset_s *unused_set, f32 *unused_point, nuvec_s *result_position,
                                             nuvec_s *result_velocity, void *unused, nuvec_s *position, nuvec_s *direction, f32 radius,
                                             f32 range_squared, i32 directional, i32 unused_a, i32 bolt_id) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMO *result = NULL;
    nuvec_s target_position = v000;
    nuvec_s aim = *direction;
    if (world->spinners == NULL) {
        return NULL;
    }
    f32 best_alignment = 0.0f;
    nuvec_s minimum;
    nuvec_s maximum;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    i32 index = 0;
    GIZMOSET *set = &world->gizmo_sys->sets[spinner_gizmotype_id];
    for (; index < set->count; ++index, set = &world->gizmo_sys->sets[spinner_gizmotype_id]) {
        GIZMO *gizmo = &set->gizmos[index];
        SPINNER *spinner = (SPINNER *)&world->spinners[index];
        if (((spinner->uflagsaa == 0) & 1) || (spinner->uflagsaa & 0x26) != 0 || (spinner->flags84 & 8) != 0 ||
            spinner->position.x < minimum.x || spinner->position.x > maximum.x || spinner->position.z < minimum.z ||
            spinner->position.z > maximum.z) {
            continue;
        }
        target_position.y = spinner->position.y + spinner->f98;
        u16 step = spinner->type != 0 ? (u16)(0x10000 / spinner->type) : (u16)0x4000;
        u16 angle = (u16)(spinner->s8c + spinner->s82 + spinner->s7c + 0x8000);
        u16 tangent_angle = (u16)(angle + 0x4000);
        for (i32 arm = 0; arm < spinner->type; ++arm, angle += step, tangent_angle += step) {
            target_position.x = spinner->position.x + NuSinApprox(angle) * spinner->f94;
            target_position.z = spinner->position.z + NuCosApprox(angle) * spinner->f94;
            nuvec_s tangent;
            tangent.x = NuSinApprox(tangent_angle);
            tangent.z = NuCosApprox(tangent_angle);
            nuvec_s facing;
            f32 alignment;
            if (directional == 0) {
                NuVecRotateY(&facing, &v001, NuAtan2D(spinner->position.x - position->x, spinner->position.z - position->z));
                alignment = NuFabs(facing.z * tangent.z + facing.x * tangent.x);
            } else {
                alignment = NuFabs(direction->z * tangent.z + direction->x * tangent.x);
            }
            if (!(alignment > NuSinApprox(0x6000))) {
                continue;
            }
            nuvec_s delta;
            f32 distance = NuVecDistSqr(&target_position, position, &delta);
            if (!(distance < range_squared)) {
                continue;
            }
            if (directional == 0) {
                NuVecRotateY(&aim, &v001, NuAtan2D(target_position.x - position->x, target_position.z - position->z));
            } else {
                aim = *direction;
            }
            NuVecNorm(&delta, &delta);
            f32 dot = NuVecDot(&delta, &aim);
            u16 target_angle;
            if (distance < g_unk009c31e0 && directional != 0) {
                target_angle = g_unk009c3214;
            } else if (g_unk009c3314 > distance) {
                target_angle = g_unk009c30ec;
            } else {
                target_angle = g_unk009c30f0;
            }
            if (!(dot > NuCosApprox(target_angle))) {
                continue;
            }
            NuVecRotateY(&delta, &v001, NuAtan2D(target_position.x - position->x, target_position.z - position->z));
            alignment = delta.x * aim.x + delta.z * aim.z;
            if (!(alignment > best_alignment)) {
                continue;
            }
            best_alignment = alignment;
            *result_velocity = v000;
            *result_position = target_position;
            result = gizmo;
        }
    }
    return (i32 *)result;
}

struct HINT_s;

// from lb1 gameapi/unk_005b2ce0.cpp
i32 Spinners_UpdateHint(HINT_s *hint) {
    f32 distance;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (world->spinner_count < 1) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && (((GameObject_s *)Player[i])->flags1fc & 0x80)) {
            SPINNER *spinner = GizSpinner_FindNearest(&((GameObject_s *)Player[i])->position, world, &distance);
            if (spinner != NULL && (spinner->flags84 & 8) && distance < 2.25f) {
                return 1;
            }
        }
    }
    return 0;
}

i32 GizSpinner_HasBoltHit(void *world, void *a, void *b, nuvec_s *position, i32 c, f32 d, nuvec_s *e, nuvec_s *f, bolt_s *bolt, u32 g,
                          u8 *h) {
    return 0;
}

i32 spinner_gizmotype_id = -1;

typedef GIZMO *(*SPINNERBESTBOLTTARGETFN)(GIZMOSET *, f32 *, NUVEC *, NUVEC *, void *, NUVEC *, NUVEC *, f32, f32, i32, i32, i32);

ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    spinner_gizmotype_id = type_id;
    addtype.name = "Spinner";
    addtype.prefix = "";
    addtype.fns.options = sizeof(SPINNERPROGRESS);
    addtype.fns.get_max_gizmos_fn = GizSpinner_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = (void *)GizSpinner_AddGizmos;
    addtype.fns.early_update_fn = (void (*)(void *, void *, f32))GizSpinners_Update;
    addtype.fns.draw_fn = GizSpinner_Draw;
    addtype.fns.panel_draw_fn = GizSpinner_PanelDraw;
    addtype.fns.get_gizmo_name_fn = GizSpinner_GetGizmoName;
    addtype.fns.get_output_fn = GizSpinner_GetOutput;
    addtype.fns.get_output_name_fn = GizSpinner_GetOutputName;
    addtype.fns.get_num_outputs_fn = (void *)GizSpinner_GetNumOutputs;
    addtype.fns.activate_fn = GizSpinner_Activate;
    addtype.fns.set_visibility_fn = GizSpinner_SetVisibility;
    addtype.fns.get_pos_fn = (void *)GizSpinner_GetPos;
    addtype.fns.using_special_fn = (void *)GizSpinner_UsingSpecial;
    addtype.fns.bolt_hit_plat_fn = (GIZMO_BOLT_HIT_PLAT_FN)GizSpinner_BoltHitPlat;
    addtype.fns.get_best_bolt_target_fn = (SPINNERBESTBOLTTARGETFN)GizSpinner_GetBestBoltTarget;
    addtype.fns.bolt_hit_fn = (GIZMO_BOLT_HIT_FN)GizSpinner_HasBoltHit;
    addtype.fns.allocate_progress_data_fn = GizSpinner_AllocateProgressData;
    addtype.fns.clear_progress_fn = GizSpinner_ClearProgress;
    addtype.fns.store_progress_fn = GizSpinner_StoreProgressData;
    addtype.fns.reset_fn = (void (*)(void *, void *, void *))GizSpinner_ResetAll;
    addtype.fns.reserve_buffer_space_fn = GizSpinner_ReserveBufferSpace;
    addtype.fns.load_fn = GizSpinner_Load;
    return &addtype;
}

void Unk_005a7e10(void) {
}
