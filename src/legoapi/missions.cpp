// legoapi/missions.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/items/base/collection.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/mission.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct SPECIALMOVE_s {
    i16 attacker_action;
    i16 victim_action;
    u32 attacker_bits[19];
    u32 victim_bits[19];
    u16 flags;
    u8 percent_chance;
    u8 b9f;
    u8 start_attacker_trans;
    u8 end_attacker_trans;
    u8 start_victim_trans;
    u8 end_victim_trans;
    f32 attacker_speed_x;
    f32 attacker_speed_z;
    f32 victim_speed_x;
    f32 victim_speed_z;
    f32 distance_apart;
    i16 sfx;
    i16 sfx_frame;
    u8 padbc[0xc0 - 0xbc];
};

static SPECIALMOVE_s *SpecialMoves = NULL;
extern i32 SpecialMoveCount;
extern i32 g_unk00ad08dc;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
extern "C" void Player_ClearContext(GameObject_s *object, i32 mode);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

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

i32 FUN_0060bb20(i32 idx) {
    if (idx != -1) {
        return SpecialMoves[idx].attacker_action;
    }
    return -1;
}

void Unk_InlineUser_0060b1a0(NUFPAR *parser, u32 *bits, i16 *action, i16 *move_action) {
    SpecialMove_ConfigParticipant(parser, bits, action, move_action);
}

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

f32 FUN_0060bb60(i32 idx) {
    if (idx != -1) {
        return SpecialMoves[idx].distance_apart;
    }
    return 0.0f;
}

void FUN_0060bb80(i32 idx, f32 *x, f32 *z) {
    if (idx >= 0 && idx <= SpecialMoveCount) {
        if (x != NULL) {
            *x = SpecialMoves[idx].attacker_speed_x;
        }
        if (z != NULL) {
            *z = SpecialMoves[idx].attacker_speed_z;
        }
    }
}

void FUN_0060bbd0(i32 idx, f32 *x, f32 *z) {
    if (idx >= 0 && idx <= SpecialMoveCount) {
        if (x != NULL) {
            *x = SpecialMoves[idx].victim_speed_x;
        }
        if (z != NULL) {
            *z = SpecialMoves[idx].victim_speed_z;
        }
    }
}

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

extern i32 nbaddies_can_see_players;

