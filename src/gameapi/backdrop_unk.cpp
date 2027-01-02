// gameapi/backdrop_unk.cpp: ported from lb1.
#include <stddef.h>
#include <string.h>
#include <math.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct nufpar_s NUFPAR;

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" char *NuSpecialGetName(nuhspecial_s *sp);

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
extern BACKDROP_s *g_unk0098e91c;
// The piece being configured.
static BDPIECE_s *g_unk0098e920;
struct nugscn_s;

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct BDSYS_s {
    u8 pad0[0xa00];
    BACKDROP_s backdrops[1]; // 0xa00, stride 0x4ec
    u8 pad_end[0x3168 - 0xa00 - 0x4ec];
    i32 count; // 0x3168
};

struct BDWORLD_s {
    u8 pad0[0x104 - 0x0];
    u8 buf104[4];
    u8 bufEnd108[4];
    u8 pad10c[0x140 - 0x10c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x527c - 0x144];
    BDSYS_s *backdrop_sys; // 0x527c
};

extern BDWORLD_s *g_unk0098e924;

// only the g_unk0098e920 store is scheduled earlier than the original
void Backdrop_piece(NUFPAR *parser) {
    if (NuFParGetWord(parser) && g_unk0098e91c != 0) {
        BDPIECE_s *piece = &g_unk0098e91c->pieces[g_unk0098e91c->piece_count++];
        g_unk0098e920 = piece;
        if (NuSpecialFind(g_unk0098e924->current_gscn, &piece->special, parser->word_buf, 1) == 0) {
            g_unk0098e920 = 0;
        }
    }
}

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

void Backdrop_posx(NUFPAR *parser) {
    g_unk0098e91c->posx = NuFParGetFloat(parser);
}

void Backdrop_posy(NUFPAR *parser) {
    g_unk0098e91c->posy = NuFParGetFloat(parser);
}

void Backdrop_posz(NUFPAR *parser) {
    g_unk0098e91c->posz = NuFParGetFloat(parser);
}

void Backdrop_velx(NUFPAR *parser) {
    g_unk0098e91c->velx = NuFParGetFloat(parser);
}

void Backdrop_vely(NUFPAR *parser) {
    g_unk0098e91c->vely = NuFParGetFloat(parser);
}

void Backdrop_velz(NUFPAR *parser) {
    g_unk0098e91c->velz = NuFParGetFloat(parser);
}

void Backdrop_sizex(NUFPAR *parser) {
    g_unk0098e91c->sizex = NuFParGetFloat(parser);
}

void Backdrop_sizey(NUFPAR *parser) {
    g_unk0098e91c->sizey = NuFParGetFloat(parser);
}

void Backdrop_sizez(NUFPAR *parser) {
    g_unk0098e91c->sizez = NuFParGetFloat(parser);
}

void Backdrop_useBB(NUFPAR *parser) {
    g_unk0098e91c->use_bb = NuFParGetInt(parser);
}

void Backdrop_deletedist(NUFPAR *parser) {
    g_unk0098e91c->delete_dist = NuFParGetFloat(parser);
}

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

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern BDWORLD_s *g_unk0098e924;
extern BACKDROP_s *g_unk0098e91c;
extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands);

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

nufpcomjmp_s g_unk00905828[13] = {{"obj", Backdrop_piece},
                                  {"velx", Backdrop_velx},
                                  {"vely", Backdrop_vely},
                                  {"velz", Backdrop_velz},
                                  {"startposx", Backdrop_posx},
                                  {"startposy", Backdrop_posy},
                                  {"startposz", Backdrop_posz},
                                  {"useBB", Backdrop_useBB},
                                  {"sizex", Backdrop_sizex},
                                  {"sizey", Backdrop_sizey},
                                  {"sizez", Backdrop_sizez},
                                  {"deletedist", Backdrop_deletedist},
                                  {0}};
nufpcomjmp_s g_unk00905890[4] = {
    {"obj", Backdrop_piece2}, {"followed_by", Backdrop_followed_by}, {"preceeded_by", Backdrop_preceeded_by}, {0}};

extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParInterpretWord(NUFPAR *parser);
extern "C" void NuFParDestroy(NUFPAR *parser);
extern "C" void NuFParPopCom(NUFPAR *parser);

// from lb1 gameapi/backdrop_unk.cpp
void BackdropSys_Configure(BDWORLD_s *world, char *config) {
    world->backdrop_sys = 0;
    if (world->current_gscn == 0) {
        return;
    }
    NUFPAR *parser = NuFParCreateMem("backdrop", config, 0xffff);
    if (parser == 0) {
        return;
    }
    world->backdrop_sys = (BDSYS_s *)GameBufferAlloc((variptr_u *)world->buf104, (variptr_u *)world->bufEnd108, 0x3170);
    if (world->backdrop_sys == 0) {
        return;
    }
    g_unk0098e924 = world;
    g_unk0098e920 = 0;
    g_unk0098e91c = 0;
    NuFParPushCom(parser, g_unk00905828);
    i32 inside = 0;
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
            if (inside) {
                if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(parser);
                }
            } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0 && BackdropIsCurrentPlatform(parser)) {
                g_unk0098e91c = &world->backdrop_sys->backdrops[world->backdrop_sys->count];
                inside = 1;
                world->backdrop_sys->count++;
                g_unk0098e91c->pieces[0].special.scene = 0;
                g_unk0098e91c->velx = -1.0f;
            }
        }
    }
    NuFParDestroy(parser);
    parser = NuFParCreateMem("backdrop", config, 0xffff);
    if (parser == 0) {
        return;
    }
    NuFParPushCom(parser, g_unk00905890);
    inside = 0;
    i32 n = 0;
    while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
            if (inside) {
                if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
                    inside = 0;
                } else {
                    NuFParInterpretWord(parser);
                }
            } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0) {
                inside = 1;
                g_unk0098e91c = &world->backdrop_sys->backdrops[n];
                n++;
            }
        }
    }
    NuFParPopCom(parser);
    NuFParDestroy(parser);
    g_unk0098e924 = 0;
}
struct NULISTLNK;
struct NULISTHDR;

extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);

#pragma intrinsic(memset)

void Backdrop_initLists(u8 *obj) {
    if (obj != 0) {
        NULISTHDR *list = (NULISTHDR *)(obj + 0x3160);
        memset(list, 0, 8);
        u8 *p = obj;
        i32 i = 0x20;
        do {
            NuLinkedListAppend(list, (NULISTLNK *)p);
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

extern "C" NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);

extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

extern "C" NULISTLNK *NuListGetTail(NULISTHDR *list);

extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);

extern "C" i32 NuSpecialDrawAt(void *sp, void *mtx);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, void *min, void *max);

extern "C" i32 qrand(void);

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

extern "C" BDCam *GameCam;
extern "C" f32 FRAMETIME;

