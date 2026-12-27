// gameapi/unk_0064e0e0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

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
        g_debrisInfo_a2372c[effect_index].disabled = 0;                                                                                    \
        return;                                                                                                                            \
    }

class ThingManager {
  public:
    ThingManager();

    virtual ~ThingManager() {
    }

    char pad[0x114];
};

class SfxThingManager : public ThingManager {
  public:
    SfxThingManager();
    virtual ~SfxThingManager();
};

extern SfxThingManager *g_sfxThingManager;

SfxThingManager::SfxThingManager() {
    g_sfxThingManager = this;
}

SfxThingManager::~SfxThingManager() {
    g_sfxThingManager = 0;
}

void Unk_0064e120(void) {
}

void Unk_0064e130(void) {
}

void SfxThingManager_Create(void) {
    g_sfxThingManager = new SfxThingManager();
}

void Unk_0064e2a0(void) {
}
