// gameapi/unk_005c57b0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/ai/aisys_alloc.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00934774 = -1;
i32 g_unk00961718 = 1;
f32 g_unk00934828 = 0.02f;
i16 g_unk009349ec = -1;
i16 g_unk00961900 = -1;
i16 g_unk00961904 = -1;

struct Unklb1x_5e2_2c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unklb1x_5e2_2c0 {
    char pad0[0x3ec];
    i32 f3ec;
    u8 f3f0;
    char pad1[0x15d0 - 0x3f1];
    Unklb1x_5e2_2c0Inner *inner;
};

struct Unk5e2220Entry {
    i32 id;

    union {
        char pad[8];
        i32 target;
    };

    u8 b0c;
    u8 b0d;
    char pad0e[6];
};

struct Unk5c58f0Table {
    i16 f0;
    i16 count;
    Unk5e2220Entry *entries;
};

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

struct Unk5e20e0Buf {
    u16 count;
    void *data;
};

Unk5e20e0Buf *FUN_005c57b0(void *cursor, void *end, i32 n) {
    Unk5e20e0Buf *b = 0;
    if (n != 0) {
        b = (Unk5e20e0Buf *)AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, 8);
        if (b != 0) {
            b->data = AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, n * 20);
            if (b->data != 0) {
                b->count = (u16)n;
            }
        }
    }
    return b;
}

#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gamepads_unk.h"

struct Unk5e2130Buf {
    u16 pad0;
    i16 count;
    void *data;
};

extern "C" void (*AIPathCnxHelperSysInitFn)(void *);
struct WORLDINFO_s;

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b) {
    if (b != 0) {
        if (b->count != 0) {
            memset(b->data, 0, b->count * 20);
            b->count = 0;
        }
        if (AIPathCnxHelperSysInitFn != 0) {
            AIPathCnxHelperSysInitFn(ctx);
        }
    }
}

Unk5e2220Entry *FUN_005c5850(Unk5c58f0Table *t, i32 id, u8 b, i32 c, u8 d) {
    Unk5e2220Entry *helper = NULL;
    if (t != NULL) {
        if (t->count < t->f0 && id != 0) {
            Unk5e2220Entry *existing = t->entries;
            i32 index;
            for (index = 0; index < t->count; ++index, ++existing) {
                if (existing->id == id && d == existing->b0d && c == existing->target) {
                    if (existing->b0c != b) {
                        existing->b0c = 0xff;
                    }
                    return existing;
                }
            }
            helper = &t->entries[t->count];
            t->count++;
            helper->id = id;
            helper->b0c = b;
            helper->target = c;
            helper->b0d = d;
        }
    }
    return helper;
}

Unk5e2220Entry *FUN_005c58f0(Unk5c58f0Table *t, Unklb1x_5e2_2c0 *p, i32 id, u8 a, u8 b, Unk5e2220Cb cb) {
    if (id == 0 && p != 0) {
        id = p->f3ec;
        a = p->f3f0;
    }
    if (t != 0 && id != 0) {
        Unk5e2220Entry *e = t->entries;
        for (i32 i = 0; i < t->count; i++, e++) {
            if (e->id == id && (e->b0c == 0xff || e->b0c == a) && b == e->b0d) {
                if (cb == 0 || !cb(e, p, id, a, b)) {
                    return e;
                }
            }
        }
    }
    return 0;
}

struct Unk5e22c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unk5e22c0 {
    u8 pad0[0x3ec - 0x0];
    i32 f3ec;
    u8 f3f0;
    u8 pad3f1[0x1530 - 0x3f1];
    Unk5e22c0Inner *inner;
};

// from lb1 gameapi/unk_005e20c0.cpp
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v) {
    Unk5e22c0 *p = (Unk5e22c0 *)p_;
    Unk5e22c0Inner *in = p->inner;
    if (in != 0 && p->f3ec == in->id && (in->b0c == 0xff || p->f3f0 == in->b0c)) {
        return v == in->b0d;
    }
    return 0;
}

struct LedgeObj_s {
    u8 gap0[0x5c - 0x0];
    nuvec_s position;
    u8 gap68[0x80 - 0x68];
    nuvec_s collision_position;
    u8 gap8c[0x194 - 0x8c];
    f32 upper_y;
    u8 gap198[0x1dc - 0x198];
    f32 radius;
    u8 gap1e0[0x224 - 0x1e0];
    f32 roof_height;
    u8 gap228[0x8a8 - 0x228];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    signed char surface;
    u8 gap8c1[0x151c - 0x8c1];
    u8 contact_count;
    u8 pad151d[0x1520 - 0x151d];
};

struct ClimbType_s {
    u32 flags;
    char pad[24];
};
extern struct TERRSURFACE_s SurfaceTypes[32];
// The terrain code addresses the surface flags on their own (0x009623cc).
#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)
i32 RotDiff(u16 current, u16 target);
f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern f32 g_unk0081dfe4;
extern "C" NUVEC ShadNorm;

static void VuVecSet_005c5aa0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_005c5aa0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_005c5aa0(v, x, y, z, w);
}

