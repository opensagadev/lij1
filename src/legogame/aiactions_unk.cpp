// legogame/aiactions_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"

i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);

extern "C" i32 (*LevelCharacterGlobalIDFn)(i32 id);

struct AISYS_s {
    u8 pad0[0x224];
    AICREATURE_s *creatures; // 0x224
};

extern "C" GameObject_s *Player[8];

i32 SuperCarry_Carrying(GameObject_s *object);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
struct WORLDINFO_s;

typedef i16 (*GlobalTypeFn_lb1x0045c1d0)(i16 id);

// from saga-pc legogame/gameaiscript.cpp
struct gameobject_s;

typedef struct zipup_s ZIPUP;

struct zipup_s {   // size 0x7c
    char name[16]; // 0x00

    union { // size 0x24
        NUVEC endpoints[3];

        struct {                  // size 0x24
            NUVEC lower_position; // 0x10
            NUVEC hook_origin;    // 0x1c
            NUVEC upper_position; // 0x28
        };
    }; // 0x10

    u16 hook_x_rotation;           // 0x34
    u16 hook_y_rotation;           // 0x36
    NUVEC hook_position;           // 0x38
    NUVEC rider_start_offset;      // 0x44
    NUVEC rider_target_position;   // 0x50
    struct gameobject_s *occupant; // 0x5c
    u16 pitch_adjustment;          // 0x60
    u16 direction;                 // 0x62
    u16 facing_angle;              // 0x64
    u8 unknown_66[2];              // 0x66

    union { // size 0x2
        u16 flags_word;

        struct {              // size 0x2
            u8 flags;         // 0x68
            u8 runtime_flags; // 0x69
        };

        struct {            // size 0x2
            u16 bit_01 : 1; // 0x68:0
            u16 bit_02 : 1; // 0x68:1
            u16 bit_04 : 1; // 0x68:2
            u16 bit_08 : 1; // 0x68:3
            u16 bit_10 : 1; // 0x68:4
            u16 bit_20 : 1; // 0x68:5
        } config;

        struct {                  // size 0x2
            u16 unknown_bits : 6; // 0x68:0
            u16 active : 1;       // 0x68:6
            u16 visible : 1;      // 0x68:7
        };
    }; // 0x68

    u8 unknown_6a[2]; // 0x6a

    union { // size 0x10

        struct {                         // size 0x10
            f32 lower_ground_height;     // 0x6c
            f32 upper_ground_height;     // 0x70
            u16 lower_ground_x_rotation; // 0x74
            u16 upper_ground_x_rotation; // 0x76
            u16 lower_ground_z_rotation; // 0x78
            u16 upper_ground_z_rotation; // 0x7a
        };

        struct {                       // size 0x10
            f32 ground_heights[2];     // 0x6c
            u16 ground_x_rotations[2]; // 0x74
            u16 ground_z_rotations[2]; // 0x78
        };
    }; // 0x6c
};

extern "C" struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);

struct AILOCATOR_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 angle;        // 0x1c
    u8 pad1e[2];
    AIPATHINFO path_info; // 0x20
    u8 pad3c[0x44 - 0x3c];
};

struct AISysPathSys_s {
    u8 pad0[8];
    AIPATH_s *active_path; // 0x08
};

struct AssignLocatorAISys_s {
    u8 pad0[0x21c];
    AISysPathSys_s *path_sys; // 0x21c
    u8 pad220[0x234 - 0x220];
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
};

struct GFPPacket {
    u8 pad0[0xd0];
    u8 *owner;
    u8 pad1[0x13f - 0xd4];
    u8 goal_speed[0x45];
    f32 param;
};

struct GFPProc {
    u8 pad0[0x68];
    u8 data1;
    u8 data2;
    u8 pad6a[2];
    void *data3;
};

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)
#undef packet
#undef processor

struct Unk00469060Info {
    char pad0[4];
    i32 type;
};

struct Unk00469060Node {
    char pad0[8];
    char **args;
    i32 argc;
    Unk00469060Info *info;
    NULISTHDR inner;
};

extern "C" void AddLevSfx(WORLDINFO_s *a, nuvec_s *b, char *s, i32 c);

extern "C" i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);

void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list) {
    if (list == NULL) {
        return;
    }
    NULISTLNK *outer = NuLinkedListGetHead(list);
    while (outer != NULL) {
        NULISTLNK *mid = NuLinkedListGetHead((NULISTHDR *)((char *)outer + 0x14));
        while (mid != NULL) {
            NULISTHDR *h = (NULISTHDR *)((char *)mid + 0x10);
            Unk00469060Node *n = (Unk00469060Node *)NuLinkedListGetHead(h);
            while (n != NULL) {
                if (n->info != NULL && n->info->type == (i32)Action_PlaySfx) {
                    for (i32 i = 0; i < n->argc; i++) {
                        char *s = NuStrIStr(n->args[i], "name=");
                        if (s != NULL) {
                            AddLevSfx((WORLDINFO_s *)a, 0, s + 5, -1);
                        }
                    }
                }
                n = (Unk00469060Node *)NuLinkedListGetNext(h, (NULISTLNK *)n);
            }
            mid = NuLinkedListGetNext((NULISTHDR *)((char *)outer + 0x14), mid);
        }
        outer = NuLinkedListGetNext(list, outer);
    }
}

extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

struct GRAPPLE_s {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x1d - 0x1c];
    u8 b1d; // 0x1d
    u8 pad1e[0x54 - 0x1e];
    void *p54; // 0x54
};
struct GRAPPLE_s *DynamicGrapple_FindByName(char *name);
struct GRAPPLE_s *DynamicGrapple_FindNearest(i32 unused, nuvec_s *pos);
extern "C" void FollowAPIObject(APIOBJECT_s *api, void *target_, u8 flags, f32 movement_parameter);
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
extern "C" u32 GAMEPAD_SPECIAL;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_AttachToDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL || sys == NULL || *(i32 *)((u8 *)sys + 0x1698) == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (AIActionParseSpeedFn != NULL && AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0) {
                continue;
            }
            if (NuStrICmp(args[i], "ignore_radius") == 0) {
                process->action_data_1 |= 2;
            } else if (NuStrICmp(args[i], "nearest") != 0) {
                char *s = NuStrIStr(args[i], "grapple");
                if (s != NULL) {
                    process->action_data_3 = DynamicGrapple_FindByName(s + 8);
                } else if (NuStrICmp(args[i], "up") == 0) {
                    process->action_data_6 = 1;
                } else if (NuStrICmp(args[i], "up") == 0) {
                    process->action_data_6 = 2;
                }
            }
        }
    }
    GRAPPLE_s *grapple = DynamicGrapple_FindNearest((i32)world, &obj->v80);
    process->action_data_3 = grapple;
    if (grapple != NULL && grapple->p54 != NULL && grapple->b1d == 0 &&
        ((obj->b9db != 0x46 && obj->b9db != 0x6b && obj->b9db != 0x6c) || process->action_data_6 != 0)) {
        FollowAPIObject((APIOBJECT_s *)packet->pd0, grapple->p54, process->action_data_1, 0.1f);
        if (NuVecXZDistSqr((nuvec_s *)((u8 *)packet->pd0 + 0x80), &grapple->pos, NULL) < 1.0f) {
            GameObjectSetCanUse(obj, grapple, 1, 0, 1.0f);
            obj->p112c->buttons_pressed |= GAMEPAD_SPECIAL;
            *(u32 *)((u8 *)obj->p112c + 4) |= GAMEPAD_SPECIAL;
        }
        if (process->action_data_6 != 0) {
            *((u8 *)obj + 0x151a) = (u8)process->action_data_6;
        }
        return 0;
    }
    return 1;
}

