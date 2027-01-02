// gameapi/unk_0060d480.cpp: ported from lb1.
// gameapi/unk_lb1x00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>

#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/ai/aisys_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00938244 = 2;
f32 g_unk00938248 = 1.0f;
f32 g_unk0093824c = 0.5f;
f32 g_unk00938250 = 1.0f;
i32 g_unk00938254 = 1;
f32 g_unk00938258 = 1.0f;

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
    GameObject_s *source;       // 0x00
    NUVEC previous[3];          // 0x04
    f32 height_fraction[3];     // 0x28
    f32 elapsed;                // 0x34
} TAG_TRANSFER;

static TAG_TRANSFER Tag_Transfer[2];

#define Tag_TransferResetTimer 0.5f
extern i32 g_unk00ad1090;
extern f32 g_unk00ad108c;

void Tag_SetMode(i32 mode, f32 a, i32 b) {
    g_unk00938244 = mode;
    if (mode == 2) {
        g_unk00ad108c = a;
        g_unk00ad1090 = b;
    } else {
        g_unk00ad1090 = b;
    }
}

i32 GetUnk00ad1090() {
    return g_unk00ad1090;
}

void Tag_SetDone(char *obj) {
    if (*(u32 *)(obj + 0x1fc) & 0x80) {
        if (g_unk009c3080 == 0) {
            g_unk009c3080 = 1;
        } else if (g_unk009c3080 == 1) {
            g_unk009c3080 = 2;
        }
        g_unk009c307c = 1;
    }
}

extern i32 g_unk00ad1090;

struct Unk637a70Info {
    i32 pad0[2];
    u64 f8;
};

extern "C" CHARCONTEXTINFO_s *CInfo;
extern f32 g_unk00ad108c;
extern i32 g_unk00933cc0;

// from lb1 gameapi/unk_00637650.cpp
// Returns the cached target slot in obj+0x9d7 (and clears it), otherwise scans
// the object table round-robin from obj+0x259 for the next valid target and
// returns its obj+0x24c; -1 when none qualifies.
i32 Tag_FindGameObject_TOGGLE(char *obj) {
    i32 n = HIGHGAMEOBJECT - 1;
    i32 idx = *(u8 *)(obj + 0x259);
    if (*(i8 *)(obj + 0x9d7) != -1) {
        u16 r = *(i8 *)(obj + 0x9d7);
        *(i8 *)(obj + 0x9d7) = -1;
        return (i16)r;
    }
    if (n > 0) {
        do {
            idx++;
            if (idx == HIGHGAMEOBJECT) {
                idx = 0;
            }
            n--;
            char *o = ((char *)Obj) + idx * 0x15b0;
            if (o == 0 || o == obj) {
                continue;
            }
            u32 flags = *(u32 *)(o + 0x1fc);
            if (!(flags & 1) || !(flags & 0x1000)) {
                continue;
            }
            if (*(u8 *)(o + 0x257) != 0 || *(u8 *)(o + 0x24c) == 0xff || (flags & 0x80)) {
                continue;
            }
            if ((g_unk00ad1090 & 1) && *(u8 *)(o + 0x254) == 0) {
                continue;
            }
            if ((*(u8 *)(o + 0x9d5) & 2) || (*(u8 *)(o + 0x1378) & 0x4)) {
                continue;
            }
            if (((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9c5)].f8 & 0x8800ULL) {
                continue;
            }
            if (g_unk00ad108c > 0.0f) {
                f64 range = g_unk00ad108c;
                if (NuVecDistSqr((NUVEC *)(o + 0x5c), (NUVEC *)(obj + 0x5c), 0) > range * range) {
                    continue;
                }
            }
            if (g_unk00933cc0 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933cc0) {
                return *(i8 *)(o + 0x24c);
            }
        } while (n > 0);
    }
    return -1;
}

extern i32 g_unk00933d04;
extern "C" char *Player[];
extern i32 g_unk00933d08;