// Scroll axis/direction of the system: 0/1 = +-x, 2/3 = +-y, 4/5 = +-z.
static BDNODE_s *FUN_0040c470(BACKDROP_s *bd, BDSYS_s *sys) {
    BDPIECE_s *next = 0;
    if (bd->piece_count == 0) {
        return 0;
    }
    BDNODE_s *node = (BDNODE_s *)NuLinkedListGetHead((NULISTHDR *)((u8 *)sys + 0x3160));
    if (node != 0) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)bd + 0x4b0);
        BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
        nuvec_s pos;
        f32 prev_size;
        f32 size;
        nuvec_s mx;
        nuvec_s mn;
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
                pos.x = bd->delete_dist + GameCam->x;
            } else if (mode == 1) {
                pos.x = GameCam->x - bd->delete_dist;
            } else if (mode == 2) {
                pos.y = bd->delete_dist + GameCam->y;
            } else if (mode == 3) {
                pos.y = GameCam->y - bd->delete_dist;
            } else if (mode == 4) {
                pos.z = bd->delete_dist + GameCam->z;
            } else if (mode == 5) {
                pos.z = GameCam->z - bd->delete_dist;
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
        NuLinkedListRemove((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
        memset(node, 0, 0x50);
        NuLinkedListAppend(list, (NULISTLNK *)node);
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

static void FUN_0040c9f0(BDSYS_s *sys, BDNODE_s *node) {
    if (sys != 0 && node != 0) {
        NuLinkedListRemove((NULISTHDR *)((u8 *)node->backdrop + 0x4b0), (NULISTLNK *)node);
        node->next = 0;
        NuLinkedListAppend((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
    }
}

// The part of BACKDROP_s from +0x4b0: the live node list and the scroll state.
struct BDSCROLL_s {
    u8 list[8];
    f32 velx, vely, velz;
    f32 posx, posy, posz;
};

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
        BDNODE_s *node = (BDNODE_s *)NuLinkedListGetHead(list);
        BDNODE_s *next;
        for (; node != 0; node = next) {
            next = (BDNODE_s *)NuLinkedListGetNext(list, (NULISTLNK *)node);
            BACKDROP_s *nbd = node->backdrop;
            node->m[12] = nbd->velx * FRAMETIME + node->m[12];
            node->m[13] = nbd->vely * FRAMETIME + node->m[13];
            node->m[14] = nbd->velz * FRAMETIME + node->m[14];
            if (*mode == 0) {
                if (node->m[12] > nbd->delete_dist + GameCam->x) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 1) {
                if (node->m[12] < GameCam->x - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 2) {
                if (node->m[13] > nbd->delete_dist + GameCam->y) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 3) {
                if (node->m[13] < GameCam->y - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 4) {
                if (node->m[14] > nbd->delete_dist + GameCam->z) {
                    FUN_0040c9f0(sys, node);
                }
            } else if (*mode == 5) {
                if (node->m[14] < GameCam->z - nbd->delete_dist) {
                    FUN_0040c9f0(sys, node);
                }
            }
        }
        BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
        if (*mode == 0) {
            while (tail == 0 || tail->m[12] > sc->posx + GameCam->x) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 1) {
            while (tail == 0 || tail->m[12] < sc->posx + GameCam->x) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
        if (*mode == 2) {
            while (tail == 0 || tail->m[13] > sc->posy + GameCam->y) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 3) {
            while (tail == 0 || tail->m[13] < sc->posy + GameCam->y) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
        if (*mode == 4) {
            while (tail == 0 || tail->m[14] > sc->posz + GameCam->z) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        } else if (*mode == 5) {
            while (tail == 0 || tail->m[14] < sc->posz + GameCam->z) {
                tail = FUN_0040c470(bd, sys);
                if (tail == 0) {
                    break;
                }
            }
        }
    }
}

void Unk0040cf70(u8 *obj) {
    if (obj) {
        for (i32 i = 0; i < *(i32 *)(obj + 0x3168); i++) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xeb0 + i * 0x4ec);
            for (NULISTLNK *n = NuLinkedListGetHead(list); n; n = NuLinkedListGetNext(list, n)) {
                NuSpecialDrawAt(*(void **)((u8 *)n + 8), (u8 *)n + 0x10);
            }
        }
    }
}

// from lb1 nu2api/numath/nuinline_scalar_unk.h
// saga-pc's NuACos.
f32 Unk_InlineUser_0040d010(f32 a, f32 b) {
    return NuFdiv(a, b);
}

static i16 NuACos(f32 cos) {
    return 0x4000 - NuASin(cos);
}

struct Slot40d5f0 {
    i32 id;
    char pad4[0x14 - 4];
};

struct Group40d5f0 { // size 0x190

    union {
        Slot40d5f0 slots[19];

        struct {
            char pad0[0x164];
            i32 owner; // 0x164
            char pad168[0x174 - 0x168];
            i32 f174;
            char pad178[0x184 - 0x178];
            i16 f184;
            i16 f186;
        };
    };

    u8 count;  // 0x188
    u8 active; // 0x189
    char pad18a[0x190 - 0x18a];
};

extern Group40d5f0 DAT_0098e930[8];

// from lb1 legogame/unk_0040d270.cpp
struct Group0040d370 {   // size 0x11c
    Slot40d5f0 slots[6]; // 0x00
    u8 pad78[0x7c - 0x78];
    u8 count; // 0x7c
    u8 pad7d[0x11c - 0x7d];
};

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

f32 Unk_InlineUser_0040d260(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox_0040d320(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

f32 Unk_InlineUser_0040d320(i32 angle) {
    return NuCosApprox_0040d320(angle);
}

static i32 FUN_0040d370(Group0040d370 *g, i32 id) {
    i32 n;
    if (g != 0) {
        n = 1;
    } else {
        g = (Group0040d370 *)DAT_0098e930;
        n = 8;
    }
    for (i32 i = 0; i < n; i++, g++) {
        for (i32 j = 0; j < g->count; j++) {
            if (g->slots[j].id == id) {
                return 1;
            }
        }
    }
    return 0;
}

i32 Unk_InlineUser_0040d370(Group0040d370 *g, i32 id) {
    return FUN_0040d370(g, id);
}
struct gameobject_s;

typedef struct TIMER_s {          // size 0x10
    f32 time_elapsed;             // 0x0
    f32 last_time_elapsed;        // 0x4
    f32 time_elapsed_mod_seconds; // 0x8
    u32 update_count;             // 0xc
} TIMER;

extern "C" TIMER GameTimer;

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

struct BatarangSlot40e1e0 {
    nuvec_s *object;
    u8 type;
    u8 lost;
    char pad6[2];
    nuvec_s fallback;
};

struct BatarangView40e1e0 {
    union {
        BatarangSlot40e1e0 slots[10];

        struct {
            char pad0[0xc8];
            nuvec_s position;
            nuvec_s velocity;
        } state;
    };

    char pade0[0x164 - 0xe0];
    char *owner;
    char pad168[0x16c - 0x168];
    f32 flightTime;
    char pad170[0x188 - 0x170];
    u8 count;
    u8 inFlight;
    u8 currentTarget;
};

typedef struct CHEAT_s {
    u8 pad0[0x10 - 0x0];
} CHEAT_s;

i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk00936f10[71];

// The index of each cheat in the table at 0x936f10, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_HITBUBBLES,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_INSTANTCABLEZAP,
    CHEAT_SUPERFREEZE,
    CHEAT_IMMUNETOFREEZE,
    CHEAT_EXTRAHEARTS,
    CHEAT_ALWAYSSCOREMULTIPLY,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONARDISABLE,
    CHEAT_SONAR360,
    CHEAT_SONARBATS,
    CHEAT_MOREDETONATORS,
    CHEAT_GLIDESLAM,
    CHEAT_MAGNETMOVE,
    CHEAT_ATTRACTOSPEED,
    CHEAT_TECHNODECOY,
    CHEAT_HEATAURA,
    CHEAT_MOREBATARANGTARGETS,
    CHEAT_BATARANGMAXDMG,
    CHEAT_FASTBATARANGS,
    CHEAT_SHARDDETECTOR,
    CHEAT_FASTGRAPPLE,
    CHEAT_FLAMINGBATARANGS,
    CHEAT_FREEZINGBATARANGS,
    CHEAT_ARMOURPLATING,
};

f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

struct Unk_GameObject54_24 {
    u8 pad0[0xf0 - 0x0];
    u32 abilities; // 0xf0
    u8 padf4[0x19b - 0xf4];
    i8 throw_locator; // 0x19b
};

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    ANIMPACKET_s anim_packet; // 0x08
    struct CHARACTERMODEL_s *p50;
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x5a - 0x58];
    i16 facing_angle; // 0x5a
    u8 pad5c[0x68 - 0x5c];
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s v80; // 0x80
    u8 pad8c[0x190 - 0x8c];
    nuvec_s upper_position; // 0x190
    u8 pad19c[0x1f8 - 0x19c];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x24c - 0x200];
    char b24c;       // 0x24c
    u8 ground_flags; // 0x24d
    u8 pad24e[0x254 - 0x24e];
    u8 b254; // 0x254
    u8 pad255[0x257 - 0x255];
    char b257; // 0x257
    u8 pad258[0x980 - 0x258];
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x9ba - 0x98c];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c1 - 0x9bc];
    u8 landing_followup; // 0x9c1
    u8 pad9c2;
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    char b9db; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u32 context_variant_flags; // 0x9cc
    u8 pad9d0[0xb74 - 0x9d0];
    i32 blowup_mask_enabled; // 0xb74
    u8 padb78[0xb7c - 0xb78];
    void *pb94;
    numtx_s locator_matrices[20];
    u8 pad1080[0x10d8 - 0x1080];
    nuvec_s camera_screen_position;
    u8 pad10e4[0x1114 - 0x10e4];
    struct GamePad_0040dd50 *pad; // 0x1114
    u8 pad1118[0x1130 - 0x1118];
    struct BATARANG_s *batarang;
    u8 pad1134[0x1234 - 0x1134];
    f32 f1234;
    u8 pad1238[0x1288 - 0x1238];
    u32 flags1288;

    union {
        u8 b128c;
        u32 flags128c;
    }; // 0x128c

    u8 pad1290[0x12a2 - 0x1290];
    u8 batarang_mode; // 0x12a2
    u8 pad12a3[0x1370 - 0x12a3];

    union {
        u32 flags140c;

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1;
            u32 : 4;
            u32 can_attack : 1;
            u32 : 7;
            u32 predictive_aim : 1;
            u32 : 2;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
            u32 portal_enabled : 1;
            u32 portal_update_room : 1;
            u32 : 1;
            u32 catch_up_forbidden : 1;
            u32 cannot_drop_in : 1;
        };
    }; // 0x1370

    u8 pad1374[0x150c - 0x1374];
    i16 type15b0; // 0x150c
    u8 pad150e[0x151d - 0x150e];
    u8 batarang_count; // 0x151d
    u8 pad151e[0x15b0 - 0x151e];
};

