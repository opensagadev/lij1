// legogame/unk_00645200.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include <string.h>

// Raw view of AREADATA_s.
struct WMAREA_s {
    u8 pad00[0x40];
    char name[0x3c]; // 0x40
    u32 flags;       // 0x7c
    u8 pad80[0x84 - 0x80];
    u8 id; // 0x84
    u8 pad85[0x8e - 0x85];
    i8 b8e; // 0x8e
};

// Mac: class VuVec.
struct __declspec(align(16)) VuVec {
    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }

    VuVec &operator=(const VuVec &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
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

// Mac: WorldMapLocation (0x50 bytes, 16 of them in WorldMapInfo).
struct WorldMapLocation {
    WorldMapLocation &operator=(const WorldMapLocation &o);

    VuVec pos;      // 0x00
    VuVec v10;      // 0x10
    WMAREA_s *area; // 0x20
    f32 f24;        // 0x24
    i32 type;       // 0x28, 2 = not on the path
    i32 i2c;        // 0x2c
    i32 open;       // 0x30
    i32 complete;   // 0x34
    i32 id;         // 0x38
    f32 scale;      // 0x3c
    i32 scaling;    // 0x40
    i32 i44;        // 0x44
};

struct WMCOLOUR_s {
    f32 r, g, b;
};

// FUNCTION: LEGOINDY 0x00645200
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

// FUNCTION: LEGOINDY 0x00645210
void VecMinView::Min(VecMinView *o) {
    NuVecMin((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

// FUNCTION: LEGOINDY 0x00645230
void VecMinView::Max(VecMinView *o) {
    NuVecMax((struct nuvec_s *)this, (struct nuvec_s *)this, (struct nuvec_s *)o);
}

struct Unk_lb1x00678d20_s {
    u8 unk_00[0x220];
    f32 value; // 0x220
    void Set(f32 v);
};

struct Unk_lb1x00678d30_s {
    u8 unk_00[0x38];
    i32 value; // 0x38
    i32 Get();
};

struct Unk_006453d0_s {
    u8 unk_00[0x28];
    i32 value; // 0x28
    i32 *Get();
};

struct Unk_lb1x00678df0_s {
    u8 unk_00[0x884];
    f32 value; // 0x884
    f32 Get();
};

struct Unk_lb1x00678d50_s {
    u8 unk_00[0x8b0];
    i32 state; // 0x8b0
    i32 IsState1();
    i32 IsState2();
    i32 IsState3();
    i32 IsState4();
    i32 IsState1Or2();
    i32 IsState3Or4();
};

struct Unk_lb1x00678de0_Entry {
    u8 unk_00[0x50];
};

struct Unk_lb1x00678de0_s {
    u8 unk_00[0x370];
    Unk_lb1x00678de0_Entry entries[1]; // 0x370
    Unk_lb1x00678de0_Entry *Get(i32 i);
};

WorldMapLocation &WorldMapLocation::operator=(const WorldMapLocation &o) {
    pos = o.pos;
    v10 = o.v10;
    area = o.area;
    f24 = o.f24;
    type = o.type;
    i2c = o.i2c;
    open = o.open;
    complete = o.complete;
    id = o.id;
    scale = o.scale;
    scaling = o.scaling;
    i44 = o.i44;
    return *this;
}

struct WorldMapInfoView {
    i32 cur; // 0x360
    u8 pad4[0x10 - 4];
    WorldMapLocation locations[16];
    i32 count; // 0x870
};

struct NuVec {
    f32 x, y, z;
    f32 LengthSquared() const;
};

// FUNCTION: LEGOINDY 0x00645250
// name is a pairing hint (saga-pc-guess): verify
f32 NuVec::LengthSquared() const {
    return x * x + y * y + z * z;
}

// FUNCTION: LEGOINDY 0x006453d0
i32 *Unk_006453d0_s::Get() {
    return &value;
}

extern struct nugscn_s;

extern struct WORLDINFO_s;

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

class WorldMapBase {
  public:
    static void parse_worldmap_end(NUFPAR *fp);
    static void parse_levelpath(NUFPAR *fp);
    static void parse_location(NUFPAR *fp);
    static void parse_reversedirection(NUFPAR *fp);
    static void parse_zoomplaybackminmax(NUFPAR *fp);
    static void parse_zoominteractiveminmax(NUFPAR *fp);
    static void parse_pointerradius(NUFPAR *fp);
    static void parse_magnificationfactor(NUFPAR *fp);
    static void parse_colour_mainline(NUFPAR *fp);
    static void parse_colour_nextlocationnode(NUFPAR *fp);
    static void parse_mapimagefilename(NUFPAR *fp);
    static void parse_overlayimagefilename(NUFPAR *fp);
    static void parse_episodeid(NUFPAR *fp);
    static void parse_specialobjectname(NUFPAR *fp);
    static void parse_mapimageaspectratio(NUFPAR *fp);
    void LoadSettings(char *name);
    static void parse_worldmap_start(NUFPAR *fp);
    i32 GetLocationId(int id) const;
    i32 GetLocationId(char *name) const;
    WorldMapLocation *GetLocation(WMAREA_s const *area);
    i32 GetLastCompletedLocationId() const;
    void GetBounds(VuVec *mn, VuVec *mx);
    void SetAreaOpenComplete(i32 area_id, i32 open, i32 complete);
    void FadeIn(f32 duration, f32 target);
    void FadeOut(f32 duration);
    void UpdateFade(f32 dt);
    void UpdateLocationNodesScale(f32 dt, i32 reset);
    void FUN_00646cd0();
    f32 GetTotalDistance(int from, int to);
    VuVec GetDefaultCameraPosition() const;
    void ZoomFull(f32 duration);
    void UpdatePointer(f32 dt);
    void Unklb1x00679170(f32 dt);
    void Unklb1x005c40b0(VuVec *out, VuVec *in);
    void ToggleInteractive(int a, int b);
    void Unklb1x006792c0(f32 dt);
    void Unklb1x00679020(i32 id, f32 duration, f32 scale);
    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    virtual void InitializeLevel(WORLDINFO_s *world);
    virtual void ActivateLevel(WORLDINFO_s *world);
    virtual void DumpLevel(WORLDINFO_s *world);
    virtual i32 GetDoesLevelLoadRender() const;
    virtual const char *GetClassNameA() const;
    virtual i32 GetUsesStrobePattern() const;
    virtual i32 GetUsesWhiteNoise() const;
    virtual i32 GetUsesInterlacePattern() const;
    virtual i32 GetUsesOverlayTexture() const;
    virtual void Update(f32 dt);
    virtual void Render();
    virtual i32 ShouldUpdate() const;
    virtual i32 IsVisible() const;
    virtual i32 RenderWhenPaused() const;
    virtual i32 IsCameraTarget() const;
    virtual i32 IsInteractiveMode() const;
    virtual f32 Unk00000044();
    virtual void Unk00000048();
    virtual void Unk0000004c();
    virtual void Unk00000050();
    virtual i32 Unk00000054();
    virtual void Unk00000058();
    virtual f32 Unk0000005c();

    // members start at 0x10: the vfptr is padded to the 16-byte alignment
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    u8 pad090[0x100 - 0x90];
    VuVec v100; // 0x100
    u8 pad110[0x220 - 0x110];
    f32 f220; // 0x220
    u8 pad224[0x230 - 0x224];
    i32 reverse_direction; // 0x230
    u8 pad234[0x23c - 0x234];
    char map_name[0x40];     // 0x23c
    char overlay_name[0x40]; // 0x27c
    u8 pad2bc[0x340 - 0x2bc];
    i32 active;     // 0x340
    i32 episode_id; // 0x344
    i32 mode;       // 0x348, 1 = interactive, 2 = playback
    u8 pad34c[0x360 - 0x34c];
    i32 i360; // 0x360, WorldMapInfo starts here
    u8 pad364[0x370 - 0x364];
    WorldMapLocation locations[16]; // 0x370
    i32 location_count;             // 0x870
    // 0x874..0x8a8 sit in the WorldMapInfo member at 0x360 (its defaults are
    // set in WorldMapInfo::WorldMapInfo, 0x4f4540).
    f32 map_aspect_ratio;           // 0x874
    f32 zoom_playback_min;          // 0x878
    f32 zoom_playback_max;          // 0x87c
    f32 zoom_interactive_min;       // 0x880
    f32 zoom_interactive_max;       // 0x884
    f32 pointer_radius;             // 0x888
    f32 magnification;              // 0x88c
    WMCOLOUR_s colour_mainline;     // 0x890
    WMCOLOUR_s colour_nextlocation; // 0x89c
    u8 pad8a8[0x8b0 - 0x8a8];
    i32 fade_mode;     // 0x8b0, 1 = in, 2 = out
    f32 f8b4;          // 0x8b4
    f32 fade_from;     // 0x8b8
    f32 alpha;         // 0x8bc
    f32 fade_end;      // 0x8c0
    f32 zoom_rate;     // 0x8c4
    f32 zoom_scale;    // 0x8c8
    VuVec zoom_from;   // 0x8d0
    VuVec zoom_to;     // 0x8e0
    f32 fade_target;   // 0x8f0
    f32 fade_duration; // 0x8f4
    u8 pad8f8[0x900 - 0x8f8];
    VuVec v900;       // 0x900
    VuVec camera_pos; // 0x910
    f32 f920;         // 0x920
    i32 i924;         // 0x924
    i32 location_idx; // 0x928
    u8 pad92c[0x930 - 0x92c];
    VuVec v930;           // 0x930
    VuVec v940;           // 0x940
    i32 i950;             // 0x950, hovered location index
    WMAREA_s *hover_area; // 0x954
    nugscn_s *scene;      // 0x958

    struct {
        i32 a, b, c;
    } v95c; // 0x95c
};

// FUNCTION: LEGOINDY 0x00646cd0
void WorldMapBase::FUN_00646cd0() {
    UpdateLocationNodesScale(0.0f, 1);
}
