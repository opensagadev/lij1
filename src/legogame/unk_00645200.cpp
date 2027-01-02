// legogame/unk_00645200.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include <string.h>

// from lb1 batman/aiactions_unk.cpp
static f32 NuSinApprox_00645000(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 g_unk0093a3f4 = 0.5f;
static f32 g_unk0093a3f8 = 0.4f;
static f32 g_unk0093a3fc = 2.0f;
static f32 g_unk0093a400 = 1.0f;
static f32 g_unk0093a404 = 0.05f;
static f32 g_unk0093a408 = 1.0f;
static f32 g_unk0093a40c = 0.5f;
static f32 g_unk0093a410 = 10.0f;
static f32 g_unk0093a414 = 0.6f;
static f32 g_unk0093a418 = 0.2f;
static f32 g_unk0093a41c = 0.5f;
static f32 g_unk0093a420 = 0.2f;
static f32 g_unk0093a424 = 1.0f;

// Raw view of AREADATA_s.
struct WMAREA_s {
    u8 pad00[0x40];
    char name[0x3c]; // 0x40
    u32 flags;       // 0x7c
    u8 id;           // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode; // 0x8a, the index of its map
};

// Mac: class VuVec.
struct __declspec(align(16)) VuVec {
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

    VuVec operator+(const VuVec &v) const {
        VuVec r(x + v.x, y + v.y, z + v.z);
        return r;
    }

    VuVec operator-(const VuVec &v) const {
        return VuVec(x - v.x, y - v.y, z - v.z);
    }

    VuVec &operator+=(const VuVec &v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    VuVec &operator-=(const VuVec &v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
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

    f32 LengthSq() const {
        return x * x + y * y + z * z;
    }

    f32 Length() const {
        return NuFsqrt(LengthSq());
    }

    void SetOrigin();
    f32 x, y, z, w;
};

// 0x40 bytes; WorldMapBase holds the pool of them.
struct WorldMapLocation {
    WorldMapLocation() {
        pos.x = pos.y = pos.z = 0.0f;
        v10.x = v10.y = v10.z = 0.0f;
        area = NULL;
        f24 = 20.0f;
        type = 0;
        i2c = -1;
        complete = 0;
        id = -1;
        scale = 1.0f;
        scaling = 0;
    }

    WorldMapLocation &operator=(const WorldMapLocation &o);

    VuVec pos;      // 0x00
    VuVec v10;      // 0x10
    WMAREA_s *area; // 0x20
    f32 f24;        // 0x24
    i32 type;       // 0x28, 2 = not on the path
    i32 i2c;        // 0x2c
    i32 complete;   // 0x30
    i32 id;         // 0x34
    f32 scale;      // 0x38
    i32 scaling;    // 0x3c
};

struct WMCOLOUR_s {
    f32 r, g, b;
};

// One print of the trail between two locations.
struct WorldMapFootstep { // size 0x40
    WorldMapFootstep();
    WorldMapFootstep(i32 id, VuVec *pos, VuVec *dir);
    WorldMapFootstep &operator=(const WorldMapFootstep &o);
    void Update(f32 dt);

    i32 id;    // 0x00, -1 = free
    VuVec pos; // 0x10
    VuVec dir; // 0x20
    f32 time;  // 0x30
};

void VuVec::SetOrigin() {
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 1.0f;
}

struct VecMinView {
    float x, y, z;
    void Min(VecMinView *o);
    void Max(VecMinView *o);
};

void VecMinView::Min(VecMinView *o) {
    NuVecMin((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

void VecMinView::Max(VecMinView *o) {
    NuVecMax((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

struct NuVec {
    f32 x, y, z;
    f32 LengthSquared() const;
    NuVec &operator-=(const NuVec &v);
};

// name is a pairing hint (saga-pc-guess): verify
NuVec &NuVec::operator-=(const NuVec &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

// name is a pairing hint (saga-pc-guess): verify
f32 NuVec::LengthSquared() const {
    return x * x + y * y + z * z;
}

struct Unk_006452b0 {
    int field_6c;
    Unk_006452b0 *Clear6c(void);
};

// from lb1 legogame/unk_00506e80.cpp
Unk_006452b0 *Unk_006452b0::Clear6c(void) {
    field_6c = -1;
    return this;
}

WorldMapFootstep::WorldMapFootstep(i32 id, VuVec *pos, VuVec *dir) {
    this->id = id;
    this->pos = *pos;
    VuVec &d = this->dir;
    d = *dir;
    NuVecNorm((struct nuvec_s *)&d, (struct nuvec_s *)&d);
    d.w = 1.0f;
    time = 0.0f;
}

void WorldMapFootstep::Update(f32 dt) {
    time += dt;
}

struct Unk_00645330_s {
    f32 v00[3]; // 0x00
    u8 pad0c[0x10 - 0x0c];
    f32 f10, f14, f18; // 0x10
    u8 pad1c[0x20 - 0x1c];
    i32 f20;           // 0x20
    f32 f24;           // 0x24
    i32 f28, f2c, f30; // 0x28
    i32 f34;           // 0x34
    f32 f38;           // 0x38
    i32 f3c;           // 0x3c
    Unk_00645330_s();
};

// from lb1 legogame/unk_004f6ca0.cpp
Unk_00645330_s::Unk_00645330_s() {
    v00[0] = v00[1] = v00[2] = 0.0f;
    f20 = 0;
    f18 = 0.0f;
    f28 = 0;
    f14 = 0.0f;
    f2c = -1;
    f10 = 0.0f;
    f30 = 0;
    f34 = -1;
    f24 = 20.0f;
    f38 = 1.0f;
    f3c = 0;
}

struct Unk_00645370_s {
    u8 unk_00[0x2c];
    i32 value; // 0x2c
    i32 Get();
};

i32 Unk_00645370_s::Get() {
    return value;
}

struct Unk_00645380_s {
    u8 unk_00[0x20];
    i32 value; // 0x20
    i32 Get();
};

i32 Unk_00645380_s::Get() {
    return value != 0;
}

struct Unk_00645390_s {
    Unk_00645390_s *Get();
};

Unk_00645390_s *Unk_00645390_s::Get() {
    return this;
}

struct Unk_006453a0_s {
    u8 unk_00[0x20];
    i32 value; // 0x20
    i32 Get();
};

i32 Unk_006453a0_s::Get() {
    return value;
}

struct Unk_006453b0_s {
    u8 unk_00[0x24];
    f32 value; // 0x24
    f32 Get();
};

f32 Unk_006453b0_s::Get() {
    return value;
}

struct Unk_006453c0_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    i32 Get();
};

i32 Unk_006453c0_s::Get() {
    return value;
}

struct nugscn_s;

struct WORLDINFO_s;

extern "C" void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuTexDestroy(i32 tid);
extern "C" i32 NuTexRead(char *name, variptr_u *buffer, variptr_u buffer_end);

typedef struct nufpar_s {
    char *file_buf;             // 0x00
    int file_handle;            // 0x04
    char file_name[0x100];      // 0x08
    char line_buf_store[0x402]; // 0x108
    char word_buf_store[0x402]; // 0x50a
    char *line_buf;             // 0x90c
    char *word_buf;             // 0x910
    int line_buf_size;          // 0x914
    int word_buf_size;          // 0x918
    int line_num;               // 0x91c
    int line_pos;               // 0x920
    int char_pos;               // 0x924
    int buf_start;              // 0x928
    int buf_end;                // 0x92c

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    int size;        // 0x974
    char is_utf16;   // 0x978
    char is_utf8;    // 0x979
    char pad97a[2];
    void *separator_list;   // 0x97c
    void *separator_tokens; // 0x980
} NUFPAR;

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern "C" {
    i32 NuFParGetWord(NUFPAR *parser);
    i32 NuFParGetInt(NUFPAR *parser);
    f32 NuFParGetFloat(NUFPAR *parser);
    i32 NuFParGetLine(NUFPAR *parser);
    i32 NuFParInterpretWord(NUFPAR *parser);
    i32 NuFParPushCom(NUFPAR *parser, void *commands);
    NUFPAR *NuFParCreate(char *name);
    void NuFParDestroy(NUFPAR *parser);
}

struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *index);

struct numtl_s;

// The settings of one map; its keyword parsers fill the one that is being loaded.
struct WorldMapInfo { // size 0x8c
    WorldMapInfo();

    i32 current;                    // 0x00
    WorldMapLocation *locations;    // 0x04
    i32 count;                      // 0x08
    char background_name[0x40];     // 0x0c
    f32 aspect_ratio;               // 0x4c
    f32 zoom_playback_min;          // 0x50
    f32 zoom_playback_max;          // 0x54
    f32 zoom_interactive_min;       // 0x58
    f32 zoom_interactive_max;       // 0x5c
    f32 pointer_radius;             // 0x60
    f32 magnification;              // 0x64
    WMCOLOUR_s colour_mainline;     // 0x68
    WMCOLOUR_s colour_nextlocation; // 0x74
    WMCOLOUR_s colour_footsteps;    // 0x80
};

class WorldMapBase {
  public:
    static void parse_worldmap_start(NUFPAR *fp);
    static void parse_worldmap_end(NUFPAR *fp);
    static void parse_mapimagefilename(NUFPAR *fp);
    static void parse_mapimageaspectratio(NUFPAR *fp);
    static void parse_zoomplaybackminmax(NUFPAR *fp);
    static void parse_zoominteractiveminmax(NUFPAR *fp);
    static void parse_pointerradius(NUFPAR *fp);
    static void parse_magnificationfactor(NUFPAR *fp);
    static void parse_colour_mainline(NUFPAR *fp);
    static void parse_colour_nextlocationnode(NUFPAR *fp);
    static void parse_colour_footsteps(NUFPAR *fp);
    static void parse_location(NUFPAR *fp);
    i32 *FUN_006453d0();
    i32 IsFadingIn();
    i32 IsFading();
    i32 IsZoomingToLocation();
    i32 IsZoomingFull();
    i32 IsZooming();
    f32 GetPointerRadius();
    f32 GetAspectRatio();
    WorldMapLocation *GetLocation(i32 id);
    i32 GetLocationCount();
    f32 GetZoomPlaybackMin();
    f32 GetZoomPlaybackMax();
    f32 GetZoomInteractiveMin();
    f32 GetZoomInteractiveMax();
    i32 GetCurrentLocationId();
    void SetAreaComplete(i32 area_id, i32 complete);
    i32 FUN_00645970(i32 map);
    f32 GetTotalDistance(int from, int to);
    void LoadBackground();
    i32 FUN_00645b70();
    void ZoomToLocation(i32 id, f32 duration, f32 scale);
    void FadeIn(f32 duration, f32 target);
    void FadeOut(f32 duration);
    void UpdateFade(f32 dt);
    void UpdateLocationNodesScale(f32 dt, i32 reset);
    WorldMapLocation *GetLocation(WMAREA_s const *area, i32 *map);
    static i32 FUN_006464f0(WMAREA_s const *area);
    i32 GetLocationId(int id) const;
    i32 GetLocationId(char *name) const;
    void GetBounds(VuVec *mn, VuVec *mx);
    i32 GetLastCompletedLocationId() const;
    WMAREA_s *FUN_00646850();
    void FUN_006468a0();
    void LoadSettings();
    void FUN_00646cd0();
    void SetMap(i32 map);
    void Initialise(variptr_u *buf, variptr_u *end);
    WorldMapBase();
    void ResetFootsteps();
    VuVec GetDefaultCameraPosition() const;
    void ZoomFull(f32 duration);
    void UpdatePointer(f32 dt);
    void UpdatePlayback(f32 dt);
    void UpdateCamera(f32 dt);
    void UpdateFootsteps(f32 dt);
    void Update(f32 dt);
    void Draw();
    void ScreenToWorld(VuVec *v);
    void InitializePerm(variptr_u *buf, variptr_u *end);
    void ToggleInteractive(i32 a);
    void FUN_00647ee0(f32 duration, f32 zoom, f32 fade, i32 flags);
    void FUN_006486c0(WMAREA_s *from, WMAREA_s *to, f32 time, i32 flags);

    i32 i0;                      // 0x000
    char *buffer_start;          // 0x004
    variptr_u buffer;            // 0x008
    char *buffer_end;            // 0x00c
    i32 textures[6];             // 0x010
    i32 i28;                     // 0x028
    u32 texture_count;           // 0x02c
    i32 mode;                    // 0x030
    i32 i34;                     // 0x034
    f32 line_width;              // 0x038
    f32 fade_time;               // 0x03c
    WorldMapInfo maps[6];        // 0x040
    i32 map;                     // 0x388
    i32 map_count;               // 0x38c
    i32 fade_mode;               // 0x390: 1 in, 2 out, 3 to a location, 4 full
    f32 fade_from;               // 0x394
    f32 alpha;                   // 0x398
    f32 fade_end;                // 0x39c
    f32 zoom_rate;               // 0x3a0
    f32 zoom_scale;              // 0x3a4
    VuVec zoom_from;             // 0x3b0
    VuVec zoom_to;               // 0x3c0
    f32 fade_target;             // 0x3d0
    f32 fade_duration;           // 0x3d4
    i32 i3d8;                    // 0x3d8
    f32 f3dc;                    // 0x3dc
    f32 f3e0;                    // 0x3e0
    f32 f3e4;                    // 0x3e4
    f32 f3e8;                    // 0x3e8
    f32 f3ec;                    // 0x3ec
    VuVec v3f0;                  // 0x3f0
    VuVec camera_pos;            // 0x400
    f32 f410;                    // 0x410
    i32 show_footsteps;          // 0x414
    i32 i418;                    // 0x418
    i32 footstep_count;          // 0x41c
    i32 i420;                    // 0x420
    WorldMapFootstep steps[8];   // 0x430
    i32 i630;                    // 0x630
    u8 pad634[0x640 - 0x634];    //
    VuVec v640;                  // 0x640
    f32 f650;                    // 0x650
    f32 f654;                    // 0x654
    f32 f658;                    // 0x658
    VuVec v660;                  // 0x660
    i32 path_from;               // 0x670
    i32 path_to;                 // 0x674
    f32 f678;                    // 0x678
    f32 f67c;                    // 0x67c
    i32 i680;                    // 0x680
    i32 i684;                    // 0x684
    f32 f688;                    // 0x688
    f32 f68c;                    // 0x68c
    VuVec v690;                  // 0x690
    VuVec v6a0;                  // 0x6a0
    VuVec pointer_pos;           // 0x6b0
    VuVec pointer_velocity;      // 0x6c0
    i32 hover_location;          // 0x6d0
    f32 input_y;                 // 0x6d4
    f32 input_x;                 // 0x6d8
    u8 pad6dc[0x6e0 - 0x6dc];    //
    numtl_s *magnifier_material; // 0x6e0
    numtl_s *m6e4;               // 0x6e4
    numtl_s *m6e8;               // 0x6e8
    numtl_s *m6ec;               // 0x6ec
    numtl_s *m6f0;               // 0x6f0
    numtl_s *materials[2];       // 0x6f4
    numtl_s *m6fc;               // 0x6fc
    i32 i700;                    // 0x700
    u8 pad704[0x710 - 0x704];
};

WorldMapBase g_unk00ad33c0;
// The locations of all maps share one pool.
WorldMapLocation g_unk00ad3ad0[50];
nufpcomjmp_s g_unk0093a428[13] = {{"worldmap_start", WorldMapBase::parse_worldmap_start},
                                  {"worldmap_end", WorldMapBase::parse_worldmap_end},
                                  {"mapimagefilename", WorldMapBase::parse_mapimagefilename},
                                  {"mapimageaspectratio", WorldMapBase::parse_mapimageaspectratio},
                                  {"zoomplaybackminmax", WorldMapBase::parse_zoomplaybackminmax},
                                  {"zoominteractiveminmax", WorldMapBase::parse_zoominteractiveminmax},
                                  {"pointerradius", WorldMapBase::parse_pointerradius},
                                  {"magnificationfactor", WorldMapBase::parse_magnificationfactor},
                                  {"colour_mainline", WorldMapBase::parse_colour_mainline},
                                  {"colour_nextlocationnode", WorldMapBase::parse_colour_nextlocationnode},
                                  {"colour_footsteps", WorldMapBase::parse_colour_footsteps},
                                  {"location", WorldMapBase::parse_location},
                                  {NULL, NULL}};

i32 *WorldMapBase::FUN_006453d0() {
    return &i28;
}

static const VuVec VuVec_X(1.0f, 0.0f, 0.0f, 1.0f);
static const VuVec VuVec_Y(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Zero(0.0f, 0.0f, 0.0f, 1.0f);
static VuVec g_unk0093a530(1.0f, 1.0f, 0.0f, 1.0f);
static f32 g_unk0093a540 = 0.075f;
static f32 g_unk0093a544 = 4.0f;
static f32 g_unk0093a548 = 0.075f;
static f32 g_unk0093a54c = 15.0f;
static f32 g_unk0093a550 = 50.0f;

// from lb1 batman/unk_00679840.cpp, but for the array of maps
const f32 g_unk008391f8 = 0.75f;
const f32 g_unk008391fc = 0.005f;

WorldMapInfo::WorldMapInfo() {
    zoom_playback_min = g_unk0093a3f8;
    zoom_playback_max = g_unk0093a3f4;
    zoom_interactive_min = 0.6f;
    zoom_interactive_max = g_unk008391f8;
    aspect_ratio = 1.0f;
    pointer_radius = g_unk0093a540;
    magnification = 1.6f;
    colour_mainline.r = 1.0f;
    colour_mainline.g = 0.0f;
    colour_mainline.b = 0.0f;
    colour_nextlocation.r = 0.0f;
    colour_nextlocation.g = 1.0f;
    colour_nextlocation.b = 0.0f;
    colour_footsteps.r = 0.0f;
    colour_footsteps.g = 0.0f;
    colour_footsteps.b = 0.0f;
}

i32 WorldMapBase::IsFadingIn() {
    return fade_mode == 1;
}

i32 WorldMapBase::IsFading() {
    return fade_mode == 1 || fade_mode == 2;
}

i32 WorldMapBase::IsZoomingToLocation() {
    return fade_mode == 3;
}

i32 WorldMapBase::IsZoomingFull() {
    return fade_mode == 4;
}

i32 WorldMapBase::IsZooming() {
    return fade_mode == 3 || fade_mode == 4;
}

inline WorldMapFootstep::WorldMapFootstep() {
    id = -1;
}

WorldMapBase::WorldMapBase() {
    f3e4 = 1.0f;
    i34 = 0;
    i0 = 0;
    i700 = 0;
    buffer_end = 0;
    buffer_start = 0;
    map = -1;
    i3d8 = 0;
}

f32 WorldMapBase::GetPointerRadius() {
    return maps[map].pointer_radius;
}

f32 WorldMapBase::GetAspectRatio() {
    return maps[map].aspect_ratio;
}

WorldMapLocation *WorldMapBase::GetLocation(i32 id) {
    return &maps[map].locations[id];
}

i32 WorldMapBase::GetLocationCount() {
    return maps[map].count;
}

f32 WorldMapBase::GetZoomPlaybackMin() {
    return maps[map].zoom_playback_min;
}

f32 WorldMapBase::GetZoomPlaybackMax() {
    return maps[map].zoom_playback_max;
}

f32 WorldMapBase::GetZoomInteractiveMin() {
    return maps[map].zoom_interactive_min;
}

f32 WorldMapBase::GetZoomInteractiveMax() {
    return maps[map].zoom_interactive_max;
}

i32 WorldMapBase::GetCurrentLocationId() {
    return maps[map].current;
}

void WorldMapBase::SetAreaComplete(i32 area_id, i32 complete) {
    for (i32 i = 0; i < maps[map].count; i++) {
        if (maps[map].locations[i].area != 0 && maps[map].locations[i].area->id == area_id) {
            maps[map].locations[i].complete = complete;
        }
    }
}

i32 WorldMapBase::FUN_00645970(i32 map) {
    if (map >= 0 && map < map_count) {
        return textures[map];
    }
    return 0;
}

f32 WorldMapBase::GetTotalDistance(int from, int to) {
    f32 total = 0.0f;
    int hi = to;
    int lo = from < hi ? from : hi;
    if (from > hi) {
        hi = from;
    }
    for (int i = lo; i < hi; i++) {
        if (maps[map].locations[i].type != 2) {
            VuVec d = maps[map].locations[i + 1].pos - maps[map].locations[i].pos;
            d.z = 0.0f;
            total += d.Length();
        }
    }
    return total;
}

void WorldMapBase::LoadBackground() {
    if (textures[map] == 0) {
        u32 average = texture_count != 0 ? (u32)(buffer.char_ptr - buffer_start) / texture_count : 0;
        variptr_u *free = &buffer;
        if ((u32)(buffer_end - free->char_ptr) < average) {
            materials[0]->tex_id = 0;
            materials[1]->tex_id = 0;
            NuMtlUpdate(materials[0]);
            NuMtlUpdate(materials[1]);
            for (i32 i = 0; i < map_count; i++) {
                if (textures[i] != 0) {
                    NuTexDestroy(textures[i]);
                    textures[i] = 0;
                    texture_count--;
                }
            }
            free->char_ptr = buffer_start;
        }
        char *name = maps[map].background_name;
        textures[map] = NuTexRead(name, free, *(variptr_u *)&buffer_end);
        texture_count++;
    }
    materials[0]->tex_id = textures[map];
    materials[1]->tex_id = materials[0]->tex_id;
    NuMtlUpdate(materials[0]);
    NuMtlUpdate(materials[1]);
}

i32 WorldMapBase::FUN_00645b70() {
    i32 changed = i684 != i680;
    i684 = i680;
    return changed;
}

extern f32 g_unk00ad37a8;
extern f32 g_unk00ad37ac;

void WorldMapBase::ZoomToLocation(i32 id, f32 duration, f32 scale) {
    fade_mode = 3;
    zoom_rate = 1.0f / f410;
    zoom_scale = scale;
    fade_duration = duration;
    fade_target = 0.0f;
    zoom_from = camera_pos;
    zoom_to = maps[map].locations[id].pos;
    g_unk00ad37ac = g_unk0093a3fc;
    g_unk00ad37a8 = 0.8f;
}

void WorldMapBase::FadeIn(f32 duration, f32 target) {
    if (duration == 0.0f) {
        alpha = 1.0f;
    } else {
        fade_duration = duration;
        fade_mode = 1;
        fade_target = -target;
        fade_from = alpha;
    }
}

void WorldMapBase::FadeOut(f32 duration) {
    if (duration == 0.0f) {
        alpha = 0.0f;
        mode = 0;
        fade_mode = 0;
    } else {
        fade_duration = duration;
        fade_mode = 2;
        fade_target = 0.0f;
        fade_from = alpha;
    }
}

void WorldMapBase::UpdateFade(f32 dt) {
    i32 s = fade_mode;
    if (s == 1 || s == 2) {
        f32 a = (fade_mode == 2) ? fade_from : fade_end;
        f32 z = 0.0f;
        f32 b = (s == 1) ? fade_from : z;
        dt = fade_target + dt;
        fade_target = dt;
        f32 t = fade_duration > dt ? dt : fade_duration;
        fade_target = t;
        if (!(t < z)) {
            f32 r = t / fade_duration;
            alpha = r;
            {
                f32 a_ = b;
                f32 b_ = a;
                f32 t = s == 2 ? 1.0f - r : r;
                f32 p = (b_ - a_) * t;
                r = a_ + p;
            }
            alpha = r;
            if (r == z && s == 2) {
                mode = 0;
                fade_mode = 0;
            } else if (r == fade_end && s == 1) {
                fade_mode = 0;
            }
        }
    }
}

static f32 g_unk00ad33bc;

// from lb1 batman/unk_00679810.cpp
void WorldMapBase::UpdatePointer(f32 dt) {
    if ((input_x < 0.0f && pointer_pos.x < (f64)0.05f) || (input_x > 0.0f && pointer_pos.x > 1.0 - 0.05f)) {
        input_x = 0.0f;
    }
    if ((input_y > 0.0f && pointer_pos.y < (f64)0.05f) || (input_y < 0.0f && pointer_pos.y > 1.0 - 0.05f)) {
        input_y = 0.0f;
    }
    VuVec target;
    target.x = input_x;
    target.y = -input_y;
    target -= pointer_velocity * g_unk0093a408;
    target = target * g_unk0093a410;
    pointer_velocity += target * dt;
    pointer_velocity.z = 0.0f;
    f32 len = pointer_velocity.Length();
    if (len > g_unk0093a40c) {
        pointer_velocity *= g_unk0093a40c / len;
    }
    pointer_pos += pointer_velocity * dt;
    VuVec limit = VuVec_Zero;
    NuVecMax((struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&limit);
    limit = g_unk0093a530;
    NuVecMin((struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&limit);
    f32 best = 2.0f;
    hover_location = -1;
    for (i32 i = 0; i <= path_to; i++) {
        if (maps[map].locations[i].area == 0 || i == maps[map].current) {
            continue;
        }
        VuVec d = maps[map].locations[i].pos - pointer_pos;
        d.z = 0.0f;
        f32 dist2 = d.LengthSq();
        f32 radius2 = maps[map].pointer_radius * maps[map].pointer_radius;
        if (dist2 > radius2) {
            continue;
        }
        if (dist2 < best) {
            best = dist2;
        }
        if (dist2 == best) {
            hover_location = i;
        }
    }
    g_unk00ad33bc += dt;
    if (input_x != 0.0f || input_y != 0.0f) {
        g_unk00ad33bc = 0.0f;
    }
    if (g_unk00ad33bc > 1.0f || fade_mode == 3 || fade_mode == 4) {
        if (hover_location >= 0) {
            VuVec p = maps[map].locations[hover_location].pos;
            VuVec d = p - pointer_pos;
            pointer_pos += d * 0.02f;
        }
    }
}

void WorldMapBase::UpdateLocationNodesScale(f32 dt, i32 reset) {
    for (i32 i = 0; i < maps[map].count; i++) {
        f32 *s = &maps[map].locations[i].scale;
        if (reset) {
            *s = 0.0f;
            maps[map].locations[i].scaling = 0;
        } else if (maps[map].locations[i].scaling != 0) {
            *s += dt / g_unk0093a548;
            *s = 1.0f < *s ? 1.0f : *s;
            *s = 0.0f > *s ? 0.0f : *s;
        }
    }
}

WorldMapFootstep &WorldMapFootstep::operator=(const WorldMapFootstep &o) {
    id = o.id;
    pos = o.pos;
    dir = o.dir;
    time = o.time;
    return *this;
}

void WorldMapBase::ResetFootsteps() {
    for (i32 i = 0; i < 8; i++) {
        i420 = 0;
        footstep_count = 0;
        steps[i].id = -1;
    }
}

WorldMapLocation *WorldMapBase::GetLocation(WMAREA_s const *area, i32 *map) {
    for (i32 m = 0; m < map_count; m++) {
        for (u32 i = 0; i < (u32)maps[m].count; i++) {
            if (maps[m].locations[i].area == area) {
                if (map != 0) {
                    *map = m;
                }
                return &maps[m].locations[i];
            }
        }
    }
    return 0;
}

i32 WorldMapBase::FUN_006464f0(WMAREA_s const *area) {
    if (area->flags & 4) {
        return 1;
    }
    if (area->flags & 0x40) {
        return 0;
    }
    if (area->episode < 6 && area->episode >= 0) {
        return 0;
    }
    return 1;
}

i32 WorldMapBase::GetLocationId(int id) const {
    for (i32 i = 0; i < maps[map].count; i++) {
        if (maps[map].locations[i].id == id) {
            return i;
        }
    }
    return maps[map].current;
}

i32 WorldMapBase::GetLocationId(char *name) const {
    for (i32 i = 0; i < maps[map].count; i++) {
        if (maps[map].locations[i].area != 0 && NuStrICmp(name, maps[map].locations[i].area->name) == 0) {
            return i;
        }
    }
    return -1;
}

f32 PcInputAspectRatio();

static inline f32 WMBlend(f32 x, f32 t) {
    f32 p = (f32)((1.0 - t * 2.0) * x);
    return p + t;
}

VuVec WorldMapBase::GetDefaultCameraPosition() const {
    f32 zmax = maps[map].zoom_interactive_max;
    VuVec v = g_unk0093a530 * 0.5f * zmax;
    v.x = v.x / maps[map].aspect_ratio;
    v.y /= PcInputAspectRatio();
    VuVec r = pointer_pos;
    r.x = (f32)((1.0 - v.x * 2.0) * r.x) + v.x;
    r.y = (f32)((1.0 - v.y * 2.0) * r.y) + v.y;
    r.z += v.z;
    return r;
}

void WorldMapBase::GetBounds(VuVec *mn, VuVec *mx) {
    i32 n = 0;
    for (i32 i = 0; i < maps[map].count; i++) {
        WorldMapLocation *location = &maps[map].locations[i];
        if (location->area != 0) {
            VuVec p = location->pos;
            if (n == 0) {
                *mn = *mx = p;
            } else {
                NuVecMin((struct nuvec_s *)mn, (struct nuvec_s *)mn, (struct nuvec_s *)&p);
                NuVecMax((struct nuvec_s *)mx, (struct nuvec_s *)mx, (struct nuvec_s *)&p);
            }
            n++;
        }
    }
}

i32 WorldMapBase::GetLastCompletedLocationId() const {
    i32 episode = map;
    i32 last = -1;
    i32 current = maps[episode].current;
    for (i32 i = 0; i < maps[episode].count; i++) {
        WorldMapLocation *location = &maps[episode].locations[i];
        if (location->area != 0 && i != current &&
            (location->complete == 0 || (location->area->flags & 4) || location->area->episode != episode)) {
            break;
        }
        last = i;
    }
    return last;
}

WMAREA_s *WorldMapBase::FUN_00646850() {
    if (hover_location >= 0 && !IsFading() && i3d8 == 0 && f3e4 == 1.0f) {
        return maps[map].locations[hover_location].area;
    }
    return 0;
}

void WorldMapBase::FUN_006468a0() {
    if (hover_location >= 0) {
        ZoomToLocation(hover_location, 5.0f, maps[map].zoom_interactive_min);
    }
}

void WorldMapBase::parse_worldmap_start(NUFPAR *fp) {
    WorldMapInfo *info = &g_unk00ad33c0.maps[g_unk00ad33c0.map_count];
    info->current = 0;
    info->count = 0;
    info->background_name[0] = 0;
    info->locations =
        g_unk00ad33c0.map_count != 0
            ? &g_unk00ad33c0.maps[g_unk00ad33c0.map_count - 1].locations[g_unk00ad33c0.maps[g_unk00ad33c0.map_count - 1].count]
            : g_unk00ad3ad0;
}

void WorldMapBase::parse_worldmap_end(NUFPAR *fp) {
    g_unk00ad33c0.map_count++;
}

void WorldMapBase::parse_zoomplaybackminmax(NUFPAR *fp) {
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].zoom_playback_min = NuFParGetFloat(fp);
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].zoom_playback_max = NuFParGetFloat(fp);
}

void WorldMapBase::parse_zoominteractiveminmax(NUFPAR *fp) {
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].zoom_interactive_min = NuFParGetFloat(fp);
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].zoom_interactive_max = NuFParGetFloat(fp);
}

void WorldMapBase::parse_pointerradius(NUFPAR *fp) {
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].pointer_radius = NuFParGetFloat(fp);
}

void WorldMapBase::parse_magnificationfactor(NUFPAR *fp) {
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].magnification = NuFParGetFloat(fp);
}

void WorldMapBase::parse_colour_mainline(NUFPAR *fp) {
    WMCOLOUR_s colour;
    colour.r = NuFParGetFloat(fp) / 255.0;
    colour.g = NuFParGetFloat(fp) / 255.0;
    colour.b = NuFParGetFloat(fp) / 255.0;
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].colour_mainline = colour;
}

void WorldMapBase::parse_colour_nextlocationnode(NUFPAR *fp) {
    WMCOLOUR_s colour;
    colour.r = NuFParGetFloat(fp) / 255.0;
    colour.g = NuFParGetFloat(fp) / 255.0;
    colour.b = NuFParGetFloat(fp) / 255.0;
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].colour_nextlocation = colour;
}

void WorldMapBase::parse_colour_footsteps(NUFPAR *fp) {
    WMCOLOUR_s colour;
    colour.r = NuFParGetFloat(fp) / 255.0;
    colour.g = NuFParGetFloat(fp) / 255.0;
    colour.b = NuFParGetFloat(fp) / 255.0;
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].colour_footsteps = colour;
}

void WorldMapBase::parse_mapimagefilename(NUFPAR *fp) {
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40) {
        NuStrCpy(g_unk00ad33c0.maps[g_unk00ad33c0.map_count].background_name, fp->word_buf);
    }
}

void WorldMapBase::parse_mapimageaspectratio(NUFPAR *fp) {
    g_unk00ad33c0.maps[g_unk00ad33c0.map_count].aspect_ratio = NuFParGetFloat(fp);
}

WorldMapLocation &WorldMapLocation::operator=(const WorldMapLocation &o) {
    pos = o.pos;
    v10 = o.v10;
    area = o.area;
    f24 = o.f24;
    type = o.type;
    i2c = o.i2c;
    complete = o.complete;
    id = o.id;
    scale = o.scale;
    scaling = o.scaling;
    return *this;
}

extern "C" i32 g_unk0099561c;

void WorldMapBase::LoadSettings() {
    map_count = 0;
    NUFPAR *fp = NuFParCreate("stuff\\maps\\worldmap_data.txt");
    if (fp == 0) {
        g_unk0099561c = 1;
        return;
    }
    NuFParPushCom(fp, g_unk0093a428);
    while (NuFParGetLine(fp)) {
        if (NuFParGetWord(fp)) {
            NuFParInterpretWord(fp);
        }
    }
    NuFParDestroy(fp);
}

void WorldMapBase::FUN_00646cd0() {
    UpdateLocationNodesScale(0.0f, 1);
}

void WorldMapBase::SetMap(i32 index) {
    i32 clamped = index < 0 ? 0 : index;
    clamped = map_count - 1 < clamped ? map_count - 1 : clamped;
    if (map != clamped) {
        map = clamped;
        LoadBackground();
    }
}

void WorldMapBase::Initialise(variptr_u *buf, variptr_u *end) {
    texture_count = 0;
    textures[0] = 0;
    textures[1] = 0;
    textures[2] = 0;
    textures[3] = 0;
    textures[4] = 0;
    textures[5] = 0;
    char *p = buf->char_ptr;
    buffer_start = p;
    buffer.char_ptr = p;
    p += 0x900000;
    buf->char_ptr = p;
    buffer_end = p;
    for (i32 i = 0; i < map_count; i++) {
        SetMap(i);
    }
}

extern "C" numtl_s *NuMtlCreate(i32 count);
extern "C" numtl_s *NuMtlCreate3D(i32 count);
extern "C" i32 StartupGameFlag0;
extern f32 g_unk0093a544;

void WorldMapBase::InitializePerm(variptr_u *buf, variptr_u *end) {
    m6ec = NuMtlCreate(1);
    m6ec->attribs.z_mode = 0;
    m6ec->attribs.alpha_mode = 1;
    NuMtlUpdate(m6ec);
    m6e8 = NuMtlCreate(1);
    m6e8->attribs.z_mode = 0;
    m6e8->attribs.alpha_mode = 2;
    NuMtlUpdate(m6e8);
    m6e4 = NuMtlCreate(1);
    m6e4->attribs.z_mode = 2;
    m6e4->attribs.alpha_mode = 1;
    NuMtlUpdate(m6e4);
    magnifier_material = NuMtlCreate(1);
    magnifier_material->diffuse_r = 0.0f;
    magnifier_material->diffuse_g = 0.0f;
    magnifier_material->diffuse_b = 0.0f;
    magnifier_material->attribs.z_mode = 2;
    magnifier_material->attribs.alpha_mode = 1;
    magnifier_material->attribs.filter_mode = 2;
    magnifier_material->tex_id = NuTexRead("stuff/maps/magnifier", buf, *end);
    NuMtlUpdate(magnifier_material);
    m6f0 = NuMtlCreate(1);
    m6f0->attribs.z_mode = 1;
    m6f0->attribs.alpha_mode = 1;
    NuMtlUpdate(m6f0);
    materials[0] = NuMtlCreate(1);
    materials[0]->diffuse_r = 0.0f;
    materials[0]->diffuse_g = 0.0f;
    materials[0]->diffuse_b = 0.0f;
    materials[0]->attribs.z_mode = 1;
    materials[0]->attribs.alpha_mode = 1;
    materials[0]->attribs.filter_mode = 2;
    materials[0]->tex_id = 0;
    NuMtlUpdate(materials[0]);
    materials[1] = NuMtlCreate3D(1);
    materials[1]->diffuse_r = 0.0f;
    materials[1]->diffuse_g = 0.0f;
    materials[1]->diffuse_b = 0.0f;
    materials[1]->attribs.z_mode = 1;
    materials[1]->attribs.alpha_mode = 1;
    materials[1]->attribs.filter_mode = 2;
    materials[1]->tex_id = 0;
    NuMtlUpdate(materials[1]);
    m6fc = NuMtlCreate(1);
    m6fc->attribs.z_mode = 2;
    m6fc->attribs.alpha_mode = 1;
    NuMtlUpdate(m6fc);
    fade_end = 1.0f;
    mode = 0;
    alpha = 0.0f;
    fade_mode = 0;
    fade_duration = g_unk0093a3fc;
    pointer_pos.y = 0.5f;
    pointer_pos.x = 0.5f;
    pointer_pos.z = 0.0f;
    LoadSettings();
    Initialise(buf, end);
    SetMap(0);
    line_width = g_unk008391fc;
    if (StartupGameFlag0 != 0) {
        fade_time = g_unk0093a544;
    } else {
        fade_time = g_unk0093a544 * 0.5;
    }
    i420 = 0;
    i0 = 1;
}

extern i32 g_unk00ad33f0;
extern i32 g_unk00ad33f4;

struct CutStopInfo_unk {
    u8 pad0[0x58];
    f32 f58; // 0x58
};

extern CutStopInfo_unk *g_unk00ace880;

static inline f32 WMMax(f32 a, f32 b) {
    return a > b ? a : b;
}

void WorldMapBase::UpdatePlayback(f32 dt) {
    dt = f688 + dt;
    f688 = dt;
    dt = f678 > f688 ? f688 : f678;
    f688 = dt;
    if (i630 == 0 && dt == f678) {
        if (g_unk00ad33f0 == 1 && g_unk00ad33f4 == 1) {
            FadeOut(g_unk0093a400);
        }
        i630 = 1;
        f68c = f67c;
        f658 = 0.0f;
        f654 = 0.0f;
        v640 = v690;
        f650 = 2.0f;
        return;
    }
    if (f68c != f67c) {
        f32 start = (1.0 - (NuSinApprox_00645000(0x4ccc) + 1.0) * 0.5) * f67c;
        dt = dt / f678;
        dt = dt * (1.0 - 0.1f) + 0.05f;
        dt = (1.0 - (NuSinApprox_00645000(0x4000 - (i32)(dt * -32768.0)) + 1.0) * 0.5) * f67c;
        dt = dt - start * 0.5;
        dt = dt / (1.0 - start);
        f68c = dt;
        dt = f67c > f68c ? f68c : f67c;
        f68c = dt;
        f68c = WMMax(f68c, 0.0f);
    }
}

void WorldMapBase::ZoomFull(f32 duration) {
    fade_duration = duration;
    zoom_rate = 1.0f / f410;
    zoom_scale = maps[map].zoom_interactive_max;
    fade_mode = 4;
    fade_target = 0.0f;
    zoom_from = camera_pos;
    zoom_to = GetDefaultCameraPosition();
    g_unk00ad37ac = g_unk0093a3fc;
    g_unk00ad37a8 = 0.0f;
}

void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);

