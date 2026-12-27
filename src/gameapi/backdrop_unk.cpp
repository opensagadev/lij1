// gameapi/backdrop_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <stddef.h>
#include <string.h>
#include <math.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx_api.h"

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);

#include "lb1/nu2api/nu3d/nuhspecial.h"

i32 NuFParGetWord(NUFPAR *parser);

char *NuSpecialGetName(nuhspecial_s *sp);

struct BDPIECE_s {
    nuhspecial_s special;        // 0x00
    BDPIECE_s *followed_by[10];  // 0x0c
    BDPIECE_s *preceeded_by[10]; // 0x34
    i32 followed_count;          // 0x5c
    i32 preceeded_count;         // 0x60
};

struct BACKDROP_s {
    BDPIECE_s pieces[12]; // 0x000
    u8 pad4b0[0x4b8 - 0x4b0];
    f32 velx;       // 0x4b8
    f32 vely;       // 0x4bc
    f32 velz;       // 0x4c0
    f32 posx;       // 0x4c4
    f32 posy;       // 0x4c8
    f32 posz;       // 0x4cc
    f32 sizex;      // 0x4d0
    f32 sizey;      // 0x4d4
    f32 sizez;      // 0x4d8
    i32 use_bb;     // 0x4dc
    u8 piece_count; // 0x4e0
    u8 pad4e1[0x4e8 - 0x4e1];
    f32 delete_dist; // 0x4e8
};

// The backdrop piece being configured.
// GLOBAL: LEGOINDY 0x0098e91c
extern BACKDROP_s *g_unk0098e91c;
// The piece being configured.
// GLOBAL: LEGOINDY 0x0098e920
static BDPIECE_s *g_unk0098e920;
struct nugscn_s;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct BDSYS_s {
    u8 pad0[0xa00];
    BACKDROP_s backdrops[1]; // 0xa00, stride 0x4ec
    u8 pad_end[0x3168 - 0xa00 - 0x4ec];
    i32 count; // 0x3168
};

struct BDWORLD_s {
    u8 pad0[0x104];
    u8 buf104[4];
    u8 bufEnd108[4];
    u8 pad10c[0x140 - 0x10c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x52f4 - 0x144];
    BDSYS_s *backdrop_sys; // 0x52f4
};

// GLOBAL: LEGOINDY 0x0098e924
extern BDWORLD_s *g_unk0098e924;

