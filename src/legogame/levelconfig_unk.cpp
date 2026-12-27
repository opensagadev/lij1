// legogame/levelconfig_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/leveldata_unk.h"

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);

f32 NuFParGetFloat(NUFPAR *parser);
// GLOBAL: LEGOINDY 0x00acc8b0
extern LEVELDATA *levelconfig_ldata;

// FUNCTION: LEGOINDY 0x004abfc0
void LC_BL_max_tightropes(NUFPAR *parser) {
    levelconfig_ldata->max_tightropes = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004abfe0
void LC_BL_max_signals(NUFPAR *parser) {
    levelconfig_ldata->max_signals = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac000
void LC_BL_max_levers(NUFPAR *parser) {
    levelconfig_ldata->max_levers = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac020
void LC_BL_max_technos(NUFPAR *parser) {
    levelconfig_ldata->max_technos = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac040
void LC_BL_max_zipups(NUFPAR *parser) {
    levelconfig_ldata->max_zipups = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac060
void LC_BL_max_grapples(NUFPAR *parser) {
    levelconfig_ldata->max_grapples = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac080
void LC_BL_max_obstacles(NUFPAR *parser) {
    levelconfig_ldata->max_obstacles = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac0a0
void LC_BL_max_obstacle_objects(NUFPAR *parser) {
    levelconfig_ldata->max_obstacle_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac0d0
void LC_BL_maxdig(NUFPAR *parser) {
    levelconfig_ldata->maxdig = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac0f0
void LC_BL_maxdig_objects(NUFPAR *parser) {
    levelconfig_ldata->maxdig_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac110
void LC_BL_max_turrets(NUFPAR *parser) {
    levelconfig_ldata->max_turrets = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac130
void LC_BL_max_buildits(NUFPAR *parser) {
    levelconfig_ldata->max_buildits = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac150
void LC_BL_max_buildit_objects(NUFPAR *parser) {
    levelconfig_ldata->max_buildit_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac180
void LC_BL_max_spinneranim_objs(NUFPAR *parser) {
    levelconfig_ldata->max_spinneranim_objs = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac1a0
void LC_BL_max_climb_objects(NUFPAR *parser) {
    levelconfig_ldata->max_climb_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac1c0
void LC_BL_max_shards(NUFPAR *parser) {
    levelconfig_ldata->max_shards = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac220
void LC_BL_max_minicuts(NUFPAR *parser) {
    levelconfig_ldata->max_minicuts = NuFParGetInt(parser);
}

// keyword "max_minicut_stages"
// FUNCTION: LEGOINDY 0x004ac240
void LC_BL_max_minicutParts(NUFPAR *parser) {
    levelconfig_ldata->max_minicutParts = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac380
void LC_BL_max_attractos(NUFPAR *parser) {
    levelconfig_ldata->max_attractos = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac3a0
void LC_BL_max_whippers(NUFPAR *parser) {
    levelconfig_ldata->max_whippers = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac3c0
void LC_BL_max_timers(NUFPAR *parser) {
    levelconfig_ldata->max_timers = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac3e0
void LC_BL_max_ledges(NUFPAR *parser) {
    levelconfig_ldata->max_ledges = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac400
void LC_BL_max_securitydoors(NUFPAR *parser) {
    levelconfig_ldata->max_securitydoors = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac420
void LC_BL_max_tubes(NUFPAR *parser) {
    levelconfig_ldata->max_tubes = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac440
void LC_BL_max_pickups(NUFPAR *parser) {
    levelconfig_ldata->max_pickups = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac470
void LC_BL_max_gameantinodes(NUFPAR *parser) {
    levelconfig_ldata->max_gameantinodes = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac4a0
void LC_BL_max_gizpanels(NUFPAR *parser) {
    levelconfig_ldata->max_gizpanels = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac4c0
void LC_BL_max_force(NUFPAR *parser) {
    levelconfig_ldata->max_force = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac4e0
void LC_BL_max_force_objects(NUFPAR *parser) {
    levelconfig_ldata->max_force_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac510
void LC_BL_max_bombgen_objects(NUFPAR *parser) {
    levelconfig_ldata->max_bombgen_objects = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac540
void LC_BL_max_bombgens(NUFPAR *parser) {
    levelconfig_ldata->max_bombgens = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac560
void LC_BL_max_gizspecials(NUFPAR *parser) {
    levelconfig_ldata->max_gizspecials = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac580
void LC_BL_max_doors(NUFPAR *parser) {
    levelconfig_ldata->max_doors = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac5a0
void LC_BL_max_teleports(NUFPAR *parser) {
    levelconfig_ldata->max_teleports = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac5c0
void LC_BL_max_puzzles(NUFPAR *parser) {
    levelconfig_ldata->max_puzzles = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac5e0
void LC_BL_max_gizrandoms(NUFPAR *parser) {
    levelconfig_ldata->max_gizrandoms = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac600
void LC_BL_max_torpmachines(NUFPAR *parser) {
    levelconfig_ldata->max_torpmachines = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac620
void LC_BL_max_plugs(NUFPAR *parser) {
    levelconfig_ldata->max_plugs = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac640
void LC_BL_max_railcreatures(NUFPAR *parser) {
    levelconfig_ldata->max_railcreatures = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac660
void LC_BL_max_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_flocks = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac680
void LC_BL_max_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_flock_creatures = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac6b0
void LC_BL_max_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_flock_antinodes = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac6d0
void LC_BL_max_dynamic_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flocks = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac6f0
void LC_BL_max_dynamic_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_creatures = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac720
void LC_BL_max_dynamic_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

// keyword "windspeed"
// FUNCTION: LEGOINDY 0x004ac760
void LC_BL_wind_speed(NUFPAR *parser) {
    levelconfig_ldata->wind_speed = NuFParGetFloat(parser);
}

// keyword "windsize"
// FUNCTION: LEGOINDY 0x004ac780
void LC_BL_wind_size(NUFPAR *parser) {
    levelconfig_ldata->wind_size = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x004ac1e0
void LC_BL_max_spinners(NUFPAR *parser) {
    levelconfig_ldata->max_spinners = NuFParGetInt(parser);
    if (levelconfig_ldata->max_spinners > 0x20) {
        levelconfig_ldata->max_spinners = 0x20;
    }
}

// FUNCTION: LEGOINDY 0x004ac300
void LC_BL_max_pushblocks(NUFPAR *parser) {
    levelconfig_ldata->max_pushblocks = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblocks > 16) {
        levelconfig_ldata->max_pushblocks = 16;
    }
}

// FUNCTION: LEGOINDY 0x004ac340
void LC_BL_max_pushblock_endpos(NUFPAR *parser) {
    levelconfig_ldata->max_pushblock_endpos = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblock_endpos > 0x40) {
        levelconfig_ldata->max_pushblock_endpos = 0x40;
    }
}

// Shares the field with max_dynamic_flock_antinodes in the shipped code.
// FUNCTION: LEGOINDY 0x004ac740
void LC_BL_flock_extras(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x004ac260
void LC_BL_max_gizmoblowuptypes(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowuptypes = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowuptypes > 0xff) {
        levelconfig_ldata->max_gizmoblowuptypes = 0xff;
    }
}

// FUNCTION: LEGOINDY 0x004ac2b0
void LC_BL_max_gizmoblowups(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowups = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowups > 0x200) {
        levelconfig_ldata->max_gizmoblowups = 0x200;
    }
}

extern i32 g_a90cb8;

i32 NuStrCpy(char *dst, const char *src);

void NuStrCat(char *str, const char *ext);

extern i32 Text_Language;

char *Text_GetLanguagePath(i32 language);

// from lb1 legogame/credits_unk.cpp
// FUNCTION: LEGOINDY 0x004ac8e0
static void DemoLevelPath(char *dst) {
    i32 flag = 0;
    if (g_a90cb8 == flag) {
        flag = 1;
    }
    NuStrCpy(dst, "demo_");
    if (flag) {
        if (Text_Language == 5) {
            NuStrCat(dst, "usfrench");
        } else if (Text_Language == 6) {
            NuStrCat(dst, "usspanish");
        } else {
            NuStrCat(dst, "us");
        }
    } else {
        NuStrCat(dst, Text_GetLanguagePath(Text_Language));
    }
}

void Unk_InlineUser_004ac8e0(char *dst) {
    DemoLevelPath(dst);
}