typedef Unk_AIPacketObj APIOBJECT;

static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
    APIOBJECT *api;
    if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name))) {
        return api->obj;
    }
    return 0;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetDeflectBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 on = 1;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp("FALSE", args[0]) == 0) {
                on = 0;
            }
        }
        if (obj != 0) {
            obj->deflect_bolts = on;
        }
    }
    return 1;
}

struct PLAYERITEMTYPE_s {
    u8 pad0[0x40];
    f32 f40; // 0x40
};

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);
i16 PlayerItemType_FindIXFromName(char *name);
NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_AddItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 set_current = 1;
    i32 set_default = 1;
    i32 set_held = 1;
    GameObject_s *obj = 0;
    PLAYERITEMTYPE_s *type = 0;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        if (argc != 0) {
            for (i32 i = 0; i < argc; i++) {
                char *s = NuStrIStr(args[i], "character=");
                if (s != 0) {
                    obj = GetNamedGameObjectInl(sys, s + 10);
                } else if (NuStrICmp(args[i], "set_as_current_item=FALSE") == 0) {
                    set_current = 0;
                } else if (NuStrICmp(args[i], "set_as_default_item=FALSE") == 0) {
                    set_default = 0;
                } else if (NuStrICmp(args[i], "set_item_as_held=FALSE") == 0) {
                    set_held = 0;
                } else if ((s = NuStrIStr(args[i], "item=")) != 0) {
                    type = PlayerItemType_Get005d2350(PlayerItemType_FindIXFromName(s + 5));
                }
            }
        }
        if (obj != 0 && type != 0) {
            NULISTHDR *items = (NULISTHDR *)((u8 *)obj + 0xb00);
            PLAYERITEM_s *item;
            for (item = (PLAYERITEM_s *)NuLinkedListGetHead(items); item != 0;
                 item = (PLAYERITEM_s *)NuLinkedListGetNext(items, &item->link)) {
                if (item->type == type) {
                    if (set_default != 0) {
                        item->flags25 |= 1;
                    }
                    return 1;
                }
            }
            item = PlayerItems_AddItem(obj, type, 0, set_held, set_current, set_default, type->f40);
            if (item != 0) {
                item->flags25 |= 2;
            }
        }
    }
    return 1;
}

extern i32 FreePlay;
extern i32 g_unk00995600;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
extern GameObject_s *player;
extern GameObject_s *player2;
extern char *g_unk0090995c[5];
extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

extern u32 g_unk009bc550;

i32 Action_TagHint(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int first_time, f32 time) {
    i32 use_two_player = 0;
    nuvec_s position;
    if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
        return 0;
    }
    {
        GameObject_s *obj = packet->pd0->obj;
        if (first_time != 0) {
            process->action_data_4 = 1.0f;
            process->action_data_5 = 0.7f;
        }
        if (obj != 0) {
            if (FreePlay == 0) {
                g_unk00995600 = 2;
                GameCam_Blend(0, 0.7, 0.0f, 1);
            }
            if (argc != 0) {
                for (i32 i = 0; i < argc; i++) {
                    WORLDINFO_s *s = (WORLDINFO_s *)NuStrIStr(args[i], "tagto=");
                    if (s != 0 && FreePlay == 0) {
                        GameObject_s *target;
                        target = GetNamedGameObject(sys, (char *)s + 6);
                        if (0 != target) {
                            (*(u8 *)((u8 *)(obj) + 0x9d7)) = target->b24c;
                        }
                    }
                    s = (WORLDINFO_s *)NuStrIStr(args[i], "area=");
                    if (s != 0 && FreePlay == 0) {
                        AIAREA_s *area;
                        area = AISysFindArea(sys, (char *)s + 5);
                        if (area != 0) {
                            for (i32 j = 0; 8 > j; j++) {
                                GameObject_s *p = Player[j];
                                if (p != 0 && (p->flags1fc & 0x80) == 0 &&
                                    (0 != area->owner ? (p->area_mask & ((u64)1 << (area - area->owner->areas))) != 0 : 0)) {
                                    (*(u8 *)(0x9d7 + (u8 *)(obj))) = p->b24c;
                                    break;
                                }
                            }
                        }
                    }
                    if (0 != NuStrIStr(args[i], "use_in_two_player")) {
                        use_two_player = 1;
                    }
                    if (0 != NuStrIStr(args[i], "dont_use_two_player_cam")) {
                        g_unk00995600 = 0;
                    }
                }
            }
            if (player != 0 && player2 != 0 && use_two_player == 0) {
                return 0;
            }
            {
                position = obj->upper_position;
                u8 id = obj->b259 & 7;
                u16 phase_base = (u16)(id << 13);
                f32 amplitude = (f32)(obj->radius * (f64)0.05f);

                position.x =
                    NuSinApprox(phase_base + (u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0)) * amplitude + position.x;
                position.y = (amplitude * 0.75) *
                                 NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / (f64)1.174f * 65536.0) + phase_base) +
                             position.y;
                position.z =
                    (f32)(NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / (f64)1.259f * 65536.0) + phase_base) * amplitude +
                          position.z);
                char text[0x80];
                NuStrCpy(text, g_unk0090995c[1]);
                ADDGAMEMSG message;
                message = AddGameMsg_Default;
                message.text = text;
                message.scale = process->action_data_5;
                message.position = &position;
                message.alpha =
                    (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 24.0 + 104.0) *
                              process->action_data_4);
                message.flags = 0x1083;
                message.b4f = 4;
                AddGameMsg(&message);
                g_unk009bc550 |= 1;
            }
        }
    }
    return 0;
}

