// gameapi/losehat_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/anim_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 NuAngSub(i32 a, i32 b);

void PartRandomizeSeedsUnk(char *p);

void FUN_00490920(char *p) {
    *(u32 *)(p + 0x10c) |= 0x80;
    PartRandomizeSeedsUnk(p);
    i32 ang = NuAngSub(0xa000, qrand() / 4);
    f32 *v = (f32 *)(p + 0x80);
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
    f64 q = 0.25;
    ((f32 *)(p + 0x80))[0] *= q;
    *(u32 *)(p + 0x1c0) = 0;
    *(f32 *)(p + 0x88) *= q;
    *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

struct HatPartHit {
    u8 pad0[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0xe4 - 0x3c];
    f32 radius; // 0xe4
    u8 pade8[0x148 - 0xe8];
    u32 flags; // 0x148
};
extern "C" struct TERRAIN_SET *CurTerr;
extern i32 g_unk009605a0;
extern GameObject_s *Player[8];
i32 ObjLandReady(GameObject_s *obj);
extern u32 g_unk00933130;
extern i16 g_unk00961a60;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
extern i16 ClimbDefault;
void LoseHat(GameObject_s *object);
struct KpObj;
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode, f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp,
                  u8 arg28);
extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a95800;
extern char *txt_UNKNOWN;
struct Unk62c8e0Rgb;
extern Unk62c8e0Rgb g_unk00960694[];
static f32 NuSinApprox(i32 angle);
struct GAMEMESSAGE_s;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// from lb1 gameapi/losehat_unk.cpp
// Loose hat update: a player standing under it and facing it picks it up.
void FUN_004909c0(void *vp) {
    HatPartHit *p = (HatPartHit *)vp;
    GameObject_s *other = 0;
    i32 found = 0;
    if (p->pos.y < *(i32 *)((char *)CurTerr + 0x1bac) - 5.0) {
        p->flags &= ~1;
    }
    if ((p->flags & 2)) {
        for (i32 i = 0; i < 8; i++) {
            GameObject_s *obj = Player[i];
            if (obj != 0 && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) && obj->b257 == 0 && (obj->flags1fc & 0x80) && obj->b24d != 0 &&
                ObjLandReady((GameObject_s *)obj)) {
                nuvec_s delta;
                f32 dist = NuVecXZDistSqr(&p->pos, &obj->v80, &delta);
                f32 range = obj->radius + p->radius + 0.2f;
                if (dist < range * range) {
                    nuvec_s forward;
                    NuVecRotateY(&forward, &v001, (u16)obj->facing_angle);
                    if (delta.x * forward.x + delta.z * forward.z > 0.0 && (obj->p112c->buttons_pressed & g_unk00933130)) {
                        found = 1;
                    }
                    if (found) {
                        obj->b9db = 0x61;
                        obj->b9d8 = 0;
                        obj->techno = (TECHNO_s *)p;
                        obj->s9d0 = 0x19e;
                        f32 t = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
                        obj->f98c = t;
                        if (t <= 0.0f) {
                            obj->f98c = 0.5f;
                        }
                        if (obj->hat != 0) {
                            LoseHat(obj);
                        } else {
                            i32 locator = ((i8 *)obj->p54->p24)[0x19f];
                            if (locator != -1) {
                                FUN_005f83e0((KpObj *)obj, locator, -1, 1, 0.0f, 0, 0, 0.0f, 0x41);
                            }
                        }
                    } else {
                        other = obj;
                    }
                }
            }
        }
        if (other != 0 && (p->flags & 1)) {
            ADDGAMEMSG msg = AddGameMsg_Default;
            msg.text = g_unk00a95800 ? g_unk00a95800 : txt_UNKNOWN;
            msg.scale = 2.0f;
            msg.position = &p->pos;
            msg.flags = 0x87;
            msg.b4f = 4;
            if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 && (Player[1]->flags1fc & 0x80)) {
                msg.b4f = (other->b24c ? 2 : 8) | 4;
            }
            msg.red = ((u8(*)[3])g_unk00960694)[other->b24c][0];
            msg.green = ((u8(*)[3])g_unk00960694)[other->b24c][1];
            msg.blue = ((u8(*)[3])g_unk00960694)[other->b24c][2];
            msg.alpha = (u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0)) * 48.0 + 80.0);
            AddGameMsg(&msg);
        }
    }
}

