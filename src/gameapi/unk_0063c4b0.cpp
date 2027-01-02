// gameapi/unk_0063c4b0.cpp: ported from lb1.
#include "lb1/nu2api/numath/numtx_api.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0093a0e4 = 0.4f;
f32 g_unk0093a0e8 = 0.7f;
i32 flock_gizmotype_id = -1;

void GizFlock_Config_anim_speed(struct nufpar_s *);

struct NUFPCOMJMP {
    char *keyword;
    void (*callback)(struct nufpar_s *parser);
};

NUFPCOMJMP g_unk0093a198[2] = {{"anim_speed", GizFlock_Config_anim_speed}, {0}};

struct Unk663db0Entry {
    void *key;
    char pad[0x34];
};

extern Unk663db0Entry lbl_00ad2da8[4];

#include <string.h>
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/gameapi/ai/ai_types.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

void FUN_0063c4b0(void) {
    memset(lbl_00ad2da8, 0, 0xe0);
}
struct nuhspecial_s;

i32 ActionFromName(const char *name);

extern "C" int NuStrCmp(const char *a, const char *b);

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);
extern const char g_str0081e3b1[];

struct Unk663930Elem {
    char pad0[4];
    char special[0x1c]; // 0x04
    u16 flags;          // 0x20
    char pad22[6];
};

struct Unk63c4d0Scene {
    char pad0[8];
    u8 count; // 0x08
    char pad9[0x24 - 9];
    Unk663930Elem *elems; // 0x24
};

struct Unk63c4d0Ref {
    char pad0[0x34];
    Unk63c4d0Scene *scene;
};

struct Unk63c4d0Vec {
    u32 x, y, z;
};

struct Unk663930Entry {
    Unk63c4d0Ref *key;   // 0x00
    Unk63c4d0Ref *other; // 0x04
    char pad8[8];
    f32 rangeSqr;     // 0x10
    void *special;    // 0x14
    i32 action0;      // 0x18
    i32 action1;      // 0x1c
    i32 action2;      // 0x20
    u8 b24;           // 0x24
    u8 b25;           // 0x25
    u16 w26;          // 0x26
    u8 b28;           // 0x28
    char pad29[3];    //
    Unk63c4d0Vec off; // 0x2c
};

void Unk_0063c4d0(Unk63c4d0Ref *key, Unk63c4d0Ref *other, const char *name, const char *a0, const char *a1, const char *a2,
                  Unk63c4d0Vec *off, i16 w, f32 range, u8 b) {
#define T ((Unk663930Entry *)lbl_00ad2da8)
    for (i32 i = 0; i < 4; i++) {
        if (T[i].key == 0) {
            T[i].key = key;
            if (other != 0) {
                T[i].other = other;
                for (i32 j = 0; j < T[i].other->scene->count; j++) {
                    T[i].other->scene->elems[j].flags |= 8;
                }
            }
            T[i].b24 = 1;
            T[i].b25 = 0;
            T[i].b28 = b;
            T[i].action0 = ActionFromName(a0);
            T[i].action1 = ActionFromName(a1);
            T[i].action2 = ActionFromName(a2);
            T[i].w26 = w;
            T[i].off = *off;
            T[i].rangeSqr = range * range;
            Unk63c4d0Scene *scene = T[i].key->scene;
            if (NuStrCmp(name, g_str0081e3b1) != 0) {
                for (i32 j = 0; j < scene->count; j++) {
                    if (NuSpecialExistsFn((nuhspecial_s *)scene->elems[j].special) &&
                        NuStrCmp(NuSpecialGetName((nuhspecial_s *)scene->elems[j].special), name) == 0) {
                        T[i].special = scene->elems[j].special;
                        break;
                    }
                }
            }
            if (T[i].special == 0) {
                T[i].special = scene->elems[0].special;
            }
            return;
        }
    }
#undef T
}

struct Unk663ad0Obj {
    u8 pad0[0x5c - 0x0];
    nuvec_s pos;
    u8 pad68[0xa8 - 0x68];
    f32 fa8;
    u8 padac[0x17c - 0xac];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x1dc - 0x18c];
    f32 f1dc;
    u8 pad1e0[0x259 - 0x1e0];
    u8 b259;
    u8 pad25a[0x1488 - 0x25a];
    f32 f1488;
};

extern char *g_unk00a90270;
extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s;
extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