void HitRumble(GameObject_s *object);
void Hint_SetComplete(i32 id);

struct Unk0040e190Slots {
    char pad0[0x14];
    i32 slots[1];
};

struct Unk0040e190Inner {
    char pad0[0x208];
    i8 v208;
    char pad1[0x219 - 0x209];
    i8 v219;
};

struct Unk0040e190Ref {
    char pad0[0x24];
    Unk0040e190Inner *inner;
};

struct Unk0040e190Obj {
    u8 gap0[0x50 - 0x0];
    Unk0040e190Slots *slots;
    Unk0040e190Ref *ref;
    u8 pad58[0x9c5 - 0x58];
    u8 type;
};

i32 Unk_SelectIndex_0040e190(Unk0040e190Obj *obj);

struct WORLDINFO_s {
    u8 pad0[0x12c - 0x0];
    struct LEVELDATA_s *current_level;
    struct AREADATA_s *area;
    u8 pad134[0x2ad0 - 0x134];
    struct LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0
    u8 pad2ad4[0x51b8 - 0x2ad4];
    i32 gizmo_blowup_count;
    u8 pad51bc[0x51c0 - 0x51bc];
    struct GIZMOBLOWUP_s *gizmo_blowups;
    u8 pad51c4[0x5330 - 0x51c4];
};

i32 FUN_0040d7a0(WORLDINFO_s *w, char *obj, i32 a);
extern WORLDINFO_s *WORLD;

struct BATARANG_s {               // size 0x11c
    BATARANG_TARGET_s targets[5]; // 0x00
    nuvec_s position;             // 0x64
    nuvec_s velocity;             // 0x70
    u8 count;                     // 0x7c
    u8 active;                    // 0x7d
    u8 current;                   // 0x7e
    u8 pad7f;
    f32 flight_time;      // 0x80
    GameObject_s *owner;  // 0x84
    nuvec_s aim;          // 0x88
    nuvec_s aim_trail[8]; // 0x94
    nuvec_s aim_velocity; // 0xf4
    nuvec_s normal;       // 0x100
    i16 object;           // 0x10c
    i8 bounces;           // 0x10e
    u8 flags;             // 0x10f
    f32 bounce_timer;     // 0x110
    i32 ribbon;           // 0x114
    i32 aim_trail_count;  // 0x118
};

struct LEVEL_OBJECT_RUNTIME_s { // size 0x10
    nuhspecial_s special;       // 0x00
    i16 platform_id;            // 0x0c
    u8 active;                  // 0x0e
    u8 pad0f;
};

struct Level40d7a0 {
    u8 pad0[0x7c];
    u8 b7c;
};

struct Blowup40d7a0 {
    u8 pad0[0x4c - 0x0];
    f32 screen_x_4c;
    f32 screen_y_50;
    u8 pad54[0x58 - 0x54];
    nuvec_s mid_58;
    u8 pad64[0xa0 - 0x64];
    u32 status_a0;
    u8 ba4;
    u8 pada5[0x10e - 0xa5];
    i16 platform_10e;
    u8 pad110[0x123 - 0x110];
    u8 b123;
    u8 pad124[0x10d8 - 0x124];
    f32 screen_x;
    f32 screen_y;
    u8 pad10e0[0x10e4 - 0x10e0];
    nuvec_s mid;
    u8 pad10f0[0x112c - 0x10f0];
    u32 status;
    u8 b1130;
    u8 pad1131[0x119a - 0x1131];
    i16 platform;
    u8 pad119c[0x11af - 0x119c];
    u8 b11af;
    u8 pad11b0[0x11b8 - 0x11b0];
};

struct World40d7a0 {
    u8 gap0[0x12c - 0x0];
    i32 level;
    Level40d7a0 *p130;
    u8 gap134[0x51b8 - 0x134];
    i32 blowup_count;
    u8 pad51bc[0x51c0 - 0x51bc];
    Blowup40d7a0 *blowups;
};

struct Slot40d670 {
    void *object;
    u8 type;
    u8 lost;
    u8 pad6[0x14 - 6];
};

struct Batarang40d670 {
    Slot40d670 slots[18];
    u8 pad168[0x170 - 0x168];
    f32 f170;
    u8 pad174[0x188 - 0x174];
    u8 count;
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    u64 flags;
} CHARCONTEXTINFO;

extern CHARCONTEXTINFO *CInfo;

struct Ctx40d7a0Inner {
    u8 pad0[0x14c];
    u32 pad_bits : 17;
    u32 any_side : 1;
};

extern WORLDINFO_s *WORLD;
extern i16 id_WEIRDO1;
extern i16 id_WEIRDO2;
extern i16 id_JOKER_GOON_GUN;
extern i16 id_PENGUIN_GOON_GUN;
extern i16 id_RIDDLER_GOON_GUN;
i32 FUN_0040d5f0(Group40d5f0 *g, i32 id);
extern i32 g_unk009ca814;
struct GravityLevel;
extern GravityLevel *g_unk009ca878;
struct Unk4208f0Level;
extern Unk4208f0Level *g_unk009ca870;