// from lb1 gameapi/unk_00637620.cpp
char *Tag_FindGameObject_TRANSFER(GameObject_s *me) {
    f32 best_distance;
    if (g_unk00933d04 != -1 && me->b9db == g_unk00933d04) {
        best_distance = 1.2f * 1.2f;
    } else {
        best_distance = 0.7f * 0.7f;
    }
    GameObject_s *best = NULL;
    i32 count;
    if (g_unk00938244 == 3) {
        count = HIGHGAMEOBJECT;
    } else {
        count = 8;
    }
    for (i32 i = 0; i < count; i++) {
        GameObject_s *object;
        if (g_unk00938244 == 3) {
            object = &Obj[i];
        } else {
            object = ((GameObject_s **)Player)[i];
        }
        if (object != NULL && (object->flags1fc & 1) && (object->flags1fc & 0x1000) && object != me && object->b257 == 0 &&
            !(*((u8 *)object + 0x9d5) & 2) && (g_unk00933d04 == -1 || object->b9db != g_unk00933d04) &&
            (g_unk00933d08 == -1 || object->b9db != g_unk00933d08) && !(CInfo[object->b9db].flags & 0x8800ULL) &&
            !(object->flags1414 & 0x4)) {
            nuvec_s delta;
            f32 distance = NuVecDistSqr(&me->position, &object->position, &delta);
            if (distance < best_distance) {
                NuVecRotateY(&delta, &delta, -me->u246);
                if (delta.z < 0.0f) {
                    best_distance = distance;
                    best = object;
                }
            }
        }
    }
    return (char *)best;
}

extern i32 g_unk0096058c;
extern f32 g_unk00965488;
extern i32 g_unk00965484;
extern "C" char *Player[];
extern i32 g_unk00960590;
extern i32 g_unk00ace070;

extern i32 g_unk00933d04;
extern i32 g_unk00933d08;
extern "C" i32 Collection_Got(i32 id);
extern char *g_unk00ad109c;

// from lb1 gameapi/unk_00637650.cpp
char *Tag_FindGameObject_HUBTOGGLE(char *src) {
    char *best = 0;
    i32 n = HIGHGAMEOBJECT;
    for (i32 i = 0; i < n; i++) {
        char *o = (char *)Obj + i * 0x15b0;
        if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) && o != src && *(u8 *)(o + 0x257) == 0 &&
            !(*(u8 *)(o + 0x9d5) & 2) && (g_unk00933d04 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933d04) &&
            (g_unk00933d08 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933d08) &&
            !(((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9c5)].f8 & 0x8800ULL) && !(*(u8 *)(o + 0x1378) & 0x4) &&
            Collection_Got(*(i16 *)(o + 0x150c))) {
            NUVEC d;
            if (NuVecDistSqr((NUVEC *)(src + 0x5c), (NUVEC *)(o + 0x5c), &d) < 1.2f) {
                best = o;
                if (g_unk00ad109c == 0 || *(i16 *)(o + 0x150c) != *(i16 *)(g_unk00ad109c + 0x150c)) {
                    g_unk00ad109c = src;
                    return o;
                }
            }
        }
    }
    g_unk00ad109c = src;
    return best;
}

struct TagEntry0060d9b0 {
    char *obj;
    char pad4[0x14 - 4];
    char name[0x10];
    u16 w24;
    u8 b26;
    i8 b27;
    i8 b28;
    char pad29[3];
};

struct TagWorldInner0060d9b0 {
    char pad0[0x64];
    u32 f64;
    char pad68[0xd8 - 0x68];
    i8 b_d8;
};

struct TagWorld00637c00 {
    char pad0[0x12c];
    TagWorldInner0060d9b0 *p12c;
};

extern TagEntry0060d9b0 g_unk00ad0eb8[8];
extern i32 g_unk00ad1088;

struct Unklb1x_637_a70Info {
    i32 pad0[2];
    u64 f8;
};

extern "C" char *Player[];

void ClearTakeOverObjectSys(void) {
    memset(g_unk00ad0eb8, 0, 0x160);
    g_unk00ad1088 = 0;
}

extern i32 g_unk00ad1088;

