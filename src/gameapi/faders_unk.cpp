// gameapi/faders_unk.cpp: ported from lb1.
#include <new>
#include <string.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gizmo_unk.h"
#include <stddef.h>
#include "lb1/gameapi/gameobject_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameanim_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

struct Unk00628680Obj {
    u8 gap0[0x5138 - 0x0];
    char *specials;
    i32 count;
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// from lb1 gameapi/faders_unk.cpp
void HideAllFaderSpecials(Unk00628680Obj *obj) {
    if (obj->specials != 0) {
        for (i32 i = 0; i < obj->count; i++) {
            NuSpecialSetVisibility(obj->specials + i * 0x24, 0);
        }
    }
}

struct FADER_s {
    nuhspecial_s special;         // 0x00
    nuhspecial_s while_animating; // 0x0c
    nuhspecial_s draw_at;         // 0x18
};

void NuFParDestroy(NUFPAR *parser);
extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

// from lb1 gameapi/faders_unk.cpp
void Faders_Configure(WORLDINFO_s *world, char *config) {
    world->faders = NULL;
    world->fader_count = 0;
    if (world->scn140 == NULL) {
        return;
    }
    NUFPAR *parser = NuFParCreateMem("faders", config, 0xffff);
    if (parser == NULL) {
        return;
    }
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->faders = (FADER_s *)world->buf104.addr;
    FADER_s *fader = world->faders;
    while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "fader") != 0) {
            continue;
        }
        memset(&fader->special, 0, sizeof(fader->special));
        memset(&fader->while_animating, 0, sizeof(fader->while_animating));
        memset(&fader->draw_at, 0, sizeof(fader->draw_at));
        if (NuFParGetWord(parser) == 0 || NuSpecialFind(world->scn140, &fader->special, parser->word_buf, 1) == 0) {
            continue;
        }
        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "while_animating") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuSpecialFind(world->scn140, &fader->while_animating, parser->word_buf, 1);
                }
            } else if (NuStrICmp(parser->word_buf, "draw_at") == 0) {
                if (NuFParGetWord(parser) != 0) {
                    NuSpecialFind(world->scn140, &fader->draw_at, parser->word_buf, 1);
                }
            }
        }
        ++fader;
        ++world->fader_count;
    }
    NuFParDestroy(parser);
    if (world->fader_count > 0) {
        world->buf104.addr = ((u32)fader + 3) & ~3;
    } else {
        world->faders = NULL;
    }
}

extern "C" nucamera_s *pNuCam;

extern "C" NUMTX *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" f32 NuSpecialGetAnimPos(nuhspecial_s *special);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *special, NUMTX *mtx, f32 alpha);
extern "C" f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *dist);

void DrawFaders(WORLDINFO_s *world) {
    FADER_s *fader = world->faders;
    if (fader == NULL) {
        return;
    }
    for (i32 i = 0; i < world->fader_count; i++, fader++) {
        NUMTX mtx;
        if (NuSpecialExistsFn(&fader->draw_at)) {
            mtx = *NuSpecialGetDrawMtx(&fader->draw_at);
        } else {
            mtx = *NuSpecialGetDrawMtx(&fader->special);
        }
        f32 alpha;
        if (NuSpecialExistsFn(&fader->while_animating)) {
            alpha = 1.0f - NuSpecialGetAnimPos(&fader->while_animating);
        } else {
            f32 dist = NuVecDist((NUVEC *)&mtx.m30, (NUVEC *)&pNuCam->mtx.m30, 0);
            if (dist < 0.5f) {
                continue;
            }
            if (dist < 2.0f) {
                alpha = (dist - 0.5) / 1.5;
            } else {
                alpha = 1.0f;
            }
        }
        if (alpha > 0.0f) {
            NuSpecialDrawAtAlpha(&fader->special, &mtx, alpha);
        }
    }
}
