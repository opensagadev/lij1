// nu2api/nu3d/pc/NuMovieGrab_PC.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustub.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include <stdio.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\pc\\NuMovieGrab_PC.cpp"

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
    i32 width;    // 0x00
    i32 height;   // 0x04
    i32 bpp;      // 0x08
    void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct nudisplaymode_s {
    i32 width;
    i32 height;
    i32 f8;
    i32 fc;
} NUDISPLAYMODE;

// GLOBAL: LEGOINDY 0x009cc2ec
extern NUDISPLAYMODE *g_unk009cc2ec; // display mode table
// GLOBAL: LEGOINDY 0x009cc2f0
extern i32 g_unk009cc2f0; // current display mode index

void NuEffectTexDestroy(void *shader);
// GLOBAL: LEGOINDY 0x029f25b8
extern void *g_nuInstSurfGeomUnk029f25b8;
// GLOBAL: LEGOINDY 0x029f25bc
extern void *g_nuInstSurfGeomUnk029f25bc;

// FUNCTION: LEGOINDY 0x006bf850
i32 NuInstSurfGeom::DestroyPS() {
    NuEffectTexDestroy(g_nuInstSurfGeomUnk029f25b8);
    NuEffectTexDestroy(g_nuInstSurfGeomUnk029f25bc);
    return 1;
}

// GLOBAL: LEGOINDY 0x029ddd01
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOINDY 0x029d2120
extern char *g_nuScreenDumpName;
// GLOBAL: LEGOINDY 0x029d2124
extern i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOINDY 0x029d2128
extern i32 g_nuScreenDumpUnk029d2128;
// GLOBAL: LEGOINDY 0x029d212c
extern i32 g_nuScreenDumpUnk029d212c;

void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);

void *NuFileOpen(char *name, i32 mode);

i32 PcGetValue009d5900();

i32 PcGetValue009d58fc();

void NuFileWrite(void *file, i32 a, i32 b);

void NuFileClose(void *file);

void NudxFw_ReleaseThumbnailScreenshotData();
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 PCDeviceHardwareVertexProcessingPC;

struct MovieGrabChunk {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 fc;
};

// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
    i32 count;
    i32 handles[4];
    MovieGrabChunk chunks[4];
};

// GLOBAL: LEGOINDY 0x029f2530
extern MovieGrabThreads g_movieGrabThreads;
extern i32(__stdcall *g_unk02a17924)(i32, i32, void *, void *, i32, i32);

i32 FUN_006bf870(i32 n, i32 *handles);

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjectsEx(unsigned long, void *const *, int, unsigned long, int);

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void *, unsigned long *);

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

// Waits for the worker threads and closes their handles; 0 on failure.
// FUNCTION: LEGOINDY 0x006bf870
i32 FUN_006bf870(i32 n, i32 *handles) {
    if (n > 1) {
        if (WaitForMultipleObjectsEx(n, (void *const *)handles, 1, 0xffffffff, 1)) {
            Unk_006babb0();
            return 0;
        }
        for (i32 i = 0; i < n; i++) {
            i32 code;
            if (GetExitCodeThread((void *)handles[i], (unsigned long *)&code) == 0x103 || !CloseHandle((void *)handles[i])) {
                Unk_006babb0();
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x006bf8f0
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz, u32(__stdcall *fn)(void *)) {
    i32 n = g_movieGrabThreads.count;
    i32 chunk = (end - start) / n;
    if (chunk < minsz) {
        chunk = minsz;
    }
    if (chunk > end - start) {
        chunk = end - start;
    }
    i32 count = 0;
    i32 pos = 0;
    for (i32 i = 0; i < g_movieGrabThreads.count; i++) {
        g_movieGrabThreads.chunks[i].fc = -1;
        g_movieGrabThreads.chunks[i].f4 = pos;
        pos = pos += chunk;

        if (pos > end) {
            g_movieGrabThreads.chunks[i].f0 = -1;
            g_movieGrabThreads.chunks[i].f4 = 0;
            g_movieGrabThreads.chunks[i].f8 = 0;
            break;
        }
        g_movieGrabThreads.chunks[i].f0 = i;
        g_movieGrabThreads.chunks[i].f8 = pos;
        count++;
    }
    g_movieGrabThreads.chunks[count - 1].f8 = end;
    for (i32 i = 1; i < count; i++) {
        g_movieGrabThreads.handles[i] = g_unk02a17924(0, 0, (void *)fn, &g_movieGrabThreads.chunks[i], 0, 0);
    }
    fn(&g_movieGrabThreads.chunks[0]);
    return FUN_006bf870(count - 1, &g_movieGrabThreads.handles[1]) != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006bf9d0
i32 PcGeometryBackendAvailable(void) {
    return PCDeviceHardwareVertexProcessingPC >= 4;
}

struct MovieVtx {
    f32 x, y, z, rhw;
    u32 color;
    f32 u, v;
};
struct MovieVB;

struct MovieVBVtbl {
    void *pad0[2];
    u32(__stdcall *Release)(MovieVB *);
    void *pad1[8];
    i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
    i32(__stdcall *Unlock)(MovieVB *);
};

struct MovieVB {
    MovieVBVtbl *vtbl;
};

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 pool, u32 fvf, void *out);

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, struct HANDLE *shared_handle);
struct Unk_VtObj;

i32 FUN_005295d0(Unk_VtObj *o);
struct Unk_VtObj2;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

struct GeomStripEntry { // size 0x78
    u8 pad0[0x18];
    i32 segments; // 0x18
    u8 pad1c[0x78 - 0x1c];
};

struct GeomStripDesc {
    i32 f0;
    i32 count; // 0x04
    i32 f8;
    GeomStripEntry *entries; // 0x0c
};

struct GeomStrip {
    GeomStripDesc *desc; // 0x00
    u8 pad4[0x18 - 4];
    void *instances; // 0x18
    void *vertices;  // 0x1c
    void *indices;   // 0x20
};

struct GeomStripVtx { // size 0x10
    f32 u, v;
    f32 pad8[2];
};

// Creates the instance, strip vertex and strip index buffers.
// FUNCTION: LEGOINDY 0x006bf9e0
i32 FUN_006bf9e0(GeomStrip *g, i32 count) {
    g->instances = 0;
    PCDeviceCreateVertexBuffer(count * 0x50, 0x208, 0, 0, &g->instances);
    i32 segments = g->desc ? g->desc->entries[g->desc->count - 1].segments : 5;
    i32 nverts = segments * 2 + 2;
    PCDeviceCreateVertexBuffer(nverts * 0x10, 0, 0, 0, &g->vertices);
    GeomStripVtx *verts = 0;
    FUN_005295a0(0, 0, (i32)&verts, 0, (Unk_VtObj2 *)g->vertices);
    for (i32 i = 0; i < nverts; i++) {
        verts[i].u = (f32)(i - 1) / (f32)(nverts - 3);
        if (verts[i].u < 0.0f) {
            verts[i].u = 0.0f;
        }
        if (verts[i].u > 1.0f) {
            verts[i].u = 1.0f;
        }
        verts[i].v = (i & 1) == 0 ? 0.5f : -0.5f;
    }
    FUN_005295d0((Unk_VtObj *)g->vertices);
    PCDeviceCreateIndexBuffer(nverts * 2, 0, 0x65, 0, &g->indices, 0);
    u16 *idx;
    MovieVB *ib = (MovieVB *)g->indices;
    ib->vtbl->Lock(ib, 0, 0, (void **)&idx, 0);
    for (i32 j = 0; j < nverts; j++) {
        idx[j] = (u16)j;
    }
    ((MovieVB *)g->indices)->vtbl->Unlock((MovieVB *)g->indices);
    return 1;
}

#include "lb1/nu2api/numath/nuvec4.h"

#include "lb1/nu2api/numath/numtx_api.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
#ifdef __cplusplus
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;
    f32 Dot(const VuVec &other) const;
#endif
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) VuVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
    NUVEC position;                 // 0x0
    f32 w;                          // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
    u32 output_index;          // 0x0
    f32 distance_squared;      // 0x4
    u32 unknown_08;            // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
    PC_GEOMETRY_CORNER corners[4];  // 0x00
    NUVEC basis_axis;               // 0x40
    f32 distance_squared;           // 0x4c
} PC_GEOMETRY_OUTPUT;

