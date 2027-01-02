// gameapi/unk_0064e0e0.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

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

class BaseThing;
struct ThingRemoveData;
struct ThingResetData;
struct ThingLevelData;
struct ThingProcessData;
struct ThingRenderData;

class ThingManager {
  public:
    ThingManager();

    virtual ~ThingManager() {
    }

    virtual BaseThing *AddThing(BaseThing *thing);
    virtual BaseThing *AddThingAfterThis(BaseThing *thing);
    virtual void RemoveTemporaryThings();
    virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
    virtual void ResetThings(ThingResetData *data);
    virtual void EnterLevelThings(ThingLevelData *data);
    virtual void ExitLevelThings(ThingLevelData *data);
    virtual void ProcessThings(ThingProcessData *data);
    virtual void RenderThings(ThingRenderData *data);
    virtual void DisplayThings(ThingRenderData *data);
    virtual void EffectsThings(ThingRenderData *data);

    char pad[0x114];
};

class GameThingManager : public ThingManager {
  public:
    GameThingManager();
    virtual ~GameThingManager();
};

extern GameThingManager *g_sfxThingManager;

GameThingManager::GameThingManager() {
    g_sfxThingManager = this;
}

GameThingManager::~GameThingManager() {
    g_sfxThingManager = 0;
}

void Unk_0064e120(void) {
}

void Unk_0064e130(void) {
}

void SfxThingManager_Create(void) {
    g_sfxThingManager = new GameThingManager();
}

struct IdListInit {
    u8 pad0[0x104 - 0x0];
    unsigned int pos;
    u8 pad108[0x47ac - 0x108];
    int f47ac;
    char *buf47b0;
    int f47b4;
    char *buf47b8;
};

static void VuVecSet_0064e1f0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0064e1f0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0064e1f0(v, x, y, z, w);
}

// from lb1 gameapi/unk_00674d10.cpp
int Unk_InitIdList(IdListInit *o) {
    if (o == 0) {
        return 0;
    }
    o->pos = (o->pos + 3) & ~3;
    o->buf47b0 = (char *)o->pos;
    o->pos += 0xf00;
    o->f47ac = 0;
    memset(o->buf47b0, 0, 0xf00);
    o->pos = (o->pos + 0xf) & ~0xf;
    o->buf47b8 = (char *)o->pos;
    o->pos = (o->pos + 0xc03) & ~3;
    o->f47b4 = 0;
    memset(o->buf47b8, 0, 0xc00);
    return 1;
}

void Unk_0064e2a0(void) {
}
