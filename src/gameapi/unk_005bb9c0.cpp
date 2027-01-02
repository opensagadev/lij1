// gameapi/unk_005bb9c0.cpp: ported from lb1.
// gameapi/unk_lb1x005c9ac0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Shard file (ShardSys_Init ..
// Shards_RegisterGizmo 0x5ca810, then Shard_Collect); callbacks named by
// their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00934340 = 60;
i16 g_unk00934354[2] = {0, -1};
SHARDSYS g_unk00934358 = {g_unk00934354, NULL, 1};
i32 g_unk00934368 = 2;

extern SHARDSYS *ShardSys;

void ShardSys_Init(SHARDSYS *sys) {
    if (sys->list != NULL && sys->list[0] != -1) {
        ShardSys = sys;
        sys->count = 0;
        while (ShardSys->list[ShardSys->count] != -1) {
            ShardSys->count++;
        }
    }
}

typedef void (*SHARDSUCKPOSFN)(GameObject_s *obj, nuvec_s *out);