// Not paired with a LIJ1 address: the functions here need it.
static f32 Nu3dPcIncludesVuVecLengthSq(const VuVec &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static void fun_lb1x005f7500(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
}

// GLOBAL: LEGOINDY 0x02996870
extern "C" NUVEC4 PcGeometryDistanceOrigin;
struct Unk_VtObj;

i32 FUN_005295d0(Unk_VtObj *o);
struct Unk_VtObj2;

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// FUNCTION: LEGOINDY 0x006bfb80
i32 FUN_006bfb80(char *p, i32 arg) {
    FUN_005295a0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
    return 1;
}

// FUNCTION: LEGOINDY 0x006bfbb0
i32 FUN_006bfbb0(char *p) {
    FUN_005295d0(*(Unk_VtObj **)(p + 0x18));
    return 1;
}

struct RelObj {
    virtual void __stdcall v0();
    virtual void __stdcall v1();
    virtual void __stdcall Release();
};

struct RelHolder {
    char pad0[0x18];
    RelObj *a;
    RelObj *b;
    RelObj *c;
};

// FUNCTION: LEGOINDY 0x006bfbd0
i32 FUN_006bfbd0(RelHolder *h) {
    if (h->c) {
        h->c->Release();
    }
    if (h->b) {
        h->b->Release();
    }
    if (h->a) {
        h->a->Release();
    }
    return 1;
}

struct Unk006e94b0Arg {
    char pad0[4];
    u32 start;
    u32 end;
    u32 done;
};

// GLOBAL: LEGOINDY 0x029f3b28
extern char *g_nuInstSurfGeomUnk029f3b28;

struct Unk006bfc10Geom {
    char pad0[0x10];
    u32 *tris;
};

// GLOBAL: LEGOINDY 0x029f2584
extern Unk006bfc10Geom *g_unk029f2584;

// Accumulates per-vertex normal and tangent over a range of triangles
// (vertices are 0x40 bytes: normal at +0x10, tangent at +0x20, v at +0x34).
// FUNCTION: LEGOINDY 0x006bfc10
i32 __stdcall FUN_006bfc10(Unk006e94b0Arg *a) {
    f32 e1[3], e2[3], n1[3], n2[3], c[3], t[3];
    for (u32 i = a->start; i < a->end; i++) {
        struct Tri {
            u32 a, b, c;
        };

        Tri tri = ((Tri *)g_unk029f2584->tris)[i];
        char *v0 = g_nuInstSurfGeomUnk029f3b28 + tri.a * 0x40;
        char *v1 = g_nuInstSurfGeomUnk029f3b28 + tri.b * 0x40;
        char *v2 = g_nuInstSurfGeomUnk029f3b28 + tri.c * 0x40;
        NuVecSub((nuvec_s *)e1, (nuvec_s *)v1, (nuvec_s *)v0);
        f32 dv1 = *(f32 *)(v1 + 0x34) - *(f32 *)(v0 + 0x34);
        NuVecSub((nuvec_s *)e2, (nuvec_s *)v2, (nuvec_s *)v1);
        f32 dv2 = *(f32 *)(v2 + 0x34) - *(f32 *)(v1 + 0x34);
        NuVecNorm((nuvec_s *)n1, (nuvec_s *)e1);
        NuVecNorm((nuvec_s *)n2, (nuvec_s *)e2);
        NuVecCross((nuvec_s *)c, (nuvec_s *)n2, (nuvec_s *)n1);
        NuVecNorm((nuvec_s *)c, (nuvec_s *)c);
        t[0] = e1[0] * dv2 - e2[0] * dv1;
        t[1] = e1[1] * dv2 - e2[1] * dv1;
        t[2] = e1[2] * dv2 - e2[2] * dv1;
        NuVecNorm((nuvec_s *)t, (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v0 + 0x10), (nuvec_s *)(v0 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v1 + 0x10), (nuvec_s *)(v1 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v2 + 0x10), (nuvec_s *)(v2 + 0x10), (nuvec_s *)c);
        NuVecAdd((nuvec_s *)(v0 + 0x20), (nuvec_s *)(v0 + 0x20), (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v1 + 0x20), (nuvec_s *)(v1 + 0x20), (nuvec_s *)t);
        NuVecAdd((nuvec_s *)(v2 + 0x20), (nuvec_s *)(v2 + 0x20), (nuvec_s *)t);
    }
    a->done = 1;
    return 1;
}

// FUNCTION: LEGOINDY 0x006bfde0
i32 __stdcall FUN_006bfde0(Unk006e94b0Arg *a) {
    f32 t1[3];
    for (u32 i = a->start; i < a->end; i++) {
        char *p = g_nuInstSurfGeomUnk029f3b28 + i * 0x40;
        NuVecNorm((nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x10));
        NuVecNorm((nuvec_s *)(p + 0x20), (nuvec_s *)(p + 0x20));
        NuVecCross((nuvec_s *)t1, (nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x20));
        NuVecCross((nuvec_s *)(p + 0x20), (nuvec_s *)t1, (nuvec_s *)(p + 0x10));
    }
    a->done = 1;
    return 1;
}

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {         // size 0x70
    PC_GEOMETRY_CORNER corners[4]; // 0x00
    NUVEC basis_weights;           // 0x40
    u32 pad4c;
    f32 output_w[4];     // 0x50
    i32 skin_indices[3]; // 0x60
    u8 skin_weights[4];  // 0x6c
};

struct PC_GEOMETRY_GROUP { // size 0xc
    u32 element_count;     // 0x0
    u32 first_element;     // 0x4
    u32 transform_index;   // 0x8
};

struct PC_DYNAMIC_GEOMETRY {
    u32 pad0[2];
    u32 matrix_count; // 0x08
    u32 padc[2];
    NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
    char pad0[8];
    i32 f8;
    PC_GEOMETRY_INPUT *elements; // 0x0c
    PC_GEOMETRY_GROUP *groups;   // 0x10
};

struct Unk006c05c0Item {
    i32 v;
    i32 pad[3];
};

// GLOBAL: LEGOINDY 0x029f2594
extern PC_DYNAMIC_GEOMETRY *g_unk029f2594;
// GLOBAL: LEGOINDY 0x029f2598
extern Unk006e9c90Arg *g_unk029f2598;
// GLOBAL: LEGOINDY 0x029f259c
extern i32 g_unk029f259c;
// GLOBAL: LEGOINDY 0x029f2550
extern Unk006c05c0Item g_unk029f2550[];
// GLOBAL: LEGOINDY 0x029f3b34
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3b34;

void NuMovieGrabRunThreads(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));

// Not paired with a LIJ1 address: the functions here need it.
static void fun_lb1x005f74e0(NUVEC &result, const NUVEC &a, const NUVEC &b) {
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
    f32 s = (f32)scale;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
}