i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 stun_flags = 0;
    f32 stun_time = 5.0f;
    GameObject_s *self = packet->pd0->obj;
    GameObject_s *target = packet->pe4->obj;
    char *s;
    i32 i;
    if (argc > 0) {
        for (i = 0; i < argc; i++) {
            if ((s = NuStrIStr(args[i], "stun_time")) != NULL) {
                s += NuStrLen("stun_time") + 1;
                stun_time = AIParamToFloatEx(packet, process, s);
            } else if (NuStrIStr(args[i], "stun_player")) {
                stun_flags |= 0x80000;
            } else if (NuStrIStr(args[i], "nearest")) {
                target = packet->pd4->obj;
            }
        }
    }
    StunGameObject(target, self, stun_time, stun_flags);
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 woozy;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            }
            if (NuStrIStr(args[i], "true") != 0) {
                woozy = 1;
            } else if (NuStrIStr(args[i], "false") != 0) {
                woozy = 0;
            }
        }
    }
    if (obj == 0) {
        return 0;
    }
    obj->woozy = woozy;
    return 1;
}

extern "C" i32 StartupGameFlag0;
extern "C" i32 StartupGameFlag1;
extern "C" u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;
u32 AIPathParseIndyFlag(char *name);
u32 AIPathParseStarWarsFlag(char *name);
u32 AIPathParseBatmanFlag(char *name);

static u32 ParseAIPathCnxFlag(char *name) {
    u32 flag;
    if (StartupGameFlag0 != 0) {
        flag = AIPathParseIndyFlag(name);
    } else if (StartupGameFlag1 != 0) {
        flag = AIPathParseStarWarsFlag(name);
    } else {
        flag = AIPathParseBatmanFlag(name);
    }
    if (flag != 0) {
        return flag;
    }
    if (NuStrICmp(name, "BLOCK") == 0) {
        return 0x80000000;
    }
    if (NuStrICmp(name, "BIGJUMP") == 0) {
        return LEGO_AIPATHCNX_BIGJUMP;
    }
    if (NuStrICmp(name, "REQUIRESPERMISSION") == 0) {
        return LEGO_AIPATHCNX_REQUIRESPERMISSION;
    }
    if (NuStrICmp(name, "NO_DESTINATION_CHECK") == 0) {
        return LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
    }
    return 0;
}

// from lb1 batman/aiactions_unk.cpp
i32 Action_SetCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 on = 1;
    if (argc != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        u32 caps = 0;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else {
                u32 cap = ParseAIPathCnxFlag(args[i]);
                if (cap != 0) {
                    caps |= cap;
                } else if (NuStrICmp(args[i], "FALSE") == 0) {
                    on = 0;
                }
            }
        }
        if (obj != 0 && caps != 0) {
            if (on != 0) {
                obj->capabilities |= caps;
            } else {
                obj->capabilities &= ~caps;
            }
        }
    }
    return 1;
}

void SuperCarry_Release(GameObject_s *object);

i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                    f32 time) {
    for (i32 i = 0; i < 2; i++) {
        if (Player[i] != 0 && (((u8 *)Player[i])[0x1fc] & 0x80) && SuperCarry_Carrying(Player[i]) != 0) {
            SuperCarry_Release(Player[i]);
        }
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_ResetContextAIAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                   f32 time) {
    if (flags != 0 && packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        GameObject_s *object = packet->pd0->obj;
        if (object != 0 && object->b9db == 0x73) {
            object->b9db = -1;
        }
    }
    return 1;
}

extern i32 party_cant_be_under_cover;

i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        party_cant_be_under_cover = 0;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp(args[i], "FALSE") == 0) {
                party_cant_be_under_cover = 1;
            }
        }
    }
    return 1;
}

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
struct sGizFlockAntinode;

sGizFlockAntinode *GizFlock_FindAntinodeByName(const char *name);

void GizFlock_ActivateAntinode(sGizFlockAntinode *antinode, u32 active);

i32 Action_SetFlockAntinodeActive(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    if (argc != 0) {
        sGizFlockAntinode *antinode = 0;
        u32 active = 1;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                s += NuStrLen("name=");
                antinode = GizFlock_FindAntinodeByName(s);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                active = 0;
            }
        }
        if (antinode != 0) {
            GizFlock_ActivateAntinode(antinode, active);
        }
    }
    return 1;
}
struct GIZMOBLOWUP_s;

void SuperCarry_BlowUp(GIZMOBLOWUP_s *blowup, i32 flags);

i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GIZMOBLOWUP_s *blowup = 0;
    i32 blowup_flags = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "blowup_name=");
            if (s != 0) {
                s += NuStrLen("blowup_name=");
                blowup = GizmoBlowUp_FindByName(WORLD, s);
            } else if (NuStrIStr(args[i], "debris") != 0) {
                blowup_flags |= 1;
            } else if (NuStrIStr(args[i], "parts") != 0) {
                blowup_flags |= 2;
            }
        }
        if (blowup != 0) {
            SuperCarry_BlowUp(blowup, blowup_flags);
        }
    }
    return 1;
}

extern i32 g_unk0090d674;
extern i32 g_unk0090d678;

i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 type = -1;
    i32 no_gun = 0;
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "type=");
            if (s != 0) {
                s += NuStrLen("type=");
                if (LevelCharacterTypeIDFn != 0 && LevelCharacterGlobalIDFn != 0) {
                    type = LevelCharacterTypeIDFn(s);
                    if (type != 0xff) {
                        type = LevelCharacterGlobalIDFn(type);
                    }
                }
            } else if (NuStrICmp(args[i], "no_gun") == 0) {
                no_gun = 1;
            }
        }
        if (no_gun != 0) {
            g_unk0090d678 = type;
        } else {
            g_unk0090d674 = type;
        }
    }
    return 1;
}

i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 duration = 1000000000.0f;
    GameObject_s *obj = 0;
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 && flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "time=");
            if (s != 0) {
                s += NuStrLen("time=");
                duration = AIParamToFloatEx(packet, process, s);
            } else if (NuStrICmp(args[i], "false") == 0) {
                duration = 0.0f;
            }
        }
        if (packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        if (duration == 0.0f) {
            GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
        } else {
            GameObjectSetCanUse(obj, 0, 8, 0, duration);
        }
    }
    return 1;
}

extern u8 (*LevelCharacterTypeIDFn)(char *name);
extern i32 (*LevelCharacterGlobalIDFn)(i32 id);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_IgnorePhobia(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 on = 1;
    i32 type = 0xff;
    if (flags != 0) {
        if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
            obj = packet->pd0->obj;
        }
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character=");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            } else if (NuStrICmp(args[i], "FALSE") == 0) {
                on = 0;
            } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
                if (LevelCharacterTypeIDFn != 0 && LevelCharacterGlobalIDFn != 0) {
                    type = LevelCharacterTypeIDFn(s + 5);
                    if (type != 0xff) {
                        type = LevelCharacterGlobalIDFn(type);
                    }
                }
            }
        }
        if (type != 0xff) {
            GameObject_s *o = Obj;
            for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
                if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 && o->type15b0 == type) {
                    o->ignore_phobia = on;
                }
            }
        } else if (obj != 0) {
            obj->ignore_phobia = on;
        }
    }
    return 1;
}

void FUN_004b7500(GameObject_s *object);

i32 FUN_0046a690(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    FUN_004b7500(packet->pd0->obj);
    return 1;
}

