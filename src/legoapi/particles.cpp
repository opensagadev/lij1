// legoapi/particles.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00939920 = -1;
i32 g_unk00939924 = -1;
i32 g_unk00939928 = -1;
i32 g_unk0093992c = -1;
i32 g_unk00939930 = -1;
i32 g_unk00939934 = -1;
i32 g_unk00939938 = -1;
i32 g_unk0093993c = -1;
i32 g_unk00939940 = -1;
i32 g_unk00939944 = -1;
i32 g_unk00939948 = -1;
i32 g_unk0093994c = -1;
i32 g_unk00939950 = -1;
i32 DEBPAGE_GENERAL = -1;
i32 DEBPAGE_CHARACTER = -1;
i32 DEBPAGE_AREA = -1;

void Particles_Stop(WORLDINFO *world) {
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
    }
    if (DEBPAGE_CHARACTER != -1) {
        edppStopPage((i8)DEBPAGE_CHARACTER);
    }
    if (DEBPAGE_GENERAL != -1) {
        edppStopPage((i8)DEBPAGE_GENERAL);
    }
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)DEBPAGE_AREA);
    }
    DebFreeAllCreatedEffects();
}

void SetEffectVisibility(char *name, i32 visible) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 type = LookupDebrisEffectPageOnly(name, (i8)world->page_pp);

    if (type != -1) {
        if (visible != 0) {
            DebrisTypeStatusAlwaysOn(type);
        } else {
            DebrisTypeStatusAlwaysOff(type);
        }
    }
}

void Particles_Start(WORLDINFO *world) {
    if (DEBPAGE_AREA != -1) {
        edppStartPage(DEBPAGE_AREA);
    }
    if (world->page_pp != -1) {
        edppStartPage((u8)world->page_pp);
    }
    DebrisSetRenderGroup(1);
    if (world->page_anim >= 0) {
        edanimStartPage(world->page_anim);
    }
}

void Particles_Load(WORLDINFO *world, char **names, i32 count, i32 named_count) {
    char path[256];
    world->page_pp = -1;
    sprintf(path, "%s.ptl", world->config_file);
    if (NuFileExists(path)) {
        world->page_pp = edppLoadPage(path, 1, world->current_gscn);
    }
    world->game_debris_sys = InitGameDebris(&world->giz_buffer, &world->buffer_end, count, named_count, names, world->page_pp);
}

void Particles_LoadAreaPage(char *path) {
    DEBPAGE_AREA = -1;
    if (NuFileExists(path) != 0) {
        DEBPAGE_AREA = edppLoadPage(path, 1, 0);
    }
}

void Particles_DumpAreaPage() {
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)(DEBPAGE_AREA));
        edppClearPage((i8)(DEBPAGE_AREA));
        DEBPAGE_AREA = -1;
    }
}
