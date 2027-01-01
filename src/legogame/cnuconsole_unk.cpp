// legogame/cnuconsole_unk.cpp: ported from lb1.

#include <d3d9.h>

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern void *g_unk009cbcd8;
static char g_error_msg[0x800];
static char g_error_text[0x800];

void PCNativeErrorHook(char *msg);

struct Unk_lb1x0052e530_s {
    Unk_lb1x0052e530_s *Get();
};

struct Unk_lb1x0052e560_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
    f32 x;                              // 0x00
    f32 y;                              // 0x04
    f32 z;                              // 0x08
    f32 w;                              // 0x0c
    u32 colour;                         // 0x10
} PC_NATIVE_DEBUG_VERTEX;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
    i32 first;                          // 0x00
    i32 second;                         // 0x04
    i32 third;                          // 0x08
    i32 font_size;                      // 0x0c
    char label[128];                    // 0x10
    u32 shadow_colour;                  // 0x90
    u32 face_colour;                    // 0x94
    u32 high_colour;                    // 0x98
    u32 low_colour;                     // 0x9c
    u32 inner_colour;                   // 0xa0
} PC_NATIVE_DEBUG_HEADER;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_STATE {      // size 0x508
    u8 initialised;                         // 0x000
    u8 enabled;                             // 0x001
    u8 unknown_002[2];                      // 0x002
    i32 cursor_x;                           // 0x004
    i32 cursor_y;                           // 0x008
    i32 line_count;                         // 0x00c
    PC_NATIVE_DEBUG_HEADER header;          // 0x010
    PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
    f32 top;                                // 0x0b8
    f32 left;                               // 0x0bc
    f32 right;                              // 0x0c0
    f32 bottom;                             // 0x0c4
    PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
    i32 log_file;                           // 0x500
    u8 write_log;                           // 0x504
    u8 unknown_505[3];                      // 0x505
#ifdef __cplusplus
    PC_NATIVE_DEBUG_STATE();
    ~PC_NATIVE_DEBUG_STATE();
    void InitializeHeader();
    void UpdateGeometry();
    void Initialize();
    void Shutdown();
    PC_NATIVE_DEBUG_STATE *DebugState();
    void SetDebugEnabled(u8 value);
#endif
} PC_NATIVE_DEBUG_STATE;

