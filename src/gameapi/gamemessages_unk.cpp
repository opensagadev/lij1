// gameapi/gamemessages_unk.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include <stdio.h>
#include <string.h>
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/gamelib/sock_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" ADDGAMEMSG AddGameMsg_Default;

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

struct Unk5b4d80Slot {
    u8 active;
    char pad1[0x117];
};

extern Unk5b4d80Slot g_unk00ab89d4[128];

f32 Unk_InlineUser_005b4d50(i32 angle) {
    return NuCosApprox(angle);
}

extern "C" void ResetGameMessages(void) {
    Unk5b4d80Slot *p;
    for (p = g_unk00ab89d4; (i32)p < (i32)(g_unk00ab89d4 + 128); p++) {
        p->active = 0;
    }
}

struct AGMSpecial {
    void *scene;
    void *special;
    void *display_special;
};

typedef struct AGMSlot {
    char *text;
    char text_buffer[0x78];
    nuvec_s position_a;
    nuvec_s target_position;
    nuvec_s position;
    nuvec_s start_position;
    f32 scale_initial;
    f32 target_scale;
    f32 scale_start;
    f32 scale_current;
    f32 elapsed;
    f32 duration;
    f32 c4;
    f32 c8;
    f32 scale_multiplier;
    f32 f_d0;
    f32 parameter_d4;
    u32 flags;
    u32 score;
    u16 e0, e2, e4;
    u16 icon;
    AGMSpecial special;
    u8 red, green, blue, alpha, f8, pad_f9;
    u16 pfa;
    u8 active, has_start, expired, pff, b100, player_index, b102, b103;
    u32 w104, w108, w10c, w110;
    void (*end_fn)(void *);
} AGMSlot;
struct GAMEMESSAGE_s;
extern GAMEMESSAGE_s GameMsgs[];
extern i32 GameMessageIndex;
struct nuhspecial_s;

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message) {
    AGMSlot *slot;
    AGMSlot fallback;
    i32 temporary = 0;
    f32 best = 1000000.0f;
    f32 value;
    i32 index = GameMessageIndex;
    i32 slot_index = -1;
    i32 count;
    i32 text_index;
    i32 length;
    for (count = 0; count < 128; ++count) {
        slot = &((AGMSlot *)GameMsgs)[index];
        if (slot->active == 0) {
            GameMessageIndex = index;
            goto found;
        }
        if (!(slot->flags & 0x1000)) {
            if (slot->expired != 0) {
                value = 1.0f;
            } else {
                value = NuFdiv(slot->elapsed, slot->duration);
            }
            if (slot_index == -1 || value > best) {
                best = value;
                slot_index = index;
            }
        }
        ++index;
        if (index == 128) {
            index = 0;
        }
    }
    if (slot_index == -1 && message->allow_temp != 0) {
        slot = &fallback;
        memset(slot, 0, sizeof(AGMSlot));
        temporary = 1;
    } else {
        if (slot_index != -1) {
            GameMessageIndex = slot_index;
        }
        slot = &((AGMSlot *)GameMsgs)[GameMessageIndex];
    }
found:
    if (slot->active != 0 && slot->score > 0 && (slot->player_index == 0 || slot->player_index == 1) && slot->end_fn != NULL) {
        slot->end_fn(slot);
    }
    slot->text = NULL;
    text_index = 0;
    if (message->special != NULL) {
        if (!NuSpecialExistsFn(message->special)) {
            return NULL;
        }
    } else if (message->text != NULL) {
        length = NuStrLen(message->text);
        if (message->flags & 0x2000) {
            if (length < 1) {
                return NULL;
            }
            slot->text = message->text;
        } else {
            for (; text_index < 0x77 && text_index < length; ++text_index) {
                slot->text_buffer[text_index] = message->text[text_index];
            }
            if (text_index == 0) {
                return NULL;
            }
        }
    } else {
        return NULL;
    }
    slot->text_buffer[text_index] = 0;
    slot->parameter_d4 = 0.0f;
    slot->position = *message->position;
    slot->position_a = slot->position;
    slot->scale_initial = slot->scale_start = message->scale;
    slot->elapsed = 0.0f;
    if (message->flags & 0x80) {
        slot->duration = 0.0f;
    } else {
        slot->duration = message->duration;
    }
    slot->red = message->red;
    slot->green = message->green;
    slot->blue = message->blue;
    slot->alpha = slot->f8 = message->alpha;
    slot->flags = message->flags;
    if (message->target_position != NULL) {
        slot->target_position = *message->target_position;
    } else {
        slot->target_position = *message->position;
    }
    slot->target_scale = message->target_scale;
    if (slot->flags & 1) {
        slot->has_start = 0;
    } else {
        slot->scale_current = slot->scale_start;
        slot->start_position = slot->position;
        slot->has_start = 1;
        slot->pff = 0;
    }
    slot->expired = 0;
    slot->active = 1;
    slot->b100 = message->b4f;
    slot->icon = message->icon;
    if (message->special != NULL) {
        slot->special = *(AGMSpecial *)message->special;
    } else {
        memset(&slot->special, 0, sizeof(slot->special));
    }
    slot->player_index = message->player;
    slot->score = message->score;
    slot->c4 = message->c4;
    slot->c8 = message->c8;
    slot->e0 = 0;
    slot->e2 = 0;
    slot->e4 = 0;
    slot->pfa = 0;
    slot->w104 = (u32)message->delay_fn;
    slot->w108 = (u32)message->tick_fn;
    slot->w10c = (u32)message->update_fn;
    slot->end_fn = (void (*)(void *))message->end_fn;
    slot->w110 = (u32)message->draw_fn;
    slot->b103 = message->allow_temp;
    slot->b102 = message->b4e;
    slot->f_d0 = message->delay;
    slot->scale_multiplier = 1.0f;
    if (temporary) {
        if (slot->end_fn != NULL) {
            slot->end_fn(slot);
        }
        return NULL;
    }
    return (GAMEMESSAGE_s *)slot;
}

