// gameapi/unk_0064e0e0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
    unsigned char pad0[0x80];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    unsigned char pad10c[0x140 - 0x10c];
    struct nugscn_s *scn140; // 0x140
    unsigned char pad144[0x2af4 - 0x144];
    void *rtl_set; // 0x2af4
    unsigned char p9c45e4[0x52fc - 0x2af8];
    struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

i32 NuFileExists(char *name);

void SpecialSfxLoad(char *path, WORLDINFO *world);

struct SfxMtxEntry {
    char pad0[0x40];
    f32 mtx[16];
    char pad80[0xc0 - 0x80];
    f32 mtx2[16];
    char pad100[0x182 - 0x100];
    u16 f182;
    char pad184[0x2f9 - 0x184];
    u8 f2f9;
    char pad2fa[0x300 - 0x2fa];
    f32 f300;
    char pad304[0x330 - 0x304];
};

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

// Local view of the debris materials (NUMTL).
struct CopyMtl {
    u8 pad0[0x40];

    union {
        u32 attr;

        struct {
            u32 alpha_mode : 4;
            u32 filter_mode : 2;
            u32 attrib6 : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2;
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 1;
            u32 alpha_test : 3;
            u32 attrib23 : 9;
        };
    };

    union {
        u32 flags;

        struct {
            u32 alpha_fail : 2;
            u32 flags2 : 30;
        };
    };

    u8 pad48[0x54 - 0x48];
    f32 dx, dy, dz;      // 0x54
    f32 transform_scale; // 0x60
    u8 pad64[0x70 - 0x64];
    f32 opacity; // 0x70
    i16 tex;     // 0x74
    u16 prio;    // 0x76
    u8 pad78[0x99 - 0x78];
    u8 material_kind; // 0x99
    u8 pad9a[0x1f0 - 0x9a];
    u32 vertex_format; // 0x1f0
};

struct DebCollEntry {
    i32 key_index;
    i32 flags;
};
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

struct DebrisTabEntry {
    char pad0[0x2e];
    i8 particle_type;
};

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

// GLOBAL: LEGOINDY 0x00ad4a74
extern SfxThingManager *g_sfxThingManager;

// FUNCTION: LEGOINDY 0x0064e0e0
SfxThingManager::SfxThingManager() {
    g_sfxThingManager = this;
}

// FUNCTION: LEGOINDY 0x0064e100
SfxThingManager::~SfxThingManager() {
    g_sfxThingManager = 0;
}

// FUNCTION: LEGOINDY 0x0064e120
void Unk_0064e120(void) {
}

// FUNCTION: LEGOINDY 0x0064e130
void Unk_0064e130(void) {
}

// FUNCTION: LEGOINDY 0x0064e140
void SfxThingManager_Create(void) {
    g_sfxThingManager = new SfxThingManager();
}

// SYNTHETIC: LEGOINDY 0x0064e1c0 SfxThingManager::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0064e2a0
void Unk_0064e2a0(void) {
}

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unklb1x_675_ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

// FUNCTION: LEGOINDY 0x0064e8d0
void LoadSpecialSfxFile(WORLDINFO *world) {
    char path[256];
    sprintf(path, "%s.sfx", world->config_file);
    if (NuFileExists(path)) {
        SpecialSfxLoad(path, world);
    }
}

typedef struct CHARPIVOT_s {
    i16 action;       // 0x00
    i16 locator;      // 0x02
    f32 start_frame;  // 0x04
    f32 end_frame;    // 0x08
    i16 character_id; // 0x0c
    u16 pad;
} CHARPIVOT;

struct Unk6757a0Ctx {
    char pad0[0xa8];
    f32 fa8;
    char padac[4];
    f32 fb0;
    char padb4[0x13c - 0xb4];
    u32 flags;
    char pad140[0x20c - 0x140];
    signed char loc0;
    signed char loc1;
    char pad20e[0x230 - 0x20e];
    u8 state;
};

struct Unk6757a0Data {
    char pad0[0x24];
    Unk6757a0Ctx *ctx;
};

class InteractiveDisplay {
  public:
    virtual void InitializePerm(char *name, variptr_u *buffer,
                                variptr_u *buffer_end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);   // 1
    virtual void ActivateLevel(WORLDINFO_s *world);     // 2
    virtual void DumpLevel(WORLDINFO_s *world);         // 3
    virtual i32 GetDoesLevelLoadRender() const;         // 4
    virtual const char *GetClassNameA() const;          // 5
    virtual i32 GetUsesStrobePattern() const;           // 6
    virtual i32 GetUsesWhiteNoise() const;              // 7
    virtual i32 GetUsesInterlacePattern() const;        // 8
    virtual i32 GetUsesOverlayTexture() const;          // 9
    virtual void Update(f32 dt);                        // 10
    virtual void Render();                              // 11
    virtual i32 ShouldUpdate() const;                   // 12
    virtual i32 IsVisible() const;                      // 13
    virtual i32 RenderWhenPaused() const;               // 14
    virtual i32 IsCameraTarget() const;                 // 15
    virtual i32 IsInteractiveMode() const;              // 16

    u8 pad4[0x10 - 4];
    char level_name[0x224 - 0x10]; // 0x10
    u8 pad224[0x340 - 0x224];
    i32 i340; // 0x340
    u8 pad344[4];
    i32 i348; // 0x348
    f32 f34c; // 0x34c
    f32 f350; // 0x350
    u8 pad354[0x8b0 - 0x354];
    i32 i8b0; // 0x8b0
    u8 pad8b4[0x8bc - 0x8b4];
    f32 f8bc; // 0x8bc
    f32 f8c0; // 0x8c0
    u8 pad8c4[0x8f4 - 0x8c4];
    f32 f8f4; // 0x8f4
    u8 pad8f8[0x930 - 0x8f8];
    f32 f930; // 0x930
    f32 f934; // 0x934
    f32 f938; // 0x938
    u8 pad93c[0x958 - 0x93c];
};

class WorldMapBase : public InteractiveDisplay {
  public:
    virtual f32 Slot17();                     // 17
    virtual void InitializeItems(char *name); // 18
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    // 22: name of the i-th pointer special
    virtual char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
    void InitializeLevel(WORLDINFO_s *world);
    void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);

    nugscn_s *pointer_scene; // 0x958
    void *pointer_mtls[3];   // 0x95c
    void *p968[3];           // 0x968
    void *material;          // 0x974
};

class DynamicMaterialManager {
  public:
    void *GetMaterial(char const *a, char const *b, int c);
};
