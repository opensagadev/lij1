// legogame/unk_0046d720.cpp: ported from lb1 batman/status_unk.cpp.
#include <new>

#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

static void Unk_lb1x00478190(void) {
}

struct IndexEntryView;

void edSpline_RegisterSplineTypes(struct IndexEntryView *entries);

struct IndexEntryView {
    char *name; // 0x00
    i32 *idx;   // 0x04
};

extern i32 g_unk00ad2c74;

extern i32 g_unk00939ebc;

i32 g_unk009bc56c = g_unk00939ebc;

i32 g_unk009bc568 = g_unk00939ebc;

i32 g_unk009bc558 = g_unk00939ebc;

i32 g_unk009bc574 = g_unk00939ebc;

i32 g_unk009bc560 = g_unk00939ebc;

i32 g_unk009bc564 = g_unk00939ebc;

i32 g_unk009bc570 = g_unk00939ebc;

i32 g_unk009bc55c = g_unk00939ebc;

i32 g_unk009bc554 = g_unk00939ebc;

extern i32 dat_00ad2c68;

extern i32 g_unk00ad2c70;

extern i32 g_unklb1x00ad0fd4;

// from lb1 batman/status_unk.cpp
extern i32 g_unk009bc558;

extern i32 g_unk009bc568;

extern i32 g_unk009bc56c;

extern i32 g_unk009bc574;

IndexEntryView dat_lb1x0093c674[5] = {{"flock_batman", &g_unk009bc56c},
                                      {"climb_batman", &g_unk009bc568},
                                      {"pushobstacle_batman", &g_unk009bc558},
                                      {"penguin_bomb", &g_unk009bc574},
                                      {0}};

IndexEntryView g_unk0090f96c[6] = {{"flock_indy", &g_unk009bc560},    {"climb_indy", &g_unk009bc564}, {"pushobstacle_indy", &g_unk009bc570},
                                   {"minekart_indy", &g_unk009bc55c}, {"Bug_Swarm", &g_unk009bc554},  {0}};

// from lb1 batman/status_unk.cpp
void Status_LoadVec(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_lb1x00478190();
    }
    edSpline_RegisterSplineTypes(dat_lb1x0093c674);
    g_unk00ad2c74 = g_unk009bc568;
    dat_00ad2c68 = g_unk009bc56c;
    g_unk00ad2c70 = g_unk009bc558;
    g_unklb1x00ad0fd4 = g_unk009bc574;
}

extern i32 g_unk009bc564;

extern i32 g_unk009bc560;

extern i32 g_unk009bc570;

extern i32 g_unk009bc554;

extern i32 g_unk00ad2c78;

// from lb1 batman/status_unk.cpp
void FUN_0046d7a0(void) {
    edSpline_RegisterSplineTypes(g_unk0090f96c);
    g_unk00ad2c74 = g_unk009bc564;
    dat_00ad2c68 = g_unk009bc560;
    g_unk00ad2c70 = g_unk009bc570;
    g_unk00ad2c78 = g_unk009bc554;
}
