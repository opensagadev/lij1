// nu2api/PCInput.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // NOLINT(readability-identifier-naming): SDK-required Windows XP API selector.
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/*2975970..29759ef*/
extern const GUID PcWbemClassId = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
extern const GUID PcWbemInterfaceId = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
extern u8 PcMouseAxisModes[8];
extern "C" const char *PcKeyboardLayoutNames[256];
extern "C" char PcKeyboardLayoutText[512];

/* DIJOYSTATE2 (dinput.h): the joystick state whose axes ConfigureJoystickRanges gives a range, by offset. */
struct PC_DI_JOYSTATE2 {          // size 0x110
    LONG x;                       // 0x000
    LONG y;                       // 0x004
    LONG z;                       // 0x008
    LONG rx;                      // 0x00c
    LONG ry;                      // 0x010
    LONG rz;                      // 0x014
    LONG sliders[2];              // 0x018
    DWORD pov[4];                 // 0x020
    BYTE buttons[128];            // 0x030
    LONG velocity_x;              // 0x0b0
    LONG velocity_y;              // 0x0b4
    LONG velocity_z;              // 0x0b8
    LONG angular_velocity_x;      // 0x0bc
    LONG angular_velocity_y;      // 0x0c0
    LONG angular_velocity_z;      // 0x0c4
    LONG velocity_sliders[2];     // 0x0c8
    LONG acceleration_x;          // 0x0d0
    LONG acceleration_y;          // 0x0d4
    LONG acceleration_z;          // 0x0d8
    LONG angular_acceleration_x;  // 0x0dc
    LONG angular_acceleration_y;  // 0x0e0
    LONG angular_acceleration_z;  // 0x0e4
    LONG acceleration_sliders[2]; // 0x0e8
    LONG force_x;                 // 0x0f0
    LONG force_y;                 // 0x0f4
    LONG force_z;                 // 0x0f8
    LONG torque_x;                // 0x0fc
    LONG torque_y;                // 0x100
    LONG torque_z;                // 0x104
    LONG force_sliders[2];        // 0x108
};

/* DirectInput's C++ device interface, as far as ConfigureJoystickRanges calls it. */
struct PC_DI_DEVICE_INTERFACE {
    virtual HRESULT __stdcall QueryInterface(REFIID, void **) = 0;
    virtual ULONG __stdcall AddRef(void) = 0;
    virtual ULONG __stdcall Release(void) = 0;
    virtual HRESULT __stdcall GetCapabilities(PC_DI_CAPS *) = 0;
    virtual HRESULT __stdcall EnumObjects(void *, void *, DWORD) = 0;
    virtual HRESULT __stdcall GetProperty(REFGUID, PC_DI_PROPERTY_HEADER *) = 0;
    virtual HRESULT __stdcall SetProperty(REFGUID, const PC_DI_PROPERTY_HEADER *) = 0;
};

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    u8 PcMouseAxisModes[8] = {0};
}
extern u32 areaSuitBits;

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char *name, i32 a);

extern "C" GIZAIMESSAGE_s *LevAIMessage;

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050aef0(void) {
}

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050b9b0(void) {
}

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050b9e0(void) {
}

void FUN_0050ba10(void *world) {
    LevAIMessage = CheckGizAIMessage(gizaimessagesys, "FoundArk", 0);
}

extern "C" u32 g_unk009c8750;

extern "C" void fun_004cca40(void) {
    g_unk009c8750 = 0xffffffff;
    areaSuitBits = 0xffffffff;
}

extern char g_unk009c8bac[];

extern char g_unk009c8bbc;

void Unk_0050cb00(void) {
}

extern char g_unk009c8760;

// from lb1 legogame/unk_0050bda0.cpp
i32 FUN_0050cfe0() {
    return g_unk009c8760 != 0;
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

struct Unk0050db90Tgt {
    char pad0[0x28];
    f32 f28;
};

extern GIZAIMESSAGE_s *g_unk009ca264[8];

struct Unk50c100Sp {
    u32 d[3];
};

// The disco floor. One object: SlumsB_Init clears its 0x3e8 bytes at once, and
// a store into tile[] makes the original reload count and select.
struct DiscoFloor {
    void *area;                 // 0x000
    Unk50c100Sp dot_off[16];    // 0x004
    Unk50c100Sp dot_flash[16];  // 0x0c4
    Unk50c100Sp dot_select[16]; // 0x184
    Unk50c100Sp dot_finish[16]; // 0x244
    Unk50c100Sp dot_on[16];     // 0x304
    char tile[16];              // 0x3c4
    char count;                 // 0x3d4
    char state;                 // 0x3d5
    char select[2];             // 0x3d6
    f32 timer;                  // 0x3d8
    char lit;                   // 0x3dc
    void *message_3e0;          // 0x3e0
    void *message_3e4;          // 0x3e4
};

extern DiscoFloor g_disco;
extern i16 g_unk009cf3fa;
extern i16 g_unk009cf3fe;
extern i16 g_unk009cf3fc;
extern i16 g_unk009cf400;
extern i16 g_unk009cf3f8;
extern char g_unk009cf404;
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
// The setter leaves the message it found in eax.
typedef void *(*Unk00663810Fn)(GIZAIMESSAGESYS_s *, char const *, f32, GIZAIMESSAGE_s *);
void SetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, f32 value, GIZAIMESSAGE_s *out);
extern Unk50c100Sp g_9cef1c[3];
extern i32 netclient;
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible, i32 b);
extern void *g_9cf3ec[3];

struct Unk0050c6d0AnimSet {
    char pad0[0x18];
    i32 state; // 0x18
};

struct Unk0050c6d0Force {
    char pad0[0x28];
    Unk0050c6d0AnimSet *anim_set; // 0x28
};

struct Unk0050d590Gizmo {
    Unk0050c6d0Force *force;
};

void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

// from lb1 legogame/unk_0050d740.cpp
static i32 PickNextDiscoTile(i32 value, i32 exclude) {
    i32 list[16];
    i32 count = 0;
    i32 i;
    for (i = 0; i < g_unk009c8bbc; i++) {
        if (i != exclude && g_unk009c8bac[i] == value) {
            list[count++] = i;
        }
    }
    if (count != 0) {
        return list[NuRand(0) % count];
    }
    return -1;
}

extern i16 g_unk009cf402;
extern f32 FRAMETIME;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
extern GameObject_s *Player[8];
extern f32 g_unk00945830;
extern GameObject_s *player;
extern f32 g_unk0094582c;
extern GameObject_s *player2;
struct Byte71View;
int IsByte71Two(Byte71View *p);
struct HubSpecialView;
extern HubSpecialView *g_unk009c3098[12];

struct Unk0050cc30Area {
    char pad[0x40];
};

struct Unk0050daa0Obj {
    char pad0[0x278];
    u64 area_mask; // 0x278
};

struct Unk0050cc30AiSys {
    char pad0[0x244];
    Unk0050cc30Area *areas; // 0x244
    char pad248[0x1698 - 0x248];
    Unk0050daa0Obj *p1698; // 0x1698
    Unk0050daa0Obj *p169c; // 0x169c
};

void SlumsB_Update(WORLDINFO_s *world_);

extern DiscoFloor g_disco;
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
extern i16 g_unk009cf402;

struct Unk0050d330Mtx {
    f32 m[16];
};

struct Unk0050d330Sp {
    char pad[0xc];
};

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern char g_unk009cf404;
extern Unk50c100Sp g_9cef1c[3];
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible, i32 b);
extern void *g_9cf3ec[3];
extern Unk50c100Sp g_9ceefc;
extern Unk50c100Sp g_9cef08;
extern Unk50c100Sp g_9cee10;
extern Unk50c100Sp g_9cee1c;
extern Unk50c100Sp g_9cef60;
extern Unk50c100Sp g_9cef6c;
extern Unk50c100Sp g_9cedbc;
extern Unk50c100Sp g_9cedc8;
extern Unk50c100Sp g_9cef40;
extern Unk50c100Sp g_9cf3e0;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// from lb1 legogame/unk_0050bda0.cpp
// compare saga-pc legogame/episodeII.cpp KaminoDiscoUpdateVisuals

i32 Unk_InlineUser_0050d740(i32 value, i32 exclude) {
    return PickNextDiscoTile(value, exclude);
}

struct Unk_0050e490_s {
    u8 unk_00[0x475];
    u8 value; // 0x475
    u8 Get();
};

u8 Unk_0050e490_s::Get() {
    return value;
}

void Unk_0050e950(void) {
}

void Unk_005109e0(void) {
}

void Unk_00511dc0(void) {
}

typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;
struct RtView;
struct D3DSurfaceHolder;

// The methods of g_d3dCoreGrab's class; the data layout is CD3DCoreGrab.
class CD3DCore {
  public:
    void FUN_0052b0e0(char flag);
    void FUN_0052b1c0();
    i32 FUN_0052bac0();
    i32 FUN_0052bae0();
    void FUN_0052bb00(char a, char b, i32 mode);
    void FUN_0052b200();
    void FUN_00525220();
    void FUN_0052df40(u32 color);
    void FUN_0052ddc0(char flag);
    void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052d130(RtView *rt, i32 index);
    void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
    i32 FUN_0052b020();
    void DrawGrid();
    void FUN_0052b2f0(char flag);
    void FUN_0064f2a0(char flag);
    void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
};

// D3DVIEWPORT9 and D3DDISPLAYMODE without the DirectX headers.
struct D3DCOREVIEWPORT_s { // size 0x18
    u32 x, y;
    u32 width, height;
    f32 min_z, max_z;
};

struct D3DCOREMODE_s { // size 0x10
    u32 width, height;
    u32 refresh_rate;
    u32 format;
};

// The whole CD3DCore layout as its constructor writes it.
struct CD3DCoreGrab { // size 0x754
    u32 f0;
    u32 d3d;      // 0x004
    void *device; // 0x008
    i32 adapter;  // 0x00c

    struct { // D3DCAPS9
        u32 unknown_00[15];
        u32 texture_caps;        // 0x04c
        u32 texture_filter_caps; // 0x050
        u32 unknown_44[10];
        u32 max_anisotropy; // 0x07c
        u32 unknown_70[6];
        u32 stencil_caps; // 0x098
        u32 unknown_8c[3];
        u32 max_simultaneous_textures; // 0x0a8
        u32 unknown_9c[37];
    } caps; // 0x010

    struct {                    // D3DPRESENT_PARAMETERS
        u32 back_buffer_width;  // 0x140
        u32 back_buffer_height; // 0x144
        i32 back_buffer_format; // 0x148
        u32 unknown_0c[5];
        i32 windowed; // 0x160
        u32 unknown_24[5];
    } parameters; // 0x140

    D3DCOREVIEWPORT_s viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;

    struct { // D3DADAPTER_IDENTIFIER9
        char driver[0x200];
        char description[0x200];
        char device_name[0x20];
        u32 driver_version[2];
        i32 vendor_id; // 0x5d4
        i32 device_id; // 0x5d8
        u32 unknown_430[7];
    } identifier; // 0x1ac