// from lb1 gameapi/unk_00663840.cpp
void FUN_0063c670(Unk663ad0Obj *obj, f32 scale, f32 intensity) {
    nuvec_s v;
    f32 s;
    u16 a;
    ADDGAMEMSG msg;
    char buf[128];
    v = obj->pos;
    u8 b = obj->b259;
    v.y = obj->f1488 * obj->fa8 + obj->pos.y + (obj->f188 - obj->f17c);
    s = obj->f1dc * 0.05f;
    b &= 7;
    a = (u16)(b << 13);
    v.x = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) + a) * s + v.x;
    v.y = s * 0.75 * NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) / 1.174f * 65536.0) + a) + v.y;
    v.z = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f * 65536.0) + a) * s + v.z;
    NuStrCpy(buf, g_unk00a90270);
    msg = AddGameMsg_Default;
    msg.scale = scale;
    msg.text = buf;
    msg.position = &v;
    msg.alpha =
        (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 24.0 + 104.0) * intensity);
    msg.flags = 0x1083;
    msg.b4f = 4;
    AddGameMsg(&msg);
}

struct Unklb1x_663_d70Obj {
    u8 pad0[0x9c5 - 0x0];
    u8 b9c5;
};

struct Unk663d70Entry {
    void *key; // 0x00
    char pad4[4];
    Unklb1x_663_d70Obj *owner; // 0x08
    f32 fc;                    // 0x0c
    char pad10[0x24 - 0x10];
    u8 b24; // 0x24
    char pad25[0x38 - 0x25];
};

extern Unk663db0Entry lbl_00ad2da8[4];

// from lb1 gameapi/unk_00663840.cpp
void FUN_0063c910(void *key) {
    Unk663d70Entry *entries = (Unk663d70Entry *)lbl_00ad2da8;
    for (i32 i = 0; i < 4; i++) {
        if (entries[i].key == key) {
            if (entries[i].owner != 0) {
                entries[i].owner->b9c5 = 0xff;
            }
            entries[i].fc = 0.0f;
            entries[i].owner = 0;
            entries[i].key = 0;
            entries[i].b24 = 0;
        }
    }
}

struct Unklb1x_663_ad0Obj {
    char pad0[0x5c];
    nuvec_s pos;
    char pad68[0xa8 - 0x68];
    f32 fa8;
    char padac[0x17c - 0xac];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1dc - 0x18c];
    f32 f1dc;
    char pad1e0[0x259 - 0x1e0];
    u8 b259;
    char pad25a[0x1524 - 0x25a];
    f32 f1524;
};

Unk663db0Entry *FUN_0063c950(void *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_00ad2da8[i].key == key) {
                return &lbl_00ad2da8[i];
            }
        }
    }
    return 0;
}

struct Unk663df0Entry {
    char pad0[8];
    void *key;
    char pad[0x2c];
};
struct GameObject_s;

Unk663db0Entry *RideObject_FindByObj(GameObject_s *key) {
    i32 i;
    if (key != 0) {
        for (i = 0; i < 4; i++) {
            if (((Unk663df0Entry *)lbl_00ad2da8)[i].key == key) {
                return &lbl_00ad2da8[i];
            }
        }
    }
    return 0;
}

struct Unk63c9d0Id {
    i16 pad0;
    u16 val;
};

struct Unk63c9d0Node {
    Unk63c9d0Node *next;
    char pad4[0x20];
    Unk63c9d0Id *id;
};

struct Unk63c9d0Mid {
    char pad0[0x24];
    Unk63c9d0Node *list;
};

struct Unk63c9d0Ref {
    char pad0[0x34];
    Unk63c9d0Mid *mid;
};

struct Unk663e30Ent {
    Unk63c9d0Ref *ref;
    char pad4[4];
    int f8;
    char padc[0x18];
    char f24;
    char f25;
    char pad26[0x12];
};

struct Unk63c9d0Obj {
    char pad0[0x24a];
    u16 id;
};

Unk663db0Entry *RideObject_FindAvailable(Unk63c9d0Obj *obj, int flag) {
    int i;
    for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_00ad2da8)[i]
        if (E.ref && E.f24 == 1 && E.f8 == 0) {
            Unk63c9d0Node *n = E.ref->mid->list;
            if (n) {
                u16 id = obj->id;
                do {
                    if ((i16)id != -1 && id == n->id->val) {
                        if (flag == 0 || E.f25 != 0) {
                            return &lbl_00ad2da8[i];
                        }
                    }
                    n = n->next;
                } while (n);
            }
        }
    }
    return 0;
}

