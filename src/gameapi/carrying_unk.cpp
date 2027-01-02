// gameapi/carrying_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
char *minikit_direction_names[6] = {"NegX", "PosX", "NegY", "PosY", "NegZ", "PosZ"};
f32 g_unk00938a7c = -0.725f;
f32 g_unk00938a80 = -0.7f;
f32 g_unk00938a84 = -1.275f;
f32 g_unk00938a88 = -1.3f;
f32 g_unk00938a8c = 0.25f;
f32 g_unk00938a90 = 0.03f;
f32 g_unk00938a94 = 0.5f;
f32 g_unk00938a98 = -0.1f;
char g_unk00938a9c[32] = "chars\\minikits\\";
f32 g_unk00938abc = 0.333f;
f32 g_unk00938ac0 = 0.025f;

struct Unk61c4e0Tech {
    char pad0[0xa0];
    u32 fa0;
    char pad1[0x122 - 0xa4];
    u8 b122;
};

struct Unk61c4e0Obj {
    char pad0[0x9bc];
    Unk61c4e0Tech *tech;
    char pad1[0x9db - 0x9c0];
    char b9db;
    char pad2[0x9e4 - 0x9dc];
    u32 f9e4;
};

struct Unk00619af0Slot {
    u8 active;
    u8 b1;
    char pad2[2];
    f32 f4;
    void *p[2];
    i32 f10;
    char pad14[0xc];
};

#define g_slots ((Unk00619af0Slot *)g_unk00ad1c60)
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"

struct HUBMINIKITPIECE_s {
    nuhspecial_s special; // 0x00
    numtx_s matrix;       // 0x0c
    u8 pad4c[0x64 - 0x4c];
    u8 direction; // 0x64
    u8 pad65[2];
    u8 direction_index; // 0x67
};

struct MINIKIT {
    nugscn_s *gscn;            // 0x00
    HUBMINIKITPIECE_s *pieces; // 0x04
    u8 piece_count;            // 0x08
    i8 field_0x9;              // 0x09
    i16 id;                    // 0x0a
    nuhspecial_s shadow;       // 0x0c
};

struct MiniKitCharData_s {
    u8 pad0[0xc];
    char *file; // 0x0c
    u8 pad10[0x48 - 0x10];
};

extern "C" MiniKitCharData_s *CDataList;

extern "C" int sprintf(char *buf, const char *fmt, ...);

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

extern "C" numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
extern MINIKIT **Char_MiniKit;

static void NuVec4Set_61e010(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_0061e010(f32 *v, f32 a) {
    NuVec4Set_61e010(v, a, a, a, a);
}

// from saga-pc legoapi/minikits.cpp
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
    buffer->addr = (buffer->addr + 3) & ~3u;
    Char_MiniKit = (MINIKIT **)buffer->void_ptr;
    buffer->addr += (u32)CHARCOUNT * 4u;
}

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

// from lb1 gameapi/carrying_unk.cpp
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end, i32 unused) {
    char path[256];
    minikit->gscn = 0;
    minikit->pieces = 0;
    minikit->piece_count = 0;
    minikit->field_0x9 = -1;
    minikit->id = (i16)id;
    if (id != -1) {
        NuStrCpy(path, g_unk00938a9c);
        NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
        NuStrCat(path, "\\");
        NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
        NuStrCat(path, ".gsc");
        buf->addr = (buf->addr + 3) & ~3;
        minikit->gscn = NuGScnRead(buf, *buf_end, path);
    }
}

struct Unklb1x_645_660Item {
    char pad0[0xb0];
    char *type; // special lives at +0x30
};

struct Unklb1x_645_660Obj {
    char pad0[0x80];
    nuvec_s pos; // 0x80
    char pad8c[0x1fc - 0x8c];
    u32 flags1fc;
    char pad200[0x9bc - 0x200];
    Unklb1x_645_660Item *item; // 0x9bc
    char pad9c0[0x9ca - 0x9c0];
    u16 angle; // 0x9ca
    char pad9cc[0x9d9 - 0x9cc];
    u8 b9d9;
    char pad9da;
    char b9db;
};

