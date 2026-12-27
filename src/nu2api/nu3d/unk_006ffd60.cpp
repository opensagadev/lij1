// nu2api/nu3d/unk_006ffd60.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>
#include <string.h>

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"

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
struct nuvec4_s;
struct nuvec_s;
struct numtx_s;

void NuVec4MtxTransform(nuvec4_s *out, const nuvec_s *v, const numtx_s *m);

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

// Not paired with a LIJ1 address: the functions here need it.
inline void OccluderSet::Clear() {
    count = 0;
    valid_count = 0;
    queries_prepared = false;
}

struct Cam006dccd0_6ffd60 {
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

// Not paired with a LIJ1 address: the functions here need it.
void Cam006dccd0_6ffd60::Init() {
    f30 = 1.0f;
    f0 = 0;
    f34 = 2.0f;
    b4 = 0;
    b5 = 1;
    f38 = 60.0f;
    b6 = 0;
    f1260 = 0;
    f12e0 = 0;
    f12e4 = 0;
    f40 = 1.0f;
    f3c = 1.0f;
    f54 = 0.0f;
    f5c = 0.0f;
    f58 = 1.0f;
    f164 = 100.0f;
    f168 = 0.0f;
    f160 = 0.8f;
    f16c = 0.0f;
    f170 = 100.0f;
    f174 = 110.0f;
}

struct PcFrustumGroup6dcd90 {
    u8 unknown_0000[0x180];
    NUPLANE planes[12]; // 0x180
    i32 plane_count;    // 0x240
    u8 unknown_0244[0x8c];
};

struct PlaneDotPoint {
    f32 x, y, z, w;
};

struct DynLight : Cam006dccd0_6ffd60 {
    char padx[0x12f0 - sizeof(Cam006dccd0_6ffd60)];
};

// GLOBAL: LEGOINDY 0x029e0a50
extern unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOINDY 0x029f8b40
extern DynLight g_dynamicLights[];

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

#include "lb1/nu2api/numath/numtx_inline_unk.h"

// Not paired with a LIJ1 address: the functions here need it.
static f32 Nu3dIncludesFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void OccluderCross(NUVEC *dst, const NUVEC4 &a, const NUVEC4 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

// FUNCTION: LEGOINDY 0x00700c00
void OccluderSet::PrepareForQueries(const NUMTX *query, const NUMTX *projection) {
    projection_matrix = *projection;
    query_matrix = *query;
    for (u32 index = 0; index != count; ++index) {
        PC_OCCLUDER_RECORD &record = occluders[index];
        record.min_x = 1000000.0f;
        record.min_y = 1000000.0f;
        record.min_depth = 1000000.0f;
        record.max_x = -1000000.0f;
        record.max_y = -1000000.0f;
        record.depth = -1000000.0f;
        bool valid = true;
        for (u32 vertex = 0; vertex != 4; ++vertex) {
            NuVec4MtxTransform((nuvec4_s *)&record.transformed[vertex], (NUVEC *)&record.vertices[vertex], &projection_matrix);
            if (!(record.transformed[vertex].w > 0.0f)) {
                valid = false;
                break;
            }
            record.transformed[vertex].x /= record.transformed[vertex].w;
            record.transformed[vertex].y /= record.transformed[vertex].w;
            record.transformed[vertex].z /= record.transformed[vertex].w;
            record.min_x = record.transformed[vertex].x < record.min_x ? record.transformed[vertex].x : record.min_x;
            record.min_y = record.transformed[vertex].y < record.min_y ? record.transformed[vertex].y : record.min_y;
            record.max_x = record.transformed[vertex].x > record.max_x ? record.transformed[vertex].x : record.max_x;
            record.max_y = record.transformed[vertex].y > record.max_y ? record.transformed[vertex].y : record.max_y;
            record.min_depth = record.transformed[vertex].w < record.min_depth ? record.transformed[vertex].w : record.min_depth;
            record.depth = record.transformed[vertex].w > record.depth ? record.transformed[vertex].w : record.depth;
        }
        if (valid && (record.depth < 0.0f || record.min_depth < 0.0f || record.max_x < -1.0f || record.min_x > 1.0f ||
                      record.max_y < -1.0f || record.min_y > 1.0f)) {
            valid = false;
        }
        if (valid) {
            indices[index] = index;
        } else {
            indices[index] = 0xffffffffu;
        }
    }
    qsort(indices, count, sizeof(*indices), SortByDepth);
    valid_count = count;
    for (u32 i = 0; i != count; ++i) {
        if (indices[i] == 0xffffffffu) {
            valid_count = i;
            break;
        }
    }
    queries_prepared = true;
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
// GLOBAL: LEGOINDY 0x029f3abc
extern struct numtl_s *g_unk029f3abc;
// GLOBAL: LEGOINDY 0x029f3ac0
extern struct numtl_s *g_unk029f3ac0;
// GLOBAL: LEGOINDY 0x029f3ac4
extern struct numtl_s *g_unk029f3ac4;
// GLOBAL: LEGOINDY 0x029f3ac8
extern struct numtl_s *g_unk029f3ac8;
// GLOBAL: LEGOINDY 0x009787b0
extern OcclusionManager g_OcclusionManager;

struct PcShadowLight006dcae0 {
    i32 parameter_4; // 0x000
    u8 unknown_004[0x120 - 4];
    NUMTX projection; // 0x120
};

// FUNCTION: LEGOINDY 0x007001d0
OcclusionManager::~OcclusionManager() {
}

// FUNCTION: LEGOINDY 0x007001f0
void OcclusionManager::BeginFrame() {
    if (initialized && enabled) {
        OccluderSet *previous = building_set;
        building_set = current_set;
        current_set = previous;
        building_set->Clear();
        occluded_count = 0;
        query_count = 0;
    }
}

// FUNCTION: LEGOINDY 0x00700230
void OcclusionManager::FUN_00700230() {
    if (initialized && enabled) {
        current_set->queries_prepared = false;
    }
}

// FUNCTION: LEGOINDY 0x00700250
void OcclusionManager::AddOccluder(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    if (!initialized || !enabled || building_set->count >= building_set->capacity) {
        return;
    }
    if (occluder_dot_threshold > 0.0f || occluder_screen_threshold > 0.0f) {
        __declspec(align(16)) NUVEC4 projected[4];
        NuVec4MtxTransform((nuvec4_s *)&projected[0], a, &g_unk00978450);
        NuVec4MtxTransform((nuvec4_s *)&projected[1], b, &g_unk00978450);
        NuVec4MtxTransform((nuvec4_s *)&projected[2], c, &g_unk00978450);
        if (occluder_dot_threshold > 0.0f) {
            __declspec(align(16)) NUVEC normal;
            OccluderCross(&normal, projected[1] - projected[0], projected[2] - projected[0]);
            NuVecNorm(&normal, &normal);
            if (Nu3dIncludesFabs(normal.z) < occluder_dot_threshold) {
                return;
            }
        }
        NuVec4MtxTransform((nuvec4_s *)&projected[3], d, &g_unk00978450);
        f32 min_x = 1000000.0f;
        f32 min_y = 1000000.0f;
        f32 max_x = -1000000.0f;
        f32 max_y = -1000000.0f;
        f32 min_depth = 1000000.0f;
        for (u32 i = 0; i != 4; ++i) {
            if (projected[i].w < 0.001f) {
                return;
            }
            projected[i].x /= projected[i].w;
            projected[i].y /= projected[i].w;
            projected[i].z /= projected[i].w;
            if (min_x > projected[i].x) {
                min_x = projected[i].x;
            }
            if (projected[i].y < min_y) {
                min_y = projected[i].y;
            }
            if (max_x < projected[i].x) {
                max_x = projected[i].x;
            }
            if (max_y < projected[i].y) {
                max_y = projected[i].y;
            }
            if (projected[i].w < min_depth) {
                min_depth = projected[i].w;
            }
        }
        if (occluder_screen_threshold > 0.0f) {
            f32 area = (max_y - min_y) * (max_x - min_x);
            if (area * 0.25 < occluder_screen_threshold) {
                return;
            }
        }
    }
    building_set->AddOccluder(a, b, c, d);
}

// FUNCTION: LEGOINDY 0x007004e0
void OcclusionManager::AddOccluder(const NUVEC *center, f32 radius) {
    if (initialized && enabled) {
        __declspec(align(16)) OccCorner v[4];
        __declspec(align(16)) f32 m[16];
        NuMtxCopyInline(m, (f32 *)&vmtx);
        OccCorner r, u, f;
        r.x = m[0] * radius, r.y = m[4] * radius, r.z = m[8] * radius;
        u.x = m[1] * radius, u.y = m[5] * radius, u.z = m[9] * radius;
        f.x = m[2] * radius, f.y = m[6] * radius, f.z = m[10] * radius;
        v[0].x = center->x;
        v[0].y = center->y;
        v[0].z = center->z;
        v[0].w = 1.0f;
        v[1].x = center->x;
        v[1].y = center->y;
        v[1].z = center->z;
        v[1].w = 1.0f;
        v[2].x = center->x;
        v[2].y = center->y;
        v[2].z = center->z;
        v[2].w = 1.0f;
        v[3].x = center->x;
        v[3].y = center->y;
        v[3].z = center->z;
        v[3].w = 1.0f;
        v[0].x += u.x;
        v[0].y += u.y;
        v[0].z += u.z;
        v[0].x -= r.x;
        v[0].y -= r.y;
        v[0].z -= r.z;
        v[0].x -= f.x;
        v[0].y -= f.y;
        v[0].z -= f.z;
        v[1].x += u.x;
        v[1].y += u.y;
        v[1].z += u.z;
        v[1].x += r.x;
        v[1].y += r.y;
        v[1].z += r.z;
        v[1].x += f.x;
        v[1].y += f.y;
        v[1].z += f.z;
        v[2].x -= u.x;
        v[2].y -= u.y;
        v[2].z -= u.z;
        v[2].x += r.x;
        v[2].y += r.y;
        v[2].z += r.z;
        v[2].x += f.x;
        v[2].y += f.y;
        v[2].z += f.z;
        v[3].x -= u.x;
        v[3].y -= u.y;
        v[3].z -= u.z;
        v[3].x -= r.x;
        v[3].y -= r.y;
        v[3].z -= r.z;
        v[3].x -= f.x;
        v[3].y -= f.y;
        v[3].z -= f.z;
        AddOccluder((const NUVEC *)&v[0], (const NUVEC *)&v[1], (const NUVEC *)&v[2], (const NUVEC *)&v[3]);
    }
}

// FUNCTION: LEGOINDY 0x007007a0
void OcclusionManager::AddOccluder(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
    OccCorner la, lb;
    if (initialized && enabled) {
        __declspec(align(16)) OccCorner c[8];
        OccCorner *p = c;
        OcclusionManager *self = this;
        la.x = min->x;
        la.y = min->y;
        la.z = min->z;
        lb.x = max->x;
        lb.y = max->y;
        lb.z = max->z;
        f32 ax = la.x, ay = la.y, az = la.z;
        f32 bx = lb.x, by = lb.y, bz = lb.z;
        c[0].x = ax;
        c[0].y = by;
        c[0].z = az;
        c[0].w = 1.0f;
        c[1].x = bx;
        c[1].y = by;
        c[1].z = bz;
        c[1].w = 1.0f;
        c[2].x = bx;
        c[2].y = ay;
        c[2].z = bz;
        c[2].w = 1.0f;
        c[3].x = ax;
        c[3].y = ay;
        c[3].z = az;
        c[3].w = 1.0f;
        c[4].x = ax;
        c[4].y = by;
        c[4].z = bz;
        c[4].w = 1.0f;
        c[5].x = bx;
        c[5].y = by;
        c[5].z = az;
        c[5].w = 1.0f;
        c[6].x = bx;
        c[6].y = ay;
        c[6].z = az;
        c[6].w = 1.0f;
        c[7].x = ax;
        c[7].y = ay;
        c[7].z = bz;
        c[7].w = 1.0f;
        i32 i = 8;
        do {
            NuVecMtxTransform((nuvec_s *)p, (nuvec_s *)p, (numtx_s *)mtx);
            ++p;
        } while (--i != 0);
        self->AddOccluder((const NUVEC *)&c[0], (const NUVEC *)&c[1], (const NUVEC *)&c[2], (const NUVEC *)&c[3]);
        self->AddOccluder((const NUVEC *)&c[4], (const NUVEC *)&c[5], (const NUVEC *)&c[6], (const NUVEC *)&c[7]);
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00700930
void OcclusionManager::RenderZPass() const {
    if (initialized && enabled) {
        current_set->RenderOccluders(true);
    }
}
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f424c;
extern i32 g_unk029f4104;
extern NUMTL_PS **g_unk029f4108;
extern u8 *g_unk029ef2e8;
extern i32 g_unk029f2320;
// GLOBAL: LEGOINDY 0x029f4298
extern i32 numtl_renderplane;

struct MtlPSFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) NUMTL_PS *FUN_006fdbf0(i32 is_3d, i32 count, u32 plane) {
    NUMTL_PS *m = NULL;
    NUMTL_PS *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = g_unk029ef2e8;
            for (i = 0; i < g_unk029f2320; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = g_unk029ef2e8 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006d46c0();
            }
            m = (NUMTL_PS *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(g_unk029f424c);
                if (g_unk029f4104 == 0x80) {
                    NuErrorUnk006d46c0();
                } else {
                    g_unk029f4108[g_unk029f4104] = m;
                    g_unk029f4104++;
                    NuThreadCriticalSectionEnd(g_unk029f424c);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            ((MtlPSFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
            *(NUMTL_PS **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS(m, is_3d);
    return m;
}
// GLOBAL: LEGOINDY 0x029f3abc
extern struct numtl_s *g_unk029f3abc;
// GLOBAL: LEGOINDY 0x029f3ac0
extern struct numtl_s *g_unk029f3ac0;
// GLOBAL: LEGOINDY 0x029f3ac4
extern struct numtl_s *g_unk029f3ac4;
// GLOBAL: LEGOINDY 0x029f3ac8
extern struct numtl_s *g_unk029f3ac8;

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
struct MtlColourView;

void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);

typedef struct numtl_s NUMTL;

extern "C" void NuMtlUpdatePS(NUMTL *material);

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

// Not paired with a LIJ1 address: the functions here need it.
static inline void OccluderMtlUpdate(struct numtl_s *material) {
    NuMtlUpdatePS(material);
    ((OccluderMtlView *)material)->version++;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00700950
void OccluderSet::Init(u32 max_occluders, VARIPTR *buffer, VARIPTR buffer_end) {
    capacity = max_occluders;
    count = 0;
    valid_count = 0;
    occluders = (PC_OCCLUDER_RECORD *)((buffer->addr + 15) & ~15);
    buffer->addr = (buffer->addr + 15) & ~15;
    buffer->addr += capacity * 0xa0;
    indices = (u32 *)((buffer->addr + 3) & ~3);
    buffer->addr = (buffer->addr + 3) & ~3;
    buffer->addr += capacity * sizeof(u32);
    if (g_unk029f3abc == NULL) {
        g_unk029f3abc = (struct numtl_s *)FUN_006fdbf0(1, 1, numtl_renderplane);
        g_unk029f3ac0 = (struct numtl_s *)FUN_006fdbf0(0, 1, numtl_renderplane);
        g_unk029f3ac4 = (struct numtl_s *)FUN_006fdbf0(0, 1, numtl_renderplane);
        g_unk029f3ac8 = (struct numtl_s *)FUN_006fdbf0(1, 1, numtl_renderplane);
        OccluderShaderDesc desc2d;
        memset(&desc2d, 0, sizeof(desc2d));
        desc2d.flags = 0x1000;
        desc2d.diffuse_map_id = 0;
        desc2d.vertex_format |= 0x40001;
        NuMtlSetShaderDesc((MtlColourView *)g_unk029f3ac0, (MtlShaderDescBlob *)&desc2d);
        ((OccluderMtlView *)g_unk029f3ac0)->z_mode = 0;
        ((OccluderMtlView *)g_unk029f3ac0)->alpha_mode = 13;
        ((OccluderMtlView *)g_unk029f3ac0)->alpha_write = 0;
        ((OccluderMtlView *)g_unk029f3ac0)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3ac0);
        OccluderShaderDesc desc3d;
        memset(&desc3d, 0, sizeof(desc3d));
        desc3d.flags = 0x1000;
        desc3d.diffuse_map_id = 0;
        desc3d.vertex_format |= 1;
        NuMtlSetShaderDesc((MtlColourView *)g_unk029f3abc, (MtlShaderDescBlob *)&desc3d);
        ((OccluderMtlView *)g_unk029f3abc)->z_mode = 0;
        ((OccluderMtlView *)g_unk029f3abc)->alpha_mode = 13;
        ((OccluderMtlView *)g_unk029f3abc)->alpha_write = 0;
        ((OccluderMtlView *)g_unk029f3abc)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3abc);
        ((OccluderMtlView *)g_unk029f3ac4)->z_mode = 1;
        ((OccluderMtlView *)g_unk029f3ac4)->alpha_mode = 1;
        ((OccluderMtlView *)g_unk029f3ac4)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3ac4);
        ((OccluderMtlView *)g_unk029f3ac8)->z_mode = 1;
        ((OccluderMtlView *)g_unk029f3ac8)->alpha_mode = 1;
        ((OccluderMtlView *)g_unk029f3ac8)->cull_mode = 2;
        OccluderMtlUpdate(g_unk029f3ac8);
    }
}

// FUNCTION: LEGOINDY 0x00700ed0
void NuOcclusionManagerBeginFrame(void) {
    if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
        OccluderSet *old_building = g_OcclusionManager.building_set;
        OccluderSet *s = g_OcclusionManager.current_set;
        g_OcclusionManager.building_set = s;
        g_OcclusionManager.current_set = old_building;
        s->count = 0;
        s->valid_count = 0;
        s->queries_prepared = false;
        g_OcclusionManager.occluded_count = 0;
        g_OcclusionManager.query_count = 0;
    }
}

// FUNCTION: LEGOINDY 0x00700f10
void Unk_00700f10(void) {
    if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
        g_OcclusionManager.current_set->queries_prepared = false;
    }
}

// FUNCTION: LEGOINDY 0x00700f30
void Unk_00700f30(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    g_OcclusionManager.AddOccluder(a, b, c, d);
}

struct Unk_006ffd60_wind {
    u8 pad0[0x50];
    f32 speed; // 0x50
    u8 pad54[0x6c - 0x54];
    f32 damping; // 0x6c
    f32 drag;    // 0x70
    f32 weight;  // 0x74
};
struct nuwind_s;
// GLOBAL: LEGOINDY 0x00ae061c
extern nuwind_s *g_unk00ae061c;
struct Unk6f6d40View;

void FUN_006f6d40(Unk6f6d40View *obj, f32 *out, f32 a, f32 b);

void FUN_006f7000(Unk6f6d40View *obj, f32 *out, f32 a, f32 b);

struct NuAngVecUnk {
    i32 x, y, z;
};

void NuMtxSetRotateXYZUnk(numtx_s *m, NuAngVecUnk *a);

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline i32 Unk_006ffd60_Ang(f32 turns) {
    return (i32)(turns * 10430.378f);
}

// FUNCTION: LEGOINDY 0x006ffd60
void FUN_006ffd60(Unk_006db8f0_buf *buf, NUMTX *out, f32 dt) {
    Unk_006ffd60_wind *wind = (Unk_006ffd60_wind *)g_unk00ae061c;
    f32 speed = !wind ? 0.0f : wind->speed;
    f32 time = (speed * dt);
    nuvec_s windDir;
    NUMTX *root = buf->src->p170;
    FUN_006f6d40((Unk6f6d40View *)g_unk00ae061c, &windDir.x, root->m30, root->m32);
    for (u8 i = 0; i < buf->src->count; i++) {
        Unk_006db8f0_src *src = buf->src;
        NUMTX *mtx = &out[i];
        NUMTX *bind = &buf->src->p170[i];
        Unk_006db8f0_item *item = &buf->items[i];
        if (buf->src->p16c[i].parent == 0xff) {
            *mtx = *bind;
        } else {
            Unk_006db8f0_bone *bones = src->p16c;
            nuvec_s arm = {1.0f, 0.0f, 0.0f};
            nuvec_s torque = {0.0f, 0.0f, 0.0f};
            f32 damping = 0.0f;
            f32 drag = 0.0f;
            f32 stiffness = 0.0f;
            f32 weight = 0.0f;
            f32 strength = 0.0f;
            NUMTX *parent = &out[bones[i].parent];
            NuMtxMulVU0(mtx, bind, parent);
            nuvec_s offset;
            NuVecSub(&offset, (nuvec_s *)&parent->m30, (nuvec_s *)&bind->m30);
            arm.x *= NuVecMag(&offset);

            if (buf->src->p1f0->stiffness[i] > 0.0f) {
                nuvec_s gust;
                FUN_006f7000((Unk6f6d40View *)g_unk00ae061c, &gust.x, mtx->m30, mtx->m32);
                strength = NuVecMag(&gust);
                NuVecInvMtxRotate(&gust, &gust, bind);
                NuVecInvMtxRotate(&gust, &gust, parent);
                NuVecCross(&torque, &arm, &gust);
            }

            nuvec_s local;
            NuVecInvMtxRotate(&local, &windDir, bind);
            NuVecInvMtxRotate(&local, &local, parent);
            nuvec_s push;
            NuVecCross(&push, &arm, &local);

            if (g_unk00ae061c) {
                Unk_006ffd60_wind *w = (Unk_006ffd60_wind *)g_unk00ae061c;
                damping = w->damping;
                drag = w->drag;
                stiffness = buf->src->p1f0->stiffness[i];
                weight = w->weight * mtx->m31 / 10.0f;
            }

            nuvec_s acc;
            acc.x = (strength * 0.1f - item->angle.x + push.x * weight) * damping - drag * item->velocity.x + torque.x * stiffness;
            acc.y = (strength * 0.1f - item->angle.y + push.y * weight) * damping - drag * item->velocity.y + torque.y * stiffness;
            acc.z = (strength * 0.1f - item->angle.z + push.z * weight) * damping - drag * item->velocity.z + torque.z * stiffness;

            item->velocity.x += acc.x * time;
            item->velocity.y += acc.y * time;
            item->velocity.z += acc.z * time;
            item->angle.x += item->velocity.x * time;
            item->angle.y += item->velocity.y * time;
            item->angle.z += item->velocity.z * time;

            NuAngVecUnk ang;
            ang.x = Unk_006ffd60_Ang(item->angle.x / 6.2831855f);
            ang.y = Unk_006ffd60_Ang(item->angle.y / 6.2831855f);
            ang.z = Unk_006ffd60_Ang(item->angle.z / 6.2831855f);

            NUMTX rot;
            NuMtxSetRotateXYZUnk(&rot, &ang);
            NuMtxMulVU0(&rot, bind, &rot);
            NuMtxMulVU0(mtx, &rot, parent);
        }
    }
}

// FUNCTION: LEGOINDY 0x00700170
OcclusionManager::OcclusionManager() : initialized(false), enabled(true) {
    occluder_dot_threshold = 0.3f;
    building_set = 0;
    current_set = 0;
    occluder_screen_threshold = -1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x00700f50
void NuOcclusionManagerAddOccluderSphere(const NUVEC *center, f32 radius) {
    g_OcclusionManager.AddOccluder(center, radius);
}
// Lives in nuanim_gen.cpp under another type.
struct Unk00705fd0Occlusion;
// GLOBAL: LEGOINDY 0x009787b0
extern Unk00705fd0Occlusion g_unk009787b0;

// FUNCTION: LEGOINDY 0x00700f70
void FUN_00700f70(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
    ((OcclusionManager *)&g_unk009787b0)->AddOccluder(min, max, mtx);
}
struct InstSurfSlot;

struct ShadowSlotView {
    char pad0[6];
    char flag;
    char pad1[0x12e8 - 7];
    int value;
};

// GLOBAL: LEGOINDY 0x029e72a0
extern InstSurfSlots nuspecial_shadow_manager;
// GLOBAL: LEGOINDY 0x029f27e8
extern int g_ShadowDirty;

// FUNCTION: LEGOINDY 0x00700f90
void NuOcclusionManagerRenderZPass(void) {
    if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
        g_OcclusionManager.current_set->RenderOccluders(true);
    }
}

// FUNCTION: LEGOINDY 0x00700fb0
void NuShadowSlotAdd(ShadowSlotView *slot, int value) {
    if (slot->flag) {
        nuspecial_shadow_manager.Add((InstSurfSlot *)slot);
        slot->value = value;
        g_ShadowDirty = 1;
    }
}

// GLOBAL: LEGOINDY 0x02a108ac
extern unsigned char g_dynamicLightsInit;

extern void Unk_006d46c0(void);

// FUNCTION: LEGOINDY 0x00700fe0
Cam006dccd0_6ffd60 *NuDynamicLightAlloc(void) {
    if (!g_dynamicLightsInit) {
        memset(g_dynamicLightUsed, 0, 20);
        g_dynamicLightsInit = 1;
    }
    int i = 0;
    do {
        if (!g_dynamicLightUsed[i]) {
            g_dynamicLightUsed[i] = 1;
            g_dynamicLights[i].Init();
            return &g_dynamicLights[i];
        }
        i++;
    } while (i != 20);
    Unk_006d46c0();
    return 0;
}

struct Vec4Copy006fe830 {
    f32 x, y, z, w;
};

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