struct Ent0063ca60 {
    void *key;
    char pad4[4];
    void *owner;
    char pad0c[0x14 - 0xc];
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Obj0063ca60 {
    u8 pad0[0x5c - 0x0];
    nuvec_s p5c;
    u8 pad68[0x80 - 0x68];
    nuvec_s p80;
    u8 pad8c[0x980 - 0x8c];
    f32 f980;
    u8 pad984[0x9a8 - 0x984];
    void *f9a8;
    u8 pad9ac[0x9c3 - 0x9ac];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    char b9c5;
    u8 pad9c6[0x1560 - 0x9c6];
    nuvec_s p1560;
};

extern Unk663db0Entry lbl_00ad2da8[4];

struct Unk664920Mtx {
    char pad0[0x30];
    f32 x, y, z;
};

extern i32 g_unk00933d0c;
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

// from lb1 gameapi/unk_00663840.cpp
Ent0063ca60 *FUN_0063ca60(Obj0063ca60 *obj, void *key) {
    i32 i = 0;
    Ent0063ca60 *e = (Ent0063ca60 *)lbl_00ad2da8;
#define A ((Ent0063ca60 *)lbl_00ad2da8)
    for (; (i32)e < (i32)(A + 4); e++, i++) {
        if (e->key != 0 && e->owner == 0 && key == e->key) {
            Unk664920Mtx *m;
            obj->b9c5 = g_unk00933d0c;
            obj->f9a8 = A[i].key;
            obj->f980 = 0.0f;
            obj->b9c3 = 2;
            m = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)A[i].special);
            obj->p1560.x = obj->p5c.x = obj->p80.x = A[i].off.x + m->x;
            obj->p1560.y = obj->p5c.y = obj->p80.y = A[i].off.y + m->y;
            obj->p1560.z = obj->p5c.z = obj->p80.z = A[i].off.z + m->z;
            A[i].owner = obj;
            return &A[i];
#undef A
        }
    }
    return 0;
}

struct Unklb1x_663_fb0Obst {
    char pad0[0x34];

    struct {
        char pad0[0x18];
        i32 f18;
    } *p34;
};

struct Unklb1x_663_fb0Pad {
    char pad0[4];
    u32 f4;
    u32 f8;
};

struct Unklb1x_663_fb0Obj {
    char pad0[0x5c];
    nuvec_s p5c;
    char pad68[0x80 - 0x68];
    nuvec_s pos;
    char pad8c[0xa8 - 0x8c];
    f32 fa8;
    char padac[0x1fc - 0xac];
    u32 flags1fc;
    char pad200[0x24c - 0x200];
    i8 b24c;
    char pad24d[0x98c - 0x24d];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x1098 - 0x9dc];
    char mtx1098[0x30];
    nuvec_s p10c8;
    char pad10d4[0x112c - 0x10d4];
    Unklb1x_663_fb0Pad *pad;
    char pad1130[0x1418 - 0x1130];
    u32 flags1418;
    char pad141c[0x1524 - 0x141c];
    f32 f1524;
    f32 f1528;
    char pad152c[0x15b0 - 0x152c];
    i16 s15b0;
    char pad15b2[0x15c2 - 0x15b2];
    u8 b15c2;
};

struct Unk663fb0Ent {
    Unk63c9d0Ref *ref;
    Unklb1x_663_fb0Obst *obst;
    struct Unklb1x_663_fb0Obj *owner;
    char pad0c[4];
    f32 radius;
    void *special;
    i32 anim18;
    i32 anim1c;
    i32 anim20;
    u8 b24;
    u8 b25;
    i16 rot26;
    u8 b28;
    char pad29[3];
    nuvec_s off;
    char pad38[0x38 - 0x38];
};

extern i32 g_unk00933d0c;
Unk663db0Entry *FUN_0063c950(void *key);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);

struct Unk663fb0Anim {
    char pad0[0x4c];
    f32 f4c;
};

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern f32 g_unk00ad2e88[2];
extern f32 FRAMETIME;

struct Unk663fb0Plr {
    char pad0[0x24a];
    u16 id;
    char pad24c[0x278 - 0x24c];
    i64 mask;
};

struct Unk663e30Id {
    i16 pad0;
    u16 val;
};