// from lb1 gameapi/unk_005e23d0.cpp
static i32 LedgeTerrain_Attach(LedgeObj_s *object, u16 facing, nuvec_s *position, u16 *wall_angle) {
    if (object->contact_count == 0) {
        return 0;
    }
    if (object->surface >= 0 && object->surface < 32 && (((u32(*)[7])ClimbTypes)[object->surface][4] & 0x581) != 0) {
        return 0;
    }
    if (object->contact_position.y <= object->collision_position.y - (f64)0.05f) {
        return 0;
    }
    if (NuFabs(object->contact_normal.y) > NuSinApprox(0x6000)) {
        return 0;
    }
    *wall_angle = NuAtan2D(object->contact_normal.x, object->contact_normal.z);
    if (abs(RotDiff(facing, *wall_angle)) < 0x4000) {
        return 0;
    }
    u16 inward = *wall_angle + 0x8000;
    f32 distance = object->radius + g_unk00934828;
    position->x = NuSinApprox(inward) * distance + object->position.x;
    position->y = object->upper_y;
    position->z = NuCosApprox(inward) * distance + object->position.z;
    f32 height = GameShadow(0, position, g_unk0081dfe4, -1);
    if (height == 2000000.0f || ShadNorm.y < NuSinApprox(0x4aaa)) {
        return 0;
    }
    f32 difference = position->y - height;
    if (difference > (f64)0.025f || difference < (f64)-0.1f) {
        return 0;
    }
    if (object->roof_height != 2000000.0f && height > object->roof_height) {
        return 0;
    }
    position->y = height;
    return 1;
}

extern i32 g_unk00960490;
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
extern u32 g_unk0095f728;
void FUN_005cf760(char *obj, i32 type, i32 sfx);
extern i16 g_unk009618f4;
extern f32 FRAMETIME;
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 AnimSpeedZ(struct CHARACTERMODEL_s *model, i32 animation);
extern i16 g_unk009618fc;
extern i32 g_unk00960494;
extern i32 g_unk0096049c;
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