struct PC_NATIVE_DEBUG_POSITION {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

#define DEBUG_RECT(vertex, left, top, right, bottom)                                                                                       \
    DebugPoint(&(vertex)[0], left, top);                                                                                                   \
    DebugPoint(&(vertex)[1], right, top);                                                                                                  \
    DebugPoint(&(vertex)[2], right, bottom);                                                                                               \
    DebugPoint(&(vertex)[3], left, top);                                                                                                   \
    DebugPoint(&(vertex)[4], right, bottom);                                                                                               \
    DebugPoint(&(vertex)[5], left, bottom)

struct PC_DEVICE_STATE_CACHE {
    void *vertex_declaration;
    void *index_buffer;
    void *vertex_buffer;
    u32 stream_stride;
    u32 stream_number;
    u32 stream_offset;
    void *textures[5];
    i32 sampler_states[8][14];
    i32 state_key;
    i32 render_states[12];
    void Invalidate();
};

void PC_DEVICE_STATE_CACHE::Invalidate() {
    vertex_declaration = (void *)-1;
    index_buffer = (void *)-1;
    vertex_buffer = (void *)-1;
    stream_stride = (u32)-1;
    stream_number = (u32)-1;
    stream_offset = (u32)-1;
    for (i32 stage = 0; stage < 5; ++stage) {
        textures[stage] = (void *)-1;
    }
    for (i32 index = 0; index < 8 * 14; ++index) {
        sampler_states[0][index] = -1;
    }
    state_key = -1;
    render_states[0] = -1;
    render_states[1] = -1;
    render_states[2] = -1;
    render_states[3] = -1;
    render_states[4] = -1;
    render_states[5] = -1;
    render_states[6] = -1;
    render_states[7] = -1;
    render_states[8] = -1;
    render_states[9] = -1;
    render_states[10] = -1;
    render_states[11] = -1;
}

static __declspec(noinline) void Unk_00527ef0(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

// Keeps Unk_00527ef0 alive and static; its callers are not known.
void Unk_InlineUser_00527ef0(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    Unk_00527ef0(out, x, y, z, w);
}

extern i32 g_unk009cbcd0;

struct Unk_00527f10_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_00527f10_s::Get() {
    return value;
}

struct Unk_00527f20_s {
    u8 unk_00[0x178];
    i32 value; // 0x178
    i32 *Get();
};

i32 *Unk_00527f20_s::Get() {
    return &value;
}

struct Unk_00527f30_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_00527f30_s::Get() {
    return value;
}

extern i32 PCDeviceHardwareVertexProcessingPC;

i32 Unk_00527f40(void) {
    return PCDeviceHardwareVertexProcessingPC;
}

void *Unk_00527f50(void) {
    return g_unk009cbcd8;
}

extern i32 g_unk009cbcd4;

i32 Unk_00527f60(void) {
    return g_unk009cbcd4;
}

i32 GetUnk009cbcd0() {
    return g_unk009cbcd0;
}

void Unk_00527f80(void) {
}

i32 FUN_00527f90() {
    return g_unk009cbcd8 == 0;
}

extern "C" CD3DCoreGrab PCDeviceBackend;
extern PC_DEVICE_STATE_CACHE g_unk009d1d50_cache;

extern "C" void PCDeviceBeginScene() {
    g_unk009d1d50_cache.Invalidate();
    PCDeviceBackend.FUN_00526530();
}

void Unk_00527fc0(void) {
}

extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->Clear(count, (const D3DRECT *)rectangles, flags, colour, depth, stencil);
}

extern "C" void PCDeviceColorFill(IDirect3DSurface9 *surface, const RECT *rect, u32 colour) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ColorFill(surface, rect, colour);
}

extern "C" void PCDeviceCreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *parameters, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->CreateAdditionalSwapChain(parameters, swap_chain);
}

extern "C" void PCDeviceCreateCubeTexture(u32 edge_length, u32 levels, u32 usage, i32 format, i32 pool, void **texture, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateCubeTexture(edge_length, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DCubeTexture9 **)texture, shared);
}

// does not compile yet: C2061: syntax error : identifier 'PC_TEXTURE_RESOURCE'
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->CreateDepthStencilSurface(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)multisample, quality,
                                                           discard, (IDirect3DSurface9 **)surface, shared_handle);
}

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, HANDLE *shared_handle) {
    extern i32 PCDeviceLastResult;
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult =
        device->CreateIndexBuffer(size, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DIndexBuffer9 **)resource, shared_handle);
}

extern "C" void PCDeviceCreateOffscreenPlainSurface(u32 width, u32 height, i32 format, i32 pool, void **surface, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateOffscreenPlainSurface(width, height, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DSurface9 **)surface, shared);
}

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateTexture(width, height, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DTexture9 **)texture, NULL);
}

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource) {
    extern i32 PCDeviceLastResult;
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateVertexBuffer(size, usage, vertex_format, (D3DPOOL)pool, (IDirect3DVertexBuffer9 **)resource, NULL);
}

void Unk_005282c0(void) {
}

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count) {
    IDirect3DDevice9 *device;
    extern i32 PCDeviceLastResult;
    extern i32 g_unk009cc480;
    device = (IDirect3DDevice9 *)g_unk009cbcd8;
    ++g_unk009cc480;
    PCDeviceLastResult =
        device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)type, base_vertex, minimum_vertex, vertex_count, start_index, primitive_count);
}