    u32 device_type;    // 0x5f8
    u32 creation_flags; // 0x5fc
    u8 f600;
    u32 present_result;         // 0x604
    D3DCOREMODE_s desktop_mode; // 0x608
    u32 mode_count;             // 0x618
    void *modes;                // 0x61c
    i32 current_mode;           // 0x620
    u32 aspect_mode;            // 0x624
    f32 aspect;                 // 0x628
    i32 aspect_mode2;           // 0x62c
    f32 aspect2;                // 0x630
    u8 f634;
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    i32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    i32 f744;
    i32 f748;
    i32 f74c;
    u8 f750;
    char f751;

    CD3DCoreGrab();
    // noinline: the atexit stub jumps to 0x52d440.
    ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_d3dCoreGrab;

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void FUN_00513db0(char flag) {
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0064f2a0(flag);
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

// vtable 0x0085d9f4.
class LightFlickerOverlay : public InteractiveDisplay {
  public:
    void Unk00512060(f32 value);
    void Unk00512070(f32 value);
    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    virtual void Update(f32 dt);
    virtual void Render();

    f32 f340;   // 0x340
    f32 f344;   // 0x344
    f32 f348;   // 0x348
    f32 f34c;   // 0x34c
    NUMTL *mtl; // 0x350
};

struct D3DCore0064f190 {
    i32 FUN_0064f190(i32 value);
};

// from lb1 nu2api/nu3d/unk_00528e10.cpp
i32 FUN_00513e10(i32 value) {
    return ((D3DCore0064f190 *)&g_d3dCoreGrab)->FUN_0064f190(value);
}

// from lb1 nu2api/nu3d/unk_00528e10.cpp

void Unk_00515460(void) {
}

void Unk_00515470(void) {
}

struct Unk_00515570_s {
    u8 unk_00[0x408];
    u8 value; // 0x408
    u8 Get();
};

u8 Unk_00515570_s::Get() {
    return value;
}

struct Unk_00515580_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

i32 Unk_00515580_s::Get() {
    return value;
}

struct Unk_00515590_s {
    u8 unk_00[0x4e0a];
    u8 value; // 0x4e0a
    void Set(u8 v);
};

void Unk_00515590_s::Set(u8 v) {
    value = v;
}

struct Unk_005155a0_s {
    u8 unk_00[0x4e54];

    struct {
        u8 action_keys_active;
        u8 pad[0x17c - 1];
    } devices[14]; // 0x4e54

    void SetActionKeysActive(i32 port, u8 active);
};

// from lb1 legogame/unk_0051e910.cpp
void Unk_005155a0_s::SetActionKeysActive(i32 port, u8 active) {
    devices[port].action_keys_active = active;
}

struct Unk_005155c0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    void Set(i32 v);
};

void Unk_005155c0_s::Set(i32 v) {
    value = v;
}

struct Unk_005155d0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    i32 Get();
};

i32 Unk_005155d0_s::Get() {
    return value;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::KeyboardPortFor(i32 port, i32 index) {
    if (port >= 10 && port <= 13) {
        if (index != captured_port) {
            ++port;
        }
        if (index >= 0) {
            port += index * 2;
        }
    }
    return port;
}

struct Unk_005156e0_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    void Set();
};

void Unk_005156e0_s::Set() {
    value = 0;
}

struct ThresholdView {
    char pad0[0x656c];
    i32 axis_threshold;
    i32 motion_threshold;
    f32 ramp_seconds;
    void SetThresholds(f32 threshold, i32 motion, f32 ramp);
};

// from lb1 legogame/unk_0051e910.cpp
void ThresholdView::SetThresholds(f32 threshold, i32 motion, f32 ramp) {
    if (threshold >= 0.0f && threshold <= 1.0f) {
        axis_threshold = (i32)(threshold * 32767.0);
    }
    if (motion > 0) {
        motion_threshold = motion;
    }
    if (ramp >= 0.0f) {
        ramp_seconds = ramp;
    }
}

void PC_INPUT_RUNTIME::SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
    memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
    PcMouseAxisModes[0] = x_mode;
    PcMouseAxisModes[1] = y_mode;
    PcMouseAxisModes[2] = wheel_mode;
}

extern "C" {
    static PC_INPUT_RUNTIME *nu_input_state = 0;
}

extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void) {
    return nu_input_state;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearResetPairs() {
    for (i32 port = 0; port < 14; ++port) {
        for (i32 action = 0; action < 32; ++action) {
            devices[port].reset_pairs[action].first = 0;
            devices[port].reset_pairs[action].second = 0;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::GetDeviceCounts(i32 port, i32 *buttons, i32 *axes, i32 *povs) {
    *buttons = devices[port].button_count;
    *axes = devices[port].axis_count;
    *povs = devices[port].pov_count;
}

i32 PC_INPUT_RUNTIME::FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            return index;
        }
    }
    return -1;
}

i32 PC_INPUT_RUNTIME::ConfigChecksumStep(i32 previous, i32 value) {
    if (previous & 0x80000000) {
        return (previous * 2 + 1) ^ value ^ 0x12345678;
    }
    return (previous * 2) ^ value ^ 0x12345678;
}

i32 PC_INPUT_RUNTIME::FindPrimaryConfig(PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < 64; ++index) {
        if (config->product_id == primary[index].product_id && config->key == primary[index].key) {
            return index;
        }
    }
    return -1;
}

void PC_INPUT_RUNTIME::PromoteConfig(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    i32 index = 0;
    for (; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            break;
        }
    }
    if (index == count) {
        index = count - 1;
    }
    if (index > 0) {
        PCByteCopy(records + 1, records, index * sizeof(*records));
    }
    PCByteCopy(records, config, sizeof(*records));
}

void PC_INPUT_RUNTIME::PromotePrimaryConfig(PC_INPUT_CONFIG *config) {
    PromoteConfig(primary, 64, config);
}

void PC_INPUT_RUNTIME::fun_006d3980(i32) {
}

struct Unk0051ccb0 {
    void FUN_00515a80(void *dest, const char *path);
    void FUN_0051ccb0();
};

// from lb1 legogame/unk_0051e910.cpp
void Unk0051ccb0::FUN_00515a80(void *dest, const char *path) {
    char name[0x400];
    int magic;
    int version = 0;
    if (PcWindowOptions.unknown_408 == 0) {
        NuStrCpy(name, path);
        NuStrCat(name, "Mappings.dat");
        memset(dest, 0, 0x2700);
        FILE *f = (FILE *)PcOpenPlatformFile(name, "", 0, "rb");
        if (f != NULL) {
            int size;
            fseek(f, 0, 2);
            size = ftell(f);
            fseek(f, 0, 0);
            fread(&magic, 4, 1, f);
            if (magic == 0x4d415056) {
                fread(&version, 4, 1, f);
                size -= 8;
            } else {
                fseek(f, 0, 0);
            }
            if (version == 0x12) {
                fread(dest, size, 1, f);
            }
            fclose(f);
        }
    }
}

void PC_INPUT_RUNTIME::InitConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    memset(primary, 0, sizeof(primary));
    ReadConfiguration(primary, directory);
}

void PC_INPUT_RUNTIME::fun_006d3b10(i32) {
}

void PC_INPUT_RUNTIME::SanitizeConfigName(const char *name, char *destination) {
    PCByteCopy(destination, name, 63);
    destination[63] = 0;
    char *out = destination;
    for (char *in = destination; *in; ++in) {
        char c = *in;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            *out++ = c;
        }
    }
    *out = 0;
}

const char *PcInputBindingKindNames[14] = {"NOTSET",          "PADDIGITAL",      "PADANALOGUEPOS", "PADANALOGUENEG", "MOUSEDIGITAL",
                                           "MOUSEMOVEPOS",    "MOUSEMOVENEG",    "KEYDIGITAL",     "KEYDIGITALPOS",  "KEYDIGITALNEG",
                                           "KEYANALOGUEPAIR", "PADANALOGUEPAIR", "FORCEDMOUSEX",   "FORCEDMOUSEY"};

void PC_INPUT_RUNTIME::FormatConfigText(char *destination, PC_INPUT_CONFIG *config) {
    char text[256];
    char part[256];
    char character[2];
    sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id, config->guid_data2, config->guid_data3);
    for (i32 i = 0; i < 8; ++i) {
        i32 c = config->guid_data4[i];
        if (c < 32) {
            sprintf(part, "%d", c);
            strcat(text, part);
        } else {
            character[0] = (char)c;
            character[1] = 0;
            sprintf(part, "'%s'", character);
            strcat(text, part);
        }
        if (i < 7) {
            strcat(text, ",");
        } else {
            strcat(text, "}, //Guid stuff\n");
        }
    }
    NuStrCpy(destination, text);
    sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n", config->button_count, config->pov_count, config->axis_count,
            config->deadzone, config->alternate_deadzone, config->key);
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]], config->axes[i][1], config->axes[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue thumb sticks\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axis_bindings[i][0]], config->axis_bindings[i][1],
                config->axis_bindings[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue shoulder buttons\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//l2,r2,l1,r1\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 4; i < 8; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//rup,rright,rdown,rleft\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 8; i < 12; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//select,l3,r3,start\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 12; i < 16; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//lup,lright,ldown,lleft\n");
    NuStrCat(destination, text);
}

static inline void ExportAxisBinding(PC_INPUT_CONFIG *config, i32 axis, i32 active, i32 kind, const PC_INPUT_BINDING *binding) {
    if (kind == 12 || kind == 13) {
        config->axes[axis][0] = (u8)kind;
        u8 value = (u8)binding->value;
        config->axes[axis][1] = value;
        config->axes[axis][2] = value;
        return;
    }
    if (kind == PC_BINDING_JOYSTICK_AXIS || kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
        config->axes[axis][1] = (u8)binding->value;
        config->axes[axis][2] = (u8)binding->value;
        if (active == 3) {
            config->axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
        } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) || (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
            config->axes[axis][0] = 2;
        } else {
            config->axes[axis][0] = 3;
        }
        return;
    }
    if (kind == PC_BINDING_MOUSE_AXIS || kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
        config->axes[axis][1] = (u8)binding->value;
        config->axes[axis][2] = (u8)binding->value;
        if (active == 3) {
            config->axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
        } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) || (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
            config->axes[axis][0] = 5;
        } else {
            config->axes[axis][0] = 6;
        }
        return;
    }
    if (kind == PC_BINDING_JOYSTICK_BUTTON) {
        config->axes[axis][0] = 11;
        if (active == 2 || active == 3) {
            config->axes[axis][2] = (u8)binding->value;
            return;
        }
        config->axes[axis][1] = (u8)binding->value;
        return;
    }
    if (kind == PC_BINDING_KEY) {
        config->axes[axis][0] = 10;
        if (active == 2 || active == 3) {
            config->axes[axis][2] = (u8)binding->value;
            return;
        }
        config->axes[axis][1] = (u8)binding->value;
    }
}

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindConfig(u8 mask, i32 port, i32 key) {
    if (port < 0) {
        return NULL;
    }
    if (mask & 4) {
        for (i32 i = 0; i < 64; ++i) {
            if (secondary[i].product_id == devices[port].product.Data1 && (key < 0 || secondary[i].key == key)) {
                return &secondary[i];
            }
        }
    }
    if (mask & 2) {
        for (i32 i = 0; i < 64; ++i) {
            if (primary[i].product_id == devices[port].product.Data1 && (key < 0 || primary[i].key == key)) {
                return &primary[i];
            }
        }
    }
    if (mask & 1) {
        for (u32 i = 0; i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]); ++i) {
            if (PcStaticInputConfigs[i].product_id == devices[port].product.Data1 && (key < 0 || PcStaticInputConfigs[i].key == key)) {
                return &PcStaticInputConfigs[i];
            }
        }
    }
    return NULL;
}