// only the g_unk0098e920 store is scheduled earlier than the original
// FUNCTION: LEGOINDY 0x0040bcd0
void Backdrop_piece(NUFPAR *parser) {
    if (NuFParGetWord(parser) && g_unk0098e91c != 0) {
        BDPIECE_s *piece = &g_unk0098e91c->pieces[g_unk0098e91c->piece_count++];
        g_unk0098e920 = piece;
        if (NuSpecialFind(g_unk0098e924->current_gscn, &piece->special, parser->word_buf, 1) == 0) {
            g_unk0098e920 = 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x0040bd50
void Backdrop_piece2(NUFPAR *parser) {
    if (NuFParGetWord(parser) && g_unk0098e91c != 0) {
        g_unk0098e920 = 0;
        for (i32 i = 0; i < g_unk0098e91c->piece_count; i++) {
            char *name = NuSpecialGetName(&g_unk0098e91c->pieces[i].special);
            if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
                g_unk0098e920 = &g_unk0098e91c->pieces[i];
                return;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0040be00
void Backdrop_followed_by(NUFPAR *parser) {
    if (NuFParGetWord(parser) && g_unk0098e91c != 0 && g_unk0098e920 != 0 && g_unk0098e920->followed_count < 10) {
        for (i32 i = 0; i < g_unk0098e91c->piece_count; i++) {
            char *name = NuSpecialGetName(&g_unk0098e91c->pieces[i].special);
            if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
                BDPIECE_s *piece = g_unk0098e920;
                piece->followed_by[piece->followed_count] = &g_unk0098e91c->pieces[i];
                piece->followed_count++;
                return;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0040bec0
void Backdrop_preceeded_by(NUFPAR *parser) {
    if (NuFParGetWord(parser) && g_unk0098e91c != 0 && g_unk0098e920 != 0 && g_unk0098e920->preceeded_count < 10) {
        for (i32 i = 0; i < g_unk0098e91c->piece_count; i++) {
            char *name = NuSpecialGetName(&g_unk0098e91c->pieces[i].special);
            if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
                BDPIECE_s *piece = g_unk0098e920;
                piece->preceeded_by[piece->preceeded_count] = &g_unk0098e91c->pieces[i];
                piece->preceeded_count++;
                return;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0040bfe0
void Backdrop_posx(NUFPAR *parser) {
    g_unk0098e91c->posx = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c000
void Backdrop_posy(NUFPAR *parser) {
    g_unk0098e91c->posy = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c020
void Backdrop_posz(NUFPAR *parser) {
    g_unk0098e91c->posz = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040bf80
void Backdrop_velx(NUFPAR *parser) {
    g_unk0098e91c->velx = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040bfa0
void Backdrop_vely(NUFPAR *parser) {
    g_unk0098e91c->vely = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040bfc0
void Backdrop_velz(NUFPAR *parser) {
    g_unk0098e91c->velz = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c040
void Backdrop_sizex(NUFPAR *parser) {
    g_unk0098e91c->sizex = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c060
void Backdrop_sizey(NUFPAR *parser) {
    g_unk0098e91c->sizey = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c080
void Backdrop_sizez(NUFPAR *parser) {
    g_unk0098e91c->sizez = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c0a0
void Backdrop_useBB(NUFPAR *parser) {
    g_unk0098e91c->use_bb = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x0040c0c0
void Backdrop_deletedist(NUFPAR *parser) {
    g_unk0098e91c->delete_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x0040c0e0
i32 BackdropIsCurrentPlatform(NUFPAR *parser) {
    i32 n = 0;
    while (NuFParGetWord(parser) != 0) {
        n++;
        if (NuStrICmp(parser->word_buf, "PC") == 0) {
            return 1;
        }
    }
    return n == 0;
}
struct NULISTLNK;
struct NULISTHDR;

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

extern "C" void *memset(void *dest, int c, unsigned int n);
#pragma intrinsic(memset)

// FUNCTION: LEGOINDY 0x0040c400
void Backdrop_initLists(u8 *obj) {
    if (obj != 0) {
        NULISTHDR *list = (NULISTHDR *)(obj + 0x3160);
        memset(list, 0, 8);
        u8 *p = obj;
        i32 i = 0x20;
        do {
            NuListAppend(list, (NULISTLNK *)p);
            p += 0x50;
            i--;
        } while (i != 0);
        i += 8;
        i32 *q = (i32 *)(obj + 0xeb0);
        do {
            memset(q, 0, 8);
            q = (i32 *)((u8 *)q + 0x4ec);
            i--;
        } while (i != 0);
    }
}

extern "C" NULISTLNK *NuListGetHead(NULISTHDR *list);

extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

extern "C" NULISTLNK *NuListGetTail(NULISTHDR *list);

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

extern "C" i32 NuSpecialDrawAt(void *sp, void *mtx);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, void *min, void *max);

i32 qrand(void);

// A live piece instance: list link, piece template, owner and draw matrix.
struct BDNODE_s {
    void *next;           // 0x00
    void *prev;           // 0x04
    BDPIECE_s *piece;     // 0x08
    BACKDROP_s *backdrop; // 0x0c
    f32 m[16];            // 0x10, translation at m[12..14] = 0x40..0x48
};

struct BDCam {
    u8 pad0[0x11c];
    f32 x, y, z; // 0x11c
};

// GLOBAL: LEGOINDY 0x00933024
extern BDCam *g_unk00933024;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// Scroll axis/direction of the system: 0/1 = +-x, 2/3 = +-y, 4/5 = +-z.
// FUNCTION: LEGOINDY 0x0040c470
static BDNODE_s *FUN_0040c470(BACKDROP_s *bd, BDSYS_s *sys) {
    BDPIECE_s *next = 0;
    if (bd->piece_count == 0) {
        return 0;
    }
    BDNODE_s *node = (BDNODE_s *)NuListGetHead((NULISTHDR *)((u8 *)sys + 0x3160));
    if (node != 0) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)bd + 0x4b0);
        BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
        nuvec_s pos;
        f32 prev_size;
        f32 size;
        nuvec_s mx, mn;
        i32 mode;
        if (tail != 0) {
            i32 idx = ((u8 *)tail->piece - (u8 *)bd) / 100;
            if (bd->use_bb == 1) {
                NuSpecialGetBounds(&bd->pieces[idx].special, &mn, &mx);
            }
            mode = *(i32 *)((u8 *)sys + 0x316c);
            if (mode == 0 || mode == 1) {
                prev_size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
            } else if (mode == 2 || mode == 3) {
                prev_size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
            } else if (mode == 4 || mode == 5) {
                prev_size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
            }
            if (mode == 0 || mode == 2 || mode == 4) {
                if (tail->piece->preceeded_count != 0) {
                    next = tail->piece->preceeded_by[qrand() / (0xffff / tail->piece->preceeded_count + 1)];
                } else {
                    next = &bd->pieces[(idx + 1) % bd->piece_count];
                }
            } else if (mode == 1 || mode == 3 || mode == 5) {
                if (tail->piece->followed_count != 0) {
                    next = tail->piece->followed_by[qrand() / (0xffff / tail->piece->followed_count + 1)];
                } else {
                    next = &bd->pieces[(idx + 1) % bd->piece_count];
                }
            }
            pos.x = tail->m[12];
            pos.y = tail->m[13];
            pos.z = tail->m[14];
        } else {
            prev_size = 0.0f;
            pos.z = pos.y = pos.x = 0.0f;
            next = &bd->pieces[0];
            mode = *(i32 *)((u8 *)sys + 0x316c);
            if (mode == 0) {
                pos.x = bd->delete_dist + g_unk00933024->x;
            } else if (mode == 1) {
                pos.x = g_unk00933024->x - bd->delete_dist;
            } else if (mode == 2) {
                pos.y = bd->delete_dist + g_unk00933024->y;
            } else if (mode == 3) {
                pos.y = g_unk00933024->y - bd->delete_dist;
            } else if (mode == 4) {
                pos.z = bd->delete_dist + g_unk00933024->z;
            } else if (mode == 5) {
                pos.z = g_unk00933024->z - bd->delete_dist;
            }
        }
        if (bd->use_bb == 1) {
            NuSpecialGetBounds(&next->special, &mn, &mx);
        }
        mode = *(i32 *)((u8 *)sys + 0x316c);
        if (mode == 0 || mode == 1) {
            size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
        } else if (mode == 2 || mode == 3) {
            size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
        } else if (mode == 4 || mode == 5) {
            size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
        }
        if (mode == 0) {
            pos.x = pos.x - (size + prev_size) * 0.5;
        } else if (mode == 1) {
            pos.x = (size + prev_size) * 0.5 + pos.x;
        } else if (mode == 2) {
            pos.y = pos.y - (size + prev_size) * 0.5;
        } else if (mode == 3) {
            pos.y = (size + prev_size) * 0.5 + pos.y;
        } else if (mode == 4) {
            pos.z = pos.z - (size + prev_size) * 0.5;
        } else if (mode == 5) {
            pos.z = (size + prev_size) * 0.5 + pos.z;
        }
        NuListRemove((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
        memset(node, 0, 0x50);
        NuListAppend(list, (NULISTLNK *)node);
        nuvec_s t;
        mode = *(i32 *)((u8 *)sys + 0x316c);
        if (mode == 0 || mode == 1) {
            t.x = pos.x;
            t.y = bd->posy;
            t.z = bd->posz;
        } else if (mode == 2 || mode == 3) {
            t.x = bd->posx;
            t.y = pos.y;
            t.z = bd->posz;
        } else if (mode == 4 || mode == 5) {
            t.x = bd->posx;
            t.y = bd->posy;
            t.z = pos.z;
        }
        NuMtxSetTranslation((numtx_s *)&node->m, &t);
        node->backdrop = bd;
        node->piece = next;
    }
    return node;
}

// FUNCTION: LEGOINDY 0x0040c9f0
static void FUN_0040c9f0(BDSYS_s *sys, BDNODE_s *node) {
    if (sys != 0 && node != 0) {
        NuListRemove((NULISTHDR *)((u8 *)node->backdrop + 0x4b0), (NULISTLNK *)node);
        node->next = 0;
        NuListAppend((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
    }
}

// The part of BACKDROP_s from +0x4b0: the live node list and the scroll state.
struct BDSCROLL_s {
    u8 list[8];
    f32 velx, vely, velz;
    f32 posx, posy, posz;
};

// FUNCTION: LEGOINDY 0x0040ca30
void FUN_0040ca30(BDSYS_s *sys) {
    if (sys == 0) {
        return;
    }
    i32 *mode = (i32 *)((u8 *)sys + 0x316c);
    BACKDROP_s *bd = &sys->backdrops[0];
    if (sys->backdrops[0].velx > 0.0f) {
        *mode = 0;
    } else if (bd->velx < 0.0f) {
        *mode = 1;
    } else if (bd->vely > 0.0f) {
        *mode = 2;
    } else if (bd->vely < 0.0f) {
        *mode = 3;
    } else if (bd->velz > 0.0f) {
        *mode = 4;
    } else if (bd->velz < 0.0f) {
        *mode = 5;
    }
    for (i32 i = 0; i < sys->count; i++, bd++) {
        BDSCROLL_s *sc = (BDSCROLL_s *)((u8 *)bd + 0x4b0);
        NULISTHDR *list = (NULISTHDR *)sc;
        BDNODE_s *node = (BDNODE_s *)NuListGetHead(list);
        BDNODE_s *next;
        for (; node != 0; node = next) {
            next = (BDNODE_s *)NuListGetNext(list, (NULISTLNK *)node);
            BACKDROP_s *nbd = node->backdrop;
            node->m[12] = nbd->velx * FRAMETIME + node->m[12];
            node->m[13] = nbd->vely * FRAMETIME + node->m[13];
            node->m[14] = nbd->velz * FRAMETIME + node->m[14];
            if (*mode == 0) {
                if (node->m[12] > nbd->delete_dist + g_unk00933024->x) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 1) {
                if (node->m[12] < g_unk00933024->x - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 2) {
                if (node->m[13] > nbd->delete_dist + g_unk00933024->y) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 3) {
                if (node->m[13] < g_unk00933024->y - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 4) {
                if (node->m[14] > nbd->delete_dist + g_unk00933024->z) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 5) {
                if (node->m[14] < g_unk00933024->z - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            }
        }
        BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
        if (*mode == 0) {
            while (tail == 0 || tail->m[12] > sc->posx + g_unk00933024->x) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 1) {
            while (tail == 0 || tail->m[12] < sc->posx + g_unk00933024->x) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
        if (*mode == 2) {
            while (tail == 0 || tail->m[13] > sc->posy + g_unk00933024->y) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 3) {
            while (tail == 0 || tail->m[13] < sc->posy + g_unk00933024->y) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
        if (*mode == 4) {
            while (tail == 0 || tail->m[14] > sc->posz + g_unk00933024->z) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 5) {
            while (tail == 0 || tail->m[14] < sc->posz + g_unk00933024->z) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0040cf70
void Unk0040cf70(u8 *obj) {
    if (obj) {
        for (i32 i = 0; i < *(i32 *)(obj + 0x3168); i++) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xeb0 + i * 0x4ec);
            for (NULISTLNK *n = NuListGetHead(list); n; n = NuListGetNext(list, n)) {
                NuSpecialDrawAt(*(void **)((u8 *)n + 8), (u8 *)n + 0x10);
            }
        }
    }
}
struct gameobject_s;

typedef struct TIMER_s {          // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER;

extern TIMER GameTimer;

typedef struct BATARANG_TARGET_s { // size 0x14
    void *object;                  // 0x00
    u8 type;                       // 0x04
    u8 lost;                       // 0x05
    u16 reserved_06_word;          // 0x06

    union { // size 0xc
        u8 reserved_08[12];
        NUVEC fallback_position;
    }; // 0x08
} BATARANG_TARGET_s;

typedef struct BATARANG_FLIGHT_STATE { // size 0x7
    u8 in_flight;                      // 0x0
    u8 current_target;                 // 0x1
    u8 reserved_7f;                    // 0x2
    f32 flight_time;                   // 0x3
} BATARANG_FLIGHT_STATE;

typedef struct BATARANG_RICOCHET_STATE { // size 0x6
    i8 count;                            // 0x0
    u8 flags;                            // 0x1
    f32 timer;                           // 0x2
} BATARANG_RICOCHET_STATE;

typedef struct player_batarang_slot_s { // size 0xb4

    union { // size 0xb4
        u8 unknown_00[0xb4];

        struct { // size 0xb4

            union { // size 0x7c
                u8 targeting_reserved_00[0x7c];

                struct {                          // size 0x7c
                    BATARANG_TARGET_s targets[5]; // 0x00
                    NUVEC position;               // 0x64
                    NUVEC velocity;               // 0x70
                };
            }; // 0x00

            u8 active; // 0x7c

            union { // size 0x7
                u8 targeting_reserved_7d[7];
                BATARANG_FLIGHT_STATE flight_state;
            }; // 0x7d

            struct gameobject_s *owner; // 0x84
            NUVEC sight_position;       // 0x88
            NUVEC sight_velocity;       // 0x94

            union { // size 0xc
                u8 targeting_reserved_a0[12];
                NUVEC ricochet_normal;
            }; // 0xa0

            i16 cooldown; // 0xac

            union { // size 0x6
                u8 targeting_reserved_ae[6];
                BATARANG_RICOCHET_STATE ricochet_state;
            }; // 0xae
        };
    }; // 0x00
} PLAYER_BATARANG_SLOT;

typedef PLAYER_BATARANG_SLOT BATARANG_NATIVE;

// from saga-pc legogame/batarang.cpp
// FUNCTION: LEGOINDY 0x0040d3f0
static i32 BatarangAppendTarget(BATARANG_NATIVE *batarang, void *selected, i32 type) {
    if (selected == NULL) {
        return 0;
    }
    if (batarang->active >= 5) {
        if ((i32)((f64)GameTimer.time_elapsed / (f64)0.2f) == (i32)((f64)GameTimer.last_time_elapsed / (f64)0.2f)) {
            return 1;
        }
        for (i32 index = 0; index < batarang->active - 1; ++index) {
            batarang->targets[index] = batarang->targets[index + 1];
        }
        --batarang->active;
    }
    batarang->targets[batarang->active].object = selected;
    batarang->targets[batarang->active].type = (u8)type;
    batarang->targets[batarang->active].lost = 0;
    ++batarang->active;
    return 2;
}

i32 Unk_InlineUser_0040d3f0(BATARANG_NATIVE *batarang, void *selected, i32 type) {
    return BatarangAppendTarget(batarang, selected, type);
}