extern "C" void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
                                unsigned char green, unsigned char blue, u32 flags, float duration) {
    ADDGAMEMSG message = AddGameMsg_Default;
    message.text = text;
    message.position = position;
    message.target_position = target_position;
    message.scale = scale;
    message.target_scale = target_scale;
    message.red = red;
    message.green = green;
    message.blue = blue;
    message.flags = flags;
    message.duration = duration;
    return AddGameMsg(&message);
}

extern "C" f32 FRAMETIME;

void UpdateGameMessages(void) {
    AGMSlot *message = (AGMSlot *)GameMsgs;
    void (*callback)(void *);
    f32 progress;
    u32 flags;
    i32 index;
    for (index = 0; index < 128; ++index, ++message) {
        if (message->active == 0) {
            continue;
        }
        if (message->expired != 0) {
            callback = message->end_fn;
            message->active = 0;
            if (callback != NULL && message->b103 == 0) {
                callback(message);
            }
            continue;
        }
        if ((message->flags & 0x80) != 0) {
            message->expired = 1;
            message->elapsed = message->duration = 1.0f;
        }
        if (message->f_d0 > 0.0f) {
            message->f_d0 -= FRAMETIME;
            if (message->f_d0 <= 0.0f) {
                callback = (void (*)(void *))message->w104;
                if (callback != NULL) {
                    callback(message);
                }
            }
            continue;
        }
        if (!(message->elapsed < message->duration)) {
            continue;
        }
        message->elapsed = message->elapsed + FRAMETIME;
        if (message->elapsed >= message->duration) {
            callback = message->end_fn;
            message->elapsed = message->duration;
            message->expired = 1;
            if (callback != NULL && message->b103 != 0) {
                callback(message);
            }
        }
        flags = message->flags;
        if ((flags & 0x50) != 0) {
            f32 ratio = message->elapsed / message->duration;
            if ((flags & 0x100) != 0) {
                progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
            } else if ((flags & 0x200) != 0) {
                progress = NuSinApprox((i32)(ratio * 16384.0));
            } else if ((flags & 0x400) != 0) {
                progress = NuSinApprox((i32)(ratio * 32768.0));
            } else if ((flags & 0x800) != 0) {
                progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
            } else {
                progress = ratio;
            }
            if ((flags & 0x10) != 0) {
                message->position.x = (message->target_position.x - message->position_a.x) * progress + message->position_a.x;
                message->position.y = (message->target_position.y - message->position_a.y) * progress + message->position_a.y;
                message->position.z = (message->target_position.z - message->position_a.z) * progress + message->position_a.z;
            }
            if ((flags & 0x40) != 0) {
                message->scale_start = (message->target_scale - message->scale_initial) * progress + message->scale_initial;
            }
        }
        if ((flags & 0x8000) != 0) {
            message->alpha = (u8)(NuSinApprox(0x4000 - (i32)(message->elapsed / message->duration * -16384.0)) * message->f8);
        } else if ((flags & 0x4000) != 0) {
            message->alpha = (u8)((1.0f - message->elapsed / message->duration) * message->f8);
        }
        callback = (void (*)(void *))message->w108;
        if (callback != NULL) {
            callback(message);
        }
    }
}
struct GameObject_s;

