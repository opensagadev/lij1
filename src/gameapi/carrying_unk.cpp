// gameapi/carrying_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include <string.h>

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

// FUNCTION: LEGOINDY 0x0061df70
static f32 NuSinApprox(i32 angle);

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

// GLOBAL: LEGOINDY 0x00ace978
extern MiniKitCharData_s *CDataList;
// GLOBAL: LEGOINDY 0x00938a64
extern char *minikit_direction_names[6];

int sprintf(char *buf, const char *fmt, ...);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
// GLOBAL: LEGOINDY 0x00ad1d38
extern MINIKIT **Char_MiniKit;

// FUNCTION: LEGOINDY 0x0061e010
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
// FUNCTION: LEGOINDY 0x0061e030
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
    buffer->addr = (buffer->addr + 3) & ~3u;
    Char_MiniKit = (MINIKIT **)buffer->void_ptr;
    buffer->addr += (u32)CHARCOUNT * 4u;
}

// GLOBAL: LEGOINDY 0x00933f78
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOINDY 0x00a90270
extern char *g_unk00a90270;

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

// FUNCTION: LEGOINDY 0x0061c5a0
void *AddPulseGameMsg(void *position, f32 intensity) {
    ADDGAMEMSG msg;
    msg = AddGameMsg_Default;
    msg.scale = 2.5f;
    msg.text = g_unk00a90270;
    msg.position = (nuvec_s *)position;
    msg.flags = 0x87;
    msg.b4f = 4;
    msg.alpha =
        (u8)(i32)((f32)(u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0f)) * 48.0 +
                                 80.0) *
                  intensity);
    return AddGameMsg(&msg);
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
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

struct Unk619dc0Mtx {
    u32 w[16];
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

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
// FUNCTION: LEGOINDY 0x0061df60
void Unk_0061df60(void) {
}

// FUNCTION: LEGOINDY 0x0061e150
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

extern "C" void NuRndrEndReflectionRender(void);

extern "C" void NuRndrStartReflectionRender(i32 value);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOINDY 0x0061e310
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

struct GameCharData00647430 {
    u8 pad0[0x144];
    u32 flags; // 0x144
    u8 pad148[0x240 - 0x148];
};

struct MiniKitListlb1x00647430 {
    i16 id; // 0x00
    u8 pad2[0x1c - 2];
};

struct MiniKitCollectionlb1x00647430 {
    MiniKitListlb1x00647430 *list; // 0x00
    u8 pad4[2];
    u16 count; // 0x06
};

// GLOBAL: LEGOINDY 0x00ad1d38
extern MINIKIT **Char_MiniKit;

struct AreaData006477f0 {
    char pad0[0x7c];
    u32 flags;
    char pad1[0xbc - 0x80];
};

struct Unk647660Flags {
    char pad0[0x7c];
    u32 flags;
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

float NuFmod(float a, float b);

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

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x0061eb50
void FUN_0061eb50(Unk0061eb50Obj *o) {
    o->fe2 = (u16)(i32)((f32)o->ffa / o->fc0 * FRAMETIME + (FRAMETIME * 16384.0 + (f64)o->fe2));
    o->fe0 = (u16)(i32)(NuSinApprox(o->fe2 * 2) * 1820.0);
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

// FUNCTION: LEGOINDY 0x0061ef50
i32 FUN_0061ef50(void) {
    return (WORLD->current_level->flags >> 25) & 1;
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

struct Unk00647f80Entry {
    char names[0x50];
    u8 n;
    char pad51[3];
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