// Thread job: places the surface quads of groups start..end on their triangle
// (weighted sum of its three vertex matrices), skinning the corners first.
// FUNCTION: LEGOINDY 0x006bfe80
i32 __stdcall FUN_006bfe80(void *arg) {
    Unk006e94b0Arg *a = (Unk006e94b0Arg *)arg;
    u32 done = 0;
    for (u32 i = a->start; i < a->end; ++i) {
        PC_GEOMETRY_GROUP *group = &g_unk029f2598->groups[i];
        NUMTX *matrices = (NUMTX *)g_nuInstSurfGeomUnk029f3b28;
        u32 *tri = &g_unk029f2584->tris[group->transform_index * 3];
        NUMTX *m[3] = {&matrices[tri[0]], &matrices[tri[1]], &matrices[tri[2]]};
        for (u32 element = 0; element < group->element_count; ++element) {
            PC_GEOMETRY_INPUT *input = &g_unk029f2598->elements[group->first_element + element];
            PC_GEOMETRY_OUTPUT *output = &g_nuInstSurfGeomUnk029f3b34[g_unk029f259c + group->first_element + element];
            PC_GEOMETRY_BASIS_VECTOR p00;
            PC_GEOMETRY_BASIS_VECTOR p01;
            PC_GEOMETRY_BASIS_VECTOR p02;
            PC_GEOMETRY_BASIS_VECTOR partial0;
            PC_GEOMETRY_BASIS_VECTOR row0;
            f32 weight_y = input->basis_weights.y;
            // Exact, but this spelling is a guess: both stores are overwritten before
            // they are read and leave no code. They give p00.y a lower symbol number
            // than p01.y and shift the later ones, which orders the operands below.
            p00.y = 0.0f;
            partial0 = p00;
            PcVecScale(p02.xyz, *(NUVEC *)&m[2]->m00, input->basis_weights.z);
            PcVecScale(p01.xyz, *(NUVEC *)&m[1]->m00, weight_y);
            PcVecScale(p00.xyz, *(NUVEC *)&m[0]->m00, input->basis_weights.x);
            fun_lb1x005f74e0(partial0.xyz, p00.xyz, p01.xyz);
            fun_lb1x005f74e0(row0.xyz, partial0.xyz, p02.xyz);
            PC_GEOMETRY_BASIS_VECTOR p10;
            PC_GEOMETRY_BASIS_VECTOR p11;
            PC_GEOMETRY_BASIS_VECTOR p12;
            PC_GEOMETRY_BASIS_VECTOR partial1;
            PC_GEOMETRY_BASIS_VECTOR row1;
            PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
            PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
            PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
            fun_lb1x005f74e0(partial1.xyz, p10.xyz, p11.xyz);
            fun_lb1x005f74e0(row1.xyz, partial1.xyz, p12.xyz);
            PC_GEOMETRY_BASIS_VECTOR p20;
            PC_GEOMETRY_BASIS_VECTOR p21;
            PC_GEOMETRY_BASIS_VECTOR p22;
            PC_GEOMETRY_BASIS_VECTOR partial2;
            PC_GEOMETRY_BASIS_VECTOR row2;
            PcVecScale(p22.xyz, *(NUVEC *)&m[2]->m20, input->basis_weights.z);
            f32 weight = input->basis_weights.y;
            p21.x = m[1]->m20 * weight;
            p21.y = m[1]->m21 * weight;
            p21.z = m[1]->m22 * weight;
            PcVecScale(p20.xyz, *(NUVEC *)&m[0]->m20, input->basis_weights.x);
            fun_lb1x005f74e0(partial2.xyz, p20.xyz, p21.xyz);
            fun_lb1x005f74e0(row2.xyz, partial2.xyz, p22.xyz);
            row2.x = -row2.x;
            row2.y = -row2.y;
            row2.z = -row2.z;
            PC_GEOMETRY_BASIS_VECTOR cross;
            NuVecCross(&cross.xyz, &row1.xyz, &row2.xyz);
            PC_GEOMETRY_CORNER *corners = output->corners;
            if (input->skin_indices[0] >= 0 && g_unk029f2594->matrix_count > 1) {
                corners[0] = input->corners[0];
                for (i32 corner = 1; corner < 4; ++corner) {
                    NUVEC delta;
                    NuVecSub(&delta, &input->corners[corner].position, &input->corners[corner - 1].position);
                    corners[corner] = corners[corner - 1];
                    for (i32 j = 0; j < 3; ++j) {
                        i32 index = input->skin_indices[j];
                        if (index >= 0 && index < (i32)g_unk029f2594->matrix_count) {
                            NUVEC transformed;
                            f32 weight = (f64)input->skin_weights[j] * (1.0f / 255.0f);
                            NuVecMtxTransform(&transformed, &delta, &g_unk029f2594->matrices[index * 3 + corner - 1]);
                            NuVecScale(&transformed, &transformed, weight);
                            NuVecAdd(&corners[corner].position, &corners[corner].position, &transformed);
                        }
                    }
                }
            } else {
                for (i32 corner = 0; corner < 4; ++corner) {
                    corners[corner] = input->corners[corner];
                }
            }
            NUMTX matrix;
            matrix.m00 = row2.x;
            matrix.m01 = row2.y;
            matrix.m02 = row2.z;
            matrix.m03 = 0;
            matrix.m10 = cross.x;
            matrix.m11 = cross.y;
            matrix.m12 = cross.z;
            matrix.m13 = 0;
            matrix.m20 = row1.x;
            matrix.m21 = row1.y;
            matrix.m22 = row1.z;
            matrix.m23 = 0;
            matrix.m30 = row0.x;
            matrix.m31 = row0.y;
            matrix.m32 = row0.z;
            matrix.m33 = 1;
            for (i32 corner = 0; corner < 4; ++corner) {
                NuVecMtxTransform(&corners[corner].position, &corners[corner].position, &matrix);
            }
            output->basis_axis.x = row1.x;
            output->basis_axis.y = row1.y;
            output->basis_axis.z = row1.z;
            output->distance_squared = 0;
            for (i32 corner = 0; corner < 4; ++corner) {
                corners[corner].w = input->output_w[corner];
            }
            ++done;
        }
    }
    a->done = done;
    return 1;
}

// FUNCTION: LEGOINDY 0x006c05c0
u8 FUN_006c05c0(i32 a, Unk006e9c90Arg *b, i32 *c) {
    g_unk029f2594 = (PC_DYNAMIC_GEOMETRY *)a;
    g_unk029f2598 = b;
    g_unk029f259c = *c;
    NuMovieGrabRunThreads(0, b->f8, 0x64, FUN_006bfe80);
    for (i32 i = 0; i < g_unk029f2530; i++) {
        if (g_unk029f2550[i].v > 0) {
            *c += g_unk029f2550[i].v;
        }
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c0620
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output, PC_GEOMETRY_SORT_ITEM *items, i32 count) {
    PC_GEOMETRY_BASIS_VECTOR origin;
    origin.x = PcGeometryDistanceOrigin.x;
    origin.y = PcGeometryDistanceOrigin.y;
    origin.z = PcGeometryDistanceOrigin.z;
    for (i32 i = 0; i < count; ++i) {
        PC_GEOMETRY_BASIS_VECTOR delta;
        NUVEC *position = &output[i].corners[2].position;
        NUVEC difference;
        fun_lb1x005f7500(difference, origin.xyz, *position);
        delta.xyz = difference;
        output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
    }
    for (i32 i = 0; i < count; ++i) {
        items[i].distance_squared = output[items[i].output_index].distance_squared;
    }
    return 1;
}

struct MovieGrabSrc {
    char pad0[0xc];
    i32 *indices;
};

struct MovieSortElem {
    int a;
    float key;
    int c;
};

// FUNCTION: LEGOINDY 0x006c0880
int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
    MovieSortElem pivot;
    MovieSortElem swap;
    int first = left;
    int last = right;
    int middle = first + (last - first) / 2;
    swap = items[left];
    items[left] = items[middle];
    items[middle] = swap;
    pivot = items[left];
    while (left < right) {
        while (items[right].key < pivot.key && left < right) {
            right--;
        }
        if (left != right) {
            swap = items[left];
            items[left] = items[right];
            items[right] = swap;
            left++;
        }
        while (items[left].key > pivot.key && left < right) {
            left++;
        }
        if (left != right) {
            swap = items[right];
            items[right] = items[left];
            items[left] = swap;
            right--;
        }
        items[left] = pivot;
    }
    middle = left;
    left = first;
    right = last;
    if (left < middle) {
        MovieQuickSort(items, output, left, middle - 1);
    }
    if (right > middle) {
        MovieQuickSort(items, output, middle + 1, right);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x006c0a50
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        dest[i] = g_nuInstSurfGeomUnk029f3b34[src->indices[i * 3]];
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x006c0aa0
void NuScreenDumpRequest_006c0aa0(char *name, i32 index, i32 a, i32 b) {
    g_nuScreenDumpName = name;
    g_nuScreenDumpPending = 1;
    g_nuScreenDumpIndex = index;
    g_nuScreenDumpUnk029d2128 = a;
    g_nuScreenDumpUnk029d212c = b;
}

// FUNCTION: LEGOINDY 0x006c0ad0
extern "C" void NuScreenDump(void) {
    char name[0x100];
    if (g_nuScreenDumpPending) {
        sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
        NudxFw_GrabThumbnailScreenshotAsBMP(g_nuScreenDumpUnk029d2128, g_nuScreenDumpUnk029d212c);
        void *file = NuFileOpen(name, 1);
        if (file != NULL) {
            NuFileWrite(file, PcGetValue009d58fc(), PcGetValue009d5900());
            NuFileClose(file);
        }
        NudxFw_ReleaseThumbnailScreenshotData();
        g_nuScreenDumpPending = 0;
    }
}

// FUNCTION: LEGOINDY 0x006c0b70
i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
    NUDISPLAYMODE mode = g_unk009cc2ec[g_unk009cc2f0];
    info->width = mode.width;
    info->height = mode.height;
    info->buffer = NuMemAllocFn(info->bpp * mode.height * mode.width + 0x3c, ORIGINAL_FILE, 0x2e);
    return info->buffer != 0;
}

// FUNCTION: LEGOINDY 0x006c0bd0
void NuMovieGrabDetachFrameBuffer(NUMOVIEGRABINFO *info) {
    if (info->buffer != 0) {
        NuMemFreeFn(info->buffer, ORIGINAL_FILE, 0x3f);
        info->buffer = 0;
    }
}

// GLOBAL: LEGOINDY 0x009cbcd0
extern CD3DCoreGrab g_d3dCoreGrab;

// Grabs the back buffer as a .bmp image and copies its pixels out.
// FUNCTION: LEGOINDY 0x006c0c00
i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
    if (info->buffer == 0) {
        return 0;
    }
    i32 width = info->width;
    i32 height = info->height;
    u8 *bitmap = 0;
    i32 size = g_d3dCoreGrab.SaveBackBufferAsBMPInMemory(width, height, &bitmap);
    if (size == *(i32 *)(bitmap + 2)) {
        u8 *pixels = bitmap + 0x36;
        if (info->bpp == 4) {
            memcpy(info->buffer, pixels, width * height * 4);
        } else if (info->bpp == 3) {
            for (i32 y = 0; y < info->height; y++) {
                for (i32 x = 0; x < info->width; x++) {
                    ((u8 *)info->buffer)[(info->width * y + x) * 3] = pixels[(info->width * y + x) * 4];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] = pixels[(info->width * y + x) * 4 + 1];
                    ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] = pixels[(info->width * y + x) * 4 + 2];
                }
            }
        }
        NuMemFreeFn(bitmap, ORIGINAL_FILE, 0x87);
        return 1;
    }
    NuMemFreeFn(bitmap, ORIGINAL_FILE, 0x8c);
    return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
