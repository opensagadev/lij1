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

i32 NuStrICmp(const char *a, const char *b);
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
i32 ActionFromName(const char *name);

typedef struct GCDATA_s {
    void *f000;
    struct CHARLAYER_s *layers;
    char *layer_lookup;
    i32 f00c[2];
    u32 icon_special[3];
    f32 f020[4];
    i32 f030;
    i32 f034[6];
    f32 f04c[4];
    i32 f05c[4];
    u32 f06c;
    i32 f070[2];
    f32 f078[4];
    i32 f088[4];
    u32 f098;
    i32 f09c;
    u8 pada0[0xd0 - 0xa0];
    i32 f11c;
    f32 f0d4[3];
    f32 f12c[4];
    u32 flags13c;
    u32 abilities;
    u32 flags144;
    i32 f0fc;
    u32 flags_lo : 13;
    u32 floating : 1;
    u32 flying : 1;
    u32 flags_hi : 17;
    i32 f104;
    i32 f108[5];
    f32 f11c_[10];
    i32 f144;
    i16 f148[34];
    i16 f18c;
    i16 f18e;
    i8 f190[4];
    i16 f224;
    i16 f196;
    i8 f198[3];
    u8 pad19b[0x1a0 - 0x19b];
    i8 movement_type;
    i8 f22c[4];
    u8 pad1a5[0x1bc - 0x1a5];
    i32 f1bc;
    u8 f1c0[4];
    u16 f1c4;
    u16 f1c6;
    u8 pad1c8[0x1cb - 0x1c8];
    u8 layer_count;
} GCDATA;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern i32 CHARCOUNT;

// from lb1 gameapi/specialmove_unk.cpp
static void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits, i16 *action, i16 *move_action) {
    i32 character = -1;
    i32 variant = -1;
    u8 except = 0;
    u8 all = 0;
    u8 girls = 0;
    u8 boys = girls;
    i32 i;
    while (NuFParGetWord(parser)) {
        if (NuStrICmp(parser->word_buffer_ptr, "except") == 0) {
            except = 1;
        } else if (NuStrICmp(parser->word_buffer_ptr, "character") == 0) {
            if (NuFParGetWord(parser)) {
                character = CharIDFromName(parser->word_buffer_ptr);
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "variant") == 0) {
            if (NuFParGetWord(parser)) {
                variant = CharVariant_Find(parser->word_buffer_ptr);
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "moveaction") == 0) {
            if (NuFParGetWord(parser)) {
                *move_action = ActionFromName(parser->word_buffer_ptr);
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "action") == 0) {
            if (NuFParGetWord(parser)) {
                *action = ActionFromName(parser->word_buffer_ptr);
            }
        } else if (NuStrICmp(parser->word_buffer_ptr, "all") == 0) {
            all = 1;
        } else if (NuStrICmp(parser->word_buffer_ptr, "All_Girls") == 0) {
            girls = 1;
        } else if (NuStrICmp(parser->word_buffer_ptr, "All_Boys") == 0) {
            boys = 1;
        }
    }
    if (all) {
        for (i = 0; i < 10; i++) {
            bits[i] = (u32)-1;
        }
    }
    if (girls) {
        GCDATA *g = (GCDATA *)GCDataList;
        for (i = 0; i < CHARCOUNT; i++, g++) {
            if (g->flags13c & 0x20000) {
                if (except) {
                    bits[i / 32] &= ~(1 << (i % 32));
                } else {
                    bits[i / 32] |= (1 << (i % 32));
                }
            }
        }
    }
    if (boys) {
        GCDATA *g = (GCDATA *)GCDataList;
        for (i = 0; i < CHARCOUNT; i++, g++) {
            if (!(g->flags13c & 0x20000)) {
                if (except) {
                    bits[i / 32] &= ~(1 << (i % 32));
                } else {
                    bits[i / 32] |= (1 << (i % 32));
                }
            }
        }
    }
    if (character != -1) {
        if (except) {
            bits[character / 32] &= ~(1 << (character % 32));
        } else {
            bits[character / 32] |= (1 << (character % 32));
        }
    }
    if (variant != -1) {
        GCDATA *g = (GCDATA *)GCDataList;
        for (i = 0; i < CHARCOUNT; i++, g++) {
            if (g->movement_type == variant) {
                if (except) {
                    bits[i / 32] &= ~(1 << (i % 32));
                } else {
                    bits[i / 32] |= (1 << (i % 32));
                }
            }
        }
    }
}

void Unk_InlineUser_0060b1a0(NUFPAR *parser, u32 *bits, i16 *action, i16 *move_action) {
    SpecialMove_ConfigParticipant(parser, bits, action, move_action);
}

struct SPECIALMOVE_s {
    i16 attacker_action;
    i16 victim_action;
    i16 attacker_move_action;
    i16 victim_move_action;
    u32 attacker_bits[11];
    u32 victim_bits[11];
    u8 pad60[0xac - 0x60];
    f32 attacker_speed_x;
    f32 attacker_speed_z;
    f32 victim_speed_x;
    f32 victim_speed_z;
    f32 distance_apart;
    u16 flags;
    u8 percent_chance;
    u8 layer_bits;
    u8 start_attacker_trans_x;
    u8 end_attacker_trans_x;
    u8 start_attacker_trans_z;
    u8 end_attacker_trans_z;
    u8 start_victim_trans_x;
    u8 end_victim_trans_x;
    u8 start_victim_trans_z;
    u8 end_victim_trans_z;
    u8 bcc;
    u8 bcd;
    u8 start_attacker_rot_y;
    u8 end_attacker_rot_y;
    i32 dd0;
    i32 attacker_rot_dist_y;
    i16 sfx;
    i16 sfx_delay;
    f32 min_duration;
    f32 max_duration;
    i8 next_phase;
    u8 fps;
    u8 kill_victim_frame;
    u8 doomed_sfx;
};

extern SPECIALMOVE_s *SpecialMoves;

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

f32 Unk_InlineUser_0060b0d0(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0060b170(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 gameapi/specialmove_unk.cpp
i32 FUN_0060bb40(i32 idx) {
    if (idx != -1) {
        return *(i16 *)((char *)SpecialMoves + idx * 0xc0 + 2);
    }
    return -1;
}

extern i32 SpecialMoveCount;

// from lb1 gameapi/specialmove_unk.cpp
u32 FUN_0060bc20(i32 idx, u32 mask) {
    if (idx != -1) {
        if (mask != 0) {
            return *(u16 *)((char *)SpecialMoves + idx * 0xc0 + 0x9c) & mask;
        }
        return *(u16 *)((char *)SpecialMoves + idx * 0xc0 + 0x9c);
    }
    return 0;
}

extern i32 g_unk00933ca8;

// from lb1 gameapi/specialmove_unk.cpp
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_) {
    char *obj = (char *)obj_;
    if (obj != 0 && *(char *)(obj + 0x9c5) == g_unk00933ca8 && *(u8 *)(obj + 0x9c7) != 0xff) {
        if (*(u16 *)((char *)SpecialMoves + *(char *)(obj + 0x9c7) * 0xc0 + 0x9c) & 0x20) {
            return 1;
        }
    }
    return 0;
}