typedef struct DETONATOR_s {
    nuvec_s pos; // 0x00
    u32 padc[(0x24 - 0xc) / 4];
    GameObject_s *owner; // 0x24
    u8 pad28[0x29 - 0x28];
    u8 flags; // 0x29
    u8 pad2a[0x30 - 0x2a];
    f32 timer; // 0x30
    u8 pad34[0x38 - 0x34];
    GameObject_s *character; // 0x38
    void *node;              // 0x3c
    u32 pad40[(0x5c - 0x3c) / 4];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
    f32 f00;         // 0x00
    f32 f04;         // 0x04
    u16 u08;         // 0x08
    u16 u0a;         // 0x0a
    i16 light;       // 0x0c
    u16 u0e;         // 0x0e
    u32 v10[3];      // 0x10
    u16 pad1c;       // 0x1c
    u16 u1e;         // 0x1e
    u16 u20;         // 0x20
    u16 u22;         // 0x22
    u16 u24;         // 0x24
    u16 u26;         // 0x26
    i16 u28;         // 0x28
    u16 u2a;         // 0x2a
    char name[0x10]; // 0x2c
    u32 u3c;         // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
    DETONATOR_s *detonators; // 0x00
    u8 pad4[0x6c - 0x4];
    u8 count;      // 0x6c
    u8 bomb_count; // 0x6d
    u8 pad6e[0x70 - 0x6e];
    i16 param_c8;                             // 0x70
    i16 param_ca;                             // 0x72
    i16 param_cc;                             // 0x74
    i16 param_ce;                             // 0x76
    void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;

extern "C" nuvec_s v001;

// 0x118 bytes per message; only the fields FindGameMsgs reads are declared.
typedef struct GAMEMESSAGE_s {
    u8 pad000[0x94];
    u8 f94;
    u8 pad95[0xfc - 0x95];
    u8 active; // 0xfc
    u8 padfd[0x101 - 0xfd];
    i8 player; // 0x101
    i8 type;   // 0x102
    u8 pad103[0x118 - 0x103];
} GAMEMESSAGE_s;

extern GAMEMESSAGE_s GameMsgs[128];

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);

static f32 GameMessagesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

