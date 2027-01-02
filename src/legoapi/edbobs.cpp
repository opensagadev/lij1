// legoapi/edbobs.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/legoapi_types.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0093a530[4] = {1.0f, 1.0f, 0.0f, 1.0f};
f32 g_unk0093a544 = 4.0f;
f32 g_unk0093a54c = 15.0f;
f32 g_unk0093a550 = 50.0f;

extern "C" i32 GetAnimDirection(NUINSTANIM *animation) {
    f32 tfactor;
    if (animation == NULL) {
        return -1;
    }
    tfactor = animation->tfactor;
    if (tfactor < 0.0f) {
        return 1;
    }
    if (tfactor > 0.0f) {
        return 0;
    }
    return -1;
}

extern "C" void DrawCross(NUVEC *position, f32 size, NUMTL *material, i32 colour) {
    if (material != NULL) {
        colour = ((u8)(i32)(material->diffuse_b * 255.0) << 8 | (u8)(i32)(material->diffuse_g * 255.0)) << 8 |
                 (u8)(i32)(material->diffuse_r * 255.0);
    }
    NuRndrLine3dDbg(position->x - size, position->y, position->z, position->x + size, position->y, position->z, colour);
    NuRndrLine3dDbg(position->x, position->y - size, position->z, position->x, position->y + size, position->z, colour);
    NuRndrLine3dDbg(position->x, position->y, position->z - size, position->x, position->y, position->z + size, colour);
}

extern "C" void edbobsDrawBox(NUVEC *minimum, NUVEC *maximum, i32 colour) {
    NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, maximum->x, minimum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, minimum->y, maximum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, minimum->x, minimum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, minimum->y, minimum->z, colour);
    NuRndrLine3dDbg(minimum->x, maximum->y, minimum->z, maximum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, maximum->y, minimum->z, maximum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(maximum->x, maximum->y, maximum->z, minimum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, maximum->y, maximum->z, minimum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, minimum->z, minimum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, minimum->z, maximum->x, maximum->y, minimum->z, colour);
    NuRndrLine3dDbg(maximum->x, minimum->y, maximum->z, maximum->x, maximum->y, maximum->z, colour);
    NuRndrLine3dDbg(minimum->x, minimum->y, maximum->z, minimum->x, maximum->y, maximum->z, colour);
}

extern "C" void edbobs_DrawCoordinateInfo(NUVEC *position, i32 x, i32 y) {
    const i32 row = 1000 + y * 8;
    NuQFntPrintEx(system_qfont, (x + 10) * 16, row, 0x10, "%.3f", position->x);
    NuQFntPrintEx(system_qfont, (x + 80) * 16, row, 0x10, "%.3f", position->y);
    NuQFntPrintEx(system_qfont, (x + 150) * 16, row, 0x10, "%.3f", position->z);
}

extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
void *FUN_005e4da0(void *set, void *scene, char *name, f32 a, f32 b, i32 c, void *ptr, char *prefix, char *suffix, i32 d);
void GameAnimSet_GetFrameRangeUnk005e36e0(GAMEANIMSET *set);

// from lb1 gameapi/unk_0066ddd0.cpp
i32 GizmoFileReadGameAnimSet(GAMEANIMSET *set, char *world, void (*read_data)(GAMEANIMOBJ *, u8), u8 version, char *prefix, char *suffix) {
    i32 success = 1;
    i32 i;
    u8 file_version = EdFileReadChar();
    u8 count = EdFileReadChar();
    for (i = 0; i < count; ++i) {
        char name[64];
        i32 length = EdFileReadChar();
        f32 start_frame;
        f32 end_frame;
        u32 flags;
        GAMEANIMOBJ *object;
        GAMEANIMOBJ missing;
        if (length) {
            EdFileRead(name, length);
        }
        start_frame = EdFileReadFloat();
        end_frame = EdFileReadFloat();
        flags = file_version > 1 ? EdFileReadInt() : 0;
        if (!length) {
            continue;
        }
        if (!set->object_pool || !set->object_pool->free_objects) {
            success = 0;
        }
        object = (GAMEANIMOBJ *)FUN_005e4da0(set, *(void **)(world + 0x140), name, start_frame, end_frame, 0, *(void **)(world + 0x2ad8),
                                             prefix, suffix, 0);
        if (!object) {
            memset(&missing, 0, sizeof(missing));
            object = &missing;
        }
        object->serialized_flags = flags;
        if (read_data) {
            read_data(object, version);
        }
        if (file_version < 3) {
            object->serialized_flags &= ~2u;
        }
    }
    GameAnimSet_GetFrameRangeUnk005e36e0(set);
    return success;
}

// from lb1 gameapi/unk_0066ddd0.cpp
void Unk_00648ec0(void) {
}