struct HatPartDraw {
    u8 pad0[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x148 - 0x3c];
    u32 flags;    // 0x148
    u32 hasLight; // 0x14c
    u8 special[0x21a - 0x150];
    u8 f21a;
};

extern "C" i32 PartDraw_Flickerer(PART_s *part);
extern "C" PART_s *Part;
void SetLevelLights(void *set, f32 scale);
extern f32 g_unk00938994[];
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern i32 g_unk0093620c;
struct GAMECAMERA_s;
extern "C" GAMECAMERA_s *GameCam;

// from lb1 gameapi/losehat_unk.cpp
// Part draw callback: lights the part, draws its special, and draws the
// level object marker rotating beside it.
i32 FUN_00490e00(HatPartDraw *p) {
    numtx_s m;
    f32 sign;
    i32 r = PartDraw_Flickerer((PART_s *)p);
    if (r != 0 && (p->flags & 2) != 0 && (p->f21a & 0x20) != 0) {
        p->flags &= ~0x200;
        if (p->hasLight != 0) {
            u16 t;
            u32 idx = (u32)((char *)p - ((char *)Part)) / 0x250;
            m = *(numtx_s *)p;
            SetLevelLights(WORLD->rtl_set, g_unk00938994[(i32)(idx & 3)]);
            if (NuSpecialDrawAt((nuhspecial_s *)p->special, &m) != 0) {
                p->flags |= 0x600;
                if (g_unk0093620c != -1 && WORLD->lev_objs[g_unk0093620c].active != 0) {
                    sign = (idx & 1) ? 1.0f : -1.0f;
                    t = (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0);
                    i32 ang = (i32)((((i32)(idx & 3) << 14) - t) * sign);
                    NuMtxSetRotationZ(&m, ang);
                    NuMtxMulR(&m, &m, (numtx_s *)((u8 *)GameCam + 0xb8));
                    NuMtxTranslate(&m, &p->pos);
                    NuSpecialDrawAt(&WORLD->lev_objs[g_unk0093620c].special, &m);
                }
            }
            SetLevelLights(WORLD->rtl_set, 1.0f);
        }
        r = 0;
    }
    return r;
}

struct HatPartView {
    char pad0[0x100];
    f32 f100;
    char pad104[0x240 - 0x104];
    u32 f240;
};

struct HatObjView {
    u8 pad0[0x8 - 0x0];
    char packet[0x50 - 8];
    void *model;
    u8 pad54[0x980 - 0x54];
    f32 timer;
    u8 pad984[0x9a8 - 0x984];
    HatPartView *part;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 anim;
    u8 pad9bc[0x9c2 - 0x9bc];
    unsigned char flag;
    u8 pad9c3[0x9c5 - 0x9c3];
    signed char slot;
    u8 pad9c6[0x14d8 - 0x9c6];
    u32 f14d8;
};

struct HatAddPart {
    void *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc_0;
    u32 padc_1;
    f32 f14;
    f32 f18;
    f32 gravity;
    u32 pad20;
    char *special;
    u32 pad28;
    u32 flags;
    u32 pad30_0;
    u32 pad30_1;
    u32 pad30_2;
    void (*f3c)(void *);
    void (*f40)(void *);
    u32 pad44;
    void (*f48)(void *);
    u32 pad4c;
    void (*f50)(void *);
    u32 pad54;
    void (*f58)(void *);
    u32 pad5c_0;
    u32 pad5c_1;
    u32 pad5c_2;
    u32 pad5c_3;
    u32 pad5c_4;
    u32 pad5c_5;
    u32 pad5c_6;
    u32 pad5c_7;
    u32 pad5c_8;
    u32 pad5c_9;
    u32 pad5c_10;
    u32 pad5c_11;
    u32 pad5c_12;
    u32 pad5c_13;
    u32 pad5c_14;
    u32 pad5c_15;
    f32 time_step;
    u32 owner_byte;
    u32 pada4_0;
    u32 pada4_1;
    u32 pada4_2;
    u32 pada4_3;
    u32 pada4_4;
    u32 pada4_5;
    u32 pada4_6;
    u32 pada4_7;
    u32 pada4_8;
    u32 pada4_9;
    u32 pada4_10;
    u32 pada4_11;
    u8 fd4;
    u8 padd5a;
    u8 padd5b;
    u8 padd5c;
};

