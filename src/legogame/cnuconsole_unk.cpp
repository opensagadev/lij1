// legogame/cnuconsole_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
extern HWND g_hwnd_ad4ea4;
// GLOBAL: LEGOINDY 0x009cbcd8
extern void *g_unk009cbcd8;
static char g_error_msg[0x800];
static char g_error_text[0x800];

void Unk_005265b0(char *msg);

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);

extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT hr);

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

extern char PCNativeDebugFormatBuffer[];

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

// FUNCTION: LEGOINDY 0x00527e70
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

// FUNCTION: LEGOINDY 0x00527ef0
static __declspec(noinline) void Unk_00527ef0(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

// Keeps Unk_00527ef0 alive and static; its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_00527ef0(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    Unk_00527ef0(out, x, y, z, w);
}

// GLOBAL: LEGOINDY 0x009cbcd0
extern i32 g_unk009cbcd0;

struct Unk_00527f10_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00527f10
i32 Unk_00527f10_s::Get() {
    return value;
}

struct Unk_00527f20_s {
    u8 unk_00[0x178];
    i32 value; // 0x178
    i32 *Get();
};

// FUNCTION: LEGOINDY 0x00527f20
i32 *Unk_00527f20_s::Get() {
    return &value;
}

struct Unk_00527f30_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00527f30
i32 Unk_00527f30_s::Get() {
    return value;
}

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// FUNCTION: LEGOINDY 0x00527f40
i32 Unk_00527f40(void) {
    return g_unk009cc4c4;
}

// FUNCTION: LEGOINDY 0x00527f50
void *Unk_00527f50(void) {
    return g_unk009cbcd8;
}

// GLOBAL: LEGOINDY 0x009cbcd4
extern i32 g_unk009cbcd4;

// FUNCTION: LEGOINDY 0x00527f60
i32 Unk_00527f60(void) {
    return g_unk009cbcd4;
}

// FUNCTION: LEGOINDY 0x00527f70
i32 GetUnk009cbcd0() {
    return g_unk009cbcd0;
}

// FUNCTION: LEGOINDY 0x00527f80
void Unk_00527f80(void) {
}

// FUNCTION: LEGOINDY 0x00527f90
i32 FUN_00527f90() {
    return g_unk009cbcd8 == 0;
}

// GLOBAL: LEGOINDY 0x009cbcd0
extern CD3DCoreGrab g_d3dCoreGrab;
// GLOBAL: LEGOINDY 0x009d1d50
extern PC_DEVICE_STATE_CACHE g_unk009d1d50_cache;

// FUNCTION: LEGOINDY 0x00527fa0
void FUN_00527fa0() {
    g_unk009d1d50_cache.Invalidate();
    g_d3dCoreGrab.FUN_00526530();
}

// FUNCTION: LEGOINDY 0x00527fc0
void Unk_00527fc0(void) {
}

// FUNCTION: LEGOINDY 0x00527fd0
extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->Clear(count, (const D3DRECT *)rectangles, flags, colour, depth, stencil);
}

// FUNCTION: LEGOINDY 0x00528010
extern "C" void PCDeviceColorFill(IDirect3DSurface9 *surface, const RECT *rect, u32 colour) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->ColorFill(surface, rect, colour);
}

// FUNCTION: LEGOINDY 0x00528040
extern "C" void PCDeviceCreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *parameters, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->CreateAdditionalSwapChain(parameters, swap_chain);
}

// FUNCTION: LEGOINDY 0x00528060
extern "C" void PCDeviceCreateCubeTexture(u32 edge_length, u32 levels, u32 usage, i32 format, i32 pool, void **texture, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 =
        device->CreateCubeTexture(edge_length, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DCubeTexture9 **)texture, shared);
}

// does not compile yet: C2061: syntax error : identifier 'PC_TEXTURE_RESOURCE'
// FUNCTION: LEGOINDY 0x005280a0
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->CreateDepthStencilSurface(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)multisample, quality, discard,
                                                      (IDirect3DSurface9 **)surface, shared_handle);
}

// FUNCTION: LEGOINDY 0x005280e0
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, HANDLE *shared_handle) {
    extern i32 g_unk009cc4c4;
    extern i32 g_unk009d1d48;
    if (g_unk009cc4c4 == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 =
        device->CreateIndexBuffer(size, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DIndexBuffer9 **)resource, shared_handle);
}