struct AIPATHNODE_s {
    char *name;  // 0x00
    nuvec_s pos; // 0x04
    u8 pad10[0x2a - 0x10];
    u8 on_platform; // 0x2a
    u8 pad2b[0x40 - 0x2b];
    nuhspecial_s platform; // 0x40
    nuvec_s platform_pos;  // 0x4c, pos in the platform's space
    u8 pad58[0x5c - 0x58];
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *path, char *name);

void AIPathNodeUpdatePos(AISYS_s *sys, AIPATH_s *path, AIPATHNODE_s *node);

i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    f32 x = 1000000000.0f;
    f32 y = 1000000000.0f;
    f32 z = 1000000000.0f;
    AIPATHNODE_s *node = 0;
    if (flags != 0) {
        AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node=");
            if (s != 0) {
                node = AIPathFindNode(sys, ai->path_sys->active_path, s + 5);
            } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
                x = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
                y = AIParamToFloat(process, s + 2);
            } else if ((s = NuStrIStr(args[i], "z=")) != 0) {
                z = AIParamToFloat(process, s + 2);
            }
        }
        if (node != 0) {
            if (x != 1000000000.0) {
                node->pos.x = x;
            }
            if (y != 1000000000.0) {
                node->pos.y = y;
            }
            if (z != 1000000000.0) {
                node->pos.z = z;
            }
            AIPathNodeUpdatePos(sys, ai->path_sys->active_path, node);
        }
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetCanBeMindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags,
                                  f32 time) {
    i32 on = 1;
    if (flags != 0) {
        GameObject_s *obj = packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 ? packet->pd0->obj : 0;
        if (obj == 0) {
            return 1;
        }
        for (i32 i = 0; i < argc; i++) {
            if (NuStrICmp("True", args[i]) == 0) {
                on = 1;
            } else if (NuStrIStr(args[i], "false") != 0) {
                on = 0;
            }
        }
        obj->can_be_mind_controlled = on;
    }
    return 1;
}

extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *special);

i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    char *node_name = 0;
    char *path_name = 0;
    char *platform_name = 0;
    AIPATH_s *path = 0;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuhspecial_s special;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "node");
            if (s != 0) {
                node_name = s + NuStrLen("node") + 1;
            } else if ((s = NuStrIStr(args[i], "path")) != 0) {
                path_name = s + NuStrLen("path") + 1;
            } else if ((s = NuStrIStr(args[i], "platform")) != 0) {
                platform_name = s + NuStrLen("platform") + 1;
            }
        }
        if (path_name != 0) {
            path = AISysFindPath(sys, path_name);
        }
        if (node_name != 0) {
            AIPATHNODE_s *node = AIPathFindNode(sys, path, node_name);
            if (node != 0) {
                NuSpecialFind(world->scn140, &special, platform_name, 0);
                if (NuSpecialExistsFn(&special) != 0) {
                    node->platform = special;
                    node->on_platform = 1;
                    NuVecInvMtxTransform(&node->platform_pos, &node->pos, NuSpecialGetMtx(&special));
                } else {
                    memset(&node->platform, 0, sizeof(node->platform));
                    node->on_platform = 0;
                }
            }
        }
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_PlayerItemIgnoreLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 on = 1;
    if (packet == 0 || packet->pd0 == 0) {
        return on;
    }
    GameObject_s *obj = packet->pd0->obj;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "FALSE") != 0) {
                on = 0;
            }
        }
    }
    obj->item_ignore_los = on;
    return 1;
}

extern i32 g_unk00acc978;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_NoFightingZone(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        g_unk00acc978 = 1;
        for (i32 i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "FALSE") != 0) {
                g_unk00acc978 = 0;
            }
        }
    }
    return 1;
}

extern i32 g_unk009bc53c;

// from lb1 legogame/aiactions_unk.cpp
i32 FUN_0046aa80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 i;
    if (flags) {
        g_unk009bc53c = 1;
        for (i = 0; i < argc; i++) {
            if (NuStrIStr(args[i], "FALSE")) {
                g_unk009bc53c = 0;
            }
        }
    }
    return 1;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetDontDrawNumFrames(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    i32 frames = 1;
    if (packet == 0 || packet->pd0 == 0) {
        return 1;
    }
    GameObject_s *obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "num_frames");
        if (s != 0) {
            s = s + NuStrLen("num_frames") + 1;
            frames = (i32)AIParamToFloatEx(packet, process, s);
        }
    }
    obj->dont_draw_frames = frames;
    return 1;
}

struct HEADLIGHT_s {
    f32 red;   // 0x00
    f32 green; // 0x04
    f32 blue;  // 0x08
    f32 arc;   // 0x0c
    i32 x_ang; // 0x10
};

// from lb1 legogame/aiactions_unk.cpp
i32 Action_SetHeadlights(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0 && packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
        GameObject_s *obj = packet->pd0->obj;
        if (obj == NULL) {
            return 1;
        }
        HEADLIGHT_s *light = (HEADLIGHT_s *)((u8 *)obj + 0x1584);
        for (i32 i = 0; i < argc; i++) {
            char *s;
            if ((s = NuStrIStr(args[i], "red")) != NULL) {
                s += NuStrLen("red") + 1;
                light->red = AIParamToFloatEx(packet, process, s);
            } else if ((s = NuStrIStr(args[i], "green")) != NULL) {
                s += NuStrLen("green") + 1;
                light->green = AIParamToFloatEx(packet, process, s);
            } else if ((s = NuStrIStr(args[i], "blue")) != NULL) {
                s += NuStrLen("blue") + 1;
                light->blue = AIParamToFloatEx(packet, process, s);
            } else if ((s = NuStrIStr(args[i], "arc")) != NULL) {
                s += NuStrLen("arc") + 1;
                light->arc = NuCosApprox(((i32)(u16)AIParamToFloatEx(packet, process, s) * 0x10000) / 0x168);
            } else if ((s = NuStrIStr(args[i], "x_ang")) != NULL) {
                s += NuStrLen("x_ang") + 1;
                light->x_ang = (i32)AIParamToFloatEx(packet, process, s);
            }
        }
    }
    return 1;
}

u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);

// from lb1 legogame/aiactions_unk.cpp
i32 Action_DisableWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *obj = 0;
    i32 disabled;
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        obj = packet->pd0->obj;
    }
    if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "character");
            if (s != 0) {
                obj = GetNamedGameObjectInl(sys, s + 10);
            }
            if (NuStrIStr(args[i], "true") != 0) {
                disabled = 1;
            } else if (NuStrIStr(args[i], "false") != 0) {
                disabled = 0;
                if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x200000) != 0) {
                    ((void (*)(GameObject_s *, i32, i32, i32, u64))PlayerItems_RemoveItems)(obj, 1, 1, 0, 0x200000);
                }
                if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) != 0) {
                    ((void (*)(GameObject_s *, i32, i32, i32, u64))PlayerItems_RemoveItems)(obj, 1, 1, 0, 0x80);
                }
            }
        }
    }
    if (obj == 0) {
        return 0;
    }
    obj->whip_disabled = disabled;
    return 1;
}