struct TagEntry0060d9b0_60d9b0 {
    char *obj;
    char pad4[0x14 - 4];
    char name[0x10];
    u16 w24;
    u8 b26;
    i8 b27;
    i8 b28;
    char pad29[3];
};

extern TagEntry0060d9b0 g_unk00ad0eb8[8];

// from lb1 gameapi/unk_00637650.cpp
void RegisterTakeOverObject(GameObject_s *obj_) {
    char *obj = (char *)obj_;
    if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x80) && (*(u32 *)(obj + 0x1f8) & 0x4000) &&
        !(((TagWorld00637c00 *)WORLD)->p12c->f64 & 0x100000)) {
        i32 v = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
        if (g_unk00ad1088 < 8 && (*(u32 *)(obj + 0x1f8) & 0x400)) {
            i32 i;
            for (i = 0; i < g_unk00ad1088; i++) {
                if (((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].obj == obj) {
                    return;
                }
            }
            ((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].obj = obj;
            char *p = *(char **)(obj + 0x294);
            if (p != 0 && *(char **)(p + 8) != 0) {
                NuStrNCpy(((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].name, *(char **)(p + 8), 16);
            }
            ((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].w24 = *(u16 *)(obj + 0x150c);
            ((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].b26 = *(u8 *)(obj + 0x3c8);
            ((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].b27 = v;
            ((TagEntry0060d9b0_60d9b0 *)&g_unk00ad0eb8)[i].b28 = v;
            g_unk00ad1088++;
        }
    }
}

extern i32 g_unk00ad1088;

// g_unk00ad0eb8 as the take-over store and restore passes see it.
struct TakeOverlb1x00637e50 {
    GameObject_s *object; // 0x00
    NUVEC position;       // 0x04
    i32 heading;          // 0x10
    char script_name[16]; // 0x14
    i16 character_id;     // 0x24
    u8 source_creature;   // 0x26
    u8 registered_level;  // 0x27
    u8 current_level;     // 0x28
    u8 hitpoints;         // 0x29
    u8 contact_index;     // 0x2a
    u8 pad2b;
};

#define takeoverobjects ((TakeOverlb1x00637e50 *)g_unk00ad0eb8)
extern i32 g_unk00933c3c;

struct Unk00637cf0Area {
    char pad0[0x108];
    u64 mask;
};
struct DOOR_s;
extern DOOR_s *Door_Last;
extern u64 CharacterMaskAll;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060daa0(void) {
    i32 index;
    i32 level;
    u8 character_index;
    GameObject_s *object;
    if (netclient != 0) {
        return;
    }
    level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    for (index = 0; index < g_unk00ad1088; ++index) {
        object = takeoverobjects[index].object;
        if (object == NULL) {
            continue;
        }
        takeoverobjects[index].position = object->last_safe_position;
        takeoverobjects[index].heading = object->u246;
        if (object->p1158 != NULL && g_unk00933c3c != -1 && object->p1158->b9db == g_unk00933c3c && object->b24c != -1 &&
            (Unk00637cf0Area *)Door_Last != NULL && ((Unk00637cf0Area *)Door_Last)->mask != 0 &&
            (((Unk00637cf0Area *)Door_Last)->mask == CharacterMaskAll ||
             ((character_index = (u8)Area_CharIDInCurrentList((i16)object->type15b0)) < 63 &&
              (((Unk00637cf0Area *)Door_Last)->mask & ((u64)1 << character_index)) != 0))) {
            takeoverobjects[index].contact_index = takeoverobjects[index].object->b24c;
        } else {
            takeoverobjects[index].contact_index = 0xff;
        }
        takeoverobjects[index].hitpoints = takeoverobjects[index].object->current_hp;
        if (takeoverobjects[index].hitpoints == 0 && takeoverobjects[index].object->hitpoints != 0) {
            takeoverobjects[index].hitpoints = takeoverobjects[index].object->hitpoints;
        }
        takeoverobjects[index].current_level = (u8)level;
    }
}

// g_unk00ad0eb8 as the take-over store and restore passes see it.
struct TakeOver0060dc00 {
    GameObject_s *object; // 0x00
    NUVEC position;       // 0x04
    i32 heading;          // 0x10
    char script_name[16]; // 0x14
    i16 character_id;     // 0x24
    u8 source_creature;   // 0x26
    u8 registered_level;  // 0x27
    u8 current_level;     // 0x28
    u8 hitpoints;         // 0x29
    u8 contact_index;     // 0x2a
    u8 pad2b;
};

struct TagEntry00637c00 {
    char *obj;
    char pad4[0x14 - 4];
    char name[0x10];
    u16 w24;
    u8 b26;
    i8 b27;
    i8 b28;
    char pad29[3];
};

extern TagEntry0060d9b0 g_unk00ad0eb8[8];
extern i32 g_unk00ad1088;
struct DynGroup;
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle, char *script_name, struct AIPATHINFO_s *path_info_, DynGroup *group,
                                 i32 set_on_surface, struct nugspline_s *spline, NUVEC *spline_offset, i32 spline_mode, i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item);
extern "C" i32 KillGameObject(GameObject_s *object, i32 reason, i32 a);
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle, AIPATHINFO_s *path_info, i32 set_on_surface);
void InitPlayerAI(GameObject_s *object);
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle, i32 blend_camera, i32 immediate);

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060dc00(i32 restore_progress) {
    if (netclient != 0) {
        return;
    }
    i32 level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    TakeOver0060dc00 *takeover = (TakeOver0060dc00 *)((TagEntry00637c00 *)&g_unk00ad0eb8);
    for (i32 i = 0; i < g_unk00ad1088; ++i) {
        if (restore_progress != 0 || takeover[i].current_level != level) {
            takeover[i].object = 0;
        }
        if (takeover[i].contact_index != 0xff) {
            takeover[i].current_level = (u8)level;
        }
        if (takeover[i].registered_level == level) {
            if (takeover[i].object == 0) {
                if (takeover[i].source_creature == 0xff) {
                    if (takeover[i].current_level == level) {
                        takeover[i].object = AddDynamicCreature(takeover[i].character_id, &takeover[i].position, takeover[i].heading,
                                                                takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
                    }
                } else {
                    GameObject_s *candidate = (GameObject_s *)Obj;
                    for (i32 j = 0; j < HIGHGAMEOBJECT; ++j, ++candidate) {
                        if (candidate->b3c8 == takeover[i].source_creature) {
                            takeover[i].object = candidate;
                            break;
                        }
                    }
                }
            }
            if (takeover[i].object != 0 && takeover[i].current_level != level) {
                KillGameObject(takeover[i].object, 5, 0);
                takeover[i].object = 0;
            }
        } else if (takeover[i].current_level == level && takeover[i].object == 0) {
            takeover[i].object = AddDynamicCreature(takeover[i].character_id, &takeover[i].position, takeover[i].heading,
                                                    takeover[i].script_name, 0, 0, 1, 0, 0, 0, 0, 0);
        }
        if (takeover[i].object != 0) {
            takeover[i].object->current_hp = takeover[i].hitpoints;
            GameObject_s *controller;
            if (!(takeover[i].contact_index != 0xff && (controller = (GameObject_s *)((char **)Player)[takeover[i].contact_index]) != 0)) {
                SnapCreaturePos(takeover[i].object, &takeover[i].position, takeover[i].heading, 0, 1);
            } else {
                takeover[i].object->b257 = 0;
                takeover[i].object->flags1fc |= 0x1000;
                takeover[i].object->flags1fc |= 1;
                takeover[i].object->b3ce = 2;
                SnapCreaturePos(takeover[i].object, &controller->position, controller->u246,
                                (AIPATHINFO_s *)((struct AIPATHINFO_s *)((char *)controller + 0x3e8)), 1);
                InitPlayerAI((GameObject_s *)controller);
                TakeOverGameObject(controller, takeover[i].object, 0, 1);
            }
        }
    }
}

#define takeoverobjects ((TakeOverlb1x00637e50 *)g_unk00ad0eb8)
struct GameObject_s;
struct nuvec_s;

static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
    f32 lower;
    point->x = object->v80.x;
    point->z = object->v80.z;
    lower = object->collision_min.y;
    point->y = lower + (object->collision_max.y - lower) * height;
}

// from saga-pc legoapi/tagging.cpp
void Tag_ResetTransfers(void) {
    Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
    Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
    u8 pad0[0xf8 - 0x0];
    u32 flags;
};

struct TagObjInner {
    char pad0[0x24];
    TagObjDef *def;
};

struct TagObjList {
    char pad0[0xc];
    i32 *entries;
};

struct TagObj {
    char pad0[0x50];
    TagObjList *list;
    TagObjInner *inner;
};

struct Unk006380a0Entry {
    void *src;
    nuvec_s pts[3];
    f32 r[3];
    f32 f34;
};

extern Unk006380a0Entry g_unk00ad1018[2];

struct Unk0060de50Src {
    char pad0[0x80];
    f32 f80;
    char pad84[4];
    f32 f88;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
};

struct Unk0060de50Player {
    char pad0[0x24c];
    i8 b24c;
};

void FUN_0060de50(Unk0060de50Src *s, Unk0060de50Player *p) {
    if (g_unk00ad1090 & 2) {
        if (p->b24c == 0 || p->b24c == 1) {
            g_unk00ad1018[p->b24c].src = s;
            g_unk00ad1018[p->b24c].f34 = 0.0f;
            for (i32 i = 0; i < 3; i++) {
                g_unk00ad1018[p->b24c].r[i] = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
                f32 r = g_unk00ad1018[p->b24c].r[i];
                nuvec_s *pt = &g_unk00ad1018[p->b24c].pts[i];
                pt->x = s->f80;
                pt->z = s->f88;
                f32 a = s->f17c;
                pt->y = a + (s->f188 - a) * r;
            }
        }
    }
}

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  NUMTX *particle_orientation);
extern "C" f32 FRAMETIME;

static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
    out->x = *(f32 *)(obj + 0x80);
    out->z = *(f32 *)(obj + 0x88);
    f32 bottom = *(f32 *)(obj + 0x17c);
    out->y = (*(f32 *)(obj + 0x188) - bottom) * fraction + bottom;
}

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
void FUN_0060df70(i32 effect0, i32 effect1, i32 count) {
    f32 phase;
    TAG_TRANSFER *transfer = Tag_Transfer;
    for (i32 player = 0; player < 2; ++player, ++transfer) {
        if (Player[player] == 0) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        if (!(transfer->elapsed < Tag_TransferResetTimer)) {
            continue;
        }
        f64 t = transfer->elapsed + FRAMETIME;
        phase = t;
        transfer->elapsed = t;
        if (phase > Tag_TransferResetTimer) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        phase = phase + phase;
        for (i32 particle = 0; particle < 3; ++particle) {
            NUVEC from;
            NUVEC to;
            TagGetPoint((char *)transfer->source, &from, transfer->height_fraction[particle]);
            TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
            if (particle == 1) {
                phase = NuSinApprox((i32)(phase * 16384.0));
            } else if (particle == 2) {
                phase = 1.0f - NuSinApprox((i32)(phase * 16384.0 + 16384.0));
            }
            to.x = from.x + (to.x - from.x) * phase;
            to.y = from.y + (to.y - from.y) * phase;
            f32 target_z = to.z;
            to.z = from.z + (target_z - from.z) * phase;
            if (particle == 1) {
                to.y += NuSinApprox((i32)(phase * 65536.0)) * (f64)0.005f;
            } else if (particle == 2) {
                to.y += NuSinApprox(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
            }
            AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to, count, FRAMETIME, 0, 0, 0);
            transfer->previous[particle] = to;
        }
    }
}