// from lb1 legogame/unk_0051e910.cpp
PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindConfigByName(u8 mask, const char *name) {
    if (mask & 4) {
        for (i32 i = 0; i < 64; ++i) {
            if (NuStrICmp(secondary[i].name, name) == 0) {
                return &secondary[i];
            }
        }
    }
    if (mask & 2) {
        for (i32 i = 0; i < 64; ++i) {
            if (NuStrICmp(primary[i].name, name) == 0) {
                return &primary[i];
            }
        }
    }
    if (mask & 1) {
        for (u32 i = 0; i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]); ++i) {
            if (NuStrICmp(PcStaticInputConfigs[i].name, name) == 0) {
                return &PcStaticInputConfigs[i];
            }
        }
    }
    return NULL;
}

struct Unk_00516780_s {
    u8 unk_00[0x6578];
    i32 value; // 0x6578
    void Set(i32 v);
};

void Unk_00516780_s::Set(i32 v) {
    value = v;
}

extern "C" i32 g_unk009cb360;

static inline i32 PortIsKeyboard(i32 port) {
    if (port < 10) {
        return 0;
    }
    if (port >= 14) {
        return 0;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    if (PortIsKeyboard(auxiliary_ports[bank])) {
        if (kind == 7) {
            const char *key = blocked_keys;
            i32 blocked;
            while ((blocked = *key++) != 0) {
                if (value == blocked) {
                    return 0;
                }
            }
        }
        for (i32 other = 0; other < bank_count; ++other) {
            i32 port = auxiliary_ports[other];
            if (other != bank && port != -1 && port >= 10 && port <= 13) {
                PC_INPUT_BINDING *bindings = auxiliary_bindings[other];
                if (PcInputActionOrder[0] >= 0) {
                    i8 *order = PcInputActionOrder;
                    i32 action;
                    while ((action = *order++) >= 0) {
                        if (value == bindings[action].value && kind == bindings[action].kind) {
                            return 0;
                        }
                    }
                } else {
                    for (i32 action = 0; action < 32; ++action) {
                        if (value == bindings[action].value && kind == bindings[action].kind) {
                            return 0;
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearOtherBankConflicts(i32 bank, i32 bank_count) {
    if (!PortIsKeyboard(auxiliary_ports[bank])) {
        return;
    }
    PC_INPUT_BINDING *source = auxiliary_bindings[bank];
    for (i32 other = 0; other < bank_count; ++other) {
        if (other != bank && PortIsKeyboard(auxiliary_ports[other])) {
            PC_INPUT_BINDING *target = auxiliary_bindings[other];
            for (i32 action = 0; action < 32; ++action) {
                if (source[action].value == target[action].value && source[action].kind == target[action].kind) {
                    target[action].value = 0;
                    target[action].kind = 0;
                }
            }
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port) {
    PC_INPUT_BINDING *bindings;
    if (auxiliary) {
        auxiliary_ports[auxiliary_port] = port;
        bindings = auxiliary_bindings[auxiliary_port];
    } else {
        bindings = devices[port].bindings;
    }
    devices[port].config_present = config != NULL;
    devices[port].config_dirty = 0;
    for (i32 i = 0; i < 32; ++i) {
        bindings[i].kind = PC_BINDING_NONE;
        bindings[i].value = 0;
    }
    if (config != NULL) {
        devices[port].config_installed = 1;
        if (!auxiliary) {
            devices[port].deadzone = config->deadzone;
            devices[port].alternate_deadzone = config->alternate_deadzone;
        }
        PC_INPUT_BINDING *binding = bindings;
        for (i32 i = 0; i < 32; ++i, ++binding) {
            if (commands[i].active) {
                i32 axis = commands[i].axis;
                i32 button = commands[i].button;
                if (axis >= 0) {
                    i32 kind = config->axes[axis][0];
                    i32 primary = config->axes[axis][1];
                    i32 secondary = config->axes[axis][2];
                    switch (kind) {
                        case 10:
                            binding->kind = PC_BINDING_KEY;
                            if (commands[i].active == 2) {
                                binding->value = secondary;
                            } else {
                                binding->value = primary;
                            }
                            break;
                        case 11:
                            binding->kind = PC_BINDING_JOYSTICK_BUTTON;
                            if (commands[i].active == 2) {
                                binding->value = secondary;
                            } else {
                                binding->value = primary;
                            }
                            break;
                        case PC_BINDING_JOYSTICK_AXIS:
                        case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                        case PC_BINDING_MOUSE_AXIS:
                        case PC_BINDING_MOUSE_AXIS_REVERSED:
                        case 12:
                        case 13:
                            binding->kind = kind;
                            binding->value = secondary;
                            break;
                    }
                }
                if ((u32)button <= 15 && binding->kind == PC_BINDING_NONE) {
                    i32 kind = config->buttons[button][0];
                    i32 value = config->buttons[button][1];
                    switch (kind) {
                        case PC_BINDING_JOYSTICK_BUTTON:
                        case PC_BINDING_JOYSTICK_AXIS:
                        case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                            binding->value = value;
                            binding->kind = kind;
                            break;
                        case PC_BINDING_MOUSE_BUTTON:
                        case PC_BINDING_MOUSE_AXIS:
                        case PC_BINDING_MOUSE_AXIS_REVERSED:
                        case PC_BINDING_KEY:
                            binding->value = value;
                            binding->kind = kind;
                            break;
                    }
                }
            }
        }
    }
}

i32 PC_INPUT_RUNTIME::fun_006d4790(i32) {
    return 0;
}

void PC_INPUT_RUNTIME::InitXInputCaps(const PC_XINPUT_CAPABILITIES *caps, PC_INPUT_DEVICE *record) {
    record->pov_count = 0;
    record->button_count = 0;
    record->axis_count = 5;
    if (record->product.Data1 == 0x028e045e || record->product.Data1 == 0x0719045e) {
        record->button_count = 10;
        record->pov_count = 1;
        record->left_trigger = 0xffff;
        record->right_trigger = 0xffff;
    } else {
        record->left_trigger = caps->motor_left;
        record->right_trigger = caps->motor_right;
        for (i32 bit = 0; bit < 32; ++bit) {
            if (caps->gamepad.buttons & (1 << bit)) {
                ++record->button_count;
            }
        }
        if ((caps->gamepad.buttons & 15) == 15) {
            record->button_count -= 4;
            record->pov_count = 1;
        }
    }
}

// Native input_runtime.cpp member.
void PC_INPUT_RUNTIME::NormalizeAxisPair(i16 *x, i16 *y) {
    f32 vx = (f32)*x;
    f32 vy = (f32)*y;
    f32 ax = PCInputFabs(vx);
    f32 ay = PCInputFabs(vy);
    f32 square = ax * ax + ay * ay;
    f32 magnitude = NuFsqrt(square);
    f32 ratio;
    if (ay > ax) {
        ratio = (f32)(32767.0 / ay);
    } else if (ax != 0.0f) {
        ratio = (f32)(32767.0 / ax);
    } else {
        ratio = 1.0f;
    }
    f32 scale = ratio * magnitude;
    ratio = (f32)(scale * 0.000030517578125);
    vx = ratio * vx;
    vy = ratio * vy;
    if (vx < -32767.0) {
        vx = -32767.0f;
    }
    if (vx > 32767.0) {
        vx = 32767.0f;
    }
    if (vy < -32767.0) {
        vy = -32767.0f;
    }
    if (vy > 32767.0) {
        vy = 32767.0f;
    }
    *x = (i16)(i32)vx;
    *y = (i16)(i32)vy;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid, PC_INPUT_RAW_SAMPLE *raw, PC_INPUT_MOUSE_RUNTIME *motion,
                                        u8 **keys) {
    u8 *key_state = *keys;
    u32 buttons = 0;
    i32 step;
    if (ramp_seconds == 0.0f) {
        step = 32768;
    } else {
        step = (i32)(NuTimeGetFrameTime() * (32768.0 / ramp_seconds));
        if (step == 0) {
            step = 1;
        }
    }
    i32 device = port;
    if (device >= 10 && device < 14 && keyboard_ui_override) {
        step = 32768;
    }
    i16 sums[8];
    memset(sums, 0, sizeof(sums));
    for (i32 n = 0; n < shutdown_state; ++n) {
        PC_INPUT_BINDING *binding = &devices[port].bindings[n];
        PC_INPUT_COMMAND *command = &commands[n];
        i16 *retained = (i16 *)&devices[port].reset_pairs[n].first;
        i32 index = binding->value;
        u8 digital = 1;
        u8 pressed = 0;
        if (index >= 0) {
            i32 value;
            switch (binding->kind) {
                case PC_BINDING_MOUSE_BUTTON:
                    pressed = motion->buttons[index];
                    break;
                case PC_BINDING_MOUSE_AXIS:
                case PC_BINDING_MOUSE_AXIS_REVERSED:
                    if (valid) {
                        if (PcMouseAxisModes[index] == 0) {
                            value = (i32)motion->delta[index];
                            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
                                value = -value;
                            }
                            pressed = value > 0;
                            value *= 8;
                            if (value > 32767) {
                                value = 32767;
                            }
                            if (value < -32767) {
                                value = -32767;
                            }
                        } else {
                            if (PcMouseAxisModes[index] == 2) {
                                if (motion->accumulated[index] > 256.0f) {
                                    motion->accumulated[index] = 256.0f;
                                }
                                if (motion->accumulated[index] < -256.0f) {
                                    motion->accumulated[index] = -256.0f;
                                }
                                i32 moved = (i32)motion->delta[index];
                                if (abs(moved) < 5) {
                                    PcMouseAxisIdle[index] += NuTimeGetFrameTime();
                                } else {
                                    PcMouseAxisIdle[index] = 0.0f;
                                }
                                if (PcMouseAxisIdle[index] > 0.5f) {
                                    f32 accumulated = motion->accumulated[index];
                                    if (accumulated != 0.0f) {
                                        if (accumulated > 0.0f && accumulated < 128.0f) {
                                            accumulated -= 1.0f;
                                        } else if (accumulated < 0.0f && accumulated > -128.0f) {
                                            accumulated += 1.0f;
                                        } else {
                                            accumulated = (f32)(accumulated - accumulated * 0.0078125);
                                        }
                                        motion->accumulated[index] = accumulated;
                                    }
                                }
                            }
                            value = (i32)motion->accumulated[index];
                            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
                                value = -value;
                            }
                            if (value >= 32) {
                                value = ((value - 31) * 32512) / 96;
                            } else if (value < -32) {
                                value = ((value + 32) * 32512) / 96;
                            } else {
                                value = 0;
                            }
                            if (value > 32767) {
                                value = 32767;
                            }
                            if (value < -32767) {
                                value = -32767;
                            }
                        }
                        if (command->active == 2 || command->active == 3) {
                            *retained = (i16)(value > 0 ? value : 0);
                        } else {
                            *retained = (i16)(value < 0 ? value : 0);
                        }
                        digital = 0;
                    }
                    break;
                case PC_BINDING_KEY:
                    if (!suppress_key_1 || index != 1) {
                        pressed = key_state[index];
                    }
                    break;
                case PC_BINDING_JOYSTICK_BUTTON:
                    if (valid) {
                        pressed = raw->buttons[index];
                    }
                    break;
                case PC_BINDING_JOYSTICK_AXIS:
                case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                    if (valid) {
                        value = raw->axes[index];
                        if (binding->kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
                            value = -value;
                        }
                        if (value > 32767) {
                            value = 32767;
                        }
                        if (command->active == 2 || command->active == 3) {
                            *retained = (i16)(value > 0 ? value : 0);
                        } else {
                            *retained = (i16)(value < 0 ? value : 0);
                        }
                        i32 magnitude = abs(*retained);
                        pressed = magnitude > axis_threshold;
                        digital = 0;
                    }
                    break;
            }
            i8 button = command->button;
            if (button >= 0) {
                if (pressed) {
                    buttons |= 1u << button;
                } else if (!digital) {
                    if (*retained > axis_threshold) {
                        buttons |= 1u << button;
                    }
                    if (*retained < -axis_threshold) {
                        buttons |= 1u << button;
                    }
                }
            }
        }
        if (command->axis >= 0) {
            if (digital) {
                i32 value;
                if (pressed) {
                    if (command->active == 2 || command->active == 3) {
                        value = *retained + step;
                        if (value > 32767) {
                            value = 32767;
                        }
                    } else {
                        value = *retained - step;
                        if (value < -32768) {
                            value = -32768;
                        }
                    }
                } else {
                    value = *retained;
                    if (value < 0) {
                        value += step;
                        if (value > 0) {
                            value = 0;
                        }
                    } else {
                        value -= step;
                        if (value < 0) {
                            value = 0;
                        }
                    }
                }
                *retained = (i16)value;
            }
            sums[command->axis] = (i16)((u16)sums[command->axis] + (u16)*retained);
        }
    }
    out->analog[0] = (u8)((sums[0] + 32768) >> 8);
    out->analog[1] = (u8)((sums[1] + 32768) >> 8);
    out->analog[2] = (u8)((sums[2] + 32768) >> 8);
    out->analog[3] = (u8)((sums[3] + 32768) >> 8);
    out->analog[4] = (u8)(sums[4] >> 7);
    out->analog[5] = (u8)(sums[5] >> 7);
    out->analog[6] = (u8)(sums[6] >> 7);
    out->analog[7] = (u8)(sums[7] >> 7);
    out->buttons = buttons;
    return 1;
}

struct PC_INPUT_CMD {
    i8 active;
    i8 axis;
    i8 button;
    i8 pad3;
    u16 value;
};

struct PC_INPUT_RUNTIME_CMDVIEW {
    char pad0[0x66d0];
    i32 record_count;
    char pad1[0x67f0 - 0x67e8];
    PC_INPUT_CMD commands[32];
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindButtonCommand(i32 button) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == 3 && commands[index].button == button) {
            return index;
        }
    }
    return -1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindAxisCommand(i32 axis, i32 active) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == active && commands[index].axis == axis) {
            return index;
        }
    }
    return -1;
}

struct Unk00517990View {
    void CopyCapture(i32 idx, i32 flag, i32 slot);
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
void Unk00517990View::CopyCapture(i32 idx, i32 flag, i32 slot) {
    char *base = (char *)this;
    if (idx >= 0) {
        if (flag != 0) {
            *(i32 *)(base + slot * 4 + 0x655c) = idx;
            PCByteCopy(base + slot * 0x80 + 0x635c, base + idx * 0x17c + 0x4e9a, 0x80);
        } else {
            PCByteCopy(base + idx * 0x17c + 0x4e9a, base + slot * 0x80 + 0x635c, 0x80);
        }
    }
}

extern "C" {
    const char *PcKeyboardLayoutNames[256] = {0};
    char PcKeyboardLayoutText[512] = {0};
}

void PC_INPUT_RUNTIME::BuildKeyboardLayoutNames(u32 layout_id) {
    char *text = PcKeyboardLayoutText;
    char name[16];
    sprintf(name, "%08.8i32x", layout_id);
    HKL layout = LoadKeyboardLayoutA(name, 1);
    for (i32 key = 0; key < 255; ++key) {
        PcKeyboardLayoutNames[key] = "?";
        u32 character = MapVirtualKeyExA(key, 3, layout);
        if (character >= 0x20 && character <= 0x5a) {
            PcKeyboardLayoutNames[key] = text;
            text[0] = character;
            text[1] = 0;
            text += 2;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::SetKeyboardUiOverride(i32 value) {
    if (value != keyboard_ui_override) {
        g_unk009cb360 = 6;
    }
    keyboard_ui_override = value;
}

extern "C" void fun_006d3b20(void) {
}

extern "C" void fun_006d4d60(void) {
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ResetInputRecords() {
    for (i32 i = 0; i < 32; i++) {
        commands[i].active = 0;
        commands[i].button = -1;
        commands[i].axis = -1;
        commands[i].value = 0;
    }
    shutdown_state = 0;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearMouseAccumulation() {
    mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = 0.0f;
}

extern "C" void PcInput_SetStringUCGfxRemapFn(void (*callback)(i32, char *)) {
    TextInputNameCallback = callback;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::IsActionBound(i32 port, i32 action, i32 auxiliary, i32 bank) {
    if (auxiliary) {
        return auxiliary_bindings[bank][action].kind != 0;
    }
    return devices[port].bindings[action].kind != 0;
}

extern "C" {
    i8 PcInputActionOrder[20] = {0};
}

struct Unk_00517b80_s {
    u8 unk_00[0x6358];
    i32 value; // 0x6358
    void Set(i32 v);
};

void Unk_00517b80_s::Set(i32 v) {
    value = v;
}

extern i32 g_PcInputValue;

struct TextLabels00517b90 {
    char *indexed_names[4];      // 0x00
    char *button_prefix;         // 0x10
    char *axis_negative;         // 0x14
    char *axis_positive;         // 0x18
    char *axis_format;           // 0x1c
    char *axis_names[29];        // 0x20
    char *direction_positive[3]; // 0x94
    char *direction_negative[3]; // 0xa0
    char *hat_names[3];          // 0xac
    char *hat_format;            // 0xb8
    char *unknown_name;          // 0xbc
};

extern TextLabels00517b90 *g_unk009cfb1c;
extern TextLabels00517b90 *g_unk009cfae8;
extern u8 g_unk0094aaa0[24];
extern i8 g_unk0094ba50[16];
extern i8 g_unk0094ba40[16];
extern char **g_PcInputValue_0094aa98;

struct Unk_00518040_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    i32 Get();
};

i32 Unk_00518040_s::Get() {
    return value;
}

struct Unk_00518050_s {
    u8 unk_00[0x66d4];
    i32 value; // 0x66d4
    i32 Get();
};

i32 Unk_00518050_s::Get() {
    return value;
}

struct Unk_00518060_s {
    u8 unk_00[0x66d8];
    i32 value; // 0x66d8
    i32 Get();
};

i32 Unk_00518060_s::Get() {
    return value;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME_CMDVIEW::InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04) {
    if ((u32)index > 31) {
        return;
    }
    for (i32 i = 0; i < 32; ++i) {
        if (unknown_00 == commands[i].active) {
            if (field_01 >= 0 && field_01 == commands[i].axis) {
                return;
            }
            if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
                return;
            }
        }
    }
    commands[index].active = (i8)unknown_00;
    commands[index].axis = (i8)field_01;
    commands[index].button = (i8)unknown_02;
    commands[index].value = unknown_04;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value) {
    if (action < 0 || action >= 32) {
        return 0;
    }
    if (active != NULL) {
        *active = commands[action].active;
    }
    if (axis != NULL) {
        *axis = commands[action].axis;
    }
    if (button != NULL) {
        *button = commands[action].button;
    }
    if (value != NULL) {
        *value = commands[action].value;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindCommand(i32 active, i32 code) {
    i32 button;
    i32 axis;
    i32 mode;
    for (i32 action = 0; action < 32; ++action) {
        GetCommand(action, &mode, &axis, &button, NULL);
        if (active == mode) {
            if (active == 3) {
                if (button == code) {
                    return action;
                }
            } else if (active == 1) {
                if (axis == code) {
                    return action;
                }
            } else if (active == 2) {
                if (axis == code) {
                    return action;
                }
            }
        }
    }
    return -1;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::SetBlockedKeys(const char *keys) {
    blocked_keys[0] = 0;
    if (keys != NULL) {
        NuStrCpy(blocked_keys, keys);
    }
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::HasBinding(i32 port, i32 kind, i32 value) {
    for (i32 action = 0; action < 32; ++action) {
        if (devices[port].bindings[action].kind == kind && devices[port].bindings[action].value == value) {
            return 1;
        }
    }
    return 0;
}

extern "C" void PcInputSetActionOrder(const i8 *order) {
    i8 *destination;
    i32 value;
    PcInputActionOrder[0] = -1;
    if (order != NULL) {
        destination = PcInputActionOrder;
        do {
            value = *order++;
            *destination++ = value;
        } while (value >= 0);
    }
}

// The DirectX SDK "XInput and DirectInput" IsXInputDevice sample.
extern "C" BOOL IsXInputProduct(const GUID *product) {
    IWbemLocator *locator = NULL;
    IEnumWbemClassObject *enumerator = NULL;
    IWbemClassObject *devices[20] = {NULL};
    IWbemServices *services = NULL;
    BSTR namespace_name = NULL;
    BSTR device_id = NULL;
    BSTR class_name = NULL;
    DWORD returned = 0;
    bool is_xinput = false;
    UINT index = 0;
    VARIANT value;
    HRESULT hr;

    hr = CoInitialize(NULL);
    bool cleanup_com = SUCCEEDED(hr);

    hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER, PcWbemInterfaceId, (LPVOID *)&locator);
    if (FAILED(hr) || locator == NULL) {
        goto cleanup;
    }

    namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
    if (namespace_name == NULL) {
        goto cleanup;
    }
    class_name = SysAllocString(L"Win32_PNPEntity");
    if (class_name == NULL) {
        goto cleanup;
    }
    device_id = SysAllocString(L"DeviceID");
    if (device_id == NULL) {
        goto cleanup;
    }

    hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL, &services);
    if (FAILED(hr) || services == NULL) {
        goto cleanup;
    }

    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL,
                      EOAC_NONE);

    hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
    if (FAILED(hr) || enumerator == NULL) {
        goto cleanup;
    }

    for (;;) {
        hr = enumerator->Next(10000, 20, devices, &returned);
        if (FAILED(hr)) {
            goto cleanup;
        }
        if (returned == 0) {
            break;
        }

        for (index = 0; index < returned; index++) {
            hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
            if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
                if (wcsstr(value.bstrVal, L"IG_")) {
                    DWORD pid = 0;
                    DWORD vid = 0;
                    WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
                    if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
                        vid = 0;
                    }
                    WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
                    if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
                        pid = 0;
                    }

                    DWORD vid_pid = MAKELONG(vid, pid);
                    if (vid_pid == product->Data1) {
                        is_xinput = true;
                        goto cleanup;
                    }
                }
            }
            if (devices[index]) {
                devices[index]->Release();
                devices[index] = NULL;
            }
        }
    }

cleanup:
    if (namespace_name) {
        SysFreeString(namespace_name);
    }
    if (device_id) {
        SysFreeString(device_id);
    }
    if (class_name) {
        SysFreeString(class_name);
    }
    for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
        if (devices[index]) {
            devices[index]->Release();
            devices[index] = NULL;
        }
    }
    if (enumerator) {
        enumerator->Release();
        enumerator = NULL;
    }
    if (locator) {
        locator->Release();
        locator = NULL;
    }
    if (services) {
        services->Release();
        services = NULL;
    }

    if (cleanup_com) {
        CoUninitialize();
    }

    return is_xinput;
}

extern "C" void ConfigureJoystickRanges(NuKeyboardDevice *device) {
    if (device == NULL) {
        return;
    }
    PC_DI_RANGE range;
    // MATCH-EXCEPTION: retail calls SetProperty through the C++ interface (method loaded before the arguments).
    PC_DI_DEVICE_INTERFACE *input = (PC_DI_DEVICE_INTERFACE *)device;
    range.header.size = 24;
    range.header.header_size = 16;
    range.header.how = 1;
    range.minimum = -32768;
    range.maximum = 32767;
    range.header.object = offsetof(PC_DI_JOYSTATE2, x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rx);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, ry);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rz);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
}

NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

i32 NuKeyboardOwner::GetMouseCaps(i32 *axes, i32 *buttons) {
    if (mouse_axes != 0 && mouse_buttons != 0) {
        *axes = mouse_axes;
        *buttons = mouse_buttons;
        return 1;
    }
    *axes = 0;
    *buttons = 0;
    return 0;
}

// Native NuKeyboardOwner cohort, append to pc_input.cpp.
i32 NuKeyboardOwner::SetMouseCooperative(i32 value) {
    i32 previous = mouse_cooperative;
    if (previous == value) {
        return value;
    }
    mouse_cooperative = value;
    if (mouse != NULL) {
        mouse->Unacquire();
        if (value) {
            mouse->SetCooperativeLevel(PCInputInstance, 5);
        } else {
            mouse->SetCooperativeLevel(PCInputInstance, 6);
        }
        mouse->Acquire();
    }
    return previous;
}

void NuKeyboardOwner::SetMouseEnabled(u8 enabled) {
    mouse_enabled = enabled;
}

extern "C" {
    PC_DI_MOUSE_STATE PcMouseSamples[2] = {0};
    static i32 nu_keyboard_device_flags = 0;
    i8 PcMouseSampleIndex = 0;
}

const PC_DI_MOUSE_STATE *NuKeyboardOwner::PollMouse() {
    if ((nu_keyboard_device_flags & 1) || mouse == NULL || !mouse_enabled) {
        return NULL;
    }
    if (mouse->Poll() < 0) {
        mouse->Acquire();
        i32 old = mouse_cooperative;
        mouse_cooperative = old == 0;
        SetMouseCooperative(old);
        return NULL;
    }
    PcMouseSampleIndex ^= 1;
    mouse->GetDeviceState(20, &PcMouseSamples[PcMouseSampleIndex]);
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" {
    i32 dat_00824fb8 = 20;
}

extern "C" void fun_006d5860(void) {
}

extern "C" i32 fun_006d5870(void) {
    return dat_00824fb8;
}

extern "C" i32 fun_006d5880(void) {
    return dat_00824fb8;
}

extern "C" {
    u32 mbuttons = 0;
}

extern "C" void fun_006d5890(void) {
}

void NuMouseRead(void) {
}

u32 NuMouseReadButtons(void) {
    return mbuttons;
}

u32 PcMousePressedMask = 0;

extern "C" u32 PcMouseGetPressedMask(void) {
    return PcMousePressedMask;
}

extern "C" u32 NuMouseButtonDown(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & mbuttons;
    }
    return 0;
}

extern "C" u32 PcMouseButtonPressed(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & PcMousePressedMask;
    }
    return 0;
}

struct Unk00518df0View {
    u8 pad[0x66d0];
    i32 shutdown_state;
    void *ScalarDelete(u32 flags);
};

// from lb1 legogame/unk_0051e910.cpp
void *Unk00518df0View::ScalarDelete(u32 flags) {
    shutdown_state = 0;
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}

/* Add out-of-line definitions to existing pc_input.cpp. The actual global
   nu_keyboard_owner in data.cpp then uses genuine VC8 CRT construction/destruction. */
void NuKeyboardOwner::ScheduleRescan(f32 interval, i32 repetitions) {
    rescan_interval = interval;
    rescan_count = repetitions;
    rescan_timer = interval;
}

i32 NuKeyboardOwner::HasMouse() {
    return mouse != NULL;
}

i32 NuKeyboardOwner::HasDevice() {
    return device != NULL;
}

struct RsKeyboardVt {
    char p0[0x1c];
    i32(__stdcall *fn1c)(void *);
    char p1c[0x24 - 0x20];
    i32(__stdcall *fn24)(void *, i32, void *);
    char p28[0x64 - 0x28];
    i32(__stdcall *fn64)(void *);
};

struct RsKeyboard {
    RsKeyboardVt *methods;
};

struct Unk009d0888Obj {
    char p0[0x24];
    RsKeyboard *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fn00518e70();
};

extern u8 g_unk009cff58;
extern u8 g_nuKeyboardPages[0x200];
extern i8 g_nuKeyboardPageIndex;
extern i32 g_unk009cff90;
extern i32 g_unk009cff60;
extern i32 nu_keyboard_no_key_state;

// from lb1 legogame/unk_0051e910.cpp
u8 *Unk009d0888Obj::Fn00518e70() {
    i8 page_index;
    i32 i;
    i32 next_key_index;
    i32 pressed;

    poll_status = 0;
    if ((g_unk009cff58 & 2) == 0 && device != 0) {
        poll_status = 1;
        if (device->methods->fn64(device) < 0) {
            if (device->methods->fn1c(device) < 0) {
                memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
                return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
            }
            device->methods->fn64(device);
        }

        g_nuKeyboardPageIndex ^= 1;
        if (device->methods->fn24(device, 0x100, g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100) != 0) {
            memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
            return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
        }
        page_index = g_nuKeyboardPageIndex;
        g_unk009cff90 = nu_keyboard_key_index;
        next_key_index = 0;
        pressed = 0;
        for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
            if (g_nuKeyboardPages[page_index * 0x100 + i] != 0 && nu_keyboard_key_index != i) {
                next_key_index = i;
                break;
            }
        }

        if (g_unk009cff60 != 0) {
            --g_unk009cff60;
            if (next_key_index != 0) {
                g_unk009cff60 = 6;
            }
            memset(g_nuKeyboardPages + page_index * 0x100, 0, nu_keyboard_owner.key_count);
        } else if (next_key_index != 0) {
            nu_keyboard_key_index = next_key_index;
            pressed = 1;
        }
        if (!pressed && nu_keyboard_key_index != 0 && g_nuKeyboardPages[page_index * 0x100 + nu_keyboard_key_index] == 0) {
            nu_keyboard_key_index = 0;
        }
        if (nu_keyboard_key_index == 0) {
            nu_keyboard_no_key_state = 0;
        }
        return g_nuKeyboardPages + page_index * 0x100;
    }

    memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
    return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
}

void NuKeyboardOwner::fun_006d5940() {
}

extern "C" f32 PcMouseGetAccumulatedX(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[0];
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcMouseGetAccumulatedY(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[1];
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcMouseGetAccumulatedZ(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[2];
}

/* Eases the smoothed mouse axis towards the latest delta and returns it scaled, with a small dead zone. */
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
    f32 value = nu_input_state->mouse.delta[axis] - nu_input_state->mouse.smoothed[axis];
    value = value * 0.125 + nu_input_state->mouse.smoothed[axis];
    nu_input_state->mouse.smoothed[axis] = value;
    value = value * 4.0;
    if (PCInputFabs(value) < 0.01f) {
        value = 0.0f;
    }
    return value;
}

extern "C" f32 NuMouseReadXRel(void) {
    return NuMouseSmoothAxis(0);
}

extern "C" f32 NuMouseReadYRel(void) {
    return NuMouseSmoothAxis(1);
}

struct MouseSmoothView {
    char pad[0x6308];
    f32 accumulated[3];
    f32 delta[3];
    f32 smoothed[3];
};

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern InputRemapClass *g_inputRemap;

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadZRel(void) {
    return (f32)(nu_input_state->mouse.delta[2] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadXVel(void) {
    return (f32)(nu_input_state->mouse.delta[0] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadYVel(void) {
    return (f32)(nu_input_state->mouse.delta[1] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadZVel(void) {
    return (f32)(nu_input_state->mouse.delta[2] * -4.0);
}

struct Unk00519150MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseX(void) {
    return ((Unk00519150MouseRuntime *)g_inputRemap)->position_x;
}

struct Unk0051ee50MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseY(void) {
    return ((Unk0051ee50MouseRuntime *)g_inputRemap)->position_y;
}

extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
    nu_input_state->SetThresholds(threshold, motion, ramp);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputBindingKind(i32 device, i32 binding, i32 auxiliary, i32 auxiliary_port) {
    if (auxiliary != 0) {
        return ((PC_INPUT_RUNTIME *)g_inputRemap)->auxiliary_bindings[auxiliary_port][binding].kind;
    }
    return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].bindings[binding].kind;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PcInputForward00519260(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g, char *h) {
    return ((PC_INPUT_RUNTIME *)g_inputRemap)->ButtonName(a, b, c, d, e, f, g, h);
}

// saga-pc PC_INPUT_RUNTIME (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingBinding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct AssignBindingDevice {
    char pad0[0x6e];
    AssignBindingBinding bindings[32];
    char pad0ee[0x17c - 0x6e - 0x80];
};

struct AssignBindingCommand {
    i8 active;
    i8 axis;
    i8 button;
    u8 unknown_03;
    u16 value;
};

struct Fwd521f40View {
    u8 gap0[0x4e2c - 0x0];
    AssignBindingDevice devices[14];
    u8 pad62f4[0x635c - 0x62f4];
    AssignBindingBinding auxiliary_bindings[4][32];
    u8 pad655c[0x66dc - 0x655c];
    AssignBindingCommand commands[32];
    void AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_button;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, NULL, NULL, &command_button, NULL);
        if (command_button == button) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank,
                                         u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_active;
    i32 command_axis;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, &command_active, &command_axis, NULL, NULL);
        if (command_axis == axis && command_active == active) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputClearBindings(i32 device, i32 auxiliary, i32 auxiliary_port) {
    PC_INPUT_BINDING *bindings;
    if (auxiliary != 0) {
        bindings = ((PC_INPUT_RUNTIME *)g_inputRemap)->auxiliary_bindings[auxiliary_port];
    } else {
        if (device < 0) {
            return;
        }
        bindings = ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].bindings;
    }
    for (i32 i = 0; i < 32; ++i) {
        bindings[i].kind = 0;
        bindings[i].value = 0;
    }
}

extern "C" i32 PcInputHasBinding(i32 port, i32 kind, i32 value) {
    return nu_input_state->HasBinding(port, kind, value);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputDevicePresent(i32 device) {
    if (device >= 0) {
        return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].kind != 0;
    }
    return 0;
}

extern "C" void PcInputCopyBindings(i32 port, i32 to_auxiliary, i32 bank) {
    nu_input_state->CopyBindings(port, to_auxiliary, bank);
}

struct Unk00519460MouseRuntime {
    u8 pad0[0x6300 - 0x0];
    f32 motion_x;
    f32 motion_y;
    f32 motion_z;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputResetMouseMotion(void) {
    Unk00519460MouseRuntime *runtime = (Unk00519460MouseRuntime *)g_inputRemap;
    runtime->motion_z = 0.0f;
    runtime->motion_y = 0.0f;
    runtime->motion_x = 0.0f;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse2(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
    i32 port = NuPadGetPort(player);
    return port >= 10 && port <= 13;
}

extern "C" void PcInputSetStateInitializedCallback(void (*callback)(PC_INPUT_RUNTIME *)) {
    PcInputStateInitializedCallback = callback;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAuxiliaryMasks(u32 *buttons, u32 *axes, i32 bank) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    u32 button_mask = 0;
    u32 axis_mask = 0;
    for (i32 action = 0; action < 32; ++action) {
        i32 active;
        i32 axis;
        i32 button;
        if (((PC_INPUT_RUNTIME_CMDVIEW *)runtime)->GetCommand(action, &active, &axis, &button, NULL) && active != 0 &&
            runtime->auxiliary_bindings[bank][action].kind != 0) {
            if (button >= 0) {
                button_mask |= 1 << button;
            }
            if (axis >= 0) {
                axis_mask |= 1 << axis;
            }
        }
    }
    *buttons = button_mask;
    *axes = axis_mask;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" u32 PcInputAuxiliaryActionMask(i32 bank) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    u32 mask = 0;
    for (i32 action = 0; action < 32; ++action) {
        i32 active;
        if (((PC_INPUT_RUNTIME_CMDVIEW *)runtime)->GetCommand(action, &active, 0, 0, 0) && active != 0 &&
            runtime->auxiliary_bindings[bank][action].kind != 0) {
            mask |= 1 << action;
        }
    }
    return mask;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
    i32 action;
    i32 active;
    i32 axis;
    i32 button;
    i32 value;
    if (buttons == 0 && axes == 0) {
        return -2;
    }
    if (buttons != 0 && axes != 0) {
        return -3;
    }
    if (buttons != 0) {
        for (action = 0; action < 32; ++action) {
            if (((PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap)->GetCommand(action, &active, &axis, &button, &value) && button >= 0 &&
                (buttons & (1 << button))) {
                if (buttons & ~(1 << button)) {
                    return -4;
                }
                return action;
            }
        }
    } else {
        for (action = 0; action < 32; ++action) {
            i32 a = -1;
            if ((u32)action <= 0x1f) {
                a = *((i8 *)g_inputRemap + 0x66dd + action * 6);
            }
            if (a >= 0 && (axes & (1 << a))) {
                if (axes & ~(1 << a)) {
                    return -5;
                }
                return action;
            }
        }
    }
    return -1;
}

extern "C" i32 GamePadReadBackend(FRAME_PAD *pad, i32 ignored) {
    return NuPadRead(pad);
}

extern "C" void fun_006d6030(void) {
}

extern "C" i32 fun_006d6040(void) {
    return 0;
}

extern "C" i32 fun_006d6050(void) {
    return 0;
}

extern "C" PC_DI_MOUSE_STATE *PcMouseCurrentSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" PC_DI_MOUSE_STATE *PcMousePreviousSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

extern "C" i32 NuPad_Interface_GetMaxDevices(void) {
    return 14;
}

extern "C" void NuPadOpenPS(FRAME_PAD *pad) {
    pad->flags |= 4;
}

extern "C" void fun_006d60c0(void) {
}

extern "C" void NuPadClosePS(FRAME_PAD *pad) {
    pad->flags &= ~4;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputGetDeadzone(i32 port) {
    if ((u32)(port - 10) <= 3) {
        return 0;
    }
    return nu_input_state->devices[port].deadzone;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) > 3) {
        device->deadzone = value;
    } else {
        device->deadzone = 0;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) <= 3) {
        device->alternate_deadzone = value;
    } else {
        device->alternate_deadzone = 0;
    }
}

void NuPadInitPS(void) {
}

struct PadMotorView {
    char pad[0x20];
    i32 left_trigger;
    i16 right_trigger;
};

struct XVIB {
    u16 left;
    u16 right;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk00519860(i32 port, i32 motor0, i32 motor1) {
    PadMotorView *device = (PadMotorView *)((u8 *)g_inputRemap + 0x4e2c) + 0 * port;
    device = (PadMotorView *)((u8 *)g_inputRemap + (u32)port * 0x17c + 0x4e2c);
    if (port >= 0 && port < 4) {
        XVIB vibration;
        vibration.left = device->left_trigger * motor1 / 256;
        if (motor0 != 0) {
            motor0 = 1;
        }
        vibration.right = device->right_trigger * motor0;
        XInputSetState(port, (XINPUT_VIBRATION *)&vibration);
    }
}

// name is a pairing hint (saga-pc-guess): verify
i32 PcInputPlayerOnPadPort(i32 player) {
    return (u32)NuPadGetPort(player) <= 3u;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputKeyboardDeadzone(void) {
    return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[10].alternate_deadzone;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetKeyboardDeadzone(i32 value) {
    if (value < 1) {
        value = 1;
    } else if (value > 10) {
        value = 10;
    }
    ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[10].alternate_deadzone = value;
}

void Unk_00519930(void) {
}

void Unk_00519960(void) {
}

extern i32 g_unk009cb38c;

extern f32 FmvOverlayTimer;

extern i32 nu_keyboard_no_key_state;

extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
    if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
        return 0;
    }
    if (nu_keyboard_no_key_state == 0) {
        FmvOverlayTimer = 0.5f;
        nu_keyboard_no_key_state = 1;
        return 1;
    }
    FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
    if (FmvOverlayTimer <= 0.0f) {
        FmvOverlayTimer += 0.125;
        if (FmvOverlayTimer <= 0.0f) {
            FmvOverlayTimer = 0.0f;
        }
        return 1;
    }
    return 0;
}

static i8 g_nuKeyboardPageIndex = 0;

static u8 g_nuKeyboardPages[0x200] = {0};

extern "C" i32 NuKeyboard(i32 key) {
    return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

extern "C" i32 NuKeyboard_db(i32 key) {
    i32 page = g_nuKeyboardPageIndex;
    u8 current = g_nuKeyboardPages[(page << 8) + key];
    if (current != 0 && (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
        return 1;
    }
    return 0;
}

i32 Unk_00519a80(void) {
    return g_unk009cb38c;
}

extern i32 nu_keyboard_key_index;

i32 Unk_00519a90(void) {
    return nu_keyboard_key_index;
}

static i32 PcKeyboardPressedKey = 0;

struct Unk009cbc88Obj {
    char p0[0x24];
    RsKeyboard *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fnlb1x_51e_b90();
};

extern Unk009cbc88Obj g_unk009cbc88;

static i32 PcKeyboardHeldKey = 0;

static i32 PcKeyboardPreviousKey = 0;

void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
    i8 page = g_nuKeyboardPageIndex;
    i32 i;
    PcKeyboardPreviousKey = PcKeyboardHeldKey;
    if (g_nuKeyboardPages[page * 0x100 + PcKeyboardHeldKey] == 0) {
        PcKeyboardHeldKey = 0;
    }
    for (i = 0; i < g_unk009cbc88.key_count; ++i) {
        if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[page * 0x100 + i] != 0 && i != PcKeyboardPreviousKey) {
            PcKeyboardHeldKey = i;
            break;
        }
    }
    PcKeyboardPressedKey = PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
    if (shift != NULL) {
        *shift = g_nuKeyboardPages[page * 0x100 + 0x2a] != 0 || g_nuKeyboardPages[page * 0x100 + 0x36] != 0;
    }
    if (key != NULL) {
        *key = PcKeyboardHeldKey;
    }
    if (pressed != NULL) {
        *pressed = PcKeyboardPressedKey;
    }
    *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// name is a pairing hint (saga-pc-guess): verify
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
    if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
        PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
        PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
        PcKeyQueueTail = PcKeyQueueTail + 1;
        return 1;
    }
    return 0;
}

//  from saga-pc nu2api/PCInput.cpp
extern "C" void PcKeyUp(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 0;
}

extern "C" void NuKeyboardEnableAllDevices(void) {
    nu_keyboard_device_flags = 7;
}

extern "C" void NuKeyboardEnableKeyboardMouse(void) {
    nu_keyboard_device_flags = 3;
}

extern "C" void NuKeyboardDisableDevices(void) {
    nu_keyboard_device_flags = 0;
}

extern "C" {
    i8 TextInputLastDeviceIndex = 0;

    void PcInput_SetCtrlStringPlayer(i32 device) {
        TextInputLastDeviceIndex = (i8)device;
    }

    i32 PcInput_GetCtrlStringPlayer(void) {
        return TextInputLastDeviceIndex;
    }
}

extern "C" void PcKeyDown(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 1;
    i32 modifiers = 0;
    if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
        modifiers = 1;
    }
    if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
        modifiers |= 2;
    }
    if (PcPressedScanCodes[184]) {
        modifiers |= 4;
    }
    switch (scan_code) {
        case 0x1d:
        case 0x2a:
        case 0x36:
        case 0x38:
        case 0x9d:
        case 0xb8:
            return;
    }
    QueueKeyPress(scan_code, modifiers);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void TextInputSetKeyboardOverride(i32 value) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    if (value != runtime->keyboard_ui_override) {
        g_unk009cb360 = 6;
    }
    runtime->keyboard_ui_override = value;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputPadButtonName(i32 player, i32 button, char *destination, i32, i32, i32 use_callback, i32 alternate_labels,
                                    char *delimiters) {
    InputRemapClass *manager = (InputRemapClass *)g_inputRemap;
    i32 port = NuPadGetPort(player);
    return manager->MakeCtrlStringEx(port, button, destination, 0, 0, use_callback, alternate_labels, delimiters);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInputSuppressKeyOne(u8 key) {
    ((u8 *)g_inputRemap)[0x4e0a] = key;
}

extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPow(2.0f, time);
}

extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
    i32 current = *value;
    f32 step = (target - current) * rate;
    step += current;
    *value = step;
}

extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
    target -= *value;
    target *= rate;
    *value += target;
}

extern "C" {
    f32 PcMouseInterpolation = 0;
}

void PcMouseUpdateInterpolation(void) {
    f32 elapsed = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, (f32)(elapsed * 4.0));
}

extern "C" f32 NuPow(f32 x, f32 y);

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ApplyMouseAxis(PC_INPUT_SAMPLE *sample) {
    (void)NuTimeGetFrameTime();
    f32 goal = 0.0f;
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    f32 x = (f32)(runtime->mouse.delta[0] * -4.0);
    f32 y = (f32)(runtime->mouse.delta[1] * -4.0);
    f32 square = x * x + y * y;
    if (square > 100000.0f) {
        PcMouseTargetAngle = NuAtan2D(x, y);
        i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
        if (difference > 32768) {
            PcMouseCurrentAngle += 65536;
        } else if (difference < -32768) {
            PcMouseCurrentAngle -= 65536;
        }
    }
    f32 frame_time = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, frame_time * 4.0);
    i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    f32 movement = PcMouseInterpolation * (f32)difference;
    f32 angle = movement + (f32)PcMouseCurrentAngle;
    PcMouseCurrentAngle = (i32)angle;
    difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    if (difference > 32768) {
        difference -= 65536;
    } else if (difference < -32768) {
        difference += 65536;
    }
    if (abs(difference) > 100) {
        goal = 0.3f;
    }
    if (sample->analog[1] < 112) {
        goal = 0.7f;
    }
    if (sample->analog[1] > 144) {
        goal = 1.0f;
    }
    f32 radius_delta = goal - PcMouseRadius;
    radius_delta *= PcMouseInterpolation;
    PcMouseRadius += radius_delta;
    i32 cosine_angle = PcMouseCurrentAngle + 16384;
    i32 sine_angle = PcMouseCurrentAngle;
    f32 fx = -NuSinApprox(cosine_angle) * PcMouseRadius;
    fx += 1.0;
    f32 scaled_x;
    f32 *px = &scaled_x;
    *px = (f32)(fx * 127.5);
    f32 fy = -NuSinApprox(sine_angle) * PcMouseRadius;
    fy += 1.0;
    f32 scaled_y = (f32)(fy * 127.5);
    sample->analog[0] = (u8)(i32)scaled_y;
    sample->analog[1] = (u8)(i32)scaled_x;
}

extern "C" {
    volatile u8 PcKeyQueueHead = 0;
    volatile u8 PcKeyQueueTail = 0;
    volatile u8 PcKeyQueueScanCodes[256] = {0};
    volatile u8 PcKeyQueueModifiers[256] = {0};
}

void Unk_0051a220(void) {
}

void PcInput_Call0051a230(i32 a, i32 b) {
    nu_input_state->ResolveAuxiliaryConflicts(a, b);
}

struct PC_INPUT_BANKBIND {
    u8 kind;
    u8 pad1;
    u16 value;
};

struct PC_INPUT_RUNTIME_BANKVIEW {
    u8 pad0[0x635c - 0x0];
    PC_INPUT_BANKBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void FUN_0051a250(i32 bank, i32 bank_count) {
    ((PC_INPUT_RUNTIME_BANKVIEW *)g_inputRemap)->ClearOtherBankConflicts(bank, bank_count);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetMouseField(i32 value) {
    *(i32 *)((u8 *)g_inputRemap + 0x6358) = value;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
    if (port < 10) {
        return port;
    }
    if (port >= 14) {
        return port;
    }
    if (slot != *(i32 *)((u8 *)g_inputRemap + 0x657c)) {
        port++;
    }
    if (slot >= 0) {
        port += slot * 2;
    }
    return port;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetCapturedPort(i32 port) {
    *(i32 *)((u8 *)g_inputRemap + 0x657c) = port;
}

// from lb1 legogame/unk_0051e910.cpp
// (PCInput.h)
extern "C" i32 PcInputCapturedPort(void) {
    return *(i32 *)((u8 *)g_inputRemap + 0x657c);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk0051a2f0(void) {
    u8 *keyboard = (u8 *)g_inputRemap + 0x5d2c;
    for (i32 i = 4; i != 0; i--) {
        *keyboard = 0;
        keyboard += 0x17c;
    }
}

struct NuKbRecView {
    u8 active;
    char pad[0x17b];
};

struct NuKeyboardActionState {
    u8 pad0[0x4e54 - 0x0];
    NuKbRecView records[14];
    u8 pad631c[0x657c - 0x631c];
    i32 fallback_action;
};

// from lb1 legogame/unk_0051e910.cpp
void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
    NuKeyboardActionState *state;
    i32 i;
    i32 recognized;

    state = (NuKeyboardActionState *)g_inputRemap;
    recognized = 0;
    for (i = 0; i < count; ++i) {
        i32 key;
        key = keys[i];
        if ((u32)(key - 10) <= 3) {
            recognized = 1;
            state->records[key].active = 1;
        }
    }
    if (!recognized) {
        i32 key = 10;
        if (state->fallback_action != 0) {
            key = 11;
        }
        state->records[key].active = 1;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetBlockedKeys(const char *keys) {
    char *blocked = (char *)g_inputRemap + 0x4e0b;
    *blocked = 0;
    if (keys != NULL) {
        NuStrCpy(blocked, keys);
    }
}

struct PC_INPUT_AVAILBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_AVAILVIEW {
    u8 pad0[0x4e13 - 0x0];
    char blocked_keys[0x6358 - 0x4e13];
    u8 pad6358[0x635c - 0x6358];
    PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    return ((PC_INPUT_RUNTIME_AVAILVIEW *)g_inputRemap)->BindingAvailable(bank, bank_count, kind, value);
}

extern "C" i32 NuKeyGet(u32 *modifiers) {
    i32 scan_code;
    if (PcKeyQueueTail != PcKeyQueueHead) {
        scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
        if (modifiers != NULL) {
            *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
        }
        PcKeyQueueHead = PcKeyQueueHead + 1;
        return scan_code;
    }
    return -1;
}

extern "C" void NuKeyFlush(void) {
    PcKeyQueueHead = PcKeyQueueTail;
}

void PC_INPUT_RUNTIME::WriteConfigText(const char *directory, PC_INPUT_CONFIG *config) {
    char name[64];
    char path[1024];
    char text[2048];
    if (!config->name[0]) {
        return;
    }
    SanitizeConfigName(config->name, name);
    sprintf(path, "%s%s_v%d.txt", directory, name, config->key);
    FILE *file = PcOpenPlatformFile(path, "", 0, "w");
    if (file != NULL) {
        FormatConfigText(text, config);
        i32 length = NuStrLen(text);
        fwrite(text, length, 1, file);
        fclose(file);
    }
}

void PC_INPUT_RUNTIME::ExportPortConfig(i32 port, PC_INPUT_CONFIG *config) {
    ExportConfig(port, config, 0, 0, 0);
}

PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindPortConfig(u8 mask, i32 port) {
    return FindConfig(mask, port, 0);
}

void PC_INPUT_RUNTIME::InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback) {
    PC_INPUT_CONFIG *config = FindConfig(mask, port, key);
    if (config == NULL) {
        if (!fallback) {
            return;
        }
        config = FindConfig(mask, port, -1);
        if (config == NULL) {
            return;
        }
    }
    InstallConfig(config, port, config->key, auxiliary, auxiliary_port);
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::SelectConfiguration(i32 port, i32 key, i32 auxiliary_index) {
    PC_INPUT_CONFIG *config = NULL;
    i32 search_key = key;
    for (i32 attempt = 0; attempt < 4; ++attempt) {
        config = FindConfig(3, port, search_key);
        if (config != NULL) {
            break;
        }
        if (++search_key == 4) {
            search_key = 0;
        }
    }
    InstallConfig(config, port, key, auxiliary_index >= 0, auxiliary_index);
    if (auxiliary_index >= 0 && (u32)(port - 10) <= 3) {
        i32 ports[4];
        for (i32 device = 0; device < 4; ++device) {
            ports[device] = NuPadGetPort(device);
        }
        if (ResolveAuxiliaryConflicts(auxiliary_index, 4)) {
            config = NULL;
        }
    }
    return config != NULL;
}

struct Unk0051a640View {
    u8 Fn(i32 port, i32 player_index);
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
u8 Unk0051a640View::Fn(i32 port, i32 player_index) {
    char *base = (char *)this;
    i32 ports[4];
    for (i32 bank = 0; bank < 4; ++bank) {
        if (bank == player_index) {
            continue;
        }
        i32 linked_port = ports[bank] = NuPadGetPort(bank);
        if (linked_port < 0) {
            continue;
        }
        *(i32 *)(base + 0x655c + bank * 4) = linked_port;
        PCByteCopy(base + 0x635c + bank * 0x80, base + 0x4e9a + linked_port * 0x17c, 0x80);
    }
    PC_INPUT_RUNTIME *v = (PC_INPUT_RUNTIME *)this;
    PC_INPUT_CONFIG *config = NULL;
    ports[player_index] = port;
    i32 search_key = player_index;
    for (i32 attempt = 0; attempt < 4; ++attempt) {
        config = v->FindConfig(3, port, search_key);
        if (config != NULL) {
            break;
        }
        if (++search_key == 4) {
            search_key = 0;
        }
    }
    if (config == NULL) {
        return 0;
    }
    v->InstallConfig(config, port, player_index, 1, player_index);
    return v->ResolveAuxiliaryConflicts(player_index, 4) ? 0 : 1;
}

i32 PC_INPUT_RUNTIME::SelectConfigurationKey(i32 key, i32 port) {
    return SelectConfiguration(port, key, key);
}

extern "C" f32 PcInputAspectRatio(void);
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::UpdateMouse() {
    if (!(nu_keyboard_device_flags & 1) && !mouse_polled) {
        i32 button_count = nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons ? nu_keyboard_owner.mouse_buttons : 0;
        mouse_polled = 1;
        const PC_DI_MOUSE_STATE *state = nu_keyboard_owner.PollMouse();
        mouse.previous[0] = mouse.current[0];
        mouse.previous[1] = mouse.current[1];
        mouse.previous[2] = mouse.current[2];
        if (state != NULL) {
            f32 multiplier = (f32)devices[10].alternate_deadzone * 2.0f;
            multiplier *= multiplier;
            mouse.current[0] = state->axes[0];
            mouse.current[1] = state->axes[1];
            mouse.current[2] = state->axes[2];
            if (first_mouse) {
                first_mouse = 0;
                mouse.accumulated[0] = 0;
                mouse.previous[0] = mouse.current[0];
                mouse.accumulated[1] = 0;
                mouse.previous[1] = mouse.current[1];
                mouse.accumulated[2] = 0;
                mouse.previous[2] = mouse.current[2];
                mouse.position[0] = 0.5f;
                mouse.position[1] = 0.5f;
            }
            f32 change = mouse.current[0] - mouse.previous[0];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[0] = multiplier * change;
            change = mouse.current[1] - mouse.previous[1];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[1] = multiplier * change;
            change = mouse.current[2] - mouse.previous[2];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[2] = change;
            mouse.accumulated[0] += mouse.delta[0] * 0.00390625;
            mouse.accumulated[1] += mouse.delta[1] * 0.00390625;
            mouse.accumulated[2] += mouse.delta[2];
            f32 reciprocal = 1.0f / PcInputAspectRatio();
            mouse.position[0] += mouse.delta[0] * reciprocal * 7.62939453125e-6;
            mouse.position[1] += mouse.delta[1] * 7.62939453125e-6;
            if (mouse.position[0] < 0.0f) {
                mouse.position[0] = 0.0f;
            } else if (mouse.position[0] > 1.0f) {
                mouse.position[0] = 1.0f;
            }
            if (mouse.position[1] < 0.0f) {
                mouse.position[1] = 0.0f;
            } else if (mouse.position[1] > 1.0f) {
                mouse.position[1] = 1.0f;
            }
            u32 previous = mbuttons;
            mbuttons = 0;
            for (i32 button = 0; button < button_count; ++button) {
                if (mouse.buttons[button]) {
                    mbuttons |= 1 << button;
                }
            }
            PcMousePressedMask = (mbuttons ^ previous) & mbuttons;
            memset(mouse.buttons, 0, 8);
            PCByteCopy(mouse.buttons, state->buttons, button_count);
            return 1;
        }
        memset(mouse.buttons, 0, sizeof(mouse.buttons));
        mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = mouse.delta[0] = mouse.delta[1] = mouse.delta[2] = 0.0f;
        mouse.previous[0] = mouse.current[0];
        mouse.previous[1] = mouse.current[1];
        mouse.previous[2] = mouse.current[2];
    }
    return 0;
}

// from lb1 legogame/unk_0051e910.cpp
u32 PC_INPUT_RUNTIME::MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit) {
    if (key >= 0 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + key]) {
        buttons |= bit;
    }
    if (mouse_button >= 0 && mouse.buttons[mouse_button]) {
        buttons |= bit;
    }
    if (axis >= 0) {
        if ((direction > 0 && mouse.delta[axis] > 0.0f) || (direction < 0 && mouse.delta[axis] < 0.0f)) {
            buttons |= bit;
        }
    }
    return buttons;
}

extern char g_pcInputName[];

class InputRemapClass;

// static in saga-pc too; also used by the PCSettingsManager code further down
static InputRemapClass *g_inputRemap = 0;

extern "C" char *TextInputActionLabel(int pad, int ctrl, int a3, int a4) {
    g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
    return g_pcInputName;
}

extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
    InputRemapClass *remap = g_inputRemap;
    if (pad < 0) {
        pad = 0;
    }
    pad = NuPadGetPort(pad);
    if (ctrl >= 0) {
        return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
    }
    *out = 0;
    return 0;
}

extern "C" u8 PcInput_SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
    return nu_input_state->SelectConfiguration(port, key, auxiliary_index);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInput_Call520220(i32 a, i32 b) {
    ((Unk0051a640View *)g_inputRemap)->Fn(a, b);
}

i32 PC_INPUT_RUNTIME::HasConfig(i32 port, u8 mask) {
    return FindConfig(mask, port, 0) != NULL;
}

struct Unk522be0View {
    void FUN_0051b610(KNOWNJOYPADMAPPINGS *records, i32 count, char *directory);
};

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool ssaoenabled;
    u8 f475;
    bool allow_vendor_extensions;
    u8 f477;
    u8 f478;
    PCSettingsManager();
    void FUN_00524140();
    void FUN_00524330();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_00524d80(const char *a, bool b, u8 c);
    void FUN_00524df0();
    static void xReadFileVersion(nufpar_s *parser);
    static void xReadScreenWidth(nufpar_s *parser);
    static void xReadScreenHeight(nufpar_s *parser);
    static void xReadWindowWidth(nufpar_s *parser);
    static void xReadWindowHeight(nufpar_s *parser);
    static void xReadWindowLeft(nufpar_s *parser);
    static void xReadWindowTop(nufpar_s *parser);
    static void xReadScreenRefreshRate(nufpar_s *parser);
    static void xReadVerticalSync(nufpar_s *parser);
    static void xReadFSAA(nufpar_s *parser);
    static void xReadWidescreen(nufpar_s *parser);
    static void xReadTextureQuality(nufpar_s *parser);
    static void xReadForceMultithreadedD3D(nufpar_s *parser);
    static void xReadIgnoreVendorPresets(nufpar_s *parser);
    static void xReadSFXVolume(nufpar_s *parser);
    static void xReadMusicVolume(nufpar_s *parser);
    static void xReadMasterVolume(nufpar_s *parser);
    static void xReadMusicEnabled(nufpar_s *parser);
    static void xReadMouseSensitivity(nufpar_s *parser);
    static void xReadInvertY(nufpar_s *parser);
    static void xReadVibration(nufpar_s *parser);
    static void xReadBloomEnabled(nufpar_s *parser);
    static void xReadDofEnabled(nufpar_s *parser);
    static void xReadDesiredShadowMethod(nufpar_s *parser);
    static void xReadShadowsEnabled(nufpar_s *parser);
    static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
    static void xReadSpeedBlurEnabled(nufpar_s *parser);
    static void xReadProcessColourEnabled(nufpar_s *parser);
    static void xReadEdgeAAEnabled(nufpar_s *parser);
    static void xReadSSAOEnabled(nufpar_s *parser);
    static void xReadAllowVendorExtensions(nufpar_s *parser);
    static void xReadUseHires(nufpar_s *parser);
    static void xReadUseHiresPending(nufpar_s *parser);
    static void xReadForceShaderModel(nufpar_s *parser);
};

extern PCSettingsManager g_PCSettings;
extern u8 g_unk009cff50;

void PC_INPUT_RUNTIME::SaveConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    WriteConfiguration(primary, 64, directory);
}

struct BindCfgView {
    u8 pad0[0x6578 - 0x0];
    i32 preferred_key;
    void BindPreferredConfig(i32 mask, i32 port);
};

// from lb1 legogame/unk_0051e910.cpp
void BindCfgView::BindPreferredConfig(i32 mask, i32 port) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)this;
    PC_INPUT_CONFIG *config = runtime->FindConfig((u8)mask, port, preferred_key);
    if (!config) {
        config = runtime->FindConfig((u8)mask, port, -1);
    }
    if (config) {
        runtime->InstallConfig(config, port, config->key, 0, 0);
    }
}