extern "C" AddPartParams Default_ADDPART;
extern "C" f32 FRAMETIME;
void FUN_004909c0(void *);
extern "C" void PartStop_Flickerer(PART_s *part);
i32 FUN_00490e00(HatPartDraw *p);
extern "C" void PartImpact_Brick(PART_s *part);
extern "C" void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *p);

// from lb1 gameapi/losehat_unk.cpp
void Unk00491050(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
    HatObjView *o = (HatObjView *)object;
    nuvec_s dir;
    if (mtx == 0 || o == 0 || o->f14d8 == 0) {
        return;
    }
    if (vel == 0) {
        dir.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 1.0f;
        NuVecRotateZ(&dir, &dir, qrand());
        NuVecRotateX(&dir, &dir, qrand());
        vel = &dir;
    }
    HatAddPart params = (*(HatAddPart *)&Default_ADDPART);
    params.f14 = 0.1f;
    params.f18 = 0.1f;
    params.gravity = -5.0f;
    params.matrix = mtx;
    params.velocity = vel;
    params.flags = 0x42d2;
    params.special = *(char **)(o->f14d8 + 0x24) + 0x14;
    params.time_step = FRAMETIME;
    params.f48 = (void (*)(void *))FUN_004909c0;
    params.owner_byte = *(u8 *)((char *)o + 0x259);
    params.fd4 = 0x22;
    params.f50 = ((void (*)(void *))PartStop_Flickerer);
    params.f58 = (void (*)(void *))FUN_00490e00;
    params.f3c = ((void (*)(void *))PartImpact_Brick);
    params.f40 = (void (*)(void *))PartCollide_3D;
    char *r = (char *)AddPart((AddPartParams *)&params);
    if (r != 0) {
        *(u32 *)(r + 0x240) = o->f14d8;
    }
}

void KillPart(PART_s *part, i32 reason);

// from lb1 gameapi/losehat_unk.cpp
void HatTimerUpdate(GameObject_s *o_) {
    HatObjView *o = (HatObjView *)o_;
    if (o->slot != 0x61) {
        return;
    }
    o->timer = o->timer - FRAMETIME;
    if (o->part != 0) {
        o->part->f100 = 5.0f;
    }
    f32 a = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 0);
    f32 b = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 1);
    f32 *p = AnimPlaying((ANIMPACKET_s *)o->packet, o->anim, 1, 0);
    if ((a > 1.0f && p != 0 && *p >= a) || o->timer <= 0.0f) {
        if (o->part != 0) {
            o->f14d8 = o->part->f240;
            KillPart((PART_s *)o->part, 2);
            o->part = 0;
        }
        if (o->timer <= 0.0f) {
            o->slot = -1;
        }
    }
    if (o->flag == 0) {
        if (b > 1.0f && p != 0 && *p >= b) {
            o->flag = 1;
        }
    }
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

f32 Unk_InlineUser_00491370(i32 angle) {
    return NuSinApprox(angle);
}

extern u32 g_unk009207e0;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x630];       // 0x000
    f32 custom_aspect;     // 0x630

    f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
    switch (g_unk009207e0) {
        case 0:
            return 4.0f / 3.0f;
        case 1:
            return 16.0f / 9.0f;
        case 2:
            return 1.6f;
        case 3:
            return custom_aspect;
        default:
            return 4.0f / 3.0f;
    }
}