void FUN_005b5f40(char *obj, i32 type, i32 sfx);
extern i32 g_unk00933cac;
void PlayGruntSfx(GameObject_s *object);

struct Unk0060e1d0Inner {
    u8 pad0[0x60 - 0x0];
    f32 f60;
    u8 pad64[0x70 - 0x64];
    f32 f70;
};

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060e1d0(char *obj, char *target) {
    u16 a = qrand();
    f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
    *(f32 *)(obj + 0x68) = NuSinApprox(a) * s;
    *(f32 *)(obj + 0x70) = NuCosApprox(a) * s;
    FUN_005b5f40(obj, 0, -1);
    *(f32 *)(obj + 0x68) = 0.0f;
    *(u8 *)(obj + 0x9d5) |= 1;
    *(f32 *)(obj + 0x70) = 0.0f;
    *(char **)(obj + 0x1184) = target;
    *(i32 *)(*(char **)(obj + 0x1114) + 4) = 0;
    *(i32 *)(*(char **)(obj + 0x1114) + 8) = 0;
    f32 h = *(f32 *)(target + 0x194);
    if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xf8) & 0x80000) && g_unk00933cac != -1 &&
        *(i8 *)(target + 0x9c5) == g_unk00933cac) {
        h += g_unk00938258;
        PlayGruntSfx((GameObject_s *)target);
    }
    h -= *(f32 *)(obj + 0x1a0);
    h += 0.1f;
    Unk0060e1d0Inner *c = *(Unk0060e1d0Inner **)(*(char **)(obj + 0x54) + 0x24);
    if (h > c->f70) {
        *(f32 *)(obj + 0x6c) = NuFsqrt((f32)(c->f60 * -2.0 * h));
    }
}

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060e310(char *target) {
    if (target != 0 && (*(u32 *)(target + 0x1370) & 0x400000) == 0) {
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
            char *o = ((char *)Obj) + i * 0x15b0;
            if (o != 0 && (*(u8 *)(o + 0x14e4) & 8) == 0) {
                u32 f = *(u32 *)(o + 0x1fc);
                if ((f & 1) != 0 && (f & 0x1000) != 0 && *(char **)(o + 0x1144) == target) {
                    *(char **)(o + 0x1144) = 0;
                }
            }
        }
    }
}

