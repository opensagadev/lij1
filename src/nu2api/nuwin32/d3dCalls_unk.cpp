// nu2api/nuwin32/d3dCalls_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nufile.h"
#include <d3d9.h>
#include <stddef.h>
#include <stdio.h>
#include <windows.h>
// GLOBAL: LEGOINDY 0x009cbcd8
extern void *g_unk009cbcd8;
// GLOBAL: LEGOINDY 0x009d1d48
extern i32 PCDeviceLastResult;

extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
                                                             u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
                                                             void *information, void *palette, void **resource);

extern "C" i32 __stdcall Unk_0073fa6c(void *device, u32 a, u32 b, u32 c);

extern "C" i64 NuFileSize(char *filepath);

extern "C" void *NuFileLoad(char *filepath);

extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

extern void NudxFw_D3DBeginCriticalSection(void);

extern void NudxFw_D3DEndCriticalSection(void);

// FUNCTION: LEGOINDY 0x005292e0
extern "C" void PCDeviceLoadFileLockedUnk(char *path, u32 c) {
    NudxFw_D3DBeginCriticalSection();
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, (u32)data, size, c);
            NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x41c);
        }
    }
    NudxFw_D3DEndCriticalSection();
}

extern "C" i32 __stdcall D3DXCreateRenderToSurface(void *device, u32 width, u32 height, i32 format, i32 depth_stencil,
                                                   i32 depth_stencil_format, void **render);

extern "C" i32 __stdcall D3DXCreateFontA(void *device, i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set,
                                         u32 output_precision, u32 quality, u32 pitch_and_family, const char *face_name, void **font);

extern "C" i32 __stdcall D3DXCreateEffectFromFileA(void *device, const char *path, const void *defines, void *include, u32 flags,
                                                   void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x00529340
extern "C" void PCDeviceCreateRenderToSurface(u32 width, u32 height, i32 format, i32 depth_stencil, i32 depth_stencil_format,
                                              void **render) {
    PCDeviceLastResult = D3DXCreateRenderToSurface(g_unk009cbcd8, width, height, format, depth_stencil, depth_stencil_format, render);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x00529370
extern "C" void PCDeviceCreateFont(i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set, u32 output_precision,
                                   u32 quality, u32 pitch_and_family, const char *face_name, void **font) {
    PCDeviceLastResult = D3DXCreateFontA(g_unk009cbcd8, height, width, weight, mip_levels, italic, char_set, output_precision, quality,
                                         pitch_and_family, face_name, font);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x005293c0
extern "C" void PCDeviceCreateEffectFromFile(const char *path, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                             void **errors) {
    PCDeviceLastResult = D3DXCreateEffectFromFileA(g_unk009cbcd8, path, defines, include, flags, pool, effect, errors);
}

// FUNCTION: LEGOINDY 0x00529400
extern "C" void d3dxCreateTextureFromFileInMemory(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, a, b, c);
}

// FUNCTION: LEGOINDY 0x00529420
extern "C" void PCDeviceUnk00529420(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, a, b, c);
}

// FUNCTION: LEGOINDY 0x00529440
extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(g_unk009cbcd8, data, size, width, height, levels, usage, format, pool, filter,
                                                             mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall Unk_0073fa8a(void *device, u32 a, u32 b, u32 c);

// FUNCTION: LEGOINDY 0x005294a0
extern "C" void PCDeviceUnk005294a0(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa8a(g_unk009cbcd8, a, b, c);
}

extern "C" i64 NuFileSize(char *filepath);

extern "C" void *NuFileLoad(char *filepath);

extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

// FUNCTION: LEGOINDY 0x005294c0
extern "C" void PCDeviceLoadFileUnk(char *path, u32 c) {
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = Unk_0073fa8a(g_unk009cbcd8, (u32)data, size, c);
            NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x470);
        }
    }
}

extern "C" i32 __stdcall D3DXCreateEffect(void *device, const void *data, u32 size, const void *defines, void *include, u32 flags,
                                          void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x00529520
extern "C" void PCDeviceCreateEffect(const void *data, u32 size, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                     void **errors) {
    PCDeviceLastResult = D3DXCreateEffect(g_unk009cbcd8, data, size, defines, include, flags, pool, effect, errors);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x00529560
extern "C" void PCDeviceReleaseResource(IDirect3DResource9 *resource) {
    PCDeviceLastResult = resource->Release();
}

// GLOBAL: LEGOINDY 0x00922a14
extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOINDY 0x00529580
extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture) {
    if (*texture != NULL) {
        (*texture)->Release();
        *texture = NULL;
    }
}

struct Unk_Vt2 {
    char pad[0x2c];
    i32(__stdcall *fn)(void *, i32, i32, i32, i32);
};

extern i32 g_unk9d1d48;

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};

// FUNCTION: LEGOINDY 0x005295a0
void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    g_unk9d1d48 = o->vt->fn(o, a, b, c, d);
}