struct Unk663e30Node {
    Unk663e30Node *next;
    char pad4[0x20];
    Unk663e30Id *id;
};

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 flag);
extern GameObject_s *player;
extern GameObject_s *player2;
extern i32 g_unk00ad2e90;
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

struct Unk663fb0World {
    u8 gap0[0x2ad8 - 0x0];
    GIZMOSYS_s *gizmo_sys;
    u8 pad2adc[0x2bc4 - 0x2adc];
    AISYS_s *aisys;
};

extern u32 g_unk00933128;
void Hint_SetComplete(i32 id);
extern i32 g_unk009369f4;
void PlaySfxById(i32 sfx_id, nuvec_s *position);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 amount);
f32 NuFmax(f32 a, f32 b);
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 a, f32 b, f32 c);
extern GAMECAMERA_s *GameCam;
extern u32 g_unk00933134;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type, void *data);
extern i32 obstacle_gizmotype_id;
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
extern "C" int MiniCutCam;
void FUN_0063c670(Unk663ad0Obj *obj, f32 scale, f32 intensity);

// from lb1 gameapi/unk_00663840.cpp
void FUN_0063cb50(void *unused, GameObject_s *obj) {
    Unk663fb0Ent *e;
    nuvec_s tgt;
    Unk664920Mtx *dm;
    if (g_unk00933d0c == -1) {
        return;
    }
    if (obj->b9db == g_unk00933d0c) {
        e = (Unk663fb0Ent *)FUN_0063c950(obj->techno);
        if (e == 0) {
            return;
        }
        dm = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        NuVecAdd(&tgt, (nuvec_s *)&dm->x, &e->off);
        obj->b15c2 = 5;
        EvalAnim((nuhspecial_s *)e->special, ((Unk663fb0Anim * (*)(void *)) NuSpecialGetInstAnim)(e->special)->f4c,
                 &(*(numtx_s *)((u8 *)(obj) + 0x1080)), 1);
        NuMtxPreRotateY(&(*(numtx_s *)((u8 *)(obj) + 0x1080)), e->rot26);
        if (obj->b9d9 != 1 && obj->b9d9 != 0) {
            SeekVec(&obj->v80, &obj->v80, &tgt, 100.0f);
        } else {
            obj->v80.x = SeekValF(obj->v80.x, tgt.x, 10.0f);
            obj->v80.y = SeekValF(obj->v80.y, tgt.y, 100.0f);
            obj->v80.z = SeekValF(obj->v80.z, tgt.z, 10.0f);
        }
        *(nuvec_s *)&(*(numtx_s *)((u8 *)(obj) + 0x1080)).m30 = obj->v80;
        obj->position = obj->v80;
        obj->position.y = obj->v80.y - (obj->top1528 + obj->bottom1524) * obj->scale * 0.5;
        switch (obj->b9d9) {
            case 0: {
                f32 t;
                ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim1c);
                obj->s9d0 = (i16)e->anim1c;
                t = AnimDuration(obj->type15b0, e->anim1c, 0.0f, 0.0f, 1);
                obj->f98c = t;
                if (t <= 0.0f) {
                    obj->f98c = 0.5f;
                }
                obj->b9d9 = 1;
                return;
            }
            case 1: {
                f32 t;
                if (obj->b24c == 0 || obj->b24c == 1) {
                    g_unk00ad2e88[obj->b24c] = 0.0f;
                }
                t = obj->f98c - FRAMETIME;
                obj->f98c = t;
                if (t <= 0.0f) {
                    obj->b9d9 = 2;
                }
                return;
            }
            case 2: {
                Unk663fb0Plr *other;
                Unk663fb0Plr *pa;
                i32 ang;
                f32 sh;
                Unk663e30Node *n;
                i32 found;
                i32 inArea;
                obj->flags1418 |= 0x400000;
                if (obj->s9d0 != e->anim18) {
                    ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim18);
                    obj->s9d0 = (i16)e->anim18;
                }
                if ((obj->flags1fc & 0x80) == 0) {
                    return;
                }
                if (e->obst != 0 && e->obst->p34->f18 != 2) {
                    GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 1);
                    return;
                }
                found = 1;
                inArea = 0;
                pa = (Unk663fb0Plr *)player;
                if (pa != 0 && (Unk663fb0Plr *)player2 != 0) {
                    g_unk00ad2e90 = 1;
                    other = (Unk663fb0Plr *)player2;
                    if (e->owner != (Unklb1x_663_fb0Obj *)pa) {
                        other = pa;
                    }
                    n = (Unk663e30Node *)e->ref->mid->list;
                    if (n != 0) {
                        do {
                            if ((i16)other->id != -1 && other->id == n->id->val) {
                                found = 1;
                                g_unk00ad2e90 = 0;
                                break;
                            }
                            found = 0;
                            n = n->next;
                        } while (n != 0);
                    }
                    {
                        char *area = (char *)AISysFindArea(((Unk663fb0World *)WORLD)->aisys, (char *)e->ref);
                        if (area != 0 && *(char **)(area + 0x38) != 0) {
                            i32 idx = (area - *(char **)(*(char **)(area + 0x38) + 0x244)) >> 6;
                            if (((i64)(1 << idx) & other->mask) != 0) {
                                inArea = 1;
                            }
                        }
                    }
                }
                if (((obj->p112c->buttons_held & g_unk00933128) != 0 && found != 0) || inArea != 0) {
                    if (g_unk00ad2e88[obj->b24c] < 0.0f) {
                        g_unk00ad2e88[obj->b24c] = 0.0f;
                    }
                    Hint_SetComplete(g_unk009369f4);
                    PlaySfxById(0x87, &obj->v80);
                    g_unk00ad2e88[obj->b24c] = SeekLinearF(g_unk00ad2e88[obj->b24c], 1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->techno, g_unk00ad2e88[obj->b24c]);
                    ang = (i32)(NuFmax(g_unk0093a0e4, g_unk00ad2e88[obj->b24c]) * 16384.0 + 49152.0);
                    ConstantRumble((GameObject_s *)obj, NuCosApprox(ang), 0.0f);
                    ang = (i32)(NuFmax(g_unk0093a0e8, g_unk00ad2e88[obj->b24c]) * 16384.0 + 32768.0);
                    sh = NuCosApprox(ang);
                    GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
                } else {
                    if ((obj->p112c->buttons_pressed & g_unk00933134) != 0) {
                        obj->b9d9 = 3;
                    }
                    g_unk00ad2e88[obj->b24c] = SeekLinearF(g_unk00ad2e88[obj->b24c], -1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->techno, g_unk00ad2e88[obj->b24c]);
                    ConstantRumble((GameObject_s *)obj, g_unk0093a0e4, 0.0f);
                    ang = (i32)(NuFmax(g_unk0093a0e8, g_unk00ad2e88[obj->b24c]) * 16384.0 + 32768.0);
                    sh = NuCosApprox(ang);
                    GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
                }
                if (e->b28 != 0 &&
                    GizmoGetOutput(((Unk663fb0World *)WORLD)->gizmo_sys,
                                   GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, e->ref), 0, 1) != 0) {
                    obj->b9d9 = 3;
                }
                return;
            }
            case 3: {
                f32 t;
                obj->flags1418 &= ~0x400000;
                if (obj->s9d0 != e->anim20) {
                    ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim20);
                    t = AnimDuration(obj->type15b0, e->anim20, 0.0f, 0.0f, 1);
                    obj->f98c = t;
                    if (t <= 0.0f) {
                        obj->f98c = 0.5f;
                    }
                    obj->s9d0 = (i16)e->anim20;
                }
                if ((obj->flags1fc & 0x80) != 0 &&
                    GizmoGetOutput(((Unk663fb0World *)WORLD)->gizmo_sys,
                                   GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, obj->techno), 0, 1) == 0) {
                    g_unk00ad2e88[obj->b24c] = SeekLinearF(g_unk00ad2e88[obj->b24c], -1.0f, FRAMETIME * 2.5);
                    GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->techno, g_unk00ad2e88[obj->b24c]);
                }
                t = obj->f98c - FRAMETIME;
                obj->f98c = t;
                if (t <= 0.0f) {
                    obj->f98c = 0.0f;
                    obj->b9db = -1;
                    e->owner = 0;
                    if ((obj->flags1fc & 0x80) != 0) {
                        if (GizmoGetOutput(((Unk663fb0World *)WORLD)->gizmo_sys,
                                           GizmoFindByData(((Unk663fb0World *)WORLD)->gizmo_sys, obstacle_gizmotype_id, obj->techno), 0,
                                           1) != 0) {
                            e->b25 = 0;
                        } else if (e->obst != 0) {
                            GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 0);
                            GizObstacle_JumpToStart((GIZOBSTACLE_s *)e->obst);
                            GizObstacle_PlayForwards((GIZOBSTACLE_s *)e->obst);
                        }
                    }
                    obj->position = tgt;
                    obj->v80 = tgt;
                }
                return;
            }
        }
    } else if (obj->b9db == -1) {
        nuvec_s dd;
        f32 d;
        Unk663fb0Ent *e = (Unk663fb0Ent *)RideObject_FindAvailable((Unk63c9d0Obj *)obj, 1);
        if ((obj->flags1fc & 0x80) == 0 || e == 0) {
            return;
        }
        dm = (Unk664920Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        tgt.x = e->off.x + dm->x;
        tgt.y = e->off.y + dm->y;
        tgt.z = e->off.z + dm->z;
        d = NuVecDistSqr(&tgt, &obj->v80, &dd);
        if (!(d < e->radius)) {
            return;
        }
        if ((obj->p112c->buttons_pressed & g_unk00933134) != 0) {
            obj->b9db = g_unk00933d0c;
            obj->techno = (TECHNO_s *)e->ref;
            obj->f98c = 0.0f;
            obj->b9d9 = 0;
            e->owner = (Unklb1x_663_fb0Obj *)obj;
            return;
        }
        if (MiniCutCam == 0) {
            ((void (*)(GameObject_s *, f32, f32, const char *))FUN_0063c670)(obj, 0.75f, 1.0f, "[T]");
        }
    }
}

