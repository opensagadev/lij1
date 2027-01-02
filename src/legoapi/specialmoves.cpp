// legoapi/specialmoves.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/objects/gameobjects.h"
#include "nu2api/nucore/nuvuvec.h"
#include "nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00938024 = -1;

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
static void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits, i16 *action) {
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

void Unk_0060b0c0(char *text);

void SpecialMoves_Configure(char *filename, variptr_u *buffer, variptr_u *buffer_end) {
    i32 done;
    SpecialMoves = NULL;
    SpecialMoveCount = 0;
    NUFPAR *parser = NuFParCreate(filename);
    if (parser == NULL) {
        Unk_0060b0c0(filename);
        return;
    }
    buffer->addr = (buffer->addr + 3) & ~3u;
    SpecialMoves = (SPECIALMOVE_s *)buffer->void_ptr;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "specialmove_start") == 0) {
            SPECIALMOVE_s *move = &SpecialMoves[SpecialMoveCount];
            memset(move->attacker_bits, 0, sizeof(move->attacker_bits));
            move->attacker_action = -1;
            move->victim_action = -1;
            memset(move->victim_bits, 0, sizeof(move->victim_bits));
            move->flags = 0;
            move->distance_apart = 0.0f;
            move->end_attacker_trans = 0xff;
            move->attacker_speed_x = 0.0f;
            move->start_attacker_trans = 0;
            move->attacker_speed_z = 0.0f;
            move->end_victim_trans = 0xff;
            move->victim_speed_x = 0.0f;
            move->victim_speed_z = 0.0f;
            move->sfx = -1;
            move->percent_chance = 100;
            done = 0;
            while (!done && NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buffer_ptr, "specialmove_end") == 0) {
                    u8 attacker = 0;
                    u8 victim = 0;
                    for (i32 i = 0; i < 19; i++) {
                        if (move->attacker_bits[i] != 0) {
                            attacker = 1;
                        }
                        if (move->victim_bits[i] != 0) {
                            victim = 1;
                        }
                        if (attacker != 0 && victim != 0) {
                            break;
                        }
                    }
                    if (attacker != 0 && move->attacker_action != -1 && victim != 0 && move->victim_action != -1) {
                        SpecialMoveCount++;
                    }
                    done = 1;
                } else if (NuStrICmp(parser->word_buffer_ptr, "attacker") == 0) {
                    SpecialMove_ConfigParticipant(parser, move->attacker_bits, &move->attacker_action);
                } else if (NuStrICmp(parser->word_buffer_ptr, "victim") == 0) {
                    SpecialMove_ConfigParticipant(parser, move->victim_bits, &move->victim_action);
                } else if (NuStrICmp(parser->word_buffer_ptr, "distance_apart") == 0) {
                    move->distance_apart = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "kill_victim_at_end") == 0) {
                    move->flags |= 2;
                } else if (NuStrICmp(parser->word_buffer_ptr, "kill_victim_at_release") == 0) {
                    move->flags |= 4;
                } else if (NuStrICmp(parser->word_buffer_ptr, "flash_victim_at_attack_end") == 0) {
                    move->flags |= 8;
                } else if (NuStrICmp(parser->word_buffer_ptr, "throw_kill_parts_up") == 0) {
                    move->flags |= 0x10;
                } else if (NuStrICmp(parser->word_buffer_ptr, "can_always_do") == 0) {
                    move->flags |= 1;
                } else if (NuStrICmp(parser->word_buffer_ptr, "victim_ignores_attacks") == 0) {
                    move->flags |= 0x20;
                } else if (NuStrICmp(parser->word_buffer_ptr, "last_opponent_only") == 0) {
                    move->flags |= 0x40;
                } else if (NuStrICmp(parser->word_buffer_ptr, "whip_only") == 0) {
                    move->flags |= 0x80;
                } else if (NuStrICmp(parser->word_buffer_ptr, "stun_victim_at_end") == 0) {
                    move->flags |= 0x100;
                } else if (NuStrICmp(parser->word_buffer_ptr, "percent_chance") == 0) {
                    move->percent_chance = NuFParGetInt(parser);
                    if (move->percent_chance > 100) {
                        move->percent_chance = 100;
                    }
                } else if (NuStrICmp(parser->word_buffer_ptr, "start_attacker_trans") == 0) {
                    move->start_attacker_trans = NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "end_attacker_trans") == 0) {
                    move->end_attacker_trans = NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "start_victim_trans") == 0) {
                    move->start_victim_trans = NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "end_victim_trans") == 0) {
                    move->end_victim_trans = NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "attacker_speed_x") == 0) {
                    move->attacker_speed_x = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "attacker_speed_z") == 0) {
                    move->attacker_speed_z = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "victim_speed_x") == 0) {
                    move->victim_speed_x = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "victim_speed_z") == 0) {
                    move->victim_speed_z = NuFParGetFloat(parser);
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx") == 0) {
                    move->sfx = 1;
                } else if (NuStrICmp(parser->word_buffer_ptr, "sfx_delay") == 0) {
                    SpecialMoves->sfx_frame = NuFParGetInt(parser);
                }
            }
            if (move->end_attacker_trans != -1 && move->end_attacker_trans < move->start_attacker_trans) {
                u8 swap = move->end_attacker_trans;
                move->end_attacker_trans = move->start_attacker_trans;
                move->start_attacker_trans = swap;
            }
            if (move->end_victim_trans != -1 && move->end_victim_trans < move->start_victim_trans) {
                u8 swap = move->end_victim_trans;
                move->end_victim_trans = move->start_victim_trans;
                move->start_victim_trans = swap;
            }
        }
    }
    NuFParDestroy(parser);
    if (SpecialMoveCount > 0) {
        buffer->void_ptr = &SpecialMoves[SpecialMoveCount];
    } else {
        SpecialMoves = NULL;
    }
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

