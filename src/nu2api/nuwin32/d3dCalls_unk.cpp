// nu2api/nuwin32/d3dCalls_unk.cpp: ported from lb1.
#include <d3d9.h>

#include "lb1/nu2api/nucore/nufile.h"
#include <stddef.h>
#include <stdio.h>
#include <windows.h>

const i32 g_unk008332a4 = 0;
const i32 *g_unk00922a10 = &g_unk008332a4;

extern "C" {
    u8 PCDeviceStateCacheEnabled = 1;
}

struct PCScreenVertex { // size 0x1c
    f32 x;
    f32 y;
    f32 z;
    f32 rhw;
    u32 color;
    f32 u;
    f32 v;
};

PCScreenVertex g_unk00922a18[4] = {{0.0f, 0.0f, 0.01f, 0.1f, 0xffffffff, 0.0f, 0.0f},
                                   {640.0f, 0.0f, 0.01f, 0.1f, 0xffffffff, 1.0f, 0.0f},
                                   {0.0f, 480.0f, 0.01f, 0.1f, 0xffffffff, 0.0f, 1.0f},
                                   {640.0f, 480.0f, 0.01f, 0.1f, 0xffffffff, 1.0f, 1.0f}};
extern void *g_unk009cbcd8;
extern "C" i32 PCDeviceLastResult;

extern "C" i32 __stdcall Unk_0073fa6c(void *device, u32 a, u32 b, u32 c);

extern "C" i64 NuFileSize(char *filepath);

extern "C" void *NuFileLoad(char *filepath);

extern "C" void NuFree(void *p, const char *file, i32 line);

extern "C" void NudxFw_D3DBeginCriticalSection(void);

extern "C" void NudxFw_D3DEndCriticalSection(void);

extern "C" void PCDeviceLoadFileLockedUnk(char *path, u32 c) {
    NudxFw_D3DBeginCriticalSection();
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, (u32)data, size, c);
            NuFree(data, ".\\d3dCalls.cpp", 0x41c);
        }
    }
    NudxFw_D3DEndCriticalSection();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateRenderToSurface(u32 width, u32 height, i32 format, i32 depth_stencil, i32 depth_stencil_format,
                                              void **render) {
    PCDeviceLastResult = D3DXCreateRenderToSurface((IDirect3DDevice9 *)g_unk009cbcd8, width, height, (D3DFORMAT)format, depth_stencil,
                                                   (D3DFORMAT)depth_stencil_format, (ID3DXRenderToSurface **)render);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateFont(i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set, u32 output_precision,
                                   u32 quality, u32 pitch_and_family, const char *face_name, void **font) {
    PCDeviceLastResult = D3DXCreateFontA((IDirect3DDevice9 *)g_unk009cbcd8, height, width, weight, mip_levels, italic, char_set,
                                         output_precision, quality, pitch_and_family, face_name, (ID3DXFont **)font);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffectFromFile(const char *path, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                             void **errors) {
    PCDeviceLastResult =
        D3DXCreateEffectFromFileA((IDirect3DDevice9 *)g_unk009cbcd8, path, (const D3DXMACRO *)defines, (ID3DXInclude *)include, flags,
                                  (ID3DXEffectPool *)pool, (ID3DXEffect **)effect, (ID3DXBuffer **)errors);
}

extern "C" void d3dxCreateTextureFromFileInMemory(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, a, b, c);
}

extern "C" void PCDeviceUnk00529420(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa6c(g_unk009cbcd8, a, b, c);
}

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(
        (IDirect3DDevice9 *)g_unk009cbcd8, data, size, width, height, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, filter, mip_filter,
        colour_key, (D3DXIMAGE_INFO *)information, (PALETTEENTRY *)palette, (IDirect3DTexture9 **)resource);
}

extern "C" i32 __stdcall Unk_0073fa8a(void *device, u32 a, u32 b, u32 c);

extern "C" void PCDeviceUnk005294a0(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = Unk_0073fa8a(g_unk009cbcd8, a, b, c);
}