extern i32 g_unk00933d0c;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_GetOutRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    GameObject_s *object = 0;
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
        object = packet->pd0->obj;
    }
    if (object == 0) {
        return 0;
    }
    char context = g_unk00933d0c;
    *(f32 *)((u8 *)object + 0x980) = 0.0f;
    object->b9db = context;
    object->b9d9 = 3;
    object->s9d0 = -1;
    return 1;
}

struct RIDEOBJECT_s {
    struct TECHNO_s *techno; // 0x00
    u8 pad4[8 - 4];
    GameObject_s *rider; // 0x08
    u8 padc[0x10 - 0xc];
    f32 radius_sqr;        // 0x10
    nuhspecial_s *special; // 0x14
    u8 pad18[0x2c - 0x18];
    nuvec_s offset; // 0x2c
};

RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj, i32 a);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern i32 g_unk00933d0c;

// from lb1 legogame/aiactions_unk.cpp
i32 Action_GetInRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time) {
    nuvec_s pos;
    nuvec_s d;
    GameObject_s *obj = packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 ? packet->pd0->obj : 0;
    if (obj == 0) {
        return 0;
    }
    RIDEOBJECT_s *ride = RideObject_FindAvailable(obj, 0);
    if (ride != 0) {
        numtx_s *mtx = NuSpecialGetDrawMtx(ride->special);
        pos.x = mtx->m30 + ride->offset.x;
        pos.y = mtx->m31 + ride->offset.y;
        pos.z = mtx->m32 + ride->offset.z;
        f32 dist = NuVecDistSqr(&pos, &obj->v80, &d);
        if (dist < ride->radius_sqr) {
            obj->b9db = g_unk00933d0c;
            obj->techno = ride->techno;
            obj->f98c = 0.0f;
            obj->b9d9 = 0;
            ride->rider = obj;
        }
    }
    return 1;
}

#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/legogame/leveldata_unk.h"

struct CreateCreaturesLedge_s {
    u8 pad0[0x8];
    nuvec_s position; // 0x08
    u8 pad14[0x44 - 0x14];
    u16 angle; // 0x44
};

struct CreateCreaturesModel_s {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

struct CreateCreaturesCharacter_s {
    u8 pad0[0x58];
    f32 run_speed; // 0x58
};

struct CHARACTERDATA {
    u8 pad0[0x24];
    CreateCreaturesCharacter_s *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
    u8 pad34[0x3c - 0x34];
    f32 model_scale; // 0x3c
    u8 pad40[0x48 - 0x40];
};

struct APICHARSYS_s {
    u8 pad0[0x1c];
    i16 *playermodelids;      // 0x1c
    CHARACTERDATA *char_data; // 0x20
};

struct GIZOBSTACLE_s;

struct GIZOBSTACLESYS_s;
struct AIGROUP_s;
struct ANIMPACKET_s;
struct TECHNO_s;

extern i32 ledge_gizmotype_id;
extern APICHARSYS_s *apicharsys;
extern i16 g_unk00908a14;
extern i16 g_unk00908aac;
extern i32 g_unk00933c0c;
extern i16 g_unk009349e4;
extern i16 g_unk009349ec;

extern "C" AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *sys, char *name);
void AILocatorSet_CheckLocatorsStillAssigned(AISYS_s *obj, AILOCATORSET_s *arg);
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
extern "C" int NuRand(struct NURAND *rand);
i32 FUN_004a4c90(void);
i32 HubAiMusic_ChooseCharacter(void);
u16 GetGenericGoon(i32 second, i32 random);
AIGROUP_s *FUN_0067e640(AISYS_s *obj, i32 type, f32 a, f32 b, f32 c);
extern "C" GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, AIPATHINFO_s *path_info_,
                                            AIGROUP_s *group, i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 a,
                                            i32 creature_set, PLAYERITEMTYPE_s *item);
void CreateCrateDebrisPart(GameObject_s *obj, f32 y_offset, f32 arg3);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
void PlaySfx(char *name, nuvec_s *pos);
void PlayJumpSfx(GameObject_s *object, i32 type);
void SetWeaponOut(GameObject_s *object);
i32 Ledge_AttachPoint(GameObject_s *a, WORLDINFO_s *b, f32 *pos, f32 *dir, f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
void Ledge_SetPlayerAttach(GameObject_s *o, nuvec_s *pos, u16 angle);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void FUN_0063ca60(GameObject_s *obj, void *key);
void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);
void FUN_004beed0(GameObject_s *obj, u8 a);
void SetBallooningHeight(GameObject_s *obj, f32 height);
extern "C" AILOCATOR_s *LocalGetRandomLocator(AILOCATOR_s **locators_, i32 count, f32 clip_radius, NUVEC *position, f32 max_distance,
                                              i32 outside_camera, f32 max_delta_y, f32 min_delta_y);
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// from lb1 legogame/aiconditions_unk.cpp
static AILOCATOR_s *LocalGetNearestLocator(AILOCATOR_s **locators, i32 count, f32 clip_radius, nuvec_s *position, f32 max_distance,
                                           i32 outside_camera, f32 max_delta_y, f32 min_delta_y) {
    f32 nearest_distance;
    i32 candidates[64];
    i32 candidate_count;
    i32 i;
    i32 nearest;
    AILOCATOR_s *result;
    nuvec_s delta;
    f32 distance;
    nearest = -1;
    candidate_count = 0;
    result = NULL;
    if (max_distance == 1000000000.0f) {
        nearest_distance = 1000000000.0f;
    } else {
        nearest_distance = max_distance * max_distance;
    }
    if (count > 64) {
        count = 64;
    }
    for (i = 0; i < count; ++i) {
        if (locators[i] != NULL) {
            if (outside_camera != 0) {
                if (NuCameraClipTestSphere(&locators[i]->position, 0.0f, &numtx_identity) == 0) {
                    candidates[candidate_count++] = i;
                }
            } else if (clip_radius > 0.0f) {
                if (NuCameraClipTestSphere(&locators[i]->position, clip_radius, &numtx_identity) != 0) {
                    candidates[candidate_count++] = i;
                }
            } else {
                candidates[candidate_count++] = i;
            }
        }
    }
    if (candidate_count != 0) {
        for (i = 0; i < candidate_count; ++i) {
            distance = NuVecDistSqr(position, &locators[candidates[i]]->position, &delta);
            if ((min_delta_y == 1000000000.0f || !(delta.y < min_delta_y)) && (max_delta_y == 1000000000.0f || !(delta.y > max_delta_y)) &&
                distance < nearest_distance) {
                nearest_distance = distance;
                nearest = i;
            }
        }
        if (nearest != -1) {
            result = locators[candidates[nearest]];
            locators[candidates[nearest]] = NULL;
        }
    }
    return result;
}

