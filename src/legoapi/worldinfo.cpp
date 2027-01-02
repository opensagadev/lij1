// legoapi/worldinfo.cpp: ported from saga-pc.
#include <new>
#include "decomp.h"
#include "gameapi/edtools/edanim_internal.h"
#include "gameapi/edtools/edgra.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 g_unk00933e9c = -1;
}

/* World info, with GizmoSysClearLevelProgress (gizmo.c) before it and SetAreaPickupGravity
   (gizmopickups.c) after it. The PortalDoors functions stay in gizportal.c, which relies on C
   conversions. */

extern "C" {

    struct CameraWall {
        u8 pad0[0x8 - 0x0];
        f32 *line; // 0x08
    };

    extern i32 g_unk009361d0;
    i32 Players_AveragePos(struct nuvec_s *position, struct sockposition_s *socket_position);
    i32 StreamingInsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);

    // from lb1 gameapi/terrain_unk.cpp
    static i32 WorldInfo_SelectScene(WORLDINFO_s *world, nuvec_s *in_pos, i32 a, i32 b) {
        CameraWall *wall;
        nuvec_s pos;
        if (g_unk009361d0 != -1 && (wall = ((CameraWall **)*(void **)((u8 *)world + 0x2ad4))[g_unk009361d0]) != NULL) {
            if (in_pos != NULL) {
                pos = *in_pos;
            } else if (!Players_AveragePos(&pos, NULL)) {
                return 0;
            }
            f32 *l = wall->line;
            if (StreamingInsideLineXZ(pos.x, pos.z, l[0], l[2], l[3], l[5])) {
                g_unk00933e9c = a;
            } else {
                g_unk00933e9c = b;
            }
            return 1;
        }
        return 0;
    }

    i32 Unk_InlineUser_005b3b40(WORLDINFO_s *world, nuvec_s *in_pos, i32 a, i32 b) {
        return WorldInfo_SelectScene(world, in_pos, a, b);
    }

    void PortalDoors_Configure(WORLDINFO *world, char *config) {
        PORTALDOOR_s *cursor;
        NUFPAR *parser;
        world->portal_doors = NULL;
        world->portal_door_count = 0;
        if (world->current_gscn == NULL) {
            return;
        }
        parser = NuFParCreateMem("portaldoors", config, 0xffff);
        if (parser == NULL) {
            return;
        }
        world->giz_buffer.addr = (world->giz_buffer.addr + 3U) & ~3U;
        cursor = (PORTALDOOR_s *)world->giz_buffer.addr;
        world->portal_doors = cursor;
        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (NuStrICmp(parser->word_buffer_ptr, "portaldoor") != 0) {
                continue;
            }
            memset(cursor, 0, sizeof(*cursor));
            if (NuFParGetWord(parser) == 0 || NuSpecialFind(world->current_gscn, &cursor->special, parser->word_buffer_ptr, 1) == 0) {
                continue;
            }
            cursor->portal_id = (u8)NuFParGetInt(parser);
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buffer_ptr, "trigger_at_end") == 0) {
                    cursor->flags |= 1;
                }
            }
            ++world->portal_door_count;
            ++cursor;
        }
        NuFParDestroy(parser);
        if (world->portal_door_count > 0) {
            world->giz_buffer.addr = ((u32)cursor + 15U) & ~15U;
        } else {
            world->portal_doors = NULL;
        }
    }

    void PortalDoors_Update(WORLDINFO *world) {
        i32 index;
        PORTALDOOR_s *door = world->portal_doors;
        if (door == NULL) {
            return;
        }
        for (index = 0; index < world->portal_door_count; ++index, ++door) {
            NUINSTANIM *animation = (NUINSTANIM *)NuSpecialGetInstAnim(&door->special);
            if (animation != NULL) {
                const f32 end_frame = NuAnimEndFrameOld(door->special.scene->instance_animation_data[animation->animation_index]);
                const u16 flags = door->flags;
                i32 closed;
                if ((flags & PORTALDOOR_TRIGGER_AT_END) != 0) {
                    closed = !(animation->ltime >= end_frame);
                } else {
                    closed = !(animation->ltime > 1.0f);
                }
                if (!closed) {
                    if ((flags & PORTALDOOR_OPENED) == 0) {
                        NuPortalSetActive(world->current_gscn, door->portal_id, 1);
                        door->flags = (u16)((door->flags & ~PORTALDOOR_CLOSED) | PORTALDOOR_OPENED);
                    }
                } else if ((flags & PORTALDOOR_OPENED) != 0 || (flags & PORTALDOOR_CLOSED) == 0) {
                    NuPortalSetActive(world->current_gscn, door->portal_id, 0);
                    door->flags = (u16)((door->flags & ~PORTALDOOR_OPENED) | PORTALDOOR_CLOSED);
                }
            }
        }
    }

    void PortalDoors_Reset(WORLDINFO *world) {
        i32 index;
        PORTALDOOR_s *door = world->portal_doors;
        if (door != NULL) {
            for (index = 0; index < world->portal_door_count; ++index, ++door) {
                door->flags &= ~6;
            }
        }
    }

    void EquivalentObjects_Configure(WORLDINFO *world, char *config) {
        NUFPAR *parser;
        EQUIVALENT_GROUP *cursor;
        world->equivalent_groups = NULL;
        world->equivalent_group_count = 0;
        if (world->current_gscn == NULL) {
            return;
        }
        parser = NuFParCreateMem("equivalentobjects", config, 0xffff);
        if (parser == NULL) {
            return;
        }
        world->giz_buffer.addr = (world->giz_buffer.addr + 3U) & ~3U;
        cursor = (EQUIVALENT_GROUP *)world->giz_buffer.addr;
        world->equivalent_groups = cursor;
        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (NuStrICmp(parser->word_buffer_ptr, "equivalentobjects") != 0) {
                continue;
            }
            cursor->object_count = 0;
            cursor->byte_size = 4;
            while (NuFParGetWord(parser) != 0) {
                if (NuSpecialFind(world->current_gscn, &cursor->objects[cursor->object_count], parser->word_buffer_ptr, 1) != 0) {
                    ++cursor->object_count;
                    cursor->byte_size += sizeof(nuhspecial_s);
                }
            }
            if (cursor->object_count > 0) {
                cursor = (EQUIVALENT_GROUP *)((u8 *)cursor + cursor->byte_size);
                ++world->equivalent_group_count;
            }
        }
        NuFParDestroy(parser);
        if (world->equivalent_group_count > 0) {
            world->giz_buffer.addr = ((u32)cursor + 15U) & ~15U;
        } else {
            world->equivalent_groups = NULL;
        }
    }

    i32 EquivalentObject_Find(WORLDINFO *world, nuhspecial_s *special) {
        EQUIVALENT_GROUP *group;
        i32 group_index;
        i32 index;
        i32 candidate;
        if (special != NULL && NuSpecialExistsFn(special)) {
            group = world->equivalent_groups;
            if (group != NULL) {
                for (group_index = 0; group_index < world->equivalent_group_count; ++group_index) {
                    for (index = 0; index < group->object_count; ++index) {
                        if (NuSpecialCompare(special, &group->objects[index])) {
                            for (candidate = 0; candidate < group->object_count; ++candidate) {
                                if (NuSpecialGetVisibilityFn(&group->objects[candidate])) {
                                    *special = group->objects[candidate];
                                    return 1;
                                }
                            }
                            return 0;
                        }
                    }
                    group = (EQUIVALENT_GROUP *)((u8 *)group + group->byte_size);
                }
            }
        }
        return 0;
    }
}
