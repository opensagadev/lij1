// gameapi/unk_00640d70.cpp: ported from lb1.
// gameapi/unk_lb1x006763d0.cpp: the Mac's Puzzle file (Puzzle_PreLoad ..
// Puzzle_Draw), real name unknown. It starts at 0x676300 with this file's
// copies of the header statics and ends at 0x678b90.

#include <new>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
#pragma intrinsic(memcpy)

typedef struct PUZZLE_s {
    char name[0x10]; // 0x00
    nuvec_s pos;     // 0x10
    u8 pad1c[0x34 - 0x1c];
    nuvec_s v34; // 0x34
    nuvec_s v40; // 0x40
    f32 f4c;     // 0x4c
    u8 pad50[0x54 - 0x50];
    u16 active : 1;  // 0x54
    u16 visible : 1; // 0x54 bit 1
    u16 solved : 1;  // 0x54 bit 2
    u16 b3 : 3;      // 0x54 bits 3-5
    u16 b6 : 4;      // 0x54 bits 6-9
    u8 pad56[0x5a - 0x56];
    u16 s5a; // 0x5a
    u16 s5c; // 0x5c, angle
    u8 pad5e[0x94 - 0x5e];
} PUZZLE;

typedef struct PUZZLESYS_s {
    PUZZLE *puzzles;        // 0x00
    i32 count;              // 0x04
    nuhspecial_s pieces[9]; // 0x08
} PUZZLESYS;

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nugscn_s *things_scene;
extern nuhspecial_s g_puzzleTarget;
extern nuhspecial_s g_puzzleGlow;

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct Entry0063db20 {
    u32 pos[3];
    char pad0[0x18 - 12];
    f32 val;
    u8 b1c;
    u8 b1d;
    char pad1[0x60 - 0x1e];
};

struct Pool0063db20 {
    u8 pad0[0x4 - 0x0];
    u16 enabled;
    u8 pad6[0x28 - 0x6];
    Entry0063db20 *entries;
    u16 used;
    u8 pad2e[0x46 - 0x2e];
    u16 capacity;
};

struct Owner0063db20 {
    u8 pad0[0x47e4 - 0x0];
    Pool0063db20 *pool;
};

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
    char name[0x10];             // 0x00
    GIZFLOCKCREATURE *creatures; // 0x10
    u16 creature_count;          // 0x14
    u16 pad16;
    u32 flags_lo : 16;     // 0x18
    u32 extra_special : 1; // 0x18 bit 16
    u32 char_special : 1;  // 0x18 bit 17
    u32 flags_hi : 14;
    nuvec_s position; // 0x1c
    u8 pad28[0x2c - 0x28];
    f32 f2c; // 0x2c
    u8 pad30[0x34 - 0x30];
    f32 f34[4]; // 0x34
    f32 f44[4]; // 0x44
    u16 w54;    // 0x54
    u16 pad56;
    f32 f58[5]; // 0x58
    f32 f6c[5]; // 0x6c
    f32 f80;    // 0x80
    u8 pad84[0x90 - 0x84];
    f32 f90;               // 0x90
    nuvec_s v94;           // 0x94
    f32 fa0;               // 0xa0
    GIZFLOCKPOINT *points; // 0xa4
    u16 point_count;       // 0xa8
    u16 padaa;
    void *pac; // 0xac
    u8 padb0[0xb4 - 0xb0];
    f32 fb4;              // 0xb4
    f32 fb8;              // 0xb8
    nuhspecial_s special; // 0xbc
    f32 anim_speed;       // 0xc8
    u8 padcc[0xd0 - 0xcc];
    u16 char_id; // 0xd0
    u8 padd2[0x188 - 0xd2];
    f32 f188; // 0x188
    f32 f18c; // 0x18c
    u8 b190;  // 0x190
    u8 b191;  // 0x191
    u8 pad192[2];
    nuvec_s v194; // 0x194
    f32 f1a0;     // 0x1a0
    nuvec_s v1a4; // 0x1a4
    nuvec_s v1b0; // 0x1b0
    u16 w1bc;     // 0x1bc
    u8 pad1be[0x1c4 - 0x1be];
    nuvec_s v1c4; // 0x1c4
    u16 b0 : 1;
    u16 active : 1;    // 0x1d0 bit 1
    u16 triggered : 1; // 0x1d0 bit 2
    u16 finished : 1;  // 0x1d0 bit 3
    u16 b4 : 1;        // 0x1d0 bit 4
    u8 pad1d2[0x1d4 - 0x1d2];
} GIZFLOCK;

f32 Unk_InlineUser_00640ba0(f32 f) {
    return NuFabs(f);
}

void Puzzle_PreLoad(void *world_ptr, void *unused) {
    char name[0x20];
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->puzzle_sys != NULL) {
        i32 i = 0;
        nuhspecial_s *piece = world->puzzle_sys->pieces;
        for (; i < 9; i++, piece++) {
            sprintf(name, "Ac_%d", i + 1);
            if (NuSpecialFind(world->scn140, piece, name, 1)) {
                NuSpecialSetVisibility(piece, 0);
            }
        }
        if (!NuSpecialExistsFn(&g_puzzleTarget)) {
            NuSpecialFind(things_scene, &g_puzzleTarget, "Ac_Target", 0);
        }
        if (!NuSpecialExistsFn(&g_puzzleGlow)) {
            NuSpecialFind(things_scene, &g_puzzleGlow, "Ac_Glow", 0);
        }
    }
}

i32 g_unk0093a258 = 4;
static f32 g_unk0093a25c = 0.2f;

struct Unk640d90Obj {
    char pad0[0x50];
    f32 f50;
    u16 f54;
    char pad56[0xc];
    u8 b62[9];
};

void Unk_00640d70(void *unused, Unk640d90Obj *o) {
    if (o != NULL) {
        for (i32 i = 0; i < 9; i++) {
            o->b62[i] = (u8)i;
        }
    }
}

void Unk_00640d90(void *unused, Unk640d90Obj *o) {
    if (o != NULL) {
        for (i32 i = 0; i < 9; i++) {
            o->b62[i] = (u8)i;
        }
    }
    o->f50 = g_unk0093a25c;
    o->f54 |= 4;
}

struct Unk640ff0Obj {
    char pad0[0x62];
    signed char b62[9];
    char pad6b[0x8a - 0x6b];
    signed char f8a;
    i32 Check();
};

struct Unk640dc0Obj {
    u8 pad0[0x62];
    u8 grid[9]; // 0x62
    u8 pad6b[0x8a - 0x6b];
    u8 b8a;
    u8 pad8b;
    u8 b8c;
    u8 b8d;
    u8 b8e;
    u8 b8f;
    u8 pad90;
    u8 b91;
};

static void Unk_FindGridEight(Unk640dc0Obj *o) {
    if (o != NULL) {
        int row;
        int col;
        int idx = 0;
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++) {
                if (o->grid[idx] == 8) {
                    o->b8a = idx;
                    o->b8d = row;
                    o->b8f = row;
                    o->b8c = col;
                    o->b8e = col;
                    o->b91 = 0xff;
                    return;
                }
                idx++;
            }
        }
    }
}

struct PuzzleItemView0094 {
    char pad0[0x10];
    nuvec_s pos10;
    char pad1c[0x34 - 0x1c];
    nuvec_s pos34;
    char pad40[0x54 - 0x40];
    u16 flags54;
    char pad56[0x94 - 0x56];
};

struct PuzzleSysView0094 {
    PuzzleItemView0094 *items;
    i32 count;
};

struct PuzzleWorldInfoView {
    u8 pad0[0x5284 - 0x0];
    PuzzleSysView0094 *puzzle;
};