struct Unklb1x006458d0Techno {
    numtx_s mtx; // 0x00
    u8 pad40[0x58 - 0x40];
    nuvec_s v58; // 0x58
    u8 pad64[0xb0 - 0x64];
    char *type; // 0xb0, special lives at +0x30
};

// The carry slot of unk_lb1x00642690.cpp (g_unk00ad1c60).
struct Unk00ad1c60 {
    u8 active;
    u8 b1;
    u8 pad2[2];
    f32 f4;
    GameObject_s *p[2];
    i32 f10;
    nuvec_s v14;
};
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

struct Unk619dc0Mtx {
    u32 w[16];
};

extern "C" f32 FRAMETIME;

#define HAS_ANIM(object, action) (((void **)(object)->p50->p0c)[action] != 0)

// The bits of GameObject_s 0x1fc and 0x9e4 this file tests one at a time.
struct CarryFlags1fc {
    u32 : 7;
    u32 active_player : 1; // bit 7
    u32 : 24;
};

struct CarryFlags9e4 {
    u32 : 6;
    u32 event_done : 1; // bit 6
    u32 : 8;
    u32 fell : 1; // bit 15
    u32 : 6;
    u32 has_boss_target : 1; // bit 22
    u32 : 9;
};

struct Unklb1x_646_ee0Obj {
    u8 pad0[0x16];
    u8 b16;
};

// from saga legoapi/gizmo/base/gizmo_sys.cpp
void Unk_0061df60(void) {
}

void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *buf_end) {
    i32 direction_counts[6];
    i32 index;
    i32 direction;
    char name[64];
    if (minikit->gscn != NULL) {
        for (direction = 0; direction < 6; ++direction) {
            direction_counts[direction] = 0;
        }
        buf->addr = (buf->addr + 3) & ~3u;
        minikit->pieces = (HUBMINIKITPIECE_s *)buf->addr;
        minikit->piece_count = 0;
        for (index = 0; index < count; ++index) {
            for (direction = 0; direction < 6; ++direction) {
                sprintf(name, "%s_%s_%i", CDataList[minikit->id].file, minikit_direction_names[direction], index);
                if (NuSpecialFind(minikit->gscn, &minikit->pieces[minikit->piece_count].special, name, 1) != 0) {
                    minikit->pieces[minikit->piece_count].matrix = *NuSpecialGetInstanceMtx(&minikit->pieces[minikit->piece_count].special);
                    minikit->pieces[minikit->piece_count].direction = (u8)direction;
                    minikit->pieces[minikit->piece_count].direction_index = (u8)direction_counts[direction]++;
                    ++minikit->piece_count;
                }
            }
        }
        sprintf(name, "%s_shadow", CDataList[minikit->id].file);
        NuSpecialFind(minikit->gscn, &minikit->shadow, name, 1);
        if (minikit->piece_count > 0) {
            buf->addr += minikit->piece_count * sizeof(HUBMINIKITPIECE_s);
        } else {
            minikit->pieces = NULL;
        }
    } else {
        minikit->field_0x9 = -1;
    }
}

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"

extern "C" void NuRndrEndReflectionRender(void);

extern "C" void NuRndrStartReflectionRender(i32 value);

extern "C" i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis, f32 reflection_plane, f32 reflection_height) {
    MINIKIT *kit;
    i32 i;
    if (Char_MiniKit == NULL) {
        return;
    }
    kit = Char_MiniKit[id];
    if (kit == NULL) {
        return;
    }
    for (i = 0; i < kit->piece_count; ++i) {
        NUMTX draw_matrix;
        NUMTX reflected;
        if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
            continue;
        }
        draw_matrix = kit->pieces[i].matrix;
        NuMtxMul(&draw_matrix, &draw_matrix, matrix);
        NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
        if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
            MatrixReflection(&draw_matrix, reflection_axis, reflection_plane, reflection_height, &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
            NuRndrEndReflectionRender();
        }
    }
}