static inline f32 WMRecip(f32 a) {
    return 1.0f / a;
}

void WorldMapBase::UpdateFootsteps(f32 dt) {
    if (IsZooming()) {
        fade_target += dt;
        if (IsZoomingFull()) {
            zoom_to = GetDefaultCameraPosition();
        }
        f32 rate = zoom_rate;
        f32 scale = zoom_scale;
        VuVec from = zoom_from;
        VuVec to = zoom_to;
        if (fade_target > fade_duration) {
            fade_mode = 0;
            fade_target = fade_duration;
        }
        f32 t = fade_target / fade_duration;
        t = (1.0 - (NuSinApprox_00645000(0x4000 - (i32)(t * -32768.0)) + 1.0) * 0.5);
        t = (1.0 - (NuSinApprox_00645000(0x4000 - (i32)(t * -32768.0)) + 1.0) * 0.5);
        f410 = WMRecip(rate * (1.0f - t) + scale * t);
        camera_pos = from * (1.0f - t) + to * t;
    } else if (mode == 1) {
        VuVec *target = i630 != 0 ? &v640 : &v690;
        SeekVec((struct nuvec_s *)&camera_pos, (struct nuvec_s *)&camera_pos, (struct nuvec_s *)target,
                i630 != 0 ? g_unk0093a54c * dt : g_unk0093a550 * dt);
        f32 t = NuFdiv(f688, f678);
        f410 = 1.0f - NuFabs(NuSinApprox_00645000(0x4000 - (i32)(t * -32768.0)));
        f410 = f410 * (maps[map].zoom_playback_max - maps[map].zoom_playback_min);
        f410 = WMRecip(f410 + maps[map].zoom_playback_min);
    } else if (mode == 2) {
        if (f410 == 1.0f / maps[map].zoom_interactive_max) {
            camera_pos = GetDefaultCameraPosition();
        }
    }
    VuVec top_left = VuVec_X * -1.0f + VuVec_Y;
    VuVec bottom_right = VuVec_Y * -1.0f + VuVec_X;
    ScreenToWorld(&top_left);
    ScreenToWorld(&bottom_right);
    camera_pos.x -= top_left.x < 0.0f ? top_left.x : 0.0f;
    camera_pos.x -= bottom_right.x > 1.0f ? bottom_right.x - 1.0f : 0.0f;
    camera_pos.y -= top_left.y < 0.0f ? top_left.y : 0.0f;
    camera_pos.y -= bottom_right.y > 1.0f ? bottom_right.y - 1.0f : 0.0f;
}