// from lb1 legogame/aiconditions_unk.cpp
static __declspec(noinline) AILOCATOR_s *__fastcall Unk448bf0(AILOCATORSET_s *set, AssignLocatorAISys_s *sys) {
    AILOCATOR_s *result = NULL;
    if (set && set->locator_count) {
        u32 i = *set->locator_entries;
        result = &sys->locators[i];
    }
    return result;
}

// from saga-pc legogame/gameaiscript.cpp
static ZIPUP *LocalGetRandomSpawnZipUp(ZIPUP **zipups, i32 count) {
    i32 index;
    i32 selection;
    ZIPUP *result;
    i32 eligible[32];
    i32 eligible_count;
    eligible_count = 0;
    result = NULL;
    if (count > 32) {
        count = 32;
    }
    for (index = 0; index < count; ++index) {
        if (zipups[index] != NULL && zipups[index]->active) {
            eligible[eligible_count++] = index;
        }
    }
    if (eligible_count != 0) {
        selection = qrand() / (65535 / eligible_count + 1);
        result = zipups[selection];
        zipups[selection] = NULL;
    }
    return result;
}

struct SpawnZipUp_s {
    ZIPUP zipup;
    u8 pad7c[0x104 - 0x7c];
};

// from lb1 legogame/aiactions_unk.cpp
static ZIPUP *FindSpawnZipUp(char *name) {
    i32 index;
    SpawnZipUp_s *zipup = (SpawnZipUp_s *)WORLD->zipups;
    for (index = 0; index < WORLD->zipup_count; ++index, ++zipup) {
        if (zipup->zipup.active && zipup->zipup.visible && NuStrICmp(name, zipup->zipup.name) == 0) {
            return &zipup->zipup;
        }
    }
    return NULL;
}