extern "C" void PCDeviceDrawIndexedPrimitiveUPPc(i32 type, u32 minimum_vertex, u32 vertex_count, u32 primitive_count, const void *indices,
                                                 i32 index_format, const void *vertices, u32 stride) {
    extern i32 g_unk009cc488;
    extern void *g_unk009d1d54;
    extern void *g_unk009d1d58;
    extern i32 PCDeviceLastResult;
    ++g_unk009cc488;
    g_unk009d1d58 = NULL;
    g_unk009d1d54 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)type, minimum_vertex, vertex_count, primitive_count, indices,
                                                        (D3DFORMAT)index_format, vertices, stride);
}

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride) {
    extern i32 g_unk009cc484;
    extern void *g_unk009d1d54;
    extern void *g_unk009d1d58;
    extern i32 PCDeviceLastResult;
    ++g_unk009cc484;
    g_unk009d1d58 = NULL;
    g_unk009d1d54 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->DrawPrimitiveUP((D3DPRIMITIVETYPE)type, count, vertices, stride);
}

void Unk_005283e0(void) {
}

void Unk_005283f0(void) {
}

void FUN_00528400() {
    PCDeviceBackend.FUN_00523480();
}

extern "C" void PCDeviceEndStateBlock(IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->EndStateBlock(block);
}

extern "C" void PCDeviceEvictManagedResources() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->EvictManagedResources();
}

extern "C" i32 PCDeviceGetAvailableTextureMem() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetAvailableTextureMem();
    return 0;
}

extern "C" void PCDeviceGetClipPlane(u32 index, f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetClipPlane(index, plane);
}

extern "C" void PCDeviceGetClipStatus(D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetClipStatus(status);
}

extern "C" void PCDeviceGetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *parameters) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetCreationParameters(parameters);
}

extern "C" void PCDeviceGetCurrentTexturePalette(u32 *palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetCurrentTexturePalette(palette);
}

extern "C" void PCDeviceGetDepthStencilSurface(IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetDepthStencilSurface(surface);
}

extern "C" HRESULT PCDeviceCheckFormat(i32 format, i32 resource_type, u32 usage) {
    D3DCAPS9 caps;
    D3DDISPLAYMODE mode;
    ((IDirect3DDevice9 *)g_unk009cbcd8)->GetDeviceCaps(&caps);
    ((IDirect3D9 *)g_unk009cbcd4)->GetAdapterDisplayMode(caps.AdapterOrdinal, &mode);
    return ((IDirect3D9 *)g_unk009cbcd4)
        ->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format, usage, (D3DRESOURCETYPE)resource_type, (D3DFORMAT)format);
}

extern "C" void PCDeviceGetDisplayMode(u32 swap_chain, D3DDISPLAYMODE *mode) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetDisplayMode(swap_chain, mode);
}

extern "C" void PCDeviceGetFrontBufferData(u32 swap_chain, IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetFrontBufferData(swap_chain, surface);
}

extern "C" void PCDeviceGetFVFPc(u32 *fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetFVF((DWORD *)fvf);
}

extern "C" void PCDeviceGetIndices(IDirect3DIndexBuffer9 **indices) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetIndices(indices);
}

extern "C" void PCDeviceGetLight(u32 index, D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetLight(index, light);
}

extern "C" void PCDeviceGetLightEnable(u32 index, BOOL *enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetLightEnable(index, enable);
}

extern "C" void PCDeviceGetMaterial(D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetMaterial(material);
}

f32 FUN_00528660(void) {
    return 0.0f;
}

extern "C" i32 PCDeviceGetNumberOfSwapChains() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetNumberOfSwapChains();
    return 0;
}

extern "C" void PCDeviceGetPaletteEntries(u32 palette, PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceGetPixelShader(IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShader(shader);
}

extern "C" void PCDeviceGetPixelShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantI(start, data, count);
}

extern "C" void PCDeviceGetRasterStatus(u32 swap_chain, D3DRASTER_STATUS *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRasterStatus(swap_chain, status);
}