static f32 Unk_Fabs_0040d4d0(f32 f) {
    f32 rv;
    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

typedef struct DETONATOR_s {
    nuvec_s pos;
    nuvec_s v0c;
    f32 screen_x;
    f32 screen_y;
    u32 pad20;
    GameObject_s *owner;
    u8 gap28[0x29 - 0x28];
    u8 flags;
    u8 gap2a[0x30 - 0x2a];
    f32 timer;
    u8 pad34[0x38 - 0x34];
    GameObject_s *character;
    void *node;
    u32 pad3c[(0x5c - 0x3c) / 4];
} DETONATOR_s;

DETONATOR_s *DetonatorSys_GetList(int *count);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" i32 TerrainPlatId(void);
i32 FUN_0040d670(Batarang40d670 *b, void *selected, i32 type);

extern i32 g_unk009c48d4;

struct Blowup_0040dff0 {
    u8 pad0[0x4c];
    nuvec_s screen_position; // 0x4c
    nuvec_s mid_position;    // 0x58
    u8 pad64[0xa0 - 0x64];
    u32 flagsa0; // 0xa0
    u32 flagsa4; // 0xa4
    u8 pada8[0x10e - 0xa8];
    i16 platform; // 0x10e
    u8 pad110[0x128 - 0x110];
};

// from lb1 batman/unk_0040d270.cpp
static i32 FUN_0040d4d0(WORLDINFO_s *world, GameObject_s *object, i32 automatic) {
    nuvec_s delta;
    BATARANG_s *batarang = object->batarang;
    i32 selected_type = -1;
    i32 platform = -1;
    nuvec_s forward;
    nuvec_s selected_position;
    nuvec_s origin;
    nuvec_s ray;
    void *selected;
    f32 selected_distance;
    f32 nearest_distance;
    f32 distance;
    GameObject_s *first_object;
    GameObject_s *nearest_object;
    GameObject_s *candidate;
    i32 i;
    i32 count;
    NuVecRotateY(&forward, &v001, (u16)object->facing_angle);
    selected = 0;
    selected_distance = 64.0f;
    first_object = 0;
    nearest_object = 0;
    nearest_distance = 16.0f;
    candidate = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        i8 context;
        if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) || candidate->b257 != 0 ||
            (CInfo[context = candidate->b9db].flags & 0x8000) || candidate->b254 == 0 || candidate == object || candidate->b24c != -1 ||
            context == 0x3b || context == 0x39 || context == 0x3c) {
            continue;
        }
        if ((object->flags1f8 & 0x10004) || !((candidate->flags1f8 ^ object->flags1f8) & 1)) {
            continue;
        }
        if (FUN_0040d370((Group0040d370 *)batarang, (i32)candidate)) {
            continue;
        }
        if (automatic != 0) {
            distance = NuVecDistSqr(&candidate->v80, &object->v80, &delta);
            if (!(delta.x * forward.x + delta.z * forward.z > 0.0)) {
                continue;
            }
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest_object = candidate;
            }
        } else {
            if (Unk_Fabs_0040d4d0(candidate->camera_screen_position.x - batarang->aim.x) < 0.1f &&
                Unk_Fabs_0040d4d0(candidate->camera_screen_position.y - batarang->aim.y) < 0.2f &&
                NuVecDistSqr(&candidate->v80, &object->v80, &delta) < 64.0f) {
                first_object = candidate;
                break;
            }
        }
    }
    if (nearest_object != 0 && nearest_distance < 64.0f) {
        selected_distance = nearest_distance;
        first_object = nearest_object;
    }
    if (first_object != 0) {
        selected = first_object;
        selected_position.x = first_object->v80.x;
        selected_type = 0;
        platform = -1;
        selected_position.y = (first_object->upper_position.y + first_object->v80.y) * 0.5;
        selected_position.z = first_object->v80.z;
    }
    if (automatic == 0) {
        DETONATOR_s *detonator = DetonatorSys_GetList(&count);
        if (detonator != 0) {
            for (i = 0; i < count; ++i, ++detonator) {
                if (!(detonator->flags & 1) || !(detonator->flags & 2) || detonator->timer == 0.0f) {
                    continue;
                }
                if (FUN_0040d370((Group0040d370 *)batarang, (i32)detonator)) {
                    continue;
                }
                if (Unk_Fabs_0040d4d0(detonator->screen_x - batarang->aim.x) < 0.1f &&
                    Unk_Fabs_0040d4d0(detonator->screen_y - batarang->aim.y) < 0.1f) {
                    distance = NuVecDistSqr(&detonator->v0c, &object->v80, 0);
                    if (distance < selected_distance) {
                        selected_distance = distance;
                        selected = detonator;
                        selected_type = 1;
                        selected_position = detonator->v0c;
                        platform = -1;
                    }
                }
            }
        }
    }
    Blowup_0040dff0 *blowup = 0;
    Blowup_0040dff0 *nearest_blowup = 0;
    Blowup_0040dff0 *candidate_blowup = (Blowup_0040dff0 *)world->gizmo_blowups;
    nearest_distance = 16.0f;
    for (i = 0; i < world->gizmo_blowup_count; ++i, ++candidate_blowup) {
        // the original tests the object-loop pointer here, not `object`
        if (candidate->pb94) {
            if (!(((u32 *)candidate->pb94)[i >> 5] & (1 << (i & 0x1f)))) {
                continue;
            }
        } else {
            if ((candidate_blowup->flagsa0 & 1) || !(candidate_blowup->flagsa0 & 0x800000) || !(candidate_blowup->flagsa0 & 0x4000) ||
                !(candidate_blowup->flagsa0 & 0x8000) || !(candidate_blowup->flagsa4 & 1) ||
                ((candidate_blowup->flagsa4 & 0x20) && g_unk009c48d4 == 0)) {
                continue;
            }
        }
        if (FUN_0040d370((Group0040d370 *)batarang, (i32)candidate_blowup)) {
            continue;
        }
        if (automatic != 0) {
            distance = NuVecDistSqr(&candidate_blowup->mid_position, &object->v80, &delta);
            if (!(delta.x * forward.x + delta.z * forward.z > 0.0)) {
                continue;
            }
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest_blowup = candidate_blowup;
            }
        } else {
            if (Unk_Fabs_0040d4d0(candidate_blowup->screen_position.x - batarang->aim.x) < 0.1f &&
                Unk_Fabs_0040d4d0(candidate_blowup->screen_position.y - batarang->aim.y) < 0.1f &&
                NuVecDistSqr(&candidate_blowup->mid_position, &object->v80, &delta) < selected_distance) {
                blowup = candidate_blowup;
                break;
            }
        }
    }
    if (nearest_blowup != 0 && nearest_distance < selected_distance) {
        blowup = nearest_blowup;
    }
    if (blowup != 0) {
        selected_position = blowup->mid_position;
        selected = blowup;
        selected_type = 2;
        platform = blowup->platform;
    }
    if (selected != 0) {
        origin.x = object->v80.x;
        origin.y = (object->upper_position.y + object->v80.y) * 0.5;
        origin.z = object->v80.z;
        NuVecSub(&ray, &selected_position, &origin);
        if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0 && (platform == -1 || TerrainPlatId() != platform)) {
            return 0;
        }
        if (selected_type == -1) {
            return 0;
        }
        if (BatarangAppendTarget((BATARANG_NATIVE *)batarang, selected, selected_type) == 2) {
            return 1;
        }
    }
    return 0;
}

i32 Unk_InlineUser_0040d4d0(WORLDINFO_s *world, GameObject_s *object, i32 automatic) {
    return FUN_0040d4d0(world, object, automatic);
}

struct nupad_s;