extern i32 g_unk00933cac;
extern i16 g_unk00934ad8;

// from lb1 gameapi/unk_00637650.cpp
i32 TagHasEntry(TagObj *obj) {
    if (g_unk00933cac != -1 && (obj->inner->def->flags & 0x80000) && g_unk00934ad8 != -1 && obj->list->entries[g_unk00934ad8] != 0) {
        return 1;
    }
    return 0;
}

void NewRumble(nupad_s *pad, f32 strength, i32 frames);
extern i32 g_unk00933cac;
extern i16 g_unk00934ad8;
extern "C" f32 AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
extern void (*g_unk00ad10a0)(char *);

// from lb1 gameapi/unk_00637650.cpp
i32 FUN_0060e3d0(char *obj, char *player) {
    if (!TagHasEntry((TagObj *)obj)) {
        return 0;
    }
    if (player != 0) {
        NewRumble(**(nupad_s ***)(player + 0x1114), 0.6f, 0);
    }
    *(u8 *)(obj + 0x9c5) = (u8)g_unk00933cac;
    *(i16 *)(obj + 0x9ba) = g_unk00934ad8;
    *(f32 *)(obj + 0x988) = AnimDuration(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
    *(u32 *)(obj + 0x9cc) &= 0xffffffbf;
    *(f32 *)(obj + 0x980) = 0.0f;
    if (g_unk00ad10a0 != 0) {
        g_unk00ad10a0(obj);
    }
    return 1;
}

extern i32 g_unk00933cac;
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 a);
extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" void Hint_SetComplete(i32 id);
extern i32 g_unk009369ec;
i32 FUN_0060e3d0(char *obj, char *player);

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060e4a0(char *obj, i32 flag) {
    if (g_unk00933cac != -1 && *(i8 *)(obj + 0x9c5) == g_unk00933cac) {
        i32 playing = 0;
        f32 *p = AnimPlaying((ANIMPACKET_s *)(obj + 8), *(i16 *)(obj + 0x9ba), 1, 0);
        if (p != 0) {
            f64 d = *p;
            if (AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50), *(i16 *)(obj + 0x9ba), 0) <= d) {
                playing = 1;
            }
        }
        f32 t = FRAMETIME + *(f32 *)(obj + 0x980);
        *(f32 *)(obj + 0x980) = t;
        if ((t >= *(f32 *)(obj + 0x988) && (*(i8 *)(obj + 0x9c5) = -1, !(*(u32 *)(obj + 0x9cc) & 0x40))) || playing) {
            i32 idx = *(i8 *)(obj + 0x24c);
            *(u32 *)(obj + 0x9cc) |= 0x40;
            ReleaseTakeOver((GameObject_s *)obj, 1);
            if (idx != -1) {
                char *pl = (char *)Player[idx];
                if (pl != 0 && LEGOCONTEXT_JUMP != -1 && *(i8 *)(pl + 0x9c5) == LEGOCONTEXT_JUMP) {
                    i32 a = *(u16 *)(pl + 0x5a);
                    char *q = *(char **)(pl + 0x54);
                    *(f32 *)(pl + 0x68) = NuSinApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0x58);
                    *(f32 *)(pl + 0x70) = NuCosApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0x58);
                    *(f32 *)(pl + 0x12b4) = 0.0f;
                    Hint_SetComplete(g_unk009369ec);
                }
            }
        }
    } else if (*(u8 *)(obj + 0x9c5) == 0xff && flag != 0) {
        FUN_0060e3d0(obj, *(char **)(obj + 0x1140));
    }
}