// from lb1 gameapi/unk_006763d0.cpp
PuzzleItemView0094 *FUN_00640e20(PuzzleWorldInfoView *info, nuvec_s *pos, f32 *dist_out, nuvec_s *pos_out) {
    f32 best = 1e9f;
    PuzzleItemView0094 *found = 0;
    if (info->puzzle == 0 || info->puzzle->items == 0) {
        return 0;
    }
    PuzzleItemView0094 *item = info->puzzle->items;
    for (i32 i = 0; i < info->puzzle->count; i++, item++) {
        f32 d = NuVecDistSqr(pos, &item->pos10, 0);
        if (d < best) {
            best = d;
            found = item;
        }
    }
    if (dist_out != 0) {
        *dist_out = best;
    }
    if (pos_out != 0 && found != 0) {
        NuVecDistSqr(pos, &found->pos10, 0);
        *pos_out = found->pos10;
    }
    return found;
}

// from lb1 gameapi/unk_006763a0.cpp
static PUZZLE_s *FUN_00640ef0(GameObject_s *obj) {
    WORLDINFO_s *info = WorldInfo_CurrentlyActive();
    if (info == 0 || info->puzzle_sys == 0 || info->puzzle_sys->puzzles == 0) {
        return 0;
    }
    PUZZLE_s *it = info->puzzle_sys->puzzles;
    if (it == 0) {
        return 0;
    }
    f32 best = obj->collision_radius * 2.5;
    i32 i;
    i32 found = -1;
    best = best * best;
    for (i = 0; i < WORLD->puzzle_sys->count; i++) {
        if (!it->solved && it->active && it->visible) {
            f32 d = NuVecXZDistSqr(&obj->lower_position, &it->v34, 0);
            if (d < best) {
                best = d;
                found = i;
            }
        }
        it++;
    }
    if (found != -1) {
        return &WORLD->puzzle_sys->puzzles[found];
    }
    return 0;
}

struct PuzzleWorldView {
    u8 pad0[0x5284 - 0x0];
    PuzzleSysView0094 *puzzle;
};

struct PuzzleObjView {
    char pad0[0x19c];
    nuvec_s pos19c;
};

struct WORLDINFO_s;

// from lb1 gameapi/unk_00640d70.cpp
static void Unk_00640fe0(PuzzleItemView0094 *item) {
    item->flags54 |= 4;
}

void Unk_InlineUser_00640fe0(PuzzleItemView0094 *item) {
    Unk_00640fe0(item);
}

i32 Unk640ff0Obj::Check() {
    if (this == 0) {
        return 0;
    }
    for (i32 i = 0; i < 9; i++) {
        if (i != f8a && b62[i] != i) {
            return 0;
        }
    }
    return 1;
}

struct Unk641020Obj {
    char pad0[0x50];
    f32 f50;
    u16 f54;
    char pad56[0x62 - 0x56];
    signed char grid[9]; // 0x62
    char pad6b[0x8a - 0x6b];
    signed char f8a;
    signed char f8b;
    signed char f8c;
    signed char f8d;
    signed char f8e;
    signed char f8f;
    signed char f90;
    signed char f91;
};

static i32 g_unk0093a26c = 1;

// Moves the cursor of the sliding puzzle one step (dir 0..3) and swaps the
// piece under it with the picked one. The original takes obj in eax, dir in
// esi (/GL register convention); the same-file caller is Unk_PuzzleShuffle.
static void Unk_PuzzleStep(Unk641020Obj *o, i32 dir) {
    if (o == NULL) {
        return;
    }
    signed char oldc = o->f8c;
    signed char oldb = o->f8d;
    if (g_unk0093a26c != 0) {
        if (dir == 0) {
            o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
            goto moved;
        }
        if (dir == 1) {
            o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
            goto moved;
        }
        if (dir == 2) {
            o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
            goto moved;
        }
        if (dir == 3) {
            o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
            goto moved;
        }
        return;
    } else {
        if (dir == 0) {
            o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
        } else if (dir == 1) {
            o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
        } else if (dir == 2) {
            o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
        } else if (dir == 3) {
            o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
        } else {
            return;
        }
    }
moved:
    if (o->f8c == oldc && o->f8d == oldb) {
        return;
    }
    o->f8e = oldc;
    i32 idx = o->f8d * 3 + o->f8c;
    o->f8f = oldb;
    o->f91 = o->grid[idx];
    o->f90 = o->f8a;
    o->f8b = idx;
    o->grid[o->f8b] = o->grid[o->f8a];
    o->grid[o->f90] = o->f91;
    o->f91 = -1;
    o->f50 = 0.0f;
}

struct Unklb1x_678_170Target {
    char pad0[0x34];
    f32 f34;
    char pad38[4];
    f32 f3c;
};

struct Unklb1x_678_170Obj {
    char pad0[0x5c];
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x9bc - 0x68];
    Unklb1x_678_170Target *target;
    char pad9c0[0x1440 - 0x9c0];
    f32 f1440;
    char pad1444[4];
    f32 f1448;
};

struct Unk641180Obj {
    u8 pad0[0x62];
    u8 dst[9];
    u8 src[4][9];
};

// The reverse of Unk_CopySlot: stores the 9 bytes at +0x62 into slot `slot`.

// from lb1 gameapi/unk_00640d70.cpp
static void Unk_CopySlot(Unk641180Obj *o, u32 slot) {
    if (o != NULL && slot <= 3) {
        o->dst[0] = o->src[slot][0];
        o->dst[1] = o->src[slot][1];
        o->dst[2] = o->src[slot][2];
        o->dst[3] = o->src[slot][3];
        o->dst[4] = o->src[slot][4];
        o->dst[5] = o->src[slot][5];
        o->dst[6] = o->src[slot][6];
        o->dst[7] = o->src[slot][7];
        o->dst[8] = o->src[slot][8];
    }
}

void Unk_InlineUser_00641180(Unk641180Obj *o, u32 slot) {
    Unk_CopySlot(o, slot);
}

static void Unk_StoreSlot(Unk641180Obj *o, u32 slot) {
    if (o != NULL && slot <= 3) {
        o->src[slot][0] = o->dst[0];
        o->src[slot][1] = o->dst[1];
        o->src[slot][2] = o->dst[2];
        o->src[slot][3] = o->dst[3];
        o->src[slot][4] = o->dst[4];
        o->src[slot][5] = o->dst[5];
        o->src[slot][6] = o->dst[6];
        o->src[slot][7] = o->dst[7];
        o->src[slot][8] = o->dst[8];
    }
}

extern "C" int qrand(void);

// Random walk of the puzzle cursor: `count` steps, saving the first three
// layouts after the cursor has moved.
static void Unk_PuzzleShuffle(Unk641020Obj *o, i32 count) {
    Unk641020Obj *p = o;
    i32 saved = 0;
    i32 i;
    if (count > 0 && p != NULL) {
        for (i = 0; i < count; i++) {
            Unk_PuzzleStep(p, qrand() / 21846);
            if (saved < 3 && i > 0) {
                Unk_StoreSlot((Unk641180Obj *)p, saved);
                saved++;
            }
        }
    }
}

extern i32 g_unk00960564;
#define SF_AT(p, o, T) (*(T *)((char *)(p) + (o)))
extern u32 g_unk0093312c;
extern u32 g_unk00933128;