extern i32 Paused;

static inline void WMNormalise(VuVec *v) {
    NuVecNorm((struct nuvec_s *)v, (struct nuvec_s *)v);
    v->w = 1.0f;
}

void WorldMapBase::UpdateCamera(f32 dt) {
    for (i32 i = 0; i < 8; i++) {
        steps[i].Update(dt);
    }
    if (i630 != 0 && (g_unk00ace880 == 0 || g_unk00ace880->f58 == 0.0f)) {
        f32 t = f650 * 0.5;
        if (t >= 1.0f) {
            f650 = 0.0f;
            f654 = f658;
            f32 r = NuRandFloat() * 2.0f - 1.0;
            r = r * 3.142f;
            f32 turn = (NuFabs(r) > 1.571f ? NuFabs(r) : 1.571f) * NuFabs(r) / r;
            f658 += turn;
        }
        f32 angle = f654 + (f658 - f654) * (1.0 - (NuSinApprox_00645000(0x4000 - (i32)(t * -32768.0)) + 1.0) * 0.5);
        i32 a = (i32)(angle * 32768.0 / 3.142f);
        v6a0 = VuVec(0.0f, 0.0f, 0.0f, 1.0f);
        v6a0.x = NuSinApprox_00645000(a);
        v6a0.y = NuSinApprox_00645000(a + 0x4000);
        v660 = v690 + v6a0 * g_unk0093a404;
        VuVec target = v660;
        v6a0 = target - v640;
        WMNormalise(&v6a0);
        f32 step = dt;
        step *= 0.02f;
        v640 += v6a0 * step;
        f650 += dt;
    } else if (show_footsteps != 1) {
        return;
    }
    VuVec *pos = i630 != 0 ? &v640 : &v690;
    if ((*pos - steps[i420].pos).Length() > g_unk008391fc) {
        footstep_count = i420;
        i420 = (i420 + 1) % 8;
        steps[i420] = WorldMapFootstep(i420 % 2, pos, &v6a0);
    }
}