// (there the colour follows in the same struct; here it is its own variable)
union PC_HG_SHADOW_STATE { // size 0xc

    struct {        // size 0xc
        i32 state0; // 0x0
        i32 state1; // 0x4
        i32 state2; // 0x8
    };

    NUVEC direction;
};

// GLOBAL: LEGOINDY 0x029f4284
extern f32 PCShadowFarValue;
// GLOBAL: LEGOINDY 0x029f4280
extern f32 PCShadowNearValue;
// GLOBAL: LEGOINDY 0x029ddd20
extern union PC_HG_SHADOW_STATE PCShadowState;
// GLOBAL: LEGOINDY 0x02996860
extern u32 g_rndr_2996860;

// FUNCTION: LEGOINDY 0x006c0d00
void Unk_006c0d00(void) {
}

struct Unk006c0e40Surface {
    char pad0[4];
    u16 width;
    u16 height;
};

// GLOBAL: LEGOINDY 0x029ddd10
extern i32 g_unk_029ddd10;
// GLOBAL: LEGOINDY 0x029ddd14
extern Unk006c0e40Surface *g_unk_029ddd14;
// GLOBAL: LEGOINDY 0x009cbe10
extern i32 g_unk_009cbe10;
// GLOBAL: LEGOINDY 0x009cbe14
extern i32 g_unk_009cbe14;

struct Unklb1x006ea3e0Surface {
    char pad0[0x34];
    i32 f34;
};

extern i32 g_unk_lb1x029dcc2c;
extern i32 g_unk_00ae05dc;

struct Unklb1x006ea520Obj {
    char pad0[0x30];
    i32 f30;
};

extern i32 g_unk_00973654;
extern Unklb1x006ea520Obj *g_unk029ddcf8;

struct Unklb1x006ea4b0Grab {
    void FUN_00525400(Unklb1x006ea520Obj *obj);
    void FUN_005254e0(Unklb1x006ea520Obj *obj);
};

void Unk_006babb0(...);

// FUNCTION: LEGOINDY 0x006c0e20
void FUN_006c0e20(char flag) {
    g_d3dCoreGrab.FUN_00523ee0(flag, flag, 0);
}

// FUNCTION: LEGOINDY 0x006c0e40
void Unk_006c0e40(i32 *width, i32 *height) {
    if (g_unk_029ddd10 > 0) {
        if (g_unk_029ddd10 > 3) {
            if (g_unk_029ddd10 == 4) {
                *width = g_unk_029ddd14->width;
                *height = g_unk_029ddd14->height;
                return;
            }
        } else {
            *width = g_unk_009cbe10;
            *height = g_unk_009cbe14;
            return;
        }
    }
    Unk_006babb0();
    *height = 0;
    *width = 0;
}

struct PcEffSurfReset {
    void Reset();
};

// GLOBAL: LEGOINDY 0x029deeb8
extern PcEffSurfReset g_unk_029deeb8;
// GLOBAL: LEGOINDY 0x029dee7c
extern PcEffSurfReset g_unk_029dee7c;

// FUNCTION: LEGOINDY 0x006c0eb0
void FUN_006c0eb0(void) {
    g_unk_029deeb8.Reset();
    g_unk_029dee7c.Reset();
}

// FUNCTION: LEGOINDY 0x006c0ed0
void Unk_006c0ed0(void) {
}

// FUNCTION: LEGOINDY 0x006c0ee0
void FUN_006c0ee0(void) {
    g_d3dCoreGrab.FUN_005235b0();
}

// FUNCTION: LEGOINDY 0x006c0ef0
void Unk_006c0ef0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c0f00
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance, f32 far_distance) {
    PCShadowState.direction = *direction;
    PCShadowNearValue = near_distance;
    PCShadowFarValue = far_distance;
    g_rndr_2996860 = ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
    NUMTX matrix;            // 0x00
    void *ellipse;           // 0x40
    void *cylinder;          // 0x44
    void *third_shape;       // 0x48
    i32 state0;              // 0x4c
    i32 state1;              // 0x50
    i32 state2;              // 0x54
    i32 state_byte;          // 0x58
    f32 near_value;          // 0x5c
    f32 far_value;           // 0x60
    u8 ellipse_count;        // 0x64
    u8 cylinder_count;       // 0x65
    u8 third_count;          // 0x66
    u8 sequence;             // 0x67
};

// GLOBAL: LEGOINDY 0x029f427c
extern i32 PCShadowPacketSequence;
// GLOBAL: LEGOINDY 0x029e7438
extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];
// GLOBAL: LEGOINDY 0x029f4288
extern i32 PCShadowPacketCount;
// GLOBAL: LEGOINDY 0x029ddd3c
extern i32 g_unk029ddd3c;

extern "C" void PCDeviceReleaseTexture(void **texture);
// GLOBAL: LEGOINDY 0x029ddd30
extern void *g_unk029ddd30;

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, void *data, u32 stride);
// GLOBAL: LEGOINDY 0x029f428c
extern i32 g_unk029f428c;
// GLOBAL: LEGOINDY 0x029f4290
extern char *g_unk029f4290;
// GLOBAL: LEGOINDY 0x029f4294
extern u32 g_unk029f4294;
// GLOBAL: LEGOINDY 0x029e4d34
extern u32 *g_unk029e4d34;
// GLOBAL: LEGOINDY 0x029ef2f4
extern i32 *g_unk029ef2f4;

extern "C" void PCDeviceSetVertexShader(struct IDirect3DVertexShader9 *shader);

extern "C" void PCDeviceSetPixelShader(struct IDirect3DPixelShader9 *shader);

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);

extern "C" void PCDeviceSetVertexDeclaration(void *decl);

extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);

extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
// GLOBAL: LEGOINDY 0x009cc3b4
extern void *g_unk009cc3b4;
// GLOBAL: LEGOINDY 0x029ddd1c
extern void *g_unk029ddd1c;
// GLOBAL: LEGOINDY 0x029ddd1c
extern MovieVB *g_unk029ddd1c_vb;
// GLOBAL: LEGOINDY 0x009cbe10
extern u32 g_unk009cbe10;
// GLOBAL: LEGOINDY 0x009cbe14
extern u32 g_unk009cbe14;

// FUNCTION: LEGOINDY 0x006c0f50
void MovieGrab_CreateQuadVB() {
    MovieVtx *v;
    if (g_unk029ddd1c_vb) {
        g_unk029ddd1c_vb->vtbl->Release(g_unk029ddd1c_vb);
        g_unk029ddd1c_vb = 0;
    }
    PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, &g_unk029ddd1c_vb);
    if (g_unk029ddd1c_vb->vtbl->Lock(g_unk029ddd1c_vb, 0, 0, (void **)&v, 0) >= 0) {
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = 0.5f;
        v[0].rhw = 1.0f;
        v[0].color = 0x80000000;
        v[1].x = (f32)g_unk009cbe10;
        v[1].y = 0.0f;
        v[1].z = 0.5f;
        v[1].rhw = 1.0f;
        v[1].color = 0x80000000;
        v[2].x = (f32)g_unk009cbe10;
        v[2].y = (f32)g_unk009cbe14;
        v[2].z = 0.5f;
        v[2].rhw = 1.0f;
        v[2].color = 0x80000000;
        v[3].x = 0.0f;
        v[3].y = (f32)g_unk009cbe14;
        v[3].z = 0.5f;
        v[3].rhw = 1.0f;
        v[3].color = 0x80000000;
        g_unk029ddd1c_vb->vtbl->Unlock(g_unk029ddd1c_vb);
    }
}