struct MiniKitList0061e430 {
    i16 id; // 0x00
    u8 pad2[0x1c - 2];
};

struct MiniKitCollection0061e430 {
    MiniKitList0061e430 *list; // 0x00
    u8 pad4[2];
    u16 count; // 0x06
};

extern i32 g_unk00ad1cac;
extern variptr_u characterbuffer_ptr;

struct GameCharData00647430 {
    u8 pad0[0xf8 - 0x0];
    u32 flags;
    u8 padfc[0x1cc - 0xfc];
};
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
extern variptr_u characterbuffer_end;

// from lb1 gameapi/carrying_unk.cpp
void CharacterMiniKits_Load(MiniKitCollection0061e430 *collection, char *world, variptr_u *buf, variptr_u *buf_end) {
    i32 i;
    i32 id;
    u32 table_size;
    char path[256];
    if ((*(MINIKIT ***)&Char_MiniKit) == NULL) {
        return;
    }
    g_unk00ad1cac = (*(i32 *)&characterbuffer_ptr);
    for (i = 0; i < CHARCOUNT; ++i) {
        (*(MINIKIT ***)&Char_MiniKit)[i] = NULL;
    }
    buf->addr = (buf->addr + 3) & ~3;
    *(MINIKIT ***)(world + 0x2998) = (MINIKIT **)buf->addr;
    table_size = CHARCOUNT * sizeof(MINIKIT *);
    memset(*(MINIKIT ***)(world + 0x2998), 0, table_size);
    buf->addr += table_size;
    for (i = 0; i < collection->count; ++i) {
        id = collection->list[i].id;
        if ((((GameCharData00647430 *)GCDataList)[id].flags & 0x1000) != 0 || APICharacterLoaded(id) == NULL) {
            continue;
        }
        (*(MINIKIT ***)(world + 0x2998))[id] = (MINIKIT *)buf->addr;
        buf->addr += 0x18;
        NuStrCpy(path, "chars\\minikits\\");
        NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
        NuStrCat(path, "\\");
        NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
        NuStrCat(path, ".gsc");
        buf->addr = (buf->addr + 3) & ~3;
        if (i >= 18) {
            (*(MINIKIT ***)(world + 0x2998))[id]->gscn = NuGScnRead((variptr_u *)(i32 *)&characterbuffer_ptr, characterbuffer_end, path);
        } else {
            (*(MINIKIT ***)(world + 0x2998))[id]->gscn = NuGScnRead(buf, *buf_end, path);
        }
        (*(MINIKIT ***)(world + 0x2998))[id]->id = (i16)id;
        if ((*(MINIKIT ***)(world + 0x2998))[id]->gscn != 0) {
            MiniKit_InitPieces((*(MINIKIT ***)(world + 0x2998))[id], 10, buf, buf_end);
            (*(MINIKIT ***)&Char_MiniKit)[id] = (*(MINIKIT ***)(world + 0x2998))[id];
        } else {
            (*(MINIKIT ***)(world + 0x2998))[id] = NULL;
            buf->addr -= 0x18;
        }
    }
}

struct Unk647660Flags {
    char pad0[0x7c];
    u32 flags;
};

struct Unk647660Obj {
    u8 pad0[0x130 - 0x0];
    Unk647660Flags *f130;
    u8 pad134[0x297c - 0x134];
    void *p297c;
    i32 i2980;
    u8 b2984;
    u8 pad2985[0x2998 - 0x2985];
    i32 **p2998;
};

void NuGScnRemove(nugscn_s *obj_);
extern variptr_u characterbuffer_ptr;
extern i32 g_unk00ad1cac;
extern "C" int AREACOUNT;