void WorldMapBase::Update(f32 dt) {
    if (i0 == 0) {
        return;
    }
    if (mode == 1 || mode == 2 || alpha > 0.0f) {
        if (Paused && mode != 2) {
            dt = 0.0f;
        }
        Draw();
        if (!IsZooming() && mode == 1) {
            UpdatePlayback(dt);
            UpdateCamera(dt);
        }
        if (mode == 2 && !IsFading() && i3d8 == 0 && f3e4 == 1.0f) {
            UpdatePointer(dt);
        } else {
            hover_location = -1;
        }
        UpdateLocationNodesScale(dt, 0);
        UpdateFootsteps(dt);
        UpdateFade(dt);
    }
}

extern "C" i32 FreePlay;

void WorldMapBase::FUN_00647ee0(f32 duration, f32 end, f32 fade, i32 flags) {
    if (i0 == 0) {
        return;
    }
    if (path_from == path_to && path_from == -1) {
        path_from = path_to = maps[map].current;
    }
    path_from = path_from == -1 ? maps[map].current : path_from;
    path_to = path_to == -1 ? maps[map].current : path_to;
    ResetFootsteps();
    UpdateLocationNodesScale(0.0f, 1);
    if (!FreePlay && path_from < path_to && g_unk00ace880 == 0) {
        for (i32 i = path_from; i < path_to; i++) {
            if (maps[map].locations[i].i2c == path_to) {
                path_to = i;
                break;
            }
        }
    }
    f67c = GetTotalDistance(path_from, path_to);
    f68c = 0.0f;
    f688 = 0.0f;
    f678 = path_from == path_to ? 0.0f : maps[map].locations[path_to].f24;
    f678 = duration > 0.0f ? duration : f678;
    v690 = maps[map].locations[path_from].pos;
    v3f0 = VuVec(0.0f, 0.0f, 0.0f, 1.0f);
    fade_mode = 0;
    if (path_from == maps[map].current && mode == 2) {
        ZoomToLocation(maps[map].current, g_unk0093a3fc, maps[map].zoom_playback_min);
    } else {
        fade_end = end > 0.0f ? end : fade_end;
        FadeIn(fade, 0.0f);
        camera_pos = v690;
    }
    mode = 1;
    i630 = 0;
    i680 = -1;
    i684 = -1;
    i34 = flags != 0;
    UpdatePlayback(0.0f);
    UpdateFootsteps(0.0f);
    g_unk00ad37ac = g_unk0093a3fc;
    g_unk00ad37a8 = 0.0f;
}