// FUNCTION: LEGOINDY 0x00528120
extern "C" void PCDeviceCreateOffscreenPlainSurface(u32 width, u32 height, i32 format, i32 pool, void **surface, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 =
        device->CreateOffscreenPlainSurface(width, height, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DSurface9 **)surface, shared);
}

// FUNCTION: LEGOINDY 0x005281c0
extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 =
        device->CreateTexture(width, height, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DTexture9 **)texture, NULL);
}

// FUNCTION: LEGOINDY 0x00528200
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource) {
    extern i32 g_unk009cc4c4;
    extern i32 g_unk009d1d48;
    if (g_unk009cc4c4 == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateVertexBuffer(size, usage, vertex_format, (D3DPOOL)pool, (IDirect3DVertexBuffer9 **)resource, NULL);
}

// FUNCTION: LEGOINDY 0x005282c0
void Unk_005282c0(void) {
}

// FUNCTION: LEGOINDY 0x005282d0
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count) {
    IDirect3DDevice9 *device;
    extern i32 g_unk009d1d48;
    extern i32 g_unk009cc480;
    device = (IDirect3DDevice9 *)g_unk009cbcd8;
    ++g_unk009cc480;
    g_unk009d1d48 =
        device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)type, base_vertex, minimum_vertex, vertex_count, start_index, primitive_count);
}

// FUNCTION: LEGOINDY 0x00528310
extern "C" void PCDeviceDrawIndexedPrimitiveUPPc(i32 type, u32 minimum_vertex, u32 vertex_count, u32 primitive_count, const void *indices,
                                                 i32 index_format, const void *vertices, u32 stride) {
    extern i32 g_unk009cc488;
    extern void *g_unk009d1d54;
    extern void *g_unk009d1d58;
    extern i32 g_unk009d1d48;
    ++g_unk009cc488;
    g_unk009d1d58 = NULL;
    g_unk009d1d54 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)type, minimum_vertex, vertex_count, primitive_count, indices,
                                                   (D3DFORMAT)index_format, vertices, stride);
}

// FUNCTION: LEGOINDY 0x005283a0
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride) {
    extern i32 g_unk009cc484;
    extern void *g_unk009d1d54;
    extern void *g_unk009d1d58;
    extern i32 g_unk009d1d48;
    ++g_unk009cc484;
    g_unk009d1d58 = NULL;
    g_unk009d1d54 = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->DrawPrimitiveUP((D3DPRIMITIVETYPE)type, count, vertices, stride);
}

// FUNCTION: LEGOINDY 0x005283e0
void Unk_005283e0(void) {
}

// FUNCTION: LEGOINDY 0x005283f0
void Unk_005283f0(void) {
}

// FUNCTION: LEGOINDY 0x00528400
void FUN_00528400() {
    g_d3dCoreGrab.FUN_00523480();
}

// FUNCTION: LEGOINDY 0x00528410
extern "C" void PCDeviceEndStateBlock(IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->EndStateBlock(block);
}

// FUNCTION: LEGOINDY 0x00528430
extern "C" void PCDeviceEvictManagedResources() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->EvictManagedResources();
}

// FUNCTION: LEGOINDY 0x00528450
extern "C" i32 PCDeviceGetAvailableTextureMem() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetAvailableTextureMem();
    return 0;
}

// FUNCTION: LEGOINDY 0x00528470
extern "C" void PCDeviceGetClipPlane(u32 index, f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetClipPlane(index, plane);
}

// FUNCTION: LEGOINDY 0x00528490
extern "C" void PCDeviceGetClipStatus(D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetClipStatus(status);
}

// FUNCTION: LEGOINDY 0x005284b0
extern "C" void PCDeviceGetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *parameters) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetCreationParameters(parameters);
}

// FUNCTION: LEGOINDY 0x005284d0
extern "C" void PCDeviceGetCurrentTexturePalette(u32 *palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetCurrentTexturePalette((UINT *)palette);
}

// FUNCTION: LEGOINDY 0x005284f0
extern "C" void PCDeviceGetDepthStencilSurface(IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetDepthStencilSurface(surface);
}

