// legoapi/missions.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/items/base/collection.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/mission.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void Mission_Clear(MISSIONSYS *ms) {
    if (ms == NULL) {
        ms = MissionSys;
        if (ms == NULL) {
            return;
        }
    }
    ms->active_mission = NULL;
    ms->state = MISSION_STATE_NONE;
    ResetTimer(&ms->timer, 0.0f);
}

MISSIONDATA *Mission_Active(MISSIONSYS *system) {
    if (system == NULL) {
        system = MissionSys;
        if (system == NULL) {
            return NULL;
        }
    }
    if (system->state != MISSION_STATE_NONE && system->active_mission != NULL) {
        return system->active_mission;
    }
    return NULL;
}

i32 Mission_CurrentState(MISSIONSYS *system) {
    if (system == NULL) {
        system = MissionSys;
    }
    if (system == NULL) {
        return MISSION_STATE_NONE;
    }
    if (system->state != MISSION_STATE_NONE && system->active_mission != NULL) {
        return system->state;
    }
    return MISSION_STATE_NONE;
}

i32 Missions_PartyAvailable(MISSIONSYS *system) {
    i32 index;
    if (system == NULL) {
        system = MissionSys;
    }
    if (system != NULL) {
        for (index = 0; index < system->character_count; ++index) {
            if (Collection_Got(system->character_ids[index]) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

i32 Missions_NumCompleted(MISSIONSYS *system, MISSION_SAVE_READER *save, i32 complete) {
    i32 index;
    i32 total = 0;
    if (system == NULL) {
        system = MissionSys;
    }
    if (system != NULL) {
        for (index = 0; index < system->count; ++index) {
            if (complete != 0) {
                save->completed[index] = 1;
                if (save->best_times[index] == 0.0f) {
                    save->best_times[index] = (f32)system->missions[index].time - 1.0f;
                }
            }
            if (save->completed[index] != 0) {
                ++total;
            }
        }
    }
    return total;
}

GAMEOBJECT *Mission_FindTarget(MISSIONSYS *system, u64 *identity) {
    GAMEOBJECT *target;
    if (system == NULL) {
        system = MissionSys;
    }
    if (system != NULL) {
        target = FindGameObject(system->active_mission->find_character, 0, 0, 1, 0);
        if (identity != NULL) {
            *identity = target != NULL ? U64_PAIR(target->collision_identity_mask) : 0;
        }
        return target;
    }
    if (identity != NULL) {
        *identity = 0;
    }
    return NULL;
}

i32 Missions_PickupsOff(MISSIONSYS *system) {
    if (system == NULL) {
        system = MissionSys;
    }
    if (system == NULL) {
        return 0;
    }
    if (system->state == MISSION_STATE_NONE || system->active_mission == NULL || (system->flags & 1) != 0) {
        return 0;
    }
    return 1;
}

extern "C" void Cheats_TurnOff(i32 cheat);

void InitMission(MISSIONSYS *system, i32 index) {
    system->active_mission = &system->missions[index];
    system->state = 1; /* MISSION_STATE_ACTIVE */
    ResetTimer(&system->timer, 0.0f);
    Cheats_TurnOff(0);
}

// from lb1 gameapi/unk_0062d7c0.cpp
void Unk_0060b0c0(void) {
}
