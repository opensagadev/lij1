// nu2api/nu3d/unk_006db8f0.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nu3d/nucamera.h"

extern "C" f32 NuFsqrt(f32 f);
extern u16 PostShadowCubeFaceIndices[6][4];
extern u16 cubeEdgeIndices[12][2];
extern i32 cubeEdgeTopologies[12][2];
// GLOBAL: LEGOINDY 0x00978b48
extern f32 PostShadowPlaneExtrusion;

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

// FUNCTION: LEGOINDY 0x006db980
i32 Unk_006db980_s::Get() {
    return value;
}

struct Unk_006db990_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006db990
i32 Unk_006db990_s::Get() {
    return value;
}

struct Unk_006db9a0_s {
    u8 unk_00[0x14];
    u8 value; // 0x14
    u8 Get();
};

// FUNCTION: LEGOINDY 0x006db9a0
u8 Unk_006db9a0_s::Get() {
    return value;
}

struct Unk_006db9b0_s {
    u8 value; // 0x0
    u8 Get();
};

// FUNCTION: LEGOINDY 0x006db9b0
u8 Unk_006db9b0_s::Get() {
    return value;
}

struct Unk_006dba10_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x006dba10
void Unk_006dba10_s::Set(u8 v) {
    value = v;
}

// FUNCTION: LEGOINDY 0x006dba20
void Unk_006dba20(void) {
}

// FUNCTION: LEGOINDY 0x006dba30
Zero5_006dba30::Zero5_006dba30() : a(0), b(0), c(0), d(0), e(0) {
}

// FUNCTION: LEGOINDY 0x006dba50
void Unk_006dba50(void) {
}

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