struct Unk676fc0Part {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x18];
    nuvec_s target; // 0x34
    char pad40[0x10];
    f32 f50;       // 0x50
    u16 b0 : 1;    // 0x54
    u16 b1 : 1;    // 0x54 bit 1
    u16 b2 : 1;    // 0x54 bit 2
    u16 b3 : 1;    // 0x54 bit 3
    u16 b4 : 1;    // 0x54 bit 4
    u16 b5 : 1;    // 0x54 bit 5
    u16 state : 4; // 0x54 bits 6-9
    u16 count : 4; // 0x54 bits 10-13
    u16 b14 : 1;   // 0x54 bit 14
    u16 b15 : 1;   // 0x54 bit 15
    u16 f56;       // 0x56
    u16 f58;       // 0x58
    char pad5a[0x8];
    i8 board[9]; // 0x62
    char pad6b[0x1b];
    i8 cells[4]; // 0x86
    i8 blank;    // 0x8a
    i8 step;     // 0x8b
    i8 x;        // 0x8c
    i8 y;        // 0x8d
    i8 prev_x;   // 0x8e
    i8 prev_y;   // 0x8f
    i8 from;     // 0x90
    u8 piece;    // 0x91
};

u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;
extern f32 FRAMETIME;
extern u32 g_unk00933134;

struct Unk6768e0Obj {
    u8 pad0[0x62];
    u8 dst[9];
    u8 src[4][9];
};

struct Unk6764f0Obj {
    char pad0[0x50];
    f32 f50;
    u16 f54;
    char pad56[0xc];
    u8 b62[9];
};

void Unk_006764f0(void *unused, Unk6764f0Obj *o);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960e28;
struct Unk0062bf50;
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
void FUN_0062c880(char *obj, i32 item, i32 flag);
struct Unk0062c450Target;
struct Unk0062c450Obj;
Unk0062c450Target *FUN_0062c450(Unk0062c450Obj *o);
i32 ObjLandReady(GameObject_s *obj);
i64 GetUnk5f10f0(GameObject_s *p);
extern i16 g_unk00961ac8;
extern i32 g_unk00960e20;
extern i32 g_unk00960e24;

struct AIANTINODE;
extern "C" AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
static f32 g_unklb1x00968a70 = 1.0f;
static f32 g_unklb1x00968a74 = 0.2f;
static u8 g_unk00ad32bc;
static f32 g_unk0093a268 = 0.9f;

#define PUZZLE_DEC(v) ((v) - 1 <= 0 ? 0 : (v) - 1)
#define PUZZLE_INC(v) ((v) + 1 < 2 ? (v) + 1 : 2)

// from lb1 gameapi/unk_006763a0.cpp
// steps the puzzle the object is using: moves the cursor with the pad, then slides the piece or plays the solve animation
static void FUN_006412a0(GameObject_s *obj, Unk676fc0Part *part) {
    nuvec_s delta = v000;
    i32 left;
    i32 right;
    i32 up;
    i32 down;
    if (obj != NULL && part != NULL) {
        if (part->b0) {
            NuVecSub(&delta, &part->target, &part->pos);
            f32 radius = NuVecMagXZ(&delta);
            AIAntinodeCreateSingleFrame(&part->pos, radius);
        }
        // Filler: the reference and the __assume keep this read of the pad apart from the
        // later ones, so its load isn't shared with them. The original spelling isn't known.
        Unk_GameObject112c *&pad = (Unk_GameObject112c *&)obj->p112c;
        __assume(pad != 0);
        left = ((pad->left_pressed & GAMEPAD_DLEFT) || (obj->p112c->buttons_pressed & GAMEPAD_DLEFT)) ? 1 : 0;
        right = (((obj->p112c->left_pressed & GAMEPAD_DRIGHT) || (obj->p112c->buttons_pressed & GAMEPAD_DRIGHT)) ? 1 : 0);
        if (left && right) {
            left = right = 0;
        }
        up = (((obj->p112c->left_pressed & GAMEPAD_DUP) || (obj->p112c->buttons_pressed & GAMEPAD_DUP)) ? 1 : 0);
        down = (((obj->p112c->left_pressed & GAMEPAD_DDOWN) || (obj->p112c->buttons_pressed & GAMEPAD_DDOWN)) ? 1 : 0);
        if (up && down) {
            up = down = 0;
        }
        switch (part->state) {
            case 0:
                if (part->f50 <= 0.0f) {
                    i8 ox = part->x;
                    i8 oy = part->y;
                    if (g_unk0093a26c != 0) {
                        if (left) {
                            part->x = PUZZLE_DEC(part->x);
                            goto stepped;
                        }
                        if (right) {
                            part->x = PUZZLE_INC(part->x);
                            goto stepped;
                        }
                        if (up) {
                            part->y = PUZZLE_DEC(part->y);
                            goto stepped;
                        }
                        if (down) {
                            part->y = PUZZLE_INC(part->y);
                            goto stepped;
                        }
                        return;
                    } else {
                        if (left) {
                            part->x = PUZZLE_INC(part->x);
                        } else if (right) {
                            part->x = PUZZLE_DEC(part->x);
                        } else if (up) {
                            part->y = PUZZLE_INC(part->y);
                        } else if (down) {
                            part->y = PUZZLE_DEC(part->y);
                        } else {
                            return;
                        }
                    }
                stepped:
                    if (part->x != ox || part->y != oy) {
                        part->prev_x = ox;
                        i32 slot = part->y * 3 + part->x;
                        part->prev_y = oy;
                        part->piece = part->board[slot];
                        part->from = part->blank;
                        part->step = slot;
                        part->f50 = g_unk0093a25c;
                    }
                } else {
                    part->f50 -= FRAMETIME;
                    if (!part->b2) {
                        if (part->f50 <= 0.0f) {
                            part->board[part->from] = part->piece;
                            part->blank = part->step;
                            part->board[part->blank] = -1;
                            part->f50 = 0.0f;
                            part->piece = 0xff;
                            if (((Unk640ff0Obj *)part)->Check()) {
                                part->b2 = 1;
                                part->f50 = g_unk0093a25c;
                            }
                        }
                    } else if (part->f50 <= 0.0f) {
                        part->f50 = 0.0f;
                        part->b0 = 0;
                    }
                }
                break;
            case 1:
                switch (part->b5) {
                    case 1:
                        if (part->f50 > 0.0f) {
                            part->f50 -= FRAMETIME;
                            if (part->f50 <= g_unk0093a268 * 0.5) {
                                if (part->step != -1) {
                                    u8 bit = 1 << part->step;
                                    if (!(g_unk00ad32bc & bit)) {
                                        g_unk00ad32bc |= bit;
                                        GameAudio_PlaySfx(0x8a, &part->pos, 0, 0);
                                    }
                                }
                            }
                            if (part->f50 <= 0.0f) {
                                if (part->step == -1) {
                                    part->f50 = g_unk0093a268;
                                    part->step = 0;
                                } else {
                                    part->step++;
                                    if (part->step == (i8)part->count) {
                                        part->step = 0;
                                        part->f50 = g_unklb1x00968a70 * 0.5;
                                        part->b5 = 0;
                                        part->b14 = 1;
                                        part->b15 = 0;
                                        part->x = 1;
                                        part->y = 1;
                                    } else {
                                        part->f50 = g_unk0093a268;
                                    }
                                }
                            }
                        } else {
                            part->b5 = 0;
                            part->f50 = 0.0f;
                            part->step = 0;
                        }
                        break;
                    case 0:
                        if (!part->b14) {
                            if (left) {
                                i32 ox = part->x;
                                part->x = PUZZLE_DEC(part->x);
                                if (ox != part->x) {
                                    goto moved;
                                }
                            } else if (right) {
                                i32 ox = part->x;
                                part->x = PUZZLE_INC(part->x);
                                if (ox != part->x) {
                                    goto moved;
                                }
                            } else if (up) {
                                i32 oy = part->y;
                                part->y = PUZZLE_DEC(part->y);
                                if (oy != part->y) {
                                    goto moved;
                                }
                            } else if (down) {
                                i32 oy = part->y;
                                part->y = PUZZLE_INC(part->y);
                                if (oy != part->y) {
                                moved:
                                    GameAudio_PlaySfx(0x8e, &part->pos, 0, 0);
                                }
                            }
                        }
                        if (part->f50 > 0.0f) {
                            part->f50 -= FRAMETIME;
                        }
                        if (part->f50 <= 0.0f) {
                            if (part->b14) {
                                part->b14 = 0;
                            }
                            if (part->b4) {
                                part->f50 = g_unklb1x00968a70;
                                part->b4 = 0;
                                part->b5 = 1;
                                part->f58 = 0;
                                part->f56 = 0;
                                part->step = -1;
                                g_unk00ad32bc = 0;
                            } else if (part->b3) {
                                part->b3 = 0;
                                part->b15 = 1;
                                part->f58 |= 1 << part->cells[part->step];
                                part->f50 = g_unklb1x00968a70;
                            } else {
                                part->f50 = 0.0f;
                            }
                        }
                        if (part->f50 == 0.0f && part->b15) {
                            part->b0 = 0;
                            part->b2 = 1;
                        }
                        break;
                }
                break;
        }
    }
}

