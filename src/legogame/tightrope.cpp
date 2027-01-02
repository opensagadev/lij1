// legogame/tightrope.cpp: ported from saga-pc.
#include "legoapi/props/objects/tightrope.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
f32 Fabs_0062f2e0(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}

#define NUSINAPPROX_LINKAGE static

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox(i32 angle) {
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

extern "C" {

#include "lb1/legogame/leveldata_unk.h"
    i32 g_unk00939784 = -1;
    i32 g_unk00939788 = -1;
    i32 g_unk0096772c = -1;
    i32 g_unk00939790 = -1;
    i32 g_unk00939794 = -1;
    i32 g_unk00939798 = -1;
    i32 g_unk0093979c = -1;
    i32 g_unk009397a0 = -1;

    extern u16 g_unk00939854;

    u16 *g_unk00939858 = &g_unk00939854;
    f32 g_unk0093985c = 0.004f;
    typedef struct TIGHTROPE_s TIGHTROPE;

    // from lb1 gameapi/unk_00649750.cpp
    void *TightRopes_ReserveBufferSpace(void *world_ptr) {
        WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
        world->tightropes = NULL;
        world->tightrope_count = 0;
        if (((struct LEVELDATA_s *)world->current_level)->max_tightropes > 0) {
            world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3;
            world->tightropes = (TIGHTROPE *)world->giz_buffer.void_ptr;
            world->giz_buffer.addr += ((struct LEVELDATA_s *)world->current_level)->max_tightropes * sizeof(TIGHTROPE);
        }
        return world->tightropes;
    }

    struct TightRopeWalker {
        u8 pad0[0x9a8 - 0x0];
        TIGHTROPE *tightrope; // 0x9a8
        u8 pad9ac[0x9c5 - 0x9ac];
        i8 context; // 0x9c5
    };

    extern i32 g_unk00933c68;
    extern i32 g_unk00933c6c;
    extern i32 g_unk00933c70;

    void TightRope_Release(TightRopeWalker *obj) {
        if ((g_unk00933c68 != -1 || g_unk00933c6c != -1 || g_unk00933c70 != -1) &&
            (obj->context == g_unk00933c68 || obj->context == g_unk00933c6c || obj->context == g_unk00933c70) && obj->tightrope != NULL) {
            obj->tightrope->active--;
        }
    }

    struct TIGHTROPEPROGRESS_s {
        u32 active[1];  // 0x00
        u32 visible[1]; // 0x04
    };
    typedef struct TIGHTROPEPROGRESS_s TIGHTROPEPROGRESS;
    extern "C" i32 NuAtan2D(f32 dx, f32 dy);

    // from lb1 nu2api/numath/nuinline_scalar_unk.h
    static f32 NuFabs(f32 f) {
        u32 bits = *(u32 *)&f & 0x7fffffff;
        return *(f32 *)&bits;
    }

    // from lb1 gameapi/unk_00649750.cpp
    static void TightRope_Reset(TIGHTROPE *rope) {
        NuVecSub(&rope->direction, &rope->end, &rope->start_position);
        rope->angle = NuAtan2D(rope->direction.x, rope->direction.z);
        f32 len = NuVecMag(&rope->direction);
        rope->length = len;
        NuVecScale(&rope->direction, &rope->direction, 1.0f / len);
        rope->visible_5e = 1;
        rope->active_5e = 1;
        (*(f32 *)&rope->unknown_0060) = 0.0f;
        rope->active = 0;
        if (NuFabs(rope->direction.y) > 0.3f) {
            rope->steep = 1;
        }
    }

    // from lb1 gameapi/unk_00649750.cpp
    void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
        WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
        if (world == NULL) {
            return;
        }
        TIGHTROPE *rope = world->tightropes;
        if (rope == NULL) {
            return;
        }
        TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
        for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
            TightRope_Reset(rope);
            if (progress != NULL && i < 32) {
                i32 word = i / 32;
                u32 bit = 1 << (i & 31);
                rope->visible_5e = (progress->visible[word] & bit) != 0;
                rope->active_5e = (progress->active[word] & bit) != 0;
            }
        }
    }

    extern "C" i32 EdFileReadInt(void);
    extern "C" void EdFileRead(void *buf, i32 len);
    extern "C" void EdFileReadNuVec(nuvec_s *out);

    // from lb1 nu2api/numath/nuinline_scalar_unk.h
    static void NuVecZeroInline(f32 *v) {
        v[0] = v[1] = v[2] = 0.0f;
    }

    extern "C" u16 EdFileReadUnsignedShort(void);
    extern "C" u8 EdFileReadUnsignedChar(void);
    extern "C" char EdFileReadChar(void);

    // from lb1 gameapi/unk_00649750.cpp
    i32 TightRopes_Load(void *world_ptr, void *unused) {
        WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
        if (world->tightrope_count == 0) {
            i32 version = EdFileReadInt();
            world->tightrope_count = EdFileReadInt();
            for (i32 i = 0; i < world->tightrope_count; i++) {
                EdFileRead(world->tightropes[i].name, 0x10);
                EdFileReadNuVec(&world->tightropes[i].start_position);
                EdFileReadNuVec(&world->tightropes[i].end);
                if (version >= 4) {
                    EdFileReadNuVec(&(*(struct nuvec_s *)&world->tightropes[i].start_pitch));
                    EdFileReadNuVec(&(*(struct nuvec_s *)&world->tightropes[i].unknown_0024));
                } else {
                    NuVecZeroInline(&(*(struct nuvec_s *)&world->tightropes[i].start_pitch).x);
                    NuVecZeroInline(&(*(struct nuvec_s *)&world->tightropes[i].unknown_0024).x);
                }
                if (version >= 2) {
                    world->tightropes[i].s4c = EdFileReadUnsignedShort();
                    world->tightropes[i].s4e = EdFileReadUnsignedShort();
                    world->tightropes[i].s50 = EdFileReadUnsignedShort();
                    world->tightropes[i].s52 = EdFileReadUnsignedShort();
                    world->tightropes[i].b54 = EdFileReadUnsignedChar();
                    world->tightropes[i].b55 = EdFileReadUnsignedChar();
                    if (version >= 3) {
                        world->tightropes[i].b56 = EdFileReadChar();
                    }
                }
            }
            return 1;
        }
        return 0;
    }

    TIGHTROPE_s *TightRope_FindNearest(NUVEC *position, WORLDINFO *world, i32 *endpoint, f32 *distance_squared) {
        TIGHTROPE_s *rope = world->tightropes;
        TIGHTROPE_s *nearest = NULL;
        i32 nearest_endpoint = -1;
        f32 nearest_distance = 1000000000.0f;
        f32 distance;
        NUVEC *point;
        i32 index;
        i32 end;
        for (index = 0; index < world->tightrope_count; ++index, ++rope) {
            // The start and end positions are adjacent; the original walks them as two endpoints.
            for (end = 0, point = &rope->start; end < 2; ++end, ++point) {
                distance = NuVecDistSqr(position, point, NULL);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = rope;
                    nearest_endpoint = end;
                }
            }
        }
        if (endpoint != NULL) {
            *endpoint = nearest_endpoint;
        }
        if (distance_squared != NULL) {
            *distance_squared = nearest_distance;
        }
        return nearest;
    }
}