struct DiInstance {
    u32 size;
    GUID instance;
    GUID product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
};

struct DiCaps {
    u32 size;
    u32 flags;
    u32 device_type;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 rest[5];
};

// IDirectInputDevice8A and IDirectInput8A, in vtable order.
struct DiDevice {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall GetCapabilities(DiCaps *caps) = 0;
    virtual i32 __stdcall EnumObjects(void *callback, void *ref, u32 flags) = 0;
    virtual i32 __stdcall GetProperty(const GUID &property, void *header) = 0;
    virtual i32 __stdcall SetProperty(const GUID &property, const void *header) = 0;
    virtual i32 __stdcall Acquire() = 0;
    virtual i32 __stdcall Unacquire() = 0;
    virtual i32 __stdcall GetDeviceState(u32 size, void *data) = 0;
    virtual i32 __stdcall GetDeviceData(u32 size, void *data, u32 *count, u32 flags) = 0;
    virtual i32 __stdcall SetDataFormat(const void *format) = 0;
    virtual i32 __stdcall SetEventNotification(void *event) = 0;
    virtual i32 __stdcall SetCooperativeLevel(void *window, u32 flags) = 0;
};

extern i32 PcInputSelectedPort;
extern i32 PcXInputDeviceCount;
void NuMemCpy(void *destination, const void *source, u32 count);