void FUN_005b5530(nuvec_s *camera_position, nuvec_s *camera_right, nuvec_s *camera_direction) {
    AGMSlot *message = (AGMSlot *)GameMsgs;
    AGMSlot *end = message + 128;
    for (; message != end; ++message) {
        nuvec_s target;
        nuvec_s transformed;
        f32 width;
        f32 y;
        if (message->active == 0 || message->has_start != 0) {
            continue;
        }
        NuCameraTransformScreenClip(&message->start_position, &message->position, 1, NULL);
        y = message->position.y;
        if (((message->position.x - camera_position->x) * camera_direction->x) + (y - camera_position->y) * camera_direction->y +
                (message->position.z - camera_position->z) * camera_direction->z <=
            0.0) {
            message->pff = 1;
        } else {
            message->pff = 0;
            if ((message->flags & 4) != 0) {
                f32 x;
                target.x = message->position.x + camera_right->x * message->scale_start;
                target.y = message->position.y + camera_right->y * message->scale_start;
                target.z = message->position.z + camera_right->z * message->scale_start;
                NuCameraTransformScreenClip(&transformed, &target, 1, NULL);
                x = transformed.x;
                width = GameMessagesFabs(message->start_position.x - x);
                message->scale_current = (f32)(width * 0.5249999761581421);
            }
        }
        if ((message->flags & 2) == 0) {
            message->has_start = 1;
        }
        message->start_position.z = 1.0f;
    }
}
struct nuhspecial_s;

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern nuhspecial_s *(*g_unk00ac14dc)(void *message);

void DrawGameMessages(void) {
    AGMSlot *message = (AGMSlot *)GameMsgs;
    i32 index;
    for (index = 0; index < 128; ++index, ++message) {
        u32 flags;
        f32 progress;
        f32 scale;
        nuvec_s position;
        if (message->active == 0) {
            continue;
        }
        if (message->pff != 0 && (message->flags & 0x40000) == 0) {
            continue;
        }
        if (message->f_d0 > 0.0f) {
            continue;
        }
        if (!(message->elapsed < message->duration) && message->expired == 0) {
            continue;
        }

        flags = message->flags;
        f32 ratio = message->elapsed / message->duration;
        if ((flags & 0x100) != 0) {
            progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
        } else if ((flags & 0x200) != 0) {
            progress = NuSinApprox((i32)(ratio * 16384.0));
        } else if ((flags & 0x400) != 0) {
            progress = NuSinApprox((i32)(ratio * 32768.0));
        } else if ((flags & 0x800) != 0) {
            progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
        } else {
            progress = ratio;
        }

        scale = (flags & 5) == 5 ? message->scale_current : message->scale_start;
        position = message->start_position;
        if (message->parameter_d4 != 0.0f && message->pff == 0) {
            if (position.x < -message->parameter_d4) {
                position.x = -message->parameter_d4;
            } else if (position.x > message->parameter_d4) {
                position.x = message->parameter_d4;
            }
            if (position.y < -message->parameter_d4) {
                position.y = -message->parameter_d4;
            } else if (position.y > message->parameter_d4) {
                position.y = message->parameter_d4;
            }
        }

        if ((flags & 8) != 0) {
            if (message->w10c != 0) {
                ((void (*)(void *))message->w10c)(message);
            }
            position.x = position.x + (message->target_position.x - position.x) * progress;
            position.y = position.y + (message->target_position.y - position.y) * progress;
            position.z = position.z + (message->target_position.z - position.z) * progress;
        }
        if ((message->flags & 0x20) != 0) {
            scale += (message->target_scale - scale) * progress;
        }
        position.x += message->c4;
        position.z += message->c8;

        if (message->w110 != 0) {
            ((void (*)(void *, nuvec_s *, f32))message->w110)(message, &position, scale);
            continue;
        }

        if (NuSpecialExistsFn((nuhspecial_s *)&message->special) != 0) {
            u32 draw_flags = message->flags;
            if ((draw_flags & 0x20000) != 0) {
                DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale, scale, scale, message->e0, message->e2, message->e4,
                                         (nuhspecial_s *)&message->special, 2);
            } else {
                f32 alpha = (draw_flags & 0x10000) != 0 ? message->alpha * 0.0078125 : 1.0f;
                DrawPanel3DObject(position.x, position.y, position.z, scale, scale, scale, message->e0, message->e2, message->e4,
                                  (nuhspecial_s *)&message->special, 2, alpha);
            }
            if (g_unk00ac14dc != NULL) {
                nuhspecial_s *extra = g_unk00ac14dc(message);
                if (extra != NULL && NuSpecialExistsFn(extra) != 0) {
                    u32 extra_flags = message->flags;
                    if ((extra_flags & 0x20000) != 0) {
                        DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale, scale, scale, message->e0, message->e2,
                                                 message->e4, extra, 2);
                    } else {
                        f32 alpha = (extra_flags & 0x10000) != 0 ? message->alpha * 0.0078125 : 1.0f;
                        DrawPanel3DObject(position.x, position.y, position.z, scale, scale, scale, message->e0, message->e2, message->e4,
                                          extra, 2, alpha);
                    }
                }
            }
        } else {
            char *text = message->text != NULL ? message->text : message->text_buffer;
            if (text != NULL) {
                Text3DEx(text, position.x, position.y, position.z, scale, scale, scale, message->b100, message->red, message->green,
                         message->blue, message->alpha);
            }
        }
    }
}

