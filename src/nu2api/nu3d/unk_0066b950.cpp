// nu2api/nu3d/unk_0066b950.cpp: ported from lb1.

#include "lb1/nu2api/nu2api_types.h"
#include <string.h>
#include "nu2api/nu3d/shader_builder_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nu3d/shader_source_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const i32 g_unk00839d78 = 0x1021;

struct PC_SHADER_PARAMETER_LOCAL {
    i16 register_index;
    u16 unknown_02;
    u32 metadata;
    PC_SHADER_PARAMETER_LOCAL *next;
    void SetValuesByType(i32 first_element, i32 count, const f32 *values);
    void SetTransposedMatrixValues(i32 first_element, i32 count, const f32 *values);
    void SetValues(i32 first_element, i32 count, const f32 *values);
    void SetClassValues(i32 first_element, i32 count, const f32 *values);
    void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
    void FUN_lb1x006943b0(i32 first_element, i32 count, const f32 *values);
    void FUN_0066b9b0(i32 first_element, i32 count, const f32 *values);
};

struct ShaderParamTableView {
    char pad0[0x1c];
    PC_SHADER_PARAMETER_LOCAL params[1];
};

void PC_SHADER_PARAMETER_LOCAL::SetValuesByType(i32 first_element, i32 count, const f32 *values) {
    PC_SHADER_PARAMETER_LOCAL *p = this;
    switch ((i32)(p->metadata << 4) >> 28) {
        case 1:
            p->SetValues(first_element, count, values);
            return;
        case 2:
            p->SetClassValues(first_element, count, values);
            return;
        case 3:
            p->SetMatrixValues(first_element, count, values);
            return;
        case 4:
            return;
    }
}

// from lb1 nu2api/nu3d/unk_00694a00.cpp
void PC_SHADER_PARAMETER_LOCAL::FUN_0066b9b0(i32 first_element, i32 count, const f32 *values) {
    switch ((i32)(metadata << 4) >> 28) {
        case 1:
            SetValues(first_element, count, values);
            return;
        case 2:
            SetClassValues(first_element, count, values);
            return;
        case 3:
            SetTransposedMatrixValues(first_element, count, values);
            return;
        case 4:
            return;
    }
}

extern "C" void NudxFw_D3DBeginCriticalSection(void);
extern "C" void NudxFw_D3DEndCriticalSection(void);

struct D3dxUnknown {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
};

struct D3dxBuffer : public D3dxUnknown {
    virtual void *__stdcall GetBufferPointer();
};

struct ID3DXConstantTable : public D3dxUnknown {};
struct NUSHADEROBJECT;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;

struct PCShaderObjectView {
    char pad0[0x5b0];
    IDirect3DVertexShader9 *vertex_shader; // 0x5b0
    IDirect3DPixelShader9 *pixel_shader;   // 0x5b4
};

extern "C" void PCDeviceCreateVertexShader(const u32 *function, IDirect3DVertexShader9 **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, IDirect3DPixelShader9 **shader);

void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length, i32 version);

void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader, ID3DXConstantTable *vertex_constants, ID3DXConstantTable *pixel_constants);
int bgProcIsBgThread(void);
u8 PcGetFlag009d0cd0(void);