extern i32 g_unk00915eb0;

static inline f32 WMMin(f32 a, f32 b) {
    return a < b ? a : b;
}

// from lb1 batman/unk_00679810.cpp
void WorldMapBase::ToggleInteractive(i32 a) {
    if (g_unk0099561c != 0 || g_unk00915eb0 == 0) {
        return;
    }
    hover_location = -1;
    if (mode == 2) {
        if (a != 0) {
            FadeOut(g_unk0093a414);
            fade_target = fade_target - g_unk0093a418;
            if (i3d8 == 1) {
                f32 t = 1.0f < f3dc / f3e0 ? 1.0f : f3dc / f3e0;
                t = 0.0 > t ? 0.0f : t;
                f3dc = (1.0f - t) * g_unk0093a420;
            } else {
                f3dc = 0.0f;
            }
            f3e0 = g_unk0093a420;
            i3d8 = 2;
            return;
        }
        mode = 0;
        return;
    }
    ResetFootsteps();
    UpdateLocationNodesScale(0.0f, 1);
    path_from = 0;
    i32 id;
    if (GetLastCompletedLocationId() < 0) {
        id = 0;
    } else {
        id = GetLastCompletedLocationId();
    }
    path_to = id;
    f68c = GetTotalDistance(0, path_to);
    pointer_velocity.SetOrigin();
    pointer_pos = maps[map].locations[path_to].pos;
    camera_pos = GetDefaultCameraPosition();
    v3f0.SetOrigin();
    f410 = 1.0f / maps[map].zoom_interactive_max;
    mode = 2;
    fade_end = 1.0f;
    FadeIn(g_unk0093a414, 0.0f);
    i3d8 = 1;
    f3ec = 0.0f;
    f3e8 = 0.0f;
    f3dc = -g_unk0093a424;
    f3e0 = g_unk0093a41c;
    UpdateFootsteps(0.0f);
}

