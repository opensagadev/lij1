// legogame/transform.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

GAMEOBJECT *Transform_TargettedByObj(void *target) {
    GAMEOBJECT *object = Obj;
    i32 count = HIGHGAMEOBJECT;
    i32 index;
    for (index = 0; index < count; ++index, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) && (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) && object->dead == 0 &&
            (object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_TRANSFORMATRON) != 0 &&
            object->player.glow_alpha > 0.0f && object->player.glow_radius > 0.0f && object->player.glow_object == target) {
            return object;
        }
    }
    return NULL;
}

class DynamicMaterialManager {
  public:
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    // GLOBAL: LEGOBATMAN 0x00ad2af8
    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[0x20]; // 0x000
    u32 b[0x40];         // 0x080
    u32 c[0x40];         // 0x180
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};
struct IDVEC2_s;
struct IDMTL_s;

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}
extern struct numtx_s vumtx_identity;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void EdTranslationMatrix(f32 *m, nuvec_s *position) {
    NuVec4Set(m, 1.0f, 0.0f, 0.0f, 0.0f);
    NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
    NuVec4Set(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
    f32 y = position->y;
    f32 z = position->z;
    m[12] = position->x;
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}

// Vtable 0x0085d75c.
class InteractiveDisplay {
  public:
    InteractiveDisplay();

    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18
    virtual f32 GetTextScaleMultiplier() const;                              // 19
    virtual void UpdateGameCamera(nuvec_s &pos, nuvec_s &target);            // 20
    virtual i32 IsCameraTransitioning() const;                               // 21

    // The colour scaled by the material's; a dynamic material's only with force.
    static u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 force) {
        i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
        if (mtl != 0 && (!dyn || force != 0)) {
            r = (u8)(i32)(mtl->diffuse_r * (f32)r);
            g = (u8)(i32)(mtl->diffuse_g * (f32)g);
            b = (u8)(i32)(mtl->diffuse_b * (f32)b);
        }
        return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
    }

    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl, f32 depth) const;
    i32 Unk005c3ed0(WORLDINFO_s *world);
    void UpdateWhiteNoise(f32 dt);
    void RenderWhiteNoise(f32 alpha) const;
    void UpdateInGameSurfaceData();
    void UpdateBackgroundAlpha(f32 dt);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame, f32 alpha, f32 alpha2, i32 u0, i32 u1);
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl, u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
    void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
    void Unk005c3f20(const VuVec &v);
    static const char *Unk005c3f50();
    char *Unk005c3f60();
    IDMTL_s *Unk005c3f70() const;
    char *Unk005c3f80();
    u8 Unk005c3f90() const;
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
    void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 flag) const;
    void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *colour, numtl_s *mtl, f32 depth) const;
    void Unk005c3fd0(void *a, void *b);
    void Unk005c40b0(f32 *out, f32 *in) const;
    void Unk005c4310(f32 *out, f32 x, f32 y, f32 z) const;
    void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) const;
    void Unk005c45a0(f32 x, f32 y, f32 z) const;
    void FUN_00512eb0(f32 level, numtl_s *mtl); // levels_unk.cpp
    char *Unk004f7000();
    i32 Unk004f6d40() const;

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x009cf56c
    static i32 m_bForceAllVisible;

    // The 16-aligned members make VC8 start the fields at 0x10.
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    nuhspecial_s screen;        // 0x090
    f32 f9c;                    // 0x09c, length of vc0
    f32 fa0;                    // 0x0a0, length of v0d0
    u8 pad0a4[0xb0 - 0xa4];
    VuVec vb0;  // 0x0b0
    VuVec vc0;  // 0x0c0
    VuVec v0d0; // 0x0d0
    VuVec ve0;  // 0x0e0, vc0 x v0d0
    VuVec vf0;  // 0x0f0
    VuVec v100; // 0x100
    VuVec v110; // 0x110, camera - vb0
    VuMtx m120; // 0x120
    VuMtx m160; // 0x160
    f32 f1a0;   // 0x1a0, length of v1d0
    u8 pad1a4[0x1b0 - 0x1a4];
    VuVec v1b0;                 // 0x1b0
    VuVec v1c0;                 // 0x1c0
    VuVec v1d0;                 // 0x1d0
    VuVec v1e0;                 // 0x1e0, v1c0 x v1d0
    VuVec v1f0;                 // 0x1f0
    VuVec v200;                 // 0x200
    VuVec v210;                 // 0x210
    f32 f220;                   // 0x220
    i32 i224;                   // 0x224
    i32 i228;                   // 0x228
    f32 depth;                  // 0x22c
    i32 reverse_direction;      // 0x230
    f32 f234;                   // 0x234
    f32 f238;                   // 0x238, strobe phase
    char background_name[0x40]; // 0x23c
    char overlay_name[0x40];    // 0x27c
    IDMTL_s *background_mtl;    // 0x2bc
    IDMTL_s *overlay_mtl;       // 0x2c0
    IDMTL_s *interlace_mtl;     // 0x2c4
    IDMTL_s *strobe_mtl;        // 0x2c8
    IDMTL_s *white_noise_mtl;   // 0x2cc
    u16 noise[50];              // 0x2d0
    f32 f334;                   // 0x334
    f32 transition;             // 0x338
    i32 i33c;                   // 0x33c
};