extern i32 g_unk009369ec;
extern i32 g_unk009369e4;
extern i32 g_unk009369e8;

// from lb1 gameapi/unk_00637650.cpp
// Whether a player on a takeover can use the sound effect *sfx.
i32 FUN_0060e600(i16 *sfx) {
    for (i32 i = 0; i < 8; i++) {
        char *obj = (char *)Player[i];
        if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80) && *(i32 *)(obj + 0x1140) != 0) {
            char *info = *(char **)(obj + 0x54);
            if (*(u32 *)(info + 4) & 0x40000000) {
                char *data = *(char **)(info + 0x24);
                if ((*(u32 *)(data + 0xf8) & 0x80000) && *sfx == g_unk009369ec) {
                    return 1;
                }
                if ((*(u32 *)(data + 0xfc) & 0x4) &&
                    (*sfx == g_unk009369e4 || (*sfx == g_unk009369e8 && (*(u32 *)(data + 0xf0) & 0x4000000)))) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x00
    i16 object_id;        // 0x0c
    i16 platform_id;      // 0x0e
    GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
    nugscn_s *scene; // 0x00
    i32 platform_count;
    CHARPLATFORM_s platforms[1];
};

extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" i32 CharIDFromName(char *name);
extern "C" void NuFParDestroy(NUFPAR *parser);

static void VuVecSet_0060e690(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0060e690(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0060e690(v, x, y, z, w);
}

// from lb1 gameapi/unk_00638f70.cpp
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
    world->char_platform_sys = NULL;
    if (world->scn140 == NULL) {
        return;
    }

    NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
    world->char_platform_sys = system;
    system->scene = world->scn140;
    world->char_platform_sys->platform_count = 0;

    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        if (NuStrICmp(parser->word_buf, "char_platform") != 0 || NuFParGetWord(parser) == 0) {
            continue;
        }

        system = world->char_platform_sys;
        CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
        platform->object_id = CharIDFromName(parser->word_buf);
        if (platform->object_id == -1 || NuFParGetWord(parser) == 0) {
            continue;
        }
        if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) == 0) {
            continue;
        }

        platform->platform_id = -1;
        platform->object = NULL;
        world->char_platform_sys->platform_count++;
    }

    NuFParDestroy(parser);
    if (world->char_platform_sys->platform_count > 0) {
        world->buf104.addr =
            (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) + (world->char_platform_sys->platform_count - 1) * sizeof(CHARPLATFORM_s) + 3) &
            ~3;
    } else {
        world->char_platform_sys = NULL;
    }
}