extern "C" void PCDeviceLoadFileUnk(char *path, u32 c) {
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = Unk_0073fa8a(g_unk009cbcd8, (u32)data, size, c);
            NuFree(data, ".\\d3dCalls.cpp", 0x470);
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffect(const void *data, u32 size, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                     void **errors) {
    PCDeviceLastResult =
        D3DXCreateEffect((IDirect3DDevice9 *)g_unk009cbcd8, data, size, (const D3DXMACRO *)defines, (ID3DXInclude *)include, flags,
                         (ID3DXEffectPool *)pool, (ID3DXEffect **)effect, (ID3DXBuffer **)errors);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceReleaseResource(IDirect3DResource9 *resource) {
    PCDeviceLastResult = resource->Release();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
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

extern "C" i32 PCDeviceLastResult;

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};

void FUN_005295a0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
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

extern "C" HRESULT PCDeviceUnlockVertexBuffer(PC_BUFFER_RESOURCE *resource) {
    return resource->Unlock();
}

void Unk_005295e0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

extern "C" HRESULT PCDeviceUnlockIndexBuffer(PC_BUFFER_RESOURCE *resource) {
    return resource->Unlock();
}

void Unk_00529620(void) {
}

extern "C" void PCDeviceSetVertexShaderMatrix(u32 start, const f32 *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    PCDeviceLastResult = device->SetVertexShaderConstantF(start, matrix, 4);
}

extern "C" void PCDeviceSetVertexShaderRows(u32 start, const f32 *rows) {
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start, rows, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start + 1, rows + 3, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_unk009cbcd8)->SetVertexShaderConstantF(start + 2, rows + 6, 1);
}

extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

extern "C" void PCDeviceGetGammaRamp(D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_unk009cbcd8;
    device->GetGammaRamp(0, ramp);
}

extern "C" void PCDeviceToggleStateCache(void) {
    PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);

extern "C" int NuFileWrite(int file, void *data, int size);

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
    PC_DEVICE_STATE_CACHE();
    void Invalidate();
};

PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() {
    Invalidate();
}

PC_DEVICE_STATE_CACHE g_unk009d1d50;

struct CpuVendorWords {
    i32 word0;
    i32 word1;
    i32 word2;
};

CpuVendorWords CpuVendorAmd = {1752462657, 1769238117, 1145913699};
CpuVendorWords CpuVendorCyrix = {1769109827, 1936607608, 1684104564};
CpuVendorWords CpuVendorName = {1061109567, 1061109567, 1061109567};
CpuVendorWords CpuVendorNoCpuid = {1867407199, 1431323487, 1600078921};
CpuVendorWords CpuVendorIntel = {1970169159, 1231384169, 1818588270};

extern i32 CpuBasicLeafMax;
extern u8 CpuBrandIndex;
extern u32 CpuExtendedFeatures;
extern u32 CpuExtendedLeafMax;
extern u32 CpuFamily;
extern i32 CpuFeaturesDetected;
extern u32 CpuHas3dNow;
extern u32 CpuHasApic;
extern u32 CpuHasCmov;
extern i32 CpuHasCpuid;
extern u32 CpuHasCx8;
extern u32 CpuHasDe;
extern u32 CpuHasFpu;
extern u32 CpuHasMca;
extern u32 CpuHasMce;
extern u32 CpuHasMmx;
extern u32 CpuHasMsr;
extern u32 CpuHasMtrr;
extern u32 CpuHasPae;
extern u32 CpuHasPge;
extern u32 CpuHasPse;
extern i32 CpuHasSse;
extern u32 CpuHasSse2;
extern u32 CpuHasTsc;
extern u32 CpuHasVme;
extern u32 CpuModel;
extern u32 CpuProcessorType;
extern u32 CpuStepping;
extern i32 CpuVendor;

