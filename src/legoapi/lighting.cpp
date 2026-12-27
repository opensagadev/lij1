// legoapi/lighting.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/world/world_shared.h"
#include "legogame/startup.h"
#include "nu2api/nuanimation_gen.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    void LoadLights(WORLDINFO *world_ptr, char *path) {
        WORLDINFO *world = world_ptr;
        char filename[256];
        sprintf(filename, "%s.rtl", path);
        world->rtl_set = rtlLoadSet(filename, &world->giz_buffer, world->buffer_end);
        sprintf(filename, "%s.bur", path);
        world->burnset = edrtlBurnoutLoad(filename, &world->giz_buffer, world->buffer_end.addr);
    }
}