// from lb1 gameapi/carrying_unk.cpp
void CharacterMiniKits_Dump(Unk647660Obj *o) {
    i32 i;
    if (o->p297c) {
        NuGScnRemove((nugscn_s *)o->p297c);
        o->p297c = 0;
        o->i2980 = 0;
        o->b2984 = 0;
    }
    if (o->p2998) {
        if (o->f130 && (o->f130->flags & 5) == 5) {
            if ((*(MINIKIT ***)&Char_MiniKit)) {
                for (i = 0; i < CHARCOUNT; i++) {
                    if (o->p2998[i] && *o->p2998[i]) {
                        NuGScnRemove((nugscn_s *)*o->p2998[i]);
                        *o->p2998[i] = 0;
                    }
                    (*(MINIKIT ***)&Char_MiniKit)[i] = 0;
                }
                (*(i32 *)&characterbuffer_ptr) = g_unk00ad1cac;
            }
        } else {
            for (i = 0; i < AREACOUNT; i++) {
                if (o->p2998[i] && *o->p2998[i]) {
                    NuGScnRemove((nugscn_s *)*o->p2998[i]);
                    *o->p2998[i] = 0;
                }
            }
        }
    }
}

void FUN_005eb880(i32 v);

struct AreaData006477f0 {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0xac - 0x80];
};

extern "C" AREADATA_s *ADataList;

// from lb1 gameapi/carrying_unk.cpp
void CollectAllMiniKits(AREASAVE_s *save, u8 *count) {
    if (save != NULL) {
        if (count != NULL) {
            *count = 0;
        }
        for (i32 i = 0; i < AREACOUNT; i++) {
            if (((AreaData006477f0 *)ADataList)[i].flags & 0x10) {
                save[i].minikit_complete = 1;
                save[i].minikit_count = 10;
                if (count != NULL) {
                    save[i].minikit_order = *count;
                    *count += 1;
                } else {
                    save[i].minikit_order = 0;
                }
            }
        }
        if (count != NULL) {
            FUN_005eb880(*count);
        }
    }
}