// vtable 0x0085d8f4: Mac inline order IsVillainMode, IsInteractiveMode,
// GetClassNameA, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, (GetHighlightedMenuItemId), RenderWhenPaused,
// IsCameraTransitioning.
// Seven of these from 0x390; one plus six is what the ctor's code needs.
struct ShopSlot_004f7210 {
    i32 a;
    u8 pad04[0x20 - 4];
    i32 b;
    u8 pad24[4];

    ShopSlot_004f7210() {
        a = 0;
        b = 0;
    }
};

class ShopComputer : public InteractiveDisplay {
  public:
    ShopComputer();
    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    virtual void InitializeLevel(WORLDINFO_s *world);
    virtual void ActivateLevel(WORLDINFO_s *world);
    virtual void DumpLevel(WORLDINFO_s *world);
    virtual void LoadSettings(char *name);
    virtual const char *GetClassNameA() const;
    virtual i32 GetUsesWhiteNoise() const;
    virtual i32 GetUsesInterlacePattern() const;
    virtual i32 GetUsesOverlayTexture() const;
    virtual i32 RenderWhenPaused() const;
    virtual i32 IsInteractiveMode() const;
    virtual i32 IsCameraTransitioning() const;
    virtual void Update(f32 dt);
    virtual void Render();
    virtual i32 IsVillainMode() const; // 22

    i32 villain_mode; // 0x340
    u8 pad344[0x390 - 0x344];
    ShopSlot_004f7210 s0;
    ShopSlot_004f7210 slot[6];
};

// from lb1 legogame/unk_004f6ca0.cpp
i32 ShopComputer::IsCameraTransitioning() const {
    return 0;
}

extern i32 g_unk009ce990;
void StreetsChase_Reset(WORLDINFO_s *world);

// from lb1 legogame/unk_005026c0.cpp
void Unk_005065c0(void) {
}

// from lb1 legogame/unk_00501900.cpp
void Unk_005065f0(void) {
}

struct Unk50c100World {
    u8 gap0[0x140 - 0x0];
    void *scene;
    u8 gap144[0x2ad8 - 0x144];
    void *gizmo_sys;
    u8 pad2adc[0x2bc4 - 0x2adc];
    void *ai_sys;
    u8 pad2bc8[0x4780 - 0x2bc8];
    void *obstacle_sys;
};

struct Unk0050db90Inner {
    char pad0[0xc];
    char *p0c;
};

struct Unk0050db90Mid {
    char pad0[8];
    Unk0050db90Inner *p08;
    Unk0050db90Inner *p0c;
};

struct Unk0050db90Obj {
    char pad0[0x50];
    Unk0050db90Mid *p50;
};

struct GameObject_s {
    u8 pad0[0x15b0 - 0x0];
};

extern GameObject_s *g_unk009c9fd0[];
struct AISYS_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

struct Unk0050ec00Rot {
    i32 v[7];
};

struct AILOCATOR_s {
    char name[0x10];       // 0x00
    nuvec_s pos;           // 0x10
    u8 pad1c[0x20 - 0x1c]; // 0x1c
    Unk0050ec00Rot unk20;  // 0x20
};

extern AILOCATOR_s *g_unk009ced78;
extern AILOCATOR_s *g_unk009ced7c;
extern AILOCATOR_s *g_unk009ced80;
extern AILOCATOR_s *g_unk009cedd4;
extern AILOCATOR_s *g_unk009cedd8;
extern AILOCATOR_s *g_unk009ceddc;
extern AILOCATOR_s *g_unk009cefa4;
extern AILOCATOR_s *g_unk009cefa8;
extern AILOCATOR_s *g_unk009cefac;
extern AILOCATOR_s *g_unk009cef7c;
extern AILOCATOR_s *g_unk009cef80;
extern AILOCATOR_s *g_unk009cef84;
extern AILOCATOR_s *g_unk009cef90;
extern AILOCATOR_s *g_unk009cef94;
extern AILOCATOR_s *g_unk009cef98;

struct Unk0050db90Tgt {
    char pad0[0x28];
    f32 f28;
};

extern Unk0050db90Tgt *g_unk009ced84;

struct GIZAIMESSAGE_s {
    NULISTLNK links;     // 0x00
    char name[0x20];     // 0x08
    f32 value;           // 0x28
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 field_0x35;
    u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};
typedef struct GIZAIMESSAGESYS_s GIZAIMESSAGESYS;
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name, GIZAIMESSAGE_s *out);
extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern Unk0050db90Tgt *g_unk009cede0;
extern Unk0050db90Tgt *g_unk009cefb0;
extern Unk0050db90Tgt *g_unk009cef88;
extern Unk0050db90Tgt *g_unk009cef9c;

// from lb1 legogame/unk_0050bda0.cpp
void Unk_005093f0(void) {
}
