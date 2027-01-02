// gameapi/edtools/unk_00779ee0.cpp: the cache of vertex declarations (from lb1's edtoolsall_unk.cpp, whose end is this file).
#include "lb1/nu2api/nucore/common.h"
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"
#include <d3d9.h>
#include <stddef.h>
#include <string.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

extern i32 PCDeviceHardwareVertexProcessingPC;

extern "C" void NudxFw_D3DBeginCriticalSection(void);
extern "C" void NudxFw_D3DEndCriticalSection(void);
extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl);

// Constructor of an unidentified class: clears its two dwords.
struct Unk00779ef0 {
    u32 unknown_00;
    u32 unknown_04;
    Unk00779ef0();
};

struct Unk00779f40Value {
    u32 first;
    u32 second;
};

struct Unk00779f40 {
    u32 key;
    Unk00779f40Value value;

    Unk00779f40(const u32 &new_key, const Unk00779f40Value &new_value);
};

// Unsigned comparisons on the first dword of an unidentified class.
struct Unk00779f60 {
    u32 key;
    i32 Unk_00779f60(const Unk00779f60 &other) const;
    i32 Unk_00779f70(const Unk00779f60 &other) const;
};

// The eight bytes after an entry's key, zero until the entry is built.
struct Unk00779fa0Value {
    Unk00779fa0Value() : unknown_04(0), unknown_08(0) {
    }

    u32 unknown_04;
    u32 unknown_08;
};

// A 12-byte entry of a table sorted by its key.
struct Unk00779fa0Entry {
    Unk00779fa0Entry();
    u32 key;
    Unk00779fa0Value value;
};

i32 g_unk02a13de8 = 0;

i32 Unk_00779ee0() {
    return PCDeviceHardwareVertexProcessingPC;
}

Unk00779ef0::Unk00779ef0() : unknown_00(0), unknown_04(0) {
}

// saga-pc VertexDeclarations.cpp PCVertexElementFill
static void PCVertexElementFill(D3DVERTEXELEMENT9 *element, u16 stream, u16 offset, u8 type, u8 method, u8 usage, u8 usage_index) {
    element->Stream = stream;
    element->Offset = offset;
    element->Type = type;
    element->Method = method;
    element->Usage = usage;
    element->UsageIndex = usage_index;
}

Unk00779fa0Entry::Unk00779fa0Entry() {
}

Unk00779fa0Entry g_unk02a13df0[0x100];

Unk00779f40::Unk00779f40(const u32 &new_key, const Unk00779f40Value &new_value) : key(new_key), value(new_value) {
}

i32 Unk00779f60::Unk_00779f60(const Unk00779f60 &other) const {
    return key < other.key;
}

i32 Unk00779f60::Unk_00779f70(const Unk00779f60 &other) const {
    return key > other.key;
}

Unk00779fa0Entry *Unk_00779fa0(const Unk00779fa0Entry *key, Unk00779fa0Entry *first, i32 count, u8 *found) {
    Unk00779fa0Entry *last = first + count - 1;
    Unk00779fa0Entry *middle;
    while (first <= last) {
        middle = first + (last - first) / 2;
        if (middle->key < key->key) {
            first = middle + 1;
        } else if (middle->key > key->key) {
            last = middle - 1;
        } else {
            *found = 1;
            return middle;
        }
    }
    *found = 0;
    return first;
}

// Returns the cached vertex declaration for a vertex format descriptor,
// building it on first use.
// Looks a key up in the vertex declaration table.
static __forceinline Unk00779fa0Entry *Unk0077a010Find(Unk00779fa0Entry key, u8 *found) {
    return Unk_00779fa0(&key, g_unk02a13df0, g_unk02a13de8, found);
}