struct XICapsView {
    char pad0[4];
    u16 buttons;
    char pad1[10];
    u16 motor_left;
    u16 motor_right;
};

struct XIRecordView {
    char pad0[8];
    u32 Data1;
    char pad1[0x18 - 0xc];
    i16 button_count;
    u8 axis_count;
    u8 pov_count;
    char pad2[4];
    u32 left_trigger;
    u32 right_trigger;
};

struct XIRuntimeView {
    void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
    void FUN_0051da90(i16 *x, i16 *y);
};

struct DiFactory {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall CreateDevice(const GUID &guid, DiDevice **device, void *outer) = 0;
};
struct _DIDATAFORMAT;
extern "C" const struct _DIDATAFORMAT c_dfDIJoystick2;
extern HWND g_hwnd;
extern "C" const GUID GUID_SysKeyboard;
extern "C" const struct _DIDATAFORMAT c_dfDIKeyboard;

i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

struct RsCom;

struct RsVt {
    char p0[8];
    void(__stdcall *release)(RsCom *);
    char p1[0x10 - 0xc];
    void(__stdcall *enum_devices)(RsCom *, u32, void *, void *, u32);
    char p2[0x20 - 0x14];
    void(__stdcall *unacquire)(RsCom *);
};

struct RsCom {
    RsVt *methods;
};