i32 HaveAllMiniKits(AREASAVE_s *save) {
    if (save == NULL) {
        return 1;
    }
    for (i32 i = 0; i < AREACOUNT; i++) {
        if ((((AreaData006477f0 *)ADataList)[i].flags & 0x10) && save[i].minikit_complete == 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" i32 ChallengeMode;
extern i32 g_unk009361fc;
extern i32 g_unk00936200;
extern i32 g_unk00936204;
extern i32 g_unk00936208;
extern struct TIMER_s g_unk00a90c38;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

// from lb1 gameapi/carrying_unk.cpp
void DrawMiniKitCount(f32 time, f32 scale, i32 amount, i32 total) {
    i32 ids[3];
    ids[1] = -1;
    ids[2] = -1;
    if (ChallengeMode != 0) {
        ids[0] = g_unk009361fc;
    } else {
        ids[0] = g_unk00936200;
        ids[1] = g_unk00936204;
        ids[2] = g_unk00936208;
    }
    if (ids[0] == -1 || time <= 0.0f) {
        return;
    }
    f32 factor = NuSinApprox((i32)(time * 16384.0));
    f32 x = (g_unk00938a7c - g_unk00938a84) * factor + g_unk00938a84;
    f32 y = (((g_unk00938a80 - g_unk00938a88))) * factor + g_unk00938a88;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < 3; i++) {
        if (world->lev_objs[ids[i]].active != 0) {
            u16 pitch;
            u16 angle;
            u16 roll;
            if (i == 0) {
                angle = (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
                pitch = (u16)(i32)(NuSinApprox(angle * 2) * 1820.0);
                roll = 0;
            } else {
                angle = 0;
                pitch = 0;
                if (i == 1) {
                    roll = (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 15.0f) / 15.0 * -65536.0);
                } else {
                    roll = (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 15.0f) / 15.0 * 65536.0);
                }
            }
            factor = g_unk00938a8c * scale;
            DrawPanel3DObjectNoAlpha(x, y + g_unk00938a90, 1.0f, factor, factor, factor, pitch, angle, roll,
                                     &world->lev_objs[ids[i]].special, 2);
        }
    }
    char text[32];
    sprintf(text, "%i/%i", amount, total);
    factor = g_unk00938a94 * scale;
    Text3D(text, x, y + g_unk00938a98, 1.0f, factor, factor, factor, 0, 255, 0, 127);
}

struct MiniKitListlb1x00647430 {
    i16 id; // 0x00
    u8 pad2[0x1c - 2];
};

struct MiniKitCollectionlb1x00647430 {
    MiniKitListlb1x00647430 *list; // 0x00
    u8 pad4[2];
    u16 count; // 0x06
};

struct Unklb1x_647_660Obj {
    char pad0[0x130];
    Unk647660Flags *f130;
    char pad134[0x297c - 0x134];
    void *p297c;
    i32 i2980;
    u8 b2984;
    char pad2985[0x29c8 - 0x2985];
    i32 **p29c8;
};

struct Unklb1x00647eb0Msg {
    char pad0[0xe2];
    u16 fe2;
    char pade4[0xfa - 0xe4];
    u16 ffa;
};

struct Unk0061eb50Obj {
    char pad0[0xc0];
    f32 fc0;
    char padc4[0xe0 - 0xc4];
    u16 fe0;
    u16 fe2;
    char pade4[0xfa - 0xe4];
    u16 ffa;
};

void FUN_0061eb50(Unk0061eb50Obj *o) {
    o->fe2 = (u16)(i32)((f32)o->ffa / o->fc0 * FRAMETIME + (FRAMETIME * 16384.0 + (f64)o->fe2));
    o->fe0 = (u16)(i32)(NuSinApprox(o->fe2 * 2) * 1820.0);
}

struct Unk0061ec00Msg {
    char pad0[0xe0];
    u16 pitch;            // 0xe0
    u16 angle;            // 0xe2
    u16 roll;             // 0xe4
    char pade6[2];        // 0xe6
    nuhspecial_s special; // 0xe8
};

extern i32 g_unk00936204;
extern struct TIMER_s g_unk00a90c38;
extern i32 g_unk00936208;

// from lb1 gameapi/carrying_unk.cpp
void FUN_0061ec00(Unk0061ec00Msg *msg, NUVEC *pos, f32 scale) {
    DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, msg->pitch, msg->angle, msg->roll, &msg->special, 2);
    i32 id = g_unk00936204;
    if (id != -1 && WORLD->lev_objs[id].active != 0) {
        DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
                                 (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 15.0f) / 15.0 * -65536.0), &WORLD->lev_objs[id].special, 2);
    }
    id = g_unk00936208;
    if (id != -1 && WORLD->lev_objs[id].active != 0) {
        DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
                                 (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 15.0f) / 15.0 * 65536.0), &WORLD->lev_objs[id].special, 2);
    }
}

struct Unk0061edc0Msg {
    char pad0[0xe6];
    u16 icon;
};

extern f32 MiniKitScale;
extern i32 g_unk00936200;
extern i32 g_unk00acc66c;
extern i32 g_unk00acc664;
extern i32 g_unk009361fc;
extern i32 g_unk00acc678;
extern i32 g_unk00acc674;
void EndChallenge(i32 mode, i32 b);
extern "C" void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
extern "C" void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" GAMECAMERA_s *GameCam;

// from lb1 gameapi/carrying_unk.cpp
void MiniKit_End(Unk0061edc0Msg *message) {
    MiniKitScale = 2.0f;
    if (WorldInfo_CurrentlyActive()->area != NULL && (i16)message->icon != -1) {
        if ((i16)message->icon == g_unk00936200) {
            ++g_unk00acc66c;
            if (g_unk00acc66c > g_unk00acc664) {
                g_unk00acc66c = g_unk00acc664;
            }
        } else if ((i16)message->icon == g_unk009361fc && g_unk00acc678 < g_unk00acc674) {
            ++g_unk00acc678;
            if (g_unk00acc678 == g_unk00acc674 && g_unk00acc674 >= 10) {
                EndChallenge(2, 1);
            }
        }
    }
    GameAudio_PlaySfx(0x2f, NULL, 0, 0);
    NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
    GameCam_Judder(GameCam, -0.2f, 0, NULL);
}