extern "C" void CpuDetectFeatures(void) {
    __asm {
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 0x200000
    push eax
    popfd
    pushfd
    pop eax
    xor eax, ecx
    jne has_cpuid
    mov CpuHasCpuid, 0
    mov CpuBasicLeafMax, 0
    mov ebx, CpuVendorNoCpuid.word0
    mov edx, CpuVendorNoCpuid.word1
    mov ecx, CpuVendorNoCpuid.word2
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    jmp done
  has_cpuid:
    mov CpuHasCpuid, 1
    mov eax, 0
    cpuid
    mov CpuBasicLeafMax, eax
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    cmp ebx, CpuVendorIntel.word0
    jne not_intel
    cmp edx, CpuVendorIntel.word1
    jne not_intel
    cmp ecx, CpuVendorIntel.word2
    jne not_intel
    mov CpuVendor, 1
    jmp vendor_known
  not_intel:
    cmp ebx, CpuVendorAmd.word0
    jne not_amd
    cmp edx, CpuVendorAmd.word1
    jne not_amd
    cmp ecx, CpuVendorAmd.word2
    jne not_amd
    mov CpuVendor, 2
    jmp vendor_known
  not_amd:
    cmp ebx, CpuVendorCyrix.word0
    jne not_cyrix
    cmp edx, CpuVendorCyrix.word1
    jne not_cyrix
    cmp ecx, CpuVendorCyrix.word2
    jne not_cyrix
    mov CpuVendor, 3
    jmp vendor_known
  not_cyrix:
    mov CpuVendor, 0
  vendor_known:
    cmp eax, 0
    je done
    mov eax, 1
    cpuid
    mov edi, eax
    and edi, 0x3000
    shr edi, 12
    mov CpuProcessorType, edi
    mov edi, eax
    and edi, 0xf00
    shr edi, 8
    mov CpuFamily, edi
    mov edi, eax
    and edi, 0xf0
    shr edi, 4
    mov CpuModel, edi
    mov edi, eax
    and edi, 0xf
    shr edi, 0
    mov CpuStepping, edi
    mov CpuBrandIndex, bl
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x2
    shr edi, 1
    mov CpuHasVme, edi
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x4
    shr edi, 2
    mov CpuHasDe, edi
    mov edi, edx
    and edi, 0x8
    shr edi, 3
    mov CpuHasPse, edi
    mov edi, edx
    and edi, 0x10
    shr edi, 4
    mov CpuHasTsc, edi
    mov edi, edx
    and edi, 0x20
    shr edi, 5
    mov CpuHasMsr, edi
    mov edi, edx
    and edi, 0x40
    shr edi, 6
    mov CpuHasPae, edi
    mov edi, edx
    and edi, 0x80
    shr edi, 7
    mov CpuHasMce, edi
    mov edi, edx
    and edi, 0x100
    shr edi, 8
    mov CpuHasCx8, edi
    mov edi, edx
    and edi, 0x200
    shr edi, 9
    mov CpuHasApic, edi
    mov edi, edx
    and edi, 0x1000
    shr edi, 12
    mov CpuHasMtrr, edi
    mov edi, edx
    and edi, 0x2000
    shr edi, 13
    mov CpuHasPge, edi
    mov edi, edx
    and edi, 0x4000
    shr edi, 14
    mov CpuHasMca, edi
    mov edi, edx
    and edi, 0x8000
    shr edi, 15
    mov CpuHasCmov, edi
    mov edi, edx
    and edi, 0x800000
    shr edi, 23
    mov CpuHasMmx, edi
    mov eax, CpuVendor
    cmp eax, 1
    je intel_features
    cmp eax, 2
    je amd_features
    cmp eax, 3
    je cyrix_features
    jmp done
  intel_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov edi, edx
    and edi, 0x4000000
    shr edi, 26
    mov CpuHasSse2, edi
    jmp done
  amd_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    test eax, eax
    je done
    mov eax, 0x80000001
    cpuid
    mov CpuExtendedFeatures, edx
    mov edi, edx
    and edi, 0x80000000
    shr edi, 31
    mov CpuHas3dNow, edi
    jmp done
  cyrix_features:
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    cmp eax, 0x80000000
    jl done
    mov eax, 0x80000001
    cmp eax, CpuExtendedLeafMax
    ja done
    cpuid
    mov CpuExtendedFeatures, edx
    jmp done
  done:
    }
    // The OS must also save the SSE registers: probe with an SSE instruction that
    // faults without that support.
    if (CpuVendor == 2 && CpuHasSse != 0) {
        __try {
            __asm orps xmm0, xmm0
        } __except (1) { // EXCEPTION_EXECUTE_HANDLER
            CpuHasSse = 0;
        }
    }
    CpuFeaturesDetected = 1;
}

#define CPU_ENSURE_DETECTED()                                                                                                              \
    if (!CpuFeaturesDetected) {                                                                                                            \
        CpuDetectFeatures();                                                                                                               \
        CpuFeaturesDetected = 1;                                                                                                           \
    }

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
i32 Unk_00529ce0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCpuid;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529d00(void) {
    CPU_ENSURE_DETECTED();
    return CpuFamily;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529d20(void) {
    CPU_ENSURE_DETECTED();
    return CpuProcessorType;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529d40(void) {
    CPU_ENSURE_DETECTED();
    return CpuModel;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529d60(void) {
    CPU_ENSURE_DETECTED();
    return CpuStepping;
}

extern u32 CpuUnk9d6c78;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529d80(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6c78;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
i32 Unk_00529da0(void) {
    CPU_ENSURE_DETECTED();
    return CpuBasicLeafMax;
}

extern u32 CpuUnk9d6c98;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529dc0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6c98;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529de0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasFpu;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529e00(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMmx;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529e20(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasTsc;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529e40(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasDe;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529e60(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasApic;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529e80(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCmov;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529ea0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasVme;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529ec0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPse;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529ee0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMsr;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529f00(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPae;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529f20(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMce;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529f40(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCx8;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529f60(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMtrr;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529f80(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPge;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529fa0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMca;
}

extern u32 CpuUnk9d6cd8;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529fc0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6cd8;
}

extern u32 CpuUnk9d6cdc;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_00529fe0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6cdc;
}

extern u32 CpuUnk9d6ce0;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_0052a000(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6ce0;
}

extern u32 CpuUnk9d6ce4;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_0052a020(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d6ce4;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_0052a040(void) {
    CPU_ENSURE_DETECTED();
    return CpuHas3dNow;
}

extern i32 PCClipUseSSE;

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_0052a060(void) {
    CPU_ENSURE_DETECTED();
    return PCClipUseSSE;
}

// from lb1 nu2api/nuwin32/d3dCalls_unk.cpp
u32 Unk_0052a080(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasSse2;
}

// from lb1 legogame/pc/openautomate_unk.cpp
int NuSoundAbs(int value) {
    return abs(value);
}

// from lb1 legogame/pc/openautomate_unk.cpp
float Unk_0052a0d0(float value) {
    return log10f(value);
}
