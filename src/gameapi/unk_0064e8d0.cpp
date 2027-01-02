// gameapi/unk_0064e8d0.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    u8 pad10c[0x140 - 0x10c];
    struct nugscn_s *scn140; // 0x140
    u8 pad144[0x2ac4 - 0x144];
    void *rtl_set; // 0x2ac4
    unsigned char p9c45e4[0x52fc - 0x2af8];
    struct PUZZLE_s *puzzle; // 0x52cc
} WORLDINFO;

extern "C" i32 NuFileExists(char *name);

extern "C" void SpecialSfxLoad(char *path, WORLDINFO *world);

struct SpVec3 {
    f32 x, y, z;
};

struct SpPart {
    SpVec3 position;
    f32 start;
    SpVec3 momentum;
    f32 inv;
};

struct SpChunk {
    char hdr[0x20];
    SpPart p[32];
};
struct SpKey;
struct SpEff;

struct SpKey {
    char pad0[0x80];
    NUMTX emitter;
    char padc0[0x100 - 0xc0];
    SpChunk *chunks[32];
    char pad180[6];
    i16 count;
    char pad188[2];
    i16 cursor;
    char pad18c[0x19c - 0x18c];
    SpVec3 epos;
    SpVec3 mom;
    char pad1b4[0x1c4 - 0x1b4];
    void (*adjuster)(SpKey *, SpEff *, SpPart *);
    char pad1c8[0x324 - 0x1c8];
    f32 epoch;
};

struct SpEff {
    char pad0[0x2e];
    u8 particle_type;
    char pad2f[0x48 - 0x2f];
    f32 mbase, mrx, rsx, rsy;
    f32 ex, ey, ez;
    char pad64[0xa4 - 0x64];
    f32 lifetime;
    char pada8[0x2a8 - 0xa8];
    i32 native_data;
    char pad2ac[0x410 - 0x2ac];
    i8 trail_count;
    char pad411[3];
    f32 trail_time;
};

#define MAX(a, b) ((a) > (b) ? (a) : (b))
struct DebScale;

typedef struct DebScale {
    i32 base_effect_index;   // 0x0
    i32 scaled_effect_index; // 0x4
    f32 scale;               // 0x8
} DebScale;

#define DEB5_RETURN()                                                                                                                      \
    {                                                                                                                                      \
        effecttypes[effect_index].disabled = 0;                                                                                            \
        return;                                                                                                                            \
    }

class ThingManager {
  public:
    ThingManager();

    virtual ~ThingManager() {
    }

    char pad[0x114];
};

class GameThingManager : public ThingManager {
  public:
    GameThingManager();
    virtual ~GameThingManager();
};

extern GameThingManager *g_sfxThingManager;

inline GameThingManager::GameThingManager() {
    g_sfxThingManager = this;
}

inline GameThingManager::~GameThingManager() {
    g_sfxThingManager = 0;
}

void LoadSpecialSfxFile(WORLDINFO *world) {
    char path[256];
    sprintf(path, "%s.sfx", world->config_file);
    if (NuFileExists(path)) {
        SpecialSfxLoad(path, world);
    }
}

// from lb1 gameapi/unk_00674bd0.cpp
extern "C" void MoviesListNoOp(void) {
}