// FUNCTION: LEGOINDY 0x00528510
extern "C" HRESULT PCDeviceCheckFormat(i32 format, i32 resource_type, u32 usage) {
    D3DCAPS9 caps;
    D3DDISPLAYMODE mode;
    ((IDirect3DDevice9 *)g_unk009cbcd8)->GetDeviceCaps(&caps);
    ((IDirect3D9 *)g_unk009cbcd4)->GetAdapterDisplayMode(caps.AdapterOrdinal, &mode);
    return ((IDirect3D9 *)g_unk009cbcd4)
        ->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format, usage, (D3DRESOURCETYPE)resource_type, (D3DFORMAT)format);
}

// FUNCTION: LEGOINDY 0x00528580
extern "C" void PCDeviceGetDisplayMode(u32 swap_chain, D3DDISPLAYMODE *mode) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetDisplayMode(swap_chain, mode);
}

// FUNCTION: LEGOINDY 0x005285a0
extern "C" void PCDeviceGetFrontBufferData(u32 swap_chain, IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetFrontBufferData(swap_chain, surface);
}

// FUNCTION: LEGOINDY 0x005285c0
extern "C" void PCDeviceGetFVFPc(u32 *fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetFVF((DWORD *)fvf);
}

// FUNCTION: LEGOINDY 0x005285e0
extern "C" void PCDeviceGetIndices(IDirect3DIndexBuffer9 **indices) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetIndices(indices);
}

// FUNCTION: LEGOINDY 0x00528600
extern "C" void PCDeviceGetLight(u32 index, D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetLight(index, light);
}

// FUNCTION: LEGOINDY 0x00528620
extern "C" void PCDeviceGetLightEnable(u32 index, BOOL *enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetLightEnable(index, enable);
}

// FUNCTION: LEGOINDY 0x00528640
extern "C" void PCDeviceGetMaterial(D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetMaterial(material);
}

// FUNCTION: LEGOINDY 0x00528660
f32 FUN_00528660(void) {
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00528670
extern "C" i32 PCDeviceGetNumberOfSwapChains() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetNumberOfSwapChains();
    return 0;
}

// FUNCTION: LEGOINDY 0x00528690
extern "C" void PCDeviceGetPaletteEntries(u32 palette, PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetPaletteEntries(palette, entries);
}

// FUNCTION: LEGOINDY 0x005286b0
extern "C" void PCDeviceGetPixelShader(IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetPixelShader(shader);
}

// FUNCTION: LEGOINDY 0x005286d0
extern "C" void PCDeviceGetPixelShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetPixelShaderConstantB(start, data, count);
}

// FUNCTION: LEGOINDY 0x00528700
extern "C" void PCDeviceGetPixelShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetPixelShaderConstantF(start, data, count);
}

// FUNCTION: LEGOINDY 0x00528730
extern "C" void PCDeviceGetPixelShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetPixelShaderConstantI(start, (int *)data, count);
}

// FUNCTION: LEGOINDY 0x00528760
extern "C" void PCDeviceGetRasterStatus(u32 swap_chain, D3DRASTER_STATUS *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetRasterStatus(swap_chain, status);
}

// FUNCTION: LEGOINDY 0x00528780
extern "C" void PCDeviceGetRenderState(u32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetRenderState((D3DRENDERSTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOINDY 0x005287a0
extern "C" void PCDeviceGetRenderTarget(u32 index, IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetRenderTarget(index, surface);
}

// FUNCTION: LEGOINDY 0x005287c0
extern "C" void PCDeviceGetRenderTargetData(IDirect3DSurface9 *target, IDirect3DSurface9 *dest) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetRenderTargetData(target, dest);
}

// FUNCTION: LEGOINDY 0x005287e0
extern "C" void PCDeviceGetSamplerState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOINDY 0x00528810
extern "C" void PCDeviceGetScissorRect(RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetScissorRect(rect);
}

// FUNCTION: LEGOINDY 0x00528830
extern "C" i32 PCDeviceGetSoftwareVertexProcessing() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetSoftwareVertexProcessing();
    return 0;
}

// FUNCTION: LEGOINDY 0x00528850
extern "C" void PCDeviceGetStreamSource(u32 stream, void **buffer, u32 *offset, u32 *stride) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetStreamSource(stream, (IDirect3DVertexBuffer9 **)buffer, offset, stride);
}

// FUNCTION: LEGOINDY 0x00528880
extern "C" void PCDeviceGetStreamSourceFreq(u32 stream, u32 *setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetStreamSourceFreq(stream, (UINT *)setting);
}