// from lb1 gameapi/unk_006763d0.cpp
// Sliding-puzzle player state machine: grabs the puzzle (the character that
// matches g_unk00960564 is the one currently at it), steps its pieces and
// lets go again.
void FUN_00641860(GameObject_s *obj_, i32 hold) {
    char *obj = (char *)obj_;
    nuvec_s vec = v000;
    WORLDINFO_s *world;
    u32 a;
    u32 b;
    u32 had;
    world = WorldInfo_CurrentlyActive();
    if (obj == NULL || world == NULL || g_unk00960564 == -1) {
        return;
    }
    b = SF_AT(SF_AT(obj, 0x1114, char *), 8, u32) & g_unk0093312c;
    a = SF_AT(SF_AT(obj, 0x1114, char *), 8, u32) & g_unk00933128;
    had = (SF_AT(obj, 0x137c, u32) >> 0x12) & 1;
    SF_AT(obj, 0x137c, u32) &= 0xfffbffff;
    if (SF_AT(obj, 0x9c5, i8) == g_unk00960564) {
        Unk676fc0Part *part;
        if ((PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x100000) != 0) {
            i32 slot;
            if (Unk_005d8120((u8 *)obj, 0x100000, 0, 1, 0) == NULL) {
                SF_AT(obj, 0x9c5, u8) = 0xff;
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
                return;
            }
            slot = SF_AT(obj, 0x9ba, i16);
            if (SF_AT(SF_AT(SF_AT(obj, 0x50, char *), 0xc, char *), slot * 4, i32) != 0 &&
                AnimPlaying((ANIMPACKET_s *)(obj + 8), slot, 1, 0) == NULL) {
                return;
            }
            SF_AT(obj, 0x980, f32) += FRAMETIME;
            part = SF_AT(obj, 0x9a8, Unk676fc0Part *);
            if (part != NULL && (!part->b2 || part->b0) && (SF_AT(SF_AT(obj, 0x1114, char *), 8, u32) & g_unk00933134) == 0) {
                if (hold == 0 && b == 0 && a == 0) {
                    FUN_006412a0((GameObject_s *)obj, part);
                } else {
                    switch (part->state) {
                        case 0:
                            if (part->b5 < 3) {
                                Unk_CopySlot((Unk641180Obj *)part, 2 - part->b5);
                                SF_AT(obj, 0x9a8, Unk676fc0Part *)->b5 -= 1;
                            } else {
                                Unk_006764f0(world, (Unk6764f0Obj *)part);
                            }
                            break;
                        case 1: {
                            Unk676fc0Part *p = SF_AT(obj, 0x9a8, Unk676fc0Part *);
                            if ((hold != 0 || a != 0 || b != 0) && p->f50 == 0.0f) {
                                i32 cell = p->y * 3 + p->x;
                                if (cell == p->cells[p->step]) {
                                    p->f50 = g_unklb1x00968a74;
                                    p->f56 |= 1 << cell;
                                    if (p->step == (i8)(p->count - 1)) {
                                        p->b3 = 1;
                                        GameAudio_PlaySfx(0x8d, &p->pos, 0, 0);
                                    } else {
                                        GameAudio_PlaySfx(0x8b, &p->pos, 1, 0);
                                        p->step += 1;
                                    }
                                } else {
                                    p->b4 = 1;
                                    GameAudio_PlaySfx(0x8c, &p->pos, 0, 0);
                                    p->f50 = g_unklb1x00968a70;
                                }
                            }
                            break;
                        }
                    }
                }
            } else {
                SF_AT(obj, 0x9d5, u8) |= 1;
                SF_AT(obj, 0x9c5, u8) = 0xff;
                if (part != NULL) {
                    part->f50 = g_unklb1x00968a74;
                    part->f58 = 0;
                    part->f56 = 0;
                    part->step = -1;
                    g_unk00ad32bc = 0;
                    part->b4 = 0;
                    part->b5 = 1;
                }
            }
            part = SF_AT(obj, 0x9a8, Unk676fc0Part *);
            if (part != NULL && part->b2) {
                Hint_SetComplete(g_unk00960e28);
            }
            if (SF_AT(obj, 0x9c5, i8) == -1) {
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            }
            return;
        }
        SF_AT(obj, 0x9c5, u8) = 0xff;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        return;
    }
    if (((i32(*)(char *, i32))IsUnk0062bf50Clear)(obj, 0x1d) != 0) {
        PUZZLE_s *item = FUN_00640ef0((GameObject_s *)obj);
        if (item != NULL) {
            FUN_0062c880(obj, (i32)item, 0x1d);
        }
    }
    if (SF_AT(obj, 0xb4c, i32) != 0 && SF_AT(obj, 0xb6a, u8) == 0x1d) {
        char *target = (char *)FUN_0062c450((Unk0062c450Obj *)obj);
        if (target != NULL) {
            SF_AT(obj, 0x137c, u32) |= 0x40000;
            if (had == 0) {
                Unk_005d8120((u8 *)obj, 0x100000, 0, 1, 0);
            }
            if (hold != 0 && SF_AT(obj, 0x24d, u8) != 0 && ObjLandReady((GameObject_s *)obj) != 0 &&
                (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x100000) != 0) {
                if ((GetUnk5f10f0((GameObject_s *)obj) & 0x100000) == 0) {
                    Unk_005d8120((u8 *)obj, 0x100000, 0, 1, 1);
                    return;
                }
                SF_AT(obj, 0x9c5, u8) = (u8)g_unk00960564;
                SF_AT(obj, 0x9a8, char *) = target;
                SF_AT(obj, 0x9ba, i16) = g_unk00961ac8;
                SF_AT(obj, 0x980, f32) = 0.0f;
                NuVecSub((NUVEC *)&vec, (NUVEC *)(target + 0x10), (NUVEC *)(obj + 0x80));
                SF_AT(obj, 0x5a, u16) = (u16)NuAtan2D(vec.x, vec.z);
                Hint_SetComplete(g_unk00960e20);
                Hint_SetComplete(g_unk00960e24);
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            } else {
                SF_AT(obj, 0x128c, u32) |= 0x80;
            }
        }
    }
}

#define SF_AT(p, o, T) (*(T *)((char *)(p) + (o)))
struct GameObject_s;
extern "C" nuvec_s v000;