struct GamePad_0040dd50 {
    nupad_s *pad;
    u32 buttons_held;    // 0x04
    u32 buttons_pressed; // 0x08
    u8 pad0c[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    f32 input_x;         // 0x2c
    f32 input_y;         // 0x30
};

extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// from lb1 batman/unk_0040d270.cpp
void FUN_0040dd50(GameObject_s *object, i32 mode) {
    object->batarang->owner = object;
    object->batarang->active = 1;
    object->batarang->current = 0;
    object->batarang->flight_time = 0.0f;
    object->batarang->velocity.x = NuSinApprox((u16)object->facing_angle) * 4.0;
    object->batarang->velocity.y = object->velocity.y * 0.5;
    object->batarang->velocity.z = NuCosApprox((u16)object->facing_angle) * 4.0;
    NewRumble(object->pad->pad, 0.5f, 0);
    object->batarang->position = object->v80;
    if (object->b128c & 0x10) {
        i32 joint = object->p54->p24->throw_locator;
        if (joint != -1 && object->p50->points_of_interest[joint] != 0) {
            object->batarang->position = *(nuvec_s *)&object->locator_matrices[joint].m30;
        }
    }
    if (object->batarang->count == 0 && mode == 2) {
        FUN_0040d4d0(WORLD, object, 1);
        if (object->batarang->count == 0) {
            object->batarang->targets[object->batarang->count].fallback_position.x =
                NuSinApprox((u16)object->facing_angle) * 2.0f + object->v80.x;
            object->batarang->targets[object->batarang->count].fallback_position.y = object->v80.y;
            object->batarang->targets[object->batarang->count].fallback_position.z =
                NuCosApprox((u16)object->facing_angle) * 2.0f + object->v80.z;
            object->batarang->targets[object->batarang->count].object =
                &object->batarang->targets[object->batarang->count].fallback_position;
            object->batarang->targets[object->batarang->count].type = 3;
            object->batarang->targets[object->batarang->count].lost = 0;
            object->batarang->count++;
        }
    }
}

// from lb1 batman/unk_0040d270.cpp
static i32 FUN_0040dff0(BATARANG_s *batarang, i32 index, nuvec_s *out) {
    if (batarang->active != 0 && batarang->count > 0 && index == batarang->count) {
        *out = batarang->owner->v80;
        GameObject_s *owner = batarang->owner;
        if (owner->b128c & 0x10) {
            i32 joint = owner->p54->p24->throw_locator;
            if (joint != -1 && owner->p50->points_of_interest[joint] != 0) {
                *out = *(nuvec_s *)&owner->locator_matrices[joint].m30;
            }
        }
        return 1;
    }
    if (index < batarang->count) {
        BATARANG_TARGET_s *target = &batarang->targets[index];
        if (target->type == 0) {
            *out = ((GameObject_s *)target->object)->v80;
            return 1;
        }
        if (target->type == 1) {
            *out = ((DETONATOR_s *)target->object)->v0c;
            return 1;
        }
        if (target->type == 2) {
            *out = ((Blowup_0040dff0 *)target->object)->mid_position;
            return 1;
        }
        if (target->type == 3) {
            *out = *(nuvec_s *)target->object;
            return 1;
        }
    }
    return 0;
}

i32 Unk_InlineUser_0040dff0(BATARANG_s *batarang, i32 index, nuvec_s *out) {
    return FUN_0040dff0(batarang, index, out);
}

// from lb1 legogame/unk_0040d270.cpp
static void FUN_0040e0f0(char *p) {
    p[0x7d] = 0;
    p[0x7c] = 0;
    *(i32 *)(p + 0x84) = 0;
    *(i16 *)(p + 0x10c) = 0x35;
}

void Unk_InlineUser_0040e0f0(char *p) {
    FUN_0040e0f0(p);
}

extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

// from lb1 legogame/unk_0040d270.cpp
void FUN_0040e110(char *o) {
    ResetAnimPacket((ANIMPACKET_s *)(o + 8), -1);
    *(u8 *)(o + 0x9c5) = 0x5e;
    *(i16 *)(o + 0x9ba) = 0xb3;
    *(f32 *)(o + 0x980) = AnimDuration(*(i16 *)(o + 0x150c), 0xb3, 0.0f, 0.0f, 1);
}

void FUN_006858d0(numtx_s *m, i32 angle, nuvec_s *axis);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// from lb1 batman/unk_0040d270.cpp
i32 FUN_0040e270(BATARANG_s *batarang, nuvec_s *normal) {
    if (batarang == 0 || normal == 0) {
        return 0;
    }
    if (batarang->bounces > 4) {
        batarang->flags &= ~1u;
        --batarang->bounces;
        batarang->normal = v000;
        return 0;
    }
    batarang->flags |= 1;
    batarang->normal = *normal;
    ++batarang->bounces;
    batarang->bounce_timer = 0.0f;
    nuvec_s original_velocity = batarang->velocity;
    nuvec_s reflected_velocity = batarang->velocity;
    nuvec_s axis;
    NuVecCross(&axis, &batarang->normal, &reflected_velocity);
    NuVecNorm(&axis, &axis);
    f32 rotation[16];
    NuMtxSetIdentity((numtx_s *)rotation);
    f32 magnitudes = NuVecMag(&batarang->normal) * NuVecMag(&reflected_velocity);
    f32 dot = NuVecDot(&batarang->normal, &reflected_velocity);
    f32 cosine = NuFdiv(dot, magnitudes);
    i32 angle = NuACos(cosine);
    FUN_006858d0((numtx_s *)rotation, 0x8000 - angle * 2, &axis);
    NuVecMtxRotate(&reflected_velocity, &reflected_velocity, (numtx_s *)rotation);
    f32 speed = NuVecNorm(&original_velocity, &original_velocity);
    NuVecNorm(&reflected_velocity, &reflected_velocity);
    NuVecAdd(&reflected_velocity, &reflected_velocity, &original_velocity);
    NuVecNorm(&reflected_velocity, &reflected_velocity);
    NuVecScale(&reflected_velocity, &reflected_velocity, (f32)(speed * (f64)0.8f));
    batarang->velocity.x = SeekLinearF(batarang->velocity.x, reflected_velocity.x, 10.0f);
    batarang->velocity.y = SeekLinearF(batarang->velocity.y, reflected_velocity.y, 10.0f);
    batarang->velocity.z = SeekLinearF(batarang->velocity.z, reflected_velocity.z, 10.0f);
    return 1;
}

// from lb1 batman/unk_0040d270.cpp
void Unk_0040e180(void) {
    BATARANG_s *r = (BATARANG_s *)DAT_0098e930;
    for (i32 i = 0; i < 8; i++) {
        FUN_0040e0f0((char *)&r[i]);
    }
}

void FUN_006858d0(numtx_s *m, i32 angle, nuvec_s *axis);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk0040e540Obj {
    u8 gap0[0x100 - 0x0];
    nuvec_s vec;
    u8 pad10c[0x10f - 0x10c];
    u8 flags;  // 0x10f
    f32 timer; // 0x110
};

// from lb1 legogame/unk_0040d270.cpp
void Unk_0040e540(Unk0040e540Obj *o) {
    if (o && (o->flags & 1)) {
        if (o->timer < (f64)0.2f) {
            o->timer += FRAMETIME;
        } else {
            o->flags &= 0xfe;
            o->vec = v000;
            o->timer = 0.0f;
        }
    }
}

struct Unk40ef70Ent {
    void *ptr;
    u8 type;
    char pad5[0x14 - 5];
};

// from lb1 legogame/unk_0040d270.cpp
static i32 Unk_0040e5d0(char *o) {
    nuvec_s tmp2;
    nuvec_s tmp1;
    NuVecScale(&tmp1, (nuvec_s *)(o + 0x70), FRAMETIME * 2.0f);
    NuVecAdd(&tmp2, (nuvec_s *)(o + 0x64), &tmp1);
    if (NewRayCastScaleYMask((nuvec_s *)(o + 0x64), &tmp1, 0.0f, 1.0f, 0, 0x1f)) {
        i32 id = TerrainPlatId();
        if (*(u8 *)(o + 0x7d) != 0 && *(u8 *)(o + 0x7e) >= *(u8 *)(o + 0x7c)) {
            return 1;
        }
        Unk40ef70Ent *e = &((Unk40ef70Ent *)o)[*(u8 *)(o + 0x7e)];
        u8 t = e->type;
        if (t == 0 || t == 1) {
            return 1;
        }
        if (t == 2) {
            return *(i16 *)((char *)e->ptr + 0x10e) != id;
        }
        if (t == 3) {
            return 1;
        }
    }
    return 0;
}

extern "C" i16 ID_DEFAULTCHARACTER_B;

i32 FUN_0040e870(i32 character_id) {
    return character_id == ID_DEFAULTCHARACTER_B ? 0x36 : 0x35;
}

extern "C" void Batarang_GetSightInfo(i32 character, i32 *red, i32 *green, i32 *blue, char *text) {
    if (character == ID_DEFAULTCHARACTER_B) {
        *red = 255;
        *green = 0;
        *blue = 31;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xb1");
        }
    } else {
        *red = 255;
        *green = 223;
        *blue = 0;
        if (text != NULL) {
            NuStrCpy(text, "\xc2\xa7");
        }
    }
}

struct Unk40f480Obj {
    u8 gap0[0x80 - 0x0];
    char pos[12];
    u8 gap8c[0xb7c - 0x8c];
    u32 *mask;
};

extern TIMER g_unk00a90ca8;
extern "C" void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);

// from lb1 legogame/unk_0040d270.cpp
void FUN_0040e910(GameObject_s *o) {
    if (o->blowup_mask_enabled != 0) {
        memset(o->pb94, 0, 0x630);
    }
}