// FUNCTION: LEGOINDY 0x005288a0
extern "C" void PCDeviceGetSwapChain(u32 index, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetSwapChain(index, swap_chain);
}

// FUNCTION: LEGOINDY 0x005288c0
extern "C" void PCDeviceGetTexture(u32 stage, IDirect3DBaseTexture9 **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetTexture(stage, texture);
}

// FUNCTION: LEGOINDY 0x005288e0
extern "C" void PCDeviceGetTextureStageState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOINDY 0x00528910
extern "C" void PCDeviceGetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetTransform(state, matrix);
}

// FUNCTION: LEGOINDY 0x00528930
extern "C" void PCDeviceGetVertexDeclaration(IDirect3DVertexDeclaration9 **declaration) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetVertexDeclaration(declaration);
}

// FUNCTION: LEGOINDY 0x00528950
extern "C" void PCDeviceGetVertexShader(IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetVertexShader(shader);
}

// FUNCTION: LEGOINDY 0x00528970
extern "C" void PCDeviceGetVertexShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetVertexShaderConstantB(start, data, count);
}

// FUNCTION: LEGOINDY 0x005289a0
extern "C" void PCDeviceGetVertexShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetVertexShaderConstantF(start, data, count);
}

// FUNCTION: LEGOINDY 0x005289d0
extern "C" void PCDeviceGetVertexShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->GetVertexShaderConstantI(start, (int *)data, count);
}

// GLOBAL: LEGOINDY 0x009cbe48
extern PC_VIEWPORT g_unk009cbe48;

// FUNCTION: LEGOINDY 0x00528a00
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

// FUNCTION: LEGOINDY 0x00528a40
extern "C" void PCDeviceLightEnable(u32 index, i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->LightEnable(index, enable);
}

// FUNCTION: LEGOINDY 0x00528a60
extern "C" void PCDeviceMultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->MultiplyTransform(state, matrix);
}

// FUNCTION: LEGOINDY 0x00528a80
extern "C" void PCDeviceProcessVertices(u32 source_start, u32 destination_index, u32 vertex_count, void *destination, void *declaration,
                                        u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->ProcessVertices(source_start, destination_index, vertex_count, (IDirect3DVertexBuffer9 *)destination,
                                            (IDirect3DVertexDeclaration9 *)declaration, flags);
}

// FUNCTION: LEGOINDY 0x00528ac0
extern "C" void PCDeviceSetClipPlane(u32 index, const f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetClipPlane(index, plane);
}

// FUNCTION: LEGOINDY 0x00528ae0
extern "C" void PCDeviceSetClipStatus(const D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetClipStatus(status);
}

// FUNCTION: LEGOINDY 0x00528b00
extern "C" void PCDeviceSetCurrentTexturePalette(u32 palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetCurrentTexturePalette(palette);
}

// FUNCTION: LEGOINDY 0x00528b20
extern "C" void PCDeviceSetCursorPositionEx(i32 x, i32 y, u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetCursorPosition(x, y, flags);
}

// FUNCTION: LEGOINDY 0x00528b40
extern "C" void PCDeviceSetCursorProperties(u32 x_hot_spot, u32 y_hot_spot, IDirect3DSurface9 *bitmap) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetCursorProperties(x_hot_spot, y_hot_spot, bitmap);
}

// FUNCTION: LEGOINDY 0x00528b70
extern "C" void PCDeviceSetDepthStencilSurface(IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetDepthStencilSurface(surface);
}

// FUNCTION: LEGOINDY 0x00528b90
extern "C" void PCDeviceSetDialogBoxMode(i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetDialogBoxMode(enable);
}

// FUNCTION: LEGOINDY 0x00528c20
extern "C" void PCDeviceSetLight(u32 index, const D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetLight(index, light);
}

// FUNCTION: LEGOINDY 0x00528c40
extern "C" void PCDeviceSetMaterial(const D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetMaterial(material);
}