struct Unklb1x_676_fc0Part {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x18];
    nuvec_s target; // 0x34
    char pad40[0x10];
    f32 f50;       // 0x50
    u16 b0 : 1;    // 0x54
    u16 b1 : 1;    // 0x54 bit 1
    u16 b2 : 1;    // 0x54 bit 2
    u16 b3 : 1;    // 0x54 bit 3
    u16 b4 : 1;    // 0x54 bit 4
    u16 b5 : 1;    // 0x54 bit 5
    u16 state : 4; // 0x54 bits 6-9
    u16 count : 4; // 0x54 bits 10-13
    u16 b14 : 1;   // 0x54 bit 14
    u16 b15 : 1;   // 0x54 bit 15
    u16 f56;       // 0x56
    u16 f58;       // 0x58
    char pad5a[0x8];
    i8 board[9]; // 0x62
    char pad6b[0x1b];
    i8 cells[4]; // 0x86
    i8 blank;    // 0x8a
    i8 step;     // 0x8b
    i8 x;        // 0x8c
    i8 y;        // 0x8d
    i8 prev_x;   // 0x8e
    i8 prev_y;   // 0x8f
    i8 from;     // 0x90
    u8 piece;    // 0x91
};

#define PAD_AT(o) SF_AT(o, 0x112c, char *)
// A direction counts when it is held or was just pressed.
#define PAD_DIR(o, mask) (((SF_AT(PAD_AT(o), 0x10, u32) & mask) || (SF_AT(PAD_AT(o), 8, u32) & mask)) ? 1 : 0)
#define PUZZLE_DEC(v) ((v) - 1 <= 0 ? 0 : (v) - 1)
#define PUZZLE_INC(v) ((v) + 1 < 2 ? (v) + 1 : 2)

struct PuzzleItem {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x34 - 0x1c];
    nuvec_s target; // 0x34
    char pad40[0x50 - 0x40];
    f32 timer;       // 0x50
    u16 active : 1;  // 0x54
    u16 visible : 1; // 0x54 bit 1
    u16 solved : 1;  // 0x54 bit 2
    u16 b3 : 1;      // 0x54 bit 3
    u16 failed : 1;  // 0x54 bit 4
    u16 showing : 1; // 0x54 bit 5
    u16 type : 4;    // 0x54 bits 6-9
    u16 length : 4;  // 0x54 bits 10-13
    u16 fade_in : 1; // 0x54 bit 14
    u16 finish : 1;  // 0x54 bit 15
    u16 pressed;     // 0x56, one bit per cell
    u16 lit;         // 0x58, one bit per cell
    u16 x_rotation;  // 0x5a
    u16 y_rotation;  // 0x5c
    u16 target_xrot; // 0x5e
    u16 target_zrot; // 0x60
    i8 grid[9];      // 0x62
    char pad6b[0x86 - 0x6b];
    i8 sequence[4];  // 0x86
    i8 empty_cell;   // 0x8a
    i8 step;         // 0x8b
    i8 column;       // 0x8c
    i8 row;          // 0x8d
    i8 old_column;   // 0x8e
    i8 old_row;      // 0x8f
    i8 old_cell;     // 0x90
    i8 moving_piece; // 0x91
    char pad92[2];
};

struct PuzzleSys {
    PuzzleItem *items;
    i32 count;
    nuhspecial_s pieces[9]; // 0x08
};

extern "C" nuvec_s v001;

extern "C" void NuMtxSetRotationX(numtx_s *m, i32 a);

extern "C" void NuMtxRotateY(numtx_s *m, i32 a);

extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);

extern "C" void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);

extern "C" void NuMtxPreScaleVU0(numtx_s *m, nuvec_s *s);

extern "C" void NuMtxPreScaleU(numtx_s *m, f32 s);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix, u32 colour);

void SetLevelLights(void *set, f32 scale);