extern "C" void PCDeviceGetRenderState(u32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderState((D3DRENDERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetRenderTarget(u32 index, IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderTarget(index, surface);
}

extern "C" void PCDeviceGetRenderTargetData(IDirect3DSurface9 *target, IDirect3DSurface9 *dest) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderTargetData(target, dest);
}

extern "C" void PCDeviceGetSamplerState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetScissorRect(RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetScissorRect(rect);
}

extern "C" i32 PCDeviceGetSoftwareVertexProcessing() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSoftwareVertexProcessing();
    return 0;
}

extern "C" void PCDeviceGetStreamSource(u32 stream, void **buffer, u32 *offset, u32 *stride) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetStreamSource(stream, (IDirect3DVertexBuffer9 **)buffer, offset, stride);
}

extern "C" void PCDeviceGetStreamSourceFreq(u32 stream, u32 *setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetStreamSourceFreq(stream, setting);
}

extern "C" void PCDeviceGetSwapChain(u32 index, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSwapChain(index, swap_chain);
}

extern "C" void PCDeviceGetTexture(u32 stage, IDirect3DBaseTexture9 **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTexture(stage, texture);
}

extern "C" void PCDeviceGetTextureStageState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTransform(state, matrix);
}

extern "C" void PCDeviceGetVertexDeclaration(IDirect3DVertexDeclaration9 **declaration) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexDeclaration(declaration);
}

extern "C" void PCDeviceGetVertexShader(IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShader(shader);
}

extern "C" void PCDeviceGetVertexShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantI(start, data, count);
}

extern PC_VIEWPORT g_unk009cbe48;

extern "C" void NuPs2GetViewport(PC_VIEWPORT *viewport) {
    if (viewport != NULL) {
        viewport->x = g_unk009cbe48.x;
        viewport->y = g_unk009cbe48.y;
        viewport->width = g_unk009cbe48.width;
        viewport->height = g_unk009cbe48.height;
        memcpy(&viewport->min_z, &g_unk009cbe48.min_z, sizeof(viewport->min_z));
        memcpy(&viewport->max_z, &g_unk009cbe48.max_z, sizeof(viewport->max_z));
    }
}

extern "C" void PCDeviceLightEnable(u32 index, i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->LightEnable(index, enable);
}

extern "C" void PCDeviceMultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->MultiplyTransform(state, matrix);
}

extern "C" void PCDeviceProcessVertices(u32 source_start, u32 destination_index, u32 vertex_count, void *destination, void *declaration,
                                        u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ProcessVertices(source_start, destination_index, vertex_count, (IDirect3DVertexBuffer9 *)destination,
                                                 (IDirect3DVertexDeclaration9 *)declaration, flags);
}

extern "C" void PCDeviceSetClipPlane(u32 index, const f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetClipPlane(index, plane);
}

extern "C" void PCDeviceSetClipStatus(const D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetClipStatus(status);
}

extern "C" void PCDeviceSetCurrentTexturePalette(u32 palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetCurrentTexturePalette(palette);
}

extern "C" void PCDeviceSetCursorPositionEx(i32 x, i32 y, u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetCursorPosition(x, y, flags);
}

extern "C" void PCDeviceSetCursorProperties(u32 x_hot_spot, u32 y_hot_spot, IDirect3DSurface9 *bitmap) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetCursorProperties(x_hot_spot, y_hot_spot, bitmap);
}

extern "C" void PCDeviceSetDepthStencilSurface(IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetDepthStencilSurface(surface);
}

extern "C" void PCDeviceSetDialogBoxMode(i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetDialogBoxMode(enable);
}

extern "C" void PCDeviceSetLight(u32 index, const D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetLight(index, light);
}

extern "C" void PCDeviceSetMaterial(const D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetMaterial(material);
}