// does not compile yet: C2065: 'PCDeviceStateCacheEnabled' : undeclared
// identifier
// FUNCTION: LEGOINDY 0x00528d50
extern "C" void PCDeviceSetRenderState(i32 state, u32 value) {
    extern u8 g_unk00922a14;
    extern i32 g_unk009d1f3c;
    extern i32 g_unk009d1f40[];
    extern i32 g_unk009d1d48;
    i16 cache_index;

    if (g_unk00922a14 != 0) {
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
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetRenderState((D3DRENDERSTATETYPE)state, value);
}

// does not compile yet: C2065: 'PCDeviceSamplerInvalidation' : undeclared
// identifier
// FUNCTION: LEGOINDY 0x00528ef0
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value) {
    extern i32 g_unk00b09748[][2];
    extern u8 g_unk00922a14;
    extern i32 g_unk009d1d7c[8][14];
    extern i32 g_unk009d1d48;
    g_unk00b09748[stage][0] = -1;
    g_unk00b09748[stage][1] = -1;
    if (g_unk00922a14 != 0 && stage < 8 && state < 14 && state != 4) {
        if ((u32)g_unk009d1d7c[stage][state] == value) {
            return;
        }
        g_unk009d1d7c[stage][state] = (i32)value;
    }
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, value);
}

// FUNCTION: LEGOINDY 0x00528f60
extern "C" void PCDeviceSetScissorRect(const RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetScissorRect(rect);
}

// does not compile yet: C2061: syntax error : identifier 'PC_BUFFER_RESOURCE'
// FUNCTION: LEGOINDY 0x00528fa0
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride) {
    extern u8 g_unk00922a14;
    extern void *g_unk009d1d58;
    extern u32 g_unk009d1d5c;
    extern u32 g_unk009d1d60;
    extern u32 g_unk009d1d64;
    extern i32 g_unk009d1d48;
    if (g_unk00922a14 != 0) {
        if (g_unk009d1d58 == buffer && g_unk009d1d5c == stride && g_unk009d1d60 == stream && g_unk009d1d64 == offset) {
            return;
        }
        g_unk009d1d58 = buffer;
        g_unk009d1d60 = stream;
        g_unk009d1d5c = stride;
        g_unk009d1d64 = offset;
    }
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetStreamSource(stream, (IDirect3DVertexBuffer9 *)buffer, offset, stride);
}

// FUNCTION: LEGOINDY 0x00529040
extern "C" void PCDeviceSetTexture(u32 stage, void *texture) {
    extern u8 g_unk00922a14;
    extern void *g_unk009d1d68[];
    extern i32 g_unk009d1d48;
    if (g_unk00922a14 != 0 && stage < 5) {
        if (g_unk009d1d68[stage] == texture) {
            return;
        }
        g_unk009d1d68[stage] = texture;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetTexture(stage, (IDirect3DBaseTexture9 *)texture);
}

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

// FUNCTION: LEGOINDY 0x005291c0
extern "C" void NuVpSubmit(const void *viewport) {
    if (viewport != NULL) {
        g_d3dCoreGrab.FUN_00523b40(viewport);
    }
}

// FUNCTION: LEGOINDY 0x005291e0
extern "C" i32 PCDeviceShowCursor(i32 show) {
    extern i32 g_unk009d1d48;
    if (g_unk009cbcd8 != NULL) {
        NudxFw_D3DBeginCriticalSection();
        IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
        g_unk009d1d48 = device->ShowCursor(show);
        NudxFw_D3DEndCriticalSection();
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00529260
extern "C" i32 PCDeviceTestCooperativeLevel() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    return device->TestCooperativeLevel();
}

// FUNCTION: LEGOINDY 0x00529270
extern "C" void PCDeviceUpdateSurface(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const POINT *dst_point) {
    extern i32 g_unk009d1d48;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->UpdateSurface(src, src_rect, dst, dst_point);
}

// FUNCTION: LEGOINDY 0x005292a0
extern "C" void PCDeviceUpdateTexture(IDirect3DBaseTexture9 *src, IDirect3DBaseTexture9 *dst) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->UpdateTexture(src, dst);
}

// FUNCTION: LEGOINDY 0x005292c0
extern "C" void PCDeviceValidateDevice(DWORD *passes) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->ValidateDevice(passes);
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

extern i32 g_unk9d1d48;
// GLOBAL: LEGOINDY 0x009d1d48
extern i32 g_unk009d1d48;
// GLOBAL: LEGOINDY 0x009d1d50
extern i32 g_unk009d1d50;
// GLOBAL: LEGOINDY 0x009d1d54
extern i32 g_unk009d1d54;
// GLOBAL: LEGOINDY 0x009cc47c
extern i32 g_unk009cc47c;
// GLOBAL: LEGOINDY 0x00922a14
extern u8 g_unk00922a14;

// FUNCTION: LEGOINDY 0x00528c60
extern "C" void PCDeviceSetNPatchMode(f32 segments) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetNPatchMode(segments);
}

