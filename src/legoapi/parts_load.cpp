// legoapi/parts_load.cpp: ported from saga-pc.
#include "gameapi/edpart.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
char **PDebNameList = NULL;

void LoadPartFile(WORLDINFO *world) {
    char path[256];
    world->page_part = -1;
    edpartSetParticlePage(world->page_pp);
    if ((world->current_level->flags & (LEVEL_INTRO | LEVEL_MIDTRO | LEVEL_OUTRO)) == 0) {
        sprintf(path, "%s.par", world->config_file);
        if (NuFileExists(path) > 0) {
            world->page_part = edpartLoadPage(path, 1, world->current_gscn);
        }
        world->part_debris_sys =
            InitPartDebris(&world->giz_buffer, &world->buffer_end, 64, part_debris_count, PDebNameList, world->page_part);
    }
}

struct Unk005dbb30View {
    u8 gap0[0x2ab0 - 0x0];
    i32 page;
};

// from lb1 gameapi/unk_005f7790.cpp
void FUN_005dbb30(Unk005dbb30View *a) {
    if (a->page != -1) {
        edpartStartPage((char)a->page);
    }
}

struct Unk005f7b30View {
    u8 gap0[0x2ab0 - 0x0];
    i32 page;
};

// from lb1 gameapi/unk_005f7790.cpp
void FUN_005dbb50(Unk005f7b30View *a) {
    if (a->page != -1) {
        edpartStopPage((char)a->page);
    }
}