void SpecialMove_Cancel(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    if ((LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && object->player.character_context == LEGOCONTEXT_SPECIALMOVE_ATTACKER &&
         object->player.special_move != -1) ||
        (LEGOCONTEXT_SPECIALMOVE_VICTIM != -1 && object->player.character_context == LEGOCONTEXT_SPECIALMOVE_VICTIM)) {
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        other = object->player.force_target;
        if (other != NULL &&
            ((LEGOCONTEXT_SPECIALMOVE_ATTACKER != -1 && other->player.character_context == LEGOCONTEXT_SPECIALMOVE_ATTACKER &&
              other->player.special_move != -1) ||
             (LEGOCONTEXT_SPECIALMOVE_VICTIM != -1 && other->player.character_context == LEGOCONTEXT_SPECIALMOVE_VICTIM))) {
            other->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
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

extern "C" void FUN_00595c80(GameObject_s *obj);

void FUN_0060c390(GameObject_s *o) {
    GameObject_s *obj = o;
    f32 frame = 0.0f;
    nuvec_s velocity = obj->v80;
    f32 x;
    f32 z;
    f32 *anim = AnimPlaying((ANIMPACKET *)obj->anim_packet, obj->animation_index, 1, 1);
    if (anim != NULL) {
        frame = *anim;
        if (g_unk00ad08dc == 0 && frame > SpecialMoves->sfx_frame && SpecialMoves->sfx_frame != -1) {
            FUN_00595c80(obj);
            g_unk00ad08dc = 1;
        }
        i32 end = SpecialMoves[obj->special_move].end_attacker_trans;
        if (end != -1 && frame >= end) {
            frame = -1.0f;
        }
    }
    if (frame > SpecialMoves[obj->special_move].start_attacker_trans) {
        FUN_0060bb80(obj->special_move, &x, &z);
        velocity.x = x * obj->anim_speed_mul;
        velocity.z = z * obj->anim_speed_mul;
        velocity.y = obj->v13a4.y;
        NuVecRotateY(&obj->v13a4, &velocity, (u16)obj->facing_angle);
    } else {
        obj->v13a4.x = 0.0f;
        obj->velocity.x = 0.0f;
        obj->v13a4.z = 0.0f;
        obj->velocity.z = 0.0f;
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
