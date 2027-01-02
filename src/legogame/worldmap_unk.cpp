// legogame/worldmap_unk.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
struct WORLDINFO_s;
struct nugscn_s;

// Raw view of numtl_s: only the field WorldMap resets.
struct WMMTL_s {
    u8 pad00[0x74];
    u16 u74; // 0x74
};
struct numtl_s;

// Mac: class VuVec (16-byte aligned).
struct __declspec(align(16)) VuVec {
    f32 x, y, z, w;

    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }

    VuVec(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {
    }

    VuVec &operator=(const VuVec &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }

    VuVec &operator+=(const VuVec &v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    VuVec operator-(const VuVec &v) const {
        return VuVec(x - v.x, y - v.y, z - v.z);
    }

    VuVec operator+(const VuVec &v) const {
        return VuVec(x + v.x, y + v.y, z + v.z);
    }

    VuVec operator*(f32 s) const {
        return VuVec(x * s, y * s, z * s);
    }

    VuVec &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    f32 Length() const {
        return NuFsqrt(x * x + y * y + z * z);
    }

    VuVec DividedBy(f32 s) const;
    VuVec &operator-=(const VuVec &v);
    void Abs();
    void Transform(f32 *m);
};

struct WMLOCATION_s {
    VuVec pos; // 0x00
    u8 pad10[0x20 - 0x10];
    void *area; // 0x20
    u8 pad24[0x30 - 0x24];
    i32 open;     // 0x30
    i32 complete; // 0x34
    u8 pad38[0x50 - 0x38];
};

// 0x14 bytes each; only the location pointer is evidenced.
struct WMBEACON_s {
    WMLOCATION_s *location; // 0x00
    f32 f4;                 // 0x04, ring position
    f32 f8;                 // 0x08
    f32 fc;                 // 0x0c
    i32 i10;                // 0x10
};

// Raw views for UpdatePlayerCharacterIcons.
struct WMCHARMODEL_s {
    u8 pad00[0xc];
    char *file; // 0x0c
    u8 pad10[0x16 - 0x10];
    i16 icon; // 0x16
};

struct WMPLAYER_s {
    u8 pad00[0x54];
    WMCHARMODEL_s *p54; // 0x54
};

struct WMCDATA_s {
    u8 pad00[0x16];
    i16 icon; // 0x16
    u8 pad18[0x48 - 0x18];
};

struct numtl_s;

#include "legogame/worldmapbase.h"
#include "legogame/worldmaptunables.h"

// The vector constants of nuvuvec.h, with this file's VuVec.
static const VuVec VuVec_X(1.0f, 0.0f, 0.0f, 1.0f);
static const VuVec VuVec_Y(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Z(0.0f, 0.0f, 1.0f, 1.0f);
static const VuVec VuVec_Up(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Down(0.0f, -1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Zero(0.0f, 0.0f, 0.0f, 1.0f);
static NUMTX VuMtx_Identity = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};

struct numtl_s;

class DynamicMaterialManager {
  public:
    void *GetMaterial(char const *a, char const *b, int c);
    static i32 IsDynamicMaterial(numtl_s *mtl);
};

class HiresTextureManager {
  public:
    i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

    static HiresTextureManager m_oSingleton;
};
struct numtl_s;
union variptr_u;

class InteractiveDisplay {
  public:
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

    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
};
struct WMSquareMtl;
struct VuVec;

class WorldMap : public InteractiveDisplay {
  public:
    virtual f32 Slot17(); // 17, called by RenderFadeLayer for the quad width
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual f32 Slot24(); // 24, radius of the ring around the pointer
    char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
    void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    void InitializeLevel(WORLDINFO_s *world);
    void ActivateLevel(WORLDINFO_s *world);
    void Update(f32 dt);
    void DumpLevel(WORLDINFO_s *world);
    void RenderLocations();
    void RenderFadeLayer();
    void RenderSelectedLocationInfo();
    void RenderPointer();
    void Render();
    void UpdateOverallMode();
    i32 IsBeaconVisible(int index) const;
    void ToggleInteractive(int on, int instant); // WorldMapBase
    WMLOCATION_s *GetLocation(const void *area);

    f32 GetPointerRadius() const {
        return pointer_radius;
    }

    const VuVec &GetPointerPos() const {
        return pointer_pos;
    }

    void FUN_lb1x005c40b0(void *out, WMLOCATION_s *loc);
    void RenderRectangle(VuVec *pos, f32 w, f32 h, u32 *color, WMSquareMtl *mtl, f32 depth);
    void RenderTrueHeroInfo(f32 dt);
    void FUN_lb1x005c5070(void *c, f32 r, f32 w, i32 segs, WMMTL_s *mtl, u32 colour);
    void RenderSolidCircle(void *v, f32 r, i32 segs, WMMTL_s *mtl, u32 colour);
    void FUN_lb1x005c5660(void *v, i32 a, i32 b, f32 w, f32 one, WMMTL_s *mtl, u32 colour, i32 z0, i32 z1, i32 z2, i32 z3);
    void FUN_lb1x0067abf0(f32 a, f32 b);
    void FUN_lb1x005c7400(const VuVec &a, const VuVec &b, f32 w, u32 colour, WMMTL_s *mtl, i32 z, const VuVec &dir);
    void FUN_lb1x004016a9(const VuVec &v, i32 n, f32 s);
    void FUN_lb1x004019d8(const VuVec &v, i32 a, i32 b, f32 s);
    void FUN_lb1x004027f7(const VuVec &v, i32 flag, f32 s);
    i32 RenderText(char *text, void *v, f32 s, i32 a, u8 b, u8 c, u8 d, u8 e, i32 f, i32 g);
    void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, WMMTL_s *mtl, f32 depth);
    u32 FUN_lb1x00401776(u8 a);
    u32 FUN_lb1x004028bf(u8 a);

    u8 pad004[0x10 - 4];
    char level_name[0x40]; // 0x010, WorldMapBase
    u8 pad050[0x22c - 0x50];
    f32 depth; // 0x22c, InteractiveDisplay render depth
    u8 pad230[0x2cc - 0x230];
    WMSquareMtl *mtl2cc; // 0x2cc
    u8 pad2d0[0x338 - 0x2d0];
    f32 f338; // 0x338
    u8 pad33c[0x344 - 0x33c];
    i32 episode_id; // 0x344, WorldMapBase
    i32 mode;       // 0x348, WorldMapBase
    u8 pad34c[0x360 - 0x34c];
    i32 current_location; // 0x360, WorldMapBase
    u8 pad364[0x370 - 0x364];
    WMLOCATION_s locations[0x10]; // 0x370, 0x50 each (count unproven)
    i32 location_count;           // 0x870
    u8 pad874[0x888 - 0x874];
    f32 pointer_radius; // 0x888
    u8 pad88c[0x930 - 0x88c];
    VuVec pointer_pos; // 0x930
    u8 pad940[0x954 - 0x940];
    void *area954;      // 0x954
    nugscn_s *scene958; // 0x958
    u8 pad95c[0x968 - 0x95c];
    i32 tick968[3];  // 0x968
    WMMTL_s *mtl974; // 0x974
    u8 pad978[0x980 - 0x978];
    WMBEACON_s *beacons;  // 0x980
    f32 f984;             // 0x984
    f32 f988;             // 0x988
    f32 location_depth;   // 0x98c
    i32 i990;             // 0x990
    WMMTL_s *mtl994;      // 0x994, circle_a
    WMMTL_s *mtl998;      // 0x998
    WMMTL_s *mtl99c;      // 0x99c
    WMMTL_s *mtl9a0;      // 0x9a0
    WMMTL_s *mtl9a4;      // 0x9a4
    f32 f9a8;             // 0x9a8
    f32 f9ac;             // 0x9ac
    WMLOCATION_s *loc9b0; // 0x9b0
    i32 i9b4;             // 0x9b4
    f32 f9b8;             // 0x9b8
    char *obj9bc;         // 0x9bc
    nugscn_s *scene;      // 0x9c0
    void *icons[8];       // 0x9c4
};

struct Unk0064f750Vec4 {
    f32 x, y, z, w;

    Unk0064f750Vec4 &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Unk0064f750Vec4 &operator/=(f32 s);
};

Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}

VuVec VuVec::DividedBy(f32 s) const {
    VuVec r;
    f32 inv = 1.0f / s;
    r.x = x * inv;
    r.y = y * inv;
    r.z = z * inv;
    return r;
}

struct Mtx0064f7c0 {
    f32 m[16];
    Mtx0064f7c0 *FUN_0064f7c0(f32 *src);
};

// from lb1 gameapi/unk_00671b30.cpp
Mtx0064f7c0 *Mtx0064f7c0::FUN_0064f7c0(f32 *src) {
    NuMtxCopyInline(m, src);
    return this;
}

void VuVec::Transform(f32 *m) {
    NuVecMtxTransformInline(&x, &x, m);
}

VuVec &VuVec::operator-=(const VuVec &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline VuVec operator*(const VuVec &a, f32 s) {
    VuVec r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline VuVec operator*(f32 s, const VuVec &v) {
    VuVec r;
    r.x = s * v.x;
    r.y = s * v.y;
    r.z = s * v.z;
    return r;
}

struct ThisRet_lb1x00518560 {
    ThisRet_lb1x00518560 *Self();
};

struct Field20_lb1x00518530 {
    char pad0[0x20];
    int field20;
    bool Has20();
};

struct Depth_lb1x00518500 {
    char pad0[0x22c];
    f32 depth;
    void StepDepth();
};

struct Unk_lb1x005184f0_s {
    u8 unk_00[0x2cc];
    i32 value; // 0x2cc
    i32 Get();
};

struct Unk_lb1x00518520_s {
    u8 unk_00[0x338];
    f32 value; // 0x338
    void Clear();
};

struct Unk_lb1x00518540_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

struct Unk_lb1x00518550_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    i32 Get();
};

struct Field870_lb1x005185b0 {
    char pad0[0x870];
    int field870;
    int Get870();
};

struct Unk_lb1x00518570_s {
    u8 unk_00[0x20];
    i32 value; // 0x20
    i32 Get();
};

struct Unk_lb1x00518580_s {
    u8 unk_00[0x930];
    i32 value; // 0x930
    i32 *Get();
};

struct Unk_lb1x00518590_s {
    struct Item {
        u8 unk_00[0x50];
    };

    u8 unk_00[0x370];
    Item items[1]; // 0x370
    Item *Get(i32 index);
};

struct Color_lb1x00518630 {
    char pad0[0x890];
    f32 r;
    f32 g;
    f32 b;
    u32 Pack(u8 a);
};

struct Unk_lb1x005185c0_s {
    u8 unk_00[0x360];
    i32 value; // 0x360
    i32 Get();
};

static __forceinline u32 Unk_Pack(i32 r, i32 g, i32 b, i32 a) {
    return ((((a & 0xff) << 8 | (b & 0xff)) << 8 | (g & 0xff)) << 8) | (r & 0xff);
}

static void VuVecSet_0064f470(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0064f470(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0064f470(v, x, y, z, w);
}

f32 Unk_InlineUser_0064f490(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_0064f4b0(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_0064f550(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_0064f560(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

static void VuVecSet_0064f580(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

static void NuVec4AbsInline(f32 *out, const f32 *in) {
    out[0] = NuFabs(in[0]);
    out[1] = NuFabs(in[1]);
    out[2] = NuFabs(in[2]);
    out[3] = NuFabs(in[3]);
}

void VuVec::Abs() {
    NuVec4AbsInline(&x, &x);
}

void Unk_InlineUser_0064f580(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0064f580(v, x, y, z, w);
}

void Unk_InlineUser_0064f5a0(f32 *out, f32 *a, f32 *b) {
    NuVecAddInline(out, a, b);
}

void Unk_InlineUser_0064f5c0(f32 *out, f32 *a, f32 *b) {
    NuVecSubInline(out, a, b);
}

void Unk_InlineUser_0064f5e0(f32 *dst, f32 *src, f32 s) {
    NuVecScaleInline(dst, src, s);
}

void Unk_InlineUser_0064f600(f32 *out, f32 *v) {
    NuVec4NormInline(out, v);
}

f32 Unk_InlineUser_0064f620(f32 *v) {
    return NuVecMagInline(v);
}

void Unk_0064f7f0(void) {
}

extern "C" char **TTab;

char *WorldMapLocation::GetName() {
    if (area == NULL) {
        return NULL;
    }
    return TTab[area->name_id];
}

struct Unk_0064f920_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    i32 *Get();
};

i32 *Unk_0064f920_s::Get() {
    return &value;
}

struct Unk_0064f930_s {
    u8 unk_00[0x38];
    f32 value; // 0x38
    f32 Get();
};

f32 Unk_0064f930_s::Get() {
    return value;
}

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x00aca638
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

struct Unk_0064f940 {
    u8 pad0[0x38];
    f32 f38; // 0x38
    f32 f3c; // 0x3c
    f32 FUN_0064f940();
};

// from lb1 legogame/unk_00679840.cpp
f32 Unk_0064f940::FUN_0064f940() {
    return f3c * f38;
}

f32 WorldMapBase::GetMagnification() {
    return maps[map].magnification;
}

void Unk_InlineUser_0064f800(u32 c) {
    NuPrim2DAddCLR(c);
}

void Unk_InlineUser_0064f870(f32 u, f32 v) {
    NuPrim2DAddUVInline(u, v);
}

void Unk_InlineUser_0064f890(f32 x, f32 y, f32 z) {
    NuPrim2DAddXYZInline(x, y, z);
}

void Unk_InlineUser_0064f8d0(i32 cs) {
    NuPrimPushCoordSystemInline(cs);
}

void Unk_InlineUser_0064f8e0(void) {
    NuPrimPopCoordSystemInline();
}

u32 __stdcall Unk_0064f970(f32 r, f32 g, f32 b, u8 a) {
    return Unk_Pack((i32)(r * 255.0), (i32)(g * 255.0), (i32)(b * 255.0), a);
}

u32 WorldMapBase::GetFootstepsColour(u8 alpha) {
    WMCOLOUR_s c = maps[map].colour_footsteps;
    return ((((alpha & 0xff) << 8 | (((i32)(c.b * 255.0)) & 0xff)) << 8 | (((i32)(c.g * 255.0)) & 0xff)) << 8) |
           (((i32)(c.r * 255.0)) & 0xff);
}

u32 WorldMapBase::GetNextLocationColour(u8 alpha) {
    WMCOLOUR_s c = maps[map].colour_nextlocation;
    return ((((alpha & 0xff) << 8 | (((i32)(c.b * 255.0)) & 0xff)) << 8 | (((i32)(c.g * 255.0)) & 0xff)) << 8) |
           (((i32)(c.r * 255.0)) & 0xff);
}

u32 WorldMapBase::GetMainlineColour(u8 alpha) {
    WMCOLOUR_s c = maps[map].colour_mainline;
    return ((((alpha & 0xff) << 8 | (((i32)(c.b * 255.0)) & 0xff)) << 8 | (((i32)(c.g * 255.0)) & 0xff)) << 8) |
           (((i32)(c.r * 255.0)) & 0xff);
}

struct Unklb1x00514b50 {
    char pad0[0x398];
    f32 v;
    u8 ScaledByte();
};

// from lb1 batman/unk_00514310.cpp
u8 Unklb1x00514b50::ScaledByte() {
    f32 dummy = 0.0f;
    return (u8)(v * 128.0f);
}

struct Depth_0064fb80 {
    char pad0[0x6dc];
    f32 depth;
    void StepDepth();
};

struct Color_lb1x005186c0 {
    char pad0[0x89c];
    f32 r;
    f32 g;
    f32 b;
    u32 Pack(u8 a);
};

struct Unk_lb1x00518750_s {
    i32 value; // 0x0
    f32 f4;    // 0x4
    f32 f8;    // 0x8
    f32 fc;    // 0xc
    i32 f10;   // 0x10
    void FUN_lb1x00518750(i32 unused);
};

struct Unk_lb1x005187e0_s {
    i32 value; // 0x0
    f32 scale; // 0x4
    f32 f8;    // 0x8
    f32 fc;    // 0xc
    i32 f10;   // 0x10
    void Init(i32 v, f32 s);
};

struct Unk_lb1x00518810_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_lb1x00518820_s {
    u8 unk_00[0x4];
    f32 value; // 0x4
    f32 Scale(f32 scale);
};

struct Unk_lb1x00518840_s {
    u8 unk_00[0x4];
    f32 value; // 0x4
    f32 Get();
};

struct Unk_lb1x00518850_s {
    u8 unk_00[0x8];
    f32 f8; // 0x8
    f32 fc; // 0xc
    f32 Ratio();
};

struct WMSquareMtl {
    char pad0[0x54];
    f32 r, g, b;
};

struct WMSquare {
    char pad0[0x22c];
    f32 depth;
    char pad230[0x9d4 - 0x230];
    WMSquareMtl *mtl9d4;
    WMSquareMtl *mtl9d8;
    WMSquareMtl *mtl9dc;
    WMSquareMtl *mtl9e0;
    void RenderSquare(const VuVec &pos, f32 size, u32 *color, WMSquareMtl *mtl, f32 depth);
    void FUN_lb1x0051ad50(const VuVec &pos, i32 alt, f32 alpha);
    void FUN_lb1x0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha);
};

// Raw view of WorldMap for the pointer-frame grid.
struct WMGrid {
    char pad0[0x22c];
    f32 depth;
    char pad230[0x9c4 - 0x230];
    WMSquareMtl *mtl9c4;
    WMSquareMtl *mtl9c8;
    WMSquareMtl *mtl9cc;
    WMSquareMtl *mtl9d0;
    void FUN_lb1x005c47e0(const VuVec &a, const VuVec &b, u32 colour, void *mtl, f32 depth, i32 z);
    void RenderSquare(const VuVec &pos, f32 size, u32 *color, WMSquareMtl *mtl, f32 depth);
    void FUN_lb1x0051a1e0(const VuVec &pos, i32 count, f32 alpha);
};

typedef f32(__thiscall *WMGridVFn)(void *self);

typedef f32(__thiscall *WMVFn)(WorldMap *self);

struct WMVec2 {
    f32 x, y;
};

// One area's progress in the save block (g_unklb1x009c59cc + 0x77d8).
struct WMAREASAVE_s {
    u8 b0;
    u8 b1;
    u8 pad2[5 - 2];
    u8 b5;
    u8 pad6;
    u8 b7;
    u8 pad8[0xc - 8];
};