i32 FUN_0077a010(i32 a, i32 b) {
    u32 descriptor = a;
    i32 *stride = (i32 *)b;
    u8 found = 0;
    Unk00779fa0Entry key;
    key.key = descriptor;
    Unk00779fa0Entry *record = Unk0077a010Find(key, &found);
    if (!found) {
        D3DVERTEXELEMENT9 elements[24];
        i32 position;
        i32 normal;
        i32 tangent;
        i32 binormal;
        i32 diffuse;
        i32 specular;
        i32 texture_mode;
        i32 half_texture_mode;
        i32 weights;
        i32 colour2;
        i32 skinned;
        i32 instanced;
        i32 element_count;
        i32 offset;
        i32 offset1;
        PCByteCopy(record + 1, record, (g_unk02a13de8 - (record - g_unk02a13df0)) * sizeof(*record));
        ++g_unk02a13de8;
        if (descriptor & 0x10000000) {
            position = 2;
        } else {
            position = descriptor & 1;
        }
        if ((descriptor & 8) != 0 || (descriptor & 0x880000) != 0) {
            normal = 2;
        } else {
            normal = (descriptor >> 2) & 1;
        }
        if ((descriptor & 0x20) != 0 || (descriptor & 0x1000000) != 0) {
            tangent = 2;
        } else {
            tangent = (descriptor >> 4) & 1;
        }
        if ((descriptor & 0x80) != 0 || (descriptor & 0x2000000) != 0) {
            binormal = 2;
        } else {
            binormal = (descriptor >> 6) & 1;
        }
        diffuse = (descriptor >> 8) & 1;
        specular = (descriptor & 0x600) != 0;
        if ((descriptor >> 27) & 1) {
            texture_mode = 0;
        } else {
            texture_mode = (descriptor >> 11) & 7;
        }
        if ((descriptor >> 27) & 1) {
            half_texture_mode = (descriptor >> 11) & 7;
        } else {
            half_texture_mode = 0;
        }
        weights = (descriptor & 0x8000) ? 2 : (descriptor >> 14) & 1;
        colour2 = (descriptor & 0x20000) ? 2 : (descriptor >> 16) & 1;
        instanced = (descriptor >> 22) & 1;
        skinned = (descriptor >> 26) & 1;
        element_count = 0;
        offset = 0;
        offset1 = 0;
        switch (position) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0);
                ++element_count;
                offset += 12;
                break;
            case 2:
                PCVertexElementFill(&elements[element_count], 1, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0);
                ++element_count;
                offset1 = 12;
                PCVertexElementFill(&elements[element_count], 2, 0, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 1);
                ++element_count;
                break;
        }
        switch (normal) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_NORMAL, 0);
                ++element_count;
                offset += 12;
                break;
            case 2:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4N, 0, D3DDECLUSAGE_NORMAL, 0);
                    ++element_count;
                    offset += 4;
                } else {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_NORMAL, 0);
                    ++element_count;
                    offset += 4;
                }
                break;
        }
        switch (tangent) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_TANGENT, 0);
                ++element_count;
                offset += 12;
                break;
            case 2:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4N, 0, D3DDECLUSAGE_TANGENT, 0);
                    ++element_count;
                    offset += 4;
                } else {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_TANGENT, 0);
                    ++element_count;
                    offset += 4;
                }
                break;
        }
        switch (binormal) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_TANGENT, 1);
                ++element_count;
                offset += 12;
                break;
            case 2:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4N, 0, D3DDECLUSAGE_TANGENT, 1);
                    ++element_count;
                    offset += 4;
                } else {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_TANGENT, 1);
                    ++element_count;
                    offset += 4;
                }
                break;
        }
        if (diffuse) {
            PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 0);
            ++element_count;
            offset += 4;
        }
        if (specular) {
            PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 1);
            ++element_count;
            offset += 4;
        }
        switch (texture_mode) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 8;
                break;
            case 2:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 16;
                break;
            case 3:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 16;
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 1);
                ++element_count;
                offset += 8;
                break;
            case 4:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 16;
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 1);
                ++element_count;
                offset += 16;
                break;
        }
        switch (half_texture_mode) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_2, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 4;
                break;
            case 2:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 8;
                break;
            case 3:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 8;
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_2, 0, D3DDECLUSAGE_TEXCOORD, 1);
                ++element_count;
                offset += 4;
                break;
            case 4:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_4, 0, D3DDECLUSAGE_TEXCOORD, 0);
                ++element_count;
                offset += 8;
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT16_4, 0, D3DDECLUSAGE_TEXCOORD, 1);
                ++element_count;
                offset += 8;
                break;
        }
        switch (weights) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_BLENDWEIGHT, 0);
                ++element_count;
                offset += 8;
                break;
            case 2:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4N, 0, D3DDECLUSAGE_BLENDWEIGHT, 0);
                    ++element_count;
                    offset += 4;
                } else {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_BLENDWEIGHT, 0);
                    ++element_count;
                    offset += 4;
                }
                break;
        }
        switch (colour2) {
            case 1:
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_BLENDINDICES, 0);
                ++element_count;
                offset += 12;
                break;
            case 2:
                if (PCDeviceHardwareVertexProcessingPC > 1) {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4, 0, D3DDECLUSAGE_BLENDINDICES, 0);
                    ++element_count;
                    offset += 4;
                } else {
                    PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_BLENDINDICES, 0);
                    ++element_count;
                    offset += 4;
                }
                break;
        }
        if (skinned) {
            if (PCDeviceHardwareVertexProcessingPC > 1) {
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_UBYTE4N, 0, D3DDECLUSAGE_TEXCOORD, 6);
                ++element_count;
                offset += 4;
            } else {
                PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_TEXCOORD, 6);
                ++element_count;
                offset += 4;
            }
            PCVertexElementFill(&elements[element_count], 0, offset, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_TEXCOORD, 7);
            ++element_count;
            offset += 4;
        }
        switch (instanced) {
            case 1:
                PCVertexElementFill(&elements[element_count], 1, offset1, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 1);
                ++element_count;
                break;
        }
        PCVertexElementFill(&elements[element_count], 0xff, 0, D3DDECLTYPE_UNUSED, 0, 0, 0);
        record->key = descriptor;
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateVertexDeclaration(elements, (IDirect3DVertexDeclaration9 **)&record->value.unknown_04);
        NudxFw_D3DEndCriticalSection();
        record->value.unknown_08 = offset;
    }
    if (stride != NULL) {
        *stride = record->value.unknown_08;
    }
    return record->value.unknown_04;
}