// from lb1 gameapi/gamemessages_unk.cpp
int FindGameMsgs(int type, int clear, int player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out) {
    i32 count = 0;
    i32 index;
    GAMEMESSAGE_s *message = GameMsgs;
    for (index = 0; index < 128; ++index, ++message) {
        if (message->active != 0 && message->type == type && message != exclude && (player == -1 || message->player == player)) {
            if (out != 0) {
                out[count] = message;
            }
            ++count;
            if (clear != 0) {
                message->active = 0;
            }
        }
    }
    return count;
}

extern "C" void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red, unsigned char green, unsigned char blue,
                                float field_0xd4) {
    char text[32];
    sprintf(text, "%i/%i", count, total);

    void *message = position != 0 ? AddGameMessage(text, position, 0.6f, 0, 0.8f, red, green, blue, 0x4023, 1.0f)
                                  : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red, green, blue, 0x4020, 1.0f);
    if (message != 0) {
        *(float *)((char *)message + 0xd4) = field_0xd4;
        *(float *)((char *)message + 0xd0) = 0.1f;
    }
}

extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct SOCKPOSITION_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20
    SOCKROT midpoint_rotation;  // 0x24
    i16 next_segment;           // 0x28
    i8 candidate_count;         // 0x2a
    u8 flags;                   // 0x2b
    f32 distance;               // 0x2c
    f32 normalized_distance;    // 0x30
    u32 candidate_mask;         // 0x34
} SOCKPOSITION;

typedef struct GAMECAMERA_s {
    SOCKPOSITION sock_position;
    NUMTX mtx;
    NUMTX target_mtx;
    NUMTX render_mtx;
    NUVEC shaken_right;
    NUVEC shaken_up;
    NUVEC dir;
    NUVEC position;
    NUVEC target;
    NUVEC blend_start_position;
    NUVEC desired_position;
    NUVEC blend_end_position;
    NUVEC blend_destination_position;
    NUVEC blend_start_target;
    u8 pad170[0x17c - 0x170];
    NUVEC blend_end_target;
    NUVEC blend_destination_target;
    NUVEC shake_offset;
    NUVEC shake_direction;
    NUVEC shake_target;
    i32 seek_override;
    f32 blend_time;
    f32 blend_duration;
    f32 blend_curve;
    f32 judder_time;
    f32 judder_duration;
    f32 shake_amplitude;
    f32 shake_intensity;
    f32 shake_decay;
    f32 shake_freq;
    f32 position_seek;
    f32 angle_seek;
    f32 pullback_target;
    f32 pullback;
    f32 lateral_target;
    f32 lateral;
    i32 pitch;

    union {
        i32 yaw;
        i32 input_yaw;
    };

    i32 roll;
    u8 pad204[0x21c - 0x204];
    u16 blend_start_pitch;
    u16 desired_pitch;
    u16 blend_start_yaw;
    u16 desired_yaw;
    u16 blend_start_roll;
    u16 desired_roll;
    u8 judder_reverse;
    u8 judder_axis;
    u8 reset_blend;
    u8 blend_mode;
    i8 mode;
    i8 previous_mode;
    i8 previous_camera_mode;
    u8 pad22f[0x230 - 0x22f];
    f32 unknown_218[4];
    f32 look_pitch_target;
    f32 look_yaw_target;
    f32 look_pitch;
    f32 look_yaw;
    f32 adjusted_pitch_offset;
    f32 adjusted_yaw_offset;
} GAMECAMERA;

