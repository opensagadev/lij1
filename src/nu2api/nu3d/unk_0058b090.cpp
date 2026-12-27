// nu2api/nu3d/unk_0058b090.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"

// FUNCTION: LEGOINDY 0x0058afc0
static void NuPrim2DAddCLR(u32 c);

static void NuPrim2DAddUVInline(f32 u, f32 v);

void NuHeapDestroy(void *heap);

extern "C" void *NuHeapAllocAligned(void *heap, u32 size, u32 alignment);

extern "C" void NuHeapFree(void *heap, void *ptr);

class NuFmvBuffer {
  public:
    virtual ~NuFmvBuffer();
    virtual void Unlock();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *ptr);

    u8 pad04[0x10 - 4];
    void *heap; // 0x10
    i32 count;  // 0x14
};

class NuFmvStream {
  public:
    virtual void Vfn0() = 0;
    virtual bool ReOpen(char const *name);
};

struct Unk58b050Varip {
    char *ptr;
};

extern "C++" void *NuHeapCreate(Unk58b050Varip *buffer, void *buffer_end, u32 size);

struct Unk58b050 {
    char pad0[8];
    char *start;
    u32 size;
    void *heap;
    i32 f14;
    bool Init(Unk58b050Varip *buf, char *end, i32 unused);
};

// FUNCTION: LEGOINDY 0x0058b030
// 22 bytes: the current 2D prim vertex's uv. Name unproven.
static void NuPrim2DAddUVInline(f32 u, f32 v);

// FUNCTION: LEGOINDY 0x0058b050
bool Unk58b050::Init(Unk58b050Varip *buf, char *end, i32 unused) {
    f14 = 0;
    start = buf->ptr;
    u32 sz = end - buf->ptr;
    Unk58b050Varip v;
    v.ptr = start;
    size = sz;
    char *e = v.ptr + sz;
    heap = NuHeapCreate(&v, e, sz);
    return true;
}

// FUNCTION: LEGOINDY 0x0058b090
void NuFmvBuffer::Unlock() {
    NuHeapDestroy(heap);
}

// FUNCTION: LEGOINDY 0x0058b0a0
void *NuFmvBuffer::Alloc(i32 size, i32 align) {
    void *ptr = NuHeapAllocAligned(heap, size, align);
    count++;
    return ptr;
}

// FUNCTION: LEGOINDY 0x0058b0d0
void NuFmvBuffer::Free(void *ptr) {
    count--;
    NuHeapFree(heap, ptr);
}

// FUNCTION: LEGOINDY 0x0058b0f0
bool NuFmvStream::ReOpen(char const *name) {
    return false;
}

struct Unk0058b100Obj {
    virtual void Vfn0() = 0;
    virtual void Vfn1() = 0;
    virtual void Vfn2() = 0;
    virtual void Vfn3() = 0;
    virtual void Vfn4() = 0;
    virtual void Vfn5() = 0;
    virtual i32 GetState() = 0;
    i32 DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha);
};

extern nucamera_s *NuCameraCreate(void);

void NuCameraDestroy(NUCAMERA *camera);

i32 NuRndrBeginScene(i32 flags);

void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

void NuCameraSet(NUCAMERA *cam);

void NuSpecialConstAlpha(i32 enabled, f32 alpha);

void NuSpecialConstTint(i32 a, nuvec_s *b);

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

void NuRndrEndScene(void);
// GLOBAL: LEGOINDY 0x00a8f128
extern NUCAMERA g_unk00a8f128;
// GLOBAL: LEGOINDY 0x00a8f194
extern u8 g_unk00a8f194;

// FUNCTION: LEGOINDY 0x0058b100
i32 Unk0058b100Obj::DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha) {
    if (!g_unk00a8f194) {
        NUCAMERA *cam = NuCameraCreate();
        g_unk00a8f128 = *cam;
        NuCameraDestroy(cam);
        g_unk00a8f194 = 1;
    }
    i32 state = GetState();
    if (state == 1) {
        NuRndrBeginScene(1);
        NuRndrClear(0xb00, 0, 1.0f);
        NuCameraSet(&g_unk00a8f128);
        NuSpecialConstAlpha(0, 0.0f);
        NuSpecialConstTint(0, 0);
        FUN_006cc500(0x10, 7, material);
        u32 colour = (u8)(alpha * 127.0);
        colour |= (colour | ((0x7f00 | colour) << 8)) << 8;
        NuPrim2DAddUVInline(0.0f, 0.0f);
        NuPrim2DAddCLR(colour);
        f64 dy = y_scale * 112.0;
        f64 dx = x_scale * 320.0;
        NuPrim2DAddXYZ((f32)(320.0 - dx), (f32)(112.0 - dy), 0.0f);
        NuPrim2DAddUVInline(1.0f, 1.0f);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ((f32)(dx + 320.0), (f32)(dy + 112.0), 0.0f);
        NuPrimFlushCount();
        NuRndrEndScene();
    }
    return state;
}