// from lb1 legogame/aiactions_unk.cpp
i32 Action_CreateCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **params, i32 param_count, i32 first_time,
                           f32 elapsed) {
    nuvec_s position;
    i32 index;
    i32 minimum = -1;
    i32 maximum = -1;
    i32 model_count = 0;
    i32 grouped = 1;
    i32 count = 1;
    i32 offset_applied = 0;
    i32 surface = 1;
    i32 onscreen = 0;
    i32 cheap = 0;
    i32 no_gun = 0;
    i32 ballooning = 0;
    i32 start_locator = 0;
    AILOCATOR_s *after_spawn_locator = NULL;
    AILOCATOR_s *locators[64] = {NULL};
    i32 locator_count = 0;
    i32 creature_set = 0;
    ZIPUP *zipups[32];
    i16 models[10];
    char script[64] = "default";
    f32 xspacing = 0.8f;
    f32 zspacing = 0.8f;
    nuvec_s offset = {0.0f, 0.0f, 0.0f};
    char *state = NULL;
    GameObject_s *rider = NULL;
    i32 across = 2;
    AIPATHINFO *path = NULL;
    i32 yaw = 0;
    f32 crate_height = 0.0f;
    f32 crate_delay = 0.0f;
    i32 zipup_count = 0;
    f32 delay = 0.0f;
    i32 zipdown = 0;
    f32 fall_chance = 0.0f;
    i32 nearest = 0;
    i32 offscreen = 0;
    f32 max_range = 1000000000.0f;
    i32 inherit = 1;
    f32 min_dy = 1000000000.0f;
    AILOCATORSET_s *locator_set = NULL;
    f32 max_dy = 1000000000.0f;
    i64 add_capabilities = 0;
    i64 remove_capabilities = 0;
    CreateCreaturesLedge_s *ledge = NULL;
    GIZOBSTACLE_s *ride_object = NULL;
    PLAYERITEMTYPE_s *items[4] = {NULL};
    i32 item_count = 0;
    if (first_time != 0) {
        if (packet != NULL && packet->pd0 != NULL) {
            path = &packet->path_info;
            position = packet->pd0->pos5c;
            yaw = ((GameObject_s *)packet->pd0)->u246;
        }
        for (index = 0; index < param_count; ++index) {
            char *value;
            if ((value = NuStrIStr(params[index], "mingroupsize")) != NULL) {
                minimum = (i32)AIParamToFloat(process, value + 13);
            } else if ((value = NuStrIStr(params[index], "maxgroupsize")) != NULL) {
                maximum = (i32)AIParamToFloat(process, value + 13);
            } else if ((value = NuStrIStr(params[index], "groupsize")) != NULL) {
                count = (i32)AIParamToFloat(process, value + 10);
            } else if ((value = NuStrIStr(params[index], "start_locator_set=")) != NULL) {
                value += 18;
                if (NuStrICmp("myset", value) == 0) {
                    locator_set = process->unknown_a8;
                } else {
                    locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, value);
                }
                if (locator_set != NULL) {
                    start_locator = 1;
                }
            } else if (NuStrICmp("dont_inherit_locator_set", params[index]) == 0) {
                inherit = 0;
            } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
                value += 12;
                if (NuStrICmp("myset", value) == 0) {
                    locator_set = process->unknown_a8;
                } else {
                    locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, value);
                }
                if (locator_set != NULL) {
                    i32 i;
                    AILocatorSet_CheckLocatorsStillAssigned(sys, locator_set);
                    i32 set_count = locator_set->locator_count;
                    for (i = 0; i < set_count && locator_count < 64; ++i) {
                        if (locator_set->assigned[i] == 0xff) {
                            locators[locator_count++] = &((AssignLocatorAISys_s *)sys)->locators[locator_set->locator_entries[i]];
                        }
                    }
                }
            } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
                if (locator_count < 64) {
                    AILOCATOR_s *locator;
                    value += 8;
                    if (NuStrICmp("mylocator", value) == 0) {
                        locator = process->unknown_a4;
                    } else {
                        locator = AIPathFindLocator(sys, value);
                    }
                    if (locator != NULL) {
                        locators[locator_count++] = locator;
                    }
                }
            } else if ((value = NuStrIStr(params[index], "setlocator_afterspawn=")) != NULL) {
                after_spawn_locator = AIPathFindLocator(sys, value + 22);
            } else if ((value = NuStrIStr(params[index], "max_range_to_player=")) != NULL) {
                max_range = AIParamToFloat(process, value + 20);
            } else if ((value = NuStrIStr(params[index], "mindy=")) != NULL) {
                min_dy = AIParamToFloat(process, value + 6);
            } else if ((value = NuStrIStr(params[index], "maxdy=")) != NULL) {
                max_dy = AIParamToFloat(process, value + 6);
            } else if ((value = NuStrIStr(params[index], "zipup")) != NULL) {
                if (locator_count < 32) {
                    ZIPUP *zipup;
                    value += 6;
                    zipup = FindSpawnZipUp(value);
                    if (zipup != NULL) {
                        zipups[zipup_count++] = zipup;
                    }
                }
            } else if ((value = NuStrIStr(params[index], "ledge=")) != NULL) {
                GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value + 6);
                if (gizmo != NULL) {
                    ledge = (CreateCreaturesLedge_s *)gizmo->object;
                }
            } else if ((value = NuStrIStr(params[index], "itemtype=")) != NULL) {
                if (item_count < 4) {
                    value += 9;
                    if (NuStrICmp(value, "NONE") == 0) {
                        items[item_count] = (PLAYERITEMTYPE_s *)-1;
                    } else {
                        items[item_count] = PlayerItemType_Get005d2350(PlayerItemType_FindIXFromName(value));
                    }
                    if (items[item_count] != NULL) {
                        item_count++;
                    }
                }
            } else if (NuStrIStr(params[index], "type=randommap") != NULL) {
                if (WORLD->current_level->flags & 0x1000000) {
                    u16 model = StartupGameFlag0 != 0 ? FUN_004a4c90() : HubAiMusic_ChooseCharacter();
                    if (model != 0xffff && model_count < 10) {
                        models[model_count++] = model;
                    }
                }
            } else if (NuStrIStr(params[index], "type=generic_goon") != NULL) {
                if (model_count < 10) {
                    u16 model = ((u16(*)(i32))GetGenericGoon)(1);
                    if (model != 0xffff) {
                        models[model_count++] = model;
                    }
                }
            } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
                value += 5;
                if (LevelCharacterTypeIDFn != NULL && LevelCharacterGlobalIDFn != NULL) {
                    if (WORLD->current_level->flags & 0x1000000) {
                        if (NuStrICmp("Librarian", value) == 0) {
                            i16 model = g_unk00908aac;
                            if (apicharsys->playermodelids[model] != -1 && model_count < 10) {
                                models[model_count++] = model;
                            }
                        }
                    } else {
                        u16 type = LevelCharacterTypeIDFn(value);
                        if (type != 0xff) {
                            u16 model = ((GlobalTypeFn_lb1x0045c1d0)LevelCharacterGlobalIDFn)(type);
                            if (model != 0xffff && model_count < 10) {
                                models[model_count++] = model;
                            }
                        }
                    }
                }
            } else if ((value = NuStrIStr(params[index], "state=")) != NULL) {
                state = value + 6;
            } else if ((value = NuStrIStr(params[index], "script")) != NULL) {
                NuStrCpy(script, value + 7);
            } else if ((value = NuStrIStr(params[index], "xspacing")) != NULL) {
                xspacing = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "zspacing")) != NULL) {
                zspacing = AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "xoffset")) != NULL) {
                offset.x = AIParamToFloat(process, value + 8);
            } else if ((value = NuStrIStr(params[index], "yoffset")) != NULL) {
                offset.y = AIParamToFloat(process, value + 8);
            } else if ((value = NuStrIStr(params[index], "zoffset")) != NULL) {
                offset.z = AIParamToFloat(process, value + 8);
            } else if ((value = NuStrIStr(params[index], "nacross")) != NULL) {
                across = (i32)AIParamToFloat(process, value + 8);
            } else if (NuStrIStr(params[index], "addtoset=myset") != NULL) {
                creature_set = process->unknown_b0;
            } else if ((value = NuStrIStr(params[index], "addtoset=")) != NULL) {
                creature_set = (i32)AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[index], "crate_height=")) != NULL) {
                crate_height = AIParamToFloat(process, value + 13);
            } else if ((value = NuStrIStr(params[index], "crate_delay=")) != NULL) {
                crate_delay = AIParamToFloat(process, value + 12);
            } else if (NuStrICmp("not_grouped", params[index]) == 0) {
                grouped = 0;
            } else if (NuStrICmp("dont_set_on_surface", params[index]) == 0) {
                surface = 0;
            } else if (NuStrICmp("zipdown", params[index]) == 0) {
                zipdown = 1;
                surface = 0;
            } else if (NuStrICmp("nearest_player", params[index]) == 0) {
                nearest = 1;
            } else if (NuStrICmp("off_screen", params[index]) == 0 || NuStrICmp("offscreen", params[index]) == 0) {
                offscreen = 1;
            } else if (NuStrICmp("on_screen", params[index]) == 0) {
                onscreen = 1;
            } else if ((value = NuStrIStr(params[index], "fall_chance=")) != NULL) {
                fall_chance = AIParamToFloat(process, value + 12);
            } else if (NuStrICmp("CheapAsChips", params[index]) == 0) {
                cheap = 1;
            } else if (NuStrIStr(params[index], "ridden_by=myself") != NULL) {
                if (packet != NULL && packet->pd0 != NULL) {
                    rider = packet->pd0->obj;
                }
            } else if ((value = NuStrIStr(params[index], "ridden_by=")) != NULL) {
                rider = GetNamedGameObject(sys, value + 10);
            } else if (NuStrICmp("no_gun", params[index]) == 0) {
                no_gun = 1;
            } else if (NuStrICmp("ballooning", params[index]) == 0) {
                ballooning = 1;
                surface = 0;
            } else if ((value = NuStrIStr(params[index], "lose_capability=")) != NULL) {
                value += NuStrLen("lose_capability=");
                remove_capabilities |= (i32)ParseAIPathCnxFlag(value);
            } else if ((value = NuStrIStr(params[index], "capability=")) != NULL) {
                value += NuStrLen("capability=");
                add_capabilities |= (i32)ParseAIPathCnxFlag(value);
            }
            if ((value = NuStrIStr(params[index], "rideobject=")) != NULL) {
                ride_object = GizObstacle_FindByName(WORLD->giz_obstacle_sys, value + 11);
            }
        }
        if (minimum >= 0) {
            if (maximum >= 0 && maximum > minimum) {
                count = NuRand(NULL) % (maximum + 1 - minimum) + minimum;
            } else if (maximum < 0 || maximum == minimum) {
                count = minimum;
            }
        }
        while (count != 0) {
            i16 model;
            AILOCATOR_s *locator;
            ZIPUP *zipup;
            if (locator_count == 0 && zipup_count == 0 && rider == NULL && start_locator == 0 && ledge == NULL && ride_object == NULL) {
                break;
            }
            if (model_count == 0) {
                break;
            }
            model = models[NuRand(NULL) % model_count];
            locator = NULL;
            zipup = NULL;
            if (locator_count != 0 || start_locator != 0) {
                if (start_locator != 0 && locator_set != NULL) {
                    locator = Unk448bf0(locator_set, (AssignLocatorAISys_s *)sys);
                } else {
                    f32 clip_radius;
                    if (offscreen != 0) {
                        clip_radius = apicharsys->char_data[model].collision_radius + 0.5;
                    } else {
                        clip_radius = 0.0f;
                    }
                    if (nearest != 0) {
                        locator = LocalGetNearestLocator(locators, locator_count, clip_radius, &player->position, max_range, onscreen,
                                                         max_dy, min_dy);
                    } else if (max_range == 1000000000.0f) {
                        locator =
                            LocalGetRandomLocator(locators, locator_count, clip_radius, NULL, 1000000000.0f, onscreen, max_dy, min_dy);
                    } else {
                        locator =
                            LocalGetRandomLocator(locators, locator_count, clip_radius, &player->v80, max_range, onscreen, max_dy, min_dy);
                    }
                }
                if (locator == NULL) {
                    break;
                }
                path = &locator->path_info;
                position = locator->position;
                offset_applied = 0;
                yaw = locator->angle;
            } else if (zipup_count != 0) {
                zipup = LocalGetRandomSpawnZipUp(zipups, zipup_count);
                if (zipup == NULL) {
                    break;
                }
                path = NULL;
                position = zipup->lower_position;
                surface = 0;
            } else if (rider != NULL) {
                path = (AIPATHINFO_s *)&rider->path;
                position = rider->last_path_position;
                yaw = rider->u246;
            }
            if (ledge != NULL) {
                position = ledge->position;
                path = NULL;
                surface = 0;
                yaw = ledge->angle;
            }
            if (offset_applied == 0 && (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f)) {
                NuVecRotateY(&offset, &offset, (u16)yaw);
                NuVecAdd(&position, &position, &offset);
                offset_applied = 1;
            }
            if (count > 0) {
                AIGROUP_s *group = NULL;
                i32 member;
                i32 members = grouped != 0 ? count : 1;
                count -= members;
                for (member = 0; member < members; ++member) {
                    GameObject_s *object;
                    PLAYERITEMTYPE_s *item;
                    if (member == 0 && members > 1) {
                        group = FUN_0067e640(sys, across, xspacing, zspacing, apicharsys->char_data[model].game_character->run_speed);
                    }
                    item = NULL;
                    if (item_count != 0) {
                        item = items[qrand() / (0xffff / item_count + 1)];
                    }
                    object =
                        AddDynamicCreature(model, &position, (u16)yaw, script, path, group, surface, NULL, NULL, 0, creature_set, item);
                    if (object != NULL) {
                        if (state != NULL) {
                            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&object->process290, state);
                        }
                        AISCRIPTPROCESS_s *object_process = (AISCRIPTPROCESS_s *)&object->process290;
                        object_process->unknown_a4 = locator;
                        if (inherit != 0) {
                            object_process->unknown_a8 = locator_set;
                        }
                        if (no_gun != 0) {
                            object->flags140c &= ~0x10;
                        }
                        if (crate_height != 0.0f) {
                            CreateCrateDebrisPart(object, crate_height, delay);
                        }
                        delay += crate_delay;
                        if (locator_set != NULL && object_process->unknown_a4 != NULL) {
                            i32 i;
                            for (i = 0; i < locator_set->locator_count; ++i) {
                                if (locator_set->locator_entries[i] ==
                                    object_process->unknown_a4 - ((AssignLocatorAISys_s *)sys)->locators) {
                                    locator_set->assigned[i] = object->b259;
                                    break;
                                }
                            }
                        }
                        if (after_spawn_locator != NULL) {
                            object_process->unknown_a4 = after_spawn_locator;
                        }
                        if (zipup != NULL) {
                            ZIPUP *attached_zipup;
                            nuvec_s *hook;
                            f32 dx;
                            f32 dz;
                            i32 rotation;
                            i32 angle;
                            object->techno = (TECHNO_s *)zipup;
                            zipup->flags_word |= 0x100;
                            attached_zipup = (ZIPUP *)object->techno;
                            object->flags9e4 |= 0x20;
                            object->b9db = 0x47;
                            object->s9d0 = 0x2a;
                            *(u16 *)&object->facing_angle = NuAtan2D(attached_zipup->upper_position.x - attached_zipup->lower_position.x,
                                                                     attached_zipup->upper_position.z - attached_zipup->lower_position.z);
                            object->flags130c |= 0x40000;
                            object->velocity.y = 0.0f;
                            if (object->weapon_scale < 1.0f) {
                                object->weapon_scale_state = 1;
                            } else {
                                object->weapon_scale_state = 0;
                            }
                            object->f98c = 0.0f;
                            PlaySfx("ZipUp", &object->v80);
                            PlayJumpSfx(object, 0);
                            object->b131c = 0;
                            hook = &((ZIPUP *)object->techno)->hook_origin;
                            dx = hook->x - attached_zipup->lower_position.x;
                            dz = hook->z - attached_zipup->lower_position.z;
                            angle = NuAtan2D(hook->y - attached_zipup->lower_position.y, NuFsqrt(dx * dx + dz * dz));
                            rotation = 0x4000 - abs(angle);
                            if (angle < 0) {
                                rotation = -rotation;
                            }
                            object->saved_pitch = rotation;
                        } else if (zipdown != 0) {
                            if (!(fall_chance > 0.0f && NuRandFloat() < fall_chance)) {
                                object->b9db = 0x35;
                                object->s9d0 = 0x2a;
                                object->external_force = object->upper_position;
                                SetWeaponOut(object);
                                object->grabbing = object->type15b0 == g_unk00908a14;
                            }
                        } else if (ledge != NULL) {
                            GameObjectSetCanUse(object, ledge, 6, 0, 1.0f);
                            ledge = (CreateCreaturesLedge_s *)Ledge_AttachPoint(object, WORLD, &position.x, NULL, NULL, &yaw, 0, 0, 0);
                            if (ledge != NULL) {
                                object->b9db = (char)g_unk00933c0c;
                                object->techno = (TECHNO_s *)ledge;
                                if (g_unk009349e4 != -1 && ((CreateCreaturesModel_s *)object->p50)->animations[g_unk009349e4] != NULL) {
                                    object->s9d0 = g_unk009349e4;
                                    object->f988 = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                                } else {
                                    object->s9d0 = g_unk009349ec;
                                }
                                Ledge_SetPlayerAttach(object, &position, yaw + 0x8000);
                                if (object->s9d0 == g_unk009349e4) {
                                    ResetAnimPacket((ANIMPACKET_s *)&object->anim_packet, -1);
                                    object->yaw58 = object->u246 = *(u16 *)&object->facing_angle;
                                }
                            }
                        }
                        if (ride_object != NULL) {
                            FUN_0063ca60(object, ride_object);
                        }
                        if (cheap != 0) {
                            object->flags1fc |= 0x420;
                        }
                        if (rider != NULL) {
                            TakeOverGameObject(rider, object, 0, 1);
                        } else if (ballooning != 0) {
                            FUN_004beed0(object, 0);
                            if (locator != NULL) {
                                SetBallooningHeight(object, locator->position.y);
                            }
                        }
                        if (add_capabilities != 0) {
                            object->capabilities |= add_capabilities;
                        }
                        if (remove_capabilities != 0) {
                            object->capabilities &= ~remove_capabilities;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

extern "C" i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char **args, int argc, int flags, f32 time);