extern "C" void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
extern "C" GAMECAMERA_s *GameCam;

// from lb1 gameapi/gamemessages_unk.cpp
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration, i32 message_id, u8 red, u8 green, u8 blue) {
    nuvec_s position;
    f32 doubled_scale;
    f64 half_scale;
    if (message_id != 0) {
        GameAudio_PlaySfx(0x35, 0, 0, 0);
        GameAudio_PlaySfx(0x2f, 0, 0, 0);
        NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
        GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    }
    doubled_scale = (f64)scale + (f64)scale;
    position.x = x;
    position.y = y;
    position.z = 1.0f;
    half_scale = (f64)doubled_scale * 0.5;
    AddGameMessage(text, &position, doubled_scale, &position, doubled_scale + half_scale, red, green, blue, 0x4020, duration);
    AddGameMessage(text, &position, doubled_scale, &position, doubled_scale - half_scale, red, green, blue, 0x4020, duration);
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, i32 arg5, u8 arg6, u8 arg7, u8 arg8);

// from saga-pc legoapi/gamemessages.cpp
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type) {
    u8 red;
    u8 green;
    u8 blue;
    red = 0xff;
    if (colour_type != 0) {
        blue = 0xff;
        green = 0xff;
    } else {
        green = 0xbf;
        blue = 0;
    }
    AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}

void SuperCarry_Release(struct GameObject_s *object);
extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" void PlayJumpSfx(struct GameObject_s *object_, i32 type);
extern "C" void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);

struct FancyView_lb1x005d4480 {
    char pad0[0xf4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    char pad1[0x100 - 0xf8];
    u8 f100;
};

struct Unklb1x005d4220Opts {
    char pad0[0xc];
    u8 fc;
};

typedef struct DETV3_s {
    u32 a, b, c;
} DETV3;

// What FindFreeSlot reads of the thrower: obj->p54->p24->b236.
struct DETTHROWER_s {
    u8 pad0[0x54];

    struct {
        u8 pad0[0x24];

        struct {
            u8 pad0[0x236];
            i8 detonator_type; // 0x236
        } *p24;
    } *p54;
};

struct DETWORLD_s {
    u8 pad0[0x138 - 0x0];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
    u8 pad140[0x5210 - 0x140];
    void *antinode_sys; // 0x5210
};

struct Unk5d6000Chr {
    u8 pad0[0x22 - 0x0];
    u16 f22; // 0x22
    u8 pad24[0x3c - 0x24];
    u16 a3c;   // 0x3c
    u16 a3e;   // 0x3e
    NUVEC p40; // 0x40
    NUVEC v4c; // 0x4c
    u8 pad58[0x64 - 0x58];
    NUVEC p64; // 0x64
    NUVEC p70; // 0x70
    u8 pad7c[0x94 - 0x7c];
    f32 f94; // 0x94
    u8 pad98[0x1c0 - 0x98];
    f32 f1c0; // 0x1c0
    u8 pad1c4[0x22a - 0x1c4];
    u16 a22a; // 0x22a
    u8 pad22c[0x23b - 0x22c];
    u8 b23b; // 0x23b
    u8 pad23c[0x9b4 - 0x23c];
    u16 a9b4; // 0x9b4
    u8 pad9b6[0x9bf - 0x9b6];
    u8 b9bf; // 0x9bf
    u8 pad9c0[0x1250 - 0x9c0];
    f32 f1250; // 0x1250
    u8 plb1x_ad1_270[0x1418 - 0x1270];
    u32 flags1418; // 0x13fc
    u8 pad1400[0x1424 - 0x1400];
    NUVEC p1424; // 0x1424
    u8 pad1430[0x158e - 0x1430];
    u16 a158e; // 0x158e
    u8 plb1x_ad1_5ac[0x1608 - 0x15ac];
    NUVEC p15ec; // 0x15ec
    f32 f15f8;   // 0x15f8
};

struct Unklb1x_5d6_000Node {
    NUVEC pos; // 0x00
    f32 f0c;   // 0x0c
    f32 f10;   // 0x10
    f32 f14;   // 0x14
    u8 pad18[0x33 - 0x18];
    u8 c33;
    u8 c34;
    u8 c35;
    u8 c36;
};

struct Unklb1x_5d6_000Spl {
    u32 pad0[2];
    NUVEC *pts; // 0x08
};

struct Unk5d6000Det {
    NUVEC pos;           // 0x00
    NUVEC pos2;          // 0x0c
    NUVEC screen;        // 0x18
    Unk5d6000Chr *owner; // 0x24
    u8 type;             // 0x28

