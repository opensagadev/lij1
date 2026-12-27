// nu2api/nu3d/unk_00701180.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/numath/numtx_api.h"

extern "C" f32 NuFsqrt(f32 f);

// Not paired with a LIJ1 address: the functions here need it.
static void OccluderVecSub(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

// saga-pc's VuVec
struct __declspec(align(16)) NUVEC4 {
    union {
        struct {
            f32 x, y, z;
        };

        NUVEC xyz;
    };

    f32 w;

    NUVEC4() {
    }

    NUVEC4(f32 x, f32 y, f32 z, f32 w);
    f32 Dot(const NUVEC4 &o) const;
    void Cross(const NUVEC4 &a, const NUVEC4 &b);

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }

    NUVEC4 &Set(const NUVEC4 &v) {
        SetXYZW(v.x, v.y, v.z, v.w);
        return *this;
    }

    NUVEC4 operator-(const NUVEC4 &o) const {
        NUVEC4 difference;
        OccluderVecSub(difference.xyz, xyz, o.xyz);
        return difference;
    }

    NUVEC4 operator+(const NUVEC4 &o) const {
        NUVEC4 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    NUVEC4 operator-() const {
        NUVEC4 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        result.w = 1.0f;
        return result;
    }
};
struct nuvec_s;
struct numtx_s;

struct NuPostFilterGen {
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuSSAOFilterGen : NuPostFilterGen {
    NuSSAOFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
};

struct Obj_lb1x007040d0 {
    char pad0[0x10];
    i32 v;
};

struct Zero5_006dba30 {
    i32 a, b, c, d, e;
    Zero5_006dba30();
};

struct Unk_006db980_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    i32 Get();
};

struct Unk_006db990_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

struct Unk_006db9a0_s {
    u8 unk_00[0x14];
    u8 value; // 0x14
    u8 Get();
};

struct Unk_006db9b0_s {
    u8 value; // 0x0
    u8 Get();
};

struct Unk_006dba10_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
    OccluderSet();
    ~OccluderSet();
    static struct numtl_s *ms_pZOnlyMtl3D;
    static struct numtl_s *ms_pZOnlyMtl2D;
    static struct numtl_s *ms_pAlphaMtl2D;
    void Init(u32, VARIPTR *, VARIPTR);
    struct PC_OCCLUDER_RECORD *occluders; // 0x00
    u32 *indices;                         // 0x04
    u32 capacity;                         // 0x08
    u32 count;                            // 0x0c
    u32 valid_count;                      // 0x10
    bool queries_prepared;                // 0x14
    u8 unknown_15[11];                    // 0x15
    NUMTX projection_matrix;              // 0x20
    NUMTX query_matrix;                   // 0x60
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void RenderOccluders(bool) const;
    void OnCameraSet();
    bool IsOccludedSphere(const NUVEC *, f32);
    void PrepareForQueries(const NUMTX *, const NUMTX *);
    static i32 SortByDepth(const void *, const void *);
    u32 GetCount();
    u32 GetCapacity();
    bool QueriesPrepared();
    void ResetQueries();
    void Clear();
};

struct PC_OCCLUDER_RECORD { // size 0xa0
    NUVEC4 vertices[4];     // 0x00
    NUVEC4 transformed[4];  // 0x40
    f32 min_x;              // 0x80
    f32 max_x;              // 0x84
    f32 min_y;              // 0x88
    f32 max_y;              // 0x8c
    f32 min_depth;          // 0x90
    f32 depth;              // 0x94
    u8 unknown_98[8];       // 0x98
};