struct Unk639100Entry {
    char pad0[0xc];
    i16 id;
    i16 plat;
    GameObject_s *object;
};

struct Unk639100Sys {
    char pad0[4];
    i32 count;
    Unk639100Entry entries[1];
};

struct Unk639100Obj {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x1518 - 0x200];
    i16 plat;
    u8 pad151a[0x15b0 - 0x151a];
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only);

// from lb1 gameapi/unk_00638f70.cpp
void FUN_0060e820(Unk639100Sys *sys) {
    if (sys != 0) {
        Unk639100Obj *o = (Unk639100Obj *)Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags & 1) != 0) {
                o->plat = -1;
            }
        }
        i32 i = 0;
        if (i < sys->count) {
            Unk639100Entry *e = sys->entries;
            do {
                NuSpecialSetVisibility(e, 0);
                e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)e));
                e->object = 0;
                if (e->plat != -1) {
                    GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
                    if (g != 0) {
                        *(i16 *)((char *)g + 0x1518) = e->plat;
                        e->object = g;
                    }
                }
                i++;
                e++;
            } while (i < sys->count);
        }
    }
}

struct Unk6390d0Sys;

struct Unk6390d0Entry {
    u8 pad0[0xc - 0x0];
    i16 id;               // 0x0c
    i16 plat;             // 0x0e
    GameObject_s *object; // 0x10
};

