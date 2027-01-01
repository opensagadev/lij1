// legogame/unk_0047d0d0.cpp: ported from lb1.

#include <string.h>

#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct UnkBitWorld;

i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear);

extern "C" char *WorldInfo_CurrentlyActive(void);
extern u8 debris_object_switches[0x80];

void GizAction_ActivateEffect(void *flow, void *box, char **params, i32 count) {
    i32 visible = 1;
    i32 id = -1;
    for (i32 i = 0; i < count; ++i) {
        char *value = NuStrIStr(params[i], "part_effect_id");
        if (value != NULL) {
            value += NuStrLen("part_effect_id") + 1;
            id = NuAToI(value);
            if (id < 0 || id >= 0x80) {
                id = -1;
            }
        } else if (NuStrICmp(params[i], "FALSE") == 0) {
            visible = 0;
        }
    }
    if (id != -1) {
        debris_object_switches[id] = visible;
        Unk_SetWorldFlagBit(*(UnkBitWorld **)(WorldInfo_CurrentlyActive() + 0x134), id, visible);
    }
}