// does not compile yet: C2065: 'PCDeviceStateCacheEnabled' : undeclared
// identifier
extern "C" void PCDeviceSetRenderState(i32 state, u32 value) {
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 g_unk009d1f3c;
    extern i32 g_unk009d1f40[];
    extern i32 PCDeviceLastResult;
    i16 cache_index;

    if (PCDeviceStateCacheEnabled != 0) {
        switch (state) {
            case D3DRS_COLORWRITEENABLE:
                cache_index = 0;
                break;
            case D3DRS_COLORWRITEENABLE1:
                cache_index = 1;
                break;
            case D3DRS_COLORWRITEENABLE2:
                cache_index = 2;
                break;
            case D3DRS_COLORWRITEENABLE3:
                cache_index = 3;
                break;
            case D3DRS_ZENABLE:
                cache_index = 4;
                break;
            case D3DRS_ZWRITEENABLE:
                cache_index = 5;
                break;
            case D3DRS_ZFUNC:
                cache_index = 6;
                break;
            case D3DRS_CULLMODE:
                cache_index = 7;
                break;
            case D3DRS_ALPHATESTENABLE:
                cache_index = 8;
                break;
            case D3DRS_ALPHABLENDENABLE:
                cache_index = 9;
                break;
            case D3DRS_SRCBLEND:
                cache_index = 10;
                break;
            case D3DRS_DESTBLEND:
                cache_index = 11;
                break;
            default:
                goto submit;
        }
        if ((u32)g_unk009d1f40[cache_index] == value) {
            return;
        }
        g_unk009d1f40[cache_index] = (i32)value;
    }

submit:
    g_unk009d1f3c = -1;
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetRenderState((D3DRENDERSTATETYPE)state, value);
}

// does not compile yet: C2065: 'PCDeviceSamplerInvalidation' : undeclared
// identifier
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value) {
    extern i32 PCDeviceSamplerInvalidation[][2];
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 g_unk009d1d7c[8][14];
    extern i32 PCDeviceLastResult;
    PCDeviceSamplerInvalidation[stage][0] = -1;
    PCDeviceSamplerInvalidation[stage][1] = -1;
    if (PCDeviceStateCacheEnabled != 0 && stage < 8 && state < 14 && state != 4) {
        if ((u32)g_unk009d1d7c[stage][state] == value) {
            return;
        }
        g_unk009d1d7c[stage][state] = (i32)value;
    }
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, value);
}

extern "C" void PCDeviceSetScissorRect(const RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetScissorRect(rect);
}

// does not compile yet: C2061: syntax error : identifier 'PC_BUFFER_RESOURCE'
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride) {
    extern u8 PCDeviceStateCacheEnabled;
    extern void *g_unk009d1d58;
    extern u32 g_unk009d1d5c;
    extern u32 g_unk009d1d60;
    extern u32 g_unk009d1d64;
    extern i32 PCDeviceLastResult;
    if (PCDeviceStateCacheEnabled != 0) {
        if (g_unk009d1d58 == buffer && g_unk009d1d5c == stride && g_unk009d1d60 == stream && g_unk009d1d64 == offset) {
            return;
        }
        g_unk009d1d58 = buffer;
        g_unk009d1d60 = stream;
        g_unk009d1d5c = stride;
        g_unk009d1d64 = offset;
    }
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetStreamSource(stream, (IDirect3DVertexBuffer9 *)buffer, offset, stride);
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture) {
    extern u8 PCDeviceStateCacheEnabled;
    extern void *g_unk009d1d68[];
    extern i32 PCDeviceLastResult;
    if (PCDeviceStateCacheEnabled != 0 && stage < 5) {
        if (g_unk009d1d68[stage] == texture) {
            return;
        }
        g_unk009d1d68[stage] = texture;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetTexture(stage, (IDirect3DBaseTexture9 *)texture);
}

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);

extern "C" void NuVpSubmit(const void *viewport) {
    if (viewport != NULL) {
        PCDeviceBackend.FUN_00523b40(viewport);
    }
}

