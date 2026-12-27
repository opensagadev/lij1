// nu2api/nu3d/unk_006d2240.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nucamera.h"
#include <stdexcept>
#include <xutility>
struct nueffecttex_s;
struct nushaderprogram_s;

void Unk00528d50(i32 state, i32 value); // render state

struct NuPostFilter {
    static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);

    static nushaderprogram_s *blurSM1Program;
};

void Unk006d7af0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4; // pixel shader model
// GLOBAL: LEGOINDY 0x029f3aa4
extern nushaderprogram_s *g_unk029f3aa4; // blur program
// GLOBAL: LEGOINDY 0x00920825
extern u8 g_unk00920825;

// RTTI vtable 0x8982bc.
struct NuMainFilterGen {
    virtual ~NuMainFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();

    bool enabled; // 0x04
    u8 pad05[0x55 - 0x5];
    bool bloom_enabled; // 0x55
};

// RTTI vtable 0x8979e4.
struct NuMainFilter : NuMainFilterGen {
    virtual void render();

    void RenderBloom(); // the shader model 1 render path
};

struct NuDeferredFilter {
    virtual ~NuDeferredFilter();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();
    virtual void template_blurLuminanceMap(); // 9

    bool enabled; // 0x04
    i32 program;  // 0x08, mip levels
    u8 pad0c[0x14 - 0xc];
    nueffecttex_s *tex14; // 0x14
    nueffecttex_s *tex18; // 0x18
};

// FUNCTION: LEGOINDY 0x006d2180
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                           nushaderprogram_s *program) {
    if (g_unk009cc4c4 >= 2) {
        Unk006d7af0(src, src_level, dst, dst_level, a, b, c, scale, program);
    } else {
        blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
    }
}

class Unk6d2200Gen {
  public:
    ~Unk6d2200Gen();
    Unk6d2200Gen *ScalarDelete(u32 flags);
};

// FUNCTION: LEGOINDY 0x006d2200
Unk6d2200Gen *Unk6d2200Gen::ScalarDelete(u32 flags) {
    this->~Unk6d2200Gen();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: LEGOINDY 0x006d2220
void NuMainFilter::render() {
    if (g_unk00920825) {
        NuMainFilterGen::render();
    } else if (bloom_enabled) {
        RenderBloom();
    }
}

// FUNCTION: LEGOINDY 0x006d2240
void NuDeferredFilter::template_blurLuminanceMap() {
    Unk00528d50(0x16, 1);
    Unk00528d50(0xf, 0);
    Unk00528d50(0x1b, 0);
    Unk00528d50(7, 0);
    Unk00528d50(0x34, 0);
    NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, program, true, 1.0f, g_unk029f3aa4);
}

#include <stdarg.h>
#include <stddef.h>
#include <vector>

i32 NuRndrSwapScreen(i32 mode);
struct tagRECT;

typedef tagRECT RECT;
struct HWND__;

typedef HWND__ *HWND;
struct _RGNDATA;

typedef _RGNDATA RGNDATA;

struct D3DVIEWPORT9 {
    u32 X;
    u32 Y;
    u32 Width;
    u32 Height;
    f32 MinZ;
    f32 MaxZ;
};

struct CD3DCore {
    void FUN_lb1x0052b0e0(char flag);
    void FUN_00525220();
    void FUN_00525ed0(char skip);
    void FUN_lb1x0052df40(u32 color);
};

struct GRAPHICS_RENDER_TEXTURE {
    u8 pad0[0x30];
    u32 f30;
    u32 f34;
};