// FUNCTION: LEGOINDY 0x006c10a0
void MovieGrab_SetupQuadState() {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x89, 0);
    PCDeviceSetRenderState(0x1d, 0);
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTextureStageState(0, 1, 2);
    PCDeviceSetTextureStageState(0, 2, 0);
    PCDeviceSetTextureStageState(0, 4, 2);
    PCDeviceSetTextureStageState(0, 5, 0);
    PCDeviceSetTextureStageState(1, 1, 1);
    PCDeviceSetTextureStageState(1, 4, 1);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 2);
    PCDeviceSetRenderState(0x35, 2);
    PCDeviceSetRenderState(0x36, 2);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 8);
    PCDeviceSetRenderState(0x14, 7);
    PCDeviceSetVertexDeclaration(g_unk009cc3b4);
    PCDeviceSetStreamSource(0, g_unk029ddd1c, 0, 0x1c);
    PCDeviceDrawPrimitive(6, 0, 2);
}

// FUNCTION: LEGOINDY 0x006c11f0
void FUN_006c11f0() {
    PCDeviceDrawPrimitiveUPPc(4, g_unk029f428c / 3, g_unk029f4290, 0xc);
    for (u32 i = 0; i < g_unk029f4294; i++) {
        PCDeviceDrawPrimitiveUPPc(6, g_unk029ef2f4[i] - 2, g_unk029f4290 + g_unk029e4d34[i] * 12, 0x48);
    }
}

// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;

extern "C" void PCDeviceSetWorldIdentity(void);
// GLOBAL: LEGOINDY 0x00920810
extern u8 g_unk00920810;
// GLOBAL: LEGOINDY 0x029f4288
extern i32 g_unk029f4288;
// GLOBAL: LEGOINDY 0x029ddd2c
extern void *g_unk029ddd2c;

void FUN_006fd910(i32 a, i32 b);

// FUNCTION: LEGOINDY 0x006c1270
void FUN_006c1270() {
    if (!g_unk00920810 || g_shadowMethod != 1 || !g_unk029f4288) {
        g_unk029f4288 = 0;
        g_unk029f428c = 0;
        g_unk029f4294 = 0;
        return;
    }
    FUN_006fd910(0x80, 0);
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    PCDeviceSetTexture(0, 0);
    PCDeviceSetWorldIdentity();
    PCDeviceSetVertexDeclaration(g_unk029ddd2c);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0x13, 1);
    PCDeviceSetRenderState(0x14, 2);
    g_d3dCoreGrab.FUN_00523ee0(1, 1, 0);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, 0xff);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0x36, 4);
    FUN_006c11f0();
    PCDeviceSetRenderState(0x16, 3);
    PCDeviceSetRenderState(0x36, 5);
    FUN_006c11f0();
    PCDeviceSetRenderState(0x1b, 0);
    g_d3dCoreGrab.FUN_00523ee0(0, 0, 0);
    MovieGrab_SetupQuadState();
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0x16, 3);
    g_unk029f4294 = 0;
    g_unk029f428c = 0;
    g_unk029f4288 = 0;
}

// FUNCTION: LEGOINDY 0x006c1410
void FUN_006c1410() {
    PCDeviceReleaseTexture(&g_unk029ddd30);
}

void MovieGrab_CreateQuadVB(void);

// FUNCTION: LEGOINDY 0x006c1450
void FUN_006c1450(i32 v) {
    g_unk029ddd3c = v;
}

// FUNCTION: LEGOINDY 0x006c1460
void Unk_006c1460(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006c1470
void Unk_006c1470(void) {
    Unk_006babb0();
}

// FUNCTION: LEGOINDY 0x006c1480
void Unk_006c1480(void) {
    Unk_006babb0();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c1490
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse, i32 ellipse_count, void *cylinder, i32 cylinder_count, void *third,
                                   i32 third_count) {
    if (PCShadowPacketCount >= 280) {
        return;
    }
    PCShadowPackets[PCShadowPacketCount].near_value = PCShadowNearValue;
    PCShadowPackets[PCShadowPacketCount].far_value = PCShadowFarValue;
    PCShadowPackets[PCShadowPacketCount].state0 = PCShadowState.state0;
    PCShadowPackets[PCShadowPacketCount].state1 = PCShadowState.state1;
    PCShadowPackets[PCShadowPacketCount].state2 = PCShadowState.state2;
    PCShadowPackets[PCShadowPacketCount].state_byte = ((i8 *)&g_rndr_2996860)[3];
    PCShadowPackets[PCShadowPacketCount].matrix = *matrix;
    PCShadowPackets[PCShadowPacketCount].ellipse = ellipse;
    PCShadowPackets[PCShadowPacketCount].ellipse_count = (u8)ellipse_count;
    PCShadowPackets[PCShadowPacketCount].cylinder = cylinder;
    PCShadowPackets[PCShadowPacketCount].cylinder_count = (u8)cylinder_count;
    PCShadowPackets[PCShadowPacketCount].third_shape = third;
    PCShadowPackets[PCShadowPacketCount].third_count = (u8)third_count;
    PCShadowPackets[PCShadowPacketCount].sequence = (u8)PCShadowPacketSequence;
    ++PCShadowPacketCount;
    ++PCShadowPacketSequence;
}

// GLOBAL: LEGOINDY 0x00b1065c
extern i32 PCRndrGlobalId;
// GLOBAL: LEGOINDY 0x00b10660
extern u16 PCRndrAmbientId;
// GLOBAL: LEGOINDY 0x00b10674
extern i32 PCRndrAmbientFlag;
// GLOBAL: LEGOINDY 0x00b10678
extern f32 PCRndrAmbientR;
// GLOBAL: LEGOINDY 0x00b1067c
extern f32 PCRndrAmbientG;
// GLOBAL: LEGOINDY 0x00b10680
extern f32 PCRndrAmbientB;

struct Unk6c17e0 {
    i32 f0;
    i32 f4;
    char pad8[2];
    i16 fa;
    i32 fc;
    i16 f10;
    char pad12[6];
    i16 f18;
    i16 f1a;
    char pad1c[4];
    i16 f20;
};

struct Unk6c1560Group {
    void *ellipse;
    void *cylinder;
    void *third;
    u8 ellipse_count;
    u8 cylinder_count;
    u8 third_count;
    u8 joint;
};

struct Unk6c1560Obj {
    char pad0[0x19c];
    Unk6c1560Group *groups;
    u8 disabled;
};

// GLOBAL: LEGOINDY 0x00920810
extern u8 g_shadowsEnabled;
// GLOBAL: LEGOINDY 0x00920808
extern i32 g_shadowMethod;
// GLOBAL: LEGOINDY 0x009786f8
extern i32 g_unk009786f8;

// FUNCTION: LEGOINDY 0x006c1560
void FUN_006c1560(Unk6c1560Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
    if (g_shadowsEnabled != 0 && g_shadowMethod == 1) {
        Unk6c1560Group *g = obj->groups;
        if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
            do {
                if (PCShadowPacketCount < 0x118 && g_unk009786f8 != 0) {
                    NUMTX tmp;
                    if (remap != NULL) {
                        NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
                    } else {
                        NuMtxMulVU0(&tmp, &base[g->joint], parent);
                    }
                    PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count, g->cylinder, g->cylinder_count, g->third,
                                                  g->third_count);
                    g_unk029f27b4 = 1;
                }
                g++;
            } while (g->joint != 0xff);
        }
    }
}

// GLOBAL: LEGOINDY 0x029f4128
extern u8 g_unk029f4128[];

// FUNCTION: LEGOINDY 0x006c1650
u8 *Unk_006c1650(void) {
    return g_unk029f4128;
}

// GLOBAL: LEGOINDY 0x029f2300
extern i32 g_unk029f2300;
// GLOBAL: LEGOINDY 0x029ddbe0
extern i32 g_unk029ddbe0;
// GLOBAL: LEGOINDY 0x029f3978
extern u32 **g_unk029f3978;
// GLOBAL: LEGOINDY 0x00b05f3c
extern char g_unk00b05f3c[];

void Unk_006babc0(void);

// FUNCTION: LEGOINDY 0x006c1660
void Unk_006c1660(void) {
    g_unk029f3978 = (u32 **)g_unk00b05f3c;
    g_unk029f2300 = g_unk029ddbe0;
}

