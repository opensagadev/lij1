// legogame/unk_0047d0d0.cpp: ported from lb1 (tools/mapping/port.py).

#include <string.h>

#include "lb1/nu2api/nucore/nustring.h"
struct UnkBitWorld;

i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear);

i32 NuAToI(const char *s);

char *WorldInfo_CurrentlyActive(void);
// GLOBAL: LEGOINDY 0x009f2298
extern u8 g_unk009f2298[0x80];

// FUNCTION: LEGOINDY 0x0047d0d0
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
        g_unk009f2298[id] = visible;
        Unk_SetWorldFlagBit(*(UnkBitWorld **)(WorldInfo_CurrentlyActive() + 0x134), id, visible);
    }
}