// FUNCTION: LEGOINDY 0x006dba60
void OccluderSet::Clear() {
    count = 0;
    valid_count = 0;
    queries_prepared = false;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006dba70
void OccluderSet::AddOccluder(const NUVEC *a, const NUVEC *b, const NUVEC *c, const NUVEC *d) {
    if (count < capacity) {
        queries_prepared = false;
        OccluderVertexSet(&occluders[count].vertices[0], a->x, a->y, a->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[1], b->x, b->y, b->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[2], c->x, c->y, c->z, 1.0f);
        OccluderVertexSet(&occluders[count].vertices[3], d->x, d->y, d->z, 1.0f);
        ++count;
    }
}

// GLOBAL: LEGOINDY 0x00978908
extern f32 g_unk00978908;

// FUNCTION: LEGOINDY 0x006dc7a0
void Unk_006dc7a0(f32 value) {
    g_unk00978908 = value;
}

// GLOBAL: LEGOINDY 0x0097890c
extern f32 g_unk0097890c;

// FUNCTION: LEGOINDY 0x006dc7b0
void Unk_006dc7b0(f32 value) {
    g_unk0097890c = value;
}

// FUNCTION: LEGOINDY 0x006dc7c0
extern "C" void NuOcclusionManagerEndFrame() {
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

// GLOBAL: LEGOINDY 0x029f4128
extern u8 g_unk029f4128[];

// FUNCTION: LEGOINDY 0x006dc7d0
u8 *Unk_006dc7d0(void) {
    return g_unk029f4128;
}

// GLOBAL: LEGOINDY 0x029f2300
extern i32 g_unk029f2300;
// GLOBAL: LEGOINDY 0x029f3978
extern u32 *g_unk029f3978;

// FUNCTION: LEGOINDY 0x006dc7e0
u32 *Unk_006dc7e0(void) {
    *g_unk029f3978 = (*g_unk029f3978 + 15) & ~15u;
    return g_unk029f3978;
}

// FUNCTION: LEGOINDY 0x006dc800
i32 Unk_006dc800(void) {
    return g_unk029f2300;
}

// Display list item helpers (saga-pc nu2api/nu3d_includes.cpp). The
// Unk_InlineUser functions keep them alive and static until their callers are
// in this file.
struct DlItem {
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad_02[2]; // 0x2
    void *next;   // 0x4
};

// FUNCTION: LEGOINDY 0x006dc810
static __declspec(noinline) void Nu3dIncludesItemSetNext(DlItem *item, void *next) {
    item->next = next;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc810(DlItem *item, void *next) {
    Nu3dIncludesItemSetNext(item, next);
}

// FUNCTION: LEGOINDY 0x006dc820
static __declspec(noinline) void *Unk_006dc820(DlItem *item) {
    return item->next;
}

// Not paired with a LIJ1 address: the functions here need it.
void *Unk_InlineUser_006dc820(DlItem *item) {
    return Unk_006dc820(item);
}

// FUNCTION: LEGOINDY 0x006dc830
static __declspec(noinline) void Unk_006dc830(DlItem *item) {
    item->id = 3;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc830(DlItem *item) {
    Unk_006dc830(item);
}

// FUNCTION: LEGOINDY 0x006dc840
static __declspec(noinline) void Unk_006dc840(DlItem *item) {
    item->id = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc840(DlItem *item) {
    Unk_006dc840(item);
}

// FUNCTION: LEGOINDY 0x006dc850
static __declspec(noinline) void Unk_006dc850(DlItem *item) {
    item->id = 1;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc850(DlItem *item) {
    Unk_006dc850(item);
}

// FUNCTION: LEGOINDY 0x006dc860
static __declspec(noinline) void Unk_006dc860(DlItem *item) {
    item->id = 4;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc860(DlItem *item) {
    Unk_006dc860(item);
}

// FUNCTION: LEGOINDY 0x006dc870
static __declspec(noinline) void Unk_006dc870(DlItem *item, u8 mode) {
    switch (mode) {
        case 3:
            item->id = 3;
            break;
        case 0:
            item->id = 0;
            break;
        case 1:
            item->id = 1;
            break;
        case 4:
            item->id = 4;
            break;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc870(DlItem *item, u8 mode) {
    Unk_006dc870(item, mode);
}

struct DlCursor_006dc8b0 {
    u8 pad_00[0x24];
    char *current; // 0x24
};

// FUNCTION: LEGOINDY 0x006dc8b0
static __declspec(noinline) DlItem *Unk_006dc8b0(DlCursor_006dc8b0 *list, u8 type, void *next) {
    ((DlItem *)list->current)->type = type;
    ((DlItem *)list->current)->id = 3;
    ((DlItem *)list->current)->next = next;
    list->current += 0x10;
    return (DlItem *)(list->current - 0x10);
}

// Not paired with a LIJ1 address: the functions here need it.
DlItem *Unk_InlineUser_006dc8b0(DlCursor_006dc8b0 *list, u8 type, void *next) {
    return Unk_006dc8b0(list, type, next);
}

// FUNCTION: LEGOINDY 0x006dc8e0
static __declspec(noinline) void Unk_006dc8e0(DlItem *item, u8 type, u8 mode, void *next) {
    item->type = type;
    item->next = next;
    switch (mode) {
        case 3:
            item->id = 3;
            break;
        case 0:
            item->id = 0;
            break;
        case 1:
            item->id = 1;
            break;
        case 4:
            item->id = 4;
            break;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc8e0(DlItem *item, u8 type, u8 mode, void *next) {
    Unk_006dc8e0(item, type, mode, next);
}

__declspec(noinline) static void Nu3dIncludesAddMaterialState(DlItem *item, void *material);

// FUNCTION: LEGOINDY 0x006dc930
static __declspec(noinline) void Unk_006dc930(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc930(DlItem *item) {
    Unk_006dc930(item);
}

// FUNCTION: LEGOINDY 0x006dc940
static __declspec(noinline) void Unk_006dc940(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc940(DlItem *item) {
    Unk_006dc940(item);
}

// FUNCTION: LEGOINDY 0x006dc950
static void Nu3dIncludesAddMaterialState(DlItem *item, void *material) {
    item->type = 0x80;
    item->next = material;
    item->id = 3;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc950(DlItem *item, void *material) {
    Nu3dIncludesAddMaterialState(item, material);
}

// FUNCTION: LEGOINDY 0x006dc960
static __declspec(noinline) void Unk_006dc960(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc960(DlItem *item) {
    Unk_006dc960(item);
}

// FUNCTION: LEGOINDY 0x006dc970
static __declspec(noinline) void Unk_006dc970(DlItem *item) {
    item->type = 0x87;
    item->next = 0;
    item->id = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006dc970(DlItem *item) {
    Unk_006dc970(item);
}

// FUNCTION: LEGOINDY 0x006dc980
void Unk_006dc980(void) {
}

#include "lb1/nu2api/numath/nuplane.h"

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 PlnDot(const NUVEC *left, const NUVEC *right) {
    return left->x * right->x + left->y * right->y + left->z * right->z;
}

// FUNCTION: LEGOINDY 0x006dc990
f32 Unk_006dc990(NUPLANE *plane, NUVEC *point) {
    f32 distance = PlnDot(point, (const NUVEC *)plane) + plane->d;
    return distance;
}

struct Unk_006dcb30_s {
    u8 unk_00[4];
    u8 value; // 0x4
};

// FUNCTION: LEGOINDY 0x006dcb30
i32 Unk_006dcb30(Unk_006dcb30_s *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x006dcb40
void Unk_006dcb40(Unk_006dcb30_s *p, i32 value) {
    p->value = value == 1;
}

typedef struct Unk_006dcb50_s {
    u8 unk_00[0x1260];
    i32 value; // 0x1260
} Unk_006dcb50_t;

// FUNCTION: LEGOINDY 0x006dcb50
i32 Unk_006dcb50(Unk_006dcb50_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x006dcb60
void Unk_006dcb60(void) {
}

struct Light612b70 {
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

// FUNCTION: LEGOINDY 0x006dcb70
void Unk_006dcb70(Light612b70 *light, NUVEC *eye, NUVEC *target, NUVEC *up) {
    light->SetLookAt(eye, target, up);
}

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

// FUNCTION: LEGOINDY 0x006dcb90
i32 FUN_006dcb90(Unk_006dcb90_owner *owner, i32 index, Unk_006dcb90_s *p) {
    if (p->flags > 0) {
        return owner->entries[index].value_408;
    }
    return owner->entries[index].value_404;
}

// FUNCTION: LEGOINDY 0x006dcbd0
u8 *Unk_006dcbd0(u8 *p) {
    return p + 0xe0;
}

// FUNCTION: LEGOINDY 0x006dcbe0
extern "C" void NuDynamicLightSetParameterf(PcShadowLight006dcbe0 *light, i32 parameter, f32 value) {
    light->SetParameterf(parameter, value);
}

struct NuPostFilterParams_fee10 {
    f32 Get(i32 which);
};

// FUNCTION: LEGOINDY 0x006dcc00
f32 Unk_006dcc00(NuPostFilterParams_fee10 *p, i32 which) {
    return p->Get(which);
}

// FUNCTION: LEGOINDY 0x006dcc10
void Unk_006dcc10(i32 *out, i32 which, i32 value) {
    switch (which) {
        case 4:
            *out = value;
            return;
        case 5:
            return;
    }
}

// FUNCTION: LEGOINDY 0x006dcc30
i32 Unk_006dcc30(i32 *p, i32 which) {
    switch (which) {
        case 4:
            return *p;
        case 5:
            return 0;
    }
    return 0;
}

typedef struct Unk_006dcc80_s {
    u8 unk_00[0x12e0];
    i32 value; // 0x12e0
} Unk_006dcc80_t;

// FUNCTION: LEGOINDY 0x006dcc80
i32 Unk_006dcc80(Unk_006dcc80_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x006dcc90
void Unk_006dcc90(Unk_006dcc80_t *p, i32 value) {
    p->value = value;
}

struct Unk006dcca0 {
    ~Unk006dcca0();
};

struct Unk_006dccc0_s {
    Unk_006dccc0_s *Get();
};

Unk006dcca0::~Unk006dcca0() {
}

// SYNTHETIC: LEGOINDY 0x006dcca0 Unk006dcca0::`scalar deleting dtor'
// The explicit destructor call leaves the deleting destructor behind.
void Unk_InlineUser_006dcca0(Unk006dcca0 *p) {
    p->~Unk006dcca0();
}

// FUNCTION: LEGOINDY 0x006dccc0
Unk_006dccc0_s *Unk_006dccc0_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x006dccd0
void Cam006dccd0::Init() {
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

class PCFrustumClipSet {
  public:
    u8 unknown_0000[0x180];
    PcFrustumGroup6dcd90 first_group; // 0x180
    bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct PlaneDotPoint {
    f32 x, y, z, w;
};

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 PlaneDot(const NUPLANE *plane, PlaneDotPoint p) {
    f32 y = p.y;
    return plane->a * p.x + plane->b * y + plane->c * p.z;
}

struct DynLight : Cam006dccd0 {
    char padx[0x12f0 - sizeof(Cam006dccd0)];
};

// GLOBAL: LEGOINDY 0x029e0a50
extern unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOINDY 0x029f8b40
extern DynLight g_dynamicLights[];

// FUNCTION: LEGOINDY 0x006dcd60
DynLight *Unk_006dcd60(i32 index) {
    if (g_dynamicLightUsed[index]) {
        return &g_dynamicLights[index];
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006dcd80
i32 Unk_006dcd80(void) {
    return 20;
}

// FUNCTION: LEGOINDY 0x006dcd90
bool PCFrustumClipSet::TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index) {
    PcFrustumGroup6dcd90 *group = &first_group + group_index;
    NUVEC4 corners[8];
    corners[0].x = minimum->x;
    corners[0].y = minimum->y;
    corners[0].z = minimum->z;
    corners[1].x = minimum->x;
    corners[1].y = maximum->y;
    corners[1].z = minimum->z;
    corners[2].x = maximum->x;
    corners[2].y = maximum->y;
    corners[2].z = minimum->z;
    corners[3].x = maximum->x;
    corners[3].y = minimum->y;
    corners[3].z = minimum->z;
    corners[4].x = minimum->x;
    corners[4].y = minimum->y;
    corners[4].z = maximum->z;
    corners[5].x = minimum->x;
    corners[5].y = maximum->y;
    corners[5].z = maximum->z;
    corners[6].x = maximum->x;
    corners[6].y = maximum->y;
    corners[6].z = maximum->z;
    corners[7].x = maximum->x;
    corners[7].y = minimum->y;
    corners[7].z = maximum->z;
    for (i32 plane_index = 0; plane_index < group->plane_count; ++plane_index) {
        const NUPLANE *plane = &group->planes[plane_index];
        i32 corner_index;
        for (corner_index = 0; corner_index < 8; ++corner_index) {
            f32 distance = PlaneDot(plane, *(PlaneDotPoint *)&corners[corner_index]);
            distance += plane->d;
            if (distance > 0.0f) {
                break;
            }
        }
        if (corner_index == 8) {
            return false;
        }
    }
    return true;
}

// FUNCTION: LEGOINDY 0x006dd020
i32 rawClip(const NUVEC4 *input, NUVEC4 *output, i32, const NUVEC4 *plane) {
    i32 count = 0;
    NUVEC4 *dst;
    for (i32 edge = 0; edge < 12; ++edge) {
        const NUVEC4 *a = &input[cubeEdgeIndices[edge][0]];
        const NUVEC4 *b = &input[cubeEdgeIndices[edge][1]];
        NUVEC4 point1;
        __declspec(align(16)) NUVEC4 point2;
        f32 dot_a = a->y * plane->y + a->x * plane->x + a->z * plane->z;
        f32 da = dot_a + plane->w;
        f32 py = plane->y;
        f32 dot_b = py * b->y + plane->x * b->x + b->z * plane->z;
        f32 db = dot_b + plane->w;
        if (da > 0.0f) {
            dst = &output[count++];
            dst->x = a->x;
            dst->y = a->y;
            dst->z = a->z;
            dst->w = a->w;
            if (db > 0.0f) {
                dst = &output[count++];
                dst->x = b->x;
                dst->y = b->y;
                dst->z = b->z;
                dst->w = b->w;
            } else {
                dst = &output[count++];
                f32 t = da / (da - db);
                NUVEC4 delta;
                delta.x = b->x - a->x;
                delta.y = b->y - a->y;
                delta.z = b->z - a->z;
                NUVEC4 scaled;
                scaled.x = delta.x * t;
                scaled.y = delta.y * t;
                scaled.z = delta.z * t;
                point1.x = scaled.x + a->x;
                point1.y = scaled.y + a->y;
                point1.z = scaled.z + a->z;
                dst->x = point1.x;
                dst->y = point1.y;
                dst->z = point1.z;
                dst->w = point1.w;
            }
        } else if (db > 0.0f) {
            dst = &output[count++];
            dst->x = b->x;
            dst->y = b->y;
            dst->z = b->z;
            dst->w = b->w;
            dst = &output[count++];
            f32 t = -da / (db - da);
            NUVEC4 delta;
            delta.x = b->x - a->x;
            delta.y = b->y - a->y;
            delta.z = b->z - a->z;
            NUVEC4 scaled;
            scaled.x = delta.x * t;
            scaled.y = delta.y * t;
            scaled.z = delta.z * t;
            point2.x = scaled.x + a->x;
            point2.y = scaled.y + a->y;
            point2.z = scaled.z + a->z;
            dst->x = point2.x;
            dst->y = point2.y;
            dst->z = point2.z;
            dst->w = point2.w;
        }
    }
    return count;
}

// GLOBAL: LEGOINDY 0x00978920
extern NUVEC4 PostShadowSymmetricCorners[8];
// GLOBAL: LEGOINDY 0x009789a0
extern NUVEC4 PostShadowPositiveCorners[8];

// Not paired with a LIJ1 address: the functions here need it.
static inline void PostShadowDivide(NUVEC4 &v, f32 d) {
    f32 inverse = 1.0f / d;
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// FUNCTION: LEGOINDY 0x006dd540
void PostShadowComputeClippingPlanes(const NUMTX *matrix, bool zero_near, NUVEC4 *left, NUVEC4 *right, NUVEC4 *bottom, NUVEC4 *top,
                                     NUVEC4 *near_plane, NUVEC4 *far_plane) {
    const NUVEC4 *source = zero_near ? PostShadowPositiveCorners : PostShadowSymmetricCorners;
    NUVEC4 corners[8];
    for (i32 i = 0; i < 8; ++i) {
        NUVEC4 &out = corners[i];
        const NUVEC4 *in = &source[i];
        out.x = (in->x * matrix->m00) + (in->y * matrix->m10) + (in->z * matrix->m20) + matrix->m30;
        out.y = (in->x * matrix->m01) + (in->y * matrix->m11) + (in->z * matrix->m21) + matrix->m31;
        out.z = (in->x * matrix->m02) + (in->y * matrix->m12) + (in->z * matrix->m22) + matrix->m32;
        out.w = (in->x * matrix->m03) + (in->y * matrix->m13) + (in->z * matrix->m23) + matrix->m33;
        PostShadowDivide(corners[i], corners[i].w);
    }
    NUVEC4 depth_left;
    depth_left.x = corners[4].x - corners[0].x;
    depth_left.y = corners[4].y - corners[0].y;
    depth_left.z = corners[4].z - corners[0].z;
    NUVEC4 near_up;
    near_up.x = corners[1].x - corners[0].x;
    near_up.y = corners[1].y - corners[0].y;
    near_up.z = corners[1].z - corners[0].z;
    NUVEC4 near_right;
    near_right.x = corners[3].x - corners[0].x;
    near_right.y = corners[3].y - corners[0].y;
    near_right.z = corners[3].z - corners[0].z;
    NUVEC4 far_down;
    far_down.x = corners[7].x - corners[6].x;
    far_down.y = corners[7].y - corners[6].y;
    far_down.z = corners[7].z - corners[6].z;
    NUVEC4 depth_right;
    depth_right.x = corners[2].x - corners[6].x;
    depth_right.y = corners[2].y - corners[6].y;
    depth_right.z = corners[2].z - corners[6].z;
    NUVEC4 far_left;
    far_left.x = corners[5].x - corners[6].x;
    far_left.y = corners[5].y - corners[6].y;
    far_left.z = corners[5].z - corners[6].z;
    NuVecCross((NUVEC *)left, (NUVEC *)&near_up, (NUVEC *)&depth_left);
    NuVecNorm((NUVEC *)left, (NUVEC *)left);
    f32 dot = (left->y * corners[0].y + left->x * corners[0].x) + left->z * corners[0].z;
    left->w = -dot;
    NuVecCross((NUVEC *)right, (NUVEC *)&depth_right, (NUVEC *)&far_down);
    NuVecNorm((NUVEC *)right, (NUVEC *)right);
    dot = (right->y * corners[6].y + right->x * corners[6].x) + right->z * corners[6].z;
    right->w = -dot;
    NuVecCross((NUVEC *)top, (NUVEC *)&far_left, (NUVEC *)&depth_right);
    NuVecNorm((NUVEC *)top, (NUVEC *)top);
    dot = (top->y * corners[6].y + top->x * corners[6].x) + top->z * corners[6].z;
    top->w = -dot;
    NuVecCross((NUVEC *)bottom, (NUVEC *)&depth_left, (NUVEC *)&near_right);
    NuVecNorm((NUVEC *)bottom, (NUVEC *)bottom);
    dot = (bottom->y * corners[0].y + bottom->x * corners[0].x) + bottom->z * corners[0].z;
    bottom->w = -dot;
    NuVecCross((NUVEC *)far_plane, (NUVEC *)&far_down, (NUVEC *)&far_left);
    NuVecNorm((NUVEC *)far_plane, (NUVEC *)far_plane);
    dot = (far_plane->y * corners[6].y + far_plane->x * corners[6].x) + far_plane->z * corners[6].z;
    far_plane->w = -dot;
    NuVecCross((NUVEC *)near_plane, (NUVEC *)&near_right, (NUVEC *)&near_up);
    NuVecNorm((NUVEC *)near_plane, (NUVEC *)near_plane);
    dot = (near_plane->y * corners[0].y + near_plane->x * corners[0].x) + near_plane->z * corners[0].z;
    near_plane->w = -dot;
}

// FUNCTION: LEGOINDY 0x006dd920
static void PostShadowMakePlanePrivate(const NUVEC4 *origin, const NUVEC4 *point_a, const NUVEC4 *point_b, NUVEC4 *plane) {
    __declspec(align(16)) NUVEC a = {point_a->x - origin->x, point_a->y - origin->y, point_a->z - origin->z};
    __declspec(align(16)) NUVEC b = {point_b->x - origin->x, point_b->y - origin->y, point_b->z - origin->z};
    NuVecCross((NUVEC *)plane, &a, &b);
    NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
    plane->w = 1.0f;
    f32 dot = origin->y * plane->y + origin->x * plane->x + origin->z * plane->z;
    plane->w = -dot;
}

// Register helper (eax source, ecx destination); its single caller is the
// frustum cube below.
// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void NuMtxCopyRaw(NUMTX *destination, const NUMTX *source) {
    destination->m00 = source->m00;
    destination->m01 = source->m01;
    destination->m02 = source->m02;
    destination->m03 = source->m03;
    destination->m10 = source->m10;
    destination->m11 = source->m11;
    destination->m12 = source->m12;
    destination->m13 = source->m13;
    destination->m20 = source->m20;
    destination->m21 = source->m21;
    destination->m22 = source->m22;
    destination->m23 = source->m23;
    destination->m30 = source->m30;
    destination->m31 = source->m31;
    destination->m32 = source->m32;
    destination->m33 = source->m33;
}

// Leaves w unwritten, and the copy below takes that word too.
// Not paired with a LIJ1 address: the functions here need it.
static inline NUVEC4 operator*(f32 scale, const NUVEC4 &v) {
    NUVEC4 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

// The parentheses around the fov product order the operands of a later one.
// FUNCTION: LEGOINDY 0x006dd9b0
void PostShadowComputeFrustumCube(const NUCAMERA *camera, NUVEC4 *corners, NUVEC4 *plane) {
    f32 half_fov = (camera->fov * 0.5f);
    i32 angle = (i32)(half_fov * 10430.3779296875);
    f32 height = NuSinApprox(angle) * camera->near_clip / NuSinApprox(angle + 0x4000);
    f32 width = height / camera->aspect;
    f32 far_scale = camera->far_clip / camera->near_clip;
    OccluderVertexSet(&corners[0], -width, -height, camera->near_clip, 1.0f);
    OccluderVertexSet(&corners[1], -width, height, camera->near_clip, 1.0f);
    OccluderVertexSet(&corners[2], width, height, camera->near_clip, 1.0f);
    OccluderVertexSet(&corners[3], width, -height, camera->near_clip, 1.0f);
    NUVEC4 far_0 = far_scale * corners[0];
    corners[4].Set(far_0);
    NUVEC4 far_1 = far_scale * corners[1];
    corners[5].Set(far_1);
    NUVEC4 far_2 = far_scale * corners[2];
    corners[6].Set(far_2);
    NUVEC4 far_3 = far_scale * corners[3];
    corners[7].Set(far_3);
    NUMTX matrix;
    NuMtxCopyRaw(&matrix, &camera->mtx);
    for (i32 i = 0; i < 8; ++i) {
        NuVecMtxTransform((NUVEC *)&corners[i], (NUVEC *)&corners[i], &matrix);
    }
    PostShadowMakePlanePrivate(&corners[4], &corners[5], &corners[6], plane);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 NuGeometryVecDot(const NUVEC *a, const NUVEC *b) {
    return a->y * b->y + a->x * b->x + a->z * b->z;
}

// FUNCTION: LEGOINDY 0x006ddbe0
static void PostShadowMakePlaneFromNormal(const NUVEC4 *origin, const NUVEC *normal, NUVEC4 *plane) {
    OccluderVertexSet(plane, normal->x, normal->y, normal->z, 0.0f);
    NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
    plane->w = 1.0f;
    plane->w = -NuGeometryVecDot((const NUVEC *)origin, (const NUVEC *)plane);
}

// FUNCTION: LEGOINDY 0x006ddc40
i32 PostShadowComputePlanes(const NUVEC4 *direction, const NUVEC4 *corners, NUVEC4 *planes) {
    f32 extrusion = -PostShadowPlaneExtrusion;
    u8 positive[6];
    NUVEC4 b;
    NUVEC4 a;
    NUVEC4 normal;
    i32 count = 0;
    NUVEC4 offset;
    offset.x = direction->x * extrusion;
    offset.y = direction->y * extrusion;
    offset.z = direction->z * extrusion;
    for (i32 face = 0; face < 6; ++face) {
        i32 origin_index = PostShadowCubeFaceIndices[face][0];
        i32 index_a = PostShadowCubeFaceIndices[face][1];
        i32 index_b = PostShadowCubeFaceIndices[face][2];
        const NUVEC4 *origin = &corners[origin_index];
        const NUVEC4 *point_a = &corners[index_a];
        const NUVEC4 *point_b = &corners[index_b];
        b.x = point_b->x - origin->x;
        b.y = point_b->y - origin->y;
        b.z = point_b->z - origin->z;
        a.x = point_a->x - origin->x;
        a.y = point_a->y - origin->y;
        a.z = point_a->z - origin->z;
        NuVecCross((NUVEC *)&normal, (NUVEC *)&a, (NUVEC *)&b);
        f32 dot = ((normal.x * offset.x) + (normal.y * offset.y)) + normal.z * offset.z;
        positive[face] = dot >= 0.0f ? 1 : 0;
        if (positive[face] == 0) {
            NUVEC4 inward = -normal;
            PostShadowMakePlaneFromNormal(origin, (NUVEC *)&inward, &planes[count++]);
        }
    }
    for (i32 edge = 0; edge < 12 && count < 9; ++edge) {
        i32 first_face = cubeEdgeTopologies[edge][0];
        i32 second_face = cubeEdgeTopologies[edge][1];
        if (positive[first_face] != positive[second_face]) {
            const NUVEC4 *origin = &corners[cubeEdgeIndices[edge][0]];
            const NUVEC4 *other = &corners[cubeEdgeIndices[edge][1]];
            NUVEC4 extruded = *origin + offset;
            if (positive[first_face] != 0) {
                PostShadowMakePlanePrivate(origin, other, &extruded, &planes[count++]);
            } else {
                PostShadowMakePlanePrivate(&extruded, other, origin, &planes[count++]);
            }
        }
    }
    return count;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 SscLenSq(const nuvec_s &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void SscAdd(nuvec_s &o, const nuvec_s &a, const nuvec_s &b) {
    o.x = a.x + b.x;
    o.y = a.y + b.y;
    o.z = a.z + b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void SscScale(nuvec_s &o, const nuvec_s &v, f32 s) {
    o.x = v.x * s;
    o.y = v.y * s;
    o.z = v.z * s;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 SscDot(const nuvec_s &a, const nuvec_s &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void SscSub(nuvec_s &o, const nuvec_s &a, const nuvec_s &b) {
    o.x = a.x - b.x;
    o.y = a.y - b.y;
    o.z = a.z - b.z;
}

// FUNCTION: LEGOINDY 0x006dded0
void PostShadowComputeCapsule(const NUVEC4 *direction, const NUVEC4 *corners, NUVEC4 *center, NUVEC4 *endpoint, f32 *radius) {
    center->x = corners[0].x;
    center->y = corners[0].y;
    center->z = corners[0].z;
    center->w = corners[0].w;
    for (i32 i = 1; i < 8; ++i) {
        SscAdd(*(nuvec_s *)center, *(const nuvec_s *)&corners[i], *(nuvec_s *)center);
    }
    SscScale(*(nuvec_s *)center, *(nuvec_s *)center, 0.125f);
    *radius = 0.0f;
    f32 distance;
    NUVEC4 delta;
    for (i32 i = 0; i < 8; ++i) {
        SscSub(*(nuvec_s *)&delta, *(nuvec_s *)center, *(nuvec_s *)&corners[i]);
        distance = SscLenSq(*(nuvec_s *)&delta);
        if (distance > *radius) {
            *radius = distance;
        }
    }
    *radius = NuFsqrt(distance);
    NUVEC4 scaled;
    SscScale(*(nuvec_s *)&scaled, *(const nuvec_s *)direction, 100.0f);
    SscSub(*(nuvec_s *)&delta, *(nuvec_s *)center, *(nuvec_s *)&scaled);
    OccluderVertexSet(endpoint, delta.x, delta.y, delta.z, delta.w);
}

// FUNCTION: LEGOINDY 0x006de1a0
static i32 ShadowSegmentClip(const nuvec_s *start, const nuvec_s *end, const nuvec_s *point, f32 radius0, f32 radius1) {
    __declspec(align(16)) nuvec_s segment;
    nuvec_s delta;
    SscSub(segment, *end, *start);
    f32 length = SscLenSq(segment);
    SscSub(delta, *point, *start);
    f32 dot = SscDot(segment, delta);
    f32 inverse = 1.0f / length;
    f32 projection = inverse * dot;
    projection *= projection > 0.0f;
    projection = (projection > 1.0f) + projection * (projection <= 1.0f);
    f32 distance = SscLenSq(delta);
    distance = distance + length * projection * projection - dot * 2.0f * projection;
    f64 sum = (f64)radius0 + radius1;
    if (distance > (f32)(sum * sum)) {
        return 0;
    }
    f64 difference = (f64)radius0 - radius1;
    f32 difference_squared = difference * difference;
    return difference_squared > distance ? 1 : 2;
}

struct Unk006de350Set { // stride 0x2d0
    nuvec_s endpoint0;  // 0x00
    f32 w0;
    nuvec_s endpoint1; // 0x10
    f32 w1;
    f32 shadow_radius; // 0x20
    u8 unknown_24[0x2d0 - 0x24];
};

class Unk006de350Light {
  public:
    u8 unknown_0000[0x3e0];
    Unk006de350Set sets[1]; // 0x3e0
    i32 TestSphere(const nuvec_s *center, f32 radius, i32 set);
};

// FUNCTION: LEGOINDY 0x006de350
i32 Unk006de350Light::TestSphere(const nuvec_s *center, f32 radius, i32 set) {
    return ShadowSegmentClip(&sets[set].endpoint0, &sets[set].endpoint1, center, sets[set].shadow_radius, radius);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);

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

// FUNCTION: LEGOINDY 0x006de390
i32 Unk_006de390(i32 size, i32 *offset, i32 unused, i32 align) {
    i32 start = (*offset + align - 1) & ~(align - 1);
    *offset = start + size;
    return start;
}

// FUNCTION: LEGOINDY 0x006de3b0
i32 Unk_006de3b0(i32 size, i32 *offset, i32 unused, i32 align) {
    i32 start = (*offset + align - 1) & ~(align - 1);
    *offset = start + size;
    return start;
}

// FUNCTION: LEGOINDY 0x006de3d0
i32 Unk_006de3d0(i32 a) {
    return a;
}

// FUNCTION: LEGOINDY 0x006de3e0
void FUN_006de3e0(f32 *m, f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11, f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23,
                  f32 m30, f32 m31, f32 m32, f32 m33) {
    m[0] = m00;
    m[1] = m01;
    m[2] = m02;
    m[3] = m03;
    m[4] = m10;
    m[5] = m11;
    m[6] = m12;
    m[7] = m13;
    m[8] = m20;
    m[9] = m21;
    m[10] = m22;
    m[11] = m23;
    m[12] = m30;
    m[13] = m31;
    m[14] = m32;
    m[15] = m33;
}

// FUNCTION: LEGOINDY 0x006de460
void FUN_006de460(char *p) {
    PCDeviceSetPixelShaderConstantsF(0x85, (f32 *)(p + 0x12c), 1);
    PCDeviceSetPixelShaderConstantsF(0x86, (f32 *)(p + 0x13c), 1);
    PCDeviceSetPixelShaderConstantsF(0x88, (f32 *)(p + 0x14c), 1);
    for (i32 i = 0; i < *(i32 *)(p + 0x124); i++) {
        PCDeviceSetPixelShaderConstantsF(0x89 + i * 7, &((Unk6de460 *)p)->lights[i].m[0][0], 4);
        PCDeviceSetPixelShaderConstantsF(0x8d + i * 7, ((Unk6de460 *)p)->lights[i].a, 1);
        PCDeviceSetPixelShaderConstantsF(0x8e + i * 7, ((Unk6de460 *)p)->lights[i].b, 1);
        PCDeviceSetPixelShaderConstantsF(0x8f + i * 7, ((Unk6de460 *)p)->lights[i].c, 1);
    }
}
struct UnkGraphicsRenderTexture;
struct PCEffectTexView;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct Unk006d5db0Shaders {
    IDirect3DVertexShader9 *vertex;
    IDirect3DPixelShader9 *pixel;
};

extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);

extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);
// GLOBAL: LEGOINDY 0x029ddcc8
extern IDirect3DVertexShader9 *g_nutex_029ddcc8;
// GLOBAL: LEGOINDY 0x029ddccc
extern IDirect3DPixelShader9 *g_nutex_029ddccc;

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dSetShaders(Unk006d5db0Shaders *shaders) {
    if (shaders != 0) {
        if (g_nutex_029ddcc8 != shaders->vertex) {
            PCDeviceSetVertexShader(shaders->vertex);
            g_nutex_029ddcc8 = shaders->vertex;
        }
        if (g_nutex_029ddccc != shaders->pixel) {
            PCDeviceSetPixelShader(shaders->pixel);
            g_nutex_029ddccc = shaders->pixel;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
    }
}

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);

void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);

void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

void FUN_0066a370(i32 a, i32 b, i32 c, numtx_s *m);

void FUN_006c0e20(char flag);

void FUN_006befd0(char flag);

void FUN_006beff0(f32 *p, f32 x, f32 y, f32 z, f32 w, i32 b);
// GLOBAL: LEGOINDY 0x00922a14
extern char g_unk00922a14;
// GLOBAL: LEGOINDY 0x009d1f3c
extern i32 g_unk009d1f3c;
extern i32 g_unk00b09748[][2];
// GLOBAL: LEGOINDY 0x029ddcfc
extern PCEffectTexView *g_unk029ddcfc;
// GLOBAL: LEGOINDY 0x029f3aac
extern Unk006d5db0Shaders *g_unk029f3aac;
// GLOBAL: LEGOINDY 0x029f3aec
extern Unk006d5db0Shaders *g_unk029f3aec;
// GLOBAL: LEGOINDY 0x029f3af0
extern Unk006d5db0Shaders *g_unk029f3af0;

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_BindSampled706d40(PCEffectTexView *tex, u32 stage) {
    if (tex != 0) {
        u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
        if (g_unk00b09748[stage][0] != (i32)s[0] || g_unk00b09748[stage][1] != (i32)s[1]) {
            PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
        }
    }
    PCGraphicsBindEffectTexture(tex, stage);
}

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

// FUNCTION: LEGOINDY 0x006de510
void FUN_006de510(Unk6de510Light *light, PCEffectTexView *tex6, PCEffectTexView *tex2, PCEffectTexView *tex0) {
    numtx_s m;
    if (light->type == 1) {
        f32 s = light->f44 * 2.0f;
        m.m00 = s;
        m.m01 = 0.0f;
        m.m02 = 0.0f;
        m.m03 = light->f08;
        m.m10 = 0.0f;
        m.m11 = s;
        m.m12 = 0.0f;
        m.m13 = light->f0c;
        m.m20 = 0.0f;
        m.m21 = 0.0f;
        m.m22 = s;
        m.m23 = light->f10;
        m.m30 = 0.0f;
        m.m31 = 0.0f;
        m.m32 = 0.0f;
        m.m33 = 1.0f;
    } else if (light->type == 2) {
        NuMtxSetIdentity(&m);
    }
    FUN_0066a370(0x11, 0, 1, &m);
    FUN_006c0e20(1);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 1);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0xbd, 8);
    PCDeviceSetRenderState(0x36, 8);
    PCDeviceSetRenderState(0xbb, 7);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0xbc, 1);
    PCDeviceSetRenderState(0x39, 0xff);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    Nu3dSetShaders(g_unk029f3aac);
    if (light->type == 1) {
        FUN_006befd0(0);
    } else {
        FUN_006beff0(&light->f58, light->f48, light->f50, light->f4c, light->f44, 0);
    }
    FUN_006c0e20(0);
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x38, 3);
    PCDeviceSetRenderState(0x39, 1);
    PCDeviceSetRenderState(0x37, 2);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    if (!g_unk00922a14 || g_unk009d1f3c != 2) {
        PCDeviceSetRenderState(0xce, 0);
        PCDeviceSetRenderState(0x1b, 1);
        PCDeviceSetRenderState(0xab, 1);
        PCDeviceSetRenderState(0x13, 5);
        PCDeviceSetRenderState(0x14, 2);
        g_unk009d1f3c = 2;
    }
    if (light->type == 1) {
        Nu3dSetShaders(g_unk029f3aec);
        PCDeviceSetPixelShaderConstantsF(0xaa, &light->fb4, 3);
    } else if (light->type == 2) {
        Nu3dSetShaders(g_unk029f3af0);
        PCDeviceSetPixelShaderConstantsF(0xaa, &light->fb4, 7);
    }
    Unk_BindSampled706d40(tex0, 0);
    Unk_BindSampled706d40(g_unk029ddcfc, 1);
    Unk_BindSampled706d40(tex2, 2);
    Unk_BindSampled706d40(tex6, 6);
    if (light->type == 1) {
        FUN_006befd0(0);
    } else {
        FUN_006beff0(&light->f58, light->f48, light->f50, light->f4c, light->f44, 1);
    }
    PCDeviceSetRenderState(0x34, 0);
}

struct Unk6df570Mtx {
    f32 f[16];
};

void NuMtxSetIdentity(numtx_s *m);

void NuMtxInv(numtx_s *m, numtx_s *m0);

void NuMtxTranspose(numtx_s *m, numtx_s *m0);

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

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

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);

class CD3DCore {
  public:
    void FUN_00523760(char flag);
    void FUN_005237e0(char flag);
    void FUN_00523ee0(char a, char b, i32 mode);
};

// GLOBAL: LEGOINDY 0x009cbcd0
extern CD3DCore g_unk009cbcd0;
// GLOBAL: LEGOINDY 0x009737c8
extern i32 g_unk009737c8;
// GLOBAL: LEGOINDY 0x00920814
extern i32 g_unk00920814;
// GLOBAL: LEGOINDY 0x009cbd68
extern u32 g_unk009cbd68;
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;
// GLOBAL: LEGOINDY 0x00b07fc0
extern Unk6df570Mtx g_unkb07fc0;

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

// Not paired with a LIJ1 address: the functions here need it.
static void Unk7150BindShaders(Unk7150Shaders *s) {
    if (s != 0) {
        if (g_nutex_029ddcc8 != s->vs) {
            PCDeviceSetVertexShader(s->vs);
            g_nutex_029ddcc8 = s->vs;
        }
        if (g_nutex_029ddccc != s->ps) {
            PCDeviceSetPixelShader(s->ps);
            g_nutex_029ddccc = s->ps;
        }
    } else {
        PCDeviceSetVertexShader(0);
        PCDeviceSetPixelShader(0);
        g_nutex_029ddcc8 = 0;
        g_nutex_029ddccc = 0;
    }
}

// Draws the stacked shadow/light slices; the original takes the context and a
// level (stack args).
// FUNCTION: LEGOINDY 0x006de920
void FUN_006de920(Unk7150Ctl *p, i32 level) {
    i32 count = (i32)((p->f44 - p->f40) / 0.10000000149011612);
    i32 n = count < g_unk009737c8 ? count : g_unk009737c8;
    if (g_unk00920814 == 0 || p->mode == 2) {
        n = 1;
    }
    for (i32 i = 0; i < n; i++) {
        f32 fi = (f32)i;
        f32 t = fi / (f32)(n - 1);
        f32 w;
        if (n == 1) {
            w = 1.0f;
        } else {
            w = (1.0f - (fi / n)) + fi / n * 0.0;
        }
        Unk6df570Mtx proj;
        if (p->mode == 1) {
            f32 scale;
            if (n == 1) {
                scale = p->f44;
            } else {
                scale = (1.0f - t) * p->f40 + t * p->f44;
            }
            proj.f[0] = scale;
            proj.f[1] = 0.0f;
            proj.f[2] = 0.0f;
            proj.f[3] = p->f8;
            proj.f[4] = 0.0f;
            proj.f[5] = scale;
            proj.f[6] = 0.0f;
            proj.f[7] = p->fc;
            proj.f[8] = 0.0f;
            proj.f[9] = 0.0f;
            proj.f[10] = scale;
            proj.f[11] = p->f10;
            proj.f[12] = 0.0f;
            proj.f[13] = 0.0f;
            proj.f[14] = 0.0f;
            proj.f[15] = 1.0f;
        } else if (p->mode == 2) {
            Unk6df570Mtx tm;
            NuMtxTranspose((numtx_s *)&tm, (numtx_s *)&p->m58);
            f32 hh = p->f44;
            f32 ang = p->f48 * 0.5;
            f32 s = NuSinApprox((i32)(ang * 182.04444885253906));
            f32 ww = s / NuSinApprox(0x4000 - (i32)(ang * -182.04444885253906)) * hh;
            Unk6df570Mtx d;
            d.f[0] = ww;
            d.f[1] = 0.0f;
            d.f[2] = 0.0f;
            d.f[3] = 0.0f;
            d.f[4] = 0.0f;
            d.f[5] = ww;
            d.f[6] = 0.0f;
            d.f[7] = 0.0f;
            d.f[8] = 0.0f;
            d.f[9] = 0.0f;
            d.f[10] = hh;
            d.f[11] = 0.0f;
            d.f[12] = 0.0f;
            d.f[13] = 0.0f;
            d.f[14] = 0.0f;
            d.f[15] = 1.0f;
            NuMtxMulH((NUMTX *)&proj, (NUMTX *)&tm, (NUMTX *)&d);
        }
        Unk6df570Mtx vp;
        NuMtxTranspose((numtx_s *)&vp, (numtx_s *)&g_unkb07fc0);
        PCDeviceSetVertexShaderConstantsF(0, vp.f, 4);
        PCDeviceSetVertexShaderConstantsF(0x10, proj.f, 4);
        g_unk009cbcd0.FUN_00523ee0(1, 1, 0);
        PCDeviceSetRenderState(0x16, 1);
        PCDeviceSetRenderState(0xf, 0);
        PCDeviceSetRenderState(0x1b, 0);
        PCDeviceSetRenderState(7, 1);
        PCDeviceSetRenderState(0xe, 0);
        PCDeviceSetRenderState(0x17, 4);
        Unk7150BindShaders((Unk7150Shaders *)g_unk029f3aac);
        if (g_unk009cbd68 & 0x100) {
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 1);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0xbd, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0xbb, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0xbc, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0xba, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            PCDeviceSetRenderState(0x39, level + 1);
            PCDeviceSetRenderState(0x3a, 0x7f);
            PCDeviceSetRenderState(0x3b, 0x80);
            if (p->mode == 1) {
                g_unk009cbcd0.FUN_00523760(0);
            } else {
                g_unk009cbcd0.FUN_005237e0(0);
            }
        } else {
            PCDeviceSetRenderState(0x16, 2);
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            PCDeviceSetRenderState(0x39, level + 1);
            PCDeviceSetRenderState(0x3a, 0x7f);
            PCDeviceSetRenderState(0x3b, 0x80);
            if (p->mode == 1) {
                g_unk009cbcd0.FUN_00523760(0);
            } else {
                g_unk009cbcd0.FUN_005237e0(0);
            }
            PCDeviceSetRenderState(0x16, 3);
            PCDeviceSetRenderState(0x34, 1);
            PCDeviceSetRenderState(0xb9, 0);
            PCDeviceSetRenderState(0x38, 6);
            PCDeviceSetRenderState(0x36, 6);
            PCDeviceSetRenderState(0x37, 1);
            PCDeviceSetRenderState(0x35, 1);
            PCDeviceSetRenderState(0x39, 0);
            PCDeviceSetRenderState(0x3a, 0);
            PCDeviceSetRenderState(0x3b, 0);
            PCDeviceSetRenderState(0x39, level + 1);
            PCDeviceSetRenderState(0x3a, 0x7f);
            PCDeviceSetRenderState(0x3b, 0x80);
            if (p->mode == 1) {
                g_unk009cbcd0.FUN_00523760(0);
            } else {
                g_unk009cbcd0.FUN_005237e0(0);
            }
        }
        g_unk009cbcd0.FUN_00523ee0(0, 1, 0);
        PCDeviceSetRenderState(0x16, 2);
        PCDeviceSetRenderState(0xb9, 0);
        PCDeviceSetRenderState(7, 0);
        PCDeviceSetRenderState(0x38, 6);
        PCDeviceSetRenderState(0x36, 1);
        PCDeviceSetRenderState(0x37, 3);
        PCDeviceSetRenderState(0x35, 1);
        PCDeviceSetRenderState(0x39, 0);
        PCDeviceSetRenderState(0x3a, 0);
        PCDeviceSetRenderState(0x3b, 0);
        PCDeviceSetRenderState(0x39, level + 1);
        PCDeviceSetRenderState(0x3a, 0x80);
        PCDeviceSetRenderState(0x3b, 0xff);
        PCDeviceSetRenderState(0x1b, 1);
        if (g_unk00920814 == 0) {
            PCDeviceSetRenderState(0x13, 9);
            PCDeviceSetRenderState(0x14, 3);
            PCDeviceSetRenderState(0xab, 1);
        } else {
            PCDeviceSetRenderState(0x13, 2);
            PCDeviceSetRenderState(0x14, 2);
            PCDeviceSetRenderState(0xab, 1);
        }
        f32 v = w * p->fac * 0.5;
        f32 ps[4];
        ps[0] = v;
        ps[1] = v;
        ps[2] = v;
        ps[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(g_unk009cc4c4 >= 4 ? 0x85 : 0, ps, 1);
        Unk7150BindShaders((Unk7150Shaders *)g_unk029f3aac);
        if (p->mode == 1) {
            g_unk009cbcd0.FUN_00523760(0);
        } else {
            g_unk009cbcd0.FUN_005237e0(0);
        }
    }
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x34, 0);
}

// FUNCTION: LEGOINDY 0x006df010
static void FUN_006df010(Unk707840Dest *dest, Unk6df010Light *light, i32 face) {
    Unk6df570Mtx inv;
    Unk6df570Mtx tmp;
    Unk6df570Mtx bias;
    i32 i;
    NUVEC *dir;
    f32 far_plane;
    Unk707840Face *src;
    if (light->type == 0) {
        NuMtxInv((numtx_s *)&inv, (numtx_s *)&light->me0);
        dest->f12c = 0.0f;
        dir = (NUVEC *)&dest->f12c;
        dest->f130 = 0.0f;
        dest->f134 = -1.0f;
        dest->f138 = 0.0f;
        NuVecMtxRotate(dir, dir, (numtx_s *)&inv);
        NuVecMtxRotate(dir, dir, (numtx_s *)&light->m60);
        NuVecNorm(dir, dir);
    } else {
        struct V4 {
            f32 x, y, z, w;
        };

        *(V4 *)&dest->f12c = *(V4 *)&dest->f20;
    }
    // Both arms are the same in the original: the flag is still tested.
    if (light->f05) {
        dest->f13c = light->f160;
    } else {
        dest->f13c = light->f160;
    }
    dest->f140 = light->f164 > 0.0f ? 1.0f / light->f164 : 0.0f;
    dest->f144 = 1.0f - light->f168;
    dest->f148 = light->f16c;
    far_plane = dest->count == 1 ? 1000.0f : light->f1268;
    dest->f14c = far_plane;
    dest->f150 = dest->f40;
    dest->f154 = 1.0f / (dest->f44 - dest->f40);
    dest->f158 = dest->f4c;
    bias.f[0] = 0.5f;
    bias.f[1] = 0.0f;
    bias.f[2] = 0.0f;
    bias.f[3] = 0.0f;
    bias.f[4] = 0.0f;
    bias.f[5] = -0.5f;
    bias.f[6] = 0.0f;
    bias.f[7] = 0.0f;
    bias.f[8] = 0.0f;
    bias.f[9] = 0.0f;
    bias.f[10] = 0.5f;
    bias.f[11] = 0.0f;
    bias.f[12] = 0.5f;
    bias.f[13] = 0.5f;
    bias.f[14] = 0.5f;
    bias.f[15] = 1.0f;
    for (i = 0; i < dest->count; i++) {
        Unk6df010View *view = dest->views[i];
        src = light->type == 1 ? &light->faces[face] : &light->faces[i];
        NuMtxInv((numtx_s *)&tmp, (numtx_s *)&src->m);
        NuMtxTranspose((numtx_s *)&dest->entries[i].m, (numtx_s *)&view->m50);
        NuMtxMulH((NUMTX *)&inv, (const NUMTX *)&tmp, (const NUMTX *)&view->m10);
        NuMtxMulH((NUMTX *)&inv, (const NUMTX *)&inv, (const NUMTX *)&bias);
        NuMtxInvH((numtx_s *)&inv, (const numtx_s *)&inv);
        dest->entries[i].a[0] = inv.f[2];
        dest->entries[i].a[1] = inv.f[6];
        dest->entries[i].a[2] = inv.f[10];
        dest->entries[i].a[3] = inv.f[14];
        dest->entries[i].b[0] = inv.f[3];
        dest->entries[i].b[1] = inv.f[7];
        dest->entries[i].b[2] = inv.f[11];
        dest->entries[i].b[3] = inv.f[15];
        dest->entries[i].c[0] = src->f0c0;
        dest->entries[i].c[1] = 1.0f - src->f0c4;
        dest->entries[i].c[2] = light->f170;
        dest->entries[i].c[3] = 1.0f / (light->f174 - light->f170);
    }
}

// Keeps FUN_006df010 alive and static until its caller (0x739020) is in this
// file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006df010(Unk6df010Light *light, Unk707840Dest *dest, i32 face) {
    FUN_006df010(dest, light, face);
    FUN_006df010(dest, light, -1);
}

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

// FUNCTION: LEGOINDY 0x006df2f0
static __declspec(noinline) NUMTX *Unk_006df2f0(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    NuMtxMulH(dst, a, b);
    return dst;
}

// Not paired with a LIJ1 address: the functions here need it.
NUMTX *Unk_InlineUser_006df2f0(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
    return Unk_006df2f0(dst, a, b);
}

// FUNCTION: LEGOINDY 0x006df300
static __declspec(noinline) NUVEC *Unk_006df300(NUVEC *out, NUVEC *v, NUMTX *m) {
    NuVecMtxTransformH(out, v, m);
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
NUVEC *Unk_InlineUser_006df300(NUVEC *out, NUVEC *v, NUMTX *m) {
    return Unk_006df300(out, v, m);
}

// FUNCTION: LEGOINDY 0x006df310
static __declspec(noinline) Unk6df570Mtx *Unk_006df310(Unk6df570Mtx *mi, Unk6df570Mtx *m0) {
    NuMtxInvH((numtx_s *)mi, (const numtx_s *)m0);
    return mi;
}

// Not paired with a LIJ1 address: the functions here need it.
Unk6df570Mtx *Unk_InlineUser_006df310(Unk6df570Mtx *mi, Unk6df570Mtx *m0) {
    return Unk_006df310(mi, m0);
}

// FUNCTION: LEGOINDY 0x006df320
static __declspec(noinline) Unk6df570Mtx *Unk_006df320(Unk6df570Mtx *m, Unk6df570Mtx *m0) {
    NuMtxInv((numtx_s *)m, (numtx_s *)m0);
    return m;
}

// Not paired with a LIJ1 address: the functions here need it.
Unk6df570Mtx *Unk_InlineUser_006df320(Unk6df570Mtx *m, Unk6df570Mtx *m0) {
    return Unk_006df320(m, m0);
}

// FUNCTION: LEGOINDY 0x006df330
void Unk_006df330(void) {
}

// FUNCTION: LEGOINDY 0x006df340
static __declspec(noinline) NUVEC *Unk_006df340(NUVEC *out, NUVEC *v) {
    NuVecNeg(out, v);
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
NUVEC *Unk_InlineUser_006df340(NUVEC *out, NUVEC *v) {
    return Unk_006df340(out, v);
}

// FUNCTION: LEGOINDY 0x006df350
static __declspec(noinline) NUVEC *Unk_006df350(NUVEC *out, NUVEC *v) {
    NuVecNorm(out, v);
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
NUVEC *Unk_InlineUser_006df350(NUVEC *out, NUVEC *v) {
    return Unk_006df350(out, v);
}

// FUNCTION: LEGOINDY 0x006df360
static __declspec(noinline) NUVEC *Unk_006df360(NUVEC *out, const NUVEC *l, const NUVEC *r) {
    NuVecCross(out, l, r);
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
NUVEC *Unk_InlineUser_006df360(NUVEC *out, const NUVEC *l, const NUVEC *r) {
    return Unk_006df360(out, l, r);
}

// FUNCTION: LEGOINDY 0x006df370
static __declspec(noinline) float Unk_006df370(nuvec_s *a, nuvec_s *b) {
    return NuVecDot(a, b);
}

// Not paired with a LIJ1 address: the functions here need it.
float Unk_InlineUser_006df370(nuvec_s *a, nuvec_s *b) {
    return Unk_006df370(a, b);
}

// FUNCTION: LEGOINDY 0x006df380
static __declspec(noinline) NUVEC *Unk_006df380(NUVEC *out, NUVEC *a, NUVEC *b) {
    NuVecAdd(out, a, b);
    return out;
}

// Not paired with a LIJ1 address: the functions here need it.
NUVEC *Unk_InlineUser_006df380(NUVEC *out, NUVEC *a, NUVEC *b) {
    return Unk_006df380(out, a, b);
}

// FUNCTION: LEGOINDY 0x006df390
static VuVec00707bc0 FUN_006df390(const VuVec00707bc0 &a, const VuVec00707bc0 &b) {
    return VuVec00707bc0(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z, 1.0f);
}

// FUNCTION: LEGOINDY 0x006df400
static VuVec00707bc0 FUN_006df400(const VuVec00707bc0 &a, const VuVec00707bc0 &b) {
    return VuVec00707bc0(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, 1.0f);
}

// Keeps FUN_006df390 and FUN_006df400 alive and static; their callers are
// unknown.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006df390(VuVec00707bc0 *out, const VuVec00707bc0 *a, const VuVec00707bc0 *b) {
    out[0] = FUN_006df390(a[0], b[0]);
    out[1] = FUN_006df400(a[0], b[0]);
    out[2] = FUN_006df390(a[1], b[1]);
    out[3] = FUN_006df400(a[1], b[1]);
}

// FUNCTION: LEGOINDY 0x006df470
void Unk_006df470(void) {
}

// FUNCTION: LEGOINDY 0x006df480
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

// FUNCTION: LEGOINDY 0x006df570
static void FUN_006df570(Unk6df570Mtx *in, char *out) {
    Unk6df570Mtx m;
    Unk6df570Mtx a;
    Unk6df570Mtx b;
    Unk6df570Mtx c;
    m.f[0] = 1.0f;
    m.f[1] = 0.0f;
    m.f[2] = 0.0f;
    m.f[3] = 0.0f;
    m.f[4] = 0.0f;
    m.f[5] = 1.0f;
    m.f[6] = 0.0f;
    m.f[7] = 0.0f;
    m.f[8] = 0.0f;
    m.f[9] = 0.0f;
    m.f[10] = 2.0f;
    m.f[11] = 0.0f;
    m.f[12] = 0.0f;
    m.f[13] = 0.0f;
    m.f[14] = -1.0f;
    m.f[15] = 1.0f;
    NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
    b = a;
    NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
    *(Unk6df570Mtx *)(out + 0x10) = c;
}

// FUNCTION: LEGOINDY 0x006df630
static void FUN_006df630(Unk6df570Mtx *in, char *out) {
    Unk6df570Mtx m;
    Unk6df570Mtx a;
    Unk6df570Mtx b;
    Unk6df570Mtx c;
    m.f[0] = 1.0f;
    m.f[1] = 0.0f;
    m.f[2] = 0.0f;
    m.f[3] = 0.0f;
    m.f[4] = 0.0f;
    m.f[5] = 1.0f;
    m.f[6] = 0.0f;
    m.f[7] = 0.0f;
    m.f[8] = 0.0f;
    m.f[9] = 0.0f;
    m.f[10] = 2.0f;
    m.f[11] = 0.0f;
    m.f[12] = 0.0f;
    m.f[13] = 0.0f;
    m.f[14] = -1.0f;
    m.f[15] = 1.0f;
    NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
    b = a;
    NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
    *(Unk6df570Mtx *)(out + 0x10) = c;
}

// Stand-in callers (originals are in other TUs): keep the statics emitted.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_006df570_Caller(Unk6df570Mtx *in, char *out) {
    FUN_006df570(in, out);
    FUN_006df630(in, out);
}

// GLOBAL: LEGOINDY 0x00869850
extern NUMTX g_unklb1x00897df0;

// FUNCTION: LEGOINDY 0x006df6f0
static void FUN_006df6f0(char *light, char *out) {
    NUMTX inv;
    NUMTX copy1;
    NUMTX product;
    NUMTX copy2;
    NUMTX result;
    NuMtxInvH(&inv, (const NUMTX *)(light + 0x60));
    copy1 = inv;
    NuMtxMulH(&product, &copy1, (NUMTX *)(out + 0x10));
    copy2 = product;
    NuMtxMulH(&result, &copy2, &g_unklb1x00897df0);
    *(NUMTX *)(out + 0x50) = result;
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_006df6f0_Caller(char *light, char *out) {
    FUN_006df6f0(light, out);
}

// FUNCTION: LEGOINDY 0x006df780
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

// FUNCTION: LEGOINDY 0x006df880
static bool FUN_006df880(Unk_006df880_s *p) {
    if (p->count > 0) {
        return false;
    }
    for (i32 i = 0; i < 2; ++i) {
        Unk_006df880_item *item = p->items[i];
        if (item != 0 && item->value_10 != item->value_14) {
            return false;
        }
    }
    return true;
}

// Keeps FUN_006df880 alive and static; no caller of it exists in the exe.
// Not paired with a LIJ1 address: the functions here need it.
bool Unk_InlineUser_006df880(Unk_006df880_s *p) {
    return FUN_006df880(p);
}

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

// FUNCTION: LEGOINDY 0x006db8f0
Unk_006db8f0_buf *FUN_006db8f0(Unk_006db8f0_src *src, VARIPTR *buf) {
    if (!src) {
        return 0;
    }
    if (src->i1f4 < 2) {
        return 0;
    }
    if (!src->p1f0) {
        return 0;
    }
    Unk_006db8f0_buf *p = (Unk_006db8f0_buf *)((buf->addr + 0xf) & ~0xf);
    buf->addr = ((buf->addr + 0xf) & ~0xf) + sizeof(Unk_006db8f0_buf);
    memset(p, 0, sizeof(Unk_006db8f0_buf));
    p->src = src;
    for (i32 i = 0; i < p->src->count; i++) {
        p->items[i].angle.x = p->items[i].angle.y = p->items[i].angle.z = 0.0f;
        p->items[i].velocity.x = p->items[i].velocity.y = p->items[i].velocity.z = 0.0f;
    }
    return p;
}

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006db9c0
bool OcclusionManager::IsActive() {
    return initialized && enabled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006db9e0
void OcclusionManager::SetOccluderDotThreshold(f32 threshold) {
    occluder_dot_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006db9f0
void OcclusionManager::SetOccluderScreenThreshold(f32 threshold) {
    occluder_screen_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006dba00
OccluderSet *OcclusionManager::GetCurrentSet() {
    return current_set;
}

struct OccCorner {
    f32 x, y, z, w;
};

// Not paired with a LIJ1 address: the functions here need it.
static inline void OccluderCross(NUVEC *dst, const NUVEC4 &a, const NUVEC4 &b) {
    NuVecCross(dst, (const NUVEC *)&a, (const NUVEC *)&b);
}

// FUNCTION: LEGOINDY 0x006dbb60
i32 OccluderSet::SortByDepth(const void *left, const void *right) {
    i32 a = *static_cast<const i32 *>(left);
    i32 b = *static_cast<const i32 *>(right);
    if (a == -1) {
        return 1;
    }
    if (b == -1) {
        return -1;
    }
    PC_OCCLUDER_RECORD *records = g_OcclusionManager.current_set->occluders;
    return records[a].depth < records[b].depth ? -1 : 1;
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

// FUNCTION: LEGOINDY 0x006dbbb0
bool OccluderSet::IsOccludedSphere(const NUVEC *center, f32 radius) {
    if (!queries_prepared || valid_count == 0) {
        return false;
    }
    NUVEC4 projected;
    NuVec4MtxTransform((nuvec4_s *)&projected, center, &projection_matrix);
    if (projected.w < radius) {
        return false;
    }
    projected.x /= projected.w;
    projected.y /= projected.w;
    projected.z /= projected.w;
    f32 screen_radius = radius / projected.w;
    i32 limit = static_cast<i32>(count) > 100 ? 100 : static_cast<i32>(count);
    for (i32 i = 0; i != limit; ++i) {
        if (indices[i] == 0xffffffffu) {
            continue;
        }
        PC_OCCLUDER_RECORD &record = occluders[indices[i]];
        if (record.depth > projected.w - radius - 2.0) {
            return false;
        }
        if (projected.x - screen_radius > record.max_x || projected.y - screen_radius > record.max_y ||
            projected.x + screen_radius < record.min_x || projected.y + screen_radius < record.min_y) {
            continue;
        }
        NUVEC4 cross;
        cross.Cross(record.transformed[2] - record.transformed[0], record.transformed[1] - record.transformed[0]);
        bool clockwise = cross.z > 0.0f;
        bool inside = true;
        for (i32 edge = 0; edge != 4; ++edge) {
            i32 start = edge;
            i32 end = (edge + 1) % 4;
            if (!clockwise) {
                start = 3 - edge;
                end = 3 - (edge + 1) % 4;
            }
            const NUVEC4 &first = record.transformed[start];
            const NUVEC4 &second = record.transformed[end];
            NUVEC4 normal(second.y - first.y, -(second.x - first.x), 0.0f, 0.0f);
            NuVecNorm(&normal.xyz, &normal.xyz);
            normal.z = normal.w = 0.0f;
            NUVEC4 delta = projected - first;
            delta.z = 0.0f;
            f32 distance = normal.Dot(delta);
            if (distance - screen_radius < 0.0) {
                inside = false;
                break;
            }
        }
        if (inside) {
            return true;
        }
    }
    return false;
}

// FUNCTION: LEGOINDY 0x006dbea0
bool OccluderSet::IsOccludedOBB(const NUVEC *minimum, const NUVEC *maximum, const NUMTX *matrix) {
    f32 min_x = 1000000.0f;
    f32 min_y = 1000000.0f;
    f32 max_x = -1000000.0f;
    f32 max_y = -1000000.0f;
    f32 min_depth = 1000000.0f;
    if (!valid_count || !queries_prepared) {
        return false;
    }
    NUVEC4 corners[8];
    OccluderVertexSet(&corners[0], minimum->x, maximum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[1], minimum->x, maximum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[2], maximum->x, maximum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[3], maximum->x, maximum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[4], minimum->x, minimum->y, minimum->z, 1.0f);
    OccluderVertexSet(&corners[5], minimum->x, minimum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[6], maximum->x, minimum->y, maximum->z, 1.0f);
    OccluderVertexSet(&corners[7], maximum->x, minimum->y, minimum->z, 1.0f);
    NUMTX transform;
    if (matrix) {
        NuMtxMulH(&transform, (NUMTX *)matrix, &projection_matrix);
    } else {
        NuMtxCopyRaw(&transform, &projection_matrix);
    }
    for (u32 i = 0; i != 8; ++i) {
        NuVec4MtxTransform((nuvec4_s *)&corners[i], (NUVEC *)&corners[i], &transform);
        if (corners[i].w <= 0.0f) {
            return false;
        }
        corners[i].x /= corners[i].w;
        corners[i].y /= corners[i].w;
        corners[i].z /= corners[i].w;
        if (corners[i].x < min_x) {
            min_x = corners[i].x;
        }
        if (corners[i].y < min_y) {
            min_y = corners[i].y;
        }
        if (corners[i].x > max_x) {
            max_x = corners[i].x;
        }
        if (corners[i].y > max_y) {
            max_y = corners[i].y;
        }
        if (corners[i].w < min_depth) {
            min_depth = corners[i].w;
        }
    }
    i32 limit = 100;
    if (static_cast<i32>(count) <= 100) {
        limit = static_cast<i32>(count);
    }
    for (i32 i = 0; i != limit; ++i) {
        if (indices[i] == 0xffffffffu) {
            continue;
        }
        PC_OCCLUDER_RECORD &record = occluders[indices[i]];
        if (record.depth > min_depth - 2.0) {
            return false;
        }
        if (min_x > record.max_x || min_y > record.max_y || max_x < record.min_x || max_y < record.min_y) {
            continue;
        }
        NUVEC4 cross;
        cross.Cross(record.transformed[2] - record.transformed[0], record.transformed[1] - record.transformed[0]);
        bool clockwise = cross.z > 0.0f;
        bool separated = false;
        for (i32 edge = 0; edge != 4; ++edge) {
            i32 start = edge;
            i32 end = (edge + 1) % 4;
            if (!clockwise) {
                start = 3 - edge;
                end = 3 - (edge + 1) % 4;
            }
            const NUVEC4 &first = record.transformed[start];
            const NUVEC4 &second = record.transformed[end];
            NUVEC4 normal(second.y - first.y, -(second.x - first.x), 0.0f, 0.0f);
            NuVecNorm(&normal.xyz, &normal.xyz);
            normal.z = normal.w = 0.0f;
            for (i32 corner = 0; corner != 8; ++corner) {
                NUVEC4 delta = corners[corner] - first;
                delta.z = 0.0f;
                f32 distance = normal.Dot(delta);
                if (distance < 0.01f) {
                    separated = true;
                    break;
                }
            }
            if (separated) {
                break;
            }
        }
        if (!separated) {
            return true;
        }
    }
    return false;
}

struct Unk029dde20V {
    f32 x, y, z;
    u32 colour;
    f32 u, v;
};

extern u8 g_unk029ddd03;
// GLOBAL: LEGOINDY 0x029dde20
extern struct Unk029dde20V **g_unk029dde20;
// GLOBAL: LEGOINDY 0x029dde24
extern i32 g_unk029dde24;
// GLOBAL: LEGOINDY 0x029dde2c
extern i32 g_unk029dde2c;
// GLOBAL: LEGOINDY 0x00b0b9f8
extern i32 g_unk00b0b9f8[];
// GLOBAL: LEGOINDY 0x029f3abc
extern struct numtl_s *g_unk029f3abc;
// GLOBAL: LEGOINDY 0x029f3ac0
extern struct numtl_s *g_unk029f3ac0;
// GLOBAL: LEGOINDY 0x029f3ac4
extern struct numtl_s *g_unk029f3ac4;
// GLOBAL: LEGOINDY 0x029f3ac8
extern struct numtl_s *g_unk029f3ac8;

void FUN_006c5bf0(i32 cs);

void FUN_006cc500(i32 a, i32 b, struct numtl_s *c);

void FUN_006cc6a0(i32 a, i32 b, struct numtl_s *c, i32 d);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

void NuPrimFlushCount2(void);

u32 NuRandInt(void);

// Not paired with a LIJ1 address: the functions here need it.
static void NuPrim2DAddCLR(u32 c) {
    if (g_unk029ddd03) {
        (*g_unk029dde20)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) + (c & 0xff000000) + (c & 0xff00);
    } else {
        (*g_unk029dde20)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) + ((c >> 17) & 0x7f) + (c & 0xff000000);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuPrim3DAddXYZInline(f32 x, f32 y, f32 z) {
    (*g_unk029dde20)->x = x;
    (*g_unk029dde20)->y = y;
    (*g_unk029dde20)->z = z;
    (*g_unk029dde20)++;
    g_unk029dde24++;
}

// FUNCTION: LEGOINDY 0x006dc390
void OccluderSet::RenderOccluders(bool depth_only) const {
    struct numtl_s *material;
    if (depth_only) {
        material = queries_prepared ? g_unk029f3ac0 : g_unk029f3abc;
    } else {
        material = queries_prepared ? g_unk029f3ac4 : g_unk029f3ac8;
    }
    u32 colour;
    if (queries_prepared) {
        g_unk029dde2c++;
        FUN_006c5bf0(1);
        FUN_006cc500(12, 5, material);
        for (u32 i = 0; i != count; ++i) {
            if (indices[i] == 0xffffffffu) {
                continue;
            }
            const PC_OCCLUDER_RECORD &record = occluders[indices[i]];
            if (record.min_depth < 0.0f || record.depth < 0.0f) {
                continue;
            }
            colour = NuRandInt() | 0xff000000u;
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y, record.transformed[0].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[1].x, record.transformed[1].y, record.transformed[1].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y, record.transformed[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y, record.transformed[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[3].x, record.transformed[3].y, record.transformed[3].z);
            NuPrim2DAddCLR(colour);
            NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y, record.transformed[0].z);
        }
        NuPrimFlushCount();
        g_unk029dde2c--;
        FUN_006c5bf0(g_unk00b0b9f8[g_unk029dde2c]);
    } else {
        FUN_006cc6a0(12, 5, material, 0);
        for (u32 i = 0; i != count; ++i) {
            const PC_OCCLUDER_RECORD &record = occluders[i];
            colour = NuRandInt() | 0xff000000u;
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y, record.vertices[0].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[1].x, record.vertices[1].y, record.vertices[1].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y, record.vertices[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y, record.vertices[2].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[3].x, record.vertices[3].y, record.vertices[3].z);
            NuPrim2DAddCLR(colour);
            NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y, record.vertices[0].z);
        }
        NuPrimFlushCount2();
    }
}

// FUNCTION: LEGOINDY 0x006dc740
void OccluderSet::ResetQueries() {
    queries_prepared = false;
}

// GLOBAL: LEGOINDY 0x009787b0
extern OcclusionManager g_OcclusionManager;

// FUNCTION: LEGOINDY 0x006dc750
extern "C" i32 NuOcclusionManagerIsInitialized(void) {
    return g_OcclusionManager.initialized != 0;
}

// FUNCTION: LEGOINDY 0x006dc760
extern "C" i32 NuOcclusionManagerIsEnabled(void) {
    // The int ternary narrowed to bool gives `mov eax, 1` / `test al, al`.
    return (bool)(g_OcclusionManager.initialized && g_OcclusionManager.enabled ? 1 : 0) != 0;
}

// FUNCTION: LEGOINDY 0x006dc790
extern "C" void NuOcclusionManagerSetEnabled(i32 value) {
    g_OcclusionManager.enabled = value != 0;
}

// FUNCTION: LEGOINDY 0x006dc9c0
static NUVEC4 *NuVec4Min(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
    struct {
        f32 x, y, z, w;
    } r;

    r.w = a->w < b->w ? a->w : b->w;
    r.z = a->z < b->z ? a->z : b->z;
    r.y = a->y < b->y ? a->y : b->y;
    r.x = a->x < b->x ? a->x : b->x;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
    out->w = r.w;
    return out;
}

// FUNCTION: LEGOINDY 0x006dca50
static NUVEC4 *NuVec4Max(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
    struct {
        f32 x, y, z, w;
    } r;

    r.w = a->w > b->w ? a->w : b->w;
    r.z = a->z > b->z ? a->z : b->z;
    r.y = a->y > b->y ? a->y : b->y;
    r.x = a->x > b->x ? a->x : b->x;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
    out->w = r.w;
    return out;
}

struct PcShadowLight006dcae0 {
    i32 parameter_4; // 0x000
    u8 unknown_004[0x120 - 4];
    NUMTX projection; // 0x120
};

// FUNCTION: LEGOINDY 0x006dcae0
extern "C" void NuDynamicLightSetDirectional(PcShadowLight006dcae0 *light, f32 left, f32 right, f32 bottom, f32 top, f32 near_plane,
                                             f32 far_plane) {
    light->parameter_4 = 0;
    NuMtxSetOrthoBlend(&light->projection, left, right, bottom, top, near_plane, far_plane);
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_NuVec4MinMax_Caller(NUVEC4 *o, NUVEC4 *a, NUVEC4 *b) {
    NuVec4Min(o, a, b);
    NuVec4Max(o + 1, a, b);
}
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f424c;
extern i32 g_unk029f4104;
extern NUMTL_PS **g_unk029f4108;
extern u8 *g_unk029ef2e8;
extern i32 g_unk029f2320;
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
// Not paired with a LIJ1 address: the functions here need it.
inline void OccluderSet::Init(u32 max_occluders, VARIPTR *buffer, VARIPTR buffer_end) {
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

// Not paired with a LIJ1 address: the functions here need it.
inline OcclusionManager::OcclusionManager() : initialized(false), enabled(true) {
    occluder_dot_threshold = 0.3f;
    building_set = 0;
    current_set = 0;
    occluder_screen_threshold = -1.0f;
}

struct ShadowSlotView {
    char pad0[6];
    char flag;
    char pad1[0x12e8 - 7];
    int value;
};

extern InstSurfSlots nuspecial_shadow_manager;
extern int g_ShadowDirty;
extern unsigned char g_dynamicLightsInit;
extern i32 g_unk00ae0668;
extern f32 g_unk00978cac;
extern f32 g_unk00978ca8;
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
// Not paired with a LIJ1 address: the functions here need it.
void FUN_00701180_6db8f0(Out0070d150 *out_, Src00737320 *light_, Item0070d150 *set_) {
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

struct NuDeferredFilterGen : NuPostFilterGen {
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void resetAll();
    virtual bool isEnabled();
};

// SYNTHETIC: LEGOINDY 0x006df8f0 NuDeferredFilterGen::`scalar deleting dtor'
// Constructing it emits the vtable, and with it the destructor above.
NuPostFilterGen *Unk_InlineUser_006df8f0() {
    return new NuDeferredFilterGen;
}