void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation, u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// Draws the puzzles: type 1 is the "repeat the sequence" board (cells glow),
// the others are the sliding puzzle (the empty cell is outlined).
void Puzzles_Draw(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    nuvec_s min = v000;
    nuvec_s max = v000;
    nuvec_s pos = v000;
    nuvec_s piece_pos = v000;
    nuvec_s dest_pos = v000;
    nuvec_s offset = v000;
    nuvec_s scale = v001;
    PuzzleSys *sys = (PuzzleSys *)world->puzzle_sys;
    PuzzleItem *item = sys->items;
    numtx_s mtx;
    numtx_s box_mtx;
    numtx_s glow_mtx;
    nuhspecial_s *special;
    f32 width;
    f32 height;
    f32 left;
    f32 drop;
    f32 size;
    f32 blend;
    f32 pulse;
    f32 alpha;
    i16 cell;
    i32 row;
    i32 column;
    i32 i;
    NuFmod(GameTimer.time_elapsed, 5.0f);
    for (i = 0; i < sys->count; i++, item++) {
        if (item->visible) {
            NuSpecialGetBounds(sys->pieces, &min, &max);
            width = max.x - min.x;
            height = max.y - min.y;
            pos = v000;
            left = 0.0f - width;
            pos.y += height;
            size = width * 6.56168f;
            switch (item->type) {
                default:
                    cell = 0;
                    offset.x = width;
                    drop = -height;
                    offset.y = drop;
                    for (row = 0; row < 3; row++) {
                        pos.x = left;
                        for (column = 0; column < 3; column++) {
                            special = &sys->pieces[item->grid[cell]];
                            if (item->moving_piece != -1 && item->grid[cell] == item->moving_piece) {
                                piece_pos.x = (item->old_column - 1) * width;
                                piece_pos.y = item->old_row * drop + height;
                                blend = 1.0 - (NuCosApprox(-(i32)((1.0f - item->timer * (1.0f / g_unk0093a25c)) * -32768.0)) + 1.0) * 0.5;
                                NuVecSub(&piece_pos, &piece_pos, &pos);
                                dest_pos = piece_pos;
                                NuVecScale(&piece_pos, &piece_pos, blend);
                                NuVecSub(&dest_pos, &dest_pos, &piece_pos);
                                NuVecAdd(&piece_pos, &piece_pos, &pos);
                                NuVecAdd(&dest_pos, &dest_pos, &pos);
                            } else {
                                dest_pos = pos;
                                piece_pos = pos;
                            }
                            NuMtxSetRotationX(&mtx, item->x_rotation);
                            NuMtxRotateY(&mtx, item->y_rotation);
                            NuMtxTranslate(&mtx, &item->pos);
                            if (item->moving_piece != -1) {
                                if (item->grid[cell] == item->moving_piece) {
                                    if (!item->solved && item->active) {
                                        box_mtx = mtx;
                                        NuMtxPreTranslate(&box_mtx, &dest_pos);
                                        NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
                                    }
                                    box_mtx = mtx;
                                    NuMtxPreTranslate(&mtx, &piece_pos);
                                    NuSpecialDrawAt(special, &mtx);
                                } else if (cell != item->empty_cell) {
                                    box_mtx = mtx;
                                    NuMtxPreTranslate(&mtx, &piece_pos);
                                    NuSpecialDrawAt(special, &mtx);
                                }
                            } else if (cell == item->empty_cell) {
                                if (!item->solved && item->active) {
                                    box_mtx = mtx;
                                    NuMtxPreTranslate(&box_mtx, &dest_pos);
                                    NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
                                }
                            } else {
                                NuMtxPreTranslate(&mtx, &piece_pos);
                                NuSpecialDrawAt(special, &mtx);
                            }
                            if (cell == 8) {
                                special = &sys->pieces[8];
                                NuMtxSetRotationX(&mtx, item->x_rotation);
                                NuMtxRotateY(&mtx, item->y_rotation);
                                NuMtxTranslate(&mtx, &item->pos);
                                if (item->solved && item->active) {
                                    blend = 1.0 - (NuCosApprox(-(i32)(item->timer * (1.0f / g_unk0093a25c) * -32768.0)) + 1.0) * 0.5;
                                    offset.z = (max.z - min.z) * blend + 0.0;
                                } else if (item->solved && !item->active) {
                                    offset.z = 0.0f;
                                } else {
                                    offset.z += (max.z - min.z) * 0.5;
                                }
                                NuMtxPreTranslate(&mtx, &offset);
                                NuSpecialDrawAt(special, &mtx);
                            }
                            pos.x += width;
                            cell++;
                        }
                        pos.y -= height;
                    }
                    break;
                case 1:
                    cell = 0;
                    for (row = 0; row < 3; row++) {
                        pos.x = left;
                        for (column = 0; column < 3; column++) {
                            special = &sys->pieces[cell];
                            NuMtxSetRotationX(&mtx, item->x_rotation);
                            NuMtxRotateY(&mtx, item->y_rotation);
                            NuMtxTranslate(&mtx, &item->pos);
                            NuMtxPreTranslate(&mtx, &pos);
                            alpha = 0.0f;
                            if (item->showing) {
                                if (item->step != -1 && cell == item->sequence[item->step]) {
                                    f32 magnitude;
                                    alpha = NuCosApprox(-(i32)(item->timer * (1.0f / g_unk0093a268) * -32768.0));
                                    *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                                    alpha = (1.0f - magnitude) * 0.75 + 0.0;
                                }
                            } else if (item->pressed & (1 << cell)) {
                                if (item->failed) {
                                    if (item->timer > 0.0f) {
                                        f32 magnitude;
                                        alpha = NuCosApprox(-(i32)(item->timer * (1.0f / g_unklb1x00968a70) * -32768.0));
                                        *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                                        alpha = 1.0f - (1.0f - magnitude);
                                    }
                                } else if (item->lit & (1 << cell)) {
                                    if (item->finish) {
                                        if (item->timer > 0.0f) {
                                            alpha =
                                                (1.0 -
                                                 (NuCosApprox(-(i32)(item->timer * (1.0f / g_unklb1x00968a70) * -32768.0)) + 1.0) * 0.5) *
                                                    0.75 +
                                                0.0;
                                        }
                                    } else {
                                        alpha += 0.75;
                                    }
                                } else if (item->timer > 0.0f) {
                                    alpha = (1.0 - (1.0 - (NuCosApprox(-(i32)(item->timer * (1.0f / g_unklb1x00968a74) * -32768.0)) + 1.0) *
                                                              0.5)) *
                                                0.75 +
                                            0.0;
                                } else {
                                    alpha += 0.75;
                                    item->lit |= 1 << cell;
                                }
                            } else if (item->failed) {
                                if (item->timer > 0.0f) {
                                    f32 magnitude;
                                    alpha = NuCosApprox(-(i32)(item->timer * (1.0f / g_unklb1x00968a70) * -32768.0));
                                    *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                                    alpha = 1.0f - (1.0f - magnitude);
                                }
                            }
                            if (item->failed) {
                                SetLevelLights(world->rtl_set, alpha);
                            }
                            NuSpecialDrawAt(special, &mtx);
                            if (alpha != 0.0f) {
                                scale.y = scale.x = scale.z = size;
                                glow_mtx = mtx;
                                NuMtxPreScaleVU0(&glow_mtx, &scale);
                                scale.x = scale.y = 0.0f;
                                scale.z = -0.0005f;
                                NuMtxPreTranslate(&glow_mtx, &scale);
                                if (item->failed) {
                                    if ((item->pressed & (1 << cell)) && item->timer >= g_unklb1x00968a70 * 0.5) {
                                        alpha *= 0.75;
                                        NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
                                    }
                                } else {
                                    NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
                                }
                            }
                            pos.x += width;
                            cell++;
                        }
                        pos.y -= height;
                    }
                    SetLevelLights(world->rtl_set, 1.0f);
                    if (item->active) {
                        pos = v000;
                        pos.x -= width;
                        pos.y += height;
                        pos.x += item->column * width;
                        pos.y -= item->row * height;
                        NuMtxSetRotationX(&mtx, item->x_rotation);
                        NuMtxRotateY(&mtx, item->y_rotation);
                        NuMtxTranslate(&mtx, &item->pos);
                        NuMtxPreTranslate(&mtx, &pos);
                        NuMtxPreScaleU(&mtx, size);
                        if (item->finish) {
                            if (item->timer > 0.0f) {
                                pulse = 1.0 - (NuCosApprox(-(i32)(item->timer * (1.0f / g_unklb1x00968a70) * -32768.0)) + 1.0) * 0.5;
                            } else {
                                pulse = 0.0f;
                            }
                        } else if (item->showing && !item->fade_in) {
                            pulse = 0.0f;
                        } else if (item->fade_in) {
                            pulse = 1.0 - (NuCosApprox((i32)(item->timer * (1.0 / (g_unklb1x00968a70 * 0.5)) * 16384.0 + 32768.0)) + 1.0);
                        } else if (item->failed) {
                            pulse = NuCosApprox((i32)(item->timer * (1.0f / g_unklb1x00968a70) * 16384.0 + 32768.0)) + 1.0;
                        } else {
                            pulse = 1.0f;
                        }
                        if (NuSpecialExistsFn(&g_puzzleTarget)) {
                            NuMtxPreScaleU(&mtx, pulse);
                            NuSpecialDrawAt(&g_puzzleTarget, &mtx);
                        }
                    }
                    break;
            }
            if (item->active && !item->solved) {
                FloorTarget_Draw(world, &item->target, item->target_xrot, item->target_zrot, 1.0f, 1.0f, -1, -1);
            }
        }
    }
}

struct Unk678140Target;

struct Unk678140Target {
    u8 pad0[0x34 - 0x0];
    f32 f34; // 0x34
    u8 pad38[0x3c - 0x38];
    f32 f3c; // 0x3c
};

// from lb1 gameapi/unk_006763a0.cpp
i32 FUN_00642a10(GameObject_s *o) {
    Unk678140Target *t = (Unk678140Target *)o->techno;
    o->v13a4.x = (t->f34 - o->position.x) * 5.0;
    o->v13a4.z = (t->f3c - o->position.z) * 5.0;
    return 0;
}

typedef struct PUZZLEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} PUZZLEPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
static char *Puzzle_OutputName[1] = {"Solved"};

void *Puzzle_AllocateProgress(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(PUZZLEPROGRESS));
}

