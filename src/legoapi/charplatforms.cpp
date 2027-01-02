// legoapi/charplatforms.cpp: from saga-pc's file of that name.
#include <new>
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i16 g_unk009383c8 = -1;

GAMEOBJECT *CharPlatform_FindObjFromPlatID(CHARPLATFORMSYS_s *platforms, i32 id) {
    i32 i;
    if (platforms == NULL) {
        return NULL;
    }
    for (i = 0; i < platforms->platform_count; ++i) {
        if (platforms->platforms[i].object != NULL && platforms->platforms[i].platform_id == id) {
            return platforms->platforms[i].object;
        }
    }
    return NULL;
}

void Unk_0060ea50(void) {
}