i32 SpecialMove_CanUse(i32 idx, GameObject_s *obj, GameObject_s *target, u32 flags) {
    if (idx != -1) {
        u32 move_flags = SpecialMoves[idx].flags;
        if ((move_flags & 0x40) && nbaddies_can_see_players > 1) {
            return 0;
        }
        if ((move_flags ^ flags) & 0x80) {
            return 0;
        }
        return !(target->flags140c & 0x20000000);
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

void FUN_0060bd00(i32 idx, GameObject_s *obj, f32 *out) {
    if (obj != NULL && out != NULL && idx >= 0 && idx <= SpecialMoveCount) {
        f32 distance = FUN_0060bb60(idx);
        out[0] = NuSinApprox((u16)obj->facing_angle) * distance;
        out[1] = 0.0f;
        out[2] = NuCosApprox((u16)obj->facing_angle) * distance;
    }
}

extern i32 LEGOCONTEXT_SPECIALMOVE_ATTACKER;
extern i32 g_unk00933d0c;
i32 qrand(void);

i32 FUN_0060bd60(GameObject_s *obj, GameObject_s *target, i32 flags) {
    SPECIALMOVE_s *move = SpecialMoves;
    if (move == NULL) {
        return -1;
    }
    if ((obj->b1fc & 0x80) && obj->f1238 > 0.0f) {
        return -1;
    }
    if (LEGOCONTEXT_SPECIALMOVE_ATTACKER == -1 || g_unk00933ca8 == -1) {
        return -1;
    }
    if (g_unk00933d0c != -1 && target->b9db == g_unk00933d0c) {
        return -1;
    }
    if (target->f1534 > 0.0f || target->invulnerable) {
        return -1;
    }
    for (i32 i = 0; i < SpecialMoveCount; i++, move++) {
        if (SpecialMove_CanUse(i, obj, target, flags) && (move->attacker_bits[obj->type15b0 / 32] & (1 << (obj->type15b0 % 32))) &&
            ((i32 *)obj->p50->p0c)[move->attacker_action] != 0 &&
            (move->victim_bits[target->type15b0 / 32] & (1 << (target->type15b0 % 32))) &&
            ((i32 *)target->p50->p0c)[move->victim_action] != 0 &&
            (!(target->b1fc & 0x80) || (!(target->f1534 > 0.0f) && !target->invulnerable)) &&
            (qrand() % 100 < move->percent_chance || (flags & 0x200))) {
            return i;
        }
    }
    return -1;
}

extern "C" i32 NuAtan2D(f32 dx, f32 dy);

void SpecialMove_Start(GameObject_s *obj, GameObject_s *target, i32 idx) {
    if (obj != NULL && target != NULL && idx != -1 && idx <= SpecialMoveCount) {
        obj->b9e4_10 = 1;
        obj->special_move = idx;
        obj->force_target = target;
        obj->s9d0 = FUN_0060bb20(obj->special_move);
        obj->facing_reversed = 0;
        obj->external_force = obj->v80;
        Player_ClearContext(target, 0);
        target->b9db = g_unk00933ca8;
        target->special_move = obj->special_move;
        target->force_target = obj;
        target->s9d0 = FUN_0060bb40(target->special_move);
        target->f98c = AnimDuration(target->type15b0, target->s9d0, 0.0f, 0.0f, 0);
        ResetAnimPacket((ANIMPACKET_s *)target->anim_packet, -1);
        i32 angle = NuAtan2D(target->position.x - obj->position.x, target->position.z - obj->position.z);
        obj->facing_angle = angle;
        *(u16 *)&target->facing_angle = angle + 0x8000;
        FUN_0060bd00(target->special_move, obj, &target->external_force.x);
        if (SpecialMoves[obj->special_move].sfx != -1 && SpecialMoves->sfx_frame != -1) {
            g_unk00ad08dc = 0;
        }
    }
}

extern i32 g_unk00acc2d4;
extern "C" i32 Player_HasInvincibility(GameObject_s *object);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 context);

static void SpecialMove_HitVictim(GameObject_s *obj) {
    if (FUN_0060bc20(obj->special_move, 0x10)) {
        g_unk00acc2d4 = 1;
    }
    i32 damage;
    if ((obj->force_target->b1fc & 0x80) && Player_HasInvincibility(obj->force_target)) {
        damage = 1;
    } else {
        damage = -1;
    }
    ObjHitObj(obj->force_target, obj, damage, 0x1000, 0, 1);
}

i32 FUN_0060c120(GameObject_s *obj) {
    if (LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && obj->b9db == LEGOCONTEXT_SPECIALMOVE_ATTACKER && obj->special_move != -1 &&
        obj->force_target != NULL && g_unk00933ca8 != -1 && obj->force_target->b9db == g_unk00933ca8) {
        if (FUN_0060bc20(obj->special_move, 4)) {
            SpecialMove_HitVictim(obj->force_target);
        }
        if (obj->force_target != NULL) {
            obj->force_target->b9db = -1;
        }
        return 1;
    }
    return 0;
}

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct Unk5f4550Obj;
i32 FUN_005d85a0(Unk5f4550Obj *a, u8 *b, i32 c);
i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);
extern f32 FRAMETIME;