// FUNCTION: LEGOINDY 0x006c1680
u32 **Unk_006c1680(void) {
    *g_unk029f3978 = (u32 *)(((u32)*g_unk029f3978 + 15) & ~15);
    return g_unk029f3978;
}

// FUNCTION: LEGOINDY 0x006c16a0
i32 Unk_006c16a0(void) {
    return g_unk029f2300;
}

// FUNCTION: LEGOINDY 0x006c16b0
void NuDisplayListCheckStreamOverflow(void) {
    if ((u32)*g_unk029f3978 > (u32)g_unk029f2300) {
        Unk_006babc0();
    }
}

struct Unk006c16d0Obj {
    i32 f0;
    i32 f4;
};

// FUNCTION: LEGOINDY 0x006c16d0
static __declspec(noinline) void Unk_006c16d0(Unk006c16d0Obj *o, i32 v) {
    o->f4 = v;
}

// Keeps Unk_006c16d0 alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c16d0(Unk006c16d0Obj *o, i32 v) {
    Unk_006c16d0(o, v);
}

struct Unk006c16e0Obj {
    u8 f0;
    u8 f1;
};

// FUNCTION: LEGOINDY 0x006c16e0
static __declspec(noinline) void Unk_006c16e0(Unk006c16e0Obj *o) {
    o->f1 = 3;
}

// Keeps Unk_006c16e0 alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c16e0(Unk006c16e0Obj *o) {
    Unk_006c16e0(o);
}

// FUNCTION: LEGOINDY 0x006c16f0
static __declspec(noinline) void Unk_006c16f0(Unk006c16e0Obj *o) {
    o->f1 = 0;
}

// Keeps Unk_006c16f0 alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c16f0(Unk006c16e0Obj *o) {
    Unk_006c16f0(o);
}

// FUNCTION: LEGOINDY 0x006c1700
static __declspec(noinline) void Unk_006c1700(Unk006c16e0Obj *o) {
    o->f1 = 1;
}

// Keeps Unk_006c1700 alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c1700(Unk006c16e0Obj *o) {
    Unk_006c1700(o);
}

// FUNCTION: LEGOINDY 0x006c1710
static __declspec(noinline) void Unk_006c1710(Unk006c16e0Obj *o) {
    o->f1 = 4;
}

// Keeps Unk_006c1710 alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c1710(Unk006c16e0Obj *o) {
    Unk_006c1710(o);
}

struct PcDlItem { // size 0x10
    u8 type;      // 0x0
    u8 id;        // 0x1
    u8 pad2[2];
    void *next; // 0x4
    u32 data[2];
};

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
    switch (op) {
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

// FUNCTION: LEGOINDY 0x006c1720
static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
    PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c1720(PcDlItem *item, u8 *op) {
    PcItemSetOp(item, op[0]);
    PcItemSetOp(item + 1, op[1]);
}

// FUNCTION: LEGOINDY 0x006c1790
static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op, void *next) {
    item->type = type;
    item->next = next;
    PcItemSetOpCases(item, op);
}

struct PcDlStream {
    u8 pad0[0x24];
    PcDlItem *cursor; // 0x24
};