extern "C" i32 PCDeviceShowCursor(i32 show) {
    extern i32 PCDeviceLastResult;
    if (g_unk009cbcd8 != NULL) {
        NudxFw_D3DBeginCriticalSection();
        IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
        PCDeviceLastResult = device->ShowCursor(show);
        NudxFw_D3DEndCriticalSection();
    }
    return 0;
}

extern "C" i32 PCDeviceTestCooperativeLevel() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    return device->TestCooperativeLevel();
}

extern "C" void PCDeviceUpdateSurface(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const POINT *dst_point) {
    extern i32 PCDeviceLastResult;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->UpdateSurface(src, src_rect, dst, dst_point);
}

extern "C" void PCDeviceUpdateTexture(IDirect3DBaseTexture9 *src, IDirect3DBaseTexture9 *dst) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->UpdateTexture(src, dst);
}

extern "C" void PCDeviceValidateDevice(DWORD *passes) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ValidateDevice(passes);
}

struct Unk_VtObj {
    struct Unk_Vt *vt;
};

struct Unk_Vt {
    char pad[0x30];
    i32(__stdcall *fn)(Unk_VtObj *);
};

struct Unk_Vt2 {
    char pad[0x2c];
    i32(__stdcall *fn)(void *, i32, i32, i32, i32);
};

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};

extern i32 PCDeviceLastResult;
extern i32 g_unk009d1d50;
extern void *g_unk009d1d54;
extern i32 g_unk009cc47c;
extern u8 PCDeviceStateCacheEnabled;

extern "C" void PCDeviceSetNPatchMode(f32 segments) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetNPatchMode(segments);
}

extern "C" void PCDeviceSetPaletteEntries(u32 palette, const PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetPixelShader(shader);
}

extern "C" void PCDeviceSetPixelShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetSoftwareVertexProcessing(software);
}

extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexShader(shader);
}

extern "C" void PCDeviceSetVertexShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexShaderConstantB(start, data, count);
}

extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetCursorPosition(x, y, 0);
    return 0;
}

extern "C" void PCDeviceCreatePixelShader(const DWORD *function, IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreatePixelShader(function, shader);
}

extern "C" void PCDeviceCreateQuery(D3DQUERYTYPE type, IDirect3DQuery9 **query) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateQuery(type, query);
}

extern "C" void PCDeviceCreateStateBlock(D3DSTATEBLOCKTYPE type, IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateStateBlock(type, block);
}

extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateVertexDeclaration(elements, decl);
}

extern "C" void PCDeviceCreateVertexShader(const DWORD *function, IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateVertexShader(function, shader);
}

extern "C" void PCDeviceCreateVolumeTexture(u32 width, u32 height, u32 depth, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateVolumeTexture(width, height, depth, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
                                                     (IDirect3DVolumeTexture9 **)texture, NULL);
}

extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetStreamSourceFreq(stream, setting);
}

extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetTransform(state, matrix);
}

extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d50 = 0;
    PCDeviceLastResult = device->SetFVF(fvf);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetPixelShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetPixelShaderConstantIPc(u32 start, const i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetPixelShaderConstantI(start, data, count);
}

extern "C" void PCDeviceSetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetTextureStageState(stage, type, value);
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetVertexShaderConstantI(u32 reg, const i32 *data, u32 count) {
    extern i32 PCDeviceLastResult;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexShaderConstantI(reg, data, count);
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009cc47c++;
    PCDeviceLastResult = device->DrawPrimitive(type, start, count);
}

extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
    if (PCDeviceStateCacheEnabled) {
        if (g_unk009d1d54 == indices) {
            return;
        }
        g_unk009d1d54 = indices;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetIndices(indices);
}

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
    if (PCDeviceStateCacheEnabled) {
        if ((IDirect3DVertexDeclaration9 *)g_unk009d1d50 == decl) {
            return;
        }
        g_unk009d1d50 = (i32)decl;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexDeclaration(decl);
}

extern "C" {
    PC_NATIVE_DEBUG_STATE PCNativeWarningDebugState;
}