// IDirect3DVertexBuffer9 and IDirect3DIndexBuffer9 as d3d9.h declares them for C++, methods in table order.
struct PC_BUFFER_RESOURCE {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const IID *, void **) = 0;                 // 0x00
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;                                               // 0x04
    virtual ULONG STDMETHODCALLTYPE Release() = 0;                                              // 0x08
    virtual HRESULT STDMETHODCALLTYPE GetDevice(struct PC_D3D9_DEVICE **) = 0;                  // 0x0c
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(const GUID *, const void *, u32, u32) = 0; // 0x10
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(const GUID *, void *, u32 *) = 0;          // 0x14
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(const GUID *) = 0;                        // 0x18
    virtual u32 STDMETHODCALLTYPE SetPriority(u32) = 0;                                         // 0x1c
    virtual u32 STDMETHODCALLTYPE GetPriority() = 0;                                            // 0x20
    virtual void STDMETHODCALLTYPE PreLoad() = 0;                                               // 0x24
    virtual i32 STDMETHODCALLTYPE GetType() = 0;                                                // 0x28
    virtual HRESULT STDMETHODCALLTYPE Lock(u32, u32, void **, u32) = 0;                         // 0x2c
    virtual HRESULT STDMETHODCALLTYPE Unlock() = 0;                                             // 0x30
    virtual HRESULT STDMETHODCALLTYPE GetDesc(void *) = 0;                                      // 0x34
};

typedef struct PC_BUFFER_RESOURCE PC_BUFFER_RESOURCE;

// FUNCTION: LEGOINDY 0x005295d0
extern "C" HRESULT PCDeviceUnlockVertexBuffer(PC_BUFFER_RESOURCE *resource) {
    return resource->Unlock();
}

// FUNCTION: LEGOINDY 0x005295e0
void Unk_005295e0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    g_unk9d1d48 = o->vt->fn(o, a, b, c, d);
}

// FUNCTION: LEGOINDY 0x00529610
extern "C" HRESULT PCDeviceUnlockIndexBuffer(PC_BUFFER_RESOURCE *resource) {
    return resource->Unlock();
}

// FUNCTION: LEGOINDY 0x00529620
void Unk_00529620(void) {
}

// FUNCTION: LEGOINDY 0x00529630
extern "C" void PCDeviceSetVertexShaderMatrix(u32 start, const f32 *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = device->SetVertexShaderConstantF(start, matrix, 4);
}

// FUNCTION: LEGOINDY 0x00529660
extern "C" void PCDeviceSetVertexShaderRows(u32 start, const f32 *rows) {
    extern i32 g_unk009d1d48;
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start, rows, 1);
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start + 1, rows + 3, 1);
    g_unk009d1d48 = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start + 2, rows + 6, 1);
}

// FUNCTION: LEGOINDY 0x005296d0
extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

// FUNCTION: LEGOINDY 0x005296f0
extern "C" void PCDeviceGetGammaRamp(D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->GetGammaRamp(0, ramp);
}

// FUNCTION: LEGOINDY 0x00529710
extern "C" void PCDeviceToggleStateCache(void) {
    PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);

int NuFileWrite(int file, void *data, int size);

// FUNCTION: LEGOINDY 0x00529720
extern "C" void NuPCSaveSurfaceToFile(const char *prefix, IDirect3DSurface9 *surface) {
    IDirect3DSurface9 *copy;
    IDirect3DTexture9 *texture;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;
    char path[256];
    IDirect3DDevice9 *device;
    int file;
    u8 *row;
    i32 width;
    i32 height;
    i32 pitch;
    i32 index;
    i32 y;

    NudxFw_D3DBeginCriticalSection();
    surface->GetDesc(&desc);
    width = desc.Width;
    height = desc.Height;
    device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->CreateTexture(width, height, 1, 0, desc.Format, D3DPOOL_SYSTEMMEM, &texture, NULL);
    texture->GetSurfaceLevel(0, &copy);
    index = 0;
    sprintf(path, "%s_pc%03d.bmp", prefix, index++);
    while (NuFileSize(path) > 0) {
        sprintf(path, "%s_pc%03d.bmp", prefix, index++);
    }
    device = (IDirect3DDevice9 *)g_unk009cbcd8;
    DXGetErrorString9A(device->GetRenderTargetData(surface, copy));
    file_header.bfType = 0x4d42;
    file_header.bfSize = width * height * 4 + 0x36;
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;
    file_header.bfOffBits = 0x36;
    info_header.biSize = 0x28;
    info_header.biWidth = width;
    info_header.biHeight = height;
    info_header.biPlanes = 1;
    info_header.biBitCount = 0x20;
    info_header.biCompression = 0;
    info_header.biSizeImage = width * height * 4;
    info_header.biXPelsPerMeter = 1;
    info_header.biYPelsPerMeter = 1;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;
    copy->LockRect(&locked, NULL, D3DLOCK_READONLY);
    file = NuFileOpen(path, 1);
    NuFileWrite(file, &file_header, sizeof(file_header));
    NuFileWrite(file, &info_header, sizeof(info_header));
    pitch = locked.Pitch;
    row = (u8 *)locked.pBits + (height - 1) * pitch;
    for (y = 0; y < height; y++) {
        NuFileWrite(file, row, width * 4);
        row -= pitch;
    }
    NuFileClose(file);
    copy->UnlockRect();
    if (texture != NULL) {
        texture->Release();
        texture = NULL;
    }
    if (copy != NULL) {
        copy->Release();
        copy = NULL;
    }
    NudxFw_D3DEndCriticalSection();
}

struct PC_DEVICE_STATE_CACHE {
    PC_DEVICE_STATE_CACHE();
    void Invalidate();
};

// FUNCTION: LEGOINDY 0x00529960
PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() {
    Invalidate();
}

struct CpuVendorWords {
    i32 word0;
    i32 word1;
    i32 word2;
};