struct Unk63d4c0Mtx {
    char pad0[0x30];
    f32 x, y, z;
};

struct Unk664920Ent {
    char pad0[0x10];
    f32 radius;
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Unk63d4c0Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x1fc - 0x8c];
    unsigned int flags;
};

extern "C" int MiniCutCam;

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

struct Entlb1x00663ec0 {
    void *key;
    char pad4[4];
    void *owner;
    char pad0c[0x14 - 0xc];
    void *special;
    char pad18[0x2c - 0x18];
    nuvec_s off;
};

struct Objlb1x00663ec0 {
    char pad0[0x5c];
    nuvec_s p5c;
    char pad68[0x80 - 0x68];
    nuvec_s p80;
    char pad8c[0x98c - 0x8c];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    char b9db;
    char pad9dc[0x1608 - 0x9dc];
    nuvec_s p1608;
};
struct GIZMOSYS_s;
struct AISYS_s;
struct numtx_s;
struct nuhspecial_s;

struct Unklb1x_663_fb0Plr {
    char pad0[0x24a];
    u16 id;
    char pad24c[0x278 - 0x24c];
    i64 mask;
};

struct Unklb1x_663_fb0World {
    char pad0[0x2b0c];
    GIZMOSYS_s *gizmoSys2b0c;
    char pad2b10[0x2bf8 - 0x2b10];
    AISYS_s *aiSys2bf8;
};
struct GameObject_s;