void PCShaderObjectInitHLSLPc(NUSHADEROBJECT *shader, const u32 *key, i32 index, const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length, i32 version) {
    NuShaderObjectInit(shader, key, index, vertex_source, vertex_length, pixel_source, pixel_length, version);
    D3dxBuffer *vertex_code = NULL;
    D3dxBuffer *pixel_code = NULL;
    D3dxBuffer *errors = NULL;
    ID3DXConstantTable *vertex_constants = NULL;
    ID3DXConstantTable *pixel_constants = NULL;
    const char *vertex_profile;
    const char *pixel_profile;
    u32 flags;
    switch (version) {
        case 1:
            vertex_profile = "vs_1_1";
            pixel_profile = "ps_1_1";
            break;
        case 2:
            vertex_profile = "vs_2_0";
            pixel_profile = "ps_2_0";
            break;
        case 3:
            vertex_profile = "vs_2_a";
            pixel_profile = "ps_2_a";
            break;
        default:
            vertex_profile = "vs_3_0";
            pixel_profile = "ps_3_0";
            break;
    }
    flags = 0x200;
    if (version < 2) {
        flags = 0x10200;
    }
    if (D3DXCompileShader(vertex_source, vertex_length, NULL, NULL, "vertexProgram", vertex_profile, flags, (ID3DXBuffer **)&vertex_code,
                          (ID3DXBuffer **)&errors, &vertex_constants) != 0) {
        if (vertex_code != NULL) {
            vertex_code->Release();
            vertex_code = NULL;
        }
        if (errors != NULL) {
            errors->Release();
            errors = NULL;
        }
        if (vertex_constants != NULL) {
            vertex_constants->Release();
        }
        return;
    }
    if (pixel_source != NULL) {
        if (D3DXCompileShader(pixel_source, pixel_length, NULL, NULL, "fragmentProgram", pixel_profile, flags, (ID3DXBuffer **)&pixel_code,
                              (ID3DXBuffer **)&errors, &pixel_constants) != 0) {
            errors->GetBufferPointer();
            if (vertex_code != NULL) {
                vertex_code->Release();
                vertex_code = NULL;
            }
            if (pixel_code != NULL) {
                pixel_code->Release();
                pixel_code = NULL;
            }
            if (errors != NULL) {
                errors->Release();
                errors = NULL;
            }
            if (pixel_constants != NULL) {
                pixel_constants->Release();
            }
            return;
        }
    }
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateVertexShader((const u32 *)vertex_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->vertex_shader);
    NudxFw_D3DEndCriticalSection();
    if (pixel_source != NULL) {
        if (bgProcIsBgThread() && PcGetFlag009d0cd0()) {
            Sleep(10);
        }
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreatePixelShader((const u32 *)pixel_code->GetBufferPointer(), &((PCShaderObjectView *)shader)->pixel_shader);
        NudxFw_D3DEndCriticalSection();
    }
    PCShaderProbeHLSLConstants(shader, vertex_constants, pixel_constants);
    if (vertex_code != NULL) {
        vertex_code->Release();
        vertex_code = NULL;
    }
    if (pixel_code != NULL) {
        pixel_code->Release();
        pixel_code = NULL;
    }
    if (errors != NULL) {
        errors->Release();
        errors = NULL;
    }
    if (vertex_constants != NULL) {
        vertex_constants->Release();
        vertex_constants = NULL;
    }
    if (pixel_constants != NULL) {
        pixel_constants->Release();
        pixel_constants = NULL;
    }
}

struct Objlb1x00694630;

struct Objlb1x00694630 {
    u8 pad0[0x5b0 - 0x0];
    IDirect3DVertexShader9 *a; // 0x5b0
    IDirect3DPixelShader9 *b;  // 0x5b4
};

struct IDirect3DVertexShader9 : public D3dxUnknown {};

// from lb1 nu2api/nu3d/unk_006949d0.cpp
static void ReleaseCom(IDirect3DVertexShader9 **p) {
    if (*p) {
        (*p)->Release();
        *p = 0;
    }
}

struct IDirect3DPixelShader9 : public D3dxUnknown {};

void FUN_0066d6e0(void *p);

// from lb1 nu2api/nu3d/unk_006949d0.cpp
void FUN_0066bc60(Objlb1x00694630 *o) {
    NudxFw_D3DBeginCriticalSection();
    ReleaseCom(&o->a);
    ReleaseCom((IDirect3DVertexShader9 **)&o->b);
    NudxFw_D3DEndCriticalSection();
    FUN_0066d6e0(o);
}

void ReleaseCom(D3dxBuffer **p);

// from lb1 nu2api/nu3d/unk_0066c000.cpp
void ShaderParamSetValuesByIndex(ShaderParamTableView *t, i32 index, i32 first_element, i32 count, const f32 *values) {
    PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
    if (p->register_index >= 0) {
        switch ((i32)(p->metadata << 4) >> 28) {
            case 1:
                p->SetValues(first_element, count, values);
                break;
            case 2:
                p->SetClassValues(first_element, count, values);
                break;
            case 3:
                p->SetMatrixValues(first_element, count, values);
                break;
            case 4:
                return;
            default:
                break;
        }
    }
}

// from lb1 nu2api/nu3d/unk_006949d0.cpp
void FUN_0066bd40(ShaderParamTableView *t, i32 index, i32 first_element, i32 count, const f32 *values) {
    PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
    if (p->register_index >= 0) {
        switch ((i32)(p->metadata << 4) >> 28) {
            case 1:
                p->SetValues(first_element, count, values);
                break;
            case 2:
                p->SetClassValues(first_element, count, values);
                break;
            case 3:
                p->SetTransposedMatrixValues(first_element, count, values);
                break;
            case 4:
                return;
            default:
                break;
        }
    }
}