struct Unk6390d0Sys {
    u8 pad0[0x4 - 0x0];
    i32 count;                 // 0x04
    Unk6390d0Entry entries[1]; // 0x08
};

extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f
    u8 pad1a0[0x1c2 - 0x1a0];
    i8 charplatform_locator; // 0x1c2

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1c3

    u8 wheel_pivot;     // 0x1c4
    u8 pad1c5;          // 0x1c5
    u8 phobias;         // 0x1c6
    u8 chatter_delay;   // 0x1c7
    i8 security_guard;  // 0x1c8
    i8 security_access; // 0x1c9
    i8 detonator_type;  // 0x1ca
    u8 layer_count;     // 0x1cb
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

extern void NuSpecialUpdate(nuhspecial_s *sp);

// from lb1 gameapi/unk_00638f40.cpp
void FUN_0060e8d0(Unk6390d0Sys *sys) {
    if (sys == 0) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        Unk6390d0Entry *e = &sys->entries[i];
        if (e->id == -1) {
            continue;
        }
        i32 vis = 0;
        GameObject_s *o = Obj;
        for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
            if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->b257 == 0 && o->platform_id == e->plat) {
                numtx_s *m = NuSpecialGetDrawMtx((nuhspecial_s *)e);
                if (m != 0) {
                    f32 *src;
                    if ((o->flags1310 & 0x10) && ((struct CHARACTERDATA *)o->p54)->game_character->charplatform_locator != -1 &&
                        ((struct CHARACTERMODEL_s *)o->p50)
                                ->points_of_interest[((struct CHARACTERDATA *)o->p54)->game_character->charplatform_locator] != 0) {
                        src = &(*(numtx_s(*)[20]) & o->locator_mtx)[((struct CHARACTERDATA *)o->p54)->game_character->charplatform_locator]
                                   .m00;
                    } else {
                        src = &(*(struct numtx_s *)&o->mtxb8).m00;
                    }
                    *m = *(numtx_s *)src;
                    f32 t = GameTimer.time_elapsed + GameTimer.time_elapsed;
                    if (t < 1.0f) {
                        m->m31 = m->m31 - (1.0f - t);
                    }
                    NuSpecialUpdate((nuhspecial_s *)e);
                }
                vis = 1;
                break;
            }
        }
        NuSpecialSetVisibility(e, vis);
    }
}

extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern void NuSpecialUpdate(nuhspecial_s *sp);

struct Unklb1x00638420Inner {
    char padb8[0xb8];
    f32 fb8;
    char padbc[0xc8 - 0xbc];
    f32 fc8;
};

struct Unk638900Ent {
    f32 x, m, y;
    f32 pad[13];
};

struct Unklb1x_638_900Tab {
    char pad0[0x14];
    i32 present[20];
};

struct Unklb1x_638_900World {
    char pad0[0x130];
    char *area;
    char pad134[0x2b04 - 0x134];
    char *items;
};