void FUN_0060c240(GameObject_s *obj) {
    if (g_unk00933ca8 != -1 && obj->b9db == g_unk00933ca8) {
        if (obj->force_target == NULL) {
            obj->b9db = -1;
            return;
        }
        obj->f98c = obj->f98c - FRAMETIME;
        f32 frame = AnimListFrame((CHARACTERMODEL_s *)obj->p50, obj->s9d0, 0);
        f32 *anim = AnimPlaying((ANIMPACKET *)obj->anim_packet, obj->s9d0, 1, 0);
        if ((frame > 1.0f && anim != NULL && *anim >= frame) || obj->f98c <= 0.0f) {
            if (obj->b9e1 == 0) {
                FUN_005d85a0((Unk5f4550Obj *)obj->force_target, (u8 *)obj, -1);
                obj->b9e1 = 1;
            }
            if (obj->f98c <= 0.0f) {
                if (FUN_0060bc20(obj->special_move, 2)) {
                    SpecialMove_HitVictim(obj);
                    obj->b9db = -1;
                } else if (FUN_0060bc20(obj->special_move, 0x100)) {
                    obj->b9db = -1;
                    StunGameObject(obj, obj->force_target, 3.0f, 0x80200);
                } else {
                    obj->b9db = -1;
                }
            }
        }
    }
}

extern "C" f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
f32 NuFmin(f32 a, f32 b);

void FUN_0060c520(GameObject_s *obj) {
    f32 frame = 0.0f;
    GameObject_s *other = obj->force_target;
    nuvec_s origin = other->external_force;
    nuvec_s target;
    nuvec_s offset;
    f32 x;
    f32 z;
    f32 duration;
    f32 *anim;
    FUN_0060bb80(obj->special_move, &x, &z);
    if (x != 0.0f || z != 0.0f) {
        anim = AnimPlaying((ANIMPACKET *)obj->anim_packet, obj->animation_index, 1, 1);
        if (anim != NULL) {
            frame = *anim;
            if (SpecialMoves[obj->special_move].end_attacker_trans != 0xff) {
                f32 end = SpecialMoves[obj->special_move].end_attacker_trans;
                frame = NuFmin(frame, end);
            }
        }
        if (frame > SpecialMoves[obj->special_move].start_attacker_trans) {
            duration = AnimDuration(obj->type15b0, obj->animation_index, SpecialMoves[obj->special_move].start_attacker_trans, frame, 0);
            offset.x = duration * x;
            offset.y = 0.0f;
            offset.z = duration * z;
            NuVecRotateY(&offset, &offset, other->start_angle);
            origin.x = other->v80.x - offset.x;
            origin.z = other->v80.z - offset.z;
        }
    }
    target.x = obj->external_force.x + origin.x;
    target.y = GameShadow(obj, &obj->v80, 5.0f, 0);
    target.z = obj->external_force.z + origin.z;
    FUN_0060bbd0(obj->special_move, &x, &z);
    if (x != 0.0f || z != 0.0f) {
        anim = AnimPlaying((ANIMPACKET *)obj->anim_packet, obj->animation_index, 1, 1);
        if (anim != NULL) {
            frame = *anim;
            if (SpecialMoves[obj->special_move].end_victim_trans != 0xff) {
                f32 end = SpecialMoves[obj->special_move].end_victim_trans;
                frame = NuFmin(frame, end);
            }
        }
        if (frame > SpecialMoves[obj->special_move].start_victim_trans) {
            duration = AnimDuration(obj->type15b0, obj->animation_index, SpecialMoves[obj->special_move].start_victim_trans, frame, 0);
            offset.x = duration * x;
            offset.y = 0.0f;
            offset.z = duration * z;
            NuVecRotateY(&offset, &offset, other->start_angle);
            target.x += offset.x;
            target.z += offset.z;
        }
    }
    obj->velocity.x = obj->v13a4.x = (target.x - obj->position.x) * 10.0;
    obj->velocity.y = obj->v13a4.y = (target.y - obj->position.y) * 10.0;
    obj->velocity.z = obj->v13a4.z = (target.z - obj->position.z) * 10.0;
}

void FUN_0060c8c0(void) {
}