// FUNCTION: LEGOINDY 0x006c1760
static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type, void *next) {
    s->cursor->type = type;
    s->cursor->id = 3;
    s->cursor->next = next;
    s->cursor++;
    return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c1760(PcDlStream *s, u8 *type, void **next) {
    PcStreamAdd(s, type[0], next[0]);
    PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006c1790(PcDlItem *item, u8 *op, void **next) {
    PcItemInit(item, op[0], op[1], next[0]);
    PcItemInit(item + 1, op[2], op[3], next[1]);
}

// FUNCTION: LEGOINDY 0x006c17e0
void FUN_006c17e0(Unk6c17e0 *o) {
    o->f0 = 0;
    o->f4 = -1;
    o->fc = -1;
    o->f10 = -1;
    o->f18 = -1;
    o->f1a = -1;
    o->fa = -1;
    o->f20 = -1;
}

// write it here

// FUNCTION: LEGOINDY 0x006c1810
void Unk_006c1810(void) {
}

// FUNCTION: LEGOINDY 0x006c1820
void NuRndrSetAmbientLightPS(NUVEC *colour) {
    PCRndrAmbientR = colour->x;
    PCRndrAmbientG = colour->y;
    PCRndrAmbientB = colour->z;
    PCRndrGlobalId++;
    PCRndrAmbientId++;
    PCRndrAmbientFlag = 0;
}

struct SpecState {
    numtx_s mtx;
    NUVEC colour;
    NUVEC direction;
};

// GLOBAL: LEGOINDY 0x00b107d0
extern SpecState PCRndrSpecular;
struct numtx_s;

numtx_s *NuCameraGetViewportMtx(void);
// GLOBAL: LEGOINDY 0x00b106c0
extern nuvec_s g_unkb10684, g_unkb10690, g_unkb1069c, g_unkb106a8, g_unkb106b4, g_unkb106c0;

// FUNCTION: LEGOINDY 0x006c1860
void FUN_006c1860(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    void *vp = (void *)NuCameraGetViewportMtx();
    g_unkb106a8 = *a1;
    g_unkb106b4 = *a3;
    g_unkb106c0 = *a5;
    NuVecMtxRotate(&g_unkb10684, a0, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb10690, a2, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb1069c, a4, (numtx_s *)vp);
    NuVecNorm(&g_unkb10684, &g_unkb10684);
    NuVecNorm(&g_unkb10690, &g_unkb10690);
    NuVecNorm(&g_unkb1069c, &g_unkb1069c);
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

// GLOBAL: LEGOINDY 0x00b10708
extern nuvec_s g_unkb106cc, g_unkb106d8, g_unkb106e4, g_unkb106f0, g_unkb106fc, g_unkb10708;

// FUNCTION: LEGOINDY 0x006c1950
void FUN_006c1950(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3, nuvec_s *a4, nuvec_s *a5) {
    void *vp = (void *)NuCameraGetViewportMtx();
    g_unkb106f0 = *a1;
    g_unkb106fc = *a3;
    g_unkb10708 = *a5;
    NuVecMtxRotate(&g_unkb106cc, a0, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb106d8, a2, (numtx_s *)vp);
    NuVecMtxRotate(&g_unkb106e4, a4, (numtx_s *)vp);
    NuVecNorm(&g_unkb106cc, &g_unkb106cc);
    NuVecNorm(&g_unkb106d8, &g_unkb106d8);
    NuVecNorm(&g_unkb106e4, &g_unkb106e4);
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

struct Unk_b10714 {
    nuvec_s pos;
    f32 invw;
};

// GLOBAL: LEGOINDY 0x00b10714
extern Unk_b10714 g_unkb10714[5];
// GLOBAL: LEGOINDY 0x00b10764
extern nuvec_s g_unkb10764[5];
// GLOBAL: LEGOINDY 0x00b10828
extern u8 g_unkb10828;

// FUNCTION: LEGOINDY 0x006c1a40
i32 FUN_006c1a40(nuvec4_s *position, nuvec_s *colour, u32 count) {
    numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
    g_unkb10828 = (u8)count;
    NuMemCpy(g_unkb10764, colour, count * sizeof(nuvec_s));
    for (u32 i = 0; i != count; i++) {
        NuVecMtxTransform((nuvec_s *)&g_unkb10714[i].pos, (nuvec_s *)&position[i], vp);
        g_unkb10714[i].invw = 1.0f / position[i].w;
    }
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
    return 1;
}

// GLOBAL: LEGOINDY 0x00b107a0
extern nuvec_s g_unkb107a0;
// GLOBAL: LEGOINDY 0x00b107ac
extern nuvec_s g_unkb107ac;
// GLOBAL: LEGOINDY 0x00b107b8
extern f32 g_unkb107b8;
// GLOBAL: LEGOINDY 0x00b107bc
extern nuvec_s g_unkb107bc;
// GLOBAL: LEGOINDY 0x00b107c8
extern f32 g_unkb107c8;

// FUNCTION: LEGOINDY 0x006c1ad0
void FUN_006c1ad0(nuvec4_s *position, nuvec4_s *direction, nuvec_s *colour) {
    numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
    g_unkb107a0 = *colour;
    NuVecMtxTransform((nuvec_s *)&g_unkb107ac, (nuvec_s *)position, vp);
    NuVecMtxRotate(&g_unkb107bc, (nuvec_s *)direction, vp);
    g_unkb107b8 = 1.0f / position->w;
    g_unkb107c8 = direction->w;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

// FUNCTION: LEGOINDY 0x006c1b50
i32 NuRndrStateSetSpecularLight(const numtx_s *matrix, const NUVEC *colour) {
    PCRndrSpecular.mtx = *matrix;
    PCRndrSpecular.colour = *colour;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
    return 1;
}

// FUNCTION: LEGOINDY 0x006c1ba0
void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const numtx_s *matrix, const NUVEC *colour) {
    PCRndrSpecular.mtx = *matrix;
    PCRndrSpecular.colour = *colour;
    PCRndrSpecular.direction = *direction;
    ++PCRndrGlobalId;
    ++PCRndrAmbientId;
    PCRndrAmbientFlag = 0;
}

struct DLVertexGroupCursor {
    union {
        u32 addr;
        u32 *u32_ptr;
        f32 *f32_ptr;
        void *void_ptr;
    };
};

struct MovieRndrState {
    u8 pad000[0x24];
    void *light_packet_cache; // 0x024
    u8 pad028[0x1d9 - 0x28];
    u8 const_alpha_enabled; // 0x1d9
    u8 state_01da;          // 0x1da
    u8 pad1db[0x1f0 - 0x1db];
    void *camera_packet_cache; // 0x1f0
    u8 pad1f4[0x24c - 0x1f4];
    void *fog_packet_cache;   // 0x24c
    u32 fog_state_word;       // 0x250
    f32 fog_value_0254;       // 0x254
    f32 fog_value_0258;       // 0x258
    u32 fog_pointer_025c;     // 0x25c
    f32 fog_density;          // 0x260
    f32 fog_value_0264;       // 0x264
    f32 fog_value_0268;       // 0x268
    void *konst_packet_cache; // 0x26c
    u8 pad270[0x284 - 0x270];
    void *reflection_packet_cache; // 0x284
};

struct DLVertexGroupSource {
    u8 count;
    u8 pad1;
    u8 flags;
    u8 pad3;
    i8 *values;
};

// GLOBAL: LEGOINDY 0x029f3978
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
// GLOBAL: LEGOINDY 0x029f3b78
extern void *nuspecial_vertex_states;
// GLOBAL: LEGOINDY 0x00b10844
extern numtx_s g_unkb10844;
// GLOBAL: LEGOINDY 0x00b10840
extern i32 g_unkb10840;
// GLOBAL: LEGOINDY 0x00b10898
extern f32 g_unkb10884, g_unkb10888, g_unkb1088c, g_unkb10890, g_unkb10894, g_unkb10898;
// GLOBAL: LEGOINDY 0x00b108c4
extern f32 g_unkb108b8, g_unkb108bc, g_unkb108c0, g_unkb108c4;
// GLOBAL: LEGOINDY 0x00b10668
extern u16 g_unkb10668;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 g_unk029f3bd0, g_unk029f3bd4;

numtx_s *NuCameraGetScissorMtx(void);

void NuVpGetPosition2(f32 *x, f32 *y);

void NuVpGetSize2(f32 *width, f32 *height);

// FUNCTION: LEGOINDY 0x006c1c10
void FUN_006c1c10(void) {
    f32 *scissor = (f32 *)NuCameraGetScissorMtx();
    g_unkb10844 = *NuCameraGetViewportMtx();
    g_unkb10884 = scissor[0];
    g_unkb10888 = scissor[5];
    g_unkb1088c = scissor[10];
    g_unkb10890 = scissor[11];
    g_unkb10894 = scissor[14];
    g_unkb10898 = scissor[15];
    NuVpGetPosition2(&g_unkb108b8, &g_unkb108bc);
    NuVpGetSize2(&g_unkb108c0, &g_unkb108c4);
    {
        f64 sx = (f64)g_unk029f3bd0 / 640.0;
        g_rndr_state_global_id += 1;
        g_unkb10668 += 1;
        g_unkb10840 = 0;
        g_unkb108b8 *= sx;
        g_unkb108c0 *= sx;
    }
    {
        f64 sy = (f64)g_unk029f3bd4 / 224.0;
        g_unkb108bc *= sy;
        g_unkb108c4 *= sy;
    }
}

// GLOBAL: LEGOINDY 0x00b108a0
extern i32 g_unk00b108a0;
// GLOBAL: LEGOINDY 0x00b1089c
extern i32 g_unk00b1089c;
// GLOBAL: LEGOINDY 0x00b1066a
extern u16 g_unk00b1066a;

// FUNCTION: LEGOINDY 0x006c1cf0
void FUN_006c1cf0(i32 value) {
    g_unk00b108a0 = value;
    PCRndrGlobalId += 1;
    g_unk00b1066a += 1;
    g_unk00b1089c = 0;
}

struct Unk6c1d80Out {
    VuVec pos;
    VuVec a[3];
    VuVec b[3];
    VuVec c[3];
    VuVec d[3];
    numtx_s mtx;
    NUVEC t;
};

struct Unk6c1d80Src {
    u8 pad0[0x28];
    NUVEC pos;  // 0x28
    NUVEC b[3]; // 0x34
    NUVEC a[3]; // 0x58
    NUVEC d[3]; // 0x7c
    NUVEC c[3]; // 0xa0
    u8 pad_c4[0x180 - 0xc4];
    numtx_s mtx; // 0x180
    NUVEC t;     // 0x1c0
};
struct RndrGlobal;

// FUNCTION: LEGOINDY 0x006c1d20
i32 Unk_006c1d20(void) {
    return g_unk00b108a0;
}

extern f32 g_unklb1x00b1051c;
extern f32 g_unklb1x00b10520;
extern u32 g_unklb1x00b10524;
extern f32 g_unklb1x00b10528;

struct numtl_s;

/* The first 0x34 bytes hold the current ids in NURNDRLIBSTATE's layout; a display list's state is brought up
   to date by comparing its ids with these. */
typedef struct nuglobalrndrstate_s { // size 0x29c
    u32 unknown_0000[2];             // 0x000
    i32 mtl;                         // 0x008
    u32 unknown_000c[2];             // 0x00c
    i32 tex_id;                      // 0x014
    i32 global_state_ptr;            // 0x018
    u16 texture_slots;               // 0x01c
    i16 konst_id;                    // 0x01e
    i32 global_id;                   // 0x020
    i16 lights_id;                   // 0x024
    i16 lights_type;                 // 0x026
    i16 lights_specular_id;          // 0x028
    i16 lights_fx_id;                // 0x02a
    i16 camera_id;                   // 0x02c
    i16 fog_id;                      // 0x02e
    i16 vertex_groups_id;            // 0x030
    i16 reflection_id;               // 0x032
    void *light_packet_cache;        // 0x034
    NUVEC ambient_intensity;         // 0x038
    NUVEC light_direction[3];        // 0x044
    NUVEC light_intensity[3];        // 0x068
    f32 global_specular;             // 0x08c
    NUMTX specular_mtx;              // 0x090
    NUVEC specular_colour;           // 0x0d0
    NUVEC specular_direction;        // 0x0dc
    void *lights_state_diffuse;      // 0x0e8
    void *lights_state_specular;     // 0x0ec
    void *lights_state_fx;           // 0x0f0
    i32 const_alpha_enabled;         // 0x0f4
    f32 const_alpha;                 // 0x0f8
    numtl_s *const_alpha_material;   // 0x0fc
    i32 state_0100;                  // 0x100
    NUVEC const_tint;                // 0x104
    void *camera_packet_cache;       // 0x110
    NUMTX camera_matrix;             // 0x114
    f32 projection_0154;             // 0x154
    f32 projection_0158;             // 0x158
    f32 projection_m22;              // 0x15c
    f32 projection_0160;             // 0x160
    f32 projection_0164;             // 0x164
    u8 unknown_0168[0xf8];           // 0x168, LIJ1 has these bytes more than TCS
    void *fog_packet_cache;          // 0x260
    u32 fog_state_word;              // 0x264
    f32 fog_value_0170;              // 0x268
    f32 fog_value_0174;              // 0x26c
    u32 fog_pointer_0178;            // 0x270
    f32 fog_density;                 // 0x274
    void *konst_packet_cache;        // 0x278
    f32 viewport_x;                  // 0x27c
    f32 viewport_y;                  // 0x280
    f32 viewport_width;              // 0x284
    f32 viewport_height;             // 0x288
    u32 reflection_state;            // 0x28c
    void *reflection_packet_cache;   // 0x290
    f32 projection_m20;              // 0x294
    f32 projection_m21;              // 0x298
} NUGLOBALRNDRSTATE;

extern NUGLOBALRNDRSTATE render_state;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006c1d30
void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour, f32 density) {
    render_state.fog_value_0170 = near_distance;
    render_state.fog_value_0174 = far_distance;
    render_state.fog_pointer_0178 = colour;
    render_state.fog_density = density;
    render_state.fog_packet_cache = NULL;
    ++render_state.global_id;
    ++render_state.fog_id;
}

// FUNCTION: LEGOINDY 0x006c1d80
void *FUN_006c1d80(RndrGlobal *g) {
    Unk6c1d80Src *o = (Unk6c1d80Src *)g;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
    Unk6c1d80Out *out = (Unk6c1d80Out *)cursor->void_ptr;
    cursor->addr += sizeof(Unk6c1d80Out);
    out->pos.x = o->pos.x;
    out->pos.y = o->pos.y;
    out->pos.z = o->pos.z;
    out->pos.w = 1.0f;
    i32 i;
    for (i = 0; i != 3; i++) {
        out->a[i].x = o->a[i].x;
        out->a[i].y = o->a[i].y;
        out->a[i].z = o->a[i].z;
        out->a[i].w = 1.0f;
        out->b[i].xyz = o->b[i];
        out->b[i].w = 1.0f;
    }
    for (i = 0; i != 3; i++) {
        out->c[i].x = o->c[i].x;
        out->c[i].y = o->c[i].y;
        out->c[i].z = o->c[i].z;
        out->c[i].w = 1.0f;
        out->d[i].xyz = o->d[i];
        out->d[i].w = 1.0f;
    }
    out->mtx = o->mtx;
    out->t = o->t;
    return out;
}

// FUNCTION: LEGOINDY 0x006c1e80
void *FUN_006c1e80(RndrGlobal *o_) {
    char *o = (char *)o_;
    NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
    void *packet = cursor->void_ptr;
    *cursor->u32_ptr = *(u8 *)(o + 0x1d9);
    cursor->addr += sizeof(u32);
    f32 *&p = cursor->f32_ptr;
    f32 **c = &p;
    if (*(u8 *)(o + 0x1d9) != 0) {
        *(*c)++ = *(f32 *)(o + 0x1dc);
    } else {
        *(*c)++ = 1.0f;
    }
    if (*(u8 *)(o + 0x1da) != 0) {
        *(*c)++ = *(f32 *)(o + 0x1e4);
        *(*c)++ = *(f32 *)(o + 0x1e8);
        *(*c)++ = *(f32 *)(o + 0x1ec);
    } else {
        *(*c)++ = 1.0f;
        *(*c)++ = 1.0f;
        *(*c)++ = 1.0f;
    }
    return packet;
}

// FUNCTION: LEGOINDY 0x006c1fb0
void *DisplayListBuildVertexGroupPacket(void *unused) {
    DLVertexGroupCursor *cursor;
    u32 *packet;
    f32 *output;
    i8 *values;
    i32 i;

    if (((DLVertexGroupSource *)nuspecial_vertex_states) != 0) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
        cursor = NuDisplayListStreamCursor;
        packet = cursor->u32_ptr;
        *packet = ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
        cursor->addr += sizeof(u32);
        *cursor->u32_ptr = ((DLVertexGroupSource *)nuspecial_vertex_states)->flags;
        cursor->addr += sizeof(u32);
        output = cursor->f32_ptr;
        cursor->addr += ((((DLVertexGroupSource *)nuspecial_vertex_states)->count + 3) / 4) * 0x10;
        values = ((DLVertexGroupSource *)nuspecial_vertex_states)->values;
        for (i = 0; i < ((DLVertexGroupSource *)nuspecial_vertex_states)->count; ++i) {
            *output++ = (f32)*values++;
        }
        return packet;
    }
    return 0;
}

struct MovieInitBlock {
    int d[0xa7];
};

// GLOBAL: LEGOINDY 0x00b10650
extern MovieInitBlock DAT_00b10650;
// GLOBAL: LEGOINDY 0x029f3b70
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOINDY 0x029f3b74
extern u32 nuspecial_vertex_offsets;

// FUNCTION: LEGOINDY 0x006c2050
u32 *NuDisplayListWriteVertexOffsets(void) {
    DLVertexGroupCursor *cursor;
    u32 *packet;

    if (nuspecial_vertex_noffsets > 0) {
        NuDisplayListStreamCursor->addr = (NuDisplayListStreamCursor->addr + 15) & ~15;
        cursor = NuDisplayListStreamCursor;
        packet = cursor->u32_ptr;
        *packet = nuspecial_vertex_noffsets;
        cursor->addr += 4;
        NuMemCpy(cursor->u32_ptr, (void *)nuspecial_vertex_offsets, nuspecial_vertex_noffsets * 16);
        cursor->addr += nuspecial_vertex_noffsets * 16;
        return packet;
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00b10829
extern u8 DAT_00b10829;
// GLOBAL: LEGOINDY 0x00b1082a
extern u8 DAT_00b1082a;
// GLOBAL: LEGOINDY 0x00b1082c
extern f32 DAT_00b1082c;
// GLOBAL: LEGOINDY 0x00b10834
extern f32 DAT_00b10834;
// GLOBAL: LEGOINDY 0x00b10838
extern f32 DAT_00b10838;
// GLOBAL: LEGOINDY 0x00b1083c
extern f32 DAT_00b1083c;
// GLOBAL: LEGOINDY 0x00b1065a
extern u16 DAT_00b1065a;
// GLOBAL: LEGOINDY 0x00b108b4
extern i32 DAT_00b108b4;

void FUN_006c20e0(char *p);

// FUNCTION: LEGOINDY 0x006c2140
void FUN_006c2140(void) {
    FUN_006c20e0((char *)&DAT_00b10650);
}

// GLOBAL: LEGOINDY 0x029963a0
extern NUMTX RndrStateTransform;
// GLOBAL: LEGOINDY 0x00b05880
extern NUMTX RndrStateScaledTransform;
// GLOBAL: LEGOINDY 0x00972e1c
extern f32 RndrStateTransformScale;
// GLOBAL: LEGOINDY 0x00b10650
extern u8 g_unk00b10650[];

// FUNCTION: LEGOINDY 0x006c2150
u8 *Unk_006c2150(void) {
    return g_unk00b10650;
}

// FUNCTION: LEGOINDY 0x006c21c0
void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_) {
    f32 *v = (f32 *)v_;
    DAT_00b1082c = c;
    DAT_00b10829 = a;
    DAT_00b1082a = b;
    if (v) {
        DAT_00b10834 = v[0];
        DAT_00b10838 = v[1];
        DAT_00b1083c = v[2];
    }
    i32 one = 1;
    PCRndrGlobalId += one;
    DAT_00b1065a += one;
    DAT_00b108b4 = 0;
}

struct NuRndrStateMtl {
    u8 pad0[0x30];
    NuRndrStateMtl *next; // 0x30
    u8 pad34[0x60 - 0x34];
    f32 transform_scale; // 0x60
    u8 pad64[0x99 - 0x64];
    u8 material_kind; // 0x99
};

// FUNCTION: LEGOINDY 0x006c2220
void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
    const NuRndrStateMtl *selected = material;
    f32 scale;
    NUVEC scaling;

    if (selected->next != 0) {
        selected = selected->next;
    }
    if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
        *output = RndrStateTransform;
        return;
    }
    scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
    if (scale != RndrStateTransformScale) {
        RndrStateTransformScale = scale;
        RndrStateScaledTransform = RndrStateTransform;
        if (scale != 1.0f) {
            scaling.z = scale;
            scaling.y = scale;
            scaling.x = scale;
            NuMtxPreScale(&RndrStateScaledTransform, &scaling);
        }
    }
    *output = RndrStateScaledTransform;
}

// FUNCTION: LEGOINDY 0x006c22f0
void NuRndrStateSetTransform(const NUMTX *matrix) {
    f32 temporary;

    RndrStateTransformScale = 1.0f;
    RndrStateTransform = *matrix;
    temporary = RndrStateTransform.m01;
    RndrStateTransform.m01 = RndrStateTransform.m10;
    RndrStateTransform.m10 = temporary;
    temporary = RndrStateTransform.m02;
    RndrStateTransform.m02 = RndrStateTransform.m20;
    RndrStateTransform.m20 = temporary;
    temporary = RndrStateTransform.m21;
    RndrStateTransform.m21 = RndrStateTransform.m12;
    RndrStateTransform.m12 = temporary;
    RndrStateScaledTransform = RndrStateTransform;
}
