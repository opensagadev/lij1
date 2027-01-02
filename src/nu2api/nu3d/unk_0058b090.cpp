// nu2api/nu3d/unk_0058b090.cpp: ported from lb1.
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nufmv_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void NuHeapDestroy(void *heap);

extern "C" void *NuAllocManagerAllocateAligned(void *heap, u32 size, u32 alignment);

extern "C" void NuAllocManagerFree(void *heap, void *ptr);

struct Unk58b050Varip {
    char *ptr;
};

extern "C++" void *NuHeapCreate(Unk58b050Varip *buffer, void *buffer_end, u32 size);

// 22 bytes: the current 2D prim vertex's uv. Name unproven.
static void NuPrim2DAddUVInline(f32 u, f32 v);

bool NuFmvBuffer::Init(Unk58b050Varip *buf, char *end, i32 unused) {
    count = 0;
    start = buf->ptr;
    u32 sz = end - buf->ptr;
    Unk58b050Varip v;
    v.ptr = start;
    size = sz;
    char *e = v.ptr + sz;
    heap = NuHeapCreate(&v, e, sz);
    return true;
}

void NuFmvBuffer::Unlock() {
    NuHeapDestroy(heap);
}

void *NuFmvBuffer::Alloc(i32 size, i32 align) {
    void *ptr = NuAllocManagerAllocateAligned(heap, size, align);
    count++;
    return ptr;
}

void NuFmvBuffer::Free(void *ptr) {
    count--;
    NuAllocManagerFree(heap, ptr);
}

bool NuFmvStream::ReOpen(char const *name) {
    return false;
}

extern nucamera_s *NuCameraCreate(void);

void NuCameraDestroy(NUCAMERA *camera);

extern "C" i32 NuRndrBeginScene(i32 flags);

extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

extern "C" void NuCameraSet(NUCAMERA *cam);

void NuSpecialConstAlpha(i32 enabled, f32 alpha);

void NuSpecialConstTint(i32 a, nuvec_s *b);

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

extern "C" void NuRndrEndScene(void);
extern NUCAMERA g_unk00a8f128;
extern u8 g_unk00a8f194;

i32 NuFmvStream::DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha) {
    if (!g_unk00a8f194) {
        NUCAMERA *cam = NuCameraCreate();
        g_unk00a8f128 = *cam;
        NuCameraDestroy(cam);
        g_unk00a8f194 = 1;
    }
    i32 state = GetNextFrame();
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