    union {
        u8 flags;

        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
        };
    };

    u16 ax;    // 0x2a
    u16 ay;    // 0x2c
    u16 az;    // 0x2e
    f32 timer; // 0x30
    u8 pad34[0x38 - 0x34];
    Unk5d6000Chr *character;    // 0x38
    Unklb1x_5d6_000Node *node;  // 0x3c
    Unklb1x_5d6_000Spl *spline; // 0x40
    i16 seg;                    // 0x44
    u8 pad46[0x47 - 0x46];
    u8 f47;  // 0x47
    f32 f48; // 0x48
    u32 pad4c;
    NUVEC target; // 0x50
    f32 f5c;      // 0x5c
};

struct DetDrawWorld {
    u8 pad0[0x12c - 0x0];
    i32 f12c; // 0x12c
    u8 pad130[0x2ad0 - 0x130];
    struct DetDrawSpecial *specials; // 0x2ad0
};

struct DetDrawSpecial {
    u8 pad0[0xe];
    u8 fe; // 0x0e
    u8 padf;
};

// The flag byte at DETONATOR_s +0x29: bit 1 holds the last draw result.
struct DetDrawFlags {
    u8 b0 : 1;
    u8 drawn : 1;
};

struct Unklb1x_5d5_f70P {
    char pad0[0x80];
    NUVEC pos;
    char pad8c[0x1dc - 0x8c];
    f32 f1dc;
};

struct Unklb1x_5d5_f70Obj {
    char pad0[0x2c];
    u16 angle;
    char pad2e[6];
    Unklb1x_5d5_f70P *p;
    i32 FUN_lb1x005d5f70();
};

struct Unklb1x_5de_c50Hit {
    u8 pad0[0xa4];
    u8 fa4;
};

struct DetDrawOwner {
    u8 pad0[0x126c];
    f32 f126c; // 0x126c
    u8 plb1x_ad1_270[0x130c - 0x1270];
    u32 flags_130c; // 0x130c
};

struct Unklb1x_5d6_ac0Obj {
    f32 x;
    f32 y;
    f32 z;
    char pad0c[0x2c - 0xc];
    u16 angle;
    char pad2e[6];
    Unklb1x_5d5_f70P *p;
};

struct Unklb1x_5d6_c40Target {
    f32 x;
    char pad4[4];
    f32 z;
    char pad0c[0x2c - 0xc];
    u16 angle;
};

struct Unklb1x_5d6_c40Obj {
    char pad0[0x5a];
    u16 f5a;
    char pad5c[0x64 - 0x5c];
};

struct Unk005d6c10Data {
    u8 pad0[0xc];
    i32 *values;
};

struct Unklb1x005d6c10Obj {
    u8 pad0[0x50];
    Unk005d6c10Data *data;
};
struct nuvec_s;