void Puzzle_ClearProgress(void *world, void *progress_ptr) {
    PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

void Puzzle_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Puzzle_ClearProgress(NULL, progress);
    if (world == NULL) {
        return;
    }
    PUZZLE *puzzle = world->puzzle_sys->puzzles;
    if (puzzle != NULL) {
        for (i32 i = 0; i < world->puzzle_sys->count; i++, puzzle++) {
            if (i >= 4) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!puzzle->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!puzzle->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" u16 EdFileReadUnsignedShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" nuvec_s ShadNorm;
extern f32 g_unklb1x009ca98c;

extern "C" void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

extern "C" void NewTerrPlatformsOff(void);

extern "C" f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);

struct PuzzleView {
    u8 pad0[0x34];
    nuvec_s v34;
    u8 pad40[0x50 - 0x40];
    f32 f50;
    u8 pad54[0x56 - 0x54];
    u16 s56;
    u8 pad58[0x5e - 0x58];
    u16 s5e;
    u16 s60;
    u8 b62[9];
    u8 pad6b[0x86 - 0x6b];
    u8 b86[4];
    u8 pad8a;
    u8 b8b;
    u8 b8c;
    u8 b8d;
    u8 pad8e[2];
    u8 b90;
};

void Puzzle_InitShadow(PUZZLE *puzzle) {
    PuzzleView *v = (PuzzleView *)puzzle;
    char order[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, -1};
    char n = 9;
    NewTerrPlatformsOff();
    f32 h = GameShadow(0, &v->v34, g_unklb1x009ca98c, -1);
    v->v34.y = h;
    if (h != 2000000.0) {
        v->v34.y = h + (f64)0.005f;
        FindAnglesZX(&ShadNorm, &v->s5e, &v->s60);
    }
    *(u16 *)((u8 *)puzzle + 0x54) &= 0x3fdb;
    switch ((*(u16 *)((u8 *)puzzle + 0x54) >> 6) & 0xf) {
        case 1:
            v->f50 = g_unk0093a268;
            *(u16 *)((u8 *)puzzle + 0x54) = (*(u16 *)((u8 *)puzzle + 0x54) & 0xd3ff) | 0x1000;
            v->b8c = 1;
            v->b8d = 1;
            v->b8b = 0xff;
            g_unk00ad32bc = 0;
            for (i32 i = 0; i < 9; i++) {
                v->b62[i] = i;
            }
            *(u16 *)((u8 *)puzzle + 0x54) |= 0x20;
            v->b8c = 1;
            v->b8d = 1;
            v->b90 = 0;
            memset(&v->b86[0], -1, 4);
            for (i32 i = 0; i < 4; i++) {
                char k = (char)(qrand() / (0xffff / n + 1));
                v->b86[i] = order[k];
                for (i32 j = k; j < n; j++) {
                    order[j] = order[j + 1];
                }
                n--;
            }
            v->s56 = 0;
    }
}

void Puzzles_Reset(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
    if (world == NULL) {
        return;
    }
    PUZZLE *puzzle = world->puzzle_sys->puzzles;
    if (puzzle != NULL) {
        for (i32 i = 0; i < world->puzzle_sys->count; i++, puzzle++) {
            Puzzle_InitShadow(puzzle);
            if (progress != NULL && i < 4) {
                i32 word = i / 32;
                u32 bit = 1 << (i & 31);
                puzzle->visible = (progress->visible[word] & bit) != 0;
                puzzle->active = (progress->active[word] & bit) != 0;
            }
        }
    }
}

i32 Puzzles_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    nuvec_s offset = v000;
    PUZZLE *puzzle;
    i32 version;
    i32 count;
    i32 i;

    if (world->puzzle_sys == NULL || world->puzzle_sys->puzzles == NULL || world->puzzle_sys->count != 0) {
        return 0;
    }
    version = EdFileReadInt();
    count = EdFileReadInt();
    world->puzzle_sys->count = 0;
    puzzle = world->puzzle_sys->puzzles;
    for (i = 0; i < count; i++, puzzle++) {
        i32 len = EdFileReadChar();
        EdFileRead(puzzle->name, len);
        EdFileReadNuVec(&puzzle->pos);
        puzzle->f4c = EdFileReadFloat();
        puzzle->b6 |= (u8)EdFileReadChar();
        puzzle->s5a = EdFileReadUnsignedShort();
        puzzle->s5c = EdFileReadUnsignedShort();
        if (version >= 3) {
            EdFileReadNuVec(&puzzle->v40);
        } else {
            puzzle->v40 = puzzle->pos;
        }
        if (version >= 4) {
            EdFileReadNuVec(&puzzle->v34);
        } else {
            offset = v000;
            offset.z = 0.35f;
            NuVecRotateY(&offset, &offset, puzzle->s5c + 0x8000);
            NuVecAdd(&puzzle->v34, &offset, &puzzle->pos);
        }
        world->puzzle_sys->count++;
    }
    for (i = 0; i < world->puzzle_sys->count; i++) {
        puzzle = &world->puzzle_sys->puzzles[i];
        puzzle->active = 1;
        puzzle->visible = 1;
    }
    return 1;
}

void *Puzzles_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    VARIPTR start = world->buf104;
    world->puzzle_sys = NULL;
    if (world->current_level->max_puzzles > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->puzzle_sys = (PUZZLESYS *)world->buf104.void_ptr;
        world->buf104.addr += sizeof(PUZZLESYS);
        if (world->puzzle_sys != NULL) {
            memset(world->puzzle_sys, 0, sizeof(PUZZLESYS));
            world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
            world->puzzle_sys->puzzles = (PUZZLE *)world->buf104.void_ptr;
            world->buf104.addr += world->current_level->max_puzzles * sizeof(PUZZLE);
            memset(world->puzzle_sys->puzzles, 0, world->current_level->max_puzzles * sizeof(PUZZLE));
            return world->puzzle_sys->puzzles;
        }
        world->buf104 = start;
    }
    return NULL;
}

i32 Puzzle_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_puzzles : 0;
}

void Puzzle_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->puzzle_sys != NULL && world->puzzle_sys->puzzles != NULL) {
        for (i32 i = 0; i < world->puzzle_sys->count; i++) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->puzzle_sys->puzzles[i]);
        }
    }
}

char *Puzzle_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return (char *)gizmo->object;
    }
    return NULL;
}

i32 Puzzle_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL && output_index == 0 && ((PUZZLE *)gizmo->object)->solved) {
        return 1;
    }
    return 0;
}

char *Puzzle_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 0) {
        return Puzzle_OutputName[output_index];
    }
    return NULL;
}

i32 Puzzle_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void Puzzle_Activate(GIZMO *gizmo, i32 active) {
    PUZZLE *puzzle = (PUZZLE *)gizmo->object;
    if (active) {
        puzzle->active = 1;
    } else {
        puzzle->active = 0;
    }
}

void Puzzle_SetVisibility(GIZMO *gizmo, i32 visible) {
    ((PUZZLE *)gizmo->object)->visible = visible;
}

i32 Puzzle_GetVisibility(GIZMO *gizmo) {
    if (gizmo != NULL && ((PUZZLE *)gizmo->object)->visible) {
        return 1;
    }
    return 0;
}

struct Unk00643140Item {
    i16 type; // 0x00
    char pad2[0x16 - 2];
    u8 b16; // 0x16
};

extern GameObject_s *Player[8];