void WorldMapBase::parse_location(NUFPAR *fp) {
    WorldMapInfo *info = &g_unk00ad33c0.maps[g_unk00ad33c0.map_count];
    WorldMapLocation *loc = &info->locations[info->count];
    WorldMapLocation tmp;
    tmp.pos.z = 0.0f;
    tmp.pos.y = 0.0f;
    tmp.pos.x = 0.0f;
    tmp.v10.z = 0.0f;
    tmp.v10.y = 0.0f;
    tmp.v10.x = 0.0f;
    tmp.f24 = 20.0f;
    tmp.scale = 1.0f;
    info->count++;
    tmp.area = 0;
    tmp.type = 0;
    tmp.complete = 0;
    tmp.i2c = -1;
    tmp.id = -1;
    tmp.scaling = 0;
    *loc = tmp;
    while (NuFParGetWord(fp) != 0) {
        if (NuStrICmp(fp->word_buf, "position") == 0) {
            loc->pos.x = NuFParGetFloat(fp);
            loc->pos.y = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "nameoffset") == 0) {
            loc->v10.x = NuFParGetFloat(fp);
            loc->v10.y = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "levelfilename") == 0 && NuFParGetWord(fp) != 0) {
            loc->area = (WMAREA_s *)Area_FindByName(fp->word_buf, 0);
            if (loc->area != 0 && (loc->area->flags & 0x40) != 0) {
                info->current = info->count - 1;
            }
        } else if (NuStrICmp(fp->word_buf, "levelloadtime") == 0) {
            loc->f24 = NuFParGetFloat(fp);
        } else if (NuStrICmp(fp->word_buf, "nextleggoby") == 0 && NuFParGetWord(fp) != 0) {
            if (NuStrICmp(fp->word_buf, "GOBY_BIPED") == 0) {
                loc->type = 1;
            } else {
                loc->type = NuStrICmp(fp->word_buf, "GOBY_TELEPORT") == 0 ? 2 : 0;
            }
        } else if (NuStrICmp(fp->word_buf, "arriveatbycutscene") == 0) {
            loc->i2c = NuFParGetInt(fp);
        } else if (NuStrICmp(fp->word_buf, "cutscenelocationid") == 0) {
            loc->id = NuFParGetInt(fp);
        }
    }
}

i32 CutScenePlayer_Active();

void WorldMapBase::FUN_006486c0(WMAREA_s *from, WMAREA_s *to, f32 time, i32 flags) {
    if (i0 == 0) {
        return;
    }
    i32 new_map = 0;
    WMAREA_s *area = maps[map].locations[maps[map].current].area;
    if (from == 0 || CutScenePlayer_Active()) {
        from = area;
    }
    if (to == 0 || CutScenePlayer_Active()) {
        to = area;
    }
    if (from != area) {
        new_map = from->episode;
    }
    if (to != area) {
        new_map = to->episode;
    }
    bool bonus = true;
    if (FUN_006464f0(from)) {
        area = from;
    } else if (FUN_006464f0(to)) {
        area = to;
    } else {
        bonus = false;
    }
    if (bonus) {
        i32 found;
        if (GetLocation(area, &found) != 0) {
            new_map = found;
            from = to = area;
        }
    }
    SetMap(new_map);
    path_from = GetLocationId(from->name);
    path_to = GetLocationId(to->name);
    FUN_00647ee0(-1.0f, -1.0f, time, flags);
}