// FUNCTION: LEGOINDY 0x00528c80
extern "C" void PCDeviceSetPaletteEntries(u32 palette, const PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetPaletteEntries(palette, entries);
}

// FUNCTION: LEGOINDY 0x00528ca0
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetPixelShader(shader);
}

// FUNCTION: LEGOINDY 0x00528cc0
extern "C" void PCDeviceSetPixelShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetPixelShaderConstantB(start, data, count);
}

// FUNCTION: LEGOINDY 0x00528f80
extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetSoftwareVertexProcessing(software);
}

// FUNCTION: LEGOINDY 0x00529110
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetVertexShader(shader);
}

// FUNCTION: LEGOINDY 0x00529130
extern "C" void PCDeviceSetVertexShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetVertexShaderConstantB(start, data, count);
}

// FUNCTION: LEGOINDY 0x00529210
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetCursorPosition(x, y, 0);
    return 0;
}

// FUNCTION: LEGOINDY 0x00528160
extern "C" void PCDeviceCreatePixelShader(const DWORD *function, IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreatePixelShader(function, shader);
}

// FUNCTION: LEGOINDY 0x00528180
extern "C" void PCDeviceCreateQuery(D3DQUERYTYPE type, IDirect3DQuery9 **query) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateQuery(type, query);
}

// FUNCTION: LEGOINDY 0x005281a0
extern "C" void PCDeviceCreateStateBlock(D3DSTATEBLOCKTYPE type, IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateStateBlock(type, block);
}

// FUNCTION: LEGOINDY 0x00528240
extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateVertexDeclaration(elements, decl);
}

// FUNCTION: LEGOINDY 0x00528260
extern "C" void PCDeviceCreateVertexShader(const DWORD *function, IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateVertexShader(function, shader);
}

// FUNCTION: LEGOINDY 0x00528280
extern "C" void PCDeviceCreateVolumeTexture(u32 width, u32 height, u32 depth, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->CreateVolumeTexture(width, height, depth, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
                                                (IDirect3DVolumeTexture9 **)texture, NULL);
}

// FUNCTION: LEGOINDY 0x00529020
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetStreamSourceFreq(stream, setting);
}

// FUNCTION: LEGOINDY 0x005290b0
extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetTransform(state, matrix);
}

// FUNCTION: LEGOINDY 0x00528bb0
extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d50 = 0;
    g_unk009d1d48 = device->SetFVF(fvf);
}

// FUNCTION: LEGOINDY 0x00528cf0
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetPixelShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOINDY 0x00528d20
extern "C" void PCDeviceSetPixelShaderConstantIPc(u32 start, const i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetPixelShaderConstantI(start, (const int *)data, count);
}

// FUNCTION: LEGOINDY 0x00529080
extern "C" void PCDeviceSetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetTextureStageState(stage, type, value);
}

// FUNCTION: LEGOINDY 0x00529160
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetVertexShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOINDY 0x00529190
extern "C" void PCDeviceSetVertexShaderConstantI(u32 reg, const i32 *data, u32 count) {
    extern i32 g_unk009d1d48;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetVertexShaderConstantI(reg, data, count);
}

// FUNCTION: LEGOINDY 0x00528370
extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009cc47c++;
    g_unk009d1d48 = device->DrawPrimitive(type, start, count);
}

// FUNCTION: LEGOINDY 0x00529230
extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

// FUNCTION: LEGOINDY 0x00528be0
extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
    if (g_unk00922a14) {
        if ((IDirect3DIndexBuffer9 *)g_unk009d1d54 == indices) {
            return;
        }
        g_unk009d1d54 = (i32)indices;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetIndices(indices);
}

// FUNCTION: LEGOINDY 0x005290d0
extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
    if (g_unk00922a14) {
        if ((IDirect3DVertexDeclaration9 *)g_unk009d1d50 == decl) {
            return;
        }
        g_unk009d1d50 = (i32)decl;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    g_unk009d1d48 = device->SetVertexDeclaration(decl);
}
