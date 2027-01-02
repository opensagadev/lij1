// legogame/unk_00652470.cpp: ported from lb1.
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/game_types.h"

#include <stddef.h>

#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legogame/worldmapdefaults.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk0093af64 = 40;
f32 g_unk0093b0e8 = 0.12f;
f32 g_unk0093b0ec = 1.0f;
i32 PS2_VCNTR_X = 320;
i32 PS2_VCNTR_Y = 240;
i32 g_unk0093b108 = 1;

extern char *fullslotname(i32);
extern "C" i32 saveload_slotcode[6];
// Defined here: PCSaveSlot only matches when the array is not extern.
i32 saveload_slotused[6] = {0};

#include <string.h>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
extern char g_saveGameName[];

inline VuVec &VuVec::operator=(const VuVec &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    return *this;
}

inline VuVec &VuVec::operator*=(f32 scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
}

inline VuVec &VuVec::operator+=(const VuVec &other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

inline VuVec &VuVec::operator-=(const VuVec &other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

inline VuVec VuVec::operator*(f32 scale) const {
    VuVec product;
    product.x = x * scale;
    product.y = y * scale;
    product.z = z * scale;
    return product;
}

inline VuVec VuVec::operator+(const VuVec &other) const {
    VuVec sum;
    sum.x = x + other.x;
    sum.y = y + other.y;
    sum.z = z + other.z;
    return sum;
}

inline VuVec VuVec::operator-(const VuVec &other) const {
    VuVec difference;
    difference.x = x - other.x;
    difference.y = y - other.y;
    difference.z = z - other.z;
    return difference;
}

#include "legogame/worldmapbase.h"

void FUN_006cc500(i32 type, i32 format, numtl_s *mtl);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, numtl_s *mtl);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" i32 NuRndrBeginScene(i32 flags);
extern "C" void NuRndrEndScene(void);
struct nucamera_s;
nucamera_s *NuCameraGetAxes(void);
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

static i16 g_unk0093b024 = 1;
static f32 g_unk0093b0f0 = 1.4f;
static f32 g_unk0093b0f4 = 0.5f;

struct Depth_0064fb80 {
    u8 pad0[0x6dc - 0x0];
    f32 depth;
    void StepDepth();
};

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

extern BoltTypeKw_s *BT_bolttype;
f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 legogame/worldmap_unk.cpp
void Depth_0064fb80::StepDepth() {
    depth = (f32)(depth - (f64)0.001f);
}

struct Unk_0064fba0_s {
    u8 unk_00[0x410];
    f32 value; // 0x410
    f32 Get();
};

f32 Unk_0064fba0_s::Get() {
    return value;
}

f32 WorldMapLocation::GetPulse() {
    f32 peak = g_unk00ad33c0.line_width * g_unk00ad33c0.pulse_scale;
    return g_unk00ad33c0.line_width + (peak - g_unk00ad33c0.line_width) * (1.0f - (NuCosApprox((i32)(scale * 32768.0f)) + 1.0f) * 0.5f);
}

struct PCSettingsManager {
    i32 file_version;                  // 0x0
    char path[0x400];                  // 0x4
    const char *p404;                  // 0x404
    u8 f408;                           // 0x408
    i32 screen_width;                  // 0x40c
    i32 screen_height;                 // 0x410
    i32 window_width;                  // 0x414
    i32 window_height;                 // 0x418
    i32 window_left;                   // 0x41c
    i32 window_top;                    // 0x420
    i32 screen_refresh_rate;           // 0x424
    u8 vertical_sync;                  // 0x428
    i32 fsaa;                          // 0x42c
    i32 widescreen;                    // 0x430
    i32 texture_quality;               // 0x434
    bool force_multithreaded_d3_d;     // 0x438
    bool ignore_vendor_presets;        // 0x439
    i32 f43c;                          // 0x43c
    i32 sfxvolume;                     // 0x440
    i32 music_volume;                  // 0x444
    i32 master_volume;                 // 0x448
    bool music_enabled;                // 0x44c
    i32 mouse_sensitivity;             // 0x450
    bool invert_y;                     // 0x454
    bool vibration;                    // 0x455
    bool f456;                         // 0x456
    bool bloom_enabled;                // 0x457
    bool f458;                         // 0x458
    u8 f459;                           // 0x459
    bool dof_enabled;                  // 0x45a
    i32 f45c;                          // 0x45c
    i32 desired_shadow_method;         // 0x460
    bool shadows_enabled;              // 0x464
    i32 f468;                          // 0x468
    i32 desired_dynamic_light_quality; // 0x46c
    u8 f470;                           // 0x470
    u8 f471;                           // 0x471
    bool speed_blur_enabled;           // 0x472
    u8 f473;                           // 0x473
    bool process_colour_enabled;       // 0x474
    u8 f475;                           // 0x475
    bool edge_aaenabled;               // 0x476
    u8 f477;                           // 0x477
    bool ssaoenabled;                  // 0x478
    u8 f479;                           // 0x479
    bool allow_vendor_extensions;      // 0x47a
    u8 use_hires;                      // 0x47b
    u8 use_hires_pending;              // 0x47c
    u8 f47d;                           // 0x47d
    u8 f47e;                           // 0x47e
    i32 force_shader_model;            // 0x480
    i32 timeout;                       // 0x484, from "/timeout:", at most 90
    bool open_automate;                // 0x488, OpenAutomate runs the game
    i32 benchmarking;                  // 0x48c, OpenAutomate's "Test1" is running
    u8 f490;                           // 0x490

    PCSettingsManager();
    u8 GetUseHires();
    u8 FUN_lb1x005240e0(i32 mode);
    void FUN_lb1x00524100();
    void FUN_lb1x00524310();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_lb1x00524d60(const char *a, bool b, u8 c);
    void FUN_lb1x00524dd0();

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

struct D3DCOREVIEWPORT_s {
    u32 x;      // 0x00
    u32 y;      // 0x04
    u32 width;  // 0x08
    u32 height; // 0x0c
    f32 min_z;  // 0x10
    f32 max_z;  // 0x14
};

struct D3DCOREMODE_s {
    u32 width;        // 0x00
    u32 height;       // 0x04
    u32 refresh_rate; // 0x08
    u32 format;       // 0x0c
};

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
    ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_d3dCoreGrab;

// from lb1 nu2api/nu3d/unk_00528df0.cpp
f32 PcInputAspectRatio(void) {
    f32 r;
    switch (g_PCSettings.widescreen) {
        case 0:
            r = 1.3333334f;
            break;
        case 1:
            r = 1.7777778f;
            break;
        case 2:
            r = 1.6f;
            break;
        case 3:
            r = g_d3dCoreGrab.aspect2;
            break;
        default:
            r = 1.3333334f;
            break;
    }
    return r;
}

// The next location after this one with an area.
i32 WorldMapBase::GetNextAreaLocation(i32 from) {
    for (i32 i = from + 1; i < maps[map].count; i++) {
        if (maps[map].locations[i].area != NULL) {
            return i;
        }
    }
    return -1;
}

void WorldMapBase::DrawFadeOverlay() {
    static f32 alpha;
    if (overlay_duration == 0.0f) {
        alpha = overlay_target;
    } else {
        alpha = SeekLinearF(alpha, overlay_target, FRAMETIME / overlay_duration);
    }
    NuRndrRect(-1.0f, -1.0f, 0.0f, 2.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, (i16)(alpha * 128.0f) << 24, overlay_mtl);
}

void WorldMapBase::WorldToScreen(VuVec *v) {
    *v -= camera_pos;
    *v *= 2.0f;
    *v *= f410;
    v->y *= -PcInputAspectRatio();
    v->x *= maps[map].aspect_ratio;
}

void WorldMapBase::ScreenToWorld(VuVec *v) {
    v->x /= maps[map].aspect_ratio;
    v->y /= -PcInputAspectRatio();
    *v *= 1.0f / f410;
    *v *= 0.5f;
    *v += camera_pos;
}

void WorldMapBase::DrawPolyline(VuVec *points, i32 count, i32 closed, f32 width, f32 scale, numtl_s *mtl, u32 colour) {
    i32 segments = count - 1;
    FUN_006cc500(0xc, 5, mtl);
    for (i32 i = 0; i < segments; i++) {
        VuVec from_left;
        VuVec from_right;
        VuVec to_left;
        VuVec to_right;
        from_left = points[i];
        from_right = points[i];
        to_left = points[i + 1];
        to_right = points[i + 1];
        VuVec side = to_left - from_left;
        if (side.x == 0.0f && side.y == 0.0f && side.z == 0.0f) {
            continue;
        }
        f32 x = side.y * -1.0f;
        f32 y = side.x;
        side.x = x;
        side.y = y;
        NuVec4NormInline(&side.x, &side.x);
        side.x /= maps[map].aspect_ratio;
        from_left -= side * width;
        to_left -= side * width;
        WorldToScreen(&from_left);
        WorldToScreen(&to_left);
        from_right += side * width;
        to_right += side * width;
        WorldToScreen(&from_right);
        WorldToScreen(&to_right);
        f32 z = depth;
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(from_right.x, from_right.y, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(from_left.x, from_left.y, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(to_left.x, to_left.y, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(from_right.x, from_right.y, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(to_left.x, to_left.y, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(to_right.x, to_right.y, z);
        depth -= 0.001f;
    }
    NuPrimFlushCount();
}

void WorldMapBase::DrawCircle(VuVec *centre, f32 radius, i32 segments, numtl_s *mtl, u32 colour) {
    if (segments < 3) {
        segments = 3;
    }
    FUN_006cc500(0xc, 5, mtl);
    i32 step = 0x10000 / segments;
    for (i32 angle = 0; angle < 0x10000; angle += step) {
        VuVec middle;
        VuVec from;
        VuVec to;
        middle = *centre;
        from = *centre;
        to = *centre;
        from.x += NuCosApprox(angle) * radius / maps[map].aspect_ratio;
        from.y += NuSinApprox(angle) * radius;
        to.x += NuCosApprox(angle + step) * radius / maps[map].aspect_ratio;
        to.y += NuSinApprox(angle + step) * radius;
        WorldToScreen(&middle);
        WorldToScreen(&from);
        WorldToScreen(&to);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(middle.x, middle.y, depth);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(from.x, from.y, depth);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(to.x, to.y, depth);
    }
    NuPrimFlushCount();
    depth -= 0.001f;
}

void WorldMapBase::DrawPath(f32 opacity) {
    f32 distance = 0.0f;
    if (path_to > path_from) {
        for (i32 i = path_from; i < path_to; i++) {
            if (DrawPathSegment(i, i + 1, &distance, opacity)) {
                break;
            }
        }
    } else {
        for (i32 i = path_from; i > path_to; i--) {
            if (DrawPathSegment(i, i - 1, &distance, opacity)) {
                break;
            }
        }
    }
    if (mode == 2 || path_distance >= path_length) {
        u32 colour;
        if (mode == 2) {
            colour = GetNextLocationColour((u8)(alpha * 128.0f));
        } else {
            colour = GetMainlineColour((u8)((u8)(alpha * 128.0f) * opacity));
        }
        VuVec position = maps[map].locations[path_to].pos;
        maps[map].locations[path_to].scaling = 1;
        DrawCircle(&position, maps[map].locations[path_to].GetPulse(), 0x20, line_mtl, colour);
    }
}

extern "C" char **TTab;
extern "C" char *NuIToA(i32 value, char *buffer, i32 radix);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

#include "lb1/gameapi/timer_unk.h"
extern TIMER_s g_unk00a90c38;

struct Vec4_5f28e0 {
    f32 Length() const;
};

// Names the areas of the path, or numbers them in the magnifier mode.
void WorldMapBase::DrawLocations(i32 interactive, f32 opacity) {
    i32 current = maps[map].current;
    i32 number = 0;
    for (i32 i = 0; i < maps[map].count; i++) {
        if (i < (path_to < path_from ? path_to : path_from)) {
            continue;
        }
        if (i > (path_to > path_from ? path_to : path_from)) {
            break;
        }
        f32 scale = f410 * 0.2f;
        WorldMapLocation *location = &maps[map].locations[i];
        if (location->area == NULL || current == i) {
            continue;
        }
        number++;
        VuVec position;
        position = location->v10 + location->pos;
        char *text = TTab[location->area->name_id];
        char buffer[3];
        if (mode == 2) {
            if (interactive == 0) {
                VuVec offset = position - pointer_position;
                f32 radius = maps[map].pointer_radius;
                if (((Vec4_5f28e0 *)&offset)->Length() < radius) {
                    continue;
                }
            }
            text = buffer;
            NuIToA(number, text, 10);
            if (i == path_to) {
                f64 pulse = NuSinApprox((i32)(g_unk00a90c38.time_elapsed * 65536.0f * g_unk0093b0ec)) * g_unk0093b0e8;
                scale += pulse < 0.0f ? 0.0f : pulse;
            }
        }
        WorldToScreen(&position);
        Text3DEx(text, position.x, position.y, depth, scale, scale, 1.0f, 0, 0xff, 0xff, 0xff, (u8)((u8)(alpha * 128.0f) * opacity));
    }
    depth -= 0.001f;
}

void WorldMapBase::GetScreenCorners(VuVec *corners) {
    VuVec box[2];
    VuVec &origin = box[0];
    box[0].x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    origin.w = 1.0f;
    box[1].x = 1.0f;
    box[1].y = 1.0f;
    box[1].z = 0.0f;
    box[1].w = 1.0f;
    WorldToScreen(&origin);
    WorldToScreen(&box[1]);
    f32 aspect = PcInputAspectRatio();
    origin.x *= aspect;
    box[1].x *= aspect;
    f32 distance = ((f32 *)NuCameraGetAxes())[19] * 2.0f;
    f32 scale = NuSinApprox((i32)((f32)(((f32 *)NuCameraGetAxes())[16] * 0.5f) * 10430.378f)) /
                NuCosApprox((i32)((f32)(((f32 *)NuCameraGetAxes())[16] * 0.5f) * 10430.378f)) * distance;
    origin.x *= scale;
    origin.y *= scale;
    box[1].x *= scale;
    box[1].y *= scale;
    origin.z = distance;
    box[1].z = distance;
    corners[0] = origin;
    corners[2] = box[1];
    corners[1] = corners[2];
    corners[1].y = corners[0].y;
    corners[3] = corners[0];
    corners[3].y = corners[2].y;
    NUMTX mtx;
    NuMtxCopyInline((f32 *)&mtx, (f32 *)NuCameraGetAxes());
    for (i32 i = 0; i < 4; i++) {
        NuVecMtxTransform((struct nuvec_s *)&corners[i], (struct nuvec_s *)&corners[i], (struct numtx_s *)&mtx);
    }
}

struct nugspline_s;

struct HILEVELDATA_s {
    u8 pad00[0x1a];
    u8 map; // 0x1a
};

struct HUBEPISODEINFO_s { // size 0x3c
    i16 episode;          // 0x00, -1 = the last one
    u8 pad02[0x18 - 0x2];
    HILEVELDATA_s *level; // 0x18
    u8 pad1c[0x2c - 0x1c];
    nuhspecial_s special; // 0x2c
    nugspline_s *spline;  // 0x38
};

HUBEPISODEINFO_s *HubEpisodeInfo_Get();
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);
struct PrimMtl;
void FUN_006cc6a0(u32 primitive_type, u32 vertex_format, PrimMtl *material, numtx_s *matrix);
void NuPrim3DEnd();

#define NuPrim3DAddCLR(c)                                                                                                                  \
    if (g_unk029ddd03) {                                                                                                                   \
        (*g_unk029dde20)->colour = (((c) & 0xff) << 16) + ((c) & 0xff000000) + (((c) >> 16) & 0xff) + ((c) & 0xff00);                      \
    } else {                                                                                                                               \
        (*g_unk029dde20)->colour = (((c) >> 17) & 0x7f) + ((c) & 0xff000000) + (((c) & 0xfe) << 15) + (((c) >> 1) & 0x7f00);               \
    }

// The map growing from its place in the hub to the screen, or shrinking back.
void WorldMapBase::FUN_00650f90() {
    HUBEPISODEINFO_s *info = HubEpisodeInfo_Get();
    if (info == NULL) {
        return;
    }
    for (; info->episode != -1; info++) {
        if (NuSpecialExistsFn(&info->special) && info->level->map == map) {
            VuVec corners[4];
            VuVec screen[4];
            NUMTX mtx;
            NuMtxCopyInline((f32 *)&mtx, (f32 *)NuSpecialGetDrawMtx(&info->special));
            NuSpecialGetBounds(&info->special, (nuvec_s *)&corners[3], (nuvec_s *)&corners[1]);
            corners[2] = corners[1];
            corners[2].y = corners[3].y;
            corners[0] = corners[3];
            corners[0].y = corners[1].y;
            for (i32 i = 0; i < 4; i++) {
                NUMTX transform;
                NuMtxCopyInline((f32 *)&transform, (f32 *)&mtx);
                NuVecMtxTransform((struct nuvec_s *)&corners[i], (struct nuvec_s *)&corners[i], (struct numtx_s *)&transform);
            }
            GetScreenCorners(screen);
            zoom_time += FRAMETIME;
            f32 t = 0.0f > zoom_time / zoom_duration ? 0.0f : zoom_time / zoom_duration;
            if (1.0f < t) {
                t = 1.0f;
            }
            if (i3d8 == 1) {
                i3d8 = t >= 1.0f ? 0 : 1;
            } else if (i3d8 == 2) {
                t = 1.0f - t;
                i3d8 = t <= 0.0f ? 0 : 2;
            } else if (fade_mode == 2) {
                t = 0.0f;
            }
            f32 rest = 1.0f - t;
            for (i32 j = 0; j < 4; j++) {
                corners[j] = screen[j] * t + corners[j] * (1.0f - t);
            }
            FUN_006cc6a0(12, 7, (PrimMtl *)mtl6f8, NULL);
            u32 colour = ((u8)(alpha * 128.0f) / g_unk0093b024) << 24 | 0x808080;
            NuPrim2DAddUVInline(0.0f, 0.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[0].x, corners[0].y, corners[0].z);
            NuPrim2DAddUVInline(1.0f, 0.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[1].x, corners[1].y, corners[1].z);
            NuPrim2DAddUVInline(0.0f, 1.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[3].x, corners[3].y, corners[3].z);
            NuPrim2DAddUVInline(1.0f, 0.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[1].x, corners[1].y, corners[1].z);
            NuPrim2DAddUVInline(1.0f, 1.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[2].x, corners[2].y, corners[2].z);
            NuPrim2DAddUVInline(0.0f, 1.0f);
            NuPrim3DAddCLR(colour);
            NuPrim2DAddXYZInline(corners[3].x, corners[3].y, corners[3].z);
            NuPrim3DEnd();
            return;
        }
    }
}

// One leg of the path; returns 1 when the path ends on it.
i32 WorldMapBase::DrawPathSegment(i32 from, i32 to, f32 *distance, f32 opacity) {
    VuVec points[2];
    i32 last = 0;
    points[0] = maps[map].locations[from].pos;
    points[1] = maps[map].locations[to].pos;
    f32 length = GetTotalDistance(from, to);
    *distance += length;
    if (path_distance < *distance) {
        last = 1;
        VuVec *direction = &path_direction;
        *direction = points[1] - points[0];
        NuVecNorm((NUVEC *)direction, (NUVEC *)direction);
        direction->w = 1.0f;
        f32 excess = *distance - path_distance;
        points[1] -= *direction * excess;
        if (i630 == 0) {
            path_position = points[1];
        }
        path_type = maps[map].locations[from < to ? from : to].type;
    }
    i32 type = maps[map].locations[from < to ? from : to].type;
    if ((mode == 2 && type == 1) || maps[map].locations[from < to ? from : to].type == 0) {
        u8 fade = (u8)(alpha * 128.0f);
        if (mode == 2 && GetNextAreaLocation(from) == path_to) {
            fade >>= 2;
        }
        fade = (u8)(fade * opacity);
        u32 colour;
        if (type == 1) {
            colour = (fade << 24) | 0x202020;
        } else {
            colour = GetMainlineColour(fade);
        }
        DrawPolyline(points, 2, 1, line_width, 1.0f, line_mtl, colour);
        DrawCircle(&points[0], line_width, 0x20, line_mtl, colour);
    }
    if ((maps[map].locations[from].area != NULL && maps[map].current != from) || (mode != 2 && maps[map].locations[from].type == 2)) {
        maps[map].locations[from].scaling = 1;
        f32 radius;
        if (from == path_from) {
            radius = pulse_scale * line_width;
        } else {
            radius = maps[map].locations[from].GetPulse();
        }
        u32 colour = GetMainlineColour((u8)((u8)(alpha * 128.0f) * opacity));
        DrawCircle(&points[0], radius, 0x20, line_mtl, colour);
        if (maps[map].locations[from].type == 2) {
            i680 = from;
        }
    }
    return last;
}

void WorldMapBase::DrawBackground() {
    VuVec top_left(0.0f, 0.0f, 0.0f, 1.0f);
    VuVec bottom_right(1.0f, 1.0f, 0.0f, 1.0f);
    WorldToScreen(&top_left);
    WorldToScreen(&bottom_right);
    FUN_006cc500(0x10, 7, background_mtl);
    u32 colour = ((u8)(alpha * 128.0f) / g_unk0093b024) << 24 | 0x808080;
    f32 width = (bottom_right.x - top_left.x) * 0.1f;
    f32 height = (bottom_right.y - top_left.y) * 0.1f;
    f32 x = top_left.x;
    for (f32 u = 0.0f; u <= 1.0f; u += 0.1f) {
        f32 y = top_left.y;
        for (f32 v = 0.0f; v <= 1.0f; v += 0.1f) {
            NuPrim2DAddUVInline(u, v);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(x, y, depth);
            y += height;
            NuPrim2DAddUVInline(u + 0.1f, v + 0.1f);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(x + width, y, depth);
        }
        x += width;
    }
    NuPrimFlushCount();
    depth -= 0.001f;
}

void WorldMapBase::DrawPointerFrame(f32 opacity) {
    VuVec top_left = pointer_position;
    top_left.x -= maps[map].pointer_radius * g_unk0093b0f0 / maps[map].aspect_ratio;
    top_left.y += maps[map].pointer_radius * g_unk0093b0f0;
    VuVec bottom_right = pointer_position;
    bottom_right.x += maps[map].pointer_radius * g_unk0093b0f0 / maps[map].aspect_ratio;
    bottom_right.y -= maps[map].pointer_radius * g_unk0093b0f0;
    WorldToScreen(&top_left);
    WorldToScreen(&bottom_right);
    VuVec size = bottom_right - top_left;
    size.x = NuFabs(size.x);
    size.y = NuFabs(size.y);
    NuRndrRect(top_left.x, top_left.y, 0.0f, size.x, size.y, 0.0f, 1.0f, 1.0f, 0.0f,
               ((i16)(opacity * 128.0f) / g_unk0093b024) << 24 | 0x808080, frame_mtl);
}

void WorldMapBase::DrawFootstep(i32 left, VuVec *position, VuVec *direction, f32 size, numtl_s *mtl, u32 colour) {
    f32 length = size / 1.618034f;
    VuVec side = *direction;
    f32 x = side.x;
    f32 y = side.y * -1.0f;
    side.x = y;
    side.y = x;
    if (left) {
        side *= -1.0f;
    }
    VuVec points[2];
    points[0] = *position + side * length * 0.8f - *direction * (size * 0.5f);
    points[1] = *position + side * length + *direction * (size * 0.5f);
    DrawPolyline(points, 2, 1, length * 0.5f, 1.0f, mtl, colour);
}

void WorldMapBase::DrawFootsteps() {
    for (i32 i = 0; i < 8; i++) {
        WorldMapFootstep *footstep = &footsteps[i];
        i32 step = footstep->step;
        if (step >= 0) {
            f32 opacity = 1.0f - footstep->age * 0.5f;
            opacity = 0.0f > opacity ? 0.0f : opacity;
            DrawFootstep(step, &footstep->position, &footstep->direction, line_width, mtl6e4,
                         GetFootstepsColour((u8)((u8)(alpha * 128.0f) * opacity)));
        }
    }
}

void WorldMapBase::DrawMap(i32 interactive, f32 opacity) {
    DrawBackground();
    DrawPath(opacity);
    DrawLocations(interactive, opacity);
    DrawFootsteps();
}

inline VuVec operator*(f32 scale, const VuVec &v) {
    VuVec product;
    for (i32 i = 0; i < 3; i++) {
        (&product.x)[i] = (&v.x)[i] * scale;
    }
    return product;
}

void WorldMapBase::DrawMagnifier(f32 t) {
    f32 zoom = (maps[map].magnification - 1.0f) * t + 1.0f;
    VuVec old_position = camera_pos;
    f32 old_zoom = f410;
    camera_pos = pointer_position + (1.0f / zoom) * (camera_pos - pointer_position);
    f410 *= zoom;
    numtl_s *old_mtl = line_mtl;
    line_mtl = line_mtl2;
    DrawMap(1, 1.0f);
    f410 = old_zoom;
    line_mtl = old_mtl;
    camera_pos = old_position;
    NuRndrClear(0x200, 0, 1.0f);
    depth = 0.0f;
    DrawCircle(&pointer_position, maps[map].pointer_radius, 0x20, mtl6e8, 0x80000000);
    depth = 1.0f;
}

void WorldMapBase::Draw() {
    if (own_scene) {
        NuRndrBeginScene(1);
    }
    NuPrimPushCoordSystemInline(1);
    NuRndrClear(0xe00, 0xff000000, 1.0f);
    i32 playback = i3d8 != 0 || (mode == 2 && fade_mode == 2);
    if (playback) {
        f3e4 = 0.0f;
        FUN_00650f90();
    } else {
        f3e4 += FRAMETIME / g_unk0093b0f4;
        f3e4 = mode == 1 || 1.0f < f3e4 ? 1.0f : f3e4;
        i32 interactive = mode == 2 && fade_mode != 1;
        if (interactive) {
            DrawMagnifier(1.0f - (NuCosApprox((i32)(f3e4 * 32768.0f)) + 1.0f) * 0.5f);
        }
        depth = 1.0f;
        DrawMap(0, f3e4);
        if (interactive) {
            DrawPointerFrame(f3e4);
        }
        DrawFadeOverlay();
    }
    NuPrimPopCoordSystemInline();
    if (own_scene) {
        NuRndrEndScene();
    }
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
struct IDVEC2_s;

struct IDMTL_s {
    u8 pad0[0x74];
    u16 tid; // 0x74
};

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
        return ((u32)a << 20) | ((u32)b << 16) | ((u32)g << 8) | r;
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
    void Unk00650300(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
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

void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, struct PrimMtl *material, struct DLMtx *world_matrix);
i32 FUN_005c4c60(f32 *pa, f32 *pb);
void NuPrimFlushCount2(void);

static void VuVecSet_00652450(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00652450(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00652450(v, x, y, z, w);
}

char *slotname(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    return g_saveGameName;
}

extern void PcCreateUserFolder(char *path);
extern char g_savePath1[];

// from lb1 legogame/unk_0067aeb0.cpp
char *FUN_006524a0(void) {
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    return g_savePath1;
}

extern char g_savePath1[];
extern char g_savePath2[];

extern void PcCreateUserFolder(char *path);

extern void NuFileCreateDir(char *path);

void createslotfolder(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath2[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    NuFileCreateDir(g_savePath2);
}

extern char g_savePath3[256];

// from lb1 batman/unk_0067ae80.cpp
char *fullslotname(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath3[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    strcat(g_savePath3, "\\");
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    strcat(g_savePath3, g_saveGameName);
    return g_savePath3;
}

// from saga-pc nu2api/socksysall.c
i32 saveload_getinfo(void) {
    i32 count;
    i32 slot;
    char *path;
    FILE *file;
    saveload_savepresent = 0;
    count = 0;
    for (slot = 0; slot < 6; ++slot) {
        saveload_slotused[slot] = 0;
        saveload_slotcode[slot] = 0;
        path = fullslotname(slot);
        file = fopen(path, "rb");
        if (file != NULL) {
            ++count;
            saveload_slotused[slot] = 1;
            fseek(file, -4, SEEK_END);
            fread(&saveload_slotcode[slot], 4, 1, file);
            saveload_savepresent = 1;
            fclose(file);
        }
    }
    return count;
}

i32 Unk_00652790(void) {
    return 0;
}

i32 Unk_006527a0(void) {
    return 1;
}

i32 Unk_006527b0(void) {
    return 1;
}

i32 Unk_006527c0(void) {
    return 1;
}

i32 Unk_006527d0(void) {
    return 1;
}

i32 Unk_006527e0(void) {
    return 1;
}

i32 Unk_006527f0(void) {
    return 1;
}

i32 Unk_00652800(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
i32 saveloadCheckSlotsUsed(void) {
    i32 used = 0;
    i32 slot;
    char *name;
    FILE *file;
    for (slot = 0; slot < 6; ++slot) {
        name = fullslotname(slot);
        file = fopen(name, "rb");
        if (file != NULL) {
            ++used;
            fclose(file);
        }
    }
    return used;
}

#include <windows.h>
static i32 statuswait;
static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);
i32 SaveloadPending = 0;
i32 saveload_slotid = 0;

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash);

struct PC_SAVE_HEADER {
    u32 magic;
    u32 version;
    u32 size;
    u32 reserved_0c;
    u32 reserved_10;
    u32 api_data_size;
    u8 metadata[16];
    WCHAR title[1024];            // 0x28
    WCHAR slot_caption[1024];     // 0x828
    WCHAR reserved_caption[1024]; // 0x1028
    WCHAR date_time[1024];        // 0x1828
};

extern "C++" i32 PcApiGetCallBufferCount(void);

extern "C++" void *PcApiGetCallBuffer(void);

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash) {
    PC_SAVE_HEADER header;
    char date_time[1024];
    char time[64];
    char *name;
    FILE *file;
    if (saveload_slotused[slot] == 0) {
        createslotfolder(slot);
    }
    name = fullslotname(slot);
    file = fopen(name, "wb");
    memset(&header, 0, sizeof(header));
    header.magic = 0x52474d48;
    header.version = 1;
    header.size = sizeof(header);
    header.reserved_0c = 0;
    header.reserved_10 = 0;
    header.api_data_size = PcApiGetCallBufferCount();
    PCByteCopy(header.metadata, g_unk009cc728, 16);
    header.reserved_caption[0] = 0;
    GetDateFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, date_time, 64);
    strcat(date_time, " ");
    GetTimeFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, time, 64);
    strcat(date_time, time);
    MultiByteToWideChar(0, 0, date_time, 1024, header.date_time, 1024);
    MultiByteToWideChar(0, 0, g_unk00921b04, 1024, header.title, 1024);
    sprintf(date_time, "Save Slot %d", slot);
    MultiByteToWideChar(0, 0, date_time, 1024, header.slot_caption, 1024);
    fwrite(&header, sizeof(header), 1, file);
    if (PcApiGetCallBuffer() != NULL) {
        fwrite(PcApiGetCallBuffer(), PcApiGetCallBufferCount(), 1, file);
    }
    fwrite(buffer, size, 1, file);
    fwrite(&hash, 4, 1, file);
    fclose(file);
    return 1;
}

i32 saveloadSaveSlot(i32 slot, void *buffer, i32 size) {
    return PCSaveSlot(slot, buffer, size, (u32)-1);
}

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size) {
    PC_SAVE_HEADER header;
    char *name = fullslotname(slot);
    FILE *file = fopen(name, "rb");
    if (file != NULL) {
        fread(&header, sizeof(header), 1, file);
        if (header.api_data_size != 0) {
            fseek(file, header.api_data_size, SEEK_CUR);
        }
        fread(buffer, size, 1, file);
        fclose(file);
        return 1;
    }
    return 0;
}

extern "C++" void Unk_00718b70(char *s);

i32 FUN_00652b70(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    return 1;
}

i32 Unk_00652ba0(void) {
    return 0;
}

i32 Unk_00652bb0(void) {
    return 0;
}

// from saga-pc nu2api/socksysall.c
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
    SaveloadPending = 1;
    savetimer = GetTickCount();
    saveload_status = 11;
    PCSaveSlot(slot, buffer, size, hash);
    saveload_autosave = slot;
    saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
void saveloadASLoad(i32 slot, void *buffer, i32 size) {
    u32 tick;
    saveload_status = 7;
    saveloadLoadSlot(slot, buffer, size);
    SaveloadPending = 1;
    tick = GetTickCount();
    saveload_slotid = slot;
    saveload_autosave = slot;
    savetimer = tick;
}

// from saga-pc nu2api/socksysall.c
void saveloadASCallEachFrame(void) {
    if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
        statuswait = 0;
        saveload_getinfo();
        saveload_status = 1;
    }
}

void Unk_00652ca0(void) {
}

extern "C++" void Unk_00718b70(char *s);
extern "C" i32 saveload_autosave;

void SaveGame_SetSlotName(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    saveload_slotid = slot;
    if (saveload_autosave == slot) {
        saveload_autosave = -1;
    }
}

// from saga-pc nu2api/socksysall.c
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product, const char *icon, const char *title, i32 flags) {
    saveload_getinfo();
    saveload_status = 1;
    saveload_autosave = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
    if (saveload_autosave == -1 || saveload_autosave >= 6) {
        return 0;
    }
    saveloadASSave(saveload_autosave, buffer, size, hash);
    return 1;
}
