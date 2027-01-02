// legoapi/gizminicut.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/trigger/minicut.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct minicut_part_s { // size 0x44
    char name[32];              // 0x00
    NUVEC *resolved_position;   // 0x20
    NUVEC position;             // 0x24
    f32 distance;               // 0x30
    u16 pitch;                  // 0x34
    u16 yaw;                    // 0x36
    u16 roll;                   // 0x38
    u16 padding;                // 0x3a
    f32 duration;               // 0x3c
    f32 field_of_view;          // 0x40
} MINICUT_PART;

typedef struct minicut_s { // size 0x30
    char name[16];         // 0x00
    MINICUT_PART *parts;   // 0x10
    i32 part_count;        // 0x14
    u8 played;             // 0x18
    u8 padding[1];         // 0x19
    u16 id;                // 0x1a
    f32 blend_in;          // 0x1c
    f32 tracking_speed;    // 0x20
    f32 blend_out;         // 0x24
    f32 hold_time;         // 0x28
    f32 end_time;          // 0x2c
} MINICUT;

i32 GizMiniCut_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world->current_level->max_minicuts;
}

// from lb1 gameapi/unk_00670260.cpp
i32 GizMiniCut_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    MINICUT *minicut = (MINICUT *)gizmo->object;
    switch (output_index) {
        case 0:
            return minicut->played == 3;
        case 1:
            return minicut->played >= 2;
    }
    return 0;
}

void GizMiniCut_AddGizmos(void *system, i32 type_id, void *world_ptr, void *data) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 i;
    if (world->minicuts == NULL) {
        return;
    }
    for (i = 0; i < world->minicut_count; ++i) {
        AddGizmo(system, type_id, NULL, &world->minicuts[i]);
    }
}

i32 GizMiniCut_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

const char *GizMiniCut_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case MINICUT_OUTPUT_PLAYED:
            return "Played";
        case MINICUT_OUTPUT_PLAYING:
            return "Playing";
    }
    return "Unknown!";
}

NUVEC *GizMiniCut_GetPos(GIZMO *gizmo) {
    MINICUT *cut;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    cut = (MINICUT *)gizmo->object;
    return cut->part_count != 0 ? cut->parts[0].resolved_position : NULL;
}

i32 GizMiniCut_UsingSpecial(GIZMO **results, void *world_ptr, i32 capacity, char *name) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 i;
    i32 j;
    i32 count = 0;
    if (world == NULL) {
        return 0;
    }
    for (i = 0; i < world->minicut_count; ++i) {
        MINICUT *cut = &world->minicuts[i];
        for (j = 0; j < cut->part_count; ++j) {
            if (NuStrICmp(cut->parts[j].name, name) == 0) {
                results[count++] = GizmoFindByName(world->gizmo_sys, -1, cut->name);
                if (count >= capacity) {
                    return -1;
                }
            }
        }
    }
    return count;
}

void *GizMiniCut_ReserveBufferSpace(WORLDINFO *world) {
    i32 i;
    world->minicuts = NULL;
    world->minicut_count = 0;
    if (world->current_level->max_minicuts != 0) {
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
        world->minicuts = (MINICUT *)world->giz_buffer.addr;
        world->giz_buffer.addr += world->current_level->max_minicuts * sizeof(MINICUT);
        memset(world->minicuts, 0, world->current_level->max_minicuts * sizeof(MINICUT));
        world->giz_buffer.addr = (world->giz_buffer.addr + 3) & ~3u;
        world->minicut_parts = (MINICUT_PART *)world->giz_buffer.addr;
        world->giz_buffer.addr += world->current_level->max_minicut_stages * world->current_level->max_minicuts * sizeof(MINICUT_PART);
        memset(world->minicut_parts, 0,
               world->current_level->max_minicut_stages * world->current_level->max_minicuts * sizeof(MINICUT_PART));
        for (i = 0; i < world->current_level->max_minicuts; ++i) {
            world->minicuts[i].parts = &world->minicut_parts[i * world->current_level->max_minicut_stages];
            world->minicuts[i].blend_out = 2.5f;
            world->minicuts[i].hold_time = 2.5f;
            world->minicuts[i].tracking_speed = 10.0f;
            world->minicuts[i].end_time = 10.0f;
            world->minicuts[i].blend_in = 0.0f;
            world->minicuts[i].part_count = 0;
            sprintf(world->minicuts[i].name, "Minicut %i", i + 1);
        }
    }
    return world->minicuts;
}

extern "C" i32 GizMiniCut_Load(void *world_ptr, void *data) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 i;
    i32 j;
    EdFileReadInt();
    world->minicut_count = EdFileReadInt();
    if (world->minicut_count > world->current_level->max_minicuts) {
        world->minicut_count = world->current_level->max_minicuts;
    }
    for (i = 0; i < world->minicut_count; ++i) {
        MINICUT *cut = &world->minicuts[i];
        i32 name_length = EdFileReadChar();
        EdFileRead(cut->name, name_length);
        cut->blend_in = EdFileReadFloat();
        cut->tracking_speed = EdFileReadFloat();
        cut->blend_out = EdFileReadFloat();
        cut->hold_time = EdFileReadFloat();
        cut->end_time = EdFileReadFloat();
        cut->part_count = EdFileReadChar();
        for (j = 0; j < cut->part_count; ++j) {
            MINICUT_PART *part = &cut->parts[j];
            i32 name_length = EdFileReadChar();
            EdFileRead(part->name, name_length);
            part->position.x = EdFileReadFloat();
            part->position.y = EdFileReadFloat();
            part->position.z = EdFileReadFloat();
            part->distance = EdFileReadFloat();
            part->pitch = (u16)EdFileReadShort();
            part->yaw = (u16)EdFileReadShort();
            part->roll = (u16)EdFileReadShort();
            part->duration = EdFileReadFloat();
            part->field_of_view = EdFileReadFloat();
        }
    }
    return 1;
}

// from lb1 gameapi/unk_00670260.cpp
char *GizMiniCut_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? (char *)gizmo->object : NULL;
}

void GizMiniCut_Update(void *world_ptr, void *data, f32 delta_time) {
    WORLDINFO *world = (WORLDINFO *)world_ptr;
    i32 i;
    if (world->minicuts == NULL) {
        return;
    }
    for (i = 0; i < world->minicut_count; ++i) {
        switch (world->minicuts[i].played) {
            case 0:
                break;
            case 1:
                if (MiniCutCam != 0) {
                    world->minicuts[i].played = 2;
                }
                break;
            case 2:
                if (MiniCutCam == 0) {
                    world->minicuts[i].played = 3;
                }
                break;
            case 3:
                break;
            default:
                continue;
        }
    }
}