int FUN_0063d4c0(void *unused, Unk63c9d0Obj *o) {
    Unk63d4c0Obj *obj = (Unk63d4c0Obj *)o;
    f32 d;
    Unk664920Ent *e = (Unk664920Ent *)RideObject_FindAvailable(o, 1);
    if ((obj->flags & 0x80) && e && MiniCutCam == 0) {
        Unk63d4c0Mtx *m = (Unk63d4c0Mtx *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
        nuvec_s v;
        nuvec_s dd;
        v.x = m->x + e->off.x;
        v.y = m->y + e->off.y;
        v.z = m->z + e->off.z;
        d = NuVecDistSqr(&v, &obj->pos, &dd);
        if (d < e->radius) {
            return 1;
        }
    }
    return 0;
}

// from lb1 gameapi/unk_006649c0.cpp
void Unk_0063d560(void) {
}

extern u8 g_unk00ad3220;

f32 Unk_InlineUser_0063d570(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_0063d590(f32 f) {
    return NuFsign(f);
}

i16 Unk_InlineUser_0063d5c0(f32 sine) {
    return NuASin(sine);
}

static i16 NuACos(f32 cosine) {
    return 0x4000 - NuASin(cosine);
}

i16 Unk_InlineUser_0063d700(f32 cosine) {
    return NuACos(cosine);
}

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063d750(u8 v) {
    g_unk00ad3220 = v;
}

extern u16 g_unk00ad3224;

// from lb1 gameapi/gizflock_unk.cpp
void SetUnk00ad2594(u16 v) {
    g_unk00ad3224 = v;
}

extern u8 g_unk00ad3221;

// from lb1 gameapi/gizflock_unk.cpp
void SetUnk00ad2590(u8 v) {
    g_unk00ad3221 = v;
}

struct Unk6665f10Inner {
    u8 pad0[0x30 - 0x0];

    struct {
        void *ptr;
        i32 extra;
    } ents[1];

    u8 pad38[0x40 - 0x38];
    u8 count;
    u8 pad41[0x44 - 0x41];
};

struct Unk665f10 {
    u8 pad0[0x47e4 - 0x0];
    Unk6665f10Inner *inner;
};

extern void NuGScnRemove(nugscn_s *p);

// from lb1 gameapi/gizflock_unk.cpp
void FUN_0063d780(Unk665f10 *o) {
    if (o != 0) {
        Unk6665f10Inner *in = o->inner;
        if (in != 0) {
            for (i32 i = 0; i < in->count; i++) {
                if (in->ents[i].ptr != 0) {
                    NuGScnRemove((nugscn_s *)in->ents[i].ptr);
                    in->ents[i].ptr = 0;
                }
            }
        }
    }
}

typedef struct GIZFLOCKEXTRA_s {
    u32 pad0_0;
    f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;

static GIZFLOCKEXTRA *g_unk00ad321c;
extern "C" f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_Config_anim_speed(NUFPAR *parser) {
    g_unk00ad321c->anim_speed = NuFParGetFloat(parser);
}

typedef struct GIZFLOCKCREATURE_s {
    u8 pad0[0x38];
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
    nuvec_s pos;    // 0x00
    nuvec_s v0c;    // 0x0c
    f32 f18;        // 0x18
    u8 type;        // 0x1c
    u8 flags;       // 0x1d, 1 moved to the end
    u16 pad1e;      // 0x1e
    u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

typedef struct sGizFlock {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    GIZFLOCKCREATURE *creatures; // 0x40
    u16 creature_count;          // 0x44
    u16 pad16;
    u32 flags_lo : 16;     // 0x48
    u32 extra_special : 1; // 0x48 bit 16
    u32 char_special : 1;  // 0x48 bit 17
    u32 flags_hi : 14;
    nuvec_s position; // 0x4c
    u8 pad58[0x5c - 0x58];
    f32 f2c; // 0x5c
    u8 pad60[0x64 - 0x60];
    f32 f34[4]; // 0x64
    u8 pad74[0x78 - 0x74];
    u16 w54; // 0x78
    u16 pad56;
    f32 f58[5]; // 0x7c
    u8 pad90[0x9c - 0x90];
    f32 fa0; // 0x9c
    u8 pada0[0xb0 - 0xa0];
    GIZFLOCKPOINT *points; // 0xb0
    u16 point_count;       // 0xb4
    u16 padaa;
    void *pac; // 0xb8
    u8 padbc[0xd8 - 0xbc];
    f32 fb4; // 0xd8
    u8 paddc[0xe0 - 0xdc];
    f32 fb8;              // 0xe0
    nuhspecial_s special; // 0xe4
    f32 anim_speed;       // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u16 char_id; // 0xf8
    u8 padfa[0x168 - 0xfa];
    f32 f188; // 0x168
    f32 f18c; // 0x16c
    u8 b190;  // 0x170
    u8 b191;  // 0x171
    u8 pad172[0x174 - 0x172];
    nuvec_s v194; // 0x174
    f32 f1a0;     // 0x180
    nuvec_s v1a4; // 0x184
    nuvec_s v1b0; // 0x190
    u16 w1bc;     // 0x19c
    u8 pad19e[0x1a8 - 0x19e];
    u16 b0 : 1;
    u16 active : 1;    // 0x1a8 bit 1
    u16 triggered : 1; // 0x1a8 bit 2
    u16 finished : 1;  // 0x1a8 bit 3
    u16 b4 : 1;        // 0x1a8 bit 4
    u8 pad1aa[0x1ac - 0x1aa];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
    nugscn_s *scene; // 0x00
    f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
    GIZFLOCK *flocks; // 0x00
    u16 count;        // 0x04
    u16 pad6;
    GIZFLOCKCREATURE *creatures; // 0x08
    GIZFLOCK *dyn_flocks;        // 0x0c
    u16 dyn_count;               // 0x10
    u16 pad12;
    GIZFLOCKCREATURE *dyn_creatures; // 0x14
    GIZFLOCKPOINT *points;           // 0x18
    u16 point_count;                 // 0x1c
    u16 pad1e;
    GIZFLOCKPOINT *points_end; // 0x20
    u16 moved_count;           // 0x24
    u16 pad26;
    GIZFLOCKPOINT *points_top; // 0x28
    u16 w2c;                   // 0x2c
    u16 pad2e;

    union {
        struct {
            void *p30; // 0x30
            GIZFLOCKEXTRASCENE extras[5];
        };

        GIZFLOCKEXTRASCENE extras_30[5];

        struct {
            u8 pad30_40[0x10];
            u8 extra_count_40;
        };
    }; // 0x34

    u8 extra_count; // 0x5c
    u8 pad5d;
    u16 dyn_flock_cap;    // 0x5e
    u16 dyn_creature_cap; // 0x60
    u16 dyn_point_cap;    // 0x62
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
extern void *g_unk00967db8[4];
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
extern GIZFLOCKEXTRA *g_unk00ad258c;
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
GIZFLOCK *GizFlock_FindByName(const char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    sGizFlockSys *sys;
    if (wi == NULL || (sys = *(sGizFlockSys **)((char *)wi + 0x47e4)) == NULL) {
        return NULL;
    }
    i32 i;
    for (i = 0; i < sys->count; i++) {
        if (NuStrCmp(sys->flocks[i].name, name) == 0) {
            return &sys->flocks[i];
        }
    }
    for (i = 0; i < sys->dyn_count; i++) {
        if (NuStrCmp(sys->dyn_flocks[i].name, name) == 0) {
            return &sys->dyn_flocks[i];
        }
    }
    return NULL;
}

struct Ent0063da50 {
    char pad0[0x20];
    char name[0x40];
};

struct List0063da50 {
    char pad0[0x18];
    Ent0063da50 *a;
    u16 a_count;
    char pad1e[0x28 - 0x1e];
    Ent0063da50 *b;
    u16 b_count;
};

// from lb1 gameapi/gizflock_unk.cpp
struct sGizFlockAntinode *GizFlock_FindAntinodeByName(char *name) {
    WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
    List0063da50 *l;
    i32 i;
    if (wi != 0) {
        l = *(List0063da50 **)((char *)wi + 0x47e4);
        if (l != 0) {
            for (i = 0; i < l->a_count; i++) {
                if (NuStrCmp(l->a[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->a[i];
                }
            }
            for (i = 0; i < l->b_count; i++) {
                if (NuStrCmp(l->b[i].name, name) == 0) {
                    return (struct sGizFlockAntinode *)&l->b[i];
                }
            }
            return 0;
        }
    }
    return 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/gizflock_unk.cpp
void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config) {
    sGizFlockSys *sys;
    NUFPAR *parser;
    i32 inside;
    char path[0x40];

    if (world == 0) {
        return;
    }
    sys = world->gizflock_sys;
    if (sys == 0 || config == 0) {
        return;
    }
    parser = NuFParCreateMem("flock_extras", (char *)config, 0xffff);
    if (parser == 0) {
        return;
    }
    inside = 0;
    NuFParPushCom(parser, g_unk0093a198);
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser) == 0) {
            continue;
        }
        g_unk00ad321c = (GIZFLOCKEXTRA *)&sys->extras_30[sys->extra_count_40].scene;
        if (inside) {
            if (NuStrICmp(parser->word_buf, "flock_extra_end") == 0) {
                inside = 0;
                ++sys->extra_count_40;
                if (sys->extra_count_40 >= 2) {
                    break;
                }
            } else if (NuStrICmp(parser->word_buf, "name") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuStrCpy(path, "stuff\\extras\\");
                    NuStrCat(path, parser->word_buf);
                    NuStrCat(path, ".gsc");
                    world->buf104.addr = (world->buf104.addr + 3) & ~3;
                    *(nugscn_s **)g_unk00ad321c = NuGScnRead(&world->buf104, world->bufEnd108, path);
                }
            } else {
                NuFParInterpretWord(parser);
            }
        } else if (NuStrICmp(parser->word_buf, "flock_extra_start") == 0) {
            inside = 1;
            GIZFLOCKEXTRA *e = g_unk00ad321c;
            e->anim_speed = 0.0f;
            (*(u32 *)((u8 *)e + 0x0)) = 0;
        }
    }
    NuFParDestroy(parser);
}