// from lb1 gameapi/unk_005e23d0.cpp
void FUN_005c5cb0(GameObject_s *object) {
    nuvec_s position;
    u16 wall_angle;
    if (g_unk00960490 == -1) {
        return;
    }
    GameObject_s *o = object;
    if (o->b9db == g_unk00960490 && !(o->b1fc & 0x80) && o->use_action != 6) {
        o->b9db = -1;
    }
    if (o->b9db == g_unk00960490) {
        f32 travelled;
        u16 input;
        u16 sideways;
        f32 push;
        f32 threshold;
        f32 speed;
        nuvec_s offset;
        if (o->b1fc & 0x80) {
            GameObjectSetCanUse(object, 0, 6, 0, 1.0f);
        }
        if (o->p112c->buttons_pressed & g_unk0095f728) {
            FUN_005cf760((char *)o, 0, -1);
            o->flags1310 |= 0x4000;
            f32 ledge_height = (*(nuvec_s *)((u8 *)(o) + 0x94c)).y;
            f32 start_height = (*(f32 *)((u8 *)(o) + 0x990));
            f32 height = ledge_height + (f64)0.1f - start_height;
            if (height > 0.0f) {
                o->velocity.y = NuFsqrt((*(f32 *)((u8 *)(o->p54->p24) + 0x60)) * -2.0 * height);
            }
            return;
        }
        if (o->b24d & 2) {
            o->b9db = -1;
            return;
        }
        if (o->b9d9 != 0 || o->s9d0 != g_unk009618f4 || AnimPlaying((ANIMPACKET_s *)&o->anim_packet, o->s9d0, 1, 0) != 0) {
            o->f98c += FRAMETIME;
        }
        if (o->b9d9 == 0 && o->f98c >= o->f988) {
            o->b9d9 = 1;
        }
        if (LedgeTerrain_Attach((LedgeObj_s *)o, o->facing_angle, &position, &wall_angle) != 0) {
            *(u16 *)&o->facing_angle = wall_angle + 0x8000;
            f32 x = (*(nuvec_s *)((u8 *)(o) + 0x94c)).x;
            f32 z = (*(nuvec_s *)((u8 *)(o) + 0x94c)).z;
            o->v958 = position;
            (*(nuvec_s *)((u8 *)(o) + 0x94c)).x = o->position.x;
            (*(nuvec_s *)((u8 *)(o) + 0x94c)).y = position.y;
            (*(nuvec_s *)((u8 *)(o) + 0x94c)).z = o->position.z;
            o->f998 = 0.25f;
            x = (*(nuvec_s *)((u8 *)(o) + 0x94c)).x - x;
            z = (*(nuvec_s *)((u8 *)(o) + 0x94c)).z - z;
            travelled = NuFsqrt(x * x + z * z);
        } else {
            o->f998 -= FRAMETIME;
            if (o->f998 <= 0.0f) {
                o->b9db = -1;
                return;
            }
            travelled = 0.0f;
        }
        if (o->b9d9 == 0) {
            return;
        }
        if (o->p112c->input_magnitude > 0.0f) {
            input = GamePad_InputAngle(object, (GAMEPAD_s *)o->p112c);
            sideways = o->facing_angle + 0x4000;
            push = PushingTowardsAngle(input, sideways);
            threshold = NuSinApprox(0x6aaa);
            if (push > threshold) {
                if (g_unk00961904 != -1 && ((void **)o->p50->p0c)[g_unk00961904] != 0) {
                    o->s9d0 = g_unk00961904;
                    speed = NuFabs(AnimSpeedZ((CHARACTERMODEL_s *)o->p50, o->s9d0));
                } else {
                    if (g_unk00961718 != 0) {
                        return;
                    }
                    speed = 0.5f;
                }
            } else if (push < -threshold) {
                if (g_unk00961900 != -1 && ((void **)o->p50->p0c)[g_unk00961900] != 0) {
                    o->s9d0 = g_unk00961900;
                    speed = -NuFabs(AnimSpeedZ((CHARACTERMODEL_s *)o->p50, o->s9d0));
                } else {
                    if (g_unk00961718 != 0) {
                        return;
                    }
                    speed = -0.5f;
                }
            } else {
                o->s9d0 = g_unk009618fc;
                speed = 0.0f;
            }
            if (speed == 0.0f) {
                return;
            }
            if (g_unk00961718 != 0 && AnimPlaying((ANIMPACKET_s *)&o->anim_packet, o->s9d0, 1, 0) == 0) {
                return;
            }
            if (speed < 0.0f) {
                travelled = -travelled;
            }
            offset.x = NuSinApprox(sideways) * (FRAMETIME * speed + travelled);
            offset.y = 0.0f;
            offset.z = NuCosApprox(sideways) * (FRAMETIME * speed + travelled);
            NuVecAdd(&(*(nuvec_s *)((u8 *)(o) + 0x94c)), &(*(nuvec_s *)((u8 *)(o) + 0x94c)), &offset);
            NuVecAdd(&o->v958, &o->v958, &offset);
        } else {
            o->s9d0 = g_unk009618fc;
        }
        return;
    }
    if (o->b24d != 0 || !(o->velocity.y <= 0.0f)) {
        return;
    }
    if (g_unk00961718 != 0 && (g_unk009618fc == -1 || ((void **)o->p50->p0c)[g_unk009618fc] == 0)) {
        return;
    }
    if (o->b9db != -1 && !(g_unk00960494 != -1 && o->b9db == g_unk00960494) &&
        !(g_unk0096049c != -1 && o->b9db == g_unk0096049c && o->f98c >= (f64)0.1f)) {
        return;
    }
    if (!(o->b1fc & 0x80) && o->use_action != 6) {
        return;
    }
    if (!(o->p112c->input_magnitude > 0.0f)) {
        return;
    }
    if (LedgeTerrain_Attach((LedgeObj_s *)o, GamePad_InputAngle(object, (GAMEPAD_s *)o->p112c), &position, &wall_angle) == 0) {
        return;
    }
    o->b9db = g_unk00960490;
    o->velocity = v000;
    o->f98c = 0.0f;
    o->b9d9 = 0;
    if (g_unk009618f4 != -1 && ((void **)o->p50->p0c)[g_unk009618f4] != 0) {
        o->s9d0 = g_unk009618f4;
        o->f988 = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
    } else {
        o->s9d0 = g_unk009618fc;
        o->f988 = 0.1f;
        ResetAnimPacket((ANIMPACKET_s *)&o->anim_packet, o->s9d0);
    }
    (*(nuvec_s *)((u8 *)(o) + 0x94c)).x = o->position.x;
    (*(nuvec_s *)((u8 *)(o) + 0x94c)).y = position.y;
    (*(nuvec_s *)((u8 *)(o) + 0x94c)).z = o->position.z;
    *(u16 *)&o->facing_angle = wall_angle + 0x8000;
    o->v958 = position;
    o->f998 = 0.25f;
}

i32 Unk_InlineUser_005c5ac0(LedgeObj_s *object, u16 facing, nuvec_s *position, u16 *wall_angle) {
    return LedgeTerrain_Attach(object, facing, position, wall_angle);
}

struct Unk005c6330Obj {
    u8 pad0[0x5a - 0x0];
    u16 angle;
    u8 pad5c[0x190 - 0x5c];
    f32 f190, f194, f198;
    u8 pad19c[0x94c - 0x19c];
    f32 f94c, f950, f954;
    u8 pad958[0x13a4 - 0x958];
    f32 f13a4, f13a8, f13ac;
};

// from lb1 gameapi/unk_005e23d0.cpp
i32 FUN_005c6330(Unk005c6330Obj *o) {
    o->f13a4 = (NuSinApprox(o->angle) * g_unk00934828 + o->f94c - o->f190) * 10.0;
    o->f13ac = (NuCosApprox(o->angle) * g_unk00934828 + o->f954 - o->f198) * 10.0;
    o->f13a8 = (o->f950 - o->f194) * 10.0;
    return 1;
}
