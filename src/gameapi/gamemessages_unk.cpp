// gameapi/gamemessages_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include <stdio.h>
#include <string.h>

static f32 NuFdiv(f32 a, f32 b);

// FUNCTION: LEGOINDY 0x005b4cb0
static f32 NuSinApprox(i32 angle);
// GLOBAL: LEGOINDY 0x00933f78
extern ADDGAMEMSG AddGameMsg_Default;

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

struct Unk5b4d80Slot {
    u8 active;
    char pad1[0x117];
};

// GLOBAL: LEGOINDY 0x00ab89d4
extern Unk5b4d80Slot g_unk00ab89d4[128];

// FUNCTION: LEGOINDY 0x005b4d80
void ResetGameMessages(void) {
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
// GLOBAL: LEGOINDY 0x00ab88d8
extern GAMEMESSAGE_s GameMsgs[];
// GLOBAL: LEGOINDY 0x00ac14d8
extern i32 GameMessageIndex;
struct nuhspecial_s;

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOINDY 0x005b4da0
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message) {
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
        if (!NuSpecialExistsFn((nuhspecial_s *)message->special)) {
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

// FUNCTION: LEGOINDY 0x005b51d0
void *AddGameMessage(char *text, nuvec_s *position, float scale, nuvec_s *target_position, float target_scale, unsigned char red,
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

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x005b5250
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
    u8 pad28;
    u8 flags; // 0x29
    u8 pad2a[0x30 - 0x2a];
    f32 timer;               // 0x30
    GameObject_s *character; // 0x34
    void *node;              // 0x38
    u32 pad3c[(0x5c - 0x3c) / 4];
    u8 f5c; // 0x5c
    u8 pad5d[3];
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
    DETONATORTYPE bombs[3];  // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
    u8 count;                // 0xc4
    u8 bomb_count;           // 0xc5
    u8 padc6[2];
    i16 param_c8;                             // 0xc8
    i16 param_ca;                             // 0xca
    i16 param_cc;                             // 0xcc
    i16 param_ce;                             // 0xce
    void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;

// GLOBAL: LEGOINDY 0x009334bc
extern nuvec_s v001;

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

// GLOBAL: LEGOINDY 0x00ab88d8
extern GAMEMESSAGE_s GameMsgs[128];

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix);

// FUNCTION: LEGOINDY 0x005b4c50
static f32 GameMessagesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// FUNCTION: LEGOINDY 0x005b5530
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

// FUNCTION: LEGOINDY 0x005b5640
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

// FUNCTION: LEGOINDY 0x005b5b60
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red, unsigned char green, unsigned char blue,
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

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, i32 arg5, u8 arg6, u8 arg7, u8 arg8);

// from saga-pc legoapi/gamemessages.cpp
// FUNCTION: LEGOINDY 0x005b5d50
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

struct FancyView_lb1x005d4480 {
    char pad0[0xf4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    char pad1[0x100 - 0xf8];
    u8 f100;
};

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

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
    u8 pad0[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
    u8 pad140[0x5280 - 0x140];
    void *antinode_sys; // 0x5280
};

struct Unk5d6000Chr {
    u8 pad0[0x3e];
    u16 f3e; // 0x3e
    u8 pad40[0x58 - 0x40];
    u16 a58;   // 0x58
    u16 a5a;   // 0x5a
    NUVEC p5c; // 0x5c
    NUVEC v68; // 0x68
    u8 pad74[0x80 - 0x74];
    NUVEC p80; // 0x80
    NUVEC p8c; // 0x8c
    u8 pad98[0xb0 - 0x98];
    f32 fb0; // 0xb0
    u8 padb4[0x1dc - 0xb4];
    f32 f1dc; // 0x1dc
    u8 pad1e0[0x246 - 0x1e0];
    u16 a246; // 0x246
    u8 pad248[0x257 - 0x248];
    u8 b257; // 0x257
    u8 pad258[0x9d0 - 0x258];
    u16 a9d0; // 0x9d0
    u8 pad9d2[0x9db - 0x9d2];
    u8 b9db; // 0x9db
    u8 pad9dc[0x126c - 0x9dc];
    f32 f126c; // 0x126c
    u8 plb1x_ad1_270[0x1418 - 0x1270];
    u32 flags1418; // 0x1418
    u8 pad141c[0x1440 - 0x141c];
    NUVEC p1440; // 0x1440
    u8 pad144c[0x15aa - 0x144c];
    u16 a15aa; // 0x15aa
    u8 plb1x_ad1_5ac[0x1608 - 0x15ac];
    NUVEC p1608; // 0x1608
    f32 f1614;   // 0x1614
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
        u8 flags; // 0x29

        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
        };
    };

    u16 ax;                     // 0x2a
    u16 ay;                     // 0x2c
    u16 az;                     // 0x2e
    f32 timer;                  // 0x30
    Unk5d6000Chr *character;    // 0x34
    Unklb1x_5d6_000Node *node;  // 0x38
    Unklb1x_5d6_000Spl *spline; // 0x3c
    i16 seg;                    // 0x40
    u8 pad42;
    u8 f43;  // 0x43
    f32 f44; // 0x44
    u32 pad48;
    NUVEC target; // 0x4c
    f32 f58;      // 0x58
    u32 pad5c;
};

struct DetDrawWorld {
    u8 pad0[0x12c];
    i32 f12c; // 0x12c
    u8 pad130[0x2b04 - 0x130];
    struct DetDrawSpecial *specials; // 0x2b04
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

void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count, f32 *mtx);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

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
    u8 pad0[0x58];
    f32 pos[3]; // 0x58
    u8 pad64[0xa0 - 0x64];
    u32 flags; // 0xa0
    u32 mask;  // 0xa4
    u8 pada8[0x12c - 0xa8];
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
