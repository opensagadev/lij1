// legoapi/areas.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

LEVELDATA *Area_FindStatusLevel(AREA_DATA *area, i32 *index_out) {
    i32 index;

    if (index_out != NULL) {
        *index_out = -1;
    }
    if (area != NULL) {
        for (index = 0; index < area->level_count; ++index) {
            if ((LDataList[area->levels[index]].flags & LEVEL_STATUS) != 0) {
                if (index_out != NULL) {
                    *index_out = area->levels[index];
                }
                return &LDataList[area->levels[index]];
            }
        }
    }
    return NULL;
}

LEVELDATA *Area_FindNextPlayLevel(i32 level_index) {
    i32 area_index;
    i32 area_level_index;

    area_index = LDataList[level_index].area_index;
    area_level_index = LDataList[level_index].area_level_index;
    if (area_index != -1) {
        const i32 last = ADataList[area_index].level_count - 1;

        for (; area_level_index < last; ++area_level_index) {
            const i32 next = ADataList[area_index].levels[area_level_index];

            if ((LDataList[next].flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) == 0) {
                return &LDataList[next];
            }
        }
    }
    return &LDataList[level_index];
}

void SuperCounters_Reset(i32 area_index) {
    if (area_index != -1) {
        i32 index;

        if (ADataList[area_index].super_counters != NULL) {
            for (index = 0; index < ADataList[area_index].super_counter_count; ++index) {
                ADataList[area_index].super_counters[index].collected_count = 0;
            }
        }
    }
}

AREA_SUPERCOUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO *world, AREA_SUPERCOUNTER_PICKUP **pickup_out) {
    if (world->area != NULL && world->area->super_counters != NULL) {
        AREA_SUPERCOUNTER *counter = world->area->super_counters;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index, ++counter) {
            AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
            for (i32 pickup_index = 0; pickup_index < counter->pickup_count; ++pickup_index, ++pickup) {
                if (pickup->level_index == world->level_idx && NuStrICmp(pickup->name, name) == 0) {
                    if (pickup_out != NULL) {
                        *pickup_out = pickup;
                    }
                    return counter;
                }
            }
        }
    }

    if (pickup_out != NULL) {
        *pickup_out = NULL;
    }
    return NULL;
}

void SuperCounters_ResetProcessed(WORLDINFO *world) {
    i32 index;

    if (world->area != NULL && world->area->super_counters != NULL) {
        for (index = 0; index < world->area->super_counter_count; ++index) {
            world->area->super_counters[index].processed_flags &= (u8)~2;
        }
    }
}

i32 AreaFromMiniKitID(i32 id) {
    i32 index;
    for (index = 0; index < AREACOUNT; ++index) {
        if (ADataList[index].minikit_id == id) {
            return index;
        }
    }
    return -1;
}

extern "C" {
    NEW_MINI_PIECE NewMiniPiece[10] = {0};
}
extern "C" {
    AREA_GLOBALS AreaGlobals = {0};
    AREA_DATA *ADataList = 0;
    i32 AREACOUNT = 0;
}

extern "C" struct LEVELSAVE_s *Game_LevelSave;

extern "C" i32 SuperCounter_AnyCollected(AREA_SUPERCOUNTER *counter, WORLDINFO *world) {
    AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
    i32 index;
    i32 saved;
    LEVELSAVE_s *save;
    for (index = 0; index < counter->pickup_count; ++index, ++pickup) {
        if (world->area_index != -1) {
            for (saved = 0; saved < AreaGlobals.new_minikit_count; ++saved) {
                if (NewMiniPiece[saved].level == pickup->level_index && NuStrICmp(NewMiniPiece[saved].name, pickup->name) == 0) {
                    return 1;
                }
            }
        }
        if (Game_LevelSave != NULL) {
            save = &Game_LevelSave[pickup->level_index];
            for (saved = 0; saved < save->minikit_count; ++saved) {
                if (NuStrICmp(save->minikit_names[saved], pickup->name) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Append to areas.cpp; native573780316 +5738c0295. */

extern "C" AREA_SUPERCOUNTER *SuperCounters_FindPickup(WORLDINFO *world, void *gizmo, NUVEC *position, void *output_pointer) {
    AREA_SUPERCOUNTER_PICKUP **output = (AREA_SUPERCOUNTER_PICKUP **)output_pointer;
    if (world->area != NULL && world->area->super_counters != NULL) {
        AREA_SUPERCOUNTER *counter = world->area->super_counters;
        f32 closest = 1000000000.0f;
        AREA_SUPERCOUNTER *found_counter = NULL;
        AREA_SUPERCOUNTER_PICKUP *found_pickup = NULL;
        for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index, ++counter) {
            AREA_SUPERCOUNTER_PICKUP *pickup = counter->pickups;
            for (i32 index = 0; index < counter->pickup_count; ++index, ++pickup) {
                if (pickup->level_index == world->level_idx && pickup->gizmo == gizmo) {
                    if (pickup->position_gizmo == NULL) {
                        if (output != NULL) {
                            *output = pickup;
                        }
                        return counter;
                    }
                    NUVEC *draw_position = GizmoGetPos(world->gizmo_sys, pickup->position_gizmo);
                    if (draw_position != NULL) {
                        f32 distance = NuVecDistSqr(position, draw_position, NULL);
                        if (distance < closest) {
                            closest = distance;
                            found_counter = counter;
                            found_pickup = pickup;
                        }
                    }
                }
            }
        }
        if (output != NULL) {
            *output = found_pickup;
        }
        return found_counter;
    }
    if (output != NULL) {
        *output = NULL;
    }
    return NULL;
}

extern "C" void SuperCounters_FixUpGizmos(WORLDINFO *world) {
    if (world->area == NULL || world->area->super_counters == NULL) {
        return;
    }
    for (i32 counter_index = 0; counter_index < world->area->super_counter_count; ++counter_index) {
        AREA_SUPERCOUNTER_PICKUP *pickup = world->area->super_counters[counter_index].pickups;
        for (i32 index = 0; index < world->area->super_counters[counter_index].pickup_count; ++index, ++pickup) {
            pickup->gizmo = GizmoFindByName(world->gizmo_sys, -1, pickup->name);
            pickup->position_gizmo = NULL;
            memset(&pickup->position_special, 0, sizeof(pickup->position_special));
            if (pickup->position_name[0] != '\0') {
                if (pickup->use_special == 0) {
                    pickup->position_gizmo = GizmoFindByName(world->gizmo_sys, -1, pickup->position_name);
                } else {
                    NuSpecialFind(world->current_gscn, &pickup->position_special, pickup->position_name, 1);
                }
            }
        }
    }
}