struct Unklb1x_5d6_d10Pad {
    u32 pad0;
    u32 held;    // 0x04
    u32 pressed; // 0x08
};

struct Unklb1x_5d6_d10Model {
    u8 pad0[0xc];
    void **anims; // 0x0c
};

struct Unklb1x_5d6_d10Type {
    u8 pad0[0x24];

    struct {
        u8 pad0[0x236];
        i8 type; // 0x236
    } *p24;
};

struct Unklb1x_5d6_d10Obj {
    u8 pad0[0x8];
    u8 anim[0x50 - 0x8];         // 0x08
    Unklb1x_5d6_d10Model *model; // 0x50
    Unklb1x_5d6_d10Type *p54;    // 0x54
    u8 pad58[0x68 - 0x58];
    f32 vx; // 0x68
    u8 pad6c[4];
    f32 vz; // 0x70
    u8 pad74[0x19c - 0x74];
    NUVEC lower; // 0x19c
    u8 pad1a8[0x1dc - 0x1a8];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 floor; // 0x21c
    u8 pad220[0x246 - 0x220];
    u16 facing; // 0x246
    u8 pad248[0x24c - 0x248];
    u8 b24c;
    u8 ground; // 0x24d
    u8 pad24e[0x259 - 0x24e];
    u8 b259; // 0x259
    u8 pad25a[0x958 - 0x25a];
    NUVEC launch; // 0x958
    u8 pad964[0x98c - 0x964];
    f32 timer; // 0x98c
    u8 pad990[0x9bc - 0x990];
    Unk5d6000Det *det; // 0x9bc
    u8 pad9c0[0x9c8 - 0x9c0];
    u16 a9c8;
    u16 a9ca;
    u16 a9cc;
    u8 pad9ce[2];
    i16 anim_id; // 0x9d0
    u8 pad9d2[0x9d9 - 0x9d2];
    u8 phase; // 0x9d9
    u8 pad9da;
    i8 ctx; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    Unklb1x_5d6_d10Pad *pad; // 0x112c
    u8 pad1130[0x11c0 - 0x1130];
    f32 f11c0; // 0x11c0
    u8 pad1d9c[0x126c - 0x11c4];
    f32 hold; // 0x126c
    u8 plb1x_ad1_270[0x130c - 0x1270];
    u32 flags130c; // 0x130c
    u8 pad1310[0x131c - 0x1310];
    u8 jump; // 0x131c
    u8 pad131d[0x140c - 0x131d];
    u32 flags140c; // 0x140c
    u8 pad1410[0x15a2 - 0x1410];
    u16 pitch; // 0x15a2
    u16 roll;  // 0x15a4
    u8 pad15a6[0x15b0 - 0x15a6];
    i16 id; // 0x15b0
};

typedef struct Unklb1x_5d7_5d0Obj_s {
    i16 id; // 0x00
    u8 pad2[0x16 - 2];
    u8 off; // 0x16
} Unklb1x_5d7_5d0Obj;

typedef struct Unk5d75d0Elem_s {
    u8 pad0[0x58 - 0x0];
    f32 pos[3]; // 0x58
    u8 pad64[0xa0 - 0x64];
    u32 flags; // 0xa0
    u32 mask;  // 0xa4
    u8 pada8[0x128 - 0xa8];
} Unk5d75d0Elem;

typedef struct Unklb1x_5d7_5d0World_s {
    u8 pad0[0x5228];
    i32 count;            // 0x5228
    u8 pad522c[4];        // 0x522c
    Unk5d75d0Elem *items; // 0x5230
} Unklb1x_5d7_5d0World;

typedef struct Unk5d75d0Char_s {
    u8 pad0[0x54];
    u32 *data; // 0x54
    u8 pad58[0x80 - 0x58];
    f32 pos[3]; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x1158 - 0x1fd];
    i32 f1158; // 0x1158
} Unk5d75d0Char;

typedef struct WorldInfo_s WORLDINFO;