// Not paired with a LIJ1 address: the functions here need it.
static inline void OccluderVertexSet(NUVEC4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

struct Cam006dccd0 {
    i32 f0;
    u8 b4, b5, b6;
    char pad7[0x30 - 7];
    f32 f30, f34, f38, f3c, f40;
    char pad44[0x54 - 0x44];
    f32 f54, f58, f5c;
    char pad60[0x160 - 0x60];
    f32 f160, f164, f168, f16c, f170, f174;
    char pad178[0x1260 - 0x178];
    i32 f1260;
    char pad1264[0x12e0 - 0x1264];
    i32 f12e0, f12e4;
    void Init();
};

struct PcShadowLight006dcbe0 {
    void SetParameterf(i32 parameter, f32 value);
};

// Display list item helpers (saga-pc nu2api/nu3d_includes.cpp). The
// Unk_InlineUser functions keep them alive and static until their callers are
// in this file.
struct DlItem {
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad_02[2]; // 0x2
    void *next;   // 0x4
};

struct DlCursor_006dc8b0 {
    u8 pad_00[0x24];
    char *current; // 0x24
};

#include "lb1/nu2api/numath/nuplane.h"

struct Unk_006dcb30_s {
    u8 unk_00[4];
    u8 value; // 0x4
};

typedef struct Unk_006dcb50_s {
    u8 unk_00[0x1260];
    i32 value; // 0x1260
} Unk_006dcb50_t;

struct Light612b70 {
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

struct Unk_006dcb90_s {
    u8 unk_000[0x268];
    u32 flags : 4; // 0x268
};

struct Unk_006dcb90_entry {
    i32 value_404;
    i32 value_408;
    u8 unk_40c[0x2d0 - 8];
};

struct Unk_006dcb90_owner {
    u8 unk_000[0x404];
    Unk_006dcb90_entry entries[1]; // 0x404
};

struct NuPostFilterParams_fee10 {
    f32 Get(i32 which);
};

typedef struct Unk_006dcc80_s {
    u8 unk_00[0x12e0];
    i32 value; // 0x12e0
} Unk_006dcc80_t;

struct Unk006dcca0 {
    ~Unk006dcca0();
};

struct Unk_006dccc0_s {
    Unk_006dccc0_s *Get();
};

struct PcFrustumGroup6dcd90 {
    u8 unknown_0000[0x180];
    NUPLANE planes[12]; // 0x180
    i32 plane_count;    // 0x240
    u8 unknown_0244[0x8c];
};

struct PlaneDotPoint {
    f32 x, y, z, w;
};

struct DynLight : Cam006dccd0 {
    char padx[0x12f0 - sizeof(Cam006dccd0)];
};

// Leaves w unwritten, and the copy below takes that word too.
// Not paired with a LIJ1 address: the functions here need it.
static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

struct Unk006de350Set { // stride 0x2d0
    nuvec_s endpoint0;  // 0x00
    f32 w0;
    nuvec_s endpoint1; // 0x10
    f32 w1;
    f32 shadow_radius; // 0x20
    u8 unknown_24[0x2d0 - 0x24];
};

struct Unk6de460Light {
    f32 m[4][4];
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Unk6de460 {
    char pad0[0x15c];
    Unk6de460Light lights[8];
};
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct Unk006d5db0Shaders {
    IDirect3DVertexShader9 *vertex;
    IDirect3DPixelShader9 *pixel;
};

struct Unk6de510Light {
    i32 type; // 0x0
    u32 pad4[1];
    f32 f08, f0c, f10;
    u32 pad14[(0x44 - 0x14) / 4];
    f32 f44, f48, f4c, f50;
    u32 pad54[1];
    f32 f58;
    u32 pad5c[(0xb4 - 0x5c) / 4];
    f32 fb4;
};

struct Unk6df570Mtx {
    f32 f[16];
};

void NuMtxSetIdentity(numtx_s *m);

void NuMtxInv(numtx_s *m, numtx_s *m0);

numtx_s *NuMtxMulH(numtx_s *out, const numtx_s *a, const numtx_s *b);

void NuMtxInvH(numtx_s *mi, const numtx_s *m0);

// Views of the light and of the shader-constant block this fills.
struct Unk707840Face {
    Unk6df570Mtx m; // 0x0
    u8 pad40[0xc0 - 0x40];
    f32 f0c0;
    f32 f0c4;
    u8 pad0c8[0x2d0 - 0xc8];
};

struct Unk6df010Light {
    i32 type; // 0x0
    u8 pad4;
    u8 f05;
    u8 pad6[0x60 - 6];
    Unk6df570Mtx m60;
    u8 pada0[0xe0 - 0xa0];
    Unk6df570Mtx me0;
    u8 pad120[0x160 - 0x120];
    f32 f160;
    f32 f164;
    f32 f168;
    f32 f16c;
    f32 f170;
    f32 f174;
    u8 pad178[8];
    Unk707840Face faces[5]; // 0x180
    u8 padf90[0x1268 - 0xf90];
    f32 f1268;
};

struct Unk6df010View {
    u8 pad0[0x10];
    Unk6df570Mtx m10;
    Unk6df570Mtx m50;
};

struct Unk707840Entry {
    Unk6df570Mtx m;
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Unk707840Dest {
    u8 pad0[0x20];
    f32 f20, f24, f28, f2c;
    u8 pad30[0x40 - 0x30];
    f32 f40, f44;
    u8 pad48[4];
    f32 f4c;
    u8 pad50[0x124 - 0x50];
    i32 count;
    Unk6df010View **views;
    f32 f12c, f130, f134, f138;
    f32 f13c;
    f32 f140, f144;
    f32 f148;
    f32 f14c, f150, f154, f158;
    Unk707840Entry entries[1]; // 0x15c
};

struct Unk7150Shaders {
    IDirect3DVertexShader9 *vs;
    IDirect3DPixelShader9 *ps;
};

struct Unk7150Ctl {
    i32 mode; // 0x0: 1 or 2
    u8 pad4[4];
    f32 f8, fc, f10;
    u8 pad14[0x40 - 0x14];
    f32 f40, f44, f48;
    u8 pad4c[0x58 - 0x4c];
    Unk6df570Mtx m58;
    u8 pad98[0xac - 0x98];
    f32 fac;
};

struct VuVec00707bc0 {
    f32 x, y, z, w;

    VuVec00707bc0() {
    }

    VuVec00707bc0(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

// Not paired with a LIJ1 address: the functions here need it.
static void BuildLookMtx_006df480(Unk6df570Mtx *m, NUVEC *a, NUVEC *b, Unk6df570Mtx *out) {
    Unk6df570Mtx inv;
    NuMtxSetIdentity((numtx_s *)m);
    NUVEC *r0 = (NUVEC *)&m->f[0];
    NUVEC *r1 = (NUVEC *)&m->f[4];
    NUVEC *r2 = (NUVEC *)&m->f[8];
    NUVEC v;
    NuVecNeg(&v, a);
    *r1 = v;
    NuVecCross(&v, b, r1);
    NUVEC up = v;
    {
        NUVEC n;
        NuVecCross(&n, r1, &up);
        *r2 = n;
    }
    {
        NUVEC n;
        NuVecNorm(&n, r2);
        *r2 = n;
    }
    {
        NUVEC n;
        NuVecCross(&n, r1, r2);
        *r0 = n;
    }
    NuMtxInv((numtx_s *)&inv, (numtx_s *)m);
    *out = inv;
}

// Not paired with a LIJ1 address: the functions here need it.
static void PostShadowProjectBounds(const NUVEC4 *vertices, i32 count, NUVEC *offset, f32 scale, f32 *xmin_out, f32 *xmax_out,
                                    f32 *ymin_out, f32 *ymax_out) {
    f32 xmin = 3.402823466e38f;
    f32 xmax = -3.402823466e38f;
    f32 ymin = 3.402823466e38f;
    f32 ymax = -3.402823466e38f;
    for (i32 i = 0; i < count; ++i) {
        NUVEC result;
        NuVecAdd(&result, (NUVEC *)&vertices[i], offset);
        f32 x = result.x * scale / result.z;
        f32 y = result.y * scale / result.z;
        if (x < xmin) {
            xmin = x;
        } else if (x > xmax) {
            xmax = x;
        }
        if (y < ymin) {
            ymin = y;
        } else if (y > ymax) {
            ymax = y;
        }
    }
    *xmin_out = xmin;
    *xmax_out = xmax;
    *ymin_out = ymin;
    *ymax_out = ymax;
}

struct Unk_006df880_item {
    u8 unk_00[0x10];
    i32 value_10;
    i32 value_14;
};

struct Unk_006df880_s {
    Unk_006df880_item *items[2];
    i32 count; // 0x8
};

struct Unk_006db8f0_item {
    nuvec_s angle;    // 0x0
    nuvec_s velocity; // 0xc
};

struct Unk_006db8f0_buf {
    struct Unk_006db8f0_src *src;
    Unk_006db8f0_item items[0x100];
};

struct Unk_006db8f0_src {
    u8 pad0[0x168];
    i32 count;                      // 0x168
    struct Unk_006db8f0_bone *p16c; // 0x16c
    NUMTX *p170;                    // 0x170
    u8 pad174[0x1f0 - 0x174];
    struct Unk_006db8f0_params *p1f0; // 0x1f0
    i32 i1f4;                         // 0x1f4
};

struct Unk_006db8f0_bone {
    u8 pad0[0x50];
    u8 parent; // 0x50, 0xff for a root
    u8 pad51[0x60 - 0x51];
};

struct Unk_006db8f0_params {
    i32 unk0;
    f32 *stiffness; // 0x4
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
    OcclusionManager();
    ~OcclusionManager();
    void Init(u32, VARIPTR *, VARIPTR);
    bool initialized;              // 0x000
    bool enabled;                  // 0x001
    u8 unknown_02[14];             // 0x002
    OccluderSet sets[2];           // 0x010
    OccluderSet *building_set;     // 0x150
    OccluderSet *current_set;      // 0x154
    f32 occluder_dot_threshold;    // 0x158
    f32 occluder_screen_threshold; // 0x15c
    u32 occluded_count;            // 0x160
    u32 query_count;               // 0x164
    u8 unknown_168[8];             // 0x168
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsOccludedSphere(const NUVEC *, f32);
    void EndFrame();
    void BeginFrame();
    void OnCameraSet();
    void RenderZPass() const;
    void RenderStats() const;
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void AddOccluder(const NUVEC *, f32);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsInitialized();
    bool IsActive();
    void SetOccluderDotThreshold(f32 threshold);
    void SetOccluderScreenThreshold(f32 threshold);
    OccluderSet *GetCurrentSet();
    void SetEnabled(bool value);
    void FUN_00700230();
};

struct OccCorner {
    f32 x, y, z, w;
};

// Not paired with a LIJ1 address: the functions here need it.
static inline void OccluderCross(NUVEC *dst, const NUVEC4 &a, const NUVEC4 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 OccluderDot(const NUVEC4 &a, const NUVEC4 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
inline NUVEC4::NUVEC4(f32 x, f32 y, f32 z, f32 w) {
    OccluderVertexSet(this, x, y, z, w);
}

// Not paired with a LIJ1 address: the functions here need it.
inline f32 NUVEC4::Dot(const NUVEC4 &o) const {
    return OccluderDot(*this, o);
}

// Not paired with a LIJ1 address: the functions here need it.
inline void NUVEC4::Cross(const NUVEC4 &a, const NUVEC4 &b) {
    OccluderCross(&xyz, a, b);
}

struct Unk029dde20V {
    f32 x, y, z;
    u32 colour;
    f32 u, v;
};

struct PcShadowLight006dcae0 {
    i32 parameter_4; // 0x000
    u8 unknown_004[0x120 - 4];
    NUMTX projection; // 0x120
};

struct MtlPSFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

struct MtlShaderDescBlob {
    u32 w[0x82];
};

// The same 0x208 bytes; the char arrays give Init its /GS cookie.
struct OccluderShaderDesc {
    u32 flags;          // 0x000
    u32 diffuse_map_id; // 0x004
    char pad8[0x13c - 8];
    u32 vertex_format; // 0x13c
    char pad140[0x208 - 0x140];
};

typedef struct numtl_s NUMTL;

// The fields of a material OccluderSet::Init sets.
struct OccluderMtlView {
    u8 pad0[0x40];
    u32 alpha_mode : 4;
    u32 attribs4 : 8;
    u32 cull_mode : 2;
    u32 z_mode : 2;
    u32 attribs16 : 3;
    u32 alpha_write : 1;
    u32 attribs20 : 12;
    u8 pad44[0x2c0 - 0x44];
    u16 version; // 0x2c0
};

struct Unk_006ffd60_wind {
    u8 pad0[0x50];
    f32 speed; // 0x50
    u8 pad54[0x6c - 0x54];
    f32 damping; // 0x6c
    f32 drag;    // 0x70
    f32 weight;  // 0x74
};

struct NuAngVecUnk {
    i32 x, y, z;
};

struct ShadowSlotView {
    char pad0[6];
    char flag;
    char pad1[0x12e8 - 7];
    int value;
};

// GLOBAL: LEGOINDY 0x00ae0668
extern i32 g_unk00ae0668;
// GLOBAL: LEGOINDY 0x00978cac
extern f32 g_unk00978cac;
// GLOBAL: LEGOINDY 0x00978ca8
extern f32 g_unk00978ca8;
// GLOBAL: LEGOINDY 0x00869d90
extern NUMTX g_unk00869d98;

struct Vec4Copy006fe830 {
    f32 x, y, z, w;
};

void FUN_006fe830(Vec4Copy006fe830 *dst, Vec4Copy006fe830 *src, i32 n);

void NuMtxSetFrustumBlend(NUMTX *m, f32 left, f32 right, f32 bottom, f32 top, f32 znear, f32 zfar);

// Copied float by float, unlike NUVEC4.
struct __declspec(align(16)) ShadowVec4 {
    union {
        struct {
            f32 x, y, z, w;
        };

        NUVEC xyz;
    };

    ShadowVec4() {
    }

    ShadowVec4(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }

    ShadowVec4(const NUVEC &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = 1.0f;
    }

    void Set(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }

    ShadowVec4 &operator=(const ShadowVec4 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }

    ShadowVec4 operator+(const ShadowVec4 &o) const {
        ShadowVec4 result;
        result.x = x + o.x;
        result.y = y + o.y;
        result.z = z + o.z;
        return result;
    }

    ShadowVec4 operator-(const ShadowVec4 &o) const {
        ShadowVec4 result;
        result.x = x - o.x;
        result.y = y - o.y;
        result.z = z - o.z;
        return result;
    }
};
struct Out0070d150;
struct Src00737320;
struct Item0070d150;

struct ShadowLightView { // Src00737320
    u8 pad00[0x20];
    NUVEC direction; // 0x20
    u8 pad2c[0x60 - 0x2c];
    NUMTX view;       // 0x60
    NUMTX projection; // 0xa0
};

struct ShadowSetView { // Item0070d150
    NUMTX view;
    NUMTX projection; // 0x40
    u8 pad80[0xd0 - 0x80];
    f32 near_scale; // 0xd0
    u8 padd4[0xe0 - 0xd4];
    Vec4Copy006fe830 corners[8]; // 0xe0
    NUVEC box_min;               // 0x160
    f32 pad16c;
    NUVEC box_max; // 0x170
};

struct ShadowOutView { // Out0070d150
    u8 pad00[0x10];
    NUMTX matrix; // 0x10
};

// Not paired with a LIJ1 address: the functions here need it.
static inline ShadowVec4 ShadowVecMin(const ShadowVec4 &a, const ShadowVec4 &b) {
    return ShadowVec4(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z, 1.0f);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline ShadowVec4 ShadowVecMax(const ShadowVec4 &a, const ShadowVec4 &b) {
    return ShadowVec4(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, 1.0f);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUMTX ShadowMtxMul(const NUMTX &a, const NUMTX &b) {
    NUMTX result;
    NuMtxMulH(&result, &a, &b);
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUMTX ShadowMtxInvH(const NUMTX &m) {
    NUMTX result;
    NuMtxInvH(&result, &m);
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUVEC ShadowVecTransformH(const NUVEC &v, const NUMTX &m) {
    NUVEC result;
    NuVecMtxTransformH(&result, (NUVEC *)&v, (NUMTX *)&m);
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUMTX ShadowMtxInv(const NUMTX &m) {
    NUMTX result;
    NuMtxInv((numtx_s *)&result, (numtx_s *)&m);
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUVEC ShadowVecNeg(NUVEC &v) {
    NUVEC result;
    NuVecNeg(&result, &v);
    return result;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline ShadowVec4 ShadowVecScale(const NUVEC &v, f64 s) {
    ShadowVec4 result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    return result;
}

// Fits the shadow projection of one item to the light: a basis along the light
// that faces the camera, the bounds of the item's corners in it, and with
// g_unk00ae0668 set the bounds of the scene box as well.
// FUNCTION: LEGOINDY 0x00701180
void FUN_00701180(Out0070d150 *out_, Src00737320 *light_, Item0070d150 *set_) {
    ShadowOutView *out = (ShadowOutView *)out_;
    ShadowLightView *light = (ShadowLightView *)light_;
    ShadowSetView *set = (ShadowSetView *)set_;
    NUMTX *projection = &light->projection;
    NUMTX combined = ShadowMtxMul(set->view, set->projection);
    NUMTX combined_inverse = ShadowMtxInvH(combined);
    NUMTX original_inverse = ShadowMtxInv(set->view);
    NUMTX captured_inverse = ShadowMtxInvH(light->view);
    NUMTX look;
    NUMTX basis;
    BuildLookMtx_006df480((Unk6df570Mtx *)&look, (NUVEC *)&original_inverse.m20, (NUVEC *)&captured_inverse.m20, (Unk6df570Mtx *)&basis);
    ShadowVec4 corners[10];
    FUN_006fe830((Vec4Copy006fe830 *)corners, set->corners, 8);
    corners[8] = corners[0] + ShadowVecScale(light->direction, 200.0);
    corners[9] = corners[0] - ShadowVecScale(light->direction, 200.0);

    NUVEC minimum;
    minimum.x = 3.402823466e38f;
    minimum.y = 3.402823466e38f;
    minimum.z = 3.402823466e38f;
    NUVEC maximum;
    maximum.x = -3.402823466e38f;
    maximum.y = -3.402823466e38f;
    maximum.z = -3.402823466e38f;
    ShadowVec4 projected[10];
    for (i32 i = 0; i < 10; i++) {
        ShadowVec4 point = ShadowVecTransformH(corners[i].xyz, basis);
        projected[i] = point;
        minimum = ShadowVecMin(point, minimum).xyz;
        maximum = ShadowVecMax(point, maximum).xyz;
    }
    if (g_unk00ae0668) {
        NUVEC &lo = set->box_min;
        NUVEC &hi = set->box_max;
        NUVEC box[8];
        box[0] = lo;
        box[1] = hi;
        box[2].x = lo.x;
        box[2].y = hi.y;
        box[2].z = hi.z;
        box[3].x = hi.x;
        box[3].y = lo.y;
        box[3].z = lo.z;
        box[4].x = lo.x;
        box[4].y = hi.y;
        box[4].z = lo.z;
        box[5].x = hi.x;
        box[5].y = lo.y;
        box[5].z = hi.z;
        box[6].x = lo.x;
        box[6].y = lo.y;
        box[6].z = hi.z;
        box[7].x = hi.x;
        box[7].y = hi.y;
        box[7].z = lo.z;
        NUVEC box_minimum;
        box_minimum.x = 3.402823466e38f;
        box_minimum.y = 3.402823466e38f;
        box_minimum.z = 3.402823466e38f;
        NUVEC box_maximum;
        box_maximum.x = -3.402823466e38f;
        box_maximum.y = -3.402823466e38f;
        box_maximum.z = -3.402823466e38f;
        for (i32 k = 0; k < 8; k++) {
            box[k] = ShadowVecTransformH(box[k], basis);
            box_minimum = ShadowVecMin(box_minimum, box[k]).xyz;
            box_maximum = ShadowVecMax(box_maximum, box[k]).xyz;
        }
        minimum = ShadowVecMax(box_minimum, minimum).xyz;
        maximum = ShadowVecMin(box_maximum, maximum).xyz;
        minimum.z = box_minimum.z;
        maximum.z = box_maximum.z;
    }

    f32 fovy;
    f32 aspect;
    f32 near_plane;
    f32 far_plane;
    NuMtxGetPerspectiveD3D(projection, &fovy, &aspect, &near_plane, &far_plane);
    far_plane = maximum.z - minimum.z;
    f32 dot = NuVecDot((NUVEC *)&captured_inverse.m20, (NUVEC *)&original_inverse.m20);
    u32 bits = *(u32 *)&dot & 0x7fffffff;
    f32 absolute = *(f32 *)&bits;
    f32 range = NuFsqrt(near_plane * far_plane) + near_plane;
    f32 distance = set->near_scale * range / (f32)(1.0f - absolute);
    NUVEC camera_position;
    camera_position.x = captured_inverse.m30;
    camera_position.y = captured_inverse.m31;
    camera_position.z = captured_inverse.m32;
    NUVEC position = ShadowVecTransformH(camera_position, basis);
    NUVEC shift;
    shift.x = position.x;
    f32 centre_y = (maximum.y + minimum.y) * 0.5;
    shift.y = centre_y;
    f32 centre_z = minimum.z - distance;
    shift.z = centre_z;
    NUVEC offset = ShadowVecNeg(shift);
    f32 xmin;
    f32 xmax;
    f32 ymin;
    f32 ymax;
    PostShadowProjectBounds((NUVEC4 *)projected, 10, &offset, distance, &xmin, &xmax, &ymin, &ymax);
    NUMTX translation;
    NuMtxSetTranslation(&translation, &offset);
    f32 far_distance = maximum.z - minimum.z + distance;
    NUMTX frustum;
    NuMtxSetFrustumBlend(&frustum, xmin, xmax, ymin, ymax, distance, far_distance);
    if (g_unk00ae0668) {
        NUVEC centre;
        centre.x = (maximum.x + minimum.x) * 0.5;
        centre.y = centre_y;
        centre.z = centre_z;
        NUVEC centre_offset = ShadowVecNeg(centre);
        NuMtxSetTranslation(&translation, &centre_offset);
        f32 width = maximum.x - minimum.x;
        f32 height = maximum.y - minimum.y;
        NuMtxSetFrustumBlend(&frustum, -width * g_unk00978ca8 * 0.5, width * g_unk00978ca8 * 0.5, -height * g_unk00978cac * 0.5,
                             height * g_unk00978cac * 0.5, distance, far_distance);
    }
    out->matrix = ShadowMtxMul(ShadowMtxMul(ShadowMtxMul(basis, translation), frustum), g_unk00869d98);
}
