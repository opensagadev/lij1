// nu2api/nushaderobject.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/nu3d/ShaderManager.h"
#include "nu2api/nu3d/shaderSemantics.h"
#include "nu2api/nuwin32/d3dCalls.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x0066b740
void PC_SHADER_PARAMETER_LOCAL::SetMatrixValues(i32 first_element, i32 count, const f32 *values) {
    NUMTX transposed[32];
    for (i32 i = 0; i < count; ++i) {
        NuMtxTranspose(&transposed[i], (NUMTX *)(values + i * 16));
    }
    i32 available = (i8)register_count - first_element * 4;
    i32 vector_count = count * 4 < available ? count * 4 : available;
    if ((metadata & 0xf0000000U) == 0x10000000U) {
        PCDeviceSetVertexShaderConstantsF(register_index + first_element * 4, (const f32 *)transposed, vector_count);
    } else {
        PCDeviceSetPixelShaderConstantsF(register_index + first_element * 4, (const f32 *)transposed, vector_count);
    }
}

// FUNCTION: LEGOINDY 0x0066d270
i32 PC_SHADER_PARAMETER_LOCAL::GetRegisterIndex() {
    return register_index;
}

// FUNCTION: LEGOINDY 0x0066d280
PC_SHADER_PARAMETER_LOCAL *PC_SHADER_PARAMETER_LOCAL::GetNext() {
    return next;
}

// FUNCTION: LEGOINDY 0x0066d290
void PC_SHADER_PARAMETER_LOCAL::SetNext(PC_SHADER_PARAMETER_LOCAL *parameter) {
    next = parameter;
}

// FUNCTION: LEGOINDY 0x0066d340
extern "C" i32 fun_00742230(i32 value) {
    return value;
}

/* Looks a uniform up in one constant table and marks the stage that provides it. */
// FUNCTION: LEGOINDY 0x0066d410
static const char *PCShaderFindConstant(ShaderUniformRecord *uniform, ID3DXConstantTable *table, const char *name, i32 stage) {
    const char *handle;
    if (name != NULL && table != NULL) {
        handle = table->GetConstantByName(NULL, name);
    } else {
        handle = NULL;
    }
    if (handle != NULL && uniform->HasRegister()) {
        uniform->stage_mask |= stage;
    }
    return handle;
}

// FUNCTION: LEGOINDY 0x0066d440
extern "C" void NushaderobjectNuError(void) {
}

// FUNCTION: LEGOINDY 0x0066d450
void PCShaderProbeHLSLConstants(NuShaderObject *shader, ID3DXConstantTable *vertex_constants, ID3DXConstantTable *pixel_constants) {
    i32 i;
    shader->active_parameters = NULL;
    for (i = 0; i < 119; ++i) {
        ShaderUniformRecord *uniform = &ShaderUniformRecords[i];
        ID3DXConstantTable *table = vertex_constants;
        const char *handle;
        i32 stage = 1;
        PC_SHADER_PARAMETER_LOCAL *parameter;
        D3DX_CONSTANT_DESCRIPTION description;
        UINT description_count;
        handle = PCShaderFindConstant(uniform, table, uniform->vertex_name, stage);
        if (handle == NULL) {
            table = pixel_constants;
            stage = 2;
            handle = PCShaderFindConstant(uniform, table, uniform->fragment_name, stage);
        }
        if (handle == NULL) {
            continue;
        }
        if (PCDeviceHardwareVertexProcessingPC == PC_SHADER_MODEL_3_0 && uniform->register_index >= 0) {
            continue;
        }
        parameter = PCShaderAllocateParameter(shader, i);
        parameter->metadata = (parameter->metadata & 0x0fffffff) | ((u32)stage << 28);
        description_count = 1;
        table->GetConstantDesc(handle, &description, &description_count);
        if (description.type_kind == D3DXPT_FLOAT) {
            if (description.class_kind == D3DXPC_SCALAR) {
                parameter->metadata = (parameter->metadata & 0xf1ffffff) | 0x01000000;
            } else if (description.class_kind == D3DXPC_VECTOR) {
                parameter->metadata = (parameter->metadata & 0xf2ffffff) | 0x02000000;
            } else if (description.class_kind == D3DXPC_MATRIX_COLUMNS || description.class_kind == D3DXPC_MATRIX_ROWS) {
                parameter->metadata = (parameter->metadata & 0xf3ffffff) | 0x03000000;
            }
        } else if (description.type_kind == D3DXPT_SAMPLER || description.type_kind == D3DXPT_SAMPLER1D ||
                   description.type_kind == D3DXPT_SAMPLER2D || description.type_kind == D3DXPT_SAMPLER3D ||
                   description.type_kind == D3DXPT_SAMPLERCUBE) {
            parameter->metadata = (parameter->metadata & 0xf4ffffff) | 0x04000000;
        }
        parameter->register_index = (i16)description.register_index;
        parameter->register_count = (u8)description.register_count;
        parameter->array_count = (u8)description.elements;
        if ((uniform->stage_mask & 1) != 0 && (description.type_kind == D3DXPT_SAMPLER || description.type_kind == D3DXPT_SAMPLER1D ||
                                               description.type_kind == D3DXPT_SAMPLER2D || description.type_kind == D3DXPT_SAMPLER3D ||
                                               description.type_kind == D3DXPT_SAMPLERCUBE)) {
            parameter->register_index = (i16)(description.register_index + 0x101);
        }
        if ((PCDeviceHardwareVertexProcessingPC != PC_SHADER_MODEL_3_0 && uniform->binding_scope != 0) || uniform->register_index < 0) {
            PC_SHADER_PARAMETER_LOCAL *previous = shader->active_parameters;
            if (previous != NULL && parameter->register_index > previous->register_index) {
                while (previous->next != NULL && previous->next->register_index <= parameter->register_index) {
                    previous = previous->next;
                }
                parameter->next = previous->next;
                previous->next = parameter;
            } else {
                parameter->next = previous;
                shader->active_parameters = parameter;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0066d970
void NuShaderObjectDestroy(NuShaderObject *shader) {
    NuShaderObjectBaseUnInit(shader);
    NuShaderObjectBaseDestroy(shader);
}

// FUNCTION: LEGOINDY 0x0066d990
void PC_SHADER_PARAMETER_LOCAL::SetElementValues(i32 index, const f32 *values) {
    switch ((i32)(metadata << 4) >> 28) {
        case 1:
            SetValues(index, 1, values);
            break;
        case 2:
            SetVectorElement(index, values);
            break;
        case 3:
            SetMatrixValues(index, 1, values);
            break;
        case 4:
            return;
    }
}