struct RsOwner {
    char p0[0xc];
    i32 device_count;
    char p1[0x30 - 0x10];
    RsCom *factory;
    void RescanDevices();
};

struct RsDevice {
    i32 kind;
    RsCom *device;
    u8 pad8[0x29 - 0x8];
    u8 config_dirty;
    char p3[2];
    u8 capabilities_valid;
    char p2[0x17c - 0x2e];
    u8 pad17b[0x17c - 0x17b];
};

struct RsRuntime {
    u8 pad0[0x4e2c - 0x0];
    RsDevice devices[14];
};

// from lb1 legogame/unk_0051e910.cpp
void RsOwner::RescanDevices() {
    RsDevice *devices = ((RsRuntime *)g_inputRemap)->devices;
    RsRuntime *runtime = (RsRuntime *)g_inputRemap;
    device_count = 0;
    PcXInputDeviceCount = 0;
    for (i32 port = 0; port < 4; ++port) {
        u32 caps[5];
        RsDevice *record = &devices[port];
        if (XInputGetCapabilities(port, 1, (XINPUT_CAPABILITIES *)caps) == 0) {
            record->capabilities_valid = 1;
            ((XIRuntimeView *)runtime)->InitXInputCaps((XICapsView *)caps, (XIRecordView *)record);
            record->config_dirty = 1;
            ++device_count;
        } else {
            record->kind = 0;
            record->capabilities_valid = 0;
            record->device = NULL;
        }
    }
    for (i32 port = 4; port < 10; ++port) {
        RsDevice *record = &devices[port];
        if (record->device != NULL) {
            record->device->methods->unacquire(record->device);
            if (record->device != NULL) {
                record->device->methods->release(record->device);
                record->device = NULL;
            }
        }
        record->kind = 0;
        record->capabilities_valid = 0;
    }
    if (((RsCom *)nu_keyboard_owner.device) != NULL) {
        ((RsCom *)nu_keyboard_owner.device)->methods->unacquire(((RsCom *)nu_keyboard_owner.device));
        if (((RsCom *)nu_keyboard_owner.device) != NULL) {
            ((RsCom *)nu_keyboard_owner.device)->methods->release(((RsCom *)nu_keyboard_owner.device));
            nu_keyboard_owner.device = NULL;
        }
        for (i32 port = 10; port < 14; ++port) {
            devices[port].device = NULL;
            devices[port].kind = 0;
            devices[port].capabilities_valid = 0;
        }
    }
    RsCom *f = factory;
    device_count = 0;
    PcXInputDeviceCount = 0;
    f->methods->enum_devices(f, 3, DIEnumDevicesCallback, NULL, 1);
    f = factory;
    f->methods->enum_devices(f, 2, DIEnumDevicesCallback, NULL, 1);
    f = factory;
    f->methods->enum_devices(f, 4, DIEnumDevicesCallback, NULL, 1);
}

extern "C" void PcInputSavePlayerConfig(i32 player) {
    PC_INPUT_RUNTIME *state = nu_input_state;
    PC_INPUT_CONFIG config;
    i32 port = NuPadGetPort(player);
    state->ExportConfig(port, &config, 0, 0, 0);
    state->PromoteConfig(state->primary, 64, &config);
    state->SaveConfiguration();
}

struct PadAutoCfgRuntime {
    u8 gap0[0x4e2c - 0x0];

    struct Dev {
        i32 kind;
        char pad4[0x28 - 4];
        u8 action_keys_active;
        char pad29[0x17c - 0x29];
    } devices[14];

    u8 pad62f4[0x6578 - 0x62f4];
    i32 preferred_key;
    void AutoConfigurePads(i32 count);
};

void NuPadSetConnected(int pad, char connected);

extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                i32 *flags) {
    if (nu_input_state != NULL) {
        return nu_input_state->ReadSample(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