struct CD3DCoreStretch {
    void FUN_005254e0(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCoreStretch2 {
    void FUN_00525400(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCorePresent {
    void FUN_00526200(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

struct NUNATIVETEX {
    u8 pad0[4];
    u16 width;  // 0x04
    u16 height; // 0x06
    u8 pad8[0x80 - 0x8];
    GRAPHICS_RENDER_TEXTURE *target; // 0x80
    u8 pad84[0x90 - 0x84];
};

// One queued screen of the frame.
struct Unk0070dbf0Scene {
    i32 bucket;      // 0x00
    i32 clear_depth; // 0x04
    u32 clear_flags; // 0x08
    u8 colour[4];    // 0x0c
    f32 depth;       // 0x10
    u8 pad14[0x3c - 0x14];
    i32 filter3c[7];                    // 0x3c
    i32 filter58[(0xac - 0x58) / 4];    // 0x58
    i32 filterac[(0x178 - 0xac) / 4];   // 0xac
    i32 filter178;                      // 0x178
    i32 filter17c;                      // 0x17c
    f32 filter180;                      // 0x180
    f32 filter184;                      // 0x184
    i32 filter188;                      // 0x188
    i32 filter18c[(0x218 - 0x18c) / 4]; // 0x18c
    i32 filter218[8];                   // 0x218
    i32 filter238;                      // 0x238
    i32 filter23c[6];                   // 0x23c
    i32 filter254;                      // 0x254
    i32 texture;                        // 0x258
};

// GLOBAL: LEGOINDY 0x029f3978
extern VARIPTR *g_unk029f3978;

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOINDY 0x006d2ab0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
    if (callback != NULL) {
        callback();
    }
    return NuRndrSwapScreen(mode);
}
struct numtl_s;

typedef struct numtl_s NUMTL;

void NuMtlUpdate(NUMTL *mtl);

void NuMtxCalcDebrisFaceOn(NUMTX *m);

struct DdMaterial {
    u8 pad0[0x40];
    u32 attribs_low : 16;
    u32 lighting : 2;
    u32 vertex_colour : 1;
    u32 attribs_high : 13;
    u8 pad44[0x99 - 0x44];
    u8 kind;
};

struct Unk7162f0Block {
    u32 d[27]; // starts with the camera matrix
};

void GetUnk6edc80(Unk7162f0Block *out);

struct DebrisPlane {
    f32 x, y, z, w;
};

struct DebrisPacket { // 0x14
    u8 use_system_memory;
    u8 pad1[3];
    u32 buffer_index;
    i32 first_vertex;
    i32 vertex_count;
    void *material;
};

struct DebrisPartHeader {
    u8 pad0[0x14];
    f32 last_render_time;
};
struct DebrisChunk;
struct DebrisMaterial;
struct DebrisVertex;

struct ParticleChunk {
    i8 command;
    ParticleChunk *next;
};
struct Unk_VtObj2;
struct PartPacket_s;

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

void AddParticleGroupToDisplayList(PartPacket_s *group);

void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk, DebrisMaterial *material, f32 time, NUMTX *matrix, i32 particle_type,
                      f32 unused_a, f32 unused_b, f32 unused_c, f32 near_clip);
// GLOBAL: LEGOINDY 0x00b09708
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOINDY 0x00b11458
extern DebrisPlane NuRndr_DebrisPlane;
// GLOBAL: LEGOINDY 0x029dddf8
extern NUMTX *g_unk_029dddf8; // NuRndr_DebrisRotMtxPtr
// These four are also defined static in unk_006ca660.cpp, whose
// BuildDebrisVerts shares them: one unit in the original. Static is needed for
// the match, and with both functions in one file the last three arguments load
// in another order.
// GLOBAL: LEGOINDY 0x029dddfc
static u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOINDY 0x029dde00
static i32 NuDebrisUseSystemMemory = 0;
// GLOBAL: LEGOINDY 0x029dde04
static u32 NuDebrisCurrentVertexCount = 0;
// GLOBAL: LEGOINDY 0x029dde08
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOINDY 0x029dde10
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOINDY 0x029dde14
static DebrisPacket *NuDebrisCurrentPacket = 0;
// GLOBAL: LEGOINDY 0x029dde18
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOINDY 0x0299642c
extern Unk_VtObj2 *NuDebrisVertexBuffers[];
// GLOBAL: LEGOINDY 0x029f3978
extern VARIPTR *g_unk029f3978;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// FUNCTION: LEGOINDY 0x006d2ad0
void FUN_006d2ad0(void *chunks, void *header_p, DdMaterial *material, f32 time, NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
    DebrisPartHeader *header = (DebrisPartHeader *)header_p;
    ParticleChunk *chunk;
    ParticleChunk *data;
    i32 count;
    i32 done;
    i32 command;
    ParticleChunk *next;
    if (header == NULL) {
        NuDebrisLastHeader = NULL;
        return;
    }
    if (material == NULL || (material->kind == 0x97 && g_unk009cc4c4 < 2)) {
        return;
    }
    if (header != NuDebrisLastHeader) {
        NUCAMERA camera;
        VARIPTR *buffer;
        if (material->lighting != 2 || material->vertex_colour == 0) {
            material->lighting = 2;
            material->vertex_colour = 1;
            NuMtlUpdate((NUMTL *)material);
        }
        if (g_unk_029dddf8 == NULL) {
            NuMtxCalcDebrisFaceOn(&NuRndr_DebrisMtx);
        } else {
            NuRndr_DebrisMtx = *g_unk_029dddf8;
        }
        GetUnk6edc80((Unk7162f0Block *)&camera);
        NuRndr_DebrisPlane.x = camera.mtx.m20;
        NuRndr_DebrisPlane.y = camera.mtx.m21;
        NuRndr_DebrisPlane.z = camera.mtx.m22;
        NuRndr_DebrisPlane.w = -(camera.mtx.m30 * camera.mtx.m20 + camera.mtx.m31 * camera.mtx.m21 + camera.mtx.m32 * camera.mtx.m22);
        header->last_render_time = time;
        g_unk029f3978->addr = (g_unk029f3978->addr + 15) & ~15;
        buffer = g_unk029f3978;
        NuDebrisCurrentPacket = (DebrisPacket *)buffer->void_ptr;
        buffer->addr += sizeof(DebrisPacket);
        NuDebrisCurrentPacket->use_system_memory = NuDebrisUseSystemMemory;
        NuDebrisCurrentPacket->buffer_index = NuDebrisCurrentBufferIndex;
        NuDebrisCurrentPacket->first_vertex = (i32)NuDebrisCurrentVertexCount;
        NuDebrisCurrentPacket->material = material;
        NuDebrisCurrentPacket->vertex_count = 0;
        if (NuDebrisVertexData == NULL) {
            NudxFw_D3DBeginCriticalSection();
            FUN_005295a0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData, 0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
            NudxFw_D3DEndCriticalSection();
        }
        AddParticleGroupToDisplayList((PartPacket_s *)NuDebrisCurrentPacket);
        NuDebrisLastHeader = header;
    }
    done = 0;
    count = 0;
    chunk = (ParticleChunk *)chunks;
    data = (ParticleChunk *)chunks;
    while (done == 0) {
        command = (i8)chunk->command;
        next = chunk->next;
        switch (command) {
            case 0x4e:
                if (next != NULL) {
                    BuildDebrisVerts(header, (DebrisChunk *)data, (DebrisMaterial *)material, time, matrix, particle_type, a, b, c,
                                     near_clip);
                    data = next;
                    chunk = next;
                }
                break;
            case 0x52:
                BuildDebrisVerts(header, (DebrisChunk *)data, (DebrisMaterial *)material, time, matrix, particle_type, a, b, c, near_clip);
                done = 1;
                break;
        }
        count++;
        if (count > 0x100) {
            break;
        }
    }
}

extern "C" void __cdecl __invalid_parameter_noinfo(void);

// MSVC8 _SECURE_SCL checked vector iterator: the base ctor zeroes the
// container, the derived one validates the pointer and adopts it.
struct IterBase006fb4a0 {
    const void *cont;

    IterBase006fb4a0() : cont(0) {
    }
};

struct Iter006d2d90 : IterBase006fb4a0 {
    u32 ptr;

    Iter006d2d90(u32 p, u32 first, u32 last, const void *c) {
        if (!(first <= p && p <= last)) {
            __invalid_parameter_noinfo();
        }
        cont = c;
        ptr = p;
    }
};

struct Vec006fb4a0 {
    u32 pad0;
    u32 first;
    u32 last;
    Iter006d2d90 Begin();
    Iter006d2d90 End();
};

struct Vec006fb500 {
    u32 pad0;
    u32 first;
    u32 last;
    Iter006d2d90 Begin();
    Iter006d2d90 End();
};

// FUNCTION: LEGOINDY 0x006d2d90
Iter006d2d90 Vec006fb4a0::Begin() {
    return Iter006d2d90(first, first, last, this);
}

// FUNCTION: LEGOINDY 0x006d2dc0
Iter006d2d90 Vec006fb4a0::End() {
    return Iter006d2d90(last, first, last, this);
}

// FUNCTION: LEGOINDY 0x006d2df0
Iter006d2d90 Vec006fb500::Begin() {
    return Iter006d2d90(first, first, last, this);
}

// FUNCTION: LEGOINDY 0x006d2e20
Iter006d2d90 Vec006fb500::End() {
    return Iter006d2d90(last, first, last, this);
}

// The empty iterator-category tag of the STL's _Ptr_cat: passed uninitialised.
struct Unk006fbCat {};

// Not paired with a LIJ1 address: the functions here need it.
static inline Unk006fbCat Unk006fbPtrCat() {
    Unk006fbCat cat;
    return cat;
}

struct Unk006d2f90Tag {
    char c;
};

void FillPairs(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);

void FillPairs2(u32 *dest, u32 count, u32 *src, void *self, Unk006fbCat cat, Unk006d2f90Tag t);

// FUNCTION: LEGOINDY 0x006d2e50
void FUN_006d2e50(u32 *dest, u32 count, u32 *src, void *al) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs(dest, count, src, al, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOINDY 0x006d2e80
void FUN_006d2e80(u32 *dest, u32 count, u32 *src, void *al) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs2(dest, count, src, al, Unk006fbPtrCat(), t);
}

struct VecTidy006d30c0 {
    u32 pad0;
    void *first;
    void *last;
    void *end;
    void Tidy();
    void Tidy2();
    void Tidy3();
};

void operator delete(void *p);

struct Elem8_006d2ec0 {
    u32 a;
    u32 b;
};

// FUNCTION: LEGOINDY 0x006d2eb0
void Unk_006d2eb0(void) {
}

// FUNCTION: LEGOINDY 0x006d2ec0
Elem8_006d2ec0 *CopyBackward8(Elem8_006d2ec0 *first, Elem8_006d2ec0 *last, Elem8_006d2ec0 *dest_end) {
    return stdext::unchecked_copy_backward(first, last, dest_end);
}

// FUNCTION: LEGOINDY 0x006d2f00
void Unk_006d2f00(void) {
}

// FUNCTION: LEGOINDY 0x006d2f10
Elem8_006d2ec0 *MoveBackward8(Elem8_006d2ec0 *first, Elem8_006d2ec0 *last, Elem8_006d2ec0 *dest_end) {
    return stdext::_Unchecked_move_backward(first, last, dest_end);
}

struct Unk006d30f0Tag {
    char c;
};

u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *self, Unk006fbCat cat, Unk006d30f0Tag t);

// VC8 <memory>: _Unchecked_uninitialized_move passes _Move_cat(dest) and a tag
// to _Uninit_move, which drops both for unchecked_uninitialized_copy.
// Not paired with a LIJ1 address: the functions here need it.
static inline Unk006fbCat Unk006fbMoveCat(u32 *const &) {
    Unk006fbCat cat;
    return cat;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbCopyCat(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat cat) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs(first, last, dest, al, cat, t);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbCopyCat2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat cat) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs2(first, last, dest, al, cat, t);
}

// FUNCTION: LEGOINDY 0x006d2f50
u32 *FUN_006d2f50(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat, Unk006d30f0Tag) {
    return Unk006fbCopyCat(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOINDY 0x006d2f70
u32 *FUN_006d2f70(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat, Unk006d30f0Tag) {
    return Unk006fbCopyCat2(first, last, dest, al, Unk006fbMoveCat(dest));
}

struct Unk006d2f90Obj {
    __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOINDY 0x006d2f90
u32 *Unk006d2f90Obj::Run(u32 *a, u32 b, u32 *c) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs(a, b, c, this, Unk006fbPtrCat(), t);
    return a + b * 2;
}

struct Unk006d2fd0Obj {
    __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};

// FUNCTION: LEGOINDY 0x006d2fd0
u32 *Unk006d2fd0Obj::Run(u32 *a, u32 b, u32 *c) {
    Unk006d2f90Tag t;
    t.c = 0;
    FillPairs2(a, b, c, this, Unk006fbPtrCat(), t);
    return a + b * 2;
}

struct VecDtor006d3090 {
    u32 pad0;
    void *first;
    void *last;
    void *end;
    ~VecDtor006d3090();
};

// FUNCTION: LEGOINDY 0x006d3010
void __stdcall Unk_006d3010(i32 a, i32 b) {
}

// FUNCTION: LEGOINDY 0x006d3020
void __stdcall Unk_006d3020(i32 a, i32 b) {
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbUninitCopy(u32 *first, u32 *last, u32 *dest, void *al) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs(first, last, dest, al, Unk006fbPtrCat(), t);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbUninitMove(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat) {
    return Unk006fbUninitCopy(first, last, dest, al);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbUninitCopy2(u32 *first, u32 *last, u32 *dest, void *al) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs2(first, last, dest, al, Unk006fbPtrCat(), t);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline u32 *Unk006fbUninitMove2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat) {
    return Unk006fbUninitCopy2(first, last, dest, al);
}

// FUNCTION: LEGOINDY 0x006d3030
u32 *FUN_006d3030(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006fbUninitMove(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOINDY 0x006d3060
u32 *FUN_006d3060(u32 *first, u32 *last, u32 *dest, void *al) {
    return Unk006fbUninitMove2(first, last, dest, al, Unk006fbMoveCat(dest));
}

// FUNCTION: LEGOINDY 0x006d3090
VecDtor006d3090::~VecDtor006d3090() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

// FUNCTION: LEGOINDY 0x006d30c0
void VecTidy006d30c0::Tidy() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

struct Unk006d30f0Obj {
    __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOINDY 0x006d30f0
u32 *Unk006d30f0Obj::Run(u32 *a, u32 *b, u32 *c) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs(a, b, c, this, Unk006fbPtrCat(), t);
}

struct Unk006d3120Obj {
    __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};

// FUNCTION: LEGOINDY 0x006d3120
u32 *Unk006d3120Obj::Run(u32 *a, u32 *b, u32 *c) {
    Unk006d30f0Tag t;
    t.c = 0;
    return CopyPairs2(a, b, c, this, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOINDY 0x006d3150
void VecTidy006d30c0::Tidy2() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

// FUNCTION: LEGOINDY 0x006d3180
void VecTidy006d30c0::Tidy3() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

// FUNCTION: LEGOINDY 0x006d31b0
void FUN_006d31b0(void) {
    throw std::length_error("vector<T> too long");
}

// FUNCTION: LEGOINDY 0x006d3230
void FUN_006d3230(void) {
    throw std::length_error("vector<T> too long");
}

struct POST_VERTEX_SHADER_CACHE_ENTRY {
    u32 f0;
    u32 f4;
};

struct Unk006f33b0Entry {
    u32 f0;
    u32 f4;
};

// std::vector<T>::_Buy for two 8-byte element types.
struct Vec006fb9c0 {
    u32 pad0;
    POST_VERTEX_SHADER_CACHE_ENTRY *first;
    POST_VERTEX_SHADER_CACHE_ENTRY *last;
    POST_VERTEX_SHADER_CACHE_ENTRY *end;
    bool Buy(u32 n);
};

struct Vec006fba10 {
    u32 pad0;
    Unk006f33b0Entry *first;
    Unk006f33b0Entry *last;
    Unk006f33b0Entry *end;
    bool Buy(u32 n);
};

// FUNCTION: LEGOINDY 0x006d32b0
bool Vec006fb9c0::Buy(u32 n) {
    first = 0;
    last = 0;
    end = 0;
    if (n == 0) {
        return false;
    }
    if (n > 0x1fffffff) {
        FUN_006d31b0();
    }
    first = std::_Allocate(n, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
    last = first;
    end = first + n;
    return true;
}

// FUNCTION: LEGOINDY 0x006d3300
bool Vec006fba10::Buy(u32 n) {
    first = 0;
    last = 0;
    end = 0;
    if (n == 0) {
        return false;
    }
    if (n > 0x1fffffff) {
        FUN_006d3230();
    }
    first = std::_Allocate(n, (Unk006f33b0Entry *)0);
    last = first;
    end = first + n;
    return true;
}

extern "C" void __invalid_parameter_noinfo(void);

struct Pair006d3950 {
    u32 a;
    u32 b;
};
struct Vec006fc060;

// std::vector<Pair006d3950>::iterator with _SECURE_SCL's checks.
struct Iter006d3950 {
    Vec006fc060 *cont;
    Pair006d3950 *ptr;

    Iter006d3950() {
    }

    Iter006d3950(Pair006d3950 *p, Vec006fc060 *c);

    int operator-(const Iter006d3950 &r) const {
        if (cont == 0 || cont != r.cont) {
            __invalid_parameter_noinfo();
        }
        return ptr - r.ptr;
    }

    Iter006d3950 &operator+=(int off);
    Iter006d3950 operator+(int off) const;
};

struct Vec006fc060 {
    int pad0;
    Pair006d3950 *first;
    Pair006d3950 *last;
    Pair006d3950 *end;

    u32 Size() {
        return first == 0 ? 0 : (u32)(last - first);
    }

    u32 Cap() {
        return first == 0 ? 0 : (u32)(end - first);
    }

    Iter006d3950 Begin() {
        return Iter006d3950(first, this);
    }

    Pair006d3950 *Umove006fba60(Pair006d3950 *f, Pair006d3950 *l, Pair006d3950 *dest);
    Pair006d3950 *Umove006fbcc0(Pair006d3950 *f, Pair006d3950 *l, Pair006d3950 *dest);
    void FUN_006d35b0(Iter006d3950 where, u32 n, u32 *val);
    Iter006d3950 FUN_006d38c0(Iter006d3950 where, u32 *val);
    void FUN_006d3350(Iter006d3950 where, u32 n, u32 *val);
    Iter006d3950 FUN_006d3830(Iter006d3950 where, u32 *val);
    void FUN_006d3950(u32 *val);
    void FUN_006d39e0(u32 *val);
};

// Not paired with a LIJ1 address: the functions here need it.
inline Iter006d3950::Iter006d3950(Pair006d3950 *p, Vec006fc060 *c) : ptr(p) {
    if (!(c == 0 || (c->first <= p && p <= c->last))) {
        __invalid_parameter_noinfo();
    }
    cont = c;
}

// Not paired with a LIJ1 address: the functions here need it.
inline Iter006d3950 Iter006d3950::operator+(int off) const {
    Iter006d3950 r = *this;
    return r += off;
}

inline Iter006d3950 &Iter006d3950::operator+=(int off) {
    if (cont == 0) {
        __invalid_parameter_noinfo();
    }
    if (ptr + off > cont->last || ptr + off < cont->first) {
        __invalid_parameter_noinfo();
    }
    ptr += off;
    return *this;
}

namespace std {
    template <class T> T *_Allocate(unsigned int n, T *);
}

struct Pair8 {
    u32 a;
    u32 b;
};

void FUN_006d1dc0(Pair8 *first, Pair8 *last, const Pair8 *value);

// The two are std::vector<8-byte T>::_Insert_n of VC8's <vector>, with _Umove
// written again here: it is inlined on the growing path only.
// Not paired with a LIJ1 address: the functions here need it.
__forceinline Pair006d3950 *Vec006fc060::Umove006fba60(Pair006d3950 *f, Pair006d3950 *l, Pair006d3950 *dest) {
    Unk006d30f0Tag t;
    t.c = 0;
    return (Pair006d3950 *)CopyPairs((u32 *)f, (u32 *)l, (u32 *)dest, this, Unk006fbPtrCat(), t);
}

// Not paired with a LIJ1 address: the functions here need it.
__forceinline Pair006d3950 *Vec006fc060::Umove006fbcc0(Pair006d3950 *f, Pair006d3950 *l, Pair006d3950 *dest) {
    Unk006d30f0Tag t;
    t.c = 0;
    return (Pair006d3950 *)CopyPairs2((u32 *)f, (u32 *)l, (u32 *)dest, this, Unk006fbPtrCat(), t);
}

// FUNCTION: LEGOINDY 0x006d3350
void Vec006fc060::FUN_006d3350(Iter006d3950 where, u32 n, u32 *val) {
    Pair006d3950 tmp = *(Pair006d3950 *)val;
    u32 cap = Cap();
    if (n == 0) {
    } else if (0x1fffffffu - Size() < n) {
        FUN_006d31b0();
    } else if (cap < Size() + n) {
        cap = 0x1fffffff - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < Size() + n) {
            cap = Size() + n;
        }
        Pair006d3950 *nv = (Pair006d3950 *)std::_Allocate(cap, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
        Pair006d3950 *p = nv;
        try {
            p = Umove006fba60(first, where.ptr, nv);
            p = (Pair006d3950 *)((Unk006d2f90Obj *)this)->Run((u32 *)p, n, (u32 *)&tmp);
            Umove006fba60(where.ptr, last, p);
        } catch (...) {
            operator delete(nv);
            throw;
        }
        n += Size();
        if (first) {
            operator delete(first);
        }
        end = nv + cap;
        last = nv + n;
        first = nv;
    } else if ((u32)(last - where.ptr) < n) {
        ((Unk006d30f0Obj *)this)->Run((u32 *)where.ptr, (u32 *)last, (u32 *)(where.ptr + n));
        try {
            ((Unk006d2f90Obj *)this)->Run((u32 *)last, n - (u32)(last - where.ptr), (u32 *)&tmp);
            last += n;
            FUN_006d1dc0((Pair8 *)where.ptr, (Pair8 *)(last - n), (Pair8 *)&tmp);
        } catch (...) {
            throw;
        }
    } else {
        Pair006d3950 *oldend = last;
        last = (Pair006d3950 *)((Unk006d30f0Obj *)this)->Run((u32 *)(oldend - n), (u32 *)oldend, (u32 *)last);
        CopyBackward8((Elem8_006d2ec0 *)where.ptr, (Elem8_006d2ec0 *)(oldend - n), (Elem8_006d2ec0 *)oldend);
        FUN_006d1dc0((Pair8 *)where.ptr, (Pair8 *)(where.ptr + n), (Pair8 *)&tmp);
    }
}

void FUN_006d1df0(Pair8 *first, Pair8 *last, const Pair8 *value);

Elem8_006d2ec0 *CopyBackward8b(Elem8_006d2ec0 *first, Elem8_006d2ec0 *last, Elem8_006d2ec0 *dest_end);

// FUNCTION: LEGOINDY 0x006d35b0
void Vec006fc060::FUN_006d35b0(Iter006d3950 where, u32 n, u32 *val) {
    Pair006d3950 tmp = *(Pair006d3950 *)val;
    u32 cap = Cap();
    if (n == 0) {
    } else if (0x1fffffffu - Size() < n) {
        FUN_006d3230();
    } else if (cap < Size() + n) {
        cap = 0x1fffffff - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < Size() + n) {
            cap = Size() + n;
        }
        Pair006d3950 *nv = (Pair006d3950 *)std::_Allocate(cap, (Unk006f33b0Entry *)0);
        Pair006d3950 *p = nv;
        try {
            p = Umove006fbcc0(first, where.ptr, nv);
            p = (Pair006d3950 *)((Unk006d2fd0Obj *)this)->Run((u32 *)p, n, (u32 *)&tmp);
            Umove006fbcc0(where.ptr, last, p);
        } catch (...) {
            operator delete(nv);
            throw;
        }
        n += Size();
        if (first) {
            operator delete(first);
        }
        end = nv + cap;
        last = nv + n;
        first = nv;
    } else if ((u32)(last - where.ptr) < n) {
        ((Unk006d3120Obj *)this)->Run((u32 *)where.ptr, (u32 *)last, (u32 *)(where.ptr + n));
        try {
            ((Unk006d2fd0Obj *)this)->Run((u32 *)last, n - (u32)(last - where.ptr), (u32 *)&tmp);
            last += n;
            FUN_006d1df0((Pair8 *)where.ptr, (Pair8 *)(last - n), (Pair8 *)&tmp);
        } catch (...) {
            throw;
        }
    } else {
        Pair006d3950 *oldend = last;
        last = (Pair006d3950 *)((Unk006d3120Obj *)this)->Run((u32 *)(oldend - n), (u32 *)oldend, (u32 *)last);
        CopyBackward8b((Elem8_006d2ec0 *)where.ptr, (Elem8_006d2ec0 *)(oldend - n), (Elem8_006d2ec0 *)oldend);
        FUN_006d1df0((Pair8 *)where.ptr, (Pair8 *)(where.ptr + n), (Pair8 *)&tmp);
    }
}

struct Unk_006d3810_s {
    u8 unk_00[0x4];
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    i32 field_0c; // 0xc
    Unk_006d3810_s();
};

// FUNCTION: LEGOINDY 0x006d3810
Unk_006d3810_s::Unk_006d3810_s() {
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
}

struct Unk_006d3820_s {
    u8 unk_00[0x4];
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    i32 field_0c; // 0xc
    Unk_006d3820_s();
};

// FUNCTION: LEGOINDY 0x006d3820
Unk_006d3820_s::Unk_006d3820_s() {
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
}

// FUNCTION: LEGOINDY 0x006d3830
Iter006d3950 Vec006fc060::FUN_006d3830(Iter006d3950 where, u32 *val) {
    u32 off = Size() == 0 ? 0 : where - Begin();
    FUN_006d3350(where, 1, val);
    return Begin() + off;
}

// FUNCTION: LEGOINDY 0x006d38c0
Iter006d3950 Vec006fc060::FUN_006d38c0(Iter006d3950 where, u32 *val) {
    u32 off = Size() == 0 ? 0 : where - Begin();
    FUN_006d35b0(where, 1, val);
    return Begin() + off;
}

// FUNCTION: LEGOINDY 0x006d3950
void Vec006fc060::FUN_006d3950(u32 *val) {
    if (Size() < Cap()) {
        Pair006d3950 *w = last;
        Unk006d2f90Tag t;
        t.c = 0;
        FillPairs((u32 *)w, 1, val, this, Unk006fbPtrCat(), t);
        last = w + 1;
        return;
    }
    Pair006d3950 *w = last;
    if (first > w) {
        __invalid_parameter_noinfo();
    }
    Iter006d3950 wi;
    wi.cont = this;
    wi.ptr = w;
    FUN_006d3830(wi, val);
}

// FUNCTION: LEGOINDY 0x006d39e0
void Vec006fc060::FUN_006d39e0(u32 *val) {
    if (Size() < Cap()) {
        Pair006d3950 *w = last;
        Unk006d2f90Tag t;
        t.c = 0;
        FillPairs2((u32 *)w, 1, val, this, Unk006fbPtrCat(), t);
        last = w + 1;
        return;
    }
    Pair006d3950 *w = last;
    if (first > w) {
        __invalid_parameter_noinfo();
    }
    Iter006d3950 wi;
    wi.cont = this;
    wi.ptr = w;
    FUN_006d38c0(wi, val);
}

struct POST_SHADER_PROGRAM {
    u32 vertex_shader;
    u32 pixel_shader;
    u32 pad8[2];
};

struct POST_SHADER_PROGRAM_POOL {
    POST_SHADER_PROGRAM *Allocate(void);
};

// GLOBAL: LEGOINDY 0x029dea70
extern POST_SHADER_PROGRAM_POOL PostShaderProgramPool;

// A shader cache entry: {compiled shader, its token stream}.
struct ShaderEntry006d3a70 {
    void *shader;
    const u32 *tokens;

    void *Get() const {
        if (shader) {
            return shader;
        }
        return 0;
    }
};

// GLOBAL: LEGOINDY 0x029dee98
extern std::vector<ShaderEntry006d3a70> PostVertexShaderCache;
// GLOBAL: LEGOINDY 0x029deea8
extern std::vector<ShaderEntry006d3a70> PostPixelShaderCache;

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);

extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);

// FUNCTION: LEGOINDY 0x006d3a70
i32 Unk006d3a70(i32 count, va_list shaders) {
    ShaderEntry006d3a70 vertex = {0, va_arg(shaders, const u32 *)};
    ShaderEntry006d3a70 pixel = {0, va_arg(shaders, const u32 *)};
    for (std::vector<ShaderEntry006d3a70>::iterator i = PostVertexShaderCache.begin(); i != PostVertexShaderCache.end(); ++i) {
        if (i->tokens == vertex.tokens) {
            vertex = *i;
            break;
        }
    }
    if (vertex.shader == 0) {
        PCDeviceCreateVertexShader(vertex.tokens, &vertex.shader);
        ((Vec006fc060 *)&PostVertexShaderCache)->FUN_006d3950((u32 *)&vertex);
    }
    for (std::vector<ShaderEntry006d3a70>::iterator j = PostPixelShaderCache.begin(); j != PostPixelShaderCache.end(); ++j) {
        if (j->tokens == pixel.tokens) {
            pixel = *j;
            break;
        }
    }
    if (pixel.shader == 0) {
        PCDeviceCreatePixelShader(pixel.tokens, &pixel.shader);
        ((Vec006fc060 *)&PostPixelShaderCache)->FUN_006d39e0((u32 *)&pixel);
    }
    void *vertex_shader = vertex.Get();
    if (vertex_shader == 0 || pixel.Get() == 0) {
        return 0;
    }
    POST_SHADER_PROGRAM *program = PostShaderProgramPool.Allocate();
    program->vertex_shader = (u32)vertex_shader;
    program->pixel_shader = (u32)pixel.shader;
    return (i32)program;
}