// from lb1 batman/unk_0040d270.cpp
void Unk_0040e940(WORLDINFO_s *sys, Unk40f480Obj *obj) {
    f32 best = 1e9f;
    Blowup_0040dff0 *bestEnt = 0;
    i32 bestIdx = -1;
    u32 *mask = obj->mask;
    if (mask != 0) {
        Blowup_0040dff0 *e = (Blowup_0040dff0 *)sys->gizmo_blowups;
        if (e != 0) {
            for (i32 i = 0; i < sys->gizmo_blowup_count; i++, e++) {
                u32 fl = e->flagsa0;
                if (!(fl & 1) && (fl & 0x800000) && (fl & 0x4000)) {
                    if ((fl & 0x8000) && (e->flagsa4 & 1)) {
                        u32 u = obj->mask[i + 0x10];
                        f32 v = (f32)u;
                        if (v < best) {
                            best = v;
                            bestEnt = e;
                            bestIdx = i;
                        }
                    }
                } else {
                    mask[i >> 5] &= ~(1 << (i & 0x1f));
                }
            }
            if (bestEnt != 0) {
                nuvec_s tmp;

                mask[bestIdx + 0x10] = g_unk00a90ca8.update_count;
                mask[bestIdx >> 5] &= ~(1 << (bestIdx & 0x1f));
                NuVecSub(&tmp, &bestEnt->mid_position, (nuvec_s *)obj->pos);
                if (!NewRayCastScaleYMask((nuvec_s *)obj->pos, &tmp, 0.0f, 1.0f, 0, 0) ||
                    (bestEnt->platform != -1 && TerrainPlatId() == bestEnt->platform)) {
                    mask[bestIdx >> 5] |= 1 << (bestIdx & 0x1f);
                }
            }
        }
    }
}

static inline i32 SelectObject(i32 character_id) {
    if (character_id == ID_DEFAULTCHARACTER_B) {
        return 0x36;
    }
    return 0x35;
}

// from lb1 batman/unk_0040d270.cpp
i32 Unk_0040eb40(GameObject_s *obj) {
    if (!(obj->p54->p24->abilities & 0x20000000)) {
        return 0;
    }
    obj->batarang->object = SelectObject(obj->type15b0);
    if (WORLD->lev_objs[obj->batarang->object].active) {
        if (obj->b9db == 0x46 || obj->b9db == 0x6b || obj->b9db == 0x6c || obj->b9db == 0x6e || obj->b9db == 0x44 || obj->b9db == 0x6f) {
            if (obj->b9db == 0x6e || obj->b9db == 0x44) {
                obj->b9db = 0x6e;
            } else {
                obj->b9db = 0x6b;
            }
        } else {
            obj->b9db = 0x4d;
        }
        if (obj->b9db != 0x6e && obj->b9db != 0x6f) {
            obj->context_animation = 0x90;
        }
        obj->context_timer = 0.0f;
        obj->context_variant_flags |= 0x40000;
        obj->context_phase = 0;
        obj->landing_followup = 0;
        obj->batarang->owner = obj;
        obj->batarang->count = 0;
        obj->batarang->aim.x = obj->camera_screen_position.x;
        obj->batarang->aim.y = obj->camera_screen_position.y;
        obj->batarang->aim.z = 1.0f;
        obj->batarang->aim_velocity.x = obj->batarang->aim_velocity.y = obj->batarang->aim_velocity.z = 0.0f;
        obj->batarang->aim_trail_count = 0;
        memset(obj->batarang->aim_trail, 0, sizeof(obj->batarang->aim_trail));
        KeepPointOnScreen(&obj->batarang->aim, &obj->batarang->aim_velocity);
        return 1;
    }
    return 0;
}

#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"

struct GAMEMESSAGE_s;
struct Unk40f480Obj;
extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void Unk_0040e940(WORLDINFO_s *world, Unk40f480Obj *obj);
i32 Unk_0040eb40(GameObject_s *object);
extern "C" void Batarang_GetSightInfo(i32 character, i32 *red, i32 *green, i32 *blue, char *text);
extern "C" void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);
extern "C" i32 ObjLandReady(GameObject_s *obj);
f32 NuPowCached(f32 base, f32 exponent);
extern "C" GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *msg);
extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);
extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32 ignored);
void FUN_005b5f40(GameObject_s *obj, i32 type, i32 sfx);
extern ADDGAMEMSG AddGameMsg_Default;
extern f32 g_unk00a90cc0;
extern u32 g_unk00933128;
extern u32 g_unk0093312c;
extern i32 g_unk00933c60;
extern i32 g_unk00933c64;
extern "C" i32 g_unk00933c6c;
extern "C" i32 g_unk00933c70;
extern char *g_unk00909960;
extern i32 g_unk00905994;
extern f32 g_unk00905998;

// The colours of a character's batarang sight as bytes.
static inline void Batarang_GetSightColour(i32 character, u8 *red, u8 *green, u8 *blue, char *text) {
    i32 r;
    i32 g;
    i32 b;
    Batarang_GetSightInfo(character, &r, &g, &b, text);
    *red = (u8)r;
    *green = (u8)g;
    *blue = (u8)b;
}