struct Unk0061eea0Msg {
    char pad0[0xe2];
    u16 fe2;
    char pade4[0xfa - 0xe4];
    u16 ffa;
};

int FindGameMsgs(int type, int clear, int player, GAMEMESSAGE_s *after, GAMEMESSAGE_s **list);
extern struct TIMER_s g_unk00a90c38;

// from lb1 gameapi/carrying_unk.cpp
void FUN_0061eea0(void) {
    Unk0061eea0Msg *msgs[0x80];
    i32 n = FindGameMsgs(6, 0, -1, 0, (GAMEMESSAGE_s **)msgs);
    for (i32 i = 0; i < n; i++) {
        msgs[i]->fe2 = (u16)(i32)(NuFmod(g_unk00a90c38.time_elapsed, 4.0f) * 0.25 * 65536.0);
        msgs[i]->ffa = 0;
    }
}

struct Unklb1x00647c10Msg {
    char pad0[0xe0];
    u16 pitch;            // 0xe0
    u16 angle;            // 0xe2
    u16 roll;             // 0xe4
    char pade6[2];        // 0xe6
    nuhspecial_s special; // 0xe8
};

struct Unklb1x00647dd0Msg {
    char pad0[0xe6];
    u16 icon;
};

i32 FUN_0061ef50(void) {
    return (WORLD->current_level->flags >> 25) & 1;
}

struct Unk0061ef70Save {
    u8 pad0[0x5];
    u8 count5; // 0x05
    u8 pad6[0x10 - 0x6];
};

extern AREASAVE_s *Game_AreaSave;

struct Unk00647f80Entry {
    char names[0x50];
    u8 n;
    char pad51[3];
};
struct SC_LEVELSAVE;
extern SC_LEVELSAVE *g_unk00acc97c;
extern i32 g_unk00acc668;

struct Unk0061ef70Rec {
    char name[8];
    i16 idx;
    char pada[2];
};
struct SC_MINI;
extern SC_MINI g_unk00ad1cc0[];

// from lb1 gameapi/carrying_unk.cpp
void FUN_0061ef70(i32 idx) {
    if (idx != -1 && ((Unk0061ef70Save *)Game_AreaSave) != 0 && (Unk00647f80Entry *)g_unk00acc97c != 0) {
        for (i32 i = 0; i < g_unk00acc668; i++) {
            if (((Unk0061ef70Save *)Game_AreaSave)[idx].count5 < 10) {
                ((Unk0061ef70Save *)Game_AreaSave)[idx].count5++;
            }
            i32 k = ((Unk0061ef70Rec *)g_unk00ad1cc0)[i].idx;
            if (((Unk00647f80Entry *)g_unk00acc97c)[k].n < 10) {
                NuStrCpy(((Unk00647f80Entry *)g_unk00acc97c)[k].names + ((Unk00647f80Entry *)g_unk00acc97c)[k].n * 8,
                         ((Unk0061ef70Rec *)g_unk00ad1cc0)[i].name);
                ((Unk00647f80Entry *)g_unk00acc97c)[k].n++;
            }
        }
    }
}

struct Unklb1x00647f80Save {
    char pad0[5];
    u8 count5;
    char pad6[6];
};

struct Unklb1x00647f80Rec {
    char name[8];
    i16 idx;
    char pada[2];
};

struct Unk00648040Ent {
    void *ptr;
    i32 val;
    u8 flag;
    char pad[0x0f];
};

struct Unklb1x00648040Obj {
    char pad[0x2994];
    Unk00648040Ent ents[2];
};