// from lb1 gameapi/unk_006763d0.cpp
i32 Unk_00643140(Unk00643140Item *item) {
    if (item->b16 != 0 || item->type == -1) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *o = Player[i];
        if (o != NULL && (o->b1fc & 0x80) != 0) {
            if (g_unk00960564 != -1 && o->b9db == g_unk00960564) {
                if (item->type == g_unk00960e28) {
                    return 1;
                }
            } else if (o->flags1310 & 0x80) {
                if (PlayerItems_GetAllCarriedItemFlags(o) & 0x100000) {
                    if (item->type == g_unk00960e24) {
                        return 1;
                    }
                } else if (item->type == g_unk00960e20) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct Unklb1x006788a0Item {
    i16 type; // 0x00
    char pad2[0x16 - 2];
    u8 b16; // 0x16
};

struct Unklb1x006788a0Obj {
    char pad0[0x1fc];
    u8 f1fc;
    char pad1fd[0x9db - 0x1fd];
    signed char b9db;
    char pad9dc[0x1310 - 0x9dc];
    u32 f1310;
};

void Unk_006431f0(void *unused, Unk641020Obj *o) {
    if (o != NULL) {
        for (i32 i = 0; i < 9; i++) {
            o->grid[i] = i;
        }
        o->f54 &= 0xfffb;
        o->f50 = 0.0f;
        Unk_PuzzleShuffle(o, 0x40);
    }
}

void Puzzles_PostLoadUnk00643260(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world == NULL) {
        return;
    }
    PUZZLESYS *sys = world->puzzle_sys;
    if (sys == NULL) {
        return;
    }
    PUZZLE *puzzle = sys->puzzles;
    for (i32 i = 0; i < sys->count; i++, puzzle++) {
        puzzle->b6 = 1;
        switch (puzzle->b6) {
            case 1:
                break;
            default: {
                Unk641020Obj *o = (Unk641020Obj *)puzzle;
                o->f8a = 8;
                o->f8c = 2;
                o->f8d = 2;
                o->f8e = 2;
                o->f8f = 2;
                o->f91 = -1;
                o->f54 &= 0xbfff;
                Unk_006431f0(world, o);
                Unk_FindGridEight((Unk640dc0Obj *)o);
            }
        }
    }
}

static char *Puzzle_Prefix = "PZL_";
i32 puzzle_gizmotype_id = -1;

ADDGIZMOTYPE *Puzzle_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.prefix = Puzzle_Prefix;
    addtype.progress_size = 0;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    addtype.name = "Puzzle";
    addtype.fns.get_max_gizmos_fn = Puzzle_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Puzzle_AddGizmos;
    addtype.fns.draw_fn = Puzzles_Draw;
    addtype.fns.get_gizmo_name_fn = Puzzle_GetGizmoName;
    addtype.fns.get_output_fn = Puzzle_GetOutput;
    addtype.fns.get_output_name_fn = Puzzle_GetOutputName;
    addtype.fns.get_num_outputs_fn = Puzzle_GetNumOutputs;
    addtype.fns.activate_fn = Puzzle_Activate;
    addtype.fns.set_visibility_fn = Puzzle_SetVisibility;
    addtype.fns.get_visibility_fn = Puzzle_GetVisibility;
    addtype.fns.allocate_progress_data_fn = Puzzle_AllocateProgress;
    addtype.fns.clear_progress_fn = Puzzle_ClearProgress;
    addtype.fns.store_progress_fn = Puzzle_StoreProgress;
    addtype.fns.reset_fn = Puzzles_Reset;
    addtype.fns.reserve_buffer_space_fn = Puzzles_ReserveBufferSpace;
    addtype.fns.load_fn = Puzzles_Load;
    addtype.fns.pre_load_fn = Puzzle_PreLoad;
    addtype.fns.post_load_fn = Puzzles_PostLoadUnk00643260;
    puzzle_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 gameapi/unk_006763d0.cpp
void Unk_00643430(char *unused) {
}

typedef struct TELEPORT_s {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    nuvec_s v40; // 0x40
    nuvec_s v4c; // 0x4c
    nuvec_s v58; // 0x58
    nuvec_s v64; // 0x64
    nuvec_s v70; // 0x70
    nuvec_s v7c; // 0x7c
    f32 f88;     // 0x88
    f32 f8c;     // 0x8c
    f32 f90;     // 0x90
    f32 f94;     // 0x94
    f32 f98;     // 0x98
    f32 f9c;     // 0x9c
    u8 pada0[0xaa - 0xa0];
    u16 saa;        // 0xaa
    u16 sac;        // 0xac
    u16 sae;        // 0xae
    u8 visible : 1; // 0xb0
    u8 enabled : 1; // 0xb0 bit 1
    u8 active : 1;  // 0xb0 bit 2, occupied
    u8 padb1[0xb4 - 0xb1];
    nuhspecial_s special_b4; // 0xb4
    nuhspecial_s special_c0; // 0xc0
    nuhspecial_s special_cc; // 0xcc
    nuhspecial_s special_d8; // 0xd8
    u16 rot[4];              // 0xe4
    numtx_s mtx[2];          // 0xec
    u16 s16c;                // 0x16c
    u16 s16e;                // 0x16e
    u16 s170;                // 0x170
    u16 s172;                // 0x172
    f32 f174;                // 0x174
} TELEPORT;

static f32 NuFabs_00643440(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

f32 Unk_InlineUser_00643440(f32 f) {
    return NuFabs_00643440(f);
}

static void VuVecSet_00643460(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00643460(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00643460(v, x, y, z, w);
}

// from lb1 gameapi/unk_0066c280.cpp
TELEPORT *Teleport_FindNearest(char *world, nuvec_s *pos, f32 *out_dist, nuvec_s *out_pos) {
    f32 best = 1e9f;
    TELEPORT *found = NULL;
    TELEPORT *t = *(TELEPORT **)(world + 0x475c);
    i32 i;
    for (i = 0; i < *(i32 *)(world + 0x4760); i++) {
        f32 d = NuVecDistSqr(pos, &t->v70, 0);
        f32 d2 = NuVecDistSqr(pos, &t->v7c, 0);
        if (d2 < d) {
            d = d2;
        }
        if (d < best) {
            best = d;
            found = t;
        }
        t++;
    }
    if (out_dist) {
        *out_dist = best;
    }
    if (out_pos && found) {
        f32 a = NuVecDistSqr(pos, &found->v70, 0);
        f32 b = NuVecDistSqr(pos, &found->v7c, 0);
        if (b < a) {
            *out_pos = found->v7c;
        } else {
            *out_pos = found->v70;
        }
    }
    return found;
}

#define READSTRING006435a0(s)                                                                                                              \
    {                                                                                                                                      \
        i32 len = EdFileReadChar();                                                                                                        \
        EdFileRead(s, len);                                                                                                                \
    }
static i32 g_unk0093a328 = 2;

// from lb1 gameapi/unk_0066c280.cpp
i32 Teleports_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    char name[0x40];
    if (world->teleport_count == 0) {
        EdFileReadInt();
        i32 count = EdFileReadInt();
        TELEPORT *t = world->teleports;
        world->teleport_count = 0;
        for (i32 i = 0; i < count; i++) {
            i32 failed = 0;
            READSTRING006435a0(t->name);
            READSTRING006435a0(name);
            if (!NuSpecialFind(things_scene, &t->special_c0, name, 0)) {
                failed = 1;
            }
            READSTRING006435a0(name);
            if (!NuSpecialFind(things_scene, &t->special_cc, name, 0)) {
                failed = 1;
            }
            READSTRING006435a0(name);
            if (!NuSpecialFind(things_scene, &t->special_d8, name, 0)) {
                failed = 1;
            }
            EdFileReadNuVec(&t->v40);
            EdFileReadNuVec(&t->v64);
            t->f88 = EdFileReadFloat();
            t->f8c = EdFileReadFloat();
            t->f90 = EdFileReadFloat();
            t->f94 = EdFileReadFloat();
            t->f98 = EdFileReadFloat();
            t->f9c = EdFileReadFloat();
            t->saa = EdFileReadUnsignedShort();
            t->sac = EdFileReadUnsignedShort();
            t->sae = EdFileReadUnsignedShort();
            if (g_unk0093a328 >= 2) {
                EdFileReadNuVec(&t->v70);
                EdFileReadNuVec(&t->v7c);
            } else {
                t->v70 = t->v40;
                t->v7c = t->v64;
            }
            if (!failed) {
                world->teleport_count++;
                t++;
            }
        }
        for (i32 j = 0; j < world->teleport_count; j++) {
            TELEPORT *p = world->teleports;
            p->visible = 1;
            if (p->f90 > 0.0f) {
                p->sae |= 2;
            }
        }
        return 1;
    }
    return 0;
}