// from lb1 batman/unk_0040d270.cpp
void FUN_0040ed30(GameObject_s *obj) {
    i32 i;
    ADDGAMEMSG msg;
    nuvec_s position;
    char name[32];
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    Unk_0040e940(world, (Unk40f480Obj *)obj);
    i8 context = obj->b9db;
    if (context == 0x50) {
        obj->flags1288 |= 0x800000;
        if (obj->f1234 >= 0.25f) {
            Unk_0040eb40(obj);
        } else if (AnimPlaying(&obj->anim_packet, obj->context_animation, 0, 0)) {
            if (obj->pad->input_magnitude > 0.0f) {
                obj->b9db = -1;
            } else {
                obj->context_timer -= FRAMETIME;
                if (obj->context_timer <= 0.0f) {
                    if (obj->pad->buttons_held & g_unk0093312c) {
                        if (!Unk_0040eb40(obj)) {
                            obj->f1234 = 0.0f;
                            obj->b9db = -1;
                        }
                    } else {
                        obj->b9db = -1;
                    }
                }
            }
        }
    } else if (context == 0x4d || context == 0x6b || context == 0x6c || context == 0x6e || context == 0x6f) {
        if (obj->context_phase == 0) {
            if (context != 0x6c && context != 0x6f) {
                obj->flags1288 |= 0x800000;
                obj->context_variant_flags |= 0x40000;
                if (obj->pad->buttons_pressed & g_unk00933128) {
                    FUN_0040e0f0((char *)obj->batarang);
                    FUN_005b5f40(obj, 0, -1);
                    return;
                }
            }
            i32 hold = (obj->pad->buttons_held & g_unk0093312c || obj->context_timer < 0.3f) && context != 0x6c && context != 0x6f;
            if (hold) {
                if (obj->p50->model_data_b[obj->context_animation] == 0 || AnimPlaying(&obj->anim_packet, obj->context_animation, 1, 0)) {
                    obj->context_timer += FRAMETIME;
                    f32 x = obj->pad->input_x * 1.25;
                    f32 y = obj->pad->input_y * 1.25;
                    for (i = obj->batarang->aim_trail_count - 1; i >= 0; i--) {
                        if (i < 7) {
                            obj->batarang->aim_trail[i + 1] = obj->batarang->aim_trail[i];
                        }
                    }
                    obj->batarang->aim_velocity.x = SeekValF(obj->batarang->aim_velocity.x, x, 10.0f);
                    obj->batarang->aim_velocity.y = SeekValF(obj->batarang->aim_velocity.y, y, 10.0f);
                    obj->batarang->aim.x += obj->batarang->aim_velocity.x * FRAMETIME;
                    obj->batarang->aim.y += obj->batarang->aim_velocity.y * FRAMETIME;
                    obj->batarang->aim_trail[0] = obj->batarang->aim;
                    if (obj->batarang->aim_trail_count < 8) {
                        obj->batarang->aim_trail_count++;
                    }
                }
                KeepPointOnScreen(&obj->batarang->aim, &obj->batarang->aim_velocity);
                if (FUN_0040d4d0(WORLD, obj, 0)) {
                    NewBuzzFrames(obj->pad->pad, 1, 0);
                }
                u8 red;
                u8 green;
                u8 blue;
                Batarang_GetSightColour(obj->type15b0, &red, &green, &blue, name);
                msg = AddGameMsg_Default;
                msg.scale = 1.0f;
                msg.red = red;
                msg.green = green;
                msg.blue = blue;
                msg.text = name;
                msg.flags = 0x1080;
                for (i = obj->batarang->aim_trail_count - 1; i > 0; i--) {
                    if (NuVecDistSqr(&obj->batarang->aim_trail[i], &obj->batarang->aim_trail[i - 1], 0) != 0.0f) {
                        msg.position = &obj->batarang->aim_trail[i];
                        msg.alpha = (u8)(NuPowCached(0.75f, (f32)(i * 2)) * ((g_unk00a90cc0 * 0.2f + 0.8f) * 128.0));
                        AddGameMsg(&msg);
                    }
                }
                msg.position = &obj->batarang->aim;
                msg.alpha = (u8)((g_unk00a90cc0 * 0.2f + 0.8f) * 128.0);
                AddGameMsg(&msg);
                if (g_unk00905994 != 0) {
                    msg.text = "[  ]";
                    msg.b4f = 0;
                } else {
                    msg.text = g_unk00909960;
                    msg.b4f = 4;
                }
                msg.scale = g_unk00905998;
                msg.flags = 0x87;
                msg.alpha = (u8)((0.8f - g_unk00a90cc0 * 0.2f) * 128.0);
                for (i = 0; i < obj->batarang->count; i++) {
                    if (FUN_0040dff0(obj->batarang, i, &position)) {
                        msg.position = &position;
                        AddGameMsg(&msg);
                    }
                }
            } else if (obj->batarang->count > 0 && context != 0x6c && context != 0x6f) {
                obj->context_variant_flags &= 0xfffbffff;
                obj->context_phase = 1;
                if (context == 0x4d) {
                    obj->context_animation = 0x65;
                }
                obj->context_duration = AnimDuration(obj->type15b0, obj->context_animation, 0.0f, 0.0f, 1);
                if (obj->context_duration <= 0.0f) {
                    obj->context_duration = 0.5f;
                }
                obj->context_variant_flags &= 0xffffffbf;
                obj->context_timer = 0.0f;
                if (obj->p50->model_data_b[obj->context_animation] != 0 && AnimListFrame(obj->p50, obj->context_animation, 0) == 0.0f) {
                    obj->context_variant_flags &= 0xffffffbf;
                } else {
                    obj->context_variant_flags |= 0x40;
                    obj->batarang_mode = 1;
                }
                GameAudio_PlaySfx(0x69, &obj->v80, 0, 0);
            } else if (context == g_unk00933c64 || context == g_unk00933c60) {
                obj->b9db = 0x46;
            } else if (context == g_unk00933c70 || context == g_unk00933c6c) {
                obj->b9db = 0x44;
            } else {
                obj->b9db = -1;
            }
        } else if (obj->context_phase == 1) {
            f32 *time = 0;
            obj->context_variant_flags &= 0xfffbffff;
            if (obj->pad->buttons_pressed & g_unk00933128) {
                obj->landing_followup = 1;
            }
            if (((obj->context_variant_flags >> 6) & 1) && obj->landing_followup == 1 && obj->context_timer >= 0.2f) {
                FUN_005b5f40(obj, 0, -1);
                obj->flags128c |= 0x4000;
            } else if (((obj->context_variant_flags >> 6) & 1) && obj->pad->input_magnitude > 0.0f && obj->context_timer >= 0.3f) {
                obj->b9db = -1;
            } else if (context == 0x6b) {
                obj->b9db = 0x6c;
            } else if (context == 0x6e) {
                obj->b9db = 0x6f;
            } else if (obj->p50->model_data_b[obj->context_animation] == 0 ||
                       (time = AnimPlaying(&obj->anim_packet, obj->context_animation, 1, 0)) != 0) {
                obj->context_timer += FRAMETIME;
                if (obj->context_timer >= obj->context_duration) {
                    if (obj->b9db == 0x4d) {
                        obj->b9db = -1;
                    }
                } else if (!(obj->context_variant_flags & 0x40)) {
                    i32 release = 1;
                    if (obj->p50->model_data_b[obj->context_animation] != 0) {
                        f32 frame = AnimListFrame(obj->p50, obj->context_animation, 2);
                        release = time != NULL && *time > 0.0f && *time >= frame;
                    }
                    if (release != 0) {
                        obj->context_variant_flags |= 0x40;
                        obj->batarang_mode = 1;
                    }
                }
            }
        }
        if (!(obj->context_variant_flags & 0x40) && obj->batarang_mode == 0) {
            obj->flags1288 |= 0x800000;
        }
    } else if ((obj->flags1fc & 0x80) && (obj->p54->p24->abilities & 0x20000000) && obj->batarang != 0 && obj->batarang->active == 0 &&
               obj->batarang_count > 0 && (obj->b128c & 0x10) && obj->b254 != 0 && obj->camera_screen_position.z > 0.0f &&
               obj->f1234 >= 0.25f && obj->ground_flags != 0 && ObjLandReady(obj)) {
        obj->flags1288 |= 0x800000;
        if (obj->f1234 - FRAMETIME < 0.25) {
            Unk_0040eb40(obj);
        }
    }
}

#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"
extern "C" void NewRayCastGetImpactNormal(nuvec_s *normal);
extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);
void AddStreakPoints(nuvec_s *points, f32 duration, u32 colour, void *ribbon, i32 mode, void *owner);

// from lb1 batman/unk_0040d270.cpp
i32 FUN_0040f9e0(BATARANG_s *batarang) {
    i32 arrived = 0;
    nuvec_s target;
    nuvec_s direction;
    nuvec_s normal;
    nuvec_s points[2];
    f32 rate;
    u32 colour;
    if (batarang == NULL) {
        return 0;
    }
    if (batarang->current <= batarang->count && batarang->targets[batarang->current].lost == 0) {
        if (!FUN_0040dff0(batarang, batarang->current, &target)) {
            return 0;
        }
    } else {
        target = batarang->owner->v80;
    }
    rate = 5.0f;
    if (batarang->flight_time > 1.0f) {
        rate = (batarang->flight_time - 1.0) * 5.0 + 5.0;
    }
    if (batarang->flight_time < 4.0f && Unk_0040e5d0((char *)batarang)) {
        NewRayCastGetImpactNormal(&normal);
        FUN_0040e270(batarang, &normal);
    }
    if (!(batarang->flags & 1)) {
        NuVecSub(&direction, &target, &batarang->position);
        NuVecNorm(&direction, &direction);
        NuVecScale(&direction, &direction, 5.0f);
        batarang->velocity.x = SeekValF(batarang->velocity.x, direction.x, rate);
        batarang->velocity.y = SeekValF(batarang->velocity.y, direction.y, rate);
        batarang->velocity.z = SeekValF(batarang->velocity.z, direction.z, rate);
        batarang->bounce_timer = FRAMETIME + batarang->bounce_timer;
        if (batarang->bounce_timer > 0.2f && batarang->bounces > 0) {
            batarang->bounce_timer = 0.0f;
            batarang->bounces--;
        }
    } else {
        Unk_0040e540((Unk0040e540Obj *)batarang);
    }
    batarang->position.x += batarang->velocity.x * FRAMETIME;
    batarang->position.y += batarang->velocity.y * FRAMETIME;
    batarang->position.z += batarang->velocity.z * FRAMETIME;
    points[1] = points[0] = batarang->position;
    points[0].x += 0.1f;
    points[1].x -= 0.1f;
    if (batarang->object == 0x35) {
        colour = 0xff64ffff;
    } else if (batarang->object == 0x36) {
        colour = 0xff6464e6;
    } else {
        colour = 0xffffffff;
    }
    AddStreakPoints(points, 0.25f, colour, &batarang->ribbon, 0, batarang);
    if (NuVecDistSqr(&batarang->position, &target, 0) < 0.0625f) {
        arrived = 1;
    }
    return arrived;
}

struct GAMEMESSAGE_s;
i32 FUN_0040f9e0(BATARANG_s *batarang);
i32 Unk_0040eb40(GameObject_s *object);
extern "C" GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *msg);
extern "C" void NewBuzzFrames(nupad_s *pad, i32 frames, i32 ignored);
extern "C" void GameCam_HitJudder(void);
i32 StunGameObject(GameObject_s *obj, GameObject_s *by, f32 time, i32 flags);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b, i32 c, i32 d);
void Detonator_Explode(struct DETWORLD_s *world, DETONATOR_s *detonator);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AvailableToPlayer(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f);
i32 FindGameMsgs(i32 type, i32 clear, i32 player, GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
extern "C" i32 qrand(void);
extern ADDGAMEMSG AddGameMsg_Default;
extern u32 g_unk0093312c;
extern char *g_unk00909960;
extern f32 g_unk00905998;
extern f32 g_unk0090599c;
extern i16 g_unk0090872c;
extern struct LEVELDATA_s *g_unk009c396c;
extern i32 g_unk00993410;
extern u32 g_unk0098f210[2][0x210];

// from lb1 batman/unk_0040d270.cpp
void FUN_0040fd20(WORLDINFO_s *world) {
    void *candidates[512];
    ADDGAMEMSG msg;
    BATARANG_s *batarang;
    i32 i;
    for (i = 0, batarang = (BATARANG_s *)DAT_0098e930; i < 8; i++, batarang++) {
        if (batarang->active) {
            GameAudio_PlaySfx(0x6b, &batarang->position, 0, 0);
            batarang->flight_time = (f32)(batarang->flight_time + FRAMETIME);
            if (batarang->flight_time >= 2.0f && batarang->flight_time > 4.0f) {
                batarang->flight_time = 4.0f;
            }
            while (batarang->targets[batarang->current].lost != 0 && batarang->current < batarang->count) {
                batarang->current++;
            }
            if (FUN_0040f9e0(batarang)) {
                if (batarang->current >= batarang->count) {
                    batarang->owner->f1234 = 0.0f;
                    NewBuzzFrames(batarang->owner->pad->pad, 1, 0);
                    if (batarang->owner->pad->buttons_held & g_unk0093312c) {
                        Unk_0040eb40(batarang->owner);
                    } else if (batarang->owner->pad->input_magnitude == 0.0f &&
                               (batarang->owner->b9db == -1 || batarang->owner->b9db == 0x6c || batarang->owner->b9db == 0x6f) &&
                               batarang->owner->p50->model_data_b[0x98] != 0) {
                        if (batarang->owner->b9db == -1) {
                            batarang->owner->b9db = 0x50;
                            batarang->owner->context_animation = 0x98;
                            batarang->owner->context_timer =
                                AnimDuration(batarang->owner->type15b0, batarang->owner->context_animation, 0.0f, 0.0f, 1);
                        } else if (batarang->owner->b9db == 0x6c) {
                            batarang->owner->context_phase = 0;
                            batarang->owner->b9db = 0x46;
                        } else {
                            batarang->owner->context_phase = 0;
                            batarang->owner->b9db = 0x44;
                        }
                    }
                    GameAudio_PlaySfx(0x6a, &batarang->owner->v80, 0, 0);
                    FUN_0040e0f0((char *)batarang);
                } else {
                    BATARANG_TARGET_s target = batarang->targets[batarang->current];
                    GameObject_s *object = (GameObject_s *)target.object;
                    if (target.type != 3) {
                        NewRumble(batarang->owner->pad->pad, 0.5f, 0);
                        NewBuzzFrames(batarang->owner->pad->pad, 1, 0);
                        GameCam_HitJudder();
                    }
                    batarang->flight_time = 0.0f;
                    batarang->current++;
                    if (target.type == 0) {
                        if (object->type15b0 == g_unk0090872c && WORLD->current_level == g_unk009c396c && object->b24c == -1) {
                            object->flags140c |= 2;
                            StunGameObject(object, batarang->owner, g_unk0090599c, 0);
                        } else if (object->type15b0 == g_unk0090872c && object->b24c == -1) {
                            object->flags140c |= 1;
                            StunGameObject(object, batarang->owner, g_unk0090599c, 0);
                        } else if (!(object->flags140c & 0x20000000)) {
                            ObjHitObj(batarang->owner, object, 1, 0, 0, 1);
                        }
                    } else if (target.type == 1) {
                        Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)object);
                    } else if (target.type == 2) {
                        GizmoBlowupBlowup((GIZMOBLOWUP_s *)object, 1, 2, 2, 0, 1);
                    }
                }
            }
        }
    }
    if (g_unk00993410 != 0 && AvailableToPlayer(0, 0x20000000, 0, -1, 0, 1) && FindGameMsgs(9, 0, -1, 0, 0) < 3) {
        Blowup_0040dff0 *blowup = (Blowup_0040dff0 *)world->gizmo_blowups;
        i32 total = world->gizmo_blowup_count;
        i32 count = 0;
        for (i = 0; i < total; i++, blowup++) {
            if ((g_unk0098f210[0][i >> 5] & (1 << (i & 31))) || (g_unk0098f210[1][i >> 5] & (1 << (i & 31)))) {
                candidates[count++] = blowup;
            }
        }
        if (count > 0 && ParticlesPerSecond((f32)(count / 2), FRAMETIME) > 0) {
            blowup = (Blowup_0040dff0 *)candidates[qrand() / (0xffff / count + 1)];
            if (!FUN_0040d370(0, (i32)blowup)) {
                msg = AddGameMsg_Default;
                msg.scale = g_unk00905998;
                msg.text = g_unk00909960;
                msg.position = &blowup->mid_position;
                msg.flags = 0xc007;
                msg.b4f = 4;
                msg.duration = 0.25f;
                msg.b4e = 9;
                msg.alpha = 0x40;
                AddGameMsg(&msg);
            }
        }
    }
}

// from lb1 batman/unk_0040d270.cpp
void FUN_0040e750(void *data) {
    BATARANG_s *r = (BATARANG_s *)DAT_0098e930;
    for (i32 i = 0; i < 8; ++i, ++r) {
        if (r->owner == data) {
            FUN_0040e0f0((char *)r);
        } else if (r->count > 0) {
            for (i32 j = 0; j < r->count; ++j) {
                if (r->targets[j].object != data) {
                    continue;
                }
                if (data == r->owner) {
                    FUN_0040e0f0((char *)r);
                } else if (r->active != 0) {
                    r->targets[j].lost = 1;
                } else {
                    for (i32 k = j; k < r->count - 1; ++k) {
                        r->targets[k] = r->targets[k + 1];
                    }
                    --r->count;
                }
            }
        }
    }
}

// from lb1 batman/unk_0040d270.cpp
void FUN_0040e6c0(void) {
    numtx_s mtx;
    BATARANG_s *r = (BATARANG_s *)DAT_0098e930;
    for (i32 i = 0; i < 8; i++, r++) {
        if (r->active && WORLD->lev_objs[r->object].active) {
            NuMtxSetTranslation(&mtx, &r->position);
            NuSpecialDrawAt(&WORLD->lev_objs[r->object].special, &mtx);
        }
    }
}

i32 Unk_InlineUser_0040e5d0(char *o) {
    return Unk_0040e5d0(o);
}

struct Unk40f1e0Slot {
    void *object;
    u8 type;
    u8 lost;
    u8 pad6[2];
    nuvec_s fallback;
};

struct Unk40f1e0Rec { // size 0x190, the DAT_009be678 entries
    Unk40f1e0Slot slots[10];
    u8 padc8[0x164 - 0xc8];
    void *owner;
    u8 pad168[0x174 - 0x168];
    i32 f174;
    u8 pad178[0x184 - 0x178];
    i16 s1;
    i16 s2;
    u8 count;
    u8 inFlight;
    u8 pad18a[0x190 - 0x18a];
};

extern Group40d5f0 DAT_009be678[8];
void FUN_0040e630(char *p);

i32 Unk_InlineUser_0040d3f0(BATARANG_NATIVE *batarang, void *selected, i32 type) {
    return BatarangAppendTarget(batarang, selected, type);
}
